#include <iostream>
#include <vector>
#include <thread>
#include <future>
#include <mutex>
#include <unordered_map>
#include <chrono>
#include <atomic>
#include <memory>
#include <stdexcept>
#include "core/engine/engine.hpp"
#include "core/struct/offsets.hpp"
#include <unordered_set>
#include "core/struct/enumeration.hpp"
#define queuery(type, name, offset) type name() { return exc->read<type>( reinterpret_cast<uint64_t>( this ) + offset ); } 
#define queuery_bit(Bit, Name, Offset) bool Name( ) { return bool( exc->read<char>( reinterpret_cast<uint64_t>( this ) + Offset) & (1 << Bit)); }
#define apply_member(type, name, offset) void name( type val ) { exc->write<type>( reinterpret_cast<uint64_t>( this ) + offset, val); }

bool in_lobby = false;

namespace d3dmatrix
{
	struct FTransform
	{
		uengine::fplane rot;
		uengine::fvector translation;
		char    pad[8];
		uengine::fvector scale;

		inline D3DMATRIX ToMatrixWithScale()
		{
			
			ADVANCED_PRINT();
			uengine::fvector AdjustedScale
			(
				(scale.x == 0.0) ? 1.0 : scale.x,
				(scale.y == 0.0) ? 1.0 : scale.y,
				(scale.z == 0.0) ? 1.0 : scale.z
			);
			D3DMATRIX m;
			m._41 = translation.x;
			m._42 = translation.y;
			m._43 = translation.z;

			double x2 = rot.x + rot.x;
			double y2 = rot.y + rot.y;
			double z2 = rot.z + rot.z;

			double xx2 = rot.x * x2;
			double yy2 = rot.y * y2;
			double zz2 = rot.z * z2;
			m._11 = (1.0f - (yy2 + zz2)) * AdjustedScale.x;
			m._22 = (1.0f - (xx2 + zz2)) * AdjustedScale.y;
			m._33 = (1.0f - (xx2 + yy2)) * AdjustedScale.z;

			double yz2 = rot.y * z2;
			double wx2 = rot.w * x2;
			m._32 = (yz2 - wx2) * AdjustedScale.z;
			m._23 = (yz2 + wx2) * AdjustedScale.y;

			double xy2 = rot.x * y2;
			double wz2 = rot.w * z2;
			m._21 = (xy2 - wz2) * AdjustedScale.y;
			m._12 = (xy2 + wz2) * AdjustedScale.x;

			double xz2 = rot.x * z2;
			double wy2 = rot.w * y2;
			m._31 = (xz2 + wy2) * AdjustedScale.z;
			m._13 = (xz2 - wy2) * AdjustedScale.x;

			m._14 = 0.0f;
			m._24 = 0.0f;
			m._34 = 0.0f;
			m._44 = 1.0f;

			return m;
		}
	};

	inline D3DMATRIX MatrixMultiplication(D3DMATRIX pM1, D3DMATRIX pM2)
	{
		
		ADVANCED_PRINT();
		D3DMATRIX pOut;
		pOut._11 = pM1._11 * pM2._11 + pM1._12 * pM2._21 + pM1._13 * pM2._31 + pM1._14 * pM2._41;
		pOut._12 = pM1._11 * pM2._12 + pM1._12 * pM2._22 + pM1._13 * pM2._32 + pM1._14 * pM2._42;
		pOut._13 = pM1._11 * pM2._13 + pM1._12 * pM2._23 + pM1._13 * pM2._33 + pM1._14 * pM2._43;
		pOut._14 = pM1._11 * pM2._14 + pM1._12 * pM2._24 + pM1._13 * pM2._34 + pM1._14 * pM2._44;
		pOut._21 = pM1._21 * pM2._11 + pM1._22 * pM2._21 + pM1._23 * pM2._31 + pM1._24 * pM2._41;
		pOut._22 = pM1._21 * pM2._12 + pM1._22 * pM2._22 + pM1._23 * pM2._32 + pM1._24 * pM2._42;
		pOut._23 = pM1._21 * pM2._13 + pM1._22 * pM2._23 + pM1._23 * pM2._33 + pM1._24 * pM2._43;
		pOut._24 = pM1._21 * pM2._14 + pM1._22 * pM2._24 + pM1._23 * pM2._34 + pM1._24 * pM2._44;
		pOut._31 = pM1._31 * pM2._11 + pM1._32 * pM2._21 + pM1._33 * pM2._31 + pM1._34 * pM2._41;
		pOut._32 = pM1._31 * pM2._12 + pM1._32 * pM2._22 + pM1._33 * pM2._32 + pM1._34 * pM2._42;
		pOut._33 = pM1._31 * pM2._13 + pM1._32 * pM2._23 + pM1._33 * pM2._33 + pM1._34 * pM2._43;
		pOut._34 = pM1._31 * pM2._14 + pM1._32 * pM2._24 + pM1._33 * pM2._34 + pM1._34 * pM2._44;
		pOut._41 = pM1._41 * pM2._11 + pM1._42 * pM2._21 + pM1._43 * pM2._31 + pM1._44 * pM2._41;
		pOut._42 = pM1._41 * pM2._12 + pM1._42 * pM2._22 + pM1._43 * pM2._32 + pM1._44 * pM2._42;
		pOut._43 = pM1._41 * pM2._13 + pM1._42 * pM2._23 + pM1._43 * pM2._33 + pM1._44 * pM2._43;
		pOut._44 = pM1._41 * pM2._14 + pM1._42 * pM2._24 + pM1._43 * pM2._34 + pM1._44 * pM2._44;

		return pOut;
	}

	inline D3DMATRIX Matrix(uengine::fvector rot, uengine::fvector origin = uengine::fvector(0, 0, 0))
	{
		
		ADVANCED_PRINT();
		float radPitch = (rot.x * float(M_PI) / 180.f);
		float radYaw = (rot.y * float(M_PI) / 180.f);
		float radRoll = (rot.z * float(M_PI) / 180.f);

		float SP = sinf(radPitch);
		float CP = cosf(radPitch);
		float SY = sinf(radYaw);
		float CY = cosf(radYaw);
		float SR = sinf(radRoll);
		float CR = cosf(radRoll);

		D3DMATRIX matrix;
		matrix.m[0][0] = CP * CY;
		matrix.m[0][1] = CP * SY;
		matrix.m[0][2] = SP;
		matrix.m[0][3] = 0.f;

		matrix.m[1][0] = SR * SP * CY - CR * SY;
		matrix.m[1][1] = SR * SP * SY + CR * CY;
		matrix.m[1][2] = -SR * CP;
		matrix.m[1][3] = 0.f;

		matrix.m[2][0] = -(CR * SP * CY + SR * SY);
		matrix.m[2][1] = CY * SR - CR * SP * SY;
		matrix.m[2][2] = CR * CP;
		matrix.m[2][3] = 0.f;

		matrix.m[3][0] = origin.x;
		matrix.m[3][1] = origin.y;
		matrix.m[3][2] = origin.z;
		matrix.m[3][3] = 1.f;

		return matrix;
	}
}


inline D3DMATRIX MatrixMultiplication1(D3DMATRIX pM1, D3DMATRIX pM2)
{
	
	ADVANCED_PRINT();
	D3DMATRIX pOut;
	pOut._11 = pM1._11 * pM2._11 + pM1._12 * pM2._21 + pM1._13 * pM2._31 + pM1._14 * pM2._41;
	pOut._12 = pM1._11 * pM2._12 + pM1._12 * pM2._22 + pM1._13 * pM2._32 + pM1._14 * pM2._42;
	pOut._13 = pM1._11 * pM2._13 + pM1._12 * pM2._23 + pM1._13 * pM2._33 + pM1._14 * pM2._43;
	pOut._14 = pM1._11 * pM2._14 + pM1._12 * pM2._24 + pM1._13 * pM2._34 + pM1._14 * pM2._44;
	pOut._21 = pM1._21 * pM2._11 + pM1._22 * pM2._21 + pM1._23 * pM2._31 + pM1._24 * pM2._41;
	pOut._22 = pM1._21 * pM2._12 + pM1._22 * pM2._22 + pM1._23 * pM2._32 + pM1._24 * pM2._42;
	pOut._23 = pM1._21 * pM2._13 + pM1._22 * pM2._23 + pM1._23 * pM2._33 + pM1._24 * pM2._43;
	pOut._24 = pM1._21 * pM2._14 + pM1._22 * pM2._24 + pM1._23 * pM2._34 + pM1._24 * pM2._44;
	pOut._31 = pM1._31 * pM2._11 + pM1._32 * pM2._21 + pM1._33 * pM2._31 + pM1._34 * pM2._41;
	pOut._32 = pM1._31 * pM2._12 + pM1._32 * pM2._22 + pM1._33 * pM2._32 + pM1._34 * pM2._42;
	pOut._33 = pM1._31 * pM2._13 + pM1._32 * pM2._23 + pM1._33 * pM2._33 + pM1._34 * pM2._43;
	pOut._34 = pM1._31 * pM2._14 + pM1._32 * pM2._24 + pM1._33 * pM2._34 + pM1._34 * pM2._44;
	pOut._41 = pM1._41 * pM2._11 + pM1._42 * pM2._21 + pM1._43 * pM2._31 + pM1._44 * pM2._41;
	pOut._42 = pM1._41 * pM2._12 + pM1._42 * pM2._22 + pM1._43 * pM2._32 + pM1._44 * pM2._42;
	pOut._43 = pM1._41 * pM2._13 + pM1._42 * pM2._23 + pM1._43 * pM2._33 + pM1._44 * pM2._43;
	pOut._44 = pM1._41 * pM2._14 + pM1._42 * pM2._24 + pM1._43 * pM2._34 + pM1._44 * pM2._44;

	return pOut;
}

namespace m_class {
	static inline std::string get_rank(int32_t Tier)
	{
		
		ADVANCED_PRINT();
		if (Tier == 0)
			return std::string(hash_str("Bronze 1"));
		else if (Tier == 1)
			return std::string(hash_str("Bronze 2"));
		else if (Tier == 2)
			return std::string(hash_str("Bronze 3"));
		else if (Tier == 3)
			return std::string(hash_str("Silver 1"));
		else if (Tier == 4)
			return std::string(hash_str("Silver 2"));
		else if (Tier == 5)
			return std::string(hash_str("Silver 3"));
		else if (Tier == 6)
			return std::string(hash_str("Gold 1"));
		else if (Tier == 7)
			return std::string(hash_str("Gold 2"));
		else if (Tier == 8)
			return std::string(hash_str("Gold 3"));
		else if (Tier == 9)
			return std::string(hash_str("Platinum 1"));
		else if (Tier == 10)
			return std::string(hash_str("Platinum 2"));
		else if (Tier == 11)
			return std::string(hash_str("Platinum 3"));
		else if (Tier == 12)
			return std::string(hash_str("Diamond 1"));
		else if (Tier == 13)
			return std::string(hash_str("Diamond 2"));
		else if (Tier == 14)
			return std::string(hash_str("Diamond 3"));
		else if (Tier == 15)
			return std::string(hash_str("Elite"));
		else if (Tier == 16)
			return std::string(hash_str("Champion"));
		else if (Tier == 17)
			return std::string(hash_str("Unreal"));
		else
			return std::string(hash_str("Unranked"));

	}
	/*inline std::string get_rank(int32_t tier)
	{
		static const std::unordered_map<int32_t, std::string> rank_map = {
			{ 0, "Bronze 1" }, { 1, "Bronze 2" }, { 2, "Bronze 3" },
			{ 3, "Silver 1" }, { 4, "Silver 2" }, { 5, "Silver 3" },
			{ 6, "Gold 1" },   { 7, "Gold 2" },   { 8, "Gold 3" },
			{ 9, "Platinum 1" }, { 10, "Platinum 2" }, { 11, "Platinum 3" },
			{ 12, "Diamond 1" }, { 13, "Diamond 2" }, { 14, "Diamond 3" },
			{ 15, "Elite" }, { 16, "Champion" }, { 17, "Unreal" }
		};

		auto it = rank_map.find(tier);
		if (it != rank_map.end())
			return it->second;
		return "Unranked";
	}*/

	enum class e_fort_building_state : uint8_t {
		building = 0,
		editing = 1,
		none = 2,
		EFortBuildingState__EFortBuildingState_MAX = 3
	};



	enum class e_fort_item_type : std::uint8_t {
		WorldItem = 0,
		Ammo = 1,
		Badge = 2,
		BackpackPickup = 3,
		BuildingPiece = 4,
		CharacterPart = 5,
		Consumable = 6,
		Deco = 7,
		EditTool = 8,
		Ingredient = 9,
		ItemCache = 10,
		Food = 11,
		Gadget = 12,
		AthenaGadget = 13,
		HomebaseGadget = 14,
		BattleLabDevice = 15,
		SpyTechPerk = 16,
		HeroAbility = 17,
		MissionItem = 18,
		Trap = 19,
		MultiItem = 20,
		Weapon = 21,
		WeaponMelee = 22,
		WeaponRanged = 23,
		WeaponHarvest = 24,
		WeaponCreativePhone = 25,
		WeaponMod = 26,
		WorldResource = 27,
		CreativeUserPrefab = 28,
		CreativePlayset = 29,
		Vehicle = 30,
		Npc = 31,
		PlayerAugment = 32,
		AccountItem = 33,
		AccountResource = 34,
		CollectedResource = 35,
		Alteration = 36,
		CardPack = 37,
		Currency = 38,
		Hero = 39,
		Schematic = 40,
		Worker = 41,
		TeamPerk = 42,
		PlayerTech = 43,
		Token = 44,
		DailyRewardScheduleToken = 45,
		CodeToken = 46,
		Stat = 47,
		Buff = 48,
		BuffCredit = 49,
		Quest = 50,
		Accolades = 51,
		FriendChest = 52,
		MedalsPunchCard = 53,
		RepeatableDailiesCard = 54,
		ChallengeBundle = 55,
		ChallengeBundleSchedule = 56,
		ChallengeBundleCompletionToken = 57,
		GameplayModifier = 58,
		Outpost = 59,
		HomebaseNode = 60,
		Defender = 61,
		ConversionControl = 62,
		DeployableBaseCloudSave = 63,
		ConsumableAccountItem = 64,
		Quota = 65,
		Expedition = 66,
		HomebaseBannerIcon = 67,
		HomebaseBannerColor = 68,
		AthenaSkyDiveContrail = 69,
		PersonalVehicle = 70,
		AthenaGlider = 71,
		AthenaPickaxe = 72,
		AthenaHat = 73,
		AthenaBackpack = 74,
		AthenaCharacter = 75,
		AthenaDance = 76,
		AthenaConsumableEmote = 77,
		AthenaLoadingScreen = 78,
		AthenaBattleBus = 79,
		AthenaVehicleCosmetic = 80,
		AthenaItemWrap = 81,
		AthenaCallingCard = 82,
		AthenaMapMarker = 83,
		AthenaMusicPack = 84,
		AthenaPetCosmetic = 85,
		AthenaCharmCosmetic = 86,
		AthenaVictoryPose = 87,
		AthenaSeasonTreasure = 88,
		AthenaSeason = 89,
		AthenaRewardGraph = 90,
		AthenaExtResource = 91,
		EventDescription = 92,
		BattleLabDeviceAccount = 93,
		AthenaEventToken = 94,
		EventPurchaseTracker = 95,
		CosmeticVariantToken = 96,
		CampaignHeroLoadout = 97,
		Playset = 98,
		PrerollData = 99,
		CreativePlot = 100,
		PlayerSurveyToken = 101,
		CosmeticLocker = 102,
		BannerToken = 103,
		RestedXpBoosterToken = 104,
		RewardEventGraphPurchaseToken = 105,
		HardcoreModifier = 106,
		EventDependentItem = 107,
		ItemAccessToken = 108,
		STWAccoladeReward = 109,
		Campsite = 110,
		VictoryCrown = 111,
		RealitySapling = 112,
		Apparel = 113,
		ApparelLayout = 114,
		PlayerAugmentsPersistence = 115,
		SparksAura = 116,
		SparksGuitar = 117,
		SparksBass = 118,
		SparksKeyboard = 119,
		SparksMicrophone = 120,
		SparksDrums = 121,
		SparksSpotlightAnim = 122,
		SparksSong = 123,
		SpecialItem = 124,
		Emote = 125,
		Stack = 126,
		CollectionBookPage = 127,
		BGAConsumableWrapper = 128,
		GiftBox = 129,
		GiftBoxUnlock = 130,
		PlaysetProp = 131,
		RegCosmeticDef = 132,
		Profile = 133,
		Max_None = 134,
		EFortItemType_MAX = 135
	};

	enum class e_net_role : uint8_t {
		none = 0,
		sproxy = 1,
		aproxy = 2,
		authority = 3,
		ROLE_MAX = 4
	};

	enum class e_movement_mode : uint8_t {
		none = 0,
		walking = 1,
		navwalking = 2,
		falling = 3,
		swimming = 4,
		flying = 5,
		custom = 6,
		move_max = 7
	};

	static int32_t GNames = 0x15135300;
	static int32_t NamePrivate = 0x18;
	class f_name
	{
	public:
		int32_t ComparisonIndex;

		f_name()
		{
			ComparisonIndex = 0;
		}

		f_name(uintptr_t object)
		{
			if (object)
			{
				ComparisonIndex = exc->read<int32_t>(object + NamePrivate);
			}
		}

		std::string to_string() const
		{
			return to_string(ComparisonIndex);
		}

		static std::string to_string(uintptr_t object)
		{
			return f_name(object).to_string();
		}

		static std::string to_string(int32_t index)
		{
			int32_t DecryptedIndex = DecryptIndex(index);
			uint64_t NamePoolChunk = exc->read<uint64_t>(exc->image_base + (GNames + 8 * (DecryptedIndex >> 16) + 16)) + 2 * (uint16_t)DecryptedIndex;
			uint16_t Pool = exc->read<uint16_t>(NamePoolChunk);

			if (Pool < 0x40)
			{
				DecryptedIndex = DecryptIndex(exc->read<int32_t>(NamePoolChunk + 2));
				NamePoolChunk = exc->read<uint64_t>(exc->image_base + (GNames + 8 * (DecryptedIndex >> 16) + 16)) + 2 * (uint16_t)DecryptedIndex;
				Pool = exc->read<uint16_t>(NamePoolChunk);
			}

			int32_t Length = Pool >> 6;

			std::vector<char> NameBuffer(Length + 1);
			exc->read_array((NamePoolChunk + 2), NameBuffer.data(), Length);
			DecryptFName(NameBuffer.data(), Length);
			return std::string(NameBuffer.data());
		}

		static int32_t DecryptIndex(int32_t index)
		{
			if (index)
			{
				return index;
			}

			return 0;
		}

		static void DecryptFName(char* buffer, int32_t length)
		{
			buffer[length] = '\0';
		}
	};


	struct FName {
		int32_t ComparisonIndex; // or just int32_t RawNameIndex;
		int32_t Number;
	};

	struct FCurveTableRowHandle {
		uintptr_t CurveTable;     // 0x00: pointer to UCurveTable
		FName RowName;            // 0x08: FName
		uint8_t Pad_0C[0x4];      // 0x0C: padding
	};

	struct FDataRegistryType {
		FName Name;               // 0x00: FName
	};

	struct f_scalable_float {
		float value;                      // 0x00
		uint8_t Pad_04[0x4];              // 0x04
		FCurveTableRowHandle Curve;      // 0x08 (8 + 8 = 16 bytes total)
		FDataRegistryType RegistryType;  // 0x18 (4 + 4 = 8 bytes)
		uint8_t Pad_1C[0xC];             // 0x1C
	};

	struct fname {
		std::uint32_t idx;
	};

	class u_object
	{
	public:
		queuery(fname, name_private, 0x18);
	};

	class u_actor_component : public u_object
	{
	public:
	};


	class u_scene_component : public u_actor_component
	{
	public:
		queuery(uengine::fvector, component_velocity, m_e_offsets->component_velocity);
		queuery(uengine::fvector, relative_location, m_e_offsets->relative_location);


		queuery(uengine::fvector, relative_rotation, 0x158);

	};

	class u_primitive_component : public u_scene_component
	{
	public:
		queuery(float, last_submit_time, 0x344 + 0x14);
		queuery(float, last_render_time_on_screen, 0x344 + 0x1C);
		queuery(float, last_render_time, 0x32C);
	};

	class u_mesh_component : public u_primitive_component
	{
	public:
	};

	class u_skinned_mesh_component : public u_mesh_component
	{
	public:

		queuery(uengine::ftransform, component_to_world, m_e_offsets->component_to_world);


	}; inline u_skinned_mesh_component skinned_mesh;

	class u_skeletal_mesh_component : public u_skinned_mesh_component
	{
	public:

		apply_member(float, global_anim_rate_scale, 0xa58);

		auto is_visible(uintptr_t uworld) -> bool
		{
			
			ADVANCED_PRINT();

			auto current_time = exc->read<double>(uworld + 0x198);

			auto mesh_render_time = exc->read<float>((uintptr_t)this + 0x32C);

			return (current_time - mesh_render_time) <= 0.06f;
		}

		uengine::fvector get_bones(int id)
		{
			
			ADVANCED_PRINT();
			uintptr_t bone_array = exc->read<uintptr_t>((uintptr_t(this) + 0x5f0));
			if (bone_array == NULL) {
				bone_array = exc->read<uintptr_t>((uintptr_t(this) + 0x5f0 + 0x10));
			}
			auto BoneTransform = exc->read<d3dmatrix::FTransform>(bone_array + (id * 0x60));
			d3dmatrix::FTransform ComponentToWorld2 = exc->read<d3dmatrix::FTransform>((uintptr_t)this + 0x1e0);
			D3DMATRIX Matrix = MatrixMultiplication1(BoneTransform.ToMatrixWithScale(), ComponentToWorld2.ToMatrixWithScale());
			return uengine::fvector(Matrix._41, Matrix._42, Matrix._43);
		}


	};


	class a_actor : public u_object
	{
	public:
		queuery(u_scene_component*, root_component, m_e_offsets->root_component);
		queuery(uintptr_t, f_data, 0x20);
		queuery(int32_t, f_length, 0x28);
	};


	class f_text : public a_actor
	{
	public:
		queuery(a_actor*, name, 0x40);
		queuery(uintptr_t, data, 0x20);
		queuery(int32_t, length, 0x28);

	};


	struct a_controller : public a_actor
	{
	public:



	};

	template<typename e>
	struct t_set {
		uengine::tarray<e> sparse_array;  // Offset: 0x00, Size: 0x10
		uint8_t Pad_10[0x40];             // Offset: 0x10, Size: 0x40 (padding or reserved memory)
	};


	template<typename k, typename v>
	struct t_map {
		t_set<std::pair<k, v>> pairs;  // Offset: 0x00, Size: 0x80 (0x10 + 0x40 padding from TSet + array data)
	};


	class u_field : public u_object {
	public:
		queuery(u_field*, next, 0x28);
	};

	class u_struct : public u_field {
	public:
		queuery(u_struct*, super_struct, 0x40);
	};

	class u_script_struct : public u_struct {
	public:
	};

	class u_data_table : public u_object {
	public:
		typedef t_map<f_name, uint8_t*> row_map_type;

		queuery(u_script_struct*, row_struct, 0x28);
		queuery(row_map_type, row_map, 0x30);

		template <typename type>
		type* find_row(const std::string& row_name) {
			
			ADVANCED_PRINT();
			auto row_map = this->row_map();
			auto row_array = row_map.pairs.sparse_array;
			auto data_pairs = row_array.get_itter();

			for (const auto& data_pair : data_pairs) {
				auto curr_row_name = data_pair.first.to_string();
				if (curr_row_name.find(row_name) != std::string::npos) {
					return reinterpret_cast<type*>(data_pair.second);
				}
			}

			return nullptr;
		}
	};

	struct f_data_table_row_handle {
		u_data_table* data_table;
		f_name row_name;
		uint8_t pad_c[0x4];
	};

	struct f_fort_base_weapon_stats
	{
	public:
		queuery(float, damage_pb, 0x10);
		queuery(float, dmg_mid, 0x14);
		queuery(float, dmg_long, 0x18);
		queuery(float, dmg_max_range, 0x1c);
		queuery(float, reload_time, 0x174);
		queuery(int32_t, clip_size, 0x184);

	};

	// Class FortniteGame.FortItemDefinition
	struct u_fort_item_definition : public f_text
	{
		queuery(e_fort_rarity, tier, m_e_offsets->weapon_rarity);

		queuery(e_fort_item_type, type, 0x70);
		queuery(f_text*, display_name, 0x40);

		queuery(f_data_table_row_handle, weapon_stat_handle, 0x128);

		f_fort_base_weapon_stats* get_weapon_stats()
		{
			
			ADVANCED_PRINT();
			auto row_handle = this->weapon_stat_handle();
			auto data_table = row_handle.data_table;
			if (!data_table) return nullptr;

			auto row_name = row_handle.row_name.to_string();

			return data_table->find_row<f_fort_base_weapon_stats>(row_name);
		}
	};

	struct u_fort_world_item_definition : public u_fort_item_definition
	{
	public:
		queuery(f_text*, weapon_display_name, m_e_offsets->item_name);

	};

	struct u_fort_weapon_item_defintion : public u_fort_world_item_definition
	{
	public:

	};


	struct u_fort_weapon_anim_set
	{
	public:

	};


	struct f_fort_ranged_weapon_recoil
	{
	public:

	};

	struct u_fort_weapon_mod_runtime_data : public u_object
	{
	public:

	};

	struct a_fort_weapon : public a_actor
	{
	public:
		queuery(int32_t, ammo_count, m_e_offsets->ammo_count);
		queuery(u_fort_weapon_item_defintion*, weapon_data, m_e_offsets->weapon_data);
		queuery_bit(0, b_is_reloading, 0x3b1);
		queuery_bit(6, b_is_targeting, 0x1454);
		queuery(float, current_reload_duration, 0x14d0);
		apply_member(float, local_fire_rate_modification, 0x2030);
		apply_member(float, no_relod, m_e_offsets->ammo_count);
		apply_member(float, infite_ammo, m_e_offsets->ammo_count + 0x8);
	};

	struct f_fort_item_entry
	{
		queuery(u_fort_item_definition*, item_def, 0x18);
	};

	class a_fort_pickup : public a_actor
	{
	public:

	};

	struct ESpectatorArray
	{
		uintptr_t Data;
		uint32_t Count;
		uint32_t Max;
		/*std::string name;
		int naame;*/
	};

	struct SpectatorEntry {
		std::string name{};
		std::string platform{  };
		int team_id{};
	};

	class a_pawn : public a_actor
	{
	private:


	public:

	};

	class a_character : public a_pawn
	{
	public:
		queuery(u_skeletal_mesh_component*, mesh, m_e_offsets->mesh);
	};

	struct afgf_character : public a_character
	{
	public:
	};


	struct a_fort_pawn : public afgf_character
	{
	public:

		queuery(f_text*, pickup_entry, 0x370 + 0x10);
		queuery(a_fort_weapon*, current_weapon, m_e_offsets->current_weapon);
	};

	struct f_replicated_athena_vehicle_attributes
	{
	public:
	};

	struct a_fort_athena_vehicle : public a_pawn
	{
	public:
	};

	struct u_character_movement_component : public u_object
	{
	public:
		apply_member(e_movement_mode, apply_movement_mode, 0x231);
		queuery(e_movement_mode, movement_mode, 0x231);
		queuery(uengine::fvector, last_updated_velocity, 0x378);
	};

	struct a_fort_player_pawn : public a_fort_pawn
	{
	public:
		queuery(e_fort_building_state, building_state, 0x20d0);
		queuery_bit(2, b_already_searched , 0xdd2);
		apply_member(e_net_role, apply_role, 0x164);


		queuery(u_character_movement_component*, character_movement, 0x330);

		int get_item_index() const {
			
			ADVANCED_PRINT();
			return exc->read<int>(reinterpret_cast<uintptr_t>(this) + 0x18);
		}

		uintptr_t local_state()
		{
			
			ADVANCED_PRINT();
			return exc->read<uintptr_t>(reinterpret_cast<uintptr_t>(this) + 0x2c8);
		}

	};

	struct a_player_controller : public a_controller
	{
	public:

		queuery(a_fort_pawn*, targeted_fort_pawn, 0x18d0);
		queuery(a_fort_player_pawn*, acknowledged_pawn, m_e_offsets->acknowledged_pawn);
	};


	struct a_fort_player_pawn_athena : public a_fort_player_pawn
	{
	public:
		queuery(a_actor*, current_vehicle, 0x2c68);
		queuery_bit(1, b_is_crouched, 0x440);
		queuery_bit(4, b_is_sliding, 0x72b);
		queuery_bit(0, b_is_slope_sliding, 0x9ec);
		queuery(bool, b_is_skydiving, 0x2347);
		queuery(bool, b_is_parachute_open, 0x2348);

		queuery(a_player_controller*, controller, 0x2c8);
		queuery(e_fort_building_state, building_state, 0x20f8);
		queuery(char, b_is_dying, m_e_offsets->b_is_dying);
		queuery(char, b_is_dbno, m_e_offsets->b_is_dbno);
	};

	// Class Engine.PlayerState
	class a_player_state : public u_object
	{
	public:
		queuery(a_fort_player_pawn_athena*, pawn_private, m_e_offsets->pawn_private);
		queuery(std::uint32_t, player_id, 0x2ac);

		queuery(std::uintptr_t, platform_info, 0x440);


		auto get_user_name() -> std::string {
			
			ADVANCED_PRINT();
			__int64 f_text;
			int length;

			float in_lobby = exc->read<float>((uintptr_t)reinterpret_cast<uint64_t>(this) + 0x2e0);

			if (in_lobby == 0.0f) {
				length = exc->read< int >(std::uintptr_t(this + 0x340 + 0x8));
				f_text = exc->read< __int64 >(std::uintptr_t(this + 0x340));
			}
			else {
				auto f_string = exc->read< __int64 >(std::uintptr_t(this + 0xA28));
				length = exc->read< int >(f_string + 16);
				f_text = exc->read< __int64 >(f_string + 8);
			}

			wchar_t* buffer = new wchar_t[length];
			exc->read_array(f_text, buffer, length * sizeof(wchar_t));

			std::int64_t v6 = length;
			if (!v6) {
				delete[] buffer; // WAS :P
				return std::string((hash_str("AI")));
			}

			char v21 = v6 - 1;
			if (!(std::uint32_t)v6) v21 = 0;
			int v22 = 0;
			std::uint16_t* v23 = (std::uint16_t*)buffer;

			for (int i = v21 & 3; ; *v23++ += i & 7) {
				int v25 = v6 - 1;
				if (!(std::uint32_t)v6) v25 = 0;
				if (v22 >= v25) break;
				i += 3;
				++v22;
			}

			std::wstring username(buffer);
			delete[] buffer;

			return std::string(username.begin(), username.end());
		}

		std::string get_platform()
		{
			
			ADVANCED_PRINT();
			auto test_platform = platform_info();

			wchar_t platform[64] = { 0 };
			exc->read_array((test_platform), reinterpret_cast<uint8_t*>(platform), sizeof(platform));

			std::wstring platform_wstr(platform);
			std::string platform_str(platform_wstr.begin(), platform_wstr.end());

			return platform_str;
		}


	public:

	};

	class a_fort_player_state : public a_player_state
	{
	public:
	};


	class a_fort_player_state_zone : public a_fort_player_state
	{
	public:

	};

	struct FRankedProgressReplicatedData : public u_object
	{
	public:

	};

	struct UFortPlayerStateComponent_Habanero : public FRankedProgressReplicatedData
	{
	public:

		queuery(std::int32_t, rank_progress, 0xd0 + 0x10);
	};
	// Class FortniteGame.FortPlayerStateAthena
	class a_fort_player_state_athena : public a_fort_player_state_zone
	{
	public:
		class c_spectator {
		private:
		public:
			c_spectator() = default;

			a_player_state* m_state;
			std::uint32_t m_index;
			std::string m_platform_name;
			std::string m_spectator_name;
		};


		//std::vector<c_spectator> update_spectators() const {
		//	std::vector<c_spectator> spectator_list;

		//	uintptr_t array_base = reinterpret_cast<uintptr_t>(this) + 0xbb8 + 0x108;
		//	ESpectatorArray spectator_array = exc->read<ESpectatorArray>(array_base);

		//	if (!spectator_array.Data || spectator_array.Count == 0 || spectator_array.Count > 100)
		//		return spectator_list;

		//	spectator_list.reserve(spectator_array.Count);

		//	for (uint32_t i = 0; i < spectator_array.Count; ++i) {
		//		uintptr_t spectator_ptr = exc->read<uintptr_t>(spectator_array.Data + i * sizeof(uintptr_t));
		//		if (!spectator_ptr || spectator_ptr == 0xFFFFFFFFFFFFFFFF)
		//			continue;

		//		auto* spectator_state = reinterpret_cast<a_fort_player_state_athena*>(spectator_ptr);
		//		if (!spectator_state)
		//			continue;

		//		c_spectator s;
		//		s.m_state = spectator_state;
		//		s.m_index = spectator_state->player_id();  // if safe

		//		spectator_list.emplace_back(std::move(s));
		//	}

		//	return spectator_list;
		//}

		queuery(ESpectatorArray, spectators, 0xbb8 + 0x108);
		queuery(UFortPlayerStateComponent_Habanero*, habanero_component, 0xa80);


		queuery( std::int32_t, kill_score, 0x12A8);
		queuery( std::int32_t, season_level, 0x12ac);
		queuery(std::int32_t, team_index, m_e_offsets->team_index);
		queuery(std::int32_t, squad_index, 0x142c);

		queuery(char, b_is_a_bot, 0x2b2);

	};


	struct u_scene_view_state : public u_object
	{
	public:
		auto get_current_class() {
			return reinterpret_cast<uint64_t>(this);
		}
	};

	struct hehe : public u_object
	{
	public:
		apply_member(bool, apply_view_port, 0xe0 );
	};
	struct u_localplayer : public u_object
	{
	public:

		queuery(a_player_controller*, controller, m_e_offsets->player_controller);
		queuery(uengine::tarray<u_scene_view_state*>, view_state, m_e_offsets->view_state);
		queuery(hehe*, view_port_client, 0x78);
	};

	struct a_world_settings : public u_object
	{
	public:
		apply_member(float, time_dilation, 0x3d8);
	};

	struct f_fort_safe_zone_damage_info {
	public:
		float damage;
		bool b_percentage_based_damage;
		uint8_t Pad_5[0x3];
	};


	// Class Engine.Level
	struct u_level : public u_object
	{
	public:
		queuery( uengine::tarray<a_fort_player_pawn*>, actors, 0xa0);
		queuery(a_world_settings*, world_settings, 0x2c0);
	};

	struct u_game_instance : public u_object
	{
	public:
		queuery( uengine::tarray<u_localplayer*>, localplayers, m_e_offsets->local_players );

		auto get_localplayer( ) -> u_localplayer* 
		{
			
			ADVANCED_PRINT();
			auto vec = localplayers( ).get_itter( );
			if ( vec.empty( ) ) return nullptr;
			return vec[ 0 ];
		}
	};

	class a_fort_safe_zone_indicator : public a_actor {
	public:

	};

	class u_fort_game_state_component_battle_royale_game_phase_logic : public u_object {
	public:

	};

	class u_athena_game_phase_logic_c : public u_fort_game_state_component_battle_royale_game_phase_logic {
	public:
	};


	struct a_game_state_base : public u_object
	{
	public:
	
		queuery(float, server_world_time, m_e_offsets->server_world_time);
		queuery(uengine::tarray<a_fort_player_state_athena*>, player_array, m_e_offsets->player_array);

		inline bool is_in_lobby() { return server_world_time() ? false : true; }

		auto get_user_name(a_fort_player_state_athena* state) -> std::string {
			
			ADVANCED_PRINT();
			__int64 f_text;
			int length;

			float in_lobby = exc->read<float>((uintptr_t)reinterpret_cast<uint64_t>( this ) + 0x9F8);

			if (in_lobby == 0.0f) {
				length = exc->read< int >(std::uintptr_t(state + 0x340 + 0x8));
				f_text = exc->read< __int64 >(std::uintptr_t(state + 0x340));
			}
			else {
				auto f_string = exc->read< __int64 >(std::uintptr_t(state + 0xb40));
				length = exc->read< int >(f_string + 16);
				f_text = exc->read< __int64 >(f_string + 8);
			}

			wchar_t* buffer = new wchar_t[length];
			exc->read_array(f_text, buffer, length * sizeof(wchar_t));

			std::int64_t v6 = length;
			if (!v6) {
				delete[] buffer;
				return std::string((hash_str("AI")));
			}

			char v21 = v6 - 1;
			if (!(std::uint32_t)v6) v21 = 0;
			int v22 = 0;
			std::uint16_t* v23 = (std::uint16_t*)buffer;

			for (int i = v21 & 3; ; *v23++ += i & 7) {
				int v25 = v6 - 1;
				if (!(std::uint32_t)v6) v25 = 0;
				if (v22 >= v25) break;
				i += 3;
				++v22;
			}

			std::wstring username(buffer);
			delete[] buffer;

			return std::string(username.begin(), username.end());
		}
	};

	// Class Engine.World
	struct u_world : public u_object
	{
	public:
		queuery(double, world_time_seconds, 0x198);
		queuery(u_level*, persistent_level, 0x38);

		queuery(uengine::tarray<u_level*>, item_levels, m_e_offsets->levels)

		queuery(a_game_state_base*, game_state, m_e_offsets->game_state);

		queuery(u_game_instance*, game_instance, m_e_offsets->game_instance);

		inline auto queuery_uworld() const -> u_world* {
			ADVANCED_PRINT();
			return exc->read<u_world*>(exc->image_base + 0x1727DC38);
		}

		u_world* read_gworld() const noexcept
		{
			u_world* cached_world{};

			const auto read = [this]() noexcept
				{
					return exc->read<m_class::u_world*>(exc->image_base + 0x172c42a0);
				};

			if (cached_world)
			{
				if (const auto world = read()) {
					cached_world = world;
				}

				return cached_world;
			}

			const auto start = std::chrono::steady_clock::now();
			while (std::chrono::steady_clock::now() - start < std::chrono::milliseconds(2000))
			{
				if (const auto world = read())
				{
					cached_world = world;
					return world;
				}

				std::this_thread::sleep_for(std::chrono::milliseconds(1));
			}

			return 0;
		}


	};

}

namespace m_class
{
	class players : public m_class::u_world {
	public:

		std::vector<SpectatorEntry> spectator_list;
		/* world */
		uengine::tarray<u_level*> item_levels;
		
		/* game */
		m_class::u_world* uworld;
		m_class::u_level* persistent_level;
		m_class::a_game_state_base* game_state;
		m_class::u_game_instance* game_instance;
		m_class::u_skeletal_mesh_component* mesh;
		uengine::tarray<m_class::a_fort_player_state_athena*> player_array;
		m_class::a_fort_player_pawn_athena* pawn_private;
		m_class::u_scene_view_state* view_state;
		m_class::u_localplayer* local_player;
		m_class::a_player_controller* player_controller;
		m_class::a_fort_player_pawn* acknowledged_pawn;
		m_class::a_fort_player_state_athena* player_state;
		m_class::a_fort_weapon* current_weapon;
		m_class::f_text* weapon_display_name;
		m_class::u_character_movement_component* character_movement;
		m_class::a_actor* vehicle;
		m_class::u_fort_weapon_item_defintion* weapon_data;
		m_class::e_movement_mode movement_mode;
		uengine::ftransform* comp2world;
		uintptr_t local_state;
		uint32_t local_team_index;
		uint32_t local_squad_index;
		ESpectatorArray spectator_array;

		e_fort_rarity tier, local_tier;
		std::uintptr_t data, local_data, bones;
		
		/* LOCAL */
		m_class::u_fort_weapon_item_defintion* local_weapon_data;
		m_class::a_fort_weapon* local_current_weapon;
		m_class::f_text* local_weapon_display_name;
		
		std::string user_name, platform, weapon_name, local_weapon_name;
		std::int32_t kill_score, season_level, team_index, ammo_count, lenght, local_lenght, rank_progress;
		uengine::fvector last_updated_velocity;
		bool b_is_in_lobby, b_is_visible, b_is_reloading;
		bool b_is_crouched;
		bool b_is_sliding;
		bool b_is_targeting;
		bool b_is_skydiving;
		char b_is_a_bot, b_is_dbno, b_is_dying;
		float current_reload_duration;
	}; inline players m_e_cache;

}
