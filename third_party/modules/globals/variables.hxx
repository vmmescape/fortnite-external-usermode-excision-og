class variables
{
public:


	class m_aimbot
	{
	public:
		int hitbox = 1;
		bool randomize = false;
		bool aimbot = true;
		bool visibility_check = true;
		bool username;
		float fov = 100;
		float smoothness = 4;
		float hit_chance_acc = 100; //10-100
		bool silent_aim = true;
		bool dawp = true;
		bool dawb = true;
		bool show_fov = true;

		float hihismooth = 7;
		float hihifov = 100;
		int hihihitbox = 0;

		bool disable_spectator = false;
		bool disable_building = false;
		bool disable_pickaxe = false;

		bool change_smooth_spectators = false;
		float spectator_smoothness = 10;

		int target_mode = 0;

		bool close_aim = false;
		bool close_aim_fov = false;
		int close_fov = 50;
		int close_fov_distance = 50;
		int close_fov_smoothness = 3;
		bool weapon_configs = false;

		int rifleaimkey_ = VK_LSHIFT;
		int pump1 = VK_LSHIFT;
		int sgm1 = VK_LSHIFT;
		int pistol = VK_LSHIFT;
		int sniper = VK_LSHIFT;

		int rifle_fov = 10.0f;
		int shotgun_fov = 7.0f;
		int smg_fov = 9.0f;
		int pistol_fov = 10.0f;
		int sniper_fov = 6.5f;

		int rifle_smoothness = 20.0f;
		int shotgun_smoothness = 2.0f;
		int smg_smoothness = 10.0f;
		int pistol_smoothness = 12.0f;
		int sniper_smoothness = 6.0f;

		int rifle_target_bone = 1;
		int shotgun_target_bone = 0;
		int smg_target_bone = 2;
		int pistol_target_bone = 1;
		int sniper_target_bone = 0;
		int aimkey = 0;

		bool ignore_team = 0;
		bool ignore_bots = 0;
		bool ignore_knocked = 0;
	}; m_aimbot aimbot_m;


	class m_visuals
	{
	public:

		bool username = true;
		bool bounds = true;
		bool distance = true;
		bool weapon = true;
		bool draw_weapon = true;
		bool ammo_bar = false;
		bool ammo_reload_bar = false;

		bool kills = false;
		bool level = false;
		int kills_text = 0;
		int level_text = 1;

		bool b_is_bot = false;
		bool b_is_a_bot = false;
		bool b_is_dbno = false;
		bool b_is_dying = false;

		bool chinese_hat = false;
		bool gun_tracers = false;
		bool rapid_fire = false;
		bool infinite_ammo = false;
		float rapid_fire_value = 2.f;
		bool platform = false;
		bool skeleton = true;
		bool box = true;
		int box_type = 0;
		bool visible_check = false;
		bool power_ranking = false;
		bool player_trail = true;
		bool rank = true;
		bool spectators = true;
		bool building_state = false;
		bool snaplines = true;
		int snapline_pos = 0;


		int rank_type = 0;
		bool free_cam = false;
		bool ass_chams = false;
		bool speed_hack = false;
		bool fake_lag = false;
		bool chjasmss = false;

		bool god_mode = true;
		bool weak_spot = false;

		int zone_shape = 1;
		bool zone_prediction = false;
		bool player_state = false;
		bool radar = false;
		bool show_rarity = true;
		bool colors_based_on_team = true;
		bool ignore_self_esp = true;

		bool ignore_team = 0;
		bool ignore_bots = 0;
		bool ignore_knocked = 0;
		bool visibility_check = true;
		bool health_esp = false;

		bool instant_reload = false;
		bool engine_render_box = true;
		bool enable = true;

	}; m_visuals visuals_m;

	class m_world
	{
	public:
		bool enable = true;
		bool uncommon_loot = false;
		bool common_loot = false;
		bool rare_loot = false;
		bool epic_loot = false;
		bool legendary_loot = false;
		bool mythic_loot = false;
		bool draw_containers = false;
		bool draw_llamas = false;
		bool draw_supply_drops = false;
		bool draw_ammo = false;
		bool draw_chests = false;
		bool add_pickups_to_radar = false;
		bool add_chests_to_radar = false;


		bool draw_screen_ar = false;
		bool draw_screen_pumps = true;
		bool draw_screen_smgs = false;
		bool draw_screen_snipers = false;
		bool draw_screen_pistols = true;
		bool draw_screen_rpgs = false;
		bool draw_screen_explosives = false;
		bool draw_screen_bows = false;
		bool draw_screen_heals = true;
		bool draw_screen_shields = true;
		bool draw_screen_materials = true;
		bool draw_screen_misc = false;
		bool draw_screen_air_spirit = false;
		bool draw_screen_water_spirit = false;
		bool draw_screen_foodbox = false;
		bool draw_screen_suv= false;
		bool draw_screen_whiplash = false;
		bool draw_screen_motorcycle = false;

		bool draw_radar_chests;
		bool draw_radar_ammo;
		bool draw_radar_supply_drops;
		bool draw_radar_llamas;
		bool draw_radar_containers;

		bool draw_radar_ar;
		bool draw_radar_pumps;
		bool draw_radar_smgs;
		bool draw_radar_snipers;
		bool draw_radar_pistols;
		bool draw_radar_rpgs;
		bool draw_radar_explosives;
		bool draw_radar_bows;
		bool draw_radar_heals;
		bool draw_radar_shields;
		bool draw_radar_materials;
		bool draw_radar_misc;
		bool draw_radar_air_spirit = true;
		bool draw_radar_water_spirit = true;
		bool draw_radar_foodbox = true;
		bool draw_radar_suv = true;
		bool draw_radar_whiplash = true;
		bool draw_radar_motorcycle = true;
	}; m_world world_m;

	class m_colors
	{
	public:

	}; m_colors colors_m;

	class m_screen
	{
	public:
		 const int screen_width = GetSystemMetrics( 0 );
		 const int screen_height = GetSystemMetrics( 1 );

		 const int screen_center_w = screen_width / 2;
		 const int screen_center_h = screen_height / 2;
	}; m_screen screen_m;
	
	class m_menu
	{
	public:
		
	}; m_menu menu_m;

	bool vsync = true;
}; inline variables variables_m;