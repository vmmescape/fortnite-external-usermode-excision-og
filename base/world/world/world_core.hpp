#include "../../render/aimbot/aimbot.hpp"

namespace m_class
{
    class m_world_queuery : public m_class::m_aimbot_queuery
    {
    private:
        static bool is_loot_entity(const std::string& name) 
        {
            
            ADVANCED_PRINT();
            return name.find(hash_str("FortPickupAthena" )) != std::string::npos ||
                name.find(hash_str("Fort_Pickup_Creative_C" )) != std::string::npos ||
                name.find(hash_str("FortPickup" )) != std::string::npos ||
                name.find(hash_str("Tiered_Chest" )) != std::string::npos ||
                name.find(hash_str("AlwaysSpawn_NormalChest" )) != std::string::npos ||
                name.find(hash_str("AlwaysSpawn_RareChest") ) != std::string::npos ||
                name.find(hash_str("Tiered_Ammo") ) != std::string::npos ||
                name.find(hash_str("B_LinedNotebookSuppyDrop_Ocean_C" )) != std::string::npos ||
                name.find(hash_str("B_LinedNotebookSuppyDrop_Lake_C" )) != std::string::npos ||
                name.find(hash_str("Cooler_Container_C" )) != std::string::npos ||
                name.find(hash_str("Light" )) != std::string::npos ||
                name.find(hash_str("NPC_Pawn_Irwin_Simple_Sprite_Air_C")) != std::string::npos ||
                name.find(hash_str("NPC_Pawn_Irwin_Simple_Sprite_Water_C")) != std::string::npos ||
                name.find(hash_str("FoodBox_Produce_Athena_C")) != std::string::npos ||
                name.find(hash_str("Valet_BasicSUV_Vehicle_C")) != std::string::npos ||
                name.find(hash_str("Valet_SportsCar_Vehicle_C")) != std::string::npos ||
                name.find(hash_str("Motorcycle_Sport_Vehicle_C")) != std::string::npos ||
                name.find(hash_str("AthenaSupplyDrop_Llama_C" )) != std::string::npos;
        }

        enum loot_type {
            entity_loot,
            entity_chest,
            entity_ammo,
            entity_foodbox,
            entity_air_spirit,
            entity_suv,
            entity_motorcycle,
            entity_whiplash,
            entity_water_spirit,
            entity_supply_drop,
            entity_llama,
            entity_container
        };

        static bool cache_names( const std::string& name ) 
        {
            
            ADVANCED_PRINT();
            if ( !is_loot_entity( name ) ) return false;
            loot_type type = get_entity_type( name );

            return true;
        }

        static loot_type get_entity_type( const std::string& name ) 
        {
            
            ADVANCED_PRINT();
            if ( name.find(hash_str("Tiered_Chest" )) != std::string::npos || name.find(hash_str("Chest")) != std::string::npos || name.find(hash_str("AlwaysSpawn_NormalChest" )) != std::string::npos || name.find(hash_str("AlwaysSpawn_RareChest" )) != std::string::npos )
            {
                return entity_chest;
            }
            else if ( name.find(hash_str("Tiered_Ammo" )) != std::string::npos || name.find(hash_str("Ammo")) != std::string::npos)
            {
                return entity_ammo;
            }
            else if ( name.find(hash_str("B_LinedNotebookSuppyDrop_Ocean_C" )) != std::string::npos || name.find(hash_str("B_LinedNotebookSuppyDrop_Lake_C" )) != std::string::npos || name.find(hash_str("AthenaSupplyDropBalloon_Generic_C")) != std::string::npos || name.find(hash_str("B_SpecialSupplyDrop_Base_BlastBerry_C")) != std::string::npos || name.find(hash_str("SupplyDrop")) != std::string::npos)
            {
                return entity_supply_drop;
            }
            else if ( name.find(hash_str("AthenaSupplyDrop_Llama_C" )) != std::string::npos )
            {
                return entity_llama;
            }
            else if ( name.find(hash_str("Cooler_Container_C" )) != std::string::npos )
            {
                return entity_container;
            }
            else if (name.find(hash_str("NPC_Pawn_Irwin_Simple_Sprite_Air_C")) != std::string::npos)
            {
                return entity_air_spirit;
            }
            else if (name.find(hash_str("NPC_Pawn_Irwin_Simple_Sprite_Water_C")) != std::string::npos)
            {
                return entity_water_spirit;
            }
            else if (name.find(hash_str("FoodBox_Produce_Athena_C")) != std::string::npos)
            {
                return entity_foodbox;
            }
            else if (name.find(hash_str("Valet_BasicSUV_Vehicle_C")) != std::string::npos)
            {
                return entity_suv;
            }
            else if (name.find(hash_str("Valet_SportsCar_Vehicle_C")) != std::string::npos)
            {
                return entity_motorcycle;
            }
            else if (name.find(hash_str("Valet_SportsCar_Vehicle_C")) != std::string::npos)
            {
                return entity_whiplash;
            }
            return entity_loot;
        }

        static inline uintptr_t root_comp(m_class::a_fort_player_pawn* actor)
        {
            return exc->read<uintptr_t>(uintptr_t(actor) + m_e_offsets->root_component);
        }

        static inline uengine::fvector get_location( m_class::a_fort_player_pawn* actor )
        {
            uintptr_t root = root_comp( actor );
            if ( !exc->is_valid( root ) ) return { };

            return exc->read<uengine::fvector>( root + m_e_offsets->relative_location );
        }

        static std::string read_ftext_string( uintptr_t data_ptr, int length )
        {
            
            ADVANCED_PRINT();
            if (length <= 0 || length > 100 || !exc->is_valid( data_ptr ) ) 
            {
                return hash_str("Invalid");
            }

            std::unique_ptr<wchar_t[]> buffer( new wchar_t[length] );
            exc->read_array( data_ptr, ( PVOID )buffer.get( ), length * sizeof( wchar_t ) );

            std::wstring wstr_buf( buffer.get( ) );
            return std::string( wstr_buf.begin( ), wstr_buf.end( ) );
        }

        static std::string get_pickup_name( m_class::a_fort_pawn* pawn )
        {
            
            ADVANCED_PRINT();
            auto pickup_entry = pawn->pickup_entry( );
            if ( !pickup_entry ) return hash_str("No Pickup");

            auto item_name = pickup_entry->name( );
            if (!exc->is_valid(reinterpret_cast<uintptr_t>( item_name ) ) ) return hash_str("Invalid Item");

            auto f_data = item_name->f_data( );
            if ( !exc->is_valid( f_data ) ) return hash_str("Invalid Data");

            int f_length = item_name->f_length( );
            if ( f_length <= 0 || f_length > 100 ) return hash_str("Invalid Length");

            return read_ftext_string( f_data, f_length );
        }


        static e_fort_rarity get_pickup_rarity( m_class::a_fort_pawn* pawn )
        {
            
            ADVANCED_PRINT();
            auto pickup_entry = pawn->pickup_entry( );
            if ( !pickup_entry ) return { };

            uintptr_t entry_ptr = reinterpret_cast<uintptr_t>( pickup_entry );
            if ( !exc->is_valid( entry_ptr + 0xa2 ) ) return { };

            return exc->read<e_fort_rarity>( entry_ptr + 0xa2 );
        }

        static inline ImColor get_loot_color( e_fort_rarity tier )
        {
            
            ADVANCED_PRINT();
            switch ( tier )
            {
            case e_fort_rarity::common: return ImColor( 224, 224, 224, 255 );
            case e_fort_rarity::uncommon: return ImColor( 90, 169, 0, 255 );
            case e_fort_rarity::rare: return ImColor( 97, 155, 242, 255 );
            case e_fort_rarity::epic: return ImColor( 189, 63, 250, 255 );
            case e_fort_rarity::legendary: return ImColor( 202, 164, 29, 255 );
            case e_fort_rarity::mythic: return ImColor( 210, 203, 80, 255 );
            default: return ImColor( 224, 224, 224, 255 );
            }
        } 
     
        class item {
        public:
            m_class::a_fort_player_pawn* pawn;
            std::string name, pickup;
            uengine::fvector pos;
            m_class::u_scene_component* item_location;
            float distance;

            bool is_valid() const {
                return pawn && exc->is_valid(reinterpret_cast<uintptr_t>(pawn));
            }
        };

        static inline std::mutex m_w_mutex;
        static inline std::vector<item> m_e_world_cache;

    public:
        static void tick(ImDrawList* draw_list);
        static void tick();
    };

}