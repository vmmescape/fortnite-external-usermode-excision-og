#pragma once
#include <vector>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include "../../../base/sdk/data/ecore/uenginec.hxx"

namespace m_entity {
	class queuery {
	private:
		static inline std::mutex mutex;
		static inline std::vector<m_class::players> m_list_cache;
		static inline std::unordered_map<std::uintptr_t, std::string> m_e_cached_names;

	public:
		static inline  std::vector<m_class::players> m_e_list_cache;
		static inline std::mutex m_e_list_cache_mutex;
		static inline void reset() {
			std::scoped_lock lock(m_e_list_cache_mutex);
			m_e_list_cache.clear();
			m_e_cached_names.clear();
		}
		static inline void queuery_world(const m_class::u_world& world);
		static void execute();
		static inline std::optional<m_class::players> process_player(const auto player_state);
		static inline void get_weapon(m_class::a_fort_weapon* weapon, m_class::players& player_data);
		static inline void get_state(m_class::players& player_data);
		static inline void queuery_actors();
		static inline std::string local_weapon;
		static inline e_fort_rarity local_tier;
	};

	inline auto entity_queuery = std::make_unique<queuery>();
}  

