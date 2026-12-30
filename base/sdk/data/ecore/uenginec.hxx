#include <cstdint>
#include "../entities_data.hpp"

namespace uengine
{
	class m_engine
	{
	public:
		static auto get_view_state( ) -> std::uintptr_t;

		static auto queuery_camera( ) -> void;

		static auto get_bone_index( int bone_id, std::uintptr_t ptr, uengine::ftransform component_to_world) -> uengine::fvector;

		static auto world_to_screen(uengine::fvector world_location ) -> uengine::fvector2d;

	}; inline m_engine engine_m;
}