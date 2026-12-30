#include "visuals.hpp"
#include <set>
#pragma comment(lib, "winmm.lib")


void m_class::m_visuals_queuery::visuals()
{
	ADVANCED_PRINT();
	ImGui::PushFont(cfelllllllllll_font_esp);
	uengine::m_engine::queuery_camera();
	std::unique_lock<std::mutex> m_lock(m_mutex);
	auto draw_list = ImGui::GetBackgroundDrawList();


	char fpps[256];
	sprintf_s(fpps, (hash_str("frame (%.1f FPS)")), ImGui::GetIO().Framerate);
	ImVec2 pos(5, 20);
	draw_list->AddText(ImVec2(pos.x - 1, pos.y), IM_COL32(0, 0, 0, 255), fpps);
	draw_list->AddText(ImVec2(pos.x + 1, pos.y), IM_COL32(0, 0, 0, 255), fpps);
	draw_list->AddText(ImVec2(pos.x, pos.y - 1), IM_COL32(0, 0, 0, 255), fpps);
	draw_list->AddText(ImVec2(pos.x, pos.y + 1), IM_COL32(0, 0, 0, 255), fpps);

	draw_list->AddText(pos, IM_COL32(222, 12, 37, 255), fpps);

	for (auto& entities : m_entity::queuery::m_e_list_cache)
	{
		if (!filter_players(entities))
			continue;

		auto player_state = entities.player_state;
		if (!player_state) continue;

		auto pawn = entities.pawn_private;
		if (!pawn) continue;

		auto mesh = entities.mesh;
		if (!mesh) continue;

		uengine::fvector head = mesh->get_bones(110);
		if (head.is_zero()) continue;

		auto root_3d = mesh->get_bones(0);
		if (root_3d.is_zero()) continue;

		in_lobby = entities.game_state->is_in_lobby();

		auto distance = uengine::camera.location.distance(root_3d) / 100.0f;

		if (!in_lobby && distance >= 275)
			continue;

		if (variables_m.aimbot_m.show_fov)
		{
			draw_fov_circle();
		}

		if (variables_m.aimbot_m.close_aim_fov)
		{
			close_aim_fov();
		}

		auto head_2d = uengine::m_engine::world_to_screen(head);

		auto root_2d = uengine::m_engine::world_to_screen(root_3d);

		auto adjusted_head = uengine::m_engine::world_to_screen({ head.x,head.y,head.z + 15 });

		bool b_is_visible = { };

		ImColor i_color = { };


		if (variables_m.visuals_m.visibility_check)
		{
			b_is_visible = mesh->is_visible(uintptr_t(m_e_cache.uworld));
		}


		if (variables_m.visuals_m.visible_check)
		{
			i_color = b_is_visible ? m_class::m_visuals_queuery::visible_color : m_class::m_visuals_queuery::invisible_color;
		}

		if (variables_m.visuals_m.colors_based_on_team)
		{
			i_color = get_team_color(entities.team_index, b_is_visible);
		}

		auto head_height = std::abs(adjusted_head.y - root_2d.y);

		auto box_width = head_height
			* 0.5f;


		if (variables_m.visuals_m.bounds)
		{
			const std::vector<int> indicies = { 110, 71, 78, 72, 79, 83, 76, 9, 38, 33, 62 };
			std::vector<uengine::fvector2d> bone_screen_coords;
			bone_screen_coords.reserve(indicies.size());

			for (int index : indicies)
			{
				auto position = mesh->get_bones(index);
				bone_screen_coords.push_back(uengine::m_engine::world_to_screen(position));
			}

			if (!bone_screen_coords.empty())
			{
				auto [min_x, max_x] = std::minmax_element(
					bone_screen_coords.begin(), bone_screen_coords.end(),
					[](const auto& a, const auto& b) { return a.x < b.x; });
				auto [min_y, max_y] = std::minmax_element(
					bone_screen_coords.begin(), bone_screen_coords.end(),
					[](const auto& a, const auto& b) { return a.y < b.y; });
				const auto box_height = max_y->y - min_y->y;
				const auto box_width = max_x->x - min_x->x;
				if (box_height > 2 && box_width > 1 &&
					box_height < 4000 && box_width < 4000) {
					float distance_scale = max(0.1f, 1.0f - (distance / 500.0f));
					const auto width = box_width * (0.175f * distance_scale);
					const auto top = box_height * (0.125f * distance_scale);
					const auto bottom = box_height * (0.05f * distance_scale);


					float box_left = min_x->x - width;
					float box_top = min_y->y - top;
					float box_right = box_left + box_width + (width * 2);
					float box_bottom = box_top + box_height + top + bottom;
					float alpha_value = max(0.3f, 1.0f - (distance / 500.0f));
					float center_x = box_left + (box_right - box_left) * 0.5f;
					float draw_y = box_top - 15.0f;


					if (variables_m.visuals_m.enable)
					{
						if (variables_m.visuals_m.box)
						{
							switch (variables_m.visuals_m.box_type)
							{
							case 0:
								m_class::m_drawing::draw_rect(draw_list, box_left, box_top, box_width + (width * 2), box_height + top + bottom, i_color, max(1, 2 * distance_scale));
								break;
							case 1:
								m_class::m_drawing::draw_rect_filled(draw_list, box_left, box_top, box_width + (width * 2), box_height + top + bottom, i_color, max(1, 2 * distance_scale));
								break;
							}
						}

						ImColor text_color = ImColor(255, 255, 255);

						if (variables_m.visuals_m.username)
						{
							m_class::m_drawing::text(draw_list, center_x, draw_y, m_class::m_visuals_queuery::username_color, entities.user_name.c_str(), distance);
						}

						if (variables_m.visuals_m.kills)
						{
							std::int32_t kills = entities.kill_score;

							std::string kills_text = hash_str("Kills");

							switch (variables_m.visuals_m.kills_text)
							{
							case 0: kills_text = hash_str("Kills: "); break;
							case 1: kills_text = hash_str("K: "); break;
							case 2: kills_text = hash_str(""); break;
							}

							std::string kills_display = kills_text + std::to_string(kills);

							auto kill_size = ImGui::CalcTextSize(kills_display.c_str());

							float kill_x = box_right + 5.0f;
							float kill_y = box_top;

							m_class::m_drawing::text(draw_list, kill_x, kill_y, m_class::m_visuals_queuery::kills_color, kills_display.c_str(), distance);
						}


						if (variables_m.visuals_m.rank)
						{
							std::string rank_type = get_rank(entities.rank_progress);

							ImVec2 text = ImGui::CalcTextSize(rank_type.c_str());

							float name_x = box_left + (box_right - box_left) * 0.5f - text.x * 0.5f;
							float name_y = box_top - 30;

							m_class::m_drawing::text(draw_list, name_x, name_y, m_class::m_visuals_queuery::get_rank_color(entities.rank_progress), rank_type.c_str(), 1);
						}

						if (variables_m.visuals_m.snaplines)
						{
							ImVec2 snapline_pos = ImVec2(variables_m.screen_m.screen_width / 2, 0); //top
							ImVec2 snapline_pos1 = ImVec2(variables_m.screen_m.screen_width / 2, variables_m.screen_m.screen_height / 2); //center
							ImVec2 snapline_pos2 = ImVec2(variables_m.screen_m.screen_width / 2, variables_m.screen_m.screen_height); //below
							switch (variables_m.visuals_m.snapline_pos)
							{
							case 0: //top
								ImGui::GetBackgroundDrawList()->AddLine(ImVec2(head_2d.x, head_2d.y), snapline_pos, ImColor(255, 255, 255, 255), 1);
								break;
							case 1:
								ImGui::GetBackgroundDrawList()->AddLine(ImVec2(head_2d.x, head_2d.y), snapline_pos1, ImColor(255, 255, 255, 255), 1);
								break;
							case 2:
								ImGui::GetBackgroundDrawList()->AddLine(ImVec2(root_2d.x, root_2d.y), snapline_pos2, ImColor(255, 255, 255, 255), 1);
								break;
							}

						}

						if (variables_m.visuals_m.platform)
						{
							/*m_class::m_drawing::draw_centered_scaled_text( draw_list, box_left + (box_right - box_left) * 0.5f, box_bottom + 20, text_color, entities.platform.c_str(), distance);*/
							m_class::m_drawing::text(draw_list, center_x, draw_y - 40, m_class::m_visuals_queuery::platform_color, entities.platform.c_str(), distance);
						}

						if (variables_m.visuals_m.level)
						{
							std::int32_t level = entities.season_level;
							std::string level_text = hash_str("Level: ");

							switch (variables_m.visuals_m.level_text)
							{
							case 0:
								level_text = hash_str("Level: ");
								break;
							case 1:
								level_text = hash_str("Lvl: ");
								break;
							case 2:
								level_text = hash_str("L: ");
								break;
							case 3:
								level_text = hash_str("");
								break;
							}

							std::string level_display = level_text + std::to_string(level);

							auto level_size = ImGui::CalcTextSize(level_display.c_str());

							float level_x = box_right + 5.0f;
							float level_y = box_top + 15.0f;

							m_class::m_drawing::text(draw_list, level_x, level_y, m_class::m_visuals_queuery::level_color, level_display.c_str(), distance);
						}

						if (variables_m.visuals_m.distance)
						{
							std::string distance_text = std::format("({:.0f}m)", distance);
							m_class::m_drawing::text(draw_list, box_left + (box_right - box_left) * 0.5f, box_bottom + 5, text_color, distance_text.c_str(), distance);
						}

						if (variables_m.visuals_m.skeleton)
						{
							for (auto& [b1, b2] : m_class::m_visuals_queuery::bone_pairs)
							{
								auto p1 = uengine::m_engine::world_to_screen(mesh->get_bones(b1));
								auto p2 = uengine::m_engine::world_to_screen(mesh->get_bones(b2));
								draw_list->AddLine(ImVec2(p1.x, p1.y), ImVec2(p2.x, p2.y), i_color, 1.6f);
							}
						}

						if (variables_m.visuals_m.spectators)
						{
							
						}
						bool should_disable = false;

						if (variables_m.aimbot_m.disable_spectator && !m_class::m_e_cache.spectator_list.empty())
						{
							should_disable = true;
						}

						if (variables_m.aimbot_m.disable_building)
						{
							e_fort_building_state building_state = m_e_cache.acknowledged_pawn->building_state();
							if (building_state != e_fort_building_state::none)
							{
								should_disable = true;
							}
						}

						if (variables_m.aimbot_m.disable_pickaxe && m_entity::entity_queuery->local_weapon == hash_str("Pickaxe"))
						{
							should_disable = true;
						}

						variables_m.aimbot_m.aimbot = !should_disable;


						if (variables_m.visuals_m.building_state)
						{
							/*e_fort_building_state building_state = pawn->building_state();

							if (building_state != e_fort_building_state::none)
							{
								const char* state_text = hash_str(" ");
								ImU32 state_color = IM_COL32(100, 220, 255, 255);

								switch (building_state)
								{
								case e_fort_building_state::building:
									state_text = hash_str("[Building]");
									break;
								case e_fort_building_state::editing:
									state_text = hash_str("[Editing]");
									break;
								default:
									break;
								}

								auto text_size = m_class::m_drawing::text(state_text, distance);
								float text_x = center_x - text_size.x * 0.5f;
								m_class::m_drawing::text(draw_list, text_x, draw_y - 15.0f, m_class::m_visuals_queuery::bstate_color, state_text, distance);
							}*/
						}

						if (variables_m.visuals_m.player_state)
						{
							const char* state_text = hash_str(" ");
							ImU32 state_color = IM_COL32(100, 220, 255, 255);

							if (entities.vehicle) {
								state_text = hash_str("[Driving]");
							}
							else if (entities.b_is_skydiving) {
								state_text = hash_str("[Skydiving]");
							}
							else if (entities.b_is_sliding) {
								state_text = hash_str("[Sliding]");
							}
							else if (entities.b_is_targeting) {
								state_text = hash_str("[Targeting]");
							}
							else if (entities.b_is_crouched) {
								state_text = hash_str("[Crouching]");
							}
							else {
								switch (entities.movement_mode) {
								case e_movement_mode::walking:
									state_text = hash_str("[Walking]");
									break;
								case e_movement_mode::falling:
									state_text = hash_str("[Jumping]");
									break;
								case e_movement_mode::swimming:
									state_text = hash_str("[Swimming]");
									break;
								case e_movement_mode::flying:
									state_text = hash_str("[Flying]");
									break;
								default:
									state_text = hash_str("");
									break;
								}
							}

							auto text_size = m_class::m_drawing::calc_scaled_text_size(state_text, distance);
							float text_x = center_x - text_size.x * 0.5f;
							m_class::m_drawing::text(draw_list, box_left + (box_right - box_left) * 0.5f, box_bottom + 40, m_class::m_visuals_queuery::player_state_color, state_text, distance);
						}

						if (variables_m.visuals_m.draw_weapon)
						{

							e_fort_rarity tier = m_class::m_visuals_queuery::get_weapon_rarity(pawn);

							if (variables_m.visuals_m.show_rarity)
							{
								m_class::m_visuals_queuery::weapon_color = m_class::m_visuals_queuery::get_weapon_color(tier);
							}


							std::string ammo_display = std::format("{} [{}]", entities.weapon_name, entities.ammo_count);

							m_class::m_drawing::text(draw_list, box_left + (box_right - box_left) * 0.5f, box_bottom + 20, m_class::m_visuals_queuery::weapon_color, ammo_display.c_str(), distance);
						}
					}
					
				}
			}
		}
	}
	ImGui::PopFont();
	m_lock.unlock();
}