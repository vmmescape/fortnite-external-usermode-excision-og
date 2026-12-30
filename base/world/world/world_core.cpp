#include "world_core.hpp"

std::mutex log_mutex;


inline std::string current_time_string()
{
    using namespace std::chrono;
    auto now = system_clock::now();
    auto itt = system_clock::to_time_t(now);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &itt);
#else
    localtime_r(&itt, &tm);
#endif
    std::ostringstream ss;
    ss << std::put_time(&tm, hash_str("%H:%M:%S"));
    return ss.str();
}

#define LOG(x)                                                              \
{                                                                       \
  std::lock_guard<std::mutex> lock(log_mutex);                        \
  std::cout << hash_str("[") << current_time_string() << hash_str("] ");                  \
  std::cout << hash_str("[LOG#") << std::hex << std::uppercase << x << hash_str("] ");   \
  std::cout << std::dec << std::nouppercase;                          \
  std::cout << std::endl;                                             \
}

void m_class::m_world_queuery::tick()
{
    //LOG(hash_str("world_query::tick - started"));

    while (!m_class::m_e_cache.uworld || !m_class::m_e_cache.game_state)
    {
        //LOG(hash_str("world_query::tick - waiting for uworld or game_state"));
        std::this_thread::sleep_for(std::chrono::milliseconds(350));
    }

    for (;;)
    {
        std::vector<item> new_loot_cache;

        if (!m_class::m_e_cache.uworld || !m_class::m_e_cache.game_state)
        {
           //LOG(hash_str("world_query::tick - uworld or game_state lost, skipping tick"));
            std::this_thread::sleep_for(std::chrono::milliseconds(350));
            continue;
        }

         float in_lobby = m_class::m_e_cache.game_state->is_in_lobby();
         if (in_lobby == 1.0f)
         {
            m_e_world_cache.clear();
            std::this_thread::sleep_for(std::chrono::milliseconds(350));
            continue;
         }

        auto item_levels = m_class::m_e_cache.uworld->item_levels();
        if (!item_levels.count)
        {
            //LOG(hash_str("world_query::tick - no item levels found"));
            std::this_thread::sleep_for(std::chrono::milliseconds(350));
            continue;
        }

        for (int i = 0; i < item_levels.count; ++i)
        {
            auto level = item_levels.get(i);
            if (!level || !exc->is_valid(reinterpret_cast<uintptr_t>(level)))
            {
                //LOG(hash_str("world_query::tick - invalid level"));
                continue;
            }

            auto actors = level->actors();
            if (!actors.count)
            {
                // LOG(hash_str("world_query::tick - no actors in level"));
                continue;
            }

            for (int j = 0; j < actors.count; ++j)
            {
                auto actor = actors.get(j);
                if (!actor || !exc->is_valid(reinterpret_cast<uintptr_t>(actor)))
                {
                    // LOG(hash_str("world_query::tick - invalid actor"));
                    continue;
                }

                int index = actor->get_item_index();
                if (!index)
                {
                    // LOG(hash_str("world_query::tick - actor with no item index"));
                    continue;
                }

                if (variables_m.world_m.enable)
                {
                    std::string name = m_class::f_name::to_string(index);
                    if (name.empty() || !m_class::m_world_queuery::cache_names(name))
                    {
                        //  LOG(hash_str("world_query::tick - invalid or uncacheable item name"));
                        continue;
                    }

                    auto loc = m_class::m_world_queuery::get_location(actor);
                    if (loc.is_zero())
                    {
                        // LOG(hash_str("world_query::tick - item location is zero"));
                        continue;
                    }

                    float dist = uengine::camera.location.distance(loc) / 100.0f;
                    if (dist > 100.0f)
                    {
                        // LOG(hash_str("world_query::tick - item too far: ") << dist << "m");
                        continue;
                    }

                    auto item_location = actor->root_component();
                    if (!item_location || !exc->is_valid(reinterpret_cast<uintptr_t>(item_location)))
                        continue;

                    uengine::fvector pos = item_location->relative_location();
                    if (pos.is_zero())
                        continue;

                    item itm;
                    itm.pawn = actor;
                    itm.item_location = item_location;
                    itm.pos = pos;
                    itm.name = std::move(name);
                    itm.distance = dist;

                    //LOG(hash_str("world_query::tick - item added: ") << itm.name << " [" << itm.distance << "m]");
                    new_loot_cache.push_back(std::move(itm));
                }
            }
        }

        {
            std::lock_guard<std::mutex> lock(m_w_mutex);
            m_e_world_cache = std::move(new_loot_cache);
        }

        //LOG(hash_str("world_query::tick - loot cache updated"));
        std::this_thread::sleep_for(std::chrono::milliseconds(400));
    }
}

void m_class::m_world_queuery::tick(ImDrawList* draw_list)
{
    
    ADVANCED_PRINT();
    if (!draw_list || !ImGui::GetFont())
        return;

    ImGui::PushFont(creato_font);

    std::lock_guard<std::mutex> lock(m_w_mutex);

    for (const auto& entity : m_e_world_cache)
    {
        if (!entity.is_valid() || entity.distance > 100.0f)
            continue;

        uengine::fvector2d screen = uengine::m_engine::world_to_screen(entity.pos);
        if (!uengine::utilities::in_screen(screen) || screen.is_zero())
            continue;

        float dist_m = uengine::camera.location.distance(entity.pos) / 100.0f;

        m_class::m_world_queuery::loot_type entity_type = m_class::m_world_queuery::get_entity_type(entity.name);

        bool should_render_screen = false;
        std::string display_name;
        std::string radar_abbreviation;
        ImColor text_color;
        ImU32 radar_color = IM_COL32( 255, 255, 255, 255 );
        e_fort_rarity rarity = e_fort_rarity::common;

        switch ( entity_type )
        {
        case entity_chest:
            if ( entity.pawn->b_already_searched( ) ) continue;
            should_render_screen = variables_m.world_m.draw_chests;
            display_name = hash_str("Chest");
            text_color = ImColor(255, 215, 0, 255);
            radar_abbreviation = hash_str("C");
            radar_color = IM_COL32(255, 215, 0, 255);
            break;

        case entity_ammo:
            if ( entity.pawn->b_already_searched( ) ) continue;
            should_render_screen = variables_m.world_m.draw_ammo;
            display_name = hash_str("Ammo Box");
            text_color = ImColor(71, 71, 33, 255);
            radar_abbreviation = hash_str("A");
            radar_color = IM_COL32(139, 69, 19, 255);
            break;

        case entity_supply_drop:
            should_render_screen = variables_m.world_m.draw_supply_drops;
            display_name = hash_str("Supply Drop");
            text_color = ImColor(0, 255, 255, 255);
            radar_abbreviation = hash_str("S");
            radar_color = IM_COL32(0, 255, 255, 255);
            break;

        case entity_llama:
            if ( entity.pawn->b_already_searched( ) ) continue;
            should_render_screen = variables_m.world_m.draw_llamas;
            display_name = hash_str("Llama");
            text_color = ImColor(255, 0, 255, 255);
            radar_abbreviation = hash_str("L");
            radar_color = IM_COL32(255, 0, 255, 255);
            break;

        case entity_container:
            if ( entity.pawn->b_already_searched( ) ) continue;
            should_render_screen = variables_m.world_m.draw_containers;
            display_name = hash_str("Container");
            text_color = ImColor(128, 128, 128, 255);
            break;
        case entity_air_spirit:
            if (entity.pawn->b_already_searched()) continue;
            should_render_screen = variables_m.world_m.draw_screen_air_spirit;
            display_name = hash_str("Air Spirit");
            text_color = ImColor(0, 255, 255, 255);
            break;
        case entity_water_spirit:
            if (entity.pawn->b_already_searched()) continue;
            should_render_screen = variables_m.world_m.draw_screen_water_spirit;
            display_name = hash_str("Water Spirit");
            text_color = ImColor(0, 255, 255, 255);
            break;

        case entity_foodbox:
            if (entity.pawn->b_already_searched()) continue;
            should_render_screen = variables_m.world_m.draw_screen_foodbox;
            display_name = hash_str("Foodbox");
            text_color = ImColor(174, 96, 44, 255);
            break;
        case entity_motorcycle:
            should_render_screen = variables_m.world_m.draw_screen_motorcycle;
            display_name = hash_str("Motorcycle");
            text_color = ImColor(195, 40, 40, 255);
            break;
        case entity_suv:
            should_render_screen = variables_m.world_m.draw_screen_suv;
            display_name = hash_str("Suv");
            text_color = ImColor(182, 149, 93, 255);
            break;
        case entity_whiplash:
            should_render_screen = variables_m.world_m.draw_screen_whiplash;
            display_name = hash_str("Whiplash");
            text_color = ImColor(255, 211, 0, 255);
            break;

        case entity_loot:
        {
            std::string loot_name = get_pickup_name(entity.pawn);
            if (loot_name.empty() || loot_name == hash_str("Invalid") || loot_name == hash_str("No Pickup"))
                continue;

            rarity = get_pickup_rarity(entity.pawn);
            display_name = loot_name;
            text_color = get_loot_color(rarity);

            bool rarity_allowed = false;
            switch (rarity)
            {
            case e_fort_rarity::common:    rarity_allowed = variables_m.world_m.common_loot; break;
            case e_fort_rarity::uncommon:  rarity_allowed = variables_m.world_m.uncommon_loot; break;
            case e_fort_rarity::rare:      rarity_allowed = variables_m.world_m.rare_loot; break;
            case e_fort_rarity::epic:      rarity_allowed = variables_m.world_m.epic_loot; break;
            case e_fort_rarity::legendary: rarity_allowed = variables_m.world_m.legendary_loot; break;
            case e_fort_rarity::mythic:    rarity_allowed = variables_m.world_m.mythic_loot; break;
            }

            std::string loot_lower = loot_name;
            std::transform(loot_lower.begin(), loot_lower.end(), loot_lower.begin(), ::tolower);

            if (loot_lower.find(hash_str("assault")) != std::string::npos || loot_lower.find(hash_str("ar")) != std::string::npos) {
                radar_abbreviation = hash_str("AR");
                should_render_screen = variables_m.world_m.draw_screen_ar && rarity_allowed;
            }
            else if (loot_lower.find(hash_str("pump")) != std::string::npos || loot_lower.find(hash_str("shotgun")) != std::string::npos) {
                radar_abbreviation = hash_str("PUMP");
                should_render_screen = variables_m.world_m.draw_screen_pumps && rarity_allowed;
            }
            else if (loot_lower.find(hash_str("smg")) != std::string::npos) {
                radar_abbreviation = hash_str("SMG");
                should_render_screen = variables_m.world_m.draw_screen_smgs && rarity_allowed;
            }
            else if (loot_lower.find(hash_str("sniper")) != std::string::npos || loot_lower.find(hash_str("rifle")) != std::string::npos) {
                radar_abbreviation = hash_str("SNIPE");
                should_render_screen = variables_m.world_m.draw_screen_snipers && rarity_allowed;
            }
            else if (loot_lower.find(hash_str("pistol")) != std::string::npos || loot_lower.find(hash_str("handgun")) != std::string::npos) {
                radar_abbreviation = hash_str("PISTOL");
                should_render_screen = variables_m.world_m.draw_screen_pistols && rarity_allowed;
            }
            else if (loot_lower.find(hash_str("rocket")) != std::string::npos || loot_lower.find(hash_str("launcher")) != std::string::npos) {
                radar_abbreviation = hash_str("RPG");
                should_render_screen = variables_m.world_m.draw_screen_rpgs && rarity_allowed;
            }
            else if (loot_lower.find(hash_str("grenade")) != std::string::npos || loot_lower.find(hash_str("explosive")) != std::string::npos) {
                radar_abbreviation = hash_str("NADE");
                should_render_screen = variables_m.world_m.draw_screen_explosives && rarity_allowed;
            }
            else if (loot_lower.find(hash_str("bow")) != std::string::npos) {
                radar_abbreviation = hash_str("BOW");
                should_render_screen = variables_m.world_m.draw_screen_bows && rarity_allowed;
            }
            else if (loot_lower.find(hash_str("heal")) != std::string::npos || loot_lower.find(hash_str("bandage") )!= std::string::npos || loot_lower.find(hash_str("medkit")) != std::string::npos) {
                radar_abbreviation = hash_str("HEAL");
                should_render_screen = variables_m.world_m.draw_screen_heals && rarity_allowed;
            }
            else if (loot_lower.find(hash_str("shield")) != std::string::npos || loot_lower.find(hash_str("potion")) != std::string::npos) {
                radar_abbreviation = hash_str("SHIELD");
                should_render_screen = variables_m.world_m.draw_screen_shields && rarity_allowed;
            }
            else if (loot_lower.find(hash_str("material")) != std::string::npos || loot_lower.find(hash_str("wood")) != std::string::npos || loot_lower.find(hash_str("stone")) != std::string::npos || loot_lower.find(hash_str("metal")) != std::string::npos) {
                radar_abbreviation = hash_str("MAT");
                should_render_screen = variables_m.world_m.draw_screen_materials && rarity_allowed;
            }
            else {
                radar_abbreviation = hash_str("ITEM");
                should_render_screen = variables_m.world_m.draw_screen_misc && rarity_allowed;
            }

            radar_color = ImColor(text_color);
            break;
        }
        }

        if (should_render_screen)
        {
            /*int mag_size = m_class::m_visuals_queuery::get_magazine_size(rarity, display_name);
            int damage = m_class::m_visuals_queuery::get_damage(rarity, display_name);

            char buffer[64];
            sprintf_s(buffer, hash_str("%.1fm"), dist_m);

            std::string full_text = display_name;
            if (mag_size > 0 || damage > 0)
            {
                full_text += hash_str(" [");
                if (damage > 0)
                    full_text += hash_str("DMG: ") + std::to_string(damage);
                if (damage > 0 && mag_size > 0)
                    full_text += ", ";
                if (mag_size > 0)
                    full_text += hash_str("MAG: ") + std::to_string(mag_size);
                full_text += hash_str("]");
            }

            full_text += hash_str(" (") + std::string(buffer) + hash_str(")");
            ImVec2 text_size = ImGui::CalcTextSize(full_text.c_str());
            ImVec2 pos_text(screen.x - text_size.x / 2, screen.y - 18);

            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    if (dx == 0 && dy == 0) continue;
                    m_class::m_drawing::draw_text(draw_list, ImGui::GetFont(), 16, ImVec2(pos_text.x + dx, pos_text.y + dy), ImColor(0, 0, 0, 255), full_text.c_str());
                }
            }

            m_class::m_drawing::draw_text(draw_list, ImGui::GetFont(), 16, pos_text, text_color, full_text.c_str());*/
        }
    }

    ImGui::PopFont();
}
