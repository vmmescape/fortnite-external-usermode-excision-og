#include "entities_update.hpp"
#include <algorithm>
#include <chrono>
#include <thread>

#define safe(p) ((p) && exc && exc->is_valid(reinterpret_cast<std::uintptr_t>(p)))

namespace
{
    using clock = std::chrono::high_resolution_clock;
    using time_point = clock::time_point;
    constexpr auto update_interval = std::chrono::milliseconds(400);
    constexpr size_t max_players = 200;

    thread_local std::vector<m_class::players> player_pool;
    thread_local bool pool_initialized = false;

    thread_local std::unordered_map<uintptr_t, bool> visibility_cache;
    thread_local std::unordered_map<uintptr_t, uintptr_t> weapon_cache;
    thread_local size_t cache_frame = 0;

    constexpr size_t cache_invalidate_frames = 1;

    thread_local size_t debug_total_processed = 0;
    thread_local size_t debug_player_state_null = 0;
    thread_local size_t debug_pawn_null = 0;
    thread_local size_t debug_mesh_null = 0;
    thread_local size_t debug_visibility_filtered = 0;
    thread_local size_t debug_added_to_cache = 0;
}

bool is_valid_game_state() {
    return safe(m_class::m_e_cache.uworld) &&
        safe(m_class::m_e_cache.game_state) &&
        safe(m_class::m_e_cache.local_player) &&
        safe(m_class::m_e_cache.player_controller);
 /*       safe(m_class::m_e_cache.acknowledged_pawn);*/
}


void m_entity::queuery::execute()
{
    
    ADVANCED_PRINT();
    if (!pool_initialized)
    {
        player_pool.reserve(max_players);
        visibility_cache.reserve(max_players);
        weapon_cache.reserve(max_players);
        pool_initialized = true;
    }

    auto next_update = clock::now();

    while (true)
    {
        const auto current_time = clock::now();

        if (current_time >= next_update)
        {
            {
                std::unique_lock<std::mutex> lock(mutex);
                m_class::u_world world{ };
                m_entity::queuery::queuery_world(world);

                if (is_valid_game_state())
                {
                    m_entity::queuery::queuery_actors();
                }
            }

            next_update += update_interval;
            if (next_update < current_time)
            {
                next_update = current_time + update_interval;
            }
        }
        else
        {
            std::this_thread::sleep_until(next_update);
        }
    }
}

void m_entity::queuery::queuery_world( const m_class::u_world& world )
{
    
    ADVANCED_PRINT();

    const auto uworld = world.read_gworld( );
    if ( !uworld) return;

    const auto game_state = uworld->game_state( );
    if ( !game_state ) return;

    const auto game_instance = uworld->game_instance( );
    if ( !game_instance ) return;
     
    const auto local_player = game_instance->get_localplayer( );
    if ( !local_player ) return;

    const auto player_controller = local_player->controller( );
    if ( !player_controller ) return;

    m_class::m_e_cache.uworld = uworld;
    m_class::m_e_cache.game_state = game_state;
    m_class::m_e_cache.game_instance = game_instance;
    m_class::m_e_cache.local_player = local_player;
    m_class::m_e_cache.player_controller = player_controller;
    m_class::m_e_cache.acknowledged_pawn = player_controller->acknowledged_pawn( );

}


void m_entity::queuery::queuery_actors()
{

    
    ADVANCED_PRINT();

    if (!m_class::m_e_cache.game_state || !m_class::m_e_cache.uworld) {
        return;
    }

    static auto last_execution = std::chrono::steady_clock::now();
    auto now = std::chrono::steady_clock::now();
    if (std::chrono::duration_cast<std::chrono::milliseconds>(now - last_execution).count() < 16) {
        return; 
    }
    last_execution = now;

    m_class::m_e_cache.spectator_list.clear();

    try {

        const auto world_ptr = reinterpret_cast<uintptr_t>(m_class::m_e_cache.uworld);
        const auto game_state = m_class::m_e_cache.game_state;
        const bool show_usernames = variables_m.visuals_m.username;
        const bool show_weapons = variables_m.visuals_m.weapon;
        const bool is_in_lobby = game_state->is_in_lobby();

        std::scoped_lock lock(m_entity::queuery::m_e_list_cache_mutex);


        static bool was_in_lobby = false;

        if ( is_in_lobby )
        {
            if ( !was_in_lobby)  
            {
                m_entity::queuery::m_e_list_cache.clear();
                weapon_cache.clear();
                m_entity::queuery::m_e_cached_names.clear();
                m_class::m_e_cache = {};  
                was_in_lobby = true;
            }

        }
        else
        {
            was_in_lobby = false;
        }

        m_entity::queuery::m_e_list_cache.clear();

        const auto actor_array = game_state->player_array().get_itter();
        const std::size_t array_size = actor_array.size();

        const std::size_t safe_max_players = min(array_size, 200ul);
        const std::size_t process_count = min(array_size, safe_max_players);

        if (process_count > 0 && process_count <= safe_max_players) {
            m_entity::queuery::m_e_list_cache.reserve(process_count);
        }
        else {
            return; 
        }
 
        for (auto index = 0ul; index < array_size && m_entity::queuery::m_e_list_cache.size() < safe_max_players; ++index)
        {
/*            debug_total_processed++*/;

            //printf("Processing player %llu / %llu\n", index, array_size);

            const auto player_state = actor_array[index];
            if (!player_state)
            {
                //printf("  [Skip] player_state is null\n");
                //debug_player_state_null++;
                continue;
            }

           /* if (!m_class::m_e_cache.acknowledged_pawn)
            {
                printf("Skipping player — no pawn (probably in lobby)\n");
                continue;
            }*/

            const auto pawn = player_state->pawn_private();
            if (!pawn)
            {
                //printf("  [Warning] pawn is null\n");
               // debug_pawn_null++;
                if (!is_in_lobby) continue;  // skip in-game, allow in lobby
            }

            const auto mesh = pawn ? pawn->mesh() : nullptr;
            if (!mesh)
            {
                //printf("  [Warning] mesh is null\n");
               // debug_mesh_null++;
                if (!is_in_lobby) continue;
            }

            int team_index = -1;
            try {
                team_index = player_state->team_index();
                //printf("  Team index: %d\n", team_index);
            }
            catch (...) {
                //printf("  Failed to read team_index\n");
                team_index = 0;
            }


            const auto state_pointer = reinterpret_cast<std::uintptr_t>(player_state);

            m_class::players data{};
            data.player_state = player_state;
            data.pawn_private = pawn;
            data.team_index = team_index;
            data.mesh = mesh;
            data.b_is_in_lobby = is_in_lobby;
            data.b_is_dbno = (pawn->b_is_dbno() >> 4) & 1;
            data.b_is_dying = (pawn->b_is_dying() >> 4) & 1;

            if (m_class::m_e_cache.acknowledged_pawn == pawn)
            {
                m_class::m_e_cache.local_team_index = team_index;
            }

            data.character_movement = m_class::m_e_cache.acknowledged_pawn->character_movement( );

            if ( safe( data.character_movement ) )
            {
                data.movement_mode = data.character_movement->movement_mode( );
            }

            if ( safe( data.player_state ) )
            {
                if ( variables_m.visuals_m.kills )
                {
                    data.kill_score = player_state->kill_score();
                }
                
                if ( variables_m.visuals_m.level )
                {
                    data.season_level = player_state->season_level( );
                }

                if ( variables_m.visuals_m.platform )
                {
                    data.platform = player_state->get_platform( );
                }

                if ( variables_m.visuals_m.rank )
                {
                    if (safe(player_state->habanero_component( ) ) )
                    {
                        data.rank_progress = player_state->habanero_component( )->rank_progress( );
                    }
                }

                bool is_local = (m_class::m_e_cache.acknowledged_pawn == pawn);
                if (is_local && !is_in_lobby && variables_m.visuals_m.spectators) {
                    //auto name = game_state->get_user_name(player_state);
                    //printf("Hello: %s\n", name.c_str());
                    std::vector<m_class::SpectatorEntry> temp_list{};
                    auto spectators = player_state->spectators();
                    //auto spectators = exc->read<m_class::ESpectatorArray>((uintptr_t)player_state + 0xbb8 + 0x108);

                   // if (!spectators.Data || spectators.Count == 0)
                        // continue;

                    for (uint32_t i = 0; i < spectators.Count; ++i)
                    {
                        uintptr_t item_base = spectators.Data + (i * 0x18);
                        uintptr_t player_state_ptr = exc->read<uintptr_t>(item_base + 0x10);

                        if (!(player_state_ptr))
                            continue;
                         
                        m_class::a_fort_player_state_athena* ps = reinterpret_cast<m_class::a_fort_player_state_athena*>(player_state_ptr);
                        auto name = game_state->get_user_name(ps);
                        auto platform = ps->get_platform();
                        auto team_id = ps->team_index();
                        /*int team = ps->TeamIndex();*/
                        //printf("NIGGA: %s\n", name.c_str());
                        temp_list.push_back({ name, platform, team_id });
                    }
                    m_class::m_e_cache.spectator_list = temp_list;
                }


            }
            
            if ( safe( data.pawn_private ) )
            {
                if ( variables_m.visuals_m.player_state )
                {
                    data.b_is_crouched = pawn->b_is_crouched();
                    data.b_is_sliding = pawn->b_is_sliding() || pawn->b_is_slope_sliding();
                    data.b_is_skydiving = pawn->b_is_skydiving() || pawn->b_is_parachute_open();
                    data.vehicle = pawn->current_vehicle();
                }
               
            }

            if (show_usernames && safe( player_state ) )
            {
                auto cached_name = m_entity::queuery::m_e_cached_names.find(state_pointer);
                if (cached_name != m_entity::queuery::m_e_cached_names.end())
                {
                    data.user_name = cached_name->second;
                }
                else
                {
                    try
                    {
                        auto name = game_state->get_user_name(player_state);
                        if (!name.empty())
                        {
                            m_entity::queuery::m_e_cached_names[state_pointer] = name;
                            data.user_name = std::move(name);
                        }
                        else
                        {
                            data.user_name = hash_str("Unknown");
                        }
                    }
                    catch (...)
                    {
                        data.user_name = hash_str("Unknown");
                    }
                }
            }

            if (show_weapons && safe(pawn))
            {
                const auto pawn_ptr = reinterpret_cast<uintptr_t>(pawn);
                auto cached_weapon = weapon_cache.find(pawn_ptr);
                uintptr_t weapon_pointer = 0;

                if (pawn == m_class::m_e_cache.acknowledged_pawn)
                {
                    auto weapon = pawn->current_weapon();
                    if (safe(weapon)) {
                        weapon_pointer = reinterpret_cast<uintptr_t>(weapon);
                    }
                }
                else
                {
                    const auto pawn_ptr = reinterpret_cast<uintptr_t>(pawn);
                    auto cached_weapon = weapon_cache.find(pawn_ptr);

                    if (cached_weapon != weapon_cache.end()) {
                        weapon_pointer = cached_weapon->second;
                    }
                    else {
                        auto weapon = pawn->current_weapon();
                        if (safe(weapon)) {
                            weapon_pointer = reinterpret_cast<uintptr_t>(weapon);
                            weapon_cache[pawn_ptr] = weapon_pointer;
                        }
                    }
                }


                if (weapon_pointer)
                {
                    auto weapon = reinterpret_cast<decltype(pawn->current_weapon())>(weapon_pointer);

                    try
                    {
                        if (safe(weapon))
                        {
                            data.current_weapon = weapon;
                            data.ammo_count = weapon->ammo_count();
                            data.b_is_reloading = weapon->b_is_reloading();
                            data.current_reload_duration = weapon->current_reload_duration();
                            data.b_is_targeting = weapon->b_is_targeting();
                            auto weapon_data = weapon->weapon_data();

                            if (safe(weapon_data))
                            {
                                data.weapon_data = weapon_data;
                                data.tier = static_cast<e_fort_rarity>(weapon_data->tier());

                                auto display_name = weapon_data->weapon_display_name();
                                if (safe(display_name))
                                {
                                    data.weapon_display_name = display_name;
                                    data.lenght = display_name->length();
                                    data.data = display_name->data();

                                    if (variables_m.visuals_m.draw_weapon)
                                    {
                                        if (exc->is_valid( std::uint64_t(weapon)) &&
                                            exc->is_valid( std::uint64_t(weapon_data)) &&
                                            exc->is_valid( std::uint64_t(display_name)) &&
                                            exc->is_valid( data.data ) &&
                                            data.lenght > 0 && data.lenght <= 128)
                                        {
                                            auto weapon_name = std::make_unique<wchar_t[]>(data.lenght + 1);
                                            if (weapon_name && exc->read_array(data.data, weapon_name.get(), data.lenght * sizeof(wchar_t)))
                                            {
                                                weapon_name[data.lenght] = L'\0';
                                                std::wstring wname(weapon_name.get());
                                                data.weapon_name = std::string(wname.begin(), wname.end());
                                            }
                                        }
                                    }



                                    if ( pawn == m_class::m_e_cache.acknowledged_pawn )
                                    {


                                        local_weapon = data.weapon_name;
                                        if (local_weapon.empty())
                                            local_weapon = hash_str("Unknown");

                                        if (variables_m.aimbot_m.weapon_configs)
                                        {
                                            if (local_weapon.find(hash_str("AR")) != std::string::npos ||
                                                local_weapon.find(hash_str("Assault Rifle")) != std::string::npos ||
                                                local_weapon.find(hash_str("Rifle")) != std::string::npos)
                                            {
                                                variables_m.aimbot_m.aimkey = variables_m.aimbot_m.rifleaimkey_;
                                                variables_m.aimbot_m.fov = variables_m.aimbot_m.rifle_fov;
                                                variables_m.aimbot_m.smoothness = variables_m.aimbot_m.rifle_smoothness;
                                                variables_m.aimbot_m.hitbox = variables_m.aimbot_m.rifle_target_bone;
                                            }
                                            else if (local_weapon.find(hash_str("otgun")) != std::string::npos ||
                                                local_weapon.find(hash_str("pump")) != std::string::npos)
                                            {
                                                variables_m.aimbot_m.aimkey = variables_m.aimbot_m.pump1;
                                                variables_m.aimbot_m.fov = variables_m.aimbot_m.shotgun_fov;
                                                variables_m.aimbot_m.smoothness = variables_m.aimbot_m.shotgun_smoothness;
                                                variables_m.aimbot_m.hitbox = variables_m.aimbot_m.shotgun_target_bone;
                                            }
                                            else if (local_weapon.find(hash_str("SMG")) != std::string::npos ||
                                                local_weapon.find(hash_str("Submachine Gun")) != std::string::npos ||
                                                local_weapon.find(hash_str("Pistol")) != std::string::npos)
                                            {
                                                variables_m.aimbot_m.aimkey = variables_m.aimbot_m.sgm1;
                                                variables_m.aimbot_m.fov = variables_m.aimbot_m.smg_fov;
                                                variables_m.aimbot_m.smoothness = variables_m.aimbot_m.smg_smoothness;
                                                variables_m.aimbot_m.hitbox = variables_m.aimbot_m.smg_target_bone;
                                            }
                                            else if (local_weapon.find(hash_str("Sniper Rifle")) != std::string::npos ||
                                                local_weapon.find(hash_str("Sniper")) != std::string::npos)
                                            {
                                                variables_m.aimbot_m.aimkey = variables_m.aimbot_m.sniper;
                                                variables_m.aimbot_m.fov = variables_m.aimbot_m.sniper_fov;
                                                variables_m.aimbot_m.smoothness = variables_m.aimbot_m.sniper_smoothness;
                                                variables_m.aimbot_m.hitbox = variables_m.aimbot_m.sniper_target_bone;
                                            }
                                            else
                                            {
                                                // Unrecognized, use fallback config
                                                variables_m.aimbot_m.fov = variables_m.aimbot_m.hihifov;
                                                variables_m.aimbot_m.smoothness = variables_m.aimbot_m.hihismooth;
                                                variables_m.aimbot_m.hitbox = variables_m.aimbot_m.hihihitbox;
                                            }
                                        }
                                        else
                                        {
                                            variables_m.aimbot_m.fov = variables_m.aimbot_m.hihifov;
                                            variables_m.aimbot_m.smoothness = variables_m.aimbot_m.hihismooth;
                                            variables_m.aimbot_m.hitbox = variables_m.aimbot_m.hihihitbox;
                                        }
                                    }
                                    
                                }
                            }
                        }
                    }
                    catch (...)
                    {
                    }

                    if (data.weapon_name.empty())
                        data.weapon_name = hash_str("Building Plan");
                }
            }


                if (!pawn || pawn == m_class::m_e_cache.acknowledged_pawn)
                    continue;
            
            //printf("  [Add] Adding player to m_e_list_cache\n");
            m_entity::queuery::m_e_list_cache.emplace_back(std::move(data));
        }

        m_entity::queuery::m_list_cache = m_entity::queuery::m_e_list_cache;
    }
    catch (...)
    {

    }
}
