#include "../visuals/visuals.hpp"

namespace m_class
{
	class m_aimbot_queuery : public m_class::m_visuals_queuery
	{
	public:

		static inline auto ignore_players( ) -> bool;

		static inline auto get_hitbox() -> int;

		static auto move_x_y( uengine::fvector target_pos, bool use_close_smooth) -> void;

		static inline auto find_target( bool maintain_target, const m_class::players* current_locked ) -> m_class::players;
		
		static inline auto write_angles( uengine::fvector ) -> bool;

		static auto tick( ) -> void;

		static bool filter_players_aimbot(const m_class::players& Player) 
		{
			
			ADVANCED_PRINT();

			if (
				((variables_m.aimbot_m.ignore_team && m_class::m_e_cache.local_team_index == Player.team_index) ||
					(variables_m.aimbot_m.ignore_knocked && Player.b_is_dying) ||
					(variables_m.aimbot_m.ignore_bots && Player.user_name == hash_str("AI"))))
			{


				return false;
			}

			return true;
		}

		static auto calculate_angle(const uengine::fvector& src, const uengine::fvector& dst) -> uengine::fvector 
		{
			
			ADVANCED_PRINT();
			uengine::fvector delta = {
				dst.x - src.x,
				dst.y - src.y,
				dst.z - src.z
			};

			float hypotenuse = std::sqrt(delta.x * delta.x + delta.y * delta.y);

			uengine::fvector angles{};
			angles.x = -std::atan2(delta.z, hypotenuse) * (180.0f / static_cast<float>(M_PI)); // pitch
			angles.y = std::atan2(delta.y, delta.x) * (180.0f / static_cast<float>(M_PI));     // yaw
			angles.z = 0;

			return angles;
		}



	}; inline m_aimbot_queuery m_queuery_aimbot;
}