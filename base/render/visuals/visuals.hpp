#include "../skeleton/skeleton.hpp"
#include <D3D11.h>
#include <d3dx11tex.h>

#include <d3d11.h>
#include <D3DX11tex.h>
#include <algorithm>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dx11.lib")
inline ImFont* creato_font;
inline ImFont* creato_font_esp;
inline ImFont* proggy_clean;
ImFont* cfelllllllllll_font;
ImFont* cfelllllllllll_font_esp;
namespace m_class
{
    class m_visuals_queuery : public m_entity::queuery
    {
    private:


       /* static inline std::map<std::string, std::map<e_fort_rarity, int>> weapon_magazine = {
{ hash_str("A280-CFE Blaster Rifle"), {
    { e_fort_rarity::common, -1 },
    { e_fort_rarity::uncommon, -1 },
    { e_fort_rarity::rare, -1 },
    { e_fort_rarity::epic, -1 },
    { e_fort_rarity::legendary, -1 }
} },
{ hash_str("ACP Scatter Blaster"), {
    { e_fort_rarity::common, -1 },
    { e_fort_rarity::uncommon, -1 },
    { e_fort_rarity::rare, -1 },
    { e_fort_rarity::epic, -1 },
    { e_fort_rarity::legendary, -1 }
} },
{ hash_str("Alien Knockgun Launcher"), {
    { e_fort_rarity::legendary, 0 }
} },
{ hash_str("Amban Sniper Rifle"), {
    { e_fort_rarity::mythic, 1 }
} },
{ hash_str("Anvil Rocket Launcher"), {
    { e_fort_rarity::rare, 1 },
    { e_fort_rarity::epic, 1 },
    { e_fort_rarity::legendary, 1 }
} },
{ hash_str("Ares' Warforged Assault Rifle"), {
    { e_fort_rarity::mythic, 35 }
} },
{ hash_str("Assault Rifle"), {
    { e_fort_rarity::common, 30 },
    { e_fort_rarity::uncommon, 30 },
    { e_fort_rarity::rare, 30 },
    { e_fort_rarity::epic, 30 },
    { e_fort_rarity::legendary, 30 },
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Auto Shotgun"), {
    { e_fort_rarity::common, 8 },
    { e_fort_rarity::uncommon, 8 },
    { e_fort_rarity::rare, 8 },
    { e_fort_rarity::epic, 8 },
    { e_fort_rarity::legendary, 8 },
    { e_fort_rarity::mythic, 8 }
} },
{ hash_str("Automatic Sniper Rifle"), {
    { e_fort_rarity::uncommon, 16 },
    { e_fort_rarity::rare, 16 },
    { e_fort_rarity::epic, 16 },
    { e_fort_rarity::legendary, 16 }
} },
{ hash_str("BARM-ST12 Scatter Blaster"), {
    { e_fort_rarity::common, -1 },
    { e_fort_rarity::uncommon, -1 },
    { e_fort_rarity::rare, -1 },
    { e_fort_rarity::epic, -1 },
    { e_fort_rarity::legendary, -1 }
} },
{ hash_str("BackPack Minigun"), {
    { e_fort_rarity::rare, 15 }
} },
{ hash_str("Ballistic Shield"), {
    { e_fort_rarity::epic, 15 }
} },
{ hash_str("Baron's Double Down Pistol"), {
    { e_fort_rarity::mythic, 2 }
} },
{ hash_str("Basic Hammer"), {
    { e_fort_rarity::common, 0 }
} },
{ hash_str("Basic Sword"), {
    { e_fort_rarity::common, 0 }
} },
{ hash_str("Bass"), {
    { e_fort_rarity::common, 20 }
} },
{ hash_str("Bender's Shiny Metal Raygun"), {
    { e_fort_rarity::rare, -1 },
    { e_fort_rarity::epic, -1 },
    { e_fort_rarity::legendary, -1 },
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Big Wheel Grenade"), {
    { e_fort_rarity::uncommon, 0 }
} },
{ hash_str("Blizzard Grenade"), {
    { e_fort_rarity::rare, 0 }
} },
{ hash_str("Bolt-Action Sniper Rifle"), {
    { e_fort_rarity::common, 1 },
    { e_fort_rarity::uncommon, 1 },
    { e_fort_rarity::rare, 1 },
    { e_fort_rarity::epic, 1 },
    { e_fort_rarity::legendary, 1 }
} },
{ hash_str("Boom Billy"), {
    { e_fort_rarity::rare, 0 }
} },
{ hash_str("Boom Bolt"), {
    { e_fort_rarity::rare, 3 },
    { e_fort_rarity::epic, 3 },
    { e_fort_rarity::legendary, 3 }
} },
{ hash_str("Boom Bow"), {
    { e_fort_rarity::legendary, 1 }
} },
{ hash_str("Boom Sniper Rifle"), {
    { e_fort_rarity::transcendent, 5 }
} },
{ hash_str("Brutus' Minigun"), {
    { e_fort_rarity::mythic, 0 }
} },
{ hash_str("Bulletproof Tires Mod Box Spawner"), {
    { e_fort_rarity::common, 0 }
} },
{ hash_str("Burst AR"), {
    { e_fort_rarity::common, 24 }
} },
{ hash_str("Burst Assault Rifle"), {
    { e_fort_rarity::common, 20 },
    { e_fort_rarity::uncommon, 20 },
    { e_fort_rarity::rare, 20 },
    { e_fort_rarity::epic, 20 },
    { e_fort_rarity::legendary, 20 }
} },
{ hash_str("Burst Pulse Rifle"), {
    { e_fort_rarity::transcendent, 20 }
} },
{ hash_str("Burst Quad Launcher"), {
    { e_fort_rarity::num_rarity_values, 4 }
} },
{ hash_str("Burst SMG"), {
    { e_fort_rarity::common, 24 },
    { e_fort_rarity::uncommon, 24 },
    { e_fort_rarity::rare, 24 }
} },
{ hash_str("Burst Squad Heal"), {
    { e_fort_rarity::common, 1 }
} },
{ hash_str("Business Turret"), {
    { e_fort_rarity::epic, 0 }
} },
{ hash_str("CA-87 Jawa Scatter Blaster"), {
    { e_fort_rarity::rare, -1 }
} },
{ hash_str("CHITAURI ENERGY LAUNCHER"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("CHITAURI LASER RIFLE"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("CR-2 Blaster"), {
    { e_fort_rarity::common, -1 },
    { e_fort_rarity::uncommon, -1 },
    { e_fort_rarity::rare, -1 },
    { e_fort_rarity::epic, -1 },
    { e_fort_rarity::legendary, -1 }
} },
{ hash_str("Captain Phasma's F-11D Blaster"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Cerberus' Gatekeeper Shotgun"), {
    { e_fort_rarity::mythic, 3 }
} },
{ hash_str("Chains of Hades"), {
    { e_fort_rarity::epic, 0 }
} },
{ hash_str("Chainsaw (Auto)"), {
    { e_fort_rarity::epic, 0 }
} },
{ hash_str("Charge SMG"), {
    { e_fort_rarity::common, 30 },
    { e_fort_rarity::uncommon, 30 },
    { e_fort_rarity::rare, 30 },
    { e_fort_rarity::epic, 30 },
    { e_fort_rarity::legendary, 30 },
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Charge Shotgun"), {
    { e_fort_rarity::common, 4 },
    { e_fort_rarity::uncommon, 4 },
    { e_fort_rarity::rare, 4 },
    { e_fort_rarity::epic, 5 },
    { e_fort_rarity::legendary, 5 }
} },
{ hash_str("Chrome Assault Rifle"), {
    { e_fort_rarity::common, 24 },
    { e_fort_rarity::uncommon, 24 },
    { e_fort_rarity::rare, 24 },
    { e_fort_rarity::epic, 24 },
    { e_fort_rarity::legendary, 24 },
    { e_fort_rarity::mythic, 24 }
} },
{ hash_str("Chrome Shotgun"), {
    { e_fort_rarity::common, 8 },
    { e_fort_rarity::uncommon, 8 },
    { e_fort_rarity::rare, 8 },
    { e_fort_rarity::epic, 8 },
    { e_fort_rarity::legendary, 8 },
    { e_fort_rarity::mythic, 8 }
} },
{ hash_str("Cluster Clinger"), {
    { e_fort_rarity::uncommon, 0 }
} },
{ hash_str("Cobra DMR"), {
    { e_fort_rarity::common, 20 },
    { e_fort_rarity::uncommon, 20 },
    { e_fort_rarity::rare, 20 },
    { e_fort_rarity::epic, 20 },
    { e_fort_rarity::legendary, 20 },
    { e_fort_rarity::mythic, 20 }
} },
{ hash_str("Combat Assault Rifle"), {
    { e_fort_rarity::common, 28 },
    { e_fort_rarity::uncommon, 28 },
    { e_fort_rarity::rare, 28 },
    { e_fort_rarity::epic, 28 },
    { e_fort_rarity::legendary, 28 },
    { e_fort_rarity::mythic, 28 }
} },
{ hash_str("Combat Pistol"), {
    { e_fort_rarity::common, 15 },
    { e_fort_rarity::uncommon, 15 },
    { e_fort_rarity::rare, 15 },
    { e_fort_rarity::epic, 15 },
    { e_fort_rarity::legendary, 15 }
} },
{ hash_str("Combat SMG"), {
    { e_fort_rarity::common, 32 },
    { e_fort_rarity::uncommon, 32 },
    { e_fort_rarity::rare, 32 },
    { e_fort_rarity::epic, 32 },
    { e_fort_rarity::legendary, 32 },
    { e_fort_rarity::mythic, 32 }
} },
{ hash_str("Combat Shotgun"), {
    { e_fort_rarity::common, 8 },
    { e_fort_rarity::uncommon, 8 },
    { e_fort_rarity::rare, 8 },
    { e_fort_rarity::epic, 8 },
    { e_fort_rarity::legendary, 8 }
} },
{ hash_str("Conductor Hand Cannon"), {
    { e_fort_rarity::mythic, 8 }
} },
{ hash_str("Cow Catcher Mod Box Spawner"), {
    { e_fort_rarity::common, 0 }
} },
{ hash_str("Crash Pad Jr."), {
    { e_fort_rarity::uncommon, 0 }
} },
{ hash_str("Crossbow"), {
    { e_fort_rarity::rare, 5 },
    { e_fort_rarity::epic, 5 }
} },
{ hash_str("Crossbow MoonFlak"), {
    { e_fort_rarity::mythic, 3 }
} },
{ hash_str("Cuddle Fish"), {
    { e_fort_rarity::rare, 0 }
} },
{ hash_str("Cupid's Crossbow"), {
    { e_fort_rarity::epic, 5 }
} },
{ hash_str("Cybertron Cannon"), {
    { e_fort_rarity::mythic, 0 }
} },
{ hash_str("DC-15 Blaster Rifle"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("DC-15 Heavy Blaster Rifle"), {
    { e_fort_rarity::common, -1 },
    { e_fort_rarity::uncommon, -1 },
    { e_fort_rarity::rare, -1 },
    { e_fort_rarity::epic, -1 },
    { e_fort_rarity::legendary, -1 }
} },
{ hash_str("DL-44 Blaster Pistol"), {
    { e_fort_rarity::common, -1 },
    { e_fort_rarity::uncommon, -1 },
    { e_fort_rarity::rare, -1 },
    { e_fort_rarity::epic, -1 },
    { e_fort_rarity::legendary, -1 }
} },
{ hash_str("DLT-19 Blaster Rifle"), {
    { e_fort_rarity::common, -1 },
    { e_fort_rarity::uncommon, -1 },
    { e_fort_rarity::rare, -1 },
    { e_fort_rarity::epic, -1 },
    { e_fort_rarity::legendary, -1 }
} },
{ hash_str("DMR"), {
    { e_fort_rarity::common, 10 },
    { e_fort_rarity::uncommon, 10 },
    { e_fort_rarity::rare, 10 },
    { e_fort_rarity::epic, 10 },
    { e_fort_rarity::legendary, 10 },
    { e_fort_rarity::mythic, 10 }
} },
{ hash_str("Darth Vader's Lightsaber"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Deadpool's Hand Cannons"), {
    { e_fort_rarity::mythic, 18 }
} },
{ hash_str("Diamond Heart's Enforcer AR"), {
    { e_fort_rarity::mythic, 25 }
} },
{ hash_str("Diamond's Thermal DMR"), {
    { e_fort_rarity::mythic, 20 }
} },
{ hash_str("Doctor Doom's Monarch Pistol"), {
    { e_fort_rarity::mythic, 9 }
} },
{ hash_str("Doctor Doom's Mystical Bomb"), {
    { e_fort_rarity::mythic, 5 }
} },
{ hash_str("Double Barrel Shotgun"), {
    { e_fort_rarity::epic, 2 },
    { e_fort_rarity::legendary, 2 }
} },
{ hash_str("Dragon's Breath Shotgun"), {
    { e_fort_rarity::epic, 4 },
    { e_fort_rarity::legendary, 4 }
} },
{ hash_str("Dragon's Breath Sniper"), {
    { e_fort_rarity::transcendent, 1 }
} },
{ hash_str("Drum Gun"), {
    { e_fort_rarity::common, 80 },
    { e_fort_rarity::uncommon, 40 },
    { e_fort_rarity::rare, 40 },
    { e_fort_rarity::epic, 30 },
    { e_fort_rarity::legendary, 30 }
} },
{ hash_str("Drum Shotgun"), {
    { e_fort_rarity::common, 12 },
    { e_fort_rarity::uncommon, 12 },
    { e_fort_rarity::rare, 12 },
    { e_fort_rarity::epic, 12 },
    { e_fort_rarity::legendary, 12 }
} },
{ hash_str("Drums"), {
    { e_fort_rarity::common, 60 }
} },
{ hash_str("Dual Fiend Hunters"), {
    { e_fort_rarity::common, 16 },
    { e_fort_rarity::uncommon, 16 },
    { e_fort_rarity::rare, 16 },
    { e_fort_rarity::epic, 16 },
    { e_fort_rarity::legendary, 16 }
} },
{ hash_str("Dual Micro SMGs"), {
    { e_fort_rarity::common, 32 },
    { e_fort_rarity::uncommon, 32 },
    { e_fort_rarity::rare, 32 },
    { e_fort_rarity::epic, 32 },
    { e_fort_rarity::legendary, 32 }
} },
{ hash_str("Dual Pistols"), {
    { e_fort_rarity::rare, 18 },
    { e_fort_rarity::epic, 18 }
} },
{ hash_str("Dual Shot Glocks"), {
    { e_fort_rarity::legendary, 12 }
} },
{ hash_str("Dual Suppressed Pistols"), {
    { e_fort_rarity::uncommon, 18 },
    { e_fort_rarity::rare, 18 },
    { e_fort_rarity::epic, 18 }
} },
{ hash_str("Dynamite"), {
    { e_fort_rarity::common, 1 }
} },
{ hash_str("E-11 Blaster"), {
    { e_fort_rarity::common, -1 },
    { e_fort_rarity::uncommon, -1 },
    { e_fort_rarity::rare, -1 },
    { e_fort_rarity::epic, -1 },
    { e_fort_rarity::legendary, -1 }
} },
{ hash_str("E-11 Blaster Rifle"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Egg Launcher"), {
    { e_fort_rarity::uncommon, 6 },
    { e_fort_rarity::rare, 6 },
    { e_fort_rarity::epic, 6 },
    { e_fort_rarity::legendary, 6 }
} },
{ hash_str("Electric Gun (Elephant Garlic)"), {
    { e_fort_rarity::epic, 7 }
} },
{ hash_str("Emma Frost's Striker Burst AR"), {
    { e_fort_rarity::mythic, 20 }
} },
{ hash_str("Enemy Bot Grenade"), {
    { e_fort_rarity::common, 0 }
} },
{ hash_str("Enforcer AR"), {
    { e_fort_rarity::common, 12 },
    { e_fort_rarity::uncommon, 25 },
    { e_fort_rarity::rare, 25 },
    { e_fort_rarity::epic, 25 },
    { e_fort_rarity::legendary, 25 }
} },
{ hash_str("Enhanced A280-CFE Blaster Rifle"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Enhanced DL-44 Blaster Pistol"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Enhanced Drum Shotgun"), {
    { e_fort_rarity::mythic, 12 }
} },
{ hash_str("Enhanced FlapJack Rifle"), {
    { e_fort_rarity::mythic, 45 }
} },
{ hash_str("Enhanced Fury Assault Rifle"), {
    { e_fort_rarity::mythic, 28 }
} },
{ hash_str("Enhanced Havoc Shotgun"), {
    { e_fort_rarity::mythic, 6 }
} },
{ hash_str("Enhanced Holo Twister Assault Rifle"), {
    { e_fort_rarity::mythic, 25 }
} },
{ hash_str("Enhanced IQA-11 Marksman Blaster Rifle"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Enhanced Infiltrator Pump Shotgun"), {
    { e_fort_rarity::mythic, 6 }
} },
{ hash_str("Enhanced Oni Shotgun"), {
    { e_fort_rarity::mythic, 2 }
} },
{ hash_str("Enhanced Sentinel Pump Shotgun"), {
    { e_fort_rarity::mythic, 5 }
} },
{ hash_str("Enhanced Surgefire SMG"), {
    { e_fort_rarity::mythic, 40 }
} },
{ hash_str("Enhanced Twinfire Auto Shotgun"), {
    { e_fort_rarity::mythic, 14 }
} },
{ hash_str("Ex-Caliber Rifle"), {
    { e_fort_rarity::common, 3 },
    { e_fort_rarity::uncommon, 3 },
    { e_fort_rarity::rare, 3 },
    { e_fort_rarity::epic, 3 },
    { e_fort_rarity::legendary, 3 }
} },
{ hash_str("Explosive Batarang"), {
    { e_fort_rarity::mythic, 0 }
} },
{ hash_str("Explosive Goo Gun"), {
    { e_fort_rarity::rare, 20 }
} },
{ hash_str("Explosive Repeater Rifle"), {
    { e_fort_rarity::common, 5 },
    { e_fort_rarity::uncommon, 5 },
    { e_fort_rarity::rare, 5 },
    { e_fort_rarity::epic, 5 },
    { e_fort_rarity::legendary, 5 },
    { e_fort_rarity::mythic, 5 }
} },
{ hash_str("F-11D Blaster"), {
    { e_fort_rarity::common, -1 },
    { e_fort_rarity::uncommon, -1 },
    { e_fort_rarity::rare, -1 },
    { e_fort_rarity::epic, -1 },
    { e_fort_rarity::legendary, -1 }
} },
{ hash_str("Fiend Hunter Crossbow"), {
    { e_fort_rarity::epic, 7 }
} },
{ hash_str("Fire Oni Mask"), {
    { e_fort_rarity::epic, 2 }
} },
{ hash_str("Firefly Jar"), {
    { e_fort_rarity::rare, 0 }
} },
{ hash_str("Firework Flare Gun"), {
    { e_fort_rarity::rare, 1 }
} },
{ hash_str("First Order Blaster Rifle"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Flapjack Rifle"), {
    { e_fort_rarity::common, 45 },
    { e_fort_rarity::uncommon, 45 },
    { e_fort_rarity::rare, 45 },
    { e_fort_rarity::epic, 45 },
    { e_fort_rarity::legendary, 45 }
} },
{ hash_str("Flare Gun"), {
    { e_fort_rarity::rare, 1 }
} },
{ hash_str("Flint-Knock Pistol"), {
    { e_fort_rarity::common, 1 },
    { e_fort_rarity::uncommon, 1 }
} },
{ hash_str("Frenzy Auto Shotgun"), {
    { e_fort_rarity::common, 8 },
    { e_fort_rarity::uncommon, 8 },
    { e_fort_rarity::rare, 8 },
    { e_fort_rarity::epic, 8 },
    { e_fort_rarity::legendary, 8 }
} },
{ hash_str("Friendly Bot Grenade"), {
    { e_fort_rarity::common, 0 }
} },
{ hash_str("Frozen"), {
    { e_fort_rarity::num_rarity_values, 35 }
} },
{ hash_str("Fury Assault Rifle"), {
    { e_fort_rarity::common, 28 },
    { e_fort_rarity::uncommon, 28 },
    { e_fort_rarity::rare, 28 },
    { e_fort_rarity::epic, 28 },
    { e_fort_rarity::legendary, 28 }
} },
{ hash_str("Gatekeeper Shotgun"), {
    { e_fort_rarity::common, 3 },
    { e_fort_rarity::uncommon, 3 },
    { e_fort_rarity::rare, 3 },
    { e_fort_rarity::epic, 3 },
    { e_fort_rarity::legendary, 3 }
} },
{ hash_str("Grappler Bow"), {
    { e_fort_rarity::transcendent, 1 }
} },
{ hash_str("Grenade Launcher"), {
    { e_fort_rarity::rare, 6 },
    { e_fort_rarity::epic, 6 },
    { e_fort_rarity::legendary, 6 }
} },
{ hash_str("Guided Missile"), {
    { e_fort_rarity::epic, 1 },
    { e_fort_rarity::legendary, 1 }
} },
{ hash_str("Guitar"), {
    { e_fort_rarity::common, 20 }
} },
{ hash_str("Gunnar's Stinger SMG"), {
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Gwenpool's Dual Micro SMGs"), {
    { e_fort_rarity::mythic, 32 }
} },
{ hash_str("Hades' Harbinger SMG"), {
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Hammer Assault Rifle"), {
    { e_fort_rarity::common, 20 },
    { e_fort_rarity::uncommon, 20 },
    { e_fort_rarity::rare, 20 },
    { e_fort_rarity::epic, 20 },
    { e_fort_rarity::legendary, 20 },
    { e_fort_rarity::mythic, 20 }
} },
{ hash_str("Hammer Pump Shotgun"), {
    { e_fort_rarity::common, 6 },
    { e_fort_rarity::uncommon, 6 },
    { e_fort_rarity::rare, 6 },
    { e_fort_rarity::epic, 6 },
    { e_fort_rarity::legendary, 6 }
} },
{ hash_str("Hand Axe"), {
    { e_fort_rarity::rare, 0 }
} },
{ hash_str("Hand Cannon"), {
    { e_fort_rarity::common, 7 },
    { e_fort_rarity::rare, 7 },
    { e_fort_rarity::epic, 7 },
    { e_fort_rarity::legendary, 7 }
} },
{ hash_str("Harbinger SMG"), {
    { e_fort_rarity::common, 30 },
    { e_fort_rarity::uncommon, 30 },
    { e_fort_rarity::rare, 30 },
    { e_fort_rarity::epic, 30 },
    { e_fort_rarity::legendary, 30 }
} },
{ hash_str("Harpoon Gun"), {
    { e_fort_rarity::rare, 10 }
} },
{ hash_str("Havoc Pump Shotgun"), {
    { e_fort_rarity::common, 6 },
    { e_fort_rarity::uncommon, 6 },
    { e_fort_rarity::rare, 6 },
    { e_fort_rarity::epic, 6 },
    { e_fort_rarity::legendary, 6 }
} },
{ hash_str("Havoc Suppressed Assault Rifle"), {
    { e_fort_rarity::common, 30 },
    { e_fort_rarity::uncommon, 30 },
    { e_fort_rarity::rare, 30 },
    { e_fort_rarity::epic, 30 },
    { e_fort_rarity::legendary, 30 },
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Heart's Havoc Suppressed Rifle"), {
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Heavy Assault Rifle"), {
    { e_fort_rarity::common, 25 },
    { e_fort_rarity::uncommon, 25 },
    { e_fort_rarity::rare, 25 },
    { e_fort_rarity::epic, 25 },
    { e_fort_rarity::legendary, 25 }
} },
{ hash_str("Heavy Impact Sniper Rifle"), {
    { e_fort_rarity::rare, 1 },
    { e_fort_rarity::epic, 1 },
    { e_fort_rarity::legendary, 1 }
} },
{ hash_str("Heavy Shotgun"), {
    { e_fort_rarity::common, 7 },
    { e_fort_rarity::uncommon, 7 },
    { e_fort_rarity::rare, 7 },
    { e_fort_rarity::epic, 7 },
    { e_fort_rarity::legendary, 7 }
} },
{ hash_str("Heavy Sniper Rifle"), {
    { e_fort_rarity::rare, 1 },
    { e_fort_rarity::epic, 1 },
    { e_fort_rarity::legendary, 1 },
    { e_fort_rarity::mythic, 1 }
} },
{ hash_str("Heisted Accelerant Shotgun"), {
    { e_fort_rarity::transcendent, 6 }
} },
{ hash_str("Heisted Blink Mag SMG"), {
    { e_fort_rarity::transcendent, 20 }
} },
{ hash_str("Heisted Breacher Shotgun"), {
    { e_fort_rarity::transcendent, 5 }
} },
{ hash_str("Heisted Explosive Assault Rifle"), {
    { e_fort_rarity::transcendent, 12 }
} },
{ hash_str("Heisted Run 'N' Gun SMG"), {
    { e_fort_rarity::transcendent, 33 }
} },
{ hash_str("High Stakes' Shotgun"), {
    { e_fort_rarity::mythic, 4 }
} },
{ hash_str("Highcard's Havoc Suppressed Rifle"), {
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Hitscan AR"), {
    { e_fort_rarity::transcendent, 25 }
} },
{ hash_str("Holo Twister Assault Rifle"), {
    { e_fort_rarity::common, 25 },
    { e_fort_rarity::uncommon, 25 },
    { e_fort_rarity::rare, 25 },
    { e_fort_rarity::epic, 25 },
    { e_fort_rarity::legendary, 25 }
} },
{ hash_str("Hop Rock Dualies"), {
    { e_fort_rarity::transcendent, 18 }
} },
{ hash_str("Hunter Bolt-Action Sniper"), {
    { e_fort_rarity::common, 3 },
    { e_fort_rarity::uncommon, 3 },
    { e_fort_rarity::rare, 3 },
    { e_fort_rarity::epic, 3 },
    { e_fort_rarity::legendary, 3 }
} },
{ hash_str("Hunting Rifle"), {
    { e_fort_rarity::uncommon, 1 },
    { e_fort_rarity::rare, 1 },
    { e_fort_rarity::epic, 1 },
    { e_fort_rarity::legendary, 1 },
    { e_fort_rarity::mythic, 1 }
} },
{ hash_str("Huntmaster Saber's Thermal Rifle"), {
    { e_fort_rarity::mythic, 15 }
} },
{ hash_str("Huntress DMR"), {
    { e_fort_rarity::uncommon, 7 },
    { e_fort_rarity::rare, 7 },
    { e_fort_rarity::epic, 7 },
    { e_fort_rarity::legendary, 7 }
} },
{ hash_str("Hyper SMG"), {
    { e_fort_rarity::common, 30 },
    { e_fort_rarity::uncommon, 30 },
    { e_fort_rarity::rare, 30 },
    { e_fort_rarity::epic, 30 },
    { e_fort_rarity::legendary, 30 }
} },
{ hash_str("IQA-11 Marksman Blaster Rifle"), {
    { e_fort_rarity::uncommon, -1 },
    { e_fort_rarity::rare, -1 },
    { e_fort_rarity::epic, -1 },
    { e_fort_rarity::legendary, -1 }
} },
{ hash_str("Infantry Rifle"), {
    { e_fort_rarity::common, 8 },
    { e_fort_rarity::uncommon, 8 },
    { e_fort_rarity::rare, 8 },
    { e_fort_rarity::epic, 10 },
    { e_fort_rarity::legendary, 10 }
} },
{ hash_str("Infiltrator Pump Shotgun"), {
    { e_fort_rarity::common, 6 },
    { e_fort_rarity::uncommon, 6 },
    { e_fort_rarity::rare, 6 },
    { e_fort_rarity::epic, 6 },
    { e_fort_rarity::legendary, 6 }
} },
{ hash_str("Inkquisitor's Suppressed SMG"), {
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Iron Man's Repulsor Gauntlets"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Iron Man’s Combat Kit"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Jedi Padawan Lightsaber"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Jedi Padawan Lightsaber (Blue)"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Jedi Padawan Lightsaber (Green)"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Jedi Training Lightsaber"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Jules' Drum Gun"), {
    { e_fort_rarity::mythic, 40 }
} },
{ hash_str("Kinetic Blade"), {
    { e_fort_rarity::rare, 2 },
    { e_fort_rarity::epic, 3 },
    { e_fort_rarity::legendary, 4 }
} },
{ hash_str("Kit's Charge Shotgun"), {
    { e_fort_rarity::mythic, 5 }
} },
{ hash_str("Kylo Ren's Lightsaber"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Kymera Ray Gun"), {
    { e_fort_rarity::rare, -1 },
    { e_fort_rarity::epic, -1 },
    { e_fort_rarity::legendary, -1 },
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Lawless Accelerant Holo Twister AR"), {
    { e_fort_rarity::transcendent, 25 }
} },
{ hash_str("Lawless Explosive Mammoth Pistol"), {
    { e_fort_rarity::transcendent, 1 }
} },
{ hash_str("Lawless HopRock SMG"), {
    { e_fort_rarity::transcendent, 21 }
} },
{ hash_str("Legacy Dragon's Breath Shotgun"), {
    { e_fort_rarity::epic, 4 },
    { e_fort_rarity::legendary, 4 }
} },
{ hash_str("Legacy Tactical Assault Rifle"), {
    { e_fort_rarity::rare, 30 },
    { e_fort_rarity::epic, 30 },
    { e_fort_rarity::legendary, 30 }
} },
{ hash_str("Lever Action Rifle"), {
    { e_fort_rarity::common, 9 },
    { e_fort_rarity::uncommon, 9 },
    { e_fort_rarity::rare, 9 },
    { e_fort_rarity::epic, 9 },
    { e_fort_rarity::legendary, 9 }
} },
{ hash_str("Lever Action Shotgun"), {
    { e_fort_rarity::common, 6 },
    { e_fort_rarity::uncommon, 6 },
    { e_fort_rarity::rare, 6 },
    { e_fort_rarity::epic, 6 },
    { e_fort_rarity::legendary, 6 }
} },
{ hash_str("Light Machine Gun"), {
    { e_fort_rarity::common, 60 },
    { e_fort_rarity::uncommon, 60 },
    { e_fort_rarity::rare, 60 },
    { e_fort_rarity::epic, 60 },
    { e_fort_rarity::legendary, 60 }
} },
{ hash_str("Lock On Pistol"), {
    { e_fort_rarity::rare, 12 }
} },
{ hash_str("Lucille"), {
    { e_fort_rarity::mythic, 0 }
} },
{ hash_str("Luke's Blue Lightsaber"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Luke's Green Lightsaber"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Luke's Lightsaber"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("MK-Alpha Assault Rifle"), {
    { e_fort_rarity::common, 30 },
    { e_fort_rarity::uncommon, 30 },
    { e_fort_rarity::rare, 30 },
    { e_fort_rarity::epic, 30 },
    { e_fort_rarity::legendary, 30 }
} },
{ hash_str("MK-Seven Assault Rifle"), {
    { e_fort_rarity::common, 35 },
    { e_fort_rarity::uncommon, 35 },
    { e_fort_rarity::rare, 35 },
    { e_fort_rarity::epic, 35 },
    { e_fort_rarity::legendary, 35 }
} },
{ hash_str("Mace Windu's Lightsaber"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Machine Gun Mod Box Spawner"), {
    { e_fort_rarity::common, 0 }
} },
{ hash_str("Machine Pistol"), {
    { e_fort_rarity::common, 32 },
    { e_fort_rarity::uncommon, 32 },
    { e_fort_rarity::rare, 32 }
} },
{ hash_str("Machine SMG"), {
    { e_fort_rarity::common, 33 },
    { e_fort_rarity::uncommon, 33 },
    { e_fort_rarity::rare, 33 },
    { e_fort_rarity::epic, 33 },
    { e_fort_rarity::legendary, 33 }
} },
{ hash_str("Makeshift Bow"), {
    { e_fort_rarity::common, 1 },
    { e_fort_rarity::uncommon, 1 }
} },
{ hash_str("Makeshift Revolver"), {
    { e_fort_rarity::common, 6 },
    { e_fort_rarity::uncommon, 6 },
    { e_fort_rarity::rare, 6 }
} },
{ hash_str("Makeshift Rifle"), {
    { e_fort_rarity::common, 20 },
    { e_fort_rarity::uncommon, 20 },
    { e_fort_rarity::rare, 20 }
} },
{ hash_str("Makeshift Shotgun"), {
    { e_fort_rarity::common, 3 },
    { e_fort_rarity::uncommon, 3 },
    { e_fort_rarity::rare, 3 }
} },
{ hash_str("Makeshift Submachine Gun"), {
    { e_fort_rarity::common, 25 },
    { e_fort_rarity::uncommon, 25 },
    { e_fort_rarity::rare, 25 }
} },
{ hash_str("Mammoth Pistol"), {
    { e_fort_rarity::common, 1 },
    { e_fort_rarity::uncommon, 1 },
    { e_fort_rarity::rare, 1 },
    { e_fort_rarity::epic, 1 },
    { e_fort_rarity::legendary, 1 }
} },
{ hash_str("Marksman Six Shooter"), {
    { e_fort_rarity::transcendent, 6 }
} },
{ hash_str("Maven Auto Shotgun"), {
    { e_fort_rarity::common, 6 },
    { e_fort_rarity::uncommon, 6 },
    { e_fort_rarity::rare, 6 },
    { e_fort_rarity::epic, 6 },
    { e_fort_rarity::legendary, 6 }
} },
{ hash_str("Mechanical Bow"), {
    { e_fort_rarity::rare, 1 }
} },
{ hash_str("Mechanical Explosive Bow"), {
    { e_fort_rarity::rare, 1 },
    { e_fort_rarity::epic, 1 },
    { e_fort_rarity::legendary, 1 }
} },
{ hash_str("Mechanical Shockwave Bow"), {
    { e_fort_rarity::rare, 1 },
    { e_fort_rarity::epic, 1 },
    { e_fort_rarity::legendary, 1 }
} },
{ hash_str("Megalo Don's Combat Shotgun"), {
    { e_fort_rarity::mythic, 8 }
} },
{ hash_str("Meowdas' Peow Peow Rifle"), {
    { e_fort_rarity::mythic, 25 }
} },
{ hash_str("Meowscle's Peow Peow Rifle"), {
    { e_fort_rarity::mythic, 25 }
} },
{ hash_str("Midas' Drum Gun"), {
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Midas' Drum Gun (OG)"), {
    { e_fort_rarity::mythic, 40 }
} },
{ hash_str("Minigun"), {
    { e_fort_rarity::rare, 0 },
    { e_fort_rarity::epic, 0 },
    { e_fort_rarity::legendary, 0 }
} },
{ hash_str("Modular Monarch Pistol"), {
    { e_fort_rarity::common, 7 },
    { e_fort_rarity::uncommon, 7 },
    { e_fort_rarity::rare, 7 },
    { e_fort_rarity::epic, 7 },
    { e_fort_rarity::legendary, 7 }
} },
{ hash_str("Modular Sovereign Shotgun"), {
    { e_fort_rarity::common, 6 },
    { e_fort_rarity::uncommon, 6 },
    { e_fort_rarity::rare, 6 },
    { e_fort_rarity::epic, 6 },
    { e_fort_rarity::legendary, 6 }
} },
{ hash_str("Monarch Pistol"), {
    { e_fort_rarity::mythic, 9 }
} },
{ hash_str("Montague's Enforcer AR"), {
    { e_fort_rarity::mythic, 28 }
} },
{ hash_str("Montague's Nemesis AR"), {
    { e_fort_rarity::mythic, 28 }
} },
{ hash_str("Mortar Mod Box Spawner"), {
    { e_fort_rarity::common, 0 }
} },
{ hash_str("Mysterio's Sovereign Shotgun"), {
    { e_fort_rarity::mythic, 6 }
} },
{ hash_str("Nemesis AR"), {
    { e_fort_rarity::common, 25 },
    { e_fort_rarity::uncommon, 28 },
    { e_fort_rarity::rare, 28 },
    { e_fort_rarity::epic, 28 },
    { e_fort_rarity::legendary, 28 }
} },
{ hash_str("Night Hawk"), {
    { e_fort_rarity::transcendent, 6 }
} },
{ hash_str("Night Rose Veiled Precision SMG"), {
    { e_fort_rarity::mythic, 21 }
} },
{ hash_str("Nisha's Striker AR"), {
    { e_fort_rarity::mythic, 25 }
} },
{ hash_str("Nitro Barrel Spawner"), {
    { e_fort_rarity::common, 0 }
} },
{ hash_str("Obi-Wan's Lightsaber"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Ocean's Burst Assault Rifle"), {
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Off Road Tires Mod Box Spawner"), {
    { e_fort_rarity::common, 0 }
} },
{ hash_str("Oni Shotgun"), {
    { e_fort_rarity::common, 2 },
    { e_fort_rarity::uncommon, 2 },
    { e_fort_rarity::rare, 2 },
    { e_fort_rarity::epic, 2 },
    { e_fort_rarity::legendary, 2 }
} },
{ hash_str("Oscar's Frenzy Auto Shotgun"), {
    { e_fort_rarity::mythic, 8 }
} },
{ hash_str("Overclocked Pulse Rifle"), {
    { e_fort_rarity::mythic, 20 }
} },
{ hash_str("Paper Bomb Kunai"), {
    { e_fort_rarity::mythic, 0 }
} },
{ hash_str("Peter Griffin's Hammer Pump Shotgun"), {
    { e_fort_rarity::mythic, 6 }
} },
{ hash_str("Pistol"), {
    { e_fort_rarity::common, 16 },
    { e_fort_rarity::uncommon, 16 },
    { e_fort_rarity::rare, 16 },
    { e_fort_rarity::epic, 16 },
    { e_fort_rarity::legendary, 16 }
} },
{ hash_str("Plasma Cannon"), {
    { e_fort_rarity::legendary, 1 }
} },
{ hash_str("Primal Bow"), {
    { e_fort_rarity::rare, 1 }
} },
{ hash_str("Primal Flame Bow"), {
    { e_fort_rarity::rare, 1 },
    { e_fort_rarity::epic, 1 },
    { e_fort_rarity::legendary, 1 }
} },
{ hash_str("Primal Pistol"), {
    { e_fort_rarity::uncommon, 8 },
    { e_fort_rarity::rare, 8 },
    { e_fort_rarity::epic, 8 },
    { e_fort_rarity::legendary, 8 }
} },
{ hash_str("Primal Rifle"), {
    { e_fort_rarity::uncommon, 30 },
    { e_fort_rarity::rare, 30 },
    { e_fort_rarity::epic, 30 },
    { e_fort_rarity::legendary, 30 }
} },
{ hash_str("Primal SMG"), {
    { e_fort_rarity::uncommon, 35 },
    { e_fort_rarity::rare, 35 },
    { e_fort_rarity::epic, 35 },
    { e_fort_rarity::legendary, 35 }
} },
{ hash_str("Primal Shotgun"), {
    { e_fort_rarity::uncommon, 12 },
    { e_fort_rarity::rare, 12 },
    { e_fort_rarity::epic, 12 },
    { e_fort_rarity::legendary, 12 }
} },
{ hash_str("Primal Stink Bow"), {
    { e_fort_rarity::rare, 1 },
    { e_fort_rarity::epic, 1 },
    { e_fort_rarity::legendary, 1 }
} },
{ hash_str("Prime Shotgun"), {
    { e_fort_rarity::common, 4 },
    { e_fort_rarity::uncommon, 4 },
    { e_fort_rarity::rare, 4 },
    { e_fort_rarity::epic, 4 },
    { e_fort_rarity::legendary, 4 },
    { e_fort_rarity::mythic, 4 }
} },
{ hash_str("Proximity Grenade Launcher"), {
    { e_fort_rarity::epic, 2 },
    { e_fort_rarity::legendary, 2 }
} },
{ hash_str("Proximity Mine"), {
    { e_fort_rarity::rare, 0 },
    { e_fort_rarity::epic, 0 }
} },
{ hash_str("Pulse Rifle"), {
    { e_fort_rarity::rare, 16 },
    { e_fort_rarity::epic, 16 },
    { e_fort_rarity::legendary, 16 }
} },
{ hash_str("Pump Shotgun"), {
    { e_fort_rarity::common, 5 },
    { e_fort_rarity::uncommon, 5 },
    { e_fort_rarity::rare, 5 },
    { e_fort_rarity::epic, 5 },
    { e_fort_rarity::legendary, 5 }
} },
{ hash_str("Pumpkin Launcher"), {
    { e_fort_rarity::uncommon, 1 },
    { e_fort_rarity::rare, 1 },
    { e_fort_rarity::epic, 1 },
    { e_fort_rarity::legendary, 1 }
} },
{ hash_str("Quad Launcher"), {
    { e_fort_rarity::epic, 4 },
    { e_fort_rarity::legendary, 4 }
} },
{ hash_str("RG's Minigun"), {
    { e_fort_rarity::mythic, 0 }
} },
{ hash_str("Rail Gun"), {
    { e_fort_rarity::rare, 1 },
    { e_fort_rarity::epic, 1 },
    { e_fort_rarity::legendary, 1 }
} },
{ hash_str("Ranger Assault Rifle"), {
    { e_fort_rarity::common, 25 },
    { e_fort_rarity::uncommon, 25 },
    { e_fort_rarity::rare, 25 },
    { e_fort_rarity::epic, 25 },
    { e_fort_rarity::legendary, 25 },
    { e_fort_rarity::mythic, 25 }
} },
{ hash_str("Ranger Pistol"), {
    { e_fort_rarity::common, 12 },
    { e_fort_rarity::uncommon, 15 },
    { e_fort_rarity::rare, 15 },
    { e_fort_rarity::epic, 15 },
    { e_fort_rarity::legendary, 15 }
} },
{ hash_str("Ranger Shotgun"), {
    { e_fort_rarity::common, 1 },
    { e_fort_rarity::uncommon, 1 },
    { e_fort_rarity::rare, 1 },
    { e_fort_rarity::epic, 1 },
    { e_fort_rarity::legendary, 1 }
} },
{ hash_str("Rapid Fire SMG"), {
    { e_fort_rarity::common, 20 },
    { e_fort_rarity::uncommon, 20 },
    { e_fort_rarity::rare, 20 },
    { e_fort_rarity::epic, 26 },
    { e_fort_rarity::legendary, 26 }
} },
{ hash_str("Raz's Explosive Bow"), {
    { e_fort_rarity::mythic, 1 }
} },
{ hash_str("Reality Seed"), {
    { e_fort_rarity::uncommon, 0 }
} },
{ hash_str("Reaper Sniper Rifle"), {
    { e_fort_rarity::common, 5 },
    { e_fort_rarity::uncommon, 3 },
    { e_fort_rarity::rare, 3 },
    { e_fort_rarity::epic, 3 },
    { e_fort_rarity::legendary, 3 }
} },
{ hash_str("Recon Scanner"), {
    { e_fort_rarity::rare, 2 }
} },
{ hash_str("Recycler"), {
    { e_fort_rarity::rare, 3 },
    { e_fort_rarity::epic, 3 },
    { e_fort_rarity::legendary, 3 }
} },
{ hash_str("Red-Eye Assault Rifle"), {
    { e_fort_rarity::common, 25 },
    { e_fort_rarity::uncommon, 25 },
    { e_fort_rarity::rare, 25 },
    { e_fort_rarity::epic, 25 },
    { e_fort_rarity::legendary, 25 }
} },
{ hash_str("Relik's MK-Alpha Assault Rifle"), {
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Repair Mod Box Spawner"), {
    { e_fort_rarity::common, 0 }
} },
{ hash_str("Revolver"), {
    { e_fort_rarity::common, 6 },
    { e_fort_rarity::uncommon, 6 },
    { e_fort_rarity::rare, 6 },
    { e_fort_rarity::epic, 6 },
    { e_fort_rarity::legendary, 6 }
} },
{ hash_str("Rey's Lightsaber"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Ringmaster's Boom Bolt"), {
    { e_fort_rarity::mythic, 3 }
} },
{ hash_str("Ripsaw Launcher"), {
    { e_fort_rarity::rare, 3 }
} },
{ hash_str("Rocket Launcher"), {
    { e_fort_rarity::common, 1 },
    { e_fort_rarity::uncommon, 1 },
    { e_fort_rarity::rare, 1 },
    { e_fort_rarity::epic, 1 },
    { e_fort_rarity::legendary, 1 }
} },
{ hash_str("Rocket Ram"), {
    { e_fort_rarity::rare, 3 }
} },
{ hash_str("Salt Lats"), {
    { e_fort_rarity::legendary, 0 }
} },
{ hash_str("Scoped Assault Rifle"), {
    { e_fort_rarity::uncommon, 15 },
    { e_fort_rarity::rare, 15 },
    { e_fort_rarity::epic, 20 },
    { e_fort_rarity::legendary, 20 }
} },
{ hash_str("Scoped Burst SMG"), {
    { e_fort_rarity::common, 32 },
    { e_fort_rarity::uncommon, 32 },
    { e_fort_rarity::rare, 32 },
    { e_fort_rarity::epic, 32 },
    { e_fort_rarity::legendary, 32 },
    { e_fort_rarity::mythic, 32 }
} },
{ hash_str("Scoped Revolver"), {
    { e_fort_rarity::epic, 6 },
    { e_fort_rarity::legendary, 6 }
} },
{ hash_str("Semi-Auto Pistol"), {
    { e_fort_rarity::common, 16 },
    { e_fort_rarity::uncommon, 16 },
    { e_fort_rarity::rare, 16 },
    { e_fort_rarity::epic, 16 },
    { e_fort_rarity::legendary, 16 }
} },
{ hash_str("Semi-Auto Sniper Rifle"), {
    { e_fort_rarity::uncommon, 10 },
    { e_fort_rarity::rare, 10 },
    { e_fort_rarity::epic, 10 },
    { e_fort_rarity::legendary, 10 }
} },
{ hash_str("Semi-Auto Suppressed Pistol"), {
    { e_fort_rarity::uncommon, 12 },
    { e_fort_rarity::rare, 12 },
    { e_fort_rarity::epic, 16 },
    { e_fort_rarity::legendary, 16 }
} },
{ hash_str("Sentinel Pump Shotgun"), {
    { e_fort_rarity::common, 4 },
    { e_fort_rarity::uncommon, 4 },
    { e_fort_rarity::rare, 4 },
    { e_fort_rarity::epic, 4 },
    { e_fort_rarity::legendary, 4 }
} },
{ hash_str("Shadow Midas' Drum Gun"), {
    { e_fort_rarity::mythic, 40 }
} },
{ hash_str("Shadow Tracker"), {
    { e_fort_rarity::transcendent, 16 }
} },
{ hash_str("Sharp Tooth Shotgun"), {
    { e_fort_rarity::uncommon, 4 },
    { e_fort_rarity::rare, 4 },
    { e_fort_rarity::epic, 4 },
    { e_fort_rarity::legendary, 4 }
} },
{ hash_str("Ship In a Bottle"), {
    { e_fort_rarity::mythic, 0 }
} },
{ hash_str("Shiva Shotgun"), {
    { e_fort_rarity::mythic, 5 }
} },
{ hash_str("Shockwave Hammer"), {
    { e_fort_rarity::epic, 3 }
} },
{ hash_str("Shogun X's Fire Oni Mask"), {
    { e_fort_rarity::mythic, 2 }
} },
{ hash_str("Sidearm Pistol"), {
    { e_fort_rarity::common, 15 },
    { e_fort_rarity::uncommon, 15 },
    { e_fort_rarity::rare, 15 },
    { e_fort_rarity::epic, 15 },
    { e_fort_rarity::legendary, 15 }
} },
{ hash_str("Sideways Minigun"), {
    { e_fort_rarity::common, 0 },
    { e_fort_rarity::uncommon, 0 },
    { e_fort_rarity::rare, 0 },
    { e_fort_rarity::epic, 0 },
    { e_fort_rarity::legendary, 0 },
    { e_fort_rarity::mythic, 0 }
} },
{ hash_str("Sideways Rifle"), {
    { e_fort_rarity::common, 0 },
    { e_fort_rarity::uncommon, 0 },
    { e_fort_rarity::rare, 0 },
    { e_fort_rarity::epic, 0 },
    { e_fort_rarity::legendary, 0 },
    { e_fort_rarity::mythic, 0 }
} },
{ hash_str("Sideways Scythe"), {
    { e_fort_rarity::common, -1 },
    { e_fort_rarity::uncommon, -1 },
    { e_fort_rarity::rare, -1 },
    { e_fort_rarity::epic, -1 },
    { e_fort_rarity::legendary, -1 },
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Sith Apprentice Lightsaber"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Six Shooter"), {
    { e_fort_rarity::uncommon, 6 },
    { e_fort_rarity::rare, 6 },
    { e_fort_rarity::epic, 6 }
} },
{ hash_str("Skye's Assault Rifle"), {
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Slone's Burst Assault Rifle"), {
    { e_fort_rarity::mythic, 21 }
} },
{ hash_str("Slone's Pulse Rifle"), {
    { e_fort_rarity::mythic, 16 }
} },
{ hash_str("Slone's Striker Burst Rifle"), {
    { e_fort_rarity::mythic, 26 }
} },
{ hash_str("Snoop Dogg's Drum Gun"), {
    { e_fort_rarity::mythic, 40 }
} },
{ hash_str("Snowball Launcher"), {
    { e_fort_rarity::uncommon, 4 },
    { e_fort_rarity::rare, 4 },
    { e_fort_rarity::epic, 4 },
    { e_fort_rarity::legendary, 4 }
} },
{ hash_str("Solunar Key"), {
    { e_fort_rarity::mythic, 0 }
} },
{ hash_str("Sovereign Shotgun"), {
    { e_fort_rarity::mythic, 6 }
} },
{ hash_str("Sovereign Sniper"), {
    { e_fort_rarity::common, 4 }
} },
{ hash_str("Spiked Bumper Mod Box Spawner"), {
    { e_fort_rarity::common, 0 }
} },
{ hash_str("Spire Assassin's Primal Shotgun"), {
    { e_fort_rarity::mythic, 12 }
} },
{ hash_str("Spire Assassin's Recycler"), {
    { e_fort_rarity::mythic, 3 }
} },
{ hash_str("Spire Guardian's Primal Assault Rifle"), {
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Stark Industries Energy Rifle"), {
    { e_fort_rarity::rare, 15 },
    { e_fort_rarity::epic, 15 },
    { e_fort_rarity::legendary, 15 }
} },
{ hash_str("Sticky Grenade Launcher"), {
    { e_fort_rarity::epic, 4 },
    { e_fort_rarity::legendary, 4 }
} },
{ hash_str("Stinger SMG"), {
    { e_fort_rarity::common, 30 },
    { e_fort_rarity::uncommon, 30 },
    { e_fort_rarity::rare, 30 },
    { e_fort_rarity::epic, 30 },
    { e_fort_rarity::legendary, 30 },
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Storm Scout"), {
    { e_fort_rarity::transcendent, 6 }
} },
{ hash_str("Storm Scout Sniper Rifle"), {
    { e_fort_rarity::epic, 6 },
    { e_fort_rarity::legendary, 6 }
} },
{ hash_str("Striker AR"), {
    { e_fort_rarity::common, 30 },
    { e_fort_rarity::uncommon, 25 },
    { e_fort_rarity::rare, 25 },
    { e_fort_rarity::epic, 25 },
    { e_fort_rarity::legendary, 25 }
} },
{ hash_str("Striker Burst Rifle"), {
    { e_fort_rarity::common, 20 },
    { e_fort_rarity::uncommon, 20 },
    { e_fort_rarity::rare, 20 },
    { e_fort_rarity::epic, 20 },
    { e_fort_rarity::legendary, 20 },
    { e_fort_rarity::mythic, 20 }
} },
{ hash_str("Striker Pump Shotgun"), {
    { e_fort_rarity::common, 5 },
    { e_fort_rarity::uncommon, 5 },
    { e_fort_rarity::rare, 5 },
    { e_fort_rarity::epic, 5 },
    { e_fort_rarity::legendary, 5 },
    { e_fort_rarity::mythic, 5 }
} },
{ hash_str("Submachine Gun"), {
    { e_fort_rarity::common, 35 },
    { e_fort_rarity::uncommon, 35 },
    { e_fort_rarity::rare, 35 },
    { e_fort_rarity::epic, 30 },
    { e_fort_rarity::legendary, 30 }
} },
{ hash_str("Suppressed Assault Rifle"), {
    { e_fort_rarity::rare, 30 },
    { e_fort_rarity::epic, 30 },
    { e_fort_rarity::legendary, 30 }
} },
{ hash_str("Suppressed Pistol"), {
    { e_fort_rarity::common, 16 },
    { e_fort_rarity::uncommon, 16 },
    { e_fort_rarity::rare, 16 },
    { e_fort_rarity::epic, 16 },
    { e_fort_rarity::legendary, 16 }
} },
{ hash_str("Suppressed Sniper Rifle"), {
    { e_fort_rarity::rare, 1 },
    { e_fort_rarity::epic, 1 },
    { e_fort_rarity::legendary, 1 }
} },
{ hash_str("Suppressed Submachine Gun"), {
    { e_fort_rarity::common, 30 },
    { e_fort_rarity::uncommon, 30 },
    { e_fort_rarity::rare, 30 },
    { e_fort_rarity::epic, 30 },
    { e_fort_rarity::legendary, 30 },
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Surgefire SMG"), {
    { e_fort_rarity::common, 40 },
    { e_fort_rarity::uncommon, 40 },
    { e_fort_rarity::rare, 40 },
    { e_fort_rarity::epic, 40 },
    { e_fort_rarity::legendary, 40 }
} },
{ hash_str("Sword"), {
    { e_fort_rarity::rare, 0 }
} },
{ hash_str("TNTina's Ka-Boom Bow"), {
    { e_fort_rarity::mythic, 1 }
} },
{ hash_str("Tactical Assault Rifle"), {
    { e_fort_rarity::common, 30 },
    { e_fort_rarity::uncommon, 30 },
    { e_fort_rarity::rare, 30 },
    { e_fort_rarity::epic, 30 },
    { e_fort_rarity::legendary, 30 }
} },
{ hash_str("Tactical DMR"), {
    { e_fort_rarity::common, 14 },
    { e_fort_rarity::uncommon, 14 },
    { e_fort_rarity::rare, 14 },
    { e_fort_rarity::epic, 14 },
    { e_fort_rarity::legendary, 14 }
} },
{ hash_str("Tactical Pistol"), {
    { e_fort_rarity::common, 15 },
    { e_fort_rarity::uncommon, 15 },
    { e_fort_rarity::rare, 15 },
    { e_fort_rarity::epic, 15 },
    { e_fort_rarity::legendary, 15 },
    { e_fort_rarity::mythic, 15 }
} },
{ hash_str("Tactical Shotgun"), {
    { e_fort_rarity::common, 8 },
    { e_fort_rarity::uncommon, 8 },
    { e_fort_rarity::rare, 8 },
    { e_fort_rarity::epic, 8 },
    { e_fort_rarity::legendary, 8 }
} },
{ hash_str("Tactical Submachine Gun"), {
    { e_fort_rarity::uncommon, 30 },
    { e_fort_rarity::rare, 30 },
    { e_fort_rarity::epic, 30 },
    { e_fort_rarity::legendary, 30 }
} },
{ hash_str("The Ageless Champion's Ex-Caliber Rifle"), {
    { e_fort_rarity::mythic, 3 }
} },
{ hash_str("The Ageless Champion's Shockwave Hammer"), {
    { e_fort_rarity::mythic, 5 }
} },
{ hash_str("The Big Chill"), {
    { e_fort_rarity::transcendent, 4 }
} },
{ hash_str("The Dub"), {
    { e_fort_rarity::transcendent, 2 }
} },
{ hash_str("The Foundation's MK-Seven Assault Rifle"), {
    { e_fort_rarity::mythic, 35 }
} },
{ hash_str("The Herald's Burst Rifle"), {
    { e_fort_rarity::mythic, 28 }
} },
{ hash_str("The Kneecapper"), {
    { e_fort_rarity::epic, 0 }
} },
{ hash_str("The Machinist's Combat Assault Rifle"), {
    { e_fort_rarity::mythic, 28 }
} },
{ hash_str("Thermal DMR"), {
    { e_fort_rarity::common, 20 },
    { e_fort_rarity::uncommon, 20 },
    { e_fort_rarity::rare, 20 },
    { e_fort_rarity::epic, 20 },
    { e_fort_rarity::legendary, 20 },
    { e_fort_rarity::mythic, 20 }
} },
{ hash_str("Thermal Scoped Assault Rifle"), {
    { e_fort_rarity::common, 15 },
    { e_fort_rarity::uncommon, 15 },
    { e_fort_rarity::rare, 15 },
    { e_fort_rarity::epic, 15 },
    { e_fort_rarity::legendary, 15 }
} },
{ hash_str("Thorne's Scoped Burst SMG"), {
    { e_fort_rarity::mythic, 32 }
} },
{ hash_str("Thorne's Vampiric Blade"), {
    { e_fort_rarity::mythic, 3 }
} },
{ hash_str("Thunder Burst SMG"), {
    { e_fort_rarity::common, 27 },
    { e_fort_rarity::uncommon, 24 },
    { e_fort_rarity::rare, 24 },
    { e_fort_rarity::epic, 24 },
    { e_fort_rarity::legendary, 24 }
} },
{ hash_str("Thunder Shotgun"), {
    { e_fort_rarity::common, 8 },
    { e_fort_rarity::uncommon, 8 },
    { e_fort_rarity::rare, 8 },
    { e_fort_rarity::epic, 8 },
    { e_fort_rarity::legendary, 8 }
} },
{ hash_str("Thunder Spears"), {
    { e_fort_rarity::mythic, 2 }
} },
{ hash_str("Thunderbolt of Zeus"), {
    { e_fort_rarity::mythic, 3 }
} },
{ hash_str("Totally Peter's Ranger Pistol"), {
    { e_fort_rarity::mythic, 15 }
} },
{ hash_str("Tow Hook Cannon"), {
    { e_fort_rarity::rare, 1 }
} },
{ hash_str("Tri-Beam Laser Rifle"), {
    { e_fort_rarity::epic, -1 }
} },
{ hash_str("Tumble Left"), {
    { e_fort_rarity::legendary, 0 }
} },
{ hash_str("Twin Mag Assault Rifle"), {
    { e_fort_rarity::common, 20 },
    { e_fort_rarity::uncommon, 20 },
    { e_fort_rarity::rare, 20 },
    { e_fort_rarity::epic, 20 },
    { e_fort_rarity::legendary, 20 },
    { e_fort_rarity::mythic, 20 }
} },
{ hash_str("Twin Mag SMG"), {
    { e_fort_rarity::common, 20 },
    { e_fort_rarity::uncommon, 20 },
    { e_fort_rarity::rare, 20 },
    { e_fort_rarity::epic, 20 },
    { e_fort_rarity::legendary, 20 }
} },
{ hash_str("Twinfire Auto Shotgun"), {
    { e_fort_rarity::common, 14 },
    { e_fort_rarity::uncommon, 14 },
    { e_fort_rarity::rare, 14 },
    { e_fort_rarity::epic, 14 },
    { e_fort_rarity::legendary, 14 }
} },
{ hash_str("Two-Shot Shotgun"), {
    { e_fort_rarity::common, 8 },
    { e_fort_rarity::uncommon, 8 },
    { e_fort_rarity::rare, 8 },
    { e_fort_rarity::epic, 8 },
    { e_fort_rarity::legendary, 8 },
    { e_fort_rarity::mythic, 8 }
} },
{ hash_str("Valeria's Hyper SMG"), {
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Veiled Precision SMG"), {
    { e_fort_rarity::common, 21 },
    { e_fort_rarity::uncommon, 21 },
    { e_fort_rarity::rare, 21 },
    { e_fort_rarity::epic, 21 },
    { e_fort_rarity::legendary, 21 }
} },
{ hash_str("Vocals"), {
    { e_fort_rarity::common, 20 }
} },
{ hash_str("WIP Mythic Red Dot AR"), {
    { e_fort_rarity::mythic, 35 }
} },
{ hash_str("War Machine's Arsenal"), {
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("War Machine's Auto Turret"), {
    { e_fort_rarity::epic, 30 }
} },
{ hash_str("Warforged Assault Rifle"), {
    { e_fort_rarity::common, 35 },
    { e_fort_rarity::uncommon, 35 },
    { e_fort_rarity::rare, 35 },
    { e_fort_rarity::epic, 35 },
    { e_fort_rarity::legendary, 35 }
} },
{ hash_str("Water Pistol"), {
    { e_fort_rarity::legendary, -1 }
} },
{ hash_str("Westar-34 Blaster Pistols"), {
    { e_fort_rarity::rare, -1 }
} },
{ hash_str("Wheel Grenade"), {
    { e_fort_rarity::uncommon, 0 }
} },
{ hash_str("Wildwasp Jar"), {
    { e_fort_rarity::rare, 0 }
} },
{ hash_str("Wind Grenade"), {
    { e_fort_rarity::rare, 0 }
} },
{ hash_str("Wood Stake Shotgun"), {
    { e_fort_rarity::rare, 4 },
    { e_fort_rarity::epic, 4 },
    { e_fort_rarity::legendary, 4 }
} },
{ hash_str("Wookiee Bowcaster"), {
    { e_fort_rarity::mythic, -1 }
} },
{ hash_str("Zapotron"), {
    { e_fort_rarity::legendary, 4 }
} },
{ hash_str("Zeus' Huntress DMR"), {
    { e_fort_rarity::mythic, 7 }
} },
{ hash_str("Zeus' Lightning Bolt"), {
    { e_fort_rarity::mythic, 3 }
} },
{ hash_str("Zyg and Choppy's Ray Gun"), {
    { e_fort_rarity::mythic, -1 }
} }
        };

        static inline std::map<std::string, std::map<e_fort_rarity, int>> weapon_damage = {
{ hash_str("A280-CFE Blaster Rifle"), {
    { e_fort_rarity::common, 26 },
    { e_fort_rarity::uncommon, 28 },
    { e_fort_rarity::rare, 29 },
    { e_fort_rarity::epic, 30 },
    { e_fort_rarity::legendary, 32 }
} },
{ hash_str("ACP Scatter Blaster"), {
    { e_fort_rarity::common, 99 },
    { e_fort_rarity::uncommon, 104 },
    { e_fort_rarity::rare, 109 },
    { e_fort_rarity::epic, 115 },
    { e_fort_rarity::legendary, 120 }
} },
{ hash_str("Alien Knockgun Launcher"), {
    { e_fort_rarity::legendary, 19 }
} },
{ hash_str("Amban Sniper Rifle"), {
    { e_fort_rarity::mythic, 110 }
} },
{ hash_str("Anvil Rocket Launcher"), {
    { e_fort_rarity::rare, 100 },
    { e_fort_rarity::epic, 105 },
    { e_fort_rarity::legendary, 110 }
} },
{ hash_str("Ares' Warforged Assault Rifle"), {
    { e_fort_rarity::mythic, 31 }
} },
{ hash_str("Assault Rifle"), {
    { e_fort_rarity::common, 30 },
    { e_fort_rarity::uncommon, 31 },
    { e_fort_rarity::rare, 33 },
    { e_fort_rarity::epic, 35 },
    { e_fort_rarity::legendary, 36 },
    { e_fort_rarity::mythic, 36 }
} },
{ hash_str("Auto Shotgun"), {
    { e_fort_rarity::common, 84 },
    { e_fort_rarity::uncommon, 88 },
    { e_fort_rarity::rare, 93 },
    { e_fort_rarity::epic, 98 },
    { e_fort_rarity::legendary, 103 },
    { e_fort_rarity::mythic, 108 }
} },
{ hash_str("Automatic Sniper Rifle"), {
    { e_fort_rarity::uncommon, 38 },
    { e_fort_rarity::rare, 40 },
    { e_fort_rarity::epic, 42 },
    { e_fort_rarity::legendary, 44 }
} },
{ hash_str("BARM-ST12 Scatter Blaster"), {
    { e_fort_rarity::common, 67 },
    { e_fort_rarity::uncommon, 71 },
    { e_fort_rarity::rare, 75 },
    { e_fort_rarity::epic, 79 },
    { e_fort_rarity::legendary, 82 }
} },
{ hash_str("BackPack Minigun"), {
    { e_fort_rarity::rare, 46 }
} },
{ hash_str("Ballistic Shield"), {
    { e_fort_rarity::epic, 19 }
} },
{ hash_str("Baron's Double Down Pistol"), {
    { e_fort_rarity::mythic, 102 }
} },
{ hash_str("Basic Hammer"), {
    { e_fort_rarity::common, 60 }
} },
{ hash_str("Basic Sword"), {
    { e_fort_rarity::common, 60 }
} },
{ hash_str("Bass"), {
    { e_fort_rarity::common, 31 }
} },
{ hash_str("Bender's Shiny Metal Raygun"), {
    { e_fort_rarity::rare, 11 },
    { e_fort_rarity::epic, 12 },
    { e_fort_rarity::legendary, 12 },
    { e_fort_rarity::mythic, 13 }
} },
{ hash_str("Big Wheel Grenade"), {
    { e_fort_rarity::uncommon, 100 }
} },
{ hash_str("Blizzard Grenade"), {
    { e_fort_rarity::rare, 5 }
} },
{ hash_str("Bolt-Action Sniper Rifle"), {
    { e_fort_rarity::common, 99 },
    { e_fort_rarity::uncommon, 25 },
    { e_fort_rarity::rare, 110 },
    { e_fort_rarity::epic, 116 },
    { e_fort_rarity::legendary, 121 }
} },
{ hash_str("Boom Billy"), {
    { e_fort_rarity::rare, 40 }
} },
{ hash_str("Boom Bolt"), {
    { e_fort_rarity::rare, 60 },
    { e_fort_rarity::epic, 63 },
    { e_fort_rarity::legendary, 66 }
} },
{ hash_str("Boom Bow"), {
    { e_fort_rarity::legendary, 100 }
} },
{ hash_str("Boom Sniper Rifle"), {
    { e_fort_rarity::transcendent, 75 }
} },
{ hash_str("Brutus' Minigun"), {
    { e_fort_rarity::mythic, 21 }
} },
{ hash_str("Bulletproof Tires Mod Box Spawner"), {
    { e_fort_rarity::common, 40 }
} },
{ hash_str("Burst AR"), {
    { e_fort_rarity::common, 50 }
} },
{ hash_str("Burst Assault Rifle"), {
    { e_fort_rarity::common, 31 },
    { e_fort_rarity::uncommon, 32 },
    { e_fort_rarity::rare, 34 },
    { e_fort_rarity::epic, 36 },
    { e_fort_rarity::legendary, 37 }
} },
{ hash_str("Burst Pulse Rifle"), {
    { e_fort_rarity::transcendent, 30 }
} },
{ hash_str("Burst Quad Launcher"), {
    { e_fort_rarity::num_rarity_values, 42 }
} },
{ hash_str("Burst SMG"), {
    { e_fort_rarity::common, 24 },
    { e_fort_rarity::uncommon, 25 },
    { e_fort_rarity::rare, 26 }
} },
{ hash_str("Burst Squad Heal"), {
    { e_fort_rarity::common, 105 }
} },
{ hash_str("Business Turret"), {
    { e_fort_rarity::epic, 40 }
} },
{ hash_str("CA-87 Jawa Scatter Blaster"), {
    { e_fort_rarity::rare, 162 }
} },
{ hash_str("CHITAURI ENERGY LAUNCHER"), {
    { e_fort_rarity::mythic, 100 }
} },
{ hash_str("CHITAURI LASER RIFLE"), {
    { e_fort_rarity::mythic, 75 }
} },
{ hash_str("CR-2 Blaster"), {
    { e_fort_rarity::common, 12 },
    { e_fort_rarity::uncommon, 12 },
    { e_fort_rarity::rare, 13 },
    { e_fort_rarity::epic, 14 },
    { e_fort_rarity::legendary, 14 }
} },
{ hash_str("Captain Phasma's F-11D Blaster"), {
    { e_fort_rarity::mythic, 29 }
} },
{ hash_str("Cerberus' Gatekeeper Shotgun"), {
    { e_fort_rarity::mythic, 97 }
} },
{ hash_str("Chains of Hades"), {
    { e_fort_rarity::epic, 70 }
} },
{ hash_str("Chainsaw (Auto)"), {
    { e_fort_rarity::epic, 60 }
} },
{ hash_str("Charge SMG"), {
    { e_fort_rarity::common, 15 },
    { e_fort_rarity::uncommon, 16 },
    { e_fort_rarity::rare, 17 },
    { e_fort_rarity::epic, 18 },
    { e_fort_rarity::legendary, 19 },
    { e_fort_rarity::mythic, 20 }
} },
{ hash_str("Charge Shotgun"), {
    { e_fort_rarity::common, 81 },
    { e_fort_rarity::uncommon, 86 },
    { e_fort_rarity::rare, 90 },
    { e_fort_rarity::epic, 95 },
    { e_fort_rarity::legendary, 99 }
} },
{ hash_str("Chrome Assault Rifle"), {
    { e_fort_rarity::common, 25 },
    { e_fort_rarity::uncommon, 24 },
    { e_fort_rarity::rare, 23 },
    { e_fort_rarity::epic, 22 },
    { e_fort_rarity::legendary, 22 },
    { e_fort_rarity::mythic, 23 }
} },
{ hash_str("Chrome Shotgun"), {
    { e_fort_rarity::common, 82 },
    { e_fort_rarity::uncommon, 86 },
    { e_fort_rarity::rare, 91 },
    { e_fort_rarity::epic, 96 },
    { e_fort_rarity::legendary, 100 },
    { e_fort_rarity::mythic, 105 }
} },
{ hash_str("Cluster Clinger"), {
    { e_fort_rarity::uncommon, 40 }
} },
{ hash_str("Cobra DMR"), {
    { e_fort_rarity::common, 36 },
    { e_fort_rarity::uncommon, 38 },
    { e_fort_rarity::rare, 40 },
    { e_fort_rarity::epic, 42 },
    { e_fort_rarity::legendary, 44 },
    { e_fort_rarity::mythic, 46 }
} },
{ hash_str("Combat Assault Rifle"), {
    { e_fort_rarity::common, 20 },
    { e_fort_rarity::uncommon, 21 },
    { e_fort_rarity::rare, 22 },
    { e_fort_rarity::epic, 23 },
    { e_fort_rarity::legendary, 24 },
    { e_fort_rarity::mythic, 25 }
} },
{ hash_str("Combat Pistol"), {
    { e_fort_rarity::common, 23 },
    { e_fort_rarity::uncommon, 25 },
    { e_fort_rarity::rare, 26 },
    { e_fort_rarity::epic, 27 },
    { e_fort_rarity::legendary, 29 }
} },
{ hash_str("Combat SMG"), {
    { e_fort_rarity::common, 18 },
    { e_fort_rarity::uncommon, 19 },
    { e_fort_rarity::rare, 20 },
    { e_fort_rarity::epic, 21 },
    { e_fort_rarity::legendary, 22 },
    { e_fort_rarity::mythic, 23 }
} },
{ hash_str("Combat Shotgun"), {
    { e_fort_rarity::common, 61 },
    { e_fort_rarity::uncommon, 65 },
    { e_fort_rarity::rare, 57 },
    { e_fort_rarity::epic, 60 },
    { e_fort_rarity::legendary, 63 }
} },
{ hash_str("Conductor Hand Cannon"), {
    { e_fort_rarity::mythic, 103 }
} },
{ hash_str("Cow Catcher Mod Box Spawner"), {
    { e_fort_rarity::common, 40 }
} },
{ hash_str("Crash Pad Jr."), {
    { e_fort_rarity::uncommon, 40 }
} },
{ hash_str("Crossbow"), {
    { e_fort_rarity::rare, 65 },
    { e_fort_rarity::epic, 68 }
} },
{ hash_str("Crossbow MoonFlak"), {
    { e_fort_rarity::mythic, 69 }
} },
{ hash_str("Cuddle Fish"), {
    { e_fort_rarity::rare, 100 }
} },
{ hash_str("Cupid's Crossbow"), {
    { e_fort_rarity::epic, 68 }
} },
{ hash_str("Cybertron Cannon"), {
    { e_fort_rarity::mythic, 110 }
} },
{ hash_str("DC-15 Blaster Rifle"), {
    { e_fort_rarity::mythic, 37 }
} },
{ hash_str("DC-15 Heavy Blaster Rifle"), {
    { e_fort_rarity::common, 36 },
    { e_fort_rarity::uncommon, 38 },
    { e_fort_rarity::rare, 40 },
    { e_fort_rarity::epic, 42 },
    { e_fort_rarity::legendary, 44 }
} },
{ hash_str("DL-44 Blaster Pistol"), {
    { e_fort_rarity::common, 33 },
    { e_fort_rarity::uncommon, 35 },
    { e_fort_rarity::rare, 37 },
    { e_fort_rarity::epic, 39 },
    { e_fort_rarity::legendary, 41 }
} },
{ hash_str("DLT-19 Blaster Rifle"), {
    { e_fort_rarity::common, 21 },
    { e_fort_rarity::uncommon, 22 },
    { e_fort_rarity::rare, 23 },
    { e_fort_rarity::epic, 24 },
    { e_fort_rarity::legendary, 25 }
} },
{ hash_str("DMR"), {
    { e_fort_rarity::common, 45 },
    { e_fort_rarity::uncommon, 48 },
    { e_fort_rarity::rare, 50 },
    { e_fort_rarity::epic, 53 },
    { e_fort_rarity::legendary, 55 },
    { e_fort_rarity::mythic, 58 }
} },
{ hash_str("Darth Vader's Lightsaber"), {
    { e_fort_rarity::mythic, 45 }
} },
{ hash_str("Deadpool's Hand Cannons"), {
    { e_fort_rarity::mythic, 21 }
} },
{ hash_str("Diamond Heart's Enforcer AR"), {
    { e_fort_rarity::mythic, 40 }
} },
{ hash_str("Diamond's Thermal DMR"), {
    { e_fort_rarity::mythic, 40 }
} },
{ hash_str("Doctor Doom's Monarch Pistol"), {
    { e_fort_rarity::mythic, 49 }
} },
{ hash_str("Doctor Doom's Mystical Bomb"), {
    { e_fort_rarity::mythic, 1 }
} },
{ hash_str("Double Barrel Shotgun"), {
    { e_fort_rarity::epic, 114 },
    { e_fort_rarity::legendary, 120 }
} },
{ hash_str("Dragon's Breath Shotgun"), {
    { e_fort_rarity::epic, 158 },
    { e_fort_rarity::legendary, 165 }
} },
{ hash_str("Dragon's Breath Sniper"), {
    { e_fort_rarity::transcendent, 121 }
} },
{ hash_str("Drum Gun"), {
    { e_fort_rarity::common, 37 },
    { e_fort_rarity::uncommon, 21 },
    { e_fort_rarity::rare, 22 },
    { e_fort_rarity::epic, 23 },
    { e_fort_rarity::legendary, 24 }
} },
{ hash_str("Drum Shotgun"), {
    { e_fort_rarity::common, 57 },
    { e_fort_rarity::uncommon, 60 },
    { e_fort_rarity::rare, 63 },
    { e_fort_rarity::epic, 67 },
    { e_fort_rarity::legendary, 69 }
} },
{ hash_str("Drums"), {
    { e_fort_rarity::common, 23 }
} },
{ hash_str("Dual Fiend Hunters"), {
    { e_fort_rarity::common, 28 },
    { e_fort_rarity::uncommon, 29 },
    { e_fort_rarity::rare, 31 },
    { e_fort_rarity::epic, 33 },
    { e_fort_rarity::legendary, 34 }
} },
{ hash_str("Dual Micro SMGs"), {
    { e_fort_rarity::common, 9 },
    { e_fort_rarity::uncommon, 10 },
    { e_fort_rarity::rare, 11 },
    { e_fort_rarity::epic, 12 },
    { e_fort_rarity::legendary, 13 }
} },
{ hash_str("Dual Pistols"), {
    { e_fort_rarity::rare, 40 },
    { e_fort_rarity::epic, 42 }
} },
{ hash_str("Dual Shot Glocks"), {
    { e_fort_rarity::legendary, 44 }
} },
{ hash_str("Dual Suppressed Pistols"), {
    { e_fort_rarity::uncommon, 38 },
    { e_fort_rarity::rare, 40 },
    { e_fort_rarity::epic, 42 }
} },
{ hash_str("Dynamite"), {
    { e_fort_rarity::common, 19 }
} },
{ hash_str("E-11 Blaster"), {
    { e_fort_rarity::common, 25 },
    { e_fort_rarity::uncommon, 27 },
    { e_fort_rarity::rare, 28 },
    { e_fort_rarity::epic, 29 },
    { e_fort_rarity::legendary, 31 }
} },
{ hash_str("E-11 Blaster Rifle"), {
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Egg Launcher"), {
    { e_fort_rarity::uncommon, 67 },
    { e_fort_rarity::rare, 70 },
    { e_fort_rarity::epic, 74 },
    { e_fort_rarity::legendary, 77 }
} },
{ hash_str("Electric Gun (Elephant Garlic)"), {
    { e_fort_rarity::epic, 75 }
} },
{ hash_str("Emma Frost's Striker Burst AR"), {
    { e_fort_rarity::mythic, 37 }
} },
{ hash_str("Enemy Bot Grenade"), {
    { e_fort_rarity::common, 40 }
} },
{ hash_str("Enforcer AR"), {
    { e_fort_rarity::common, 65 },
    { e_fort_rarity::uncommon, 33 },
    { e_fort_rarity::rare, 35 },
    { e_fort_rarity::epic, 37 },
    { e_fort_rarity::legendary, 39 }
} },
{ hash_str("Enhanced A280-CFE Blaster Rifle"), {
    { e_fort_rarity::mythic, 33 }
} },
{ hash_str("Enhanced DL-44 Blaster Pistol"), {
    { e_fort_rarity::mythic, 43 }
} },
{ hash_str("Enhanced Drum Shotgun"), {
    { e_fort_rarity::mythic, 64 }
} },
{ hash_str("Enhanced FlapJack Rifle"), {
    { e_fort_rarity::mythic, 32 }
} },
{ hash_str("Enhanced Fury Assault Rifle"), {
    { e_fort_rarity::mythic, 28 }
} },
{ hash_str("Enhanced Havoc Shotgun"), {
    { e_fort_rarity::mythic, 138 }
} },
{ hash_str("Enhanced Holo Twister Assault Rifle"), {
    { e_fort_rarity::mythic, 35 }
} },
{ hash_str("Enhanced IQA-11 Marksman Blaster Rifle"), {
    { e_fort_rarity::mythic, 76 }
} },
{ hash_str("Enhanced Infiltrator Pump Shotgun"), {
    { e_fort_rarity::mythic, 97 }
} },
{ hash_str("Enhanced Oni Shotgun"), {
    { e_fort_rarity::mythic, 109 }
} },
{ hash_str("Enhanced Sentinel Pump Shotgun"), {
    { e_fort_rarity::mythic, 118 }
} },
{ hash_str("Enhanced Surgefire SMG"), {
    { e_fort_rarity::mythic, 16 }
} },
{ hash_str("Enhanced Twinfire Auto Shotgun"), {
    { e_fort_rarity::mythic, 82 }
} },
{ hash_str("Ex-Caliber Rifle"), {
    { e_fort_rarity::common, 35 },
    { e_fort_rarity::uncommon, 40 },
    { e_fort_rarity::rare, 45 },
    { e_fort_rarity::epic, 55 },
    { e_fort_rarity::legendary, 65 }
} },
{ hash_str("Explosive Batarang"), {
    { e_fort_rarity::mythic, 50 }
} },
{ hash_str("Explosive Goo Gun"), {
    { e_fort_rarity::rare, 16 }
} },
{ hash_str("Explosive Repeater Rifle"), {
    { e_fort_rarity::common, 32 },
    { e_fort_rarity::uncommon, 34 },
    { e_fort_rarity::rare, 36 },
    { e_fort_rarity::epic, 38 },
    { e_fort_rarity::legendary, 40 },
    { e_fort_rarity::mythic, 45 }
} },
{ hash_str("F-11D Blaster"), {
    { e_fort_rarity::common, 23 },
    { e_fort_rarity::uncommon, 24 },
    { e_fort_rarity::rare, 25 },
    { e_fort_rarity::epic, 26 },
    { e_fort_rarity::legendary, 28 }
} },
{ hash_str("Fiend Hunter Crossbow"), {
    { e_fort_rarity::epic, 50 }
} },
{ hash_str("Fire Oni Mask"), {
    { e_fort_rarity::epic, 100 }
} },
{ hash_str("Firefly Jar"), {
    { e_fort_rarity::rare, 40 }
} },
{ hash_str("Firework Flare Gun"), {
    { e_fort_rarity::rare, 60 }
} },
{ hash_str("First Order Blaster Rifle"), {
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Flapjack Rifle"), {
    { e_fort_rarity::common, 25 },
    { e_fort_rarity::uncommon, 27 },
    { e_fort_rarity::rare, 28 },
    { e_fort_rarity::epic, 29 },
    { e_fort_rarity::legendary, 31 }
} },
{ hash_str("Flare Gun"), {
    { e_fort_rarity::rare, 60 }
} },
{ hash_str("Flint-Knock Pistol"), {
    { e_fort_rarity::common, 86 },
    { e_fort_rarity::uncommon, 90 }
} },
{ hash_str("Frenzy Auto Shotgun"), {
    { e_fort_rarity::common, 100 },
    { e_fort_rarity::uncommon, 65 },
    { e_fort_rarity::rare, 68 },
    { e_fort_rarity::epic, 71 },
    { e_fort_rarity::legendary, 75 }
} },
{ hash_str("Friendly Bot Grenade"), {
    { e_fort_rarity::common, 40 }
} },
{ hash_str("Frozen"), {
    { e_fort_rarity::num_rarity_values, 20 }
} },
{ hash_str("Fury Assault Rifle"), {
    { e_fort_rarity::common, 22 },
    { e_fort_rarity::uncommon, 23 },
    { e_fort_rarity::rare, 24 },
    { e_fort_rarity::epic, 25 },
    { e_fort_rarity::legendary, 26 }
} },
{ hash_str("Gatekeeper Shotgun"), {
    { e_fort_rarity::common, 76 },
    { e_fort_rarity::uncommon, 80 },
    { e_fort_rarity::rare, 84 },
    { e_fort_rarity::epic, 88 },
    { e_fort_rarity::legendary, 92 }
} },
{ hash_str("Grappler Bow"), {
    { e_fort_rarity::transcendent, 89 }
} },
{ hash_str("Grenade Launcher"), {
    { e_fort_rarity::rare, 100 },
    { e_fort_rarity::epic, 105 },
    { e_fort_rarity::legendary, 110 }
} },
{ hash_str("Guided Missile"), {
    { e_fort_rarity::epic, 105 },
    { e_fort_rarity::legendary, 110 }
} },
{ hash_str("Guitar"), {
    { e_fort_rarity::common, 31 }
} },
{ hash_str("Gunnar's Stinger SMG"), {
    { e_fort_rarity::mythic, 23 }
} },
{ hash_str("Gwenpool's Dual Micro SMGs"), {
    { e_fort_rarity::mythic, 14 }
} },
{ hash_str("Hades' Harbinger SMG"), {
    { e_fort_rarity::mythic, 23 }
} },
{ hash_str("Hammer Assault Rifle"), {
    { e_fort_rarity::common, 27 },
    { e_fort_rarity::uncommon, 29 },
    { e_fort_rarity::rare, 30 },
    { e_fort_rarity::epic, 32 },
    { e_fort_rarity::legendary, 33 },
    { e_fort_rarity::mythic, 35 }
} },
{ hash_str("Hammer Pump Shotgun"), {
    { e_fort_rarity::common, 150 },
    { e_fort_rarity::uncommon, 89 },
    { e_fort_rarity::rare, 94 },
    { e_fort_rarity::epic, 99 },
    { e_fort_rarity::legendary, 103 }
} },
{ hash_str("Hand Axe"), {
    { e_fort_rarity::rare, 60 }
} },
{ hash_str("Hand Cannon"), {
    { e_fort_rarity::common, 50 },
    { e_fort_rarity::rare, 76 },
    { e_fort_rarity::epic, 75 },
    { e_fort_rarity::legendary, 78 }
} },
{ hash_str("Harbinger SMG"), {
    { e_fort_rarity::common, 17 },
    { e_fort_rarity::uncommon, 18 },
    { e_fort_rarity::rare, 19 },
    { e_fort_rarity::epic, 20 },
    { e_fort_rarity::legendary, 21 }
} },
{ hash_str("Harpoon Gun"), {
    { e_fort_rarity::rare, 75 }
} },
{ hash_str("Havoc Pump Shotgun"), {
    { e_fort_rarity::common, 108 },
    { e_fort_rarity::uncommon, 114 },
    { e_fort_rarity::rare, 120 },
    { e_fort_rarity::epic, 126 },
    { e_fort_rarity::legendary, 132 }
} },
{ hash_str("Havoc Suppressed Assault Rifle"), {
    { e_fort_rarity::common, 22 },
    { e_fort_rarity::uncommon, 23 },
    { e_fort_rarity::rare, 24 },
    { e_fort_rarity::epic, 25 },
    { e_fort_rarity::legendary, 26 },
    { e_fort_rarity::mythic, 28 }
} },
{ hash_str("Heart's Havoc Suppressed Rifle"), {
    { e_fort_rarity::mythic, 28 }
} },
{ hash_str("Heavy Assault Rifle"), {
    { e_fort_rarity::common, 36 },
    { e_fort_rarity::uncommon, 38 },
    { e_fort_rarity::rare, 40 },
    { e_fort_rarity::epic, 42 },
    { e_fort_rarity::legendary, 44 }
} },
{ hash_str("Heavy Impact Sniper Rifle"), {
    { e_fort_rarity::rare, 125 },
    { e_fort_rarity::epic, 131 },
    { e_fort_rarity::legendary, 138 }
} },
{ hash_str("Heavy Shotgun"), {
    { e_fort_rarity::common, 63 },
    { e_fort_rarity::uncommon, 67 },
    { e_fort_rarity::rare, 70 },
    { e_fort_rarity::epic, 73 },
    { e_fort_rarity::legendary, 77 }
} },
{ hash_str("Heavy Sniper Rifle"), {
    { e_fort_rarity::rare, 120 },
    { e_fort_rarity::epic, 126 },
    { e_fort_rarity::legendary, 132 },
    { e_fort_rarity::mythic, 138 }
} },
{ hash_str("Heisted Accelerant Shotgun"), {
    { e_fort_rarity::transcendent, 98 }
} },
{ hash_str("Heisted Blink Mag SMG"), {
    { e_fort_rarity::transcendent, 21 }
} },
{ hash_str("Heisted Breacher Shotgun"), {
    { e_fort_rarity::transcendent, 106 }
} },
{ hash_str("Heisted Explosive Assault Rifle"), {
    { e_fort_rarity::transcendent, 30 }
} },
{ hash_str("Heisted Run 'N' Gun SMG"), {
    { e_fort_rarity::transcendent, 18 }
} },
{ hash_str("High Stakes' Shotgun"), {
    { e_fort_rarity::mythic, 106 }
} },
{ hash_str("Highcard's Havoc Suppressed Rifle"), {
    { e_fort_rarity::mythic, 28 }
} },
{ hash_str("Hitscan AR"), {
    { e_fort_rarity::transcendent, 27 }
} },
{ hash_str("Holo Twister Assault Rifle"), {
    { e_fort_rarity::common, 27 },
    { e_fort_rarity::uncommon, 29 },
    { e_fort_rarity::rare, 30 },
    { e_fort_rarity::epic, 32 },
    { e_fort_rarity::legendary, 33 }
} },
{ hash_str("Hop Rock Dualies"), {
    { e_fort_rarity::transcendent, 44 }
} },
{ hash_str("Hunter Bolt-Action Sniper"), {
    { e_fort_rarity::common, 90 },
    { e_fort_rarity::uncommon, 95 },
    { e_fort_rarity::rare, 100 },
    { e_fort_rarity::epic, 105 },
    { e_fort_rarity::legendary, 110 }
} },
{ hash_str("Hunting Rifle"), {
    { e_fort_rarity::uncommon, 86 },
    { e_fort_rarity::rare, 91 },
    { e_fort_rarity::epic, 96 },
    { e_fort_rarity::legendary, 100 },
    { e_fort_rarity::mythic, 100 }
} },
{ hash_str("Huntmaster Saber's Thermal Rifle"), {
    { e_fort_rarity::mythic, 32 }
} },
{ hash_str("Huntress DMR"), {
    { e_fort_rarity::uncommon, 62 },
    { e_fort_rarity::rare, 65 },
    { e_fort_rarity::epic, 68 },
    { e_fort_rarity::legendary, 72 }
} },
{ hash_str("Hyper SMG"), {
    { e_fort_rarity::common, 26 },
    { e_fort_rarity::uncommon, 14 },
    { e_fort_rarity::rare, 15 },
    { e_fort_rarity::epic, 16 },
    { e_fort_rarity::legendary, 16 }
} },
{ hash_str("IQA-11 Marksman Blaster Rifle"), {
    { e_fort_rarity::uncommon, 63 },
    { e_fort_rarity::rare, 66 },
    { e_fort_rarity::epic, 69 },
    { e_fort_rarity::legendary, 73 }
} },
{ hash_str("Infantry Rifle"), {
    { e_fort_rarity::common, 36 },
    { e_fort_rarity::uncommon, 38 },
    { e_fort_rarity::rare, 40 },
    { e_fort_rarity::epic, 42 },
    { e_fort_rarity::legendary, 44 }
} },
{ hash_str("Infiltrator Pump Shotgun"), {
    { e_fort_rarity::common, 76 },
    { e_fort_rarity::uncommon, 80 },
    { e_fort_rarity::rare, 84 },
    { e_fort_rarity::epic, 89 },
    { e_fort_rarity::legendary, 92 }
} },
{ hash_str("Inkquisitor's Suppressed SMG"), {
    { e_fort_rarity::mythic, 24 }
} },
{ hash_str("Iron Man's Repulsor Gauntlets"), {
    { e_fort_rarity::mythic, 20 }
} },
{ hash_str("Iron Man’s Combat Kit"), {
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Jedi Padawan Lightsaber"), {
    { e_fort_rarity::mythic, 45 }
} },
{ hash_str("Jedi Padawan Lightsaber (Blue)"), {
    { e_fort_rarity::mythic, 45 }
} },
{ hash_str("Jedi Padawan Lightsaber (Green)"), {
    { e_fort_rarity::mythic, 45 }
} },
{ hash_str("Jedi Training Lightsaber"), {
    { e_fort_rarity::mythic, 45 }
} },
{ hash_str("Jules' Drum Gun"), {
    { e_fort_rarity::mythic, 24 }
} },
{ hash_str("Kinetic Blade"), {
    { e_fort_rarity::rare, 70 },
    { e_fort_rarity::epic, 70 },
    { e_fort_rarity::legendary, 70 }
} },
{ hash_str("Kit's Charge Shotgun"), {
    { e_fort_rarity::mythic, 104 }
} },
{ hash_str("Kylo Ren's Lightsaber"), {
    { e_fort_rarity::mythic, 45 }
} },
{ hash_str("Kymera Ray Gun"), {
    { e_fort_rarity::rare, 9 },
    { e_fort_rarity::epic, 10 },
    { e_fort_rarity::legendary, 11 },
    { e_fort_rarity::mythic, 12 }
} },
{ hash_str("Lawless Accelerant Holo Twister AR"), {
    { e_fort_rarity::transcendent, 28 }
} },
{ hash_str("Lawless Explosive Mammoth Pistol"), {
    { e_fort_rarity::transcendent, 50 }
} },
{ hash_str("Lawless HopRock SMG"), {
    { e_fort_rarity::transcendent, 19 }
} },
{ hash_str("Legacy Dragon's Breath Shotgun"), {
    { e_fort_rarity::epic, 158 },
    { e_fort_rarity::legendary, 165 }
} },
{ hash_str("Legacy Tactical Assault Rifle"), {
    { e_fort_rarity::rare, 22 },
    { e_fort_rarity::epic, 23 },
    { e_fort_rarity::legendary, 24 }
} },
{ hash_str("Lever Action Rifle"), {
    { e_fort_rarity::common, 49 },
    { e_fort_rarity::uncommon, 52 },
    { e_fort_rarity::rare, 55 },
    { e_fort_rarity::epic, 58 },
    { e_fort_rarity::legendary, 61 }
} },
{ hash_str("Lever Action Shotgun"), {
    { e_fort_rarity::common, 93 },
    { e_fort_rarity::uncommon, 98 },
    { e_fort_rarity::rare, 103 },
    { e_fort_rarity::epic, 108 },
    { e_fort_rarity::legendary, 114 }
} },
{ hash_str("Light Machine Gun"), {
    { e_fort_rarity::common, 23 },
    { e_fort_rarity::uncommon, 24 },
    { e_fort_rarity::rare, 25 },
    { e_fort_rarity::epic, 26 },
    { e_fort_rarity::legendary, 28 }
} },
{ hash_str("Lock On Pistol"), {
    { e_fort_rarity::rare, 25 }
} },
{ hash_str("Lucille"), {
    { e_fort_rarity::mythic, 60 }
} },
{ hash_str("Luke's Blue Lightsaber"), {
    { e_fort_rarity::mythic, 45 }
} },
{ hash_str("Luke's Green Lightsaber"), {
    { e_fort_rarity::mythic, 45 }
} },
{ hash_str("Luke's Lightsaber"), {
    { e_fort_rarity::mythic, 45 }
} },
{ hash_str("MK-Alpha Assault Rifle"), {
    { e_fort_rarity::common, 22 },
    { e_fort_rarity::uncommon, 23 },
    { e_fort_rarity::rare, 24 },
    { e_fort_rarity::epic, 25 },
    { e_fort_rarity::legendary, 26 }
} },
{ hash_str("MK-Seven Assault Rifle"), {
    { e_fort_rarity::common, 18 },
    { e_fort_rarity::uncommon, 19 },
    { e_fort_rarity::rare, 20 },
    { e_fort_rarity::epic, 21 },
    { e_fort_rarity::legendary, 22 }
} },
{ hash_str("Mace Windu's Lightsaber"), {
    { e_fort_rarity::mythic, 45 }
} },
{ hash_str("Machine Gun Mod Box Spawner"), {
    { e_fort_rarity::common, 40 }
} },
{ hash_str("Machine Pistol"), {
    { e_fort_rarity::common, 15 },
    { e_fort_rarity::uncommon, 16 },
    { e_fort_rarity::rare, 17 }
} },
{ hash_str("Machine SMG"), {
    { e_fort_rarity::common, 14 },
    { e_fort_rarity::uncommon, 15 },
    { e_fort_rarity::rare, 16 },
    { e_fort_rarity::epic, 17 },
    { e_fort_rarity::legendary, 18 }
} },
{ hash_str("Makeshift Bow"), {
    { e_fort_rarity::common, 50 },
    { e_fort_rarity::uncommon, 52 }
} },
{ hash_str("Makeshift Revolver"), {
    { e_fort_rarity::common, 45 },
    { e_fort_rarity::uncommon, 48 },
    { e_fort_rarity::rare, 50 }
} },
{ hash_str("Makeshift Rifle"), {
    { e_fort_rarity::common, 30 },
    { e_fort_rarity::uncommon, 31 },
    { e_fort_rarity::rare, 33 }
} },
{ hash_str("Makeshift Shotgun"), {
    { e_fort_rarity::common, 88 },
    { e_fort_rarity::uncommon, 93 },
    { e_fort_rarity::rare, 98 }
} },
{ hash_str("Makeshift Submachine Gun"), {
    { e_fort_rarity::common, 17 },
    { e_fort_rarity::uncommon, 18 },
    { e_fort_rarity::rare, 19 }
} },
{ hash_str("Mammoth Pistol"), {
    { e_fort_rarity::common, 89 },
    { e_fort_rarity::uncommon, 91 },
    { e_fort_rarity::rare, 94 },
    { e_fort_rarity::epic, 97 },
    { e_fort_rarity::legendary, 99 }
} },
{ hash_str("Marksman Six Shooter"), {
    { e_fort_rarity::transcendent, 24 }
} },
{ hash_str("Maven Auto Shotgun"), {
    { e_fort_rarity::common, 77 },
    { e_fort_rarity::uncommon, 81 },
    { e_fort_rarity::rare, 85 },
    { e_fort_rarity::epic, 89 },
    { e_fort_rarity::legendary, 94 }
} },
{ hash_str("Mechanical Bow"), {
    { e_fort_rarity::rare, 75 }
} },
{ hash_str("Mechanical Explosive Bow"), {
    { e_fort_rarity::rare, 75 },
    { e_fort_rarity::epic, 79 },
    { e_fort_rarity::legendary, 83 }
} },
{ hash_str("Mechanical Shockwave Bow"), {
    { e_fort_rarity::rare, 75 },
    { e_fort_rarity::epic, 79 },
    { e_fort_rarity::legendary, 83 }
} },
{ hash_str("Megalo Don's Combat Shotgun"), {
    { e_fort_rarity::mythic, 78 }
} },
{ hash_str("Meowdas' Peow Peow Rifle"), {
    { e_fort_rarity::mythic, 44 }
} },
{ hash_str("Meowscle's Peow Peow Rifle"), {
    { e_fort_rarity::mythic, 44 }
} },
{ hash_str("Midas' Drum Gun"), {
    { e_fort_rarity::mythic, 25 }
} },
{ hash_str("Midas' Drum Gun (OG)"), {
    { e_fort_rarity::mythic, 24 }
} },
{ hash_str("Minigun"), {
    { e_fort_rarity::rare, 19 },
    { e_fort_rarity::epic, 20 },
    { e_fort_rarity::legendary, 21 }
} },
{ hash_str("Modular Monarch Pistol"), {
    { e_fort_rarity::common, 39 },
    { e_fort_rarity::uncommon, 41 },
    { e_fort_rarity::rare, 43 },
    { e_fort_rarity::epic, 45 },
    { e_fort_rarity::legendary, 47 }
} },
{ hash_str("Modular Sovereign Shotgun"), {
    { e_fort_rarity::common, 82 },
    { e_fort_rarity::uncommon, 87 },
    { e_fort_rarity::rare, 91 },
    { e_fort_rarity::epic, 96 },
    { e_fort_rarity::legendary, 100 }
} },
{ hash_str("Monarch Pistol"), {
    { e_fort_rarity::mythic, 49 }
} },
{ hash_str("Montague's Enforcer AR"), {
    { e_fort_rarity::mythic, 37 }
} },
{ hash_str("Montague's Nemesis AR"), {
    { e_fort_rarity::mythic, 37 }
} },
{ hash_str("Mortar Mod Box Spawner"), {
    { e_fort_rarity::common, 40 }
} },
{ hash_str("Mysterio's Sovereign Shotgun"), {
    { e_fort_rarity::mythic, 105 }
} },
{ hash_str("Nemesis AR"), {
    { e_fort_rarity::common, 40 },
    { e_fort_rarity::uncommon, 30 },
    { e_fort_rarity::rare, 32 },
    { e_fort_rarity::epic, 34 },
    { e_fort_rarity::legendary, 35 }
} },
{ hash_str("Night Hawk"), {
    { e_fort_rarity::transcendent, 44 }
} },
{ hash_str("Night Rose Veiled Precision SMG"), {
    { e_fort_rarity::mythic, 20 }
} },
{ hash_str("Nisha's Striker AR"), {
    { e_fort_rarity::mythic, 31 }
} },
{ hash_str("Nitro Barrel Spawner"), {
    { e_fort_rarity::common, 40 }
} },
{ hash_str("Obi-Wan's Lightsaber"), {
    { e_fort_rarity::mythic, 45 }
} },
{ hash_str("Ocean's Burst Assault Rifle"), {
    { e_fort_rarity::mythic, 39 }
} },
{ hash_str("Off Road Tires Mod Box Spawner"), {
    { e_fort_rarity::common, 40 }
} },
{ hash_str("Oni Shotgun"), {
    { e_fort_rarity::common, 85 },
    { e_fort_rarity::uncommon, 90 },
    { e_fort_rarity::rare, 95 },
    { e_fort_rarity::epic, 99 },
    { e_fort_rarity::legendary, 105 }
} },
{ hash_str("Oscar's Frenzy Auto Shotgun"), {
    { e_fort_rarity::mythic, 78 }
} },
{ hash_str("Overclocked Pulse Rifle"), {
    { e_fort_rarity::mythic, 38 }
} },
{ hash_str("Paper Bomb Kunai"), {
    { e_fort_rarity::mythic, 30 }
} },
{ hash_str("Peter Griffin's Hammer Pump Shotgun"), {
    { e_fort_rarity::mythic, 108 }
} },
{ hash_str("Pistol"), {
    { e_fort_rarity::common, 24 },
    { e_fort_rarity::uncommon, 25 },
    { e_fort_rarity::rare, 26 },
    { e_fort_rarity::epic, 28 },
    { e_fort_rarity::legendary, 29 }
} },
{ hash_str("Plasma Cannon"), {
    { e_fort_rarity::legendary, 33 }
} },
{ hash_str("Primal Bow"), {
    { e_fort_rarity::rare, 75 }
} },
{ hash_str("Primal Flame Bow"), {
    { e_fort_rarity::rare, 75 },
    { e_fort_rarity::epic, 79 },
    { e_fort_rarity::legendary, 83 }
} },
{ hash_str("Primal Pistol"), {
    { e_fort_rarity::uncommon, 36 },
    { e_fort_rarity::rare, 38 },
    { e_fort_rarity::epic, 40 },
    { e_fort_rarity::legendary, 42 }
} },
{ hash_str("Primal Rifle"), {
    { e_fort_rarity::uncommon, 30 },
    { e_fort_rarity::rare, 32 },
    { e_fort_rarity::epic, 34 },
    { e_fort_rarity::legendary, 35 }
} },
{ hash_str("Primal SMG"), {
    { e_fort_rarity::uncommon, 19 },
    { e_fort_rarity::rare, 20 },
    { e_fort_rarity::epic, 21 },
    { e_fort_rarity::legendary, 22 }
} },
{ hash_str("Primal Shotgun"), {
    { e_fort_rarity::uncommon, 52 },
    { e_fort_rarity::rare, 55 },
    { e_fort_rarity::epic, 58 },
    { e_fort_rarity::legendary, 60 }
} },
{ hash_str("Primal Stink Bow"), {
    { e_fort_rarity::rare, 75 },
    { e_fort_rarity::epic, 79 },
    { e_fort_rarity::legendary, 83 }
} },
{ hash_str("Prime Shotgun"), {
    { e_fort_rarity::common, 75 },
    { e_fort_rarity::uncommon, 79 },
    { e_fort_rarity::rare, 83 },
    { e_fort_rarity::epic, 88 },
    { e_fort_rarity::legendary, 91 },
    { e_fort_rarity::mythic, 96 }
} },
{ hash_str("Proximity Grenade Launcher"), {
    { e_fort_rarity::epic, 67 },
    { e_fort_rarity::legendary, 70 }
} },
{ hash_str("Proximity Mine"), {
    { e_fort_rarity::rare, 50 },
    { e_fort_rarity::epic, 50 }
} },
{ hash_str("Pulse Rifle"), {
    { e_fort_rarity::rare, 33 },
    { e_fort_rarity::epic, 35 },
    { e_fort_rarity::legendary, 36 }
} },
{ hash_str("Pump Shotgun"), {
    { e_fort_rarity::common, 84 },
    { e_fort_rarity::uncommon, 92 },
    { e_fort_rarity::rare, 100 },
    { e_fort_rarity::epic, 108 },
    { e_fort_rarity::legendary, 116 }
} },
{ hash_str("Pumpkin Launcher"), {
    { e_fort_rarity::uncommon, 85 },
    { e_fort_rarity::rare, 100 },
    { e_fort_rarity::epic, 115 },
    { e_fort_rarity::legendary, 130 }
} },
{ hash_str("Quad Launcher"), {
    { e_fort_rarity::epic, 80 },
    { e_fort_rarity::legendary, 84 }
} },
{ hash_str("RG's Minigun"), {
    { e_fort_rarity::mythic, 21 }
} },
{ hash_str("Rail Gun"), {
    { e_fort_rarity::rare, 90 },
    { e_fort_rarity::epic, 95 },
    { e_fort_rarity::legendary, 99 }
} },
{ hash_str("Ranger Assault Rifle"), {
    { e_fort_rarity::common, 31 },
    { e_fort_rarity::uncommon, 32 },
    { e_fort_rarity::rare, 34 },
    { e_fort_rarity::epic, 36 },
    { e_fort_rarity::legendary, 37 },
    { e_fort_rarity::mythic, 39 }
} },
{ hash_str("Ranger Pistol"), {
    { e_fort_rarity::common, 26 },
    { e_fort_rarity::uncommon, 24 },
    { e_fort_rarity::rare, 25 },
    { e_fort_rarity::epic, 26 },
    { e_fort_rarity::legendary, 28 }
} },
{ hash_str("Ranger Shotgun"), {
    { e_fort_rarity::common, 109 },
    { e_fort_rarity::uncommon, 115 },
    { e_fort_rarity::rare, 121 },
    { e_fort_rarity::epic, 127 },
    { e_fort_rarity::legendary, 134 }
} },
{ hash_str("Rapid Fire SMG"), {
    { e_fort_rarity::common, 13 },
    { e_fort_rarity::uncommon, 14 },
    { e_fort_rarity::rare, 15 },
    { e_fort_rarity::epic, 16 },
    { e_fort_rarity::legendary, 17 }
} },
{ hash_str("Raz's Explosive Bow"), {
    { e_fort_rarity::mythic, 86 }
} },
{ hash_str("Reality Seed"), {
    { e_fort_rarity::uncommon, 100 }
} },
{ hash_str("Reaper Sniper Rifle"), {
    { e_fort_rarity::common, 150 },
    { e_fort_rarity::uncommon, 105 },
    { e_fort_rarity::rare, 110 },
    { e_fort_rarity::epic, 116 },
    { e_fort_rarity::legendary, 121 }
} },
{ hash_str("Recon Scanner"), {
    { e_fort_rarity::rare, 98 }
} },
{ hash_str("Recycler"), {
    { e_fort_rarity::rare, 75 },
    { e_fort_rarity::epic, 79 },
    { e_fort_rarity::legendary, 83 }
} },
{ hash_str("Red-Eye Assault Rifle"), {
    { e_fort_rarity::common, 32 },
    { e_fort_rarity::uncommon, 34 },
    { e_fort_rarity::rare, 36 },
    { e_fort_rarity::epic, 38 },
    { e_fort_rarity::legendary, 40 }
} },
{ hash_str("Relik's MK-Alpha Assault Rifle"), {
    { e_fort_rarity::mythic, 28 }
} },
{ hash_str("Repair Mod Box Spawner"), {
    { e_fort_rarity::common, 40 }
} },
{ hash_str("Revolver"), {
    { e_fort_rarity::common, 54 },
    { e_fort_rarity::uncommon, 57 },
    { e_fort_rarity::rare, 60 },
    { e_fort_rarity::epic, 63 },
    { e_fort_rarity::legendary, 66 }
} },
{ hash_str("Rey's Lightsaber"), {
    { e_fort_rarity::mythic, 45 }
} },
{ hash_str("Ringmaster's Boom Bolt"), {
    { e_fort_rarity::mythic, 69 }
} },
{ hash_str("Ripsaw Launcher"), {
    { e_fort_rarity::rare, 60 }
} },
{ hash_str("Rocket Launcher"), {
    { e_fort_rarity::common, 99 },
    { e_fort_rarity::uncommon, 105 },
    { e_fort_rarity::rare, 110 },
    { e_fort_rarity::epic, 116 },
    { e_fort_rarity::legendary, 121 }
} },
{ hash_str("Rocket Ram"), {
    { e_fort_rarity::rare, 70 }
} },
{ hash_str("Salt Lats"), {
    { e_fort_rarity::legendary, 40 }
} },
{ hash_str("Scoped Assault Rifle"), {
    { e_fort_rarity::uncommon, 32 },
    { e_fort_rarity::rare, 34 },
    { e_fort_rarity::epic, 36 },
    { e_fort_rarity::legendary, 37 }
} },
{ hash_str("Scoped Burst SMG"), {
    { e_fort_rarity::common, 13 },
    { e_fort_rarity::uncommon, 13 },
    { e_fort_rarity::rare, 14 },
    { e_fort_rarity::epic, 15 },
    { e_fort_rarity::legendary, 15 },
    { e_fort_rarity::mythic, 16 }
} },
{ hash_str("Scoped Revolver"), {
    { e_fort_rarity::epic, 42 },
    { e_fort_rarity::legendary, 44 }
} },
{ hash_str("Semi-Auto Pistol"), {
    { e_fort_rarity::common, 24 },
    { e_fort_rarity::uncommon, 25 },
    { e_fort_rarity::rare, 26 },
    { e_fort_rarity::epic, 28 },
    { e_fort_rarity::legendary, 29 }
} },
{ hash_str("Semi-Auto Sniper Rifle"), {
    { e_fort_rarity::uncommon, 75 },
    { e_fort_rarity::rare, 78 },
    { e_fort_rarity::epic, 63 },
    { e_fort_rarity::legendary, 66 }
} },
{ hash_str("Semi-Auto Suppressed Pistol"), {
    { e_fort_rarity::uncommon, 25 },
    { e_fort_rarity::rare, 26 },
    { e_fort_rarity::epic, 25 },
    { e_fort_rarity::legendary, 26 }
} },
{ hash_str("Sentinel Pump Shotgun"), {
    { e_fort_rarity::common, 92 },
    { e_fort_rarity::uncommon, 98 },
    { e_fort_rarity::rare, 103 },
    { e_fort_rarity::epic, 108 },
    { e_fort_rarity::legendary, 114 }
} },
{ hash_str("Shadow Midas' Drum Gun"), {
    { e_fort_rarity::mythic, 24 }
} },
{ hash_str("Shadow Tracker"), {
    { e_fort_rarity::transcendent, 29 }
} },
{ hash_str("Sharp Tooth Shotgun"), {
    { e_fort_rarity::uncommon, 102 },
    { e_fort_rarity::rare, 108 },
    { e_fort_rarity::epic, 113 },
    { e_fort_rarity::legendary, 118 }
} },
{ hash_str("Ship In a Bottle"), {
    { e_fort_rarity::mythic, 5 }
} },
{ hash_str("Shiva Shotgun"), {
    { e_fort_rarity::mythic, 60 }
} },
{ hash_str("Shockwave Hammer"), {
    { e_fort_rarity::epic, 75 }
} },
{ hash_str("Shogun X's Fire Oni Mask"), {
    { e_fort_rarity::mythic, 100 }
} },
{ hash_str("Sidearm Pistol"), {
    { e_fort_rarity::common, 25 },
    { e_fort_rarity::uncommon, 27 },
    { e_fort_rarity::rare, 28 },
    { e_fort_rarity::epic, 29 },
    { e_fort_rarity::legendary, 31 }
} },
{ hash_str("Sideways Minigun"), {
    { e_fort_rarity::common, 18 },
    { e_fort_rarity::uncommon, 19 },
    { e_fort_rarity::rare, 20 },
    { e_fort_rarity::epic, 21 },
    { e_fort_rarity::legendary, 22 },
    { e_fort_rarity::mythic, 24 }
} },
{ hash_str("Sideways Rifle"), {
    { e_fort_rarity::common, 27 },
    { e_fort_rarity::uncommon, 29 },
    { e_fort_rarity::rare, 30 },
    { e_fort_rarity::epic, 32 },
    { e_fort_rarity::legendary, 33 },
    { e_fort_rarity::mythic, 38 }
} },
{ hash_str("Sideways Scythe"), {
    { e_fort_rarity::common, 40 },
    { e_fort_rarity::uncommon, 40 },
    { e_fort_rarity::rare, 40 },
    { e_fort_rarity::epic, 42 },
    { e_fort_rarity::legendary, 44 },
    { e_fort_rarity::mythic, 46 }
} },
{ hash_str("Sith Apprentice Lightsaber"), {
    { e_fort_rarity::mythic, 45 }
} },
{ hash_str("Six Shooter"), {
    { e_fort_rarity::uncommon, 34 },
    { e_fort_rarity::rare, 36 },
    { e_fort_rarity::epic, 38 }
} },
{ hash_str("Skye's Assault Rifle"), {
    { e_fort_rarity::mythic, 37 }
} },
{ hash_str("Slone's Burst Assault Rifle"), {
    { e_fort_rarity::mythic, 39 }
} },
{ hash_str("Slone's Pulse Rifle"), {
    { e_fort_rarity::mythic, 38 }
} },
{ hash_str("Slone's Striker Burst Rifle"), {
    { e_fort_rarity::mythic, 35 }
} },
{ hash_str("Snoop Dogg's Drum Gun"), {
    { e_fort_rarity::mythic, 25 }
} },
{ hash_str("Snowball Launcher"), {
    { e_fort_rarity::uncommon, 48 },
    { e_fort_rarity::rare, 50 },
    { e_fort_rarity::epic, 53 },
    { e_fort_rarity::legendary, 55 }
} },
{ hash_str("Solunar Key"), {
    { e_fort_rarity::mythic, 40 }
} },
{ hash_str("Sovereign Shotgun"), {
    { e_fort_rarity::mythic, 105 }
} },
{ hash_str("Sovereign Sniper"), {
    { e_fort_rarity::common, 105 }
} },
{ hash_str("Spiked Bumper Mod Box Spawner"), {
    { e_fort_rarity::common, 40 }
} },
{ hash_str("Spire Assassin's Primal Shotgun"), {
    { e_fort_rarity::mythic, 63 }
} },
{ hash_str("Spire Assassin's Recycler"), {
    { e_fort_rarity::mythic, 86 }
} },
{ hash_str("Spire Guardian's Primal Assault Rifle"), {
    { e_fort_rarity::mythic, 37 }
} },
{ hash_str("Stark Industries Energy Rifle"), {
    { e_fort_rarity::rare, 37 },
    { e_fort_rarity::epic, 39 },
    { e_fort_rarity::legendary, 41 }
} },
{ hash_str("Sticky Grenade Launcher"), {
    { e_fort_rarity::epic, 65 },
    { e_fort_rarity::legendary, 70 }
} },
{ hash_str("Stinger SMG"), {
    { e_fort_rarity::common, 15 },
    { e_fort_rarity::uncommon, 16 },
    { e_fort_rarity::rare, 17 },
    { e_fort_rarity::epic, 18 },
    { e_fort_rarity::legendary, 19 },
    { e_fort_rarity::mythic, 20 }
} },
{ hash_str("Storm Scout"), {
    { e_fort_rarity::transcendent, 90 }
} },
{ hash_str("Storm Scout Sniper Rifle"), {
    { e_fort_rarity::epic, 81 },
    { e_fort_rarity::legendary, 85 }
} },
{ hash_str("Striker AR"), {
    { e_fort_rarity::common, 39 },
    { e_fort_rarity::uncommon, 26 },
    { e_fort_rarity::rare, 27 },
    { e_fort_rarity::epic, 28 },
    { e_fort_rarity::legendary, 30 }
} },
{ hash_str("Striker Burst Rifle"), {
    { e_fort_rarity::common, 29 },
    { e_fort_rarity::uncommon, 30 },
    { e_fort_rarity::rare, 30 },
    { e_fort_rarity::epic, 32 },
    { e_fort_rarity::legendary, 33 },
    { e_fort_rarity::mythic, 35 }
} },
{ hash_str("Striker Pump Shotgun"), {
    { e_fort_rarity::common, 91 },
    { e_fort_rarity::uncommon, 96 },
    { e_fort_rarity::rare, 100 },
    { e_fort_rarity::epic, 105 },
    { e_fort_rarity::legendary, 110 },
    { e_fort_rarity::mythic, 116 }
} },
{ hash_str("Submachine Gun"), {
    { e_fort_rarity::common, 14 },
    { e_fort_rarity::uncommon, 15 },
    { e_fort_rarity::rare, 16 },
    { e_fort_rarity::epic, 19 },
    { e_fort_rarity::legendary, 20 }
} },
{ hash_str("Suppressed Assault Rifle"), {
    { e_fort_rarity::rare, 30 },
    { e_fort_rarity::epic, 32 },
    { e_fort_rarity::legendary, 33 }
} },
{ hash_str("Suppressed Pistol"), {
    { e_fort_rarity::common, 23 },
    { e_fort_rarity::uncommon, 24 },
    { e_fort_rarity::rare, 25 },
    { e_fort_rarity::epic, 26 },
    { e_fort_rarity::legendary, 28 }
} },
{ hash_str("Suppressed Sniper Rifle"), {
    { e_fort_rarity::rare, 105 },
    { e_fort_rarity::epic, 110 },
    { e_fort_rarity::legendary, 116 }
} },
{ hash_str("Suppressed Submachine Gun"), {
    { e_fort_rarity::common, 17 },
    { e_fort_rarity::uncommon, 18 },
    { e_fort_rarity::rare, 19 },
    { e_fort_rarity::epic, 20 },
    { e_fort_rarity::legendary, 21 },
    { e_fort_rarity::mythic, 21 }
} },
{ hash_str("Surgefire SMG"), {
    { e_fort_rarity::common, 11 },
    { e_fort_rarity::uncommon, 12 },
    { e_fort_rarity::rare, 13 },
    { e_fort_rarity::epic, 14 },
    { e_fort_rarity::legendary, 15 }
} },
{ hash_str("Sword"), {
    { e_fort_rarity::rare, 60 }
} },
{ hash_str("TNTina's Ka-Boom Bow"), {
    { e_fort_rarity::mythic, 75 }
} },
{ hash_str("Tactical Assault Rifle"), {
    { e_fort_rarity::common, 20 },
    { e_fort_rarity::uncommon, 21 },
    { e_fort_rarity::rare, 22 },
    { e_fort_rarity::epic, 23 },
    { e_fort_rarity::legendary, 24 }
} },
{ hash_str("Tactical DMR"), {
    { e_fort_rarity::common, 41 },
    { e_fort_rarity::uncommon, 43 },
    { e_fort_rarity::rare, 45 },
    { e_fort_rarity::epic, 47 },
    { e_fort_rarity::legendary, 50 }
} },
{ hash_str("Tactical Pistol"), {
    { e_fort_rarity::common, 23 },
    { e_fort_rarity::uncommon, 24 },
    { e_fort_rarity::rare, 25 },
    { e_fort_rarity::epic, 26 },
    { e_fort_rarity::legendary, 28 },
    { e_fort_rarity::mythic, 29 }
} },
{ hash_str("Tactical Shotgun"), {
    { e_fort_rarity::common, 63 },
    { e_fort_rarity::uncommon, 67 },
    { e_fort_rarity::rare, 70 },
    { e_fort_rarity::epic, 74 },
    { e_fort_rarity::legendary, 88 }
} },
{ hash_str("Tactical Submachine Gun"), {
    { e_fort_rarity::uncommon, 16 },
    { e_fort_rarity::rare, 17 },
    { e_fort_rarity::epic, 18 },
    { e_fort_rarity::legendary, 19 }
} },
{ hash_str("The Ageless Champion's Ex-Caliber Rifle"), {
    { e_fort_rarity::mythic, 75 }
} },
{ hash_str("The Ageless Champion's Shockwave Hammer"), {
    { e_fort_rarity::mythic, 75 }
} },
{ hash_str("The Big Chill"), {
    { e_fort_rarity::transcendent, 55 }
} },
{ hash_str("The Dub"), {
    { e_fort_rarity::transcendent, 123 }
} },
{ hash_str("The Foundation's MK-Seven Assault Rifle"), {
    { e_fort_rarity::mythic, 22 }
} },
{ hash_str("The Herald's Burst Rifle"), {
    { e_fort_rarity::mythic, 23 }
} },
{ hash_str("The Kneecapper"), {
    { e_fort_rarity::epic, 20 }
} },
{ hash_str("The Machinist's Combat Assault Rifle"), {
    { e_fort_rarity::mythic, 25 }
} },
{ hash_str("Thermal DMR"), {
    { e_fort_rarity::common, 32 },
    { e_fort_rarity::uncommon, 33 },
    { e_fort_rarity::rare, 35 },
    { e_fort_rarity::epic, 37 },
    { e_fort_rarity::legendary, 39 },
    { e_fort_rarity::mythic, 40 }
} },
{ hash_str("Thermal Scoped Assault Rifle"), {
    { e_fort_rarity::common, 25 },
    { e_fort_rarity::uncommon, 27 },
    { e_fort_rarity::rare, 28 },
    { e_fort_rarity::epic, 29 },
    { e_fort_rarity::legendary, 31 }
} },
{ hash_str("Thorne's Scoped Burst SMG"), {
    { e_fort_rarity::mythic, 16 }
} },
{ hash_str("Thorne's Vampiric Blade"), {
    { e_fort_rarity::mythic, 70 }
} },
{ hash_str("Thunder Burst SMG"), {
    { e_fort_rarity::common, 24 },
    { e_fort_rarity::uncommon, 25 },
    { e_fort_rarity::rare, 26 },
    { e_fort_rarity::epic, 28 },
    { e_fort_rarity::legendary, 29 }
} },
{ hash_str("Thunder Shotgun"), {
    { e_fort_rarity::common, 92 },
    { e_fort_rarity::uncommon, 99 },
    { e_fort_rarity::rare, 105 },
    { e_fort_rarity::epic, 112 },
    { e_fort_rarity::legendary, 118 }
} },
{ hash_str("Thunder Spears"), {
    { e_fort_rarity::mythic, 60 }
} },
{ hash_str("Thunderbolt of Zeus"), {
    { e_fort_rarity::mythic, 1 }
} },
{ hash_str("Totally Peter's Ranger Pistol"), {
    { e_fort_rarity::mythic, 29 }
} },
{ hash_str("Tow Hook Cannon"), {
    { e_fort_rarity::rare, 100 }
} },
{ hash_str("Tri-Beam Laser Rifle"), {
    { e_fort_rarity::epic, 39 }
} },
{ hash_str("Tumble Left"), {
    { e_fort_rarity::legendary, 40 }
} },
{ hash_str("Twin Mag Assault Rifle"), {
    { e_fort_rarity::common, 31 },
    { e_fort_rarity::uncommon, 32 },
    { e_fort_rarity::rare, 34 },
    { e_fort_rarity::epic, 36 },
    { e_fort_rarity::legendary, 37 },
    { e_fort_rarity::mythic, 39 }
} },
{ hash_str("Twin Mag SMG"), {
    { e_fort_rarity::common, 16 },
    { e_fort_rarity::uncommon, 17 },
    { e_fort_rarity::rare, 18 },
    { e_fort_rarity::epic, 19 },
    { e_fort_rarity::legendary, 20 }
} },
{ hash_str("Twinfire Auto Shotgun"), {
    { e_fort_rarity::common, 64 },
    { e_fort_rarity::uncommon, 68 },
    { e_fort_rarity::rare, 72 },
    { e_fort_rarity::epic, 75 },
    { e_fort_rarity::legendary, 79 }
} },
{ hash_str("Two-Shot Shotgun"), {
    { e_fort_rarity::common, 57 },
    { e_fort_rarity::uncommon, 60 },
    { e_fort_rarity::rare, 63 },
    { e_fort_rarity::epic, 66 },
    { e_fort_rarity::legendary, 69 },
    { e_fort_rarity::mythic, 72 }
} },
{ hash_str("Valeria's Hyper SMG"), {
    { e_fort_rarity::mythic, 17 }
} },
{ hash_str("Veiled Precision SMG"), {
    { e_fort_rarity::common, 15 },
    { e_fort_rarity::uncommon, 16 },
    { e_fort_rarity::rare, 17 },
    { e_fort_rarity::epic, 18 },
    { e_fort_rarity::legendary, 19 }
} },
{ hash_str("Vocals"), {
    { e_fort_rarity::common, 31 }
} },
{ hash_str("WIP Mythic Red Dot AR"), {
    { e_fort_rarity::mythic, 22 }
} },
{ hash_str("War Machine's Arsenal"), {
    { e_fort_rarity::mythic, 16 }
} },
{ hash_str("War Machine's Auto Turret"), {
    { e_fort_rarity::epic, 33 }
} },
{ hash_str("Warforged Assault Rifle"), {
    { e_fort_rarity::common, 24 },
    { e_fort_rarity::uncommon, 26 },
    { e_fort_rarity::rare, 27 },
    { e_fort_rarity::epic, 28 },
    { e_fort_rarity::legendary, 30 }
} },
{ hash_str("Water Pistol"), {
    { e_fort_rarity::legendary, 20 }
} },
{ hash_str("Westar-34 Blaster Pistols"), {
    { e_fort_rarity::rare, 26 }
} },
{ hash_str("Wheel Grenade"), {
    { e_fort_rarity::uncommon, 100 }
} },
{ hash_str("Wildwasp Jar"), {
    { e_fort_rarity::rare, 40 }
} },
{ hash_str("Wind Grenade"), {
    { e_fort_rarity::rare, 5 }
} },
{ hash_str("Wood Stake Shotgun"), {
    { e_fort_rarity::rare, 92 },
    { e_fort_rarity::epic, 97 },
    { e_fort_rarity::legendary, 101 }
} },
{ hash_str("Wookiee Bowcaster"), {
    { e_fort_rarity::mythic, 55 }
} },
{ hash_str("Zapotron"), {
    { e_fort_rarity::legendary, 25 }
} },
{ hash_str("Zeus' Huntress DMR"), {
    { e_fort_rarity::mythic, 75 }
} },
{ hash_str("Zeus' Lightning Bolt"), {
    { e_fort_rarity::mythic, 1 }
} },
{ hash_str("Zyg and Choppy's Ray Gun"), {
    { e_fort_rarity::mythic, 12 }
} }
        };*/


        static struct FFortSpectatorZoneItem {
            char pad[0x10];
            a_fort_player_state_athena* PlayerState; 
        };

        static inline ImVec4 get_rank_color(int32_t Tier)
        {
            
            ADVANCED_PRINT();
            if (Tier == 0 || Tier == 1 || Tier == 2)
                return ImVec4(0.902f, 0.580f, 0.227f, 1.0f); // Bronze
            else if (Tier == 3 || Tier == 4 || Tier == 5)
                return ImVec4(0.843f, 0.843f, 0.843f, 1.0f); // Silver
            else if (Tier == 6 || Tier == 7 || Tier == 8)
                return ImVec4(1.0f, 0.871f, 0.0f, 1.0f); // Gold
            else if (Tier == 9 || Tier == 10 || Tier == 11)
                return ImVec4(0.0f, 0.7f, 0.7f, 1.0f); // Platinum
            else if (Tier == 12 || Tier == 13 || Tier == 14)
                return ImVec4(0.0f, 0.0f, 0.7f, 1.0f); // Diamond
            else if (Tier == 15)
                return ImVec4(0.7f, 0.7f, 0.7f, 1.0f); // Elite
            else if (Tier == 16)
                return ImVec4(1.0f, 0.6f, 0.0f, 1.0f); // Champion
            else if (Tier == 17)
                return ImVec4(0.6f, 0.0f, 0.6f, 1.0f); // Unreal
            else
                return ImVec4(1.0f, 1.0f, 1.0f, 1.0f); // Unranked
        }

        enum bone_index : int
        {
            head = 110,
            neck = 67,
            chest = 66,
            pelvis = 2,
            l_shoulder = 9,
            l_elbow = 10,
            l_hand = 11,
            r_shoulder = 38,
            r_elbow = 39,
            r_hand = 40,
            l_hip = 71,
            l_knee = 72,
            l_foot = 75,
            r_hip = 78,
            r_knee = 79,
            r_foot = 82,
            root = 0
        };

        static constexpr std::array<std::pair<bone_index, bone_index>, 13> bone_pairs =
        {
            { { bone_index::neck, bone_index::pelvis },
              { bone_index::l_shoulder, bone_index::l_elbow },
              { bone_index::l_elbow, bone_index::l_hand },
              { bone_index::r_shoulder, bone_index::r_elbow },
              { bone_index::r_elbow, bone_index::r_hand },
              { bone_index::pelvis, bone_index::l_hip },
              { bone_index::pelvis, bone_index::r_hip },
              { bone_index::l_hip, bone_index::l_knee },
              { bone_index::l_knee, bone_index::l_foot },
              { bone_index::r_hip, bone_index::r_knee },
              { bone_index::r_knee, bone_index::r_foot },
              { bone_index::l_shoulder, bone_index::r_shoulder } }
        };


        static const std::unordered_map<std::string, std::array<float, 6>>& get_weapon_reload_map() 
        {
            
            ADVANCED_PRINT();
            static const std::unordered_map<std::string, std::array<float, 6>> map = {
                 { hash_str("Assault Rifle"), {2.53f, 2.41f, 2.3f, 2.18f, 2.07f, 2.f} },
                { hash_str("Heavy Assault Rifle"), {3.08f, 2.94f, 25, 25, 25, 25} },
                { hash_str("Burst Assault Rifle"), {2.86f, 2.73f, 2.6f, 2.47f, 2.3f, 2.1f} },
                { hash_str("Infantry Rifle"), {2.53f, 2.42f, 2.3f, 2.19f, 2.07f, 2.f} },
                { hash_str("Tactical Assault Rifle"), {2.4f, 2.3f, 2.2f, 2.1f, 2.f, 1.9f} },
                { hash_str("Hammer Assault Rifle"), {2.42f, 2.31f, 2.2f, 2.09f, 1.98f, 1.87f} },
                { hash_str("Twin Mag Assault Rifle"), {1.43f, 1.37f, 1.3f, 1.24f, 1.17f, 1.11f} },
                { hash_str("MK-Alpha Assault Rifle"), {3.85f, 3.67f, 3.5f, 3.33f, 3.15f, 3.07f} },
                { hash_str("MK-Seven Assault Rifle"), {3.4f, 3.3f, 3.1f, 2.9f, 2.8f, 2.6f} },
                { hash_str("Red-Eye Assault Rifle"), {2.75f, 2.62f, 2.5f, 2.38f, 2.25f, 2.125f} },
                { hash_str("Striker Burst Rifle"), {2.64f, 2.52f, 2.4f, 2.28f, 2.16f, 2.02f} },
                { hash_str("Modular Nemesis AR"), {2.75f, 2.62f, 2.5f, 2.32f, 2.25f, 2.1f} },
                { hash_str("Modular Tactical Assault Rifle"), {2.4f, 2.3f, 2.2f, 2.1f, 2.f, 1.9f} },
                { hash_str("Holo Twister Assault Rifle"), {2.91f, 2.78f, 2.65f, 2.52f, 2.38f, 2.24f} },
                { hash_str("Havoc Suppressed Assault Rifle"), {2.75f, 2.62f, 2.5f, 2.38f , 2.25f, 2.12f} },

                { hash_str("Submachine Gun"), {2.4f, 2.3f, 2.2f, 2.1f, 2.f, 1.9f} },
                { hash_str("Thunder Shotgun"), {5.8f,5.6f, 5.5f, 5.4f, 5.3f, 5.2f} },
                { hash_str("Compact SMG"), {3.63f, 3.45f, 3.3f, 3.15f, 2.97f, 2.8f} },
                { hash_str("Rapid Fire SMG"), {1.65f, 1.58f, 1.5f, 1.42f, 1.32f, 1.274f} },
                { hash_str("Tactical Submachine Gun"), {2.5f, 2.4f, 2.3f, 2.1f , 2.f, 1.9f} },
                { hash_str("Combat SMG"), {2.64f, 2.52f, 2.4f, 2.28f, 2.16f, 2.08f} },
                { hash_str("Twin Mag SMG"), {2.3f, 2.3f, 2.3f, 2.3f, 2.3f, 2.3f} },
                { hash_str("Stinger SMG"), {2.75f, 2.6f, 2.5f , 2.375f, 2.25f, 2.12f } },
                { hash_str("Suppressed Submachine Gun"), {2.2f, 2.1f, 2.f, 1.9f, 1.8f, 1.7f} },

                { hash_str("Pump Shotgun"), {5.1f, 4.75f, 4.4f, 4.05f, 3.7f, 3.5f} },
                { hash_str("Tactical Shotgun"), {6.6f, 6.3f, 6.0f, 5.7f, 5.4f, 5.1f} },
                { hash_str("Combat Shotgun"), {5.7f, 5.5f, 5.3f, 5.f, 4.7f, 4.5f} },
                { hash_str("Dragon's Breath Shotgun"), {4.f, 4.f, 4.f, 4.3f, 4.1f, 4.f} },
                { hash_str("Heavy Shotgun"), {4.84f, 4.62f, 4.4f, 4.18f, 3.96f, 3.74f} },
                { hash_str("Sentinel Pump Shotgun"), {5.39f, 5.14f, 4.9f, 4.66f, 4.41f, 4.3f} },
                { hash_str("Havoc Pump Shotgun"), {5.5f, 5.25f, 5.f, 4.75f, 4.5f, 4.3f} },
                { hash_str("Maven Auto Shotgun"), {5.78f, 5.51f, 5.25f, 4.99f, 4.72f, 4.46525f} },
                { hash_str("Ranger Shotgun"), {1.65f, 1.575f, 1.5f, 1.425f, 1.35f, 1.2f} },

                { hash_str("Bolt-Action Sniper Rifle"), {3.3f, 3.15f, 3.f, 2.5f, 2.35f, 2.2f} },
                { hash_str("Hunting Rifle"), {1.89f, 1.8f , 1.71f, 1.62f, 1.62f, 1.62f} },
                { hash_str("Storm Scout Sniper Rifle"), {2.8f, 2.8f, 2.8f, 2.8f, 2.8f, 2.8f} },
                { hash_str("Heavy Sniper Rifle"), {4.f,4.f, 4.f, 3.8f, 3.6f, 3.4f} },
                { hash_str("Suppressed Sniper Rifle"), {2.f, 2.f, 2.f, 1.9f, 1.8f, 1.8f} },

                { hash_str("Suppressed Pistol"), {1.54f, 1.47f, 1.4f, 1.33f, 1.25f, 1.1f} },
                { hash_str("Hand Cannon"), {1.98f, 1.98f, 1.98f, 2.09f, 2.22f, 2.3f} },
                { hash_str("Revolver"), {2.42f, 2.31f, 2.2f, 2.09f, 1.98f, 1.8f} },
                { hash_str("Dual Pistols"), {3.3f, 3.15f, 3.f, 2.85f, 2.7f, 2.5f} },
                { hash_str("Mammoth Pistol"), {1.89f, 1.85f, 1.8f, 1.75f, 1.7f, 1.65f} },
                { hash_str("Semi-Auto Pistol"), {1.54f, 1.47f, 1.4f, 1.33f, 1.26f, 1.15f} },
                { hash_str("Semi-Auto Suppressed Pistol"), {1.4f, 1.4f, 1.4f, 1.4f, 1.33f, 1.2f} },
            };
            return map;
        }

        static inline float get_reload_time(const std::string& weapon_name, e_fort_rarity rarity) 
        {
            
            ADVANCED_PRINT();
            const auto& map = get_weapon_reload_map();

            auto it = map.find(weapon_name);
            if (it == map.end()) {
                return 0.0f;
            }

            const auto& times = it->second;
            int index = static_cast<int>(rarity);

            if (index >= 0 && index < static_cast<int>(times.size())) {
                return times[index];
            }
            else if (index >= static_cast<int>(times.size())) {
                return times.back();
            }

            return 0.0f;
        }

        static inline int get_clip_size(const std::string& weapon_name, e_fort_rarity rarity) {
            
            ADVANCED_PRINT();
            static const std::unordered_map<std::string, std::array<int, 6>> weapon_clip_sizes = {

                { hash_str("Assault Rifle"), {30, 30, 30, 30, 30, 30} },
                { hash_str("Heavy Assault Rifle"), {25, 25, 25, 25, 25, 25} },
                { hash_str("Burst Assault Rifle"), {30, 30, 30, 30, 30, 30} },
                { hash_str("Infantry Rifle"), {8, 8, 8, 10, 10, 10} },
                { hash_str("Tactical Assault Rifle"), {30, 30, 30, 30, 30, 30} },
                { hash_str("Hammer Assault Rifle"), {20, 20, 20, 20, 20, 20} },
                { hash_str("Twin Mag Assault Rifle"), {20, 20, 20, 20, 20, 20} },
                { hash_str("MK-Alpha Assault Rifle"), {30, 30, 30, 30, 30, 30} },
                { hash_str("MK-Seven Assault Rifle"), {35, 35, 35, 35, 35, 35} },
                { hash_str("Red-Eye Assault Rifle"), {25, 25, 25, 25, 25, 25} },
                { hash_str("Striker Burst Rifle"), {20, 20, 20, 20, 20, 20} },
                { hash_str("Fury Assault Rifle"), {28, 28, 28, 28, 28, 28} },
                { hash_str("Explosive Repeater Rifle"), {5, 5, 5, 5, 5, 5} },
                { hash_str("Flapjack Rifle"), {45, 45, 45, 45, 45, 45} },
                { hash_str("Modular Nemesis AR"), {28, 28, 28, 28, 28, 28} },
                { hash_str("Modular Enforcer AR"), {25, 25, 25, 25, 25, 25} },
                { hash_str("Modular Striker AR"), {25, 25, 25, 25, 25, 25} },
                { hash_str("Modular Warforged Assault Rifle"), {35, 35, 35, 35, 35, 35} },
                { hash_str("Modular Tactical Assault Rifle"), {30, 30, 30, 30, 30, 30} },
                { hash_str("Modular Combat Assault Rifle"), {28, 28, 28, 28, 28, 28} },
                { hash_str("Collateral Damage Assault Rifle"), {32, 32, 32, 32, 32, 32} },
                { hash_str("Holo Twister Assault Rifle"), {25, 25, 25, 25, 25, 25} },
                { hash_str("Havoc Suppressed Assault Rifle"), {30, 30, 30, 30, 30, 30} },

                { hash_str("Submachine Gun"), {30, 30, 30, 30, 30, 30} },
                { hash_str("Thunder Shotgun"), {8, 8, 8, 8, 8, 8} },
                { hash_str("Compact SMG"), {40, 40, 40, 40, 40, 40} },
                { hash_str("Rapid Fire SMG"), {20, 20, 20, 26, 26, 26} },
                { hash_str("Tactical Submachine Gun"), {35, 35, 35, 35, 35, 35} },
                { hash_str("Pump & Dump"), {4, 4, 4, 4, 4, 4} },
                { hash_str("Combat SMG"), {32, 32, 32, 32, 32, 32} },
                { hash_str("Twin Mag SMG"), {20, 20, 20, 20, 20, 20} },
                { hash_str("Modular Hyper SMG"), {30, 30, 30, 30, 30, 30} },
                { hash_str("Stinger SMG"), {30, 30, 30, 30, 30, 30} },
                { hash_str("Suppressed Submachine Gun"), {30, 30, 30, 30, 30, 30} },
                { hash_str("Modular Thunder Burst SMG"), {27, 27, 27, 27, 27, 28} },

                { hash_str("Pump Shotgun"), {5, 5, 5, 5, 5, 5} },
                { hash_str("Tactical Shotgun"), {8, 8, 8, 8, 8, 8} },
                { hash_str("Combat Shotgun"), {8, 8, 8, 8, 8, 8} },
                { hash_str("Dragon's Breath Shotgun"), {4, 4, 4, 4, 4, 4} },
                { hash_str("Heavy Shotgun"), {5, 5, 5, 5, 5, 5} },
                { hash_str("Charge Shotgun"), {4, 4, 4, 5, 5, 5} },
                { hash_str("ACP Scatter Blaster"), {999, 999, 999, 999, 999, 999} },
                { hash_str("BARM-ST12 Scatter Blaster"), {999, 999, 999, 999, 999, 999} },
                { hash_str("Striker Pump Shotgun"), {5, 5, 5, 5, 5, 5} },
                { hash_str("Sentinel Pump Shotgun"), {4, 4, 4, 4, 4, 4} },
                { hash_str("Modular Hammer Pump Shotgun"), {6, 6, 6, 6, 6, 6} },
                { hash_str("Modular Gatekeeper Shotgun"), {3, 3, 3, 3, 3, 3} },
                { hash_str("Havoc Pump Shotgun"), {6, 6, 6, 6, 6, 6} },
                { hash_str("Sharp Tooth Shotgun"), {4, 4, 4, 4, 4, 4} },
                { hash_str("Maven Auto Shotgun"), {6, 6, 6, 6, 6, 6} },
                { hash_str("Ranger Shotgun"), {1, 1, 1, 1, 1, 1} },

                { hash_str("Bolt-Action Sniper Rifle"), {1, 1, 1, 1, 1, 1} },
                { hash_str("Hunting Rifle"), {1, 1, 1, 1, 1, 1} },
                { hash_str("Storm Scout Sniper Rifle"), {6, 6, 6, 6, 6, 6} },
                { hash_str("Automatic Sniper Rifle"), {16, 16, 16, 16, 16, 16} },
                { hash_str("DMR"), {10, 10, 10, 10, 10, 10} },
                { hash_str("Reaper Sniper Rifle"), {5, 5, 5, 5, 5, 5} },
                { hash_str("Heavy Sniper Rifle"), {1, 1, 1, 1, 1, 1} },
                { hash_str("Reaper Modular Sniper Rifle"), {3, 3, 3, 5, 5, 5} },
                { hash_str("Suppressed Sniper Rifle"), {1, 1, 1, 1, 1, 1} },
                { hash_str("Falcon Eye Sniper"), {1, 1, 1, 1, 1, 1} },
                { hash_str("Heavy Impact Sniper Rifle"), {1, 1, 1, 1, 1, 1} },
                { hash_str("Thermal Scoped Assault Rifle"), {15, 15, 15, 15, 15, 15} },
                { hash_str("Modular Huntress DMR"), {7, 7, 7, 7, 7, 7} },

                { hash_str("Rocket Launcher"), {1, 1, 1, 1, 1, 1} },
                { hash_str("Grenade Launcher"), {6, 6, 6, 6, 6, 6} },
                { hash_str("Quad Launcher"), {4, 4, 4, 4, 4, 4} },

                { hash_str("Light Machine Gun"), {100, 100, 100, 100, 100, 100} },
                { hash_str("Minigun"), {999, 999, 999, 999, 999, 999} },

                { hash_str("Suppressed Pistol"), {16, 16, 16, 16, 16, 16} },
                { hash_str("Hand Cannon"), {7, 7, 7, 7, 7, 7} },
                { hash_str("Revolver"), {6, 6, 6, 6, 6, 6} },
                { hash_str("Dual Pistols"), {18, 18, 18, 18, 18, 18} },
                { hash_str("Six Shooter"), {6, 6, 6, 6, 6, 6} },
                { hash_str("Tactical Pistol"), {15, 15, 15, 15, 15, 15} },
                { hash_str("Modular Ranger Pistol"), {15, 15, 15, 15, 15, 15} },
                { hash_str("Modular Hand Cannon"), {7, 7, 7, 7, 7, 7} },
                { hash_str("Mammoth Pistol"), {1, 1, 1, 1, 1, 1} },
                { hash_str("Flint-Knock Pistol"), {1, 1, 1, 1, 1, 1} },
                { hash_str("Semi-Auto Pistol"), {16, 16, 16, 16, 16, 16} },
                { hash_str("Semi-Auto Suppressed Pistol"), {16, 16, 16, 16, 16, 16} },

                { hash_str("DL-44 Blaster Pistol"), {999, 999, 999, 999, 999, 999} },
                { hash_str("CR-2 Blaster"), {999, 999, 999, 999, 999, 999} },
                { hash_str("DLT-19 Blaster Rifle"), {999, 999, 999, 999, 999, 999} },
                { hash_str("A280-CFE Blaster Rifle"), {999, 999, 999, 999, 999, 999} },
                { hash_str("IQA-11 Marksman Blaster Rifle"), {999, 999, 999, 999, 999, 999} }
            };

            auto it = weapon_clip_sizes.find(weapon_name);
            if (it != weapon_clip_sizes.end()) {
                const auto& sizes = it->second;
                int index = static_cast<int>(rarity);


                if (index >= 0 && index < static_cast<int>(sizes.size())) {
                    return sizes[index];
                }
                else {

                    if (index >= static_cast<int>(sizes.size())) {
                        return sizes.back();
                    }
                    return 0;
                }
            }

            return 0;
        }

        struct spectator {
            std::string username;
            std::string platform;
        };

        static inline ImColor get_weapon_color(e_fort_rarity tier)
        {
            
            ADVANCED_PRINT();
            switch (tier)
            {
            case e_fort_rarity::common: return ImColor(224, 224, 224, 255);
            case e_fort_rarity::uncommon: return ImColor(90, 169, 0, 255);
            case e_fort_rarity::rare: return ImColor(97, 155, 242, 255);
            case e_fort_rarity::epic: return ImColor(189, 63, 250, 255);
            case e_fort_rarity::legendary: return ImColor(202, 164, 29, 255);
            case e_fort_rarity::mythic: return ImColor(210, 203, 80, 255);
            default: return ImColor(224, 224, 224, 255);
            }
        }


        static bool filter_players(const m_class::players& Player) {
            
            ADVANCED_PRINT();
            if (!m_class::m_e_cache.b_is_in_lobby &&
                ((variables_m.visuals_m.ignore_team && m_class::m_e_cache.local_team_index == Player.team_index) ||
                    (variables_m.visuals_m.ignore_knocked && Player.b_is_dying) ||
                    (variables_m.visuals_m.ignore_bots && Player.user_name == hash_str("AI"))))
            {


                return false;
            }

            return true;
        }

        static e_fort_rarity get_weapon_rarity(m_class::a_fort_player_pawn_athena* pawn)
        {
            
            ADVANCED_PRINT();
        
            auto curre_weapon = pawn->current_weapon();


            auto weapon_data = curre_weapon->weapon_data();

            if (!weapon_data)
            {
                return e_fort_rarity{ };
            }

            uintptr_t entry_ptr = reinterpret_cast<uintptr_t>(weapon_data);
            if (!exc->is_valid(entry_ptr + 0xa2)) return { };

            return exc->read<e_fort_rarity>(entry_ptr + 0xa2);
        }


     

    public:

        static ImColor get_team_color(int team_index, bool is_visible) {
            
            ADVANCED_PRINT();

            static const ImColor team_colors[] = {
                ImColor(255, 0, 0),     
                ImColor(0, 255, 0),     
                ImColor(0, 0, 255),     
                ImColor(255, 255, 0),   
                ImColor(255, 0, 255),   
                ImColor(0, 255, 255),   
                ImColor(255, 128, 0),   
                ImColor(128, 0, 255),   
                ImColor(255, 192, 203), 
                ImColor(0, 128, 0),     
                ImColor(128, 128, 128), 
                ImColor(255, 255, 255),
                ImColor(128, 0, 0),     
                ImColor(0, 0, 128),     
                ImColor(255, 215, 0),   
                ImColor(192, 192, 192),
                ImColor(165, 42, 42),   
                ImColor(255, 105, 180), 
                ImColor(50, 205, 50),   
                ImColor(30, 144, 255),  
            };

            ImColor base_color;

            const int num_predefined_colors = sizeof(team_colors) / sizeof(team_colors[0]);

            if (team_index >= 0 && team_index < num_predefined_colors) {
                base_color = team_colors[team_index];
            }
            else {
                int r = (team_index * 73) % 256;
                int g = (team_index * 151) % 256;
                int b = (team_index * 211) % 256;
                base_color = ImColor(r, g, b);
            }

            if (is_visible) {
                return ImColor(base_color.Value.x, base_color.Value.y, base_color.Value.z, 1.0f);
            }
            else {
                return ImColor(base_color.Value.x, base_color.Value.y, base_color.Value.z, 0.6f);
            }
        }



        /*static inline int get_magazine_size(const e_fort_rarity& rarity, const std::string& name) {
            
            ADVANCED_PRINT();
            auto it = weapon_magazine.find(name);
            if (it != weapon_magazine.end()) {
                const auto& magazine_map = it->second;
                auto mag_it = magazine_map.find(rarity);
                if (mag_it != magazine_map.end()) {
                    return mag_it->second;
                }
            }
            return 0;
        }

        static inline int get_damage(const e_fort_rarity& rarity, const std::string& name) {
            
            ADVANCED_PRINT();
            auto it = weapon_damage.find(name);
            if (it != weapon_damage.end()) {
                const auto& damage_map = it->second;
                auto damage_it = damage_map.find(rarity);
                if (damage_it != damage_map.end()) {
                    return damage_it->second;
                }
            }
            return 0;
        }*/
        
        static inline std::unordered_map<uintptr_t, int> simulated_health_map;
        static inline std::unordered_map<uintptr_t, bool> hit_applied_map;

        static inline ImColor text_color = ImColor(255, 255, 255);
        static inline ImColor username_color = ImColor(255, 255, 255);
        static inline ImColor weapon_color = ImColor(255, 255, 255);
        static inline ImColor bstate_color = ImColor(255, 255, 255);
        static inline ImColor kills_color = ImColor(255, 255, 255);
        static inline ImColor level_color = ImColor(255, 255, 255);
        static inline ImColor dbno_color = ImColor(255, 255, 255);
        static inline ImColor chinese_color = ImColor(255, 255, 255);
        static inline ImColor skeleton_color = ImColor(255, 255, 255);
        static inline ImColor platform_color = ImColor(255, 255, 255);
        static inline ImColor visible_color = ImColor(255, 20, 147);
        static inline ImColor invisible_color = ImColor(255, 140, 0);
        static inline ImColor player_state_color = ImColor(255, 255, 255);
        static inline ImColor fov_color = ImColor(255, 255, 255);
        static inline ImColor close_fov_color = ImColor(255, 255, 255);


        static inline std::mutex m_mutex;
        static  auto tick() -> void;
        static auto visuals() -> void;

    }; inline m_visuals_queuery m_queuery_visuals;
}
