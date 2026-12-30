#include <cstdint>
#include <map>

enum class e_fort_rarity : uint8_t {
    common = 0,
    uncommon = 1,
    rare = 2,
    epic = 3,
    legendary = 4,
    mythic = 5,
    transcendent = 6,
    unattainable = 7,
    num_rarity_values = 8,
    EFortRarity_MAX = 9
};

enum class EFortBuildingType : uint8_t {
	EFortBuildingType__Wall = 0,
	EFortBuildingType__Floor = 1,
	EFortBuildingType__Corner = 2,
	EFortBuildingType__Deco = 3,
	EFortBuildingType__Prop = 4,
	EFortBuildingType__Stairs = 5,
	EFortBuildingType__Roof = 6,
	EFortBuildingType__Pillar = 7,
	EFortBuildingType__SpawnedItem = 8,
	EFortBuildingType__Container = 9,
	EFortBuildingType__Trap = 10,
	EFortBuildingType__GenericCenterCellActor = 11,
	EFortBuildingType__StructuralCorner = 12,
	EFortBuildingType__RoofSpacer = 13,
	EFortBuildingType__None = 14,
	EFortBuildingType__EFortBuildingType_MAX = 15
};

enum class EFortCustomBodyType : uint8_t {
	EFortCustomBodyType__NONE = 0,
	EFortCustomBodyType__Small = 1,
	EFortCustomBodyType__Medium = 2,
	EFortCustomBodyType__MediumAndSmall = 3,
	EFortCustomBodyType__Large = 4,
	EFortCustomBodyType__LargeAndSmall = 5,
	EFortCustomBodyType__LargeAndMedium = 6,
	EFortCustomBodyType__All = 7,
	EFortCustomBodyType__Deprecated = 8,
	EFortCustomBodyType__EFortCustomBodyType_MAX = 9
};

enum class EFortMovementStyle : uint8_t {
	EFortMovementStyle__Running = 0,
	EFortMovementStyle__Walking = 1,
	EFortMovementStyle__Charging = 2,
	EFortMovementStyle__Sprinting = 3,
	EFortMovementStyle__PersonalVehicle = 4,
	EFortMovementStyle__Flying = 5,
	EFortMovementStyle__Tethered = 6,
	EFortMovementStyle__Invalid = 7,
	EFortMovementStyle__EFortMovementStyle_MAX = 8
};

enum class ESpectatorMode : uint8_t {
	ESpectatorMode__None = 0,
	ESpectatorMode__FreeCamera = 1,
	ESpectatorMode__DeviceCamera = 2,
	ESpectatorMode__DeadLocation = 3,
	ESpectatorMode__PawnWithLocalRotation = 4,
	ESpectatorMode__Pawn = 5,
	ESpectatorMode__ESpectatorMode_MAX = 6
};



enum class EFortPlayerRole

	: uint8_t

{


	EFortPlayerRole__Player

	= 0,

	EFortPlayerRole__LiveSpectator

	= 1,

	EFortPlayerRole__ReplaySpectator

	= 2,

	EFortPlayerRole__InactivePlayer

	= 3,

	EFortPlayerRole__EFortPlayerRole_MAX

	= 4

};
