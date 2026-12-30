#include "aimbot.hpp"

uintptr_t NetConnection_Offset = 0x520;
uintptr_t RotationInput_Offset = NetConnection_Offset + sizeof(uintptr_t);


enum class target_mode {
	crosshair,
	distance
};

auto m_class::m_aimbot_queuery::write_angles( uengine::fvector pos ) -> bool
{
	
	ADVANCED_PRINT();
	return exc->write<uengine::fvector>( uintptr_t( m_class::m_e_cache.player_controller ) + RotationInput_Offset, pos );
};

inline bool pass_hitchance(int hitchance_percent)
{
	
	ADVANCED_PRINT();
	static std::random_device rd;
	static std::mt19937 gen(rd());
	std::uniform_int_distribution<> dist(1, 100);
	return dist(gen) <= hitchance_percent;
}

inline float random_offset(float min, float max)
{
	
	ADVANCED_PRINT();
	static std::random_device rd;
	static std::mt19937 gen(rd());
	std::uniform_real_distribution<float> dist(min, max);
	return dist(gen);
}

uengine::frotator clamp_angle(uengine::frotator start_rotation, uengine::frotator end_rotation, float smoothing) {
	uengine::frotator return_val = end_rotation;

	return_val.pitch -= start_rotation.pitch;
	return_val.yaw -= start_rotation.yaw;

	if (return_val.yaw < -180.0f)
		return_val.yaw += 360.0f;

	if (return_val.yaw > 180.0f)
		return_val.yaw -= 360.0f;

	if (return_val.pitch < -74.0f)
		return_val.pitch = -74.0f;

	if (return_val.pitch > 74.0f)
		return_val.pitch = 74.0f;

	return_val.pitch = (return_val.pitch / smoothing) + start_rotation.pitch;
	return_val.yaw = (return_val.yaw / smoothing) + start_rotation.yaw;

	if (return_val.yaw < -180.0f)
		return_val.yaw += 360.0f;

	if (return_val.yaw > 180.0f)
		return_val.yaw -= 360.0f;

	if (return_val.pitch < -74.0f)
		return_val.pitch = -74.0f;

	if (return_val.pitch > 74.0f)
		return_val.pitch = 74.0f;

	return return_val;
}

uengine::frotator find_look_at_rotation( uengine::fvector& start, uengine::fvector& target ) {
	uengine::fvector direction = target - start;
	direction = direction / std::sqrt( direction.length( ) );

	double yaw = std::atan2( direction.y, direction.x ) * (180.0 / std::numbers::pi );
	double pitch = std::atan2( direction.z, std::sqrt( direction.x * direction.x + direction.y * direction. y) ) * ( 180.0 / std::numbers::pi );

	return uengine::frotator( pitch, yaw, 0.0 );
}


auto m_class::m_aimbot_queuery::move_x_y(uengine::fvector target_pos, bool use_close_smooth) -> void
{
	ADVANCED_PRINT();

	const uengine::fvector2d center =
	{
		static_cast<double>(variables_m.screen_m.screen_center_w),
		static_cast<double>(variables_m.screen_m.screen_center_h)
	};

	float smoothness = use_close_smooth ? variables_m.aimbot_m.close_fov_smoothness : variables_m.aimbot_m.smoothness;

	if (variables_m.aimbot_m.change_smooth_spectators && !m_class::m_e_cache.spectator_list.empty())
	{
		smoothness = variables_m.aimbot_m.spectator_smoothness;
	}

	auto aim_rotation = find_look_at_rotation( uengine::camera.location, target_pos );

	if (smoothness > 1.0f)
	{
		aim_rotation = clamp_angle(uengine::camera.rotation, aim_rotation, smoothness);
	}

	aim_rotation.pitch -= uengine::camera.rotation.pitch;
	aim_rotation.yaw -= uengine::camera.rotation.yaw;

	aim_rotation.normalize();

	if (std::abs(aim_rotation.pitch) > 0.68f)
	{
		auto scale_factor_pitch = 0.68f / std::abs(aim_rotation.pitch);
		aim_rotation.pitch *= scale_factor_pitch;
	}

	if (std::abs(aim_rotation.yaw) > 0.68f)
	{
		auto scale_factor_yaw = 0.68f / std::abs(aim_rotation.yaw);
		aim_rotation.yaw *= scale_factor_yaw;
	}
		
	
}
auto m_class::m_aimbot_queuery::get_hitbox( ) -> int
{
	
	ADVANCED_PRINT();
    if ( variables_m.aimbot_m.randomize ) 
    {
        srand( ( unsigned )time( NULL ) );

        int random_hitbox = ( rand( ) % 4);

        switch ( random_hitbox )
        {
        case 0:
            variables_m.aimbot_m.hitbox = 110;
            break;
        case 1:
            variables_m.aimbot_m.hitbox = 67;
            break;
        case 2:
            variables_m.aimbot_m.hitbox = 66;
            break;
        case 3:
            variables_m.aimbot_m.hitbox = 2;
            break;
        }
    }
    else {
        switch (variables_m.aimbot_m.hitbox) 
		{
        case 0:
            return 110;
        case 1:
            return 67;
        case 2:
            return 66;
        case 3:
            return 2;
        case 4: {
            int ClosestBoneID = -1;
            double ClosestBoneDistance = DBL_MAX;

            for (int BoneID = 0; BoneID <= 110; ++BoneID) {
                uengine::fvector HeadBoneOutput = m_class::m_e_cache.mesh->get_bones(110);

                double DX = HeadBoneOutput.x - (variables_m.screen_m.screen_center_w);
                double DY = HeadBoneOutput.y - (variables_m.screen_m.screen_center_h);
                double DistanceToScreen = sqrtf(DX * DX + DY * DY);

                if (DistanceToScreen < ClosestBoneDistance) {
                    ClosestBoneID = BoneID;
                    ClosestBoneDistance = DistanceToScreen;
                }
            }

            if (ClosestBoneID != -1) {
                variables_m.aimbot_m.hitbox = ClosestBoneID;
            }

            break;
        }
        }
    }

    return 0;
}

auto m_class::m_aimbot_queuery::find_target(bool maintain_target, const m_class::players* current_locked) -> m_class::players
{
	
	ADVANCED_PRINT();
	m_class::players best_target{ };
	m_class::players best_close_target{ };

	float closest_fov = FLT_MAX;
	float closest_distance = FLT_MAX;
	float closest_close_fov = FLT_MAX;
	float closest_close_distance = FLT_MAX;

	const float max_fov = (variables_m.aimbot_m.fov * variables_m.screen_m.screen_center_w / uengine::camera.field_of_view) / 10.0f;
	const float close_fov = (variables_m.aimbot_m.close_fov * variables_m.screen_m.screen_center_w / uengine::camera.field_of_view) / 10.0f;
	const float close_distance_limit = variables_m.aimbot_m.close_fov_distance;

	const uengine::fvector2d screen_center = {
		static_cast<double>(variables_m.screen_m.screen_center_w),
		static_cast<double>(variables_m.screen_m.screen_center_h)
	};

	for (const auto& entity : m_entity::queuery::m_e_list_cache) {
		if (!entity.pawn_private || !entity.player_state || !entity.mesh)
			continue;

		if ( !filter_players_aimbot( entity ) )
			continue;

		if ( variables_m.aimbot_m.visibility_check )
		{
			bool visible = entity.mesh->is_visible( uintptr_t( m_e_cache.uworld ) );
			if ( !visible )
				continue;
		}


		auto head_pos_3d = entity.mesh->get_bones(110);
		auto head_pos_2d = uengine::m_engine::world_to_screen(head_pos_3d);

		float dx = head_pos_2d.x - screen_center.x;
		float dy = head_pos_2d.y - screen_center.y;
		float fov = std::sqrt(dx * dx + dy * dy);

		float distance = uengine::camera.location.distance(head_pos_3d) * 0.01f;

		if (variables_m.aimbot_m.close_aim && fov < close_fov && distance < close_distance_limit) {
			if (fov < closest_close_fov) {
				closest_close_fov = fov;
				closest_close_distance = distance;
				best_close_target = entity;
			}
		}

		if (fov < max_fov) {
			bool is_better = false;

			switch (variables_m.aimbot_m.target_mode) {
				case int(target_mode::crosshair) : is_better = fov < closest_fov; break;
					case int(target_mode::distance) : is_better = distance < closest_distance; break;
					default: is_better = fov < closest_fov; break;
			}

			if (is_better) {
				closest_fov = fov;
				closest_distance = distance;
				best_target = entity;
			}
		}
	}

	return best_close_target.pawn_private ? best_close_target : best_target;
}

auto m_class::m_aimbot_queuery::tick( ) -> void
{
	static m_class::players locked_target{ };
	static bool is_key_pressed = false;
	static std::chrono::steady_clock::time_point last_target_switch = std::chrono::steady_clock::now( );
	
	ADVANCED_PRINT();
	for ( ;; ) 
	{
		variables_m.aimbot_m.aimkey = GetAsyncKeyState( VK_LSHIFT ) & 0x8000; //VK_LSHIFT //VK_RBUTTON
		
		if ( variables_m.aimbot_m.aimbot ) 
		{
			if ( variables_m.aimbot_m.aimkey )
			{
				if ( !is_key_pressed ) 
				{
					locked_target = { };
					is_key_pressed = true;
				}
				
				auto current_target = m_class::m_aimbot_queuery::find_target( true, &locked_target );
				
				if ( current_target.pawn_private && current_target.mesh ) 
				{
					if ( !locked_target.pawn_private ) 
					{
						locked_target = current_target;
					}
					
					auto target_bone = m_class::m_aimbot_queuery::get_hitbox( );
					auto bone_pos = locked_target.mesh->get_bones( target_bone );
					auto screen_pos = uengine::m_engine::world_to_screen( bone_pos );
					const float distance = uengine::camera.location.distance(bone_pos) * 0.01f;


					bool in_close_range = false;
					if ( variables_m.aimbot_m.close_aim ) {
						float dx = screen_pos.x - variables_m.screen_m.screen_center_w;
						float dy = screen_pos.y - variables_m.screen_m.screen_center_h;
						float fov = std::sqrt(dx * dx + dy * dy);

						if ( fov < variables_m.aimbot_m.close_fov && distance < variables_m.aimbot_m.close_fov_distance ) {
							in_close_range = true;
						}
					}

					int hitchance = variables_m.aimbot_m.hit_chance_acc;

					if ( !pass_hitchance( hitchance ) )
					{
						float max_offset = 30.0f;
						bone_pos.x += random_offset(-max_offset, max_offset);
						bone_pos.y += random_offset(-max_offset, max_offset);
					}

					m_class::m_aimbot_queuery::move_x_y( bone_pos, in_close_range );

				}
			} 
			else 
			{
				if ( is_key_pressed ) 
				{
					locked_target = { };
					is_key_pressed = false;
				}
			}
		}
		
		std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );
	}
}