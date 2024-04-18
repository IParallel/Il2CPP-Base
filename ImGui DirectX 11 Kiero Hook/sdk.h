#pragma once
#include "il2cpp.h"
#include "vec.h"
#include "vec2.h"
#include <vector>
#include <utility> // for std::pair
#include <map>
#include <string>
#include "Config.h"
#include "imgui/imgui.h"
bool show_menu = true;

namespace mem
{
	template<typename T> T read(uintptr_t address) {
		try { return *(T*)address; }
		catch (...) { return T(); }
	}

	template<typename T> void write(uintptr_t address, T value) {
		try { *(T*)address = value; }
		catch (...) { return; }
	}
}

namespace sdk
{
	uintptr_t Base;
	uintptr_t GameAssembly;
	uintptr_t UnityPlayer;
}

namespace offsets
{
	uintptr_t AddUnitOffset = 0x8A6230; // BattleObjectManager$$AddUnit
	uintptr_t OnStageEndOffset = 0x8A0FC0; // BattleObjectManager$$OnStageEnd
	uintptr_t GetFactionOffset = 0x10976E0; // BattleUnitModel$$get_Faction

	uintptr_t RollCoinOffset = 0xA63530; // CoinModel$$Roll
	uintptr_t RollCoinActionOffset = 0xA634C0; // CoinModel$$RollOnAction
	uintptr_t RollCoinParryOffset = 0xA63410; // CoinModel$$RollOnParrying

	uintptr_t EgoUseQtyOffset = 0x1078C30; // BattleEgoModel$$GetNeedResourceCount

	uintptr_t IsMirrorDungeonOffset = 0x7B91A0; //Dungeon.DungeonProgressManager$$get_IsMirrorDungeon

	//AC OFFSETS
	uintptr_t BEOffset = 0x1182440; //BattleyeManager$$Update
	uintptr_t StartDetectionOffset = 0x3CFF90;
	uintptr_t StartDetectionOffsetA = 0x3D0560;
	uintptr_t StartDetectionOffsetB = 0x3D0F20;

	//Decrypt
	uintptr_t IntDecryptOffset = 0x3B4EE0;
	uintptr_t IntEncryptOffset = 0x3B4EE0;

	uintptr_t BoolDecryptOffset = 0x3ACA90;
	uintptr_t BoolEncryptOffset = 0x3ACA70;
}

namespace vars
{
	int32_t allyEd = 10;
	float allyProb = 0.1;
	int32_t allySd = 10;
	bool allyShowEgoVec[10] = { false };
	bool allyShowSkillVec[10] = {false };
	std::map<std::string, CharacterStats*> characterStatsMap;

	std::vector<BattleUnitModel_o*> currentAllyUnits;
	std::vector<BattleUnitModel_o*> currentEnemyUnits;
	float enemyProb = 0;
	int32_t enemySd = 10;
	bool enemyShowSkillVec[18] = { false };
	int32_t hp = 100;
	int32_t hpEnemy = 100;
	bool infinite_bullets;
	bool infinite_ego;
	bool initil2cpp;
	std::string logged;
	ImFont* mainFont;
	ImVec4 Rainbow;
	ImVec4 Red;
	bool show_menu = true;
	bool use_constant;
	bool use_constant_enemy;
	bool use_insta_win;
	bool watermark = true;

	inline static UINT vps = 1;
	Vector2 screen_size = { 0, 0 };
	Vector2 screen_center = { 0, 0 };
	D3D11_VIEWPORT viewport;
}