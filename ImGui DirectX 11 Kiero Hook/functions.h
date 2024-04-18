#pragma once
#include "vec.h"
#include "vec2.h"
#include <string>
#include "il2cpp_resolver.hpp"
#include "Lists.hpp"
#include <intrin.h>
#include <iostream>

#include "sdk.h"

namespace GameClasses {
    class UserDataManager {
    public:
        UserDataManager_c* klass;
        void* monitor;
        UserDataManager_Fields fields;
        inline Item_o* GetLunacy() const {
            auto list = fields._items->fields._itemList->fields._list;

            for (int i = 0; i < list->fields._size; i++)
            {
                auto item = list->fields._items->m_Items[i];
                if (item->fields._id == 2)
                    return item;
            }
            return nullptr;
        }
    };

    inline UserDataManager* userData = nullptr;
}


namespace Functions
{
#pragma region Custom Functions
    //inline bool worldtoscreen(Unity::Vector3 world, Vector2& screen)
    //{
    //    Unity::CCamera* CameraMain = Unity::Camera::GetMain(); // Get The Main Camera
    //    if (!CameraMain)
    //    {
    //        return false;
    //    }

    //    //Unity::Vector3 buffer = WorldToScreenPoint(CameraMain, world, 2);

    //    Unity::Vector3 buffer = CameraMain->CallMethodSafe<Unity::Vector3>(
    //        "WorldToScreenPoint", world, Unity::eye::mono); // Call the worldtoscren function using monoeye (2)

    //    if (buffer.x > vars::screen_size.x || buffer.y > vars::screen_size.y || buffer.x < 0 || buffer.y < 0 || buffer.z
    //        < 0) // check if point is on screen
    //    {
    //        return false;
    //    }

    //    if (buffer.z > 0.0f) // Check if point is in view
    //    {
    //        screen = Vector2(buffer.x, vars::screen_size.y - buffer.y);
    //    }

    //    if (screen.x > 0 || screen.y > 0) // Check if point is in view
    //    {
    //        return true;
    //    }
    //}

    inline void LoadSave()
    {

    }

    inline std::string GetString(System_String_o* string)
    {

        auto castedString = reinterpret_cast<Unity::System_String*>(string);
        //std::cout << "Casted: " << castedString->ToString() << "\n";

        //char name[256];
        //wcstombs_s(nullptr, name, (wchar_t*)string + 0xA, sizeof(name));
        //auto str = std::string(name);
        //std::cout << str << "\n";
        //str.erase(std::remove_if(str.begin(), str.end(), [](char c) { return c == '?'; }), str.end());
        return castedString->ToString();
    }
#pragma endregion
#pragma region Game Functions
    // UnityEngine_Camera$$Get_Main
    // Unity::CCamera* GetMainCamera()
    // {
    // 	Unity::CCamera* (UNITY_CALLING_CONVENTION get_main)();
    // 	return reinterpret_cast<decltype(get_main)>(sdk::GameAssembly + 0x0)();
    // }

    inline int GetFaction(BattleUnitModel_o* model)
    {
        typedef int (*GetFaction_o)(BattleUnitModel_o*);
        auto GetFactionMethod = (GetFaction_o)reinterpret_cast<void*>(sdk::GameAssembly + offsets::GetFactionOffset);
        return GetFactionMethod(model);
    }

    //inline float DecryptFloat(CodeStage_AntiCheat_ObscuredTypes_ObscuredFloat_o value)
    //{
    //    typedef float (*DecryptMethod_o)(int, int);
    //    DecryptMethod_o DecryptMethod = (DecryptMethod_o)reinterpret_cast<void*>(sdk::GameAssembly + offsets::
    //        FloatDecryptOffset);

    //    return DecryptMethod(value.fields.hiddenValue, value.fields.currentCryptoKey);
    //}

    inline int DecryptInt(CodeStage_AntiCheat_ObscuredTypes_ObscuredInt_o value)
    {
        typedef int (*DecryptMethod_o)(int, int);
        DecryptMethod_o DecryptMethod = (DecryptMethod_o)reinterpret_cast<void*>(sdk::GameAssembly + offsets::
            IntDecryptOffset);

        return DecryptMethod(value.fields.hiddenValue, value.fields.currentCryptoKey);
    }

    //inline int DecryptIntInternal(CodeStage_AntiCheat_ObscuredTypes_ObscuredInt_o value)
    //{
    //    typedef int (*DecryptMethod_o)(CodeStage_AntiCheat_ObscuredTypes_ObscuredInt_o);
    //    auto DecryptMethod = (DecryptMethod_o)reinterpret_cast<void*>(sdk::GameAssembly + offsets::IntDecryptInternalOffset);

    //    return DecryptMethod(value);
    //}

    inline int EncryptInt(int value, int key)
    {
        typedef int (*EncryptMethod_o)(int, int);

        EncryptMethod_o EncryptMethod = (EncryptMethod_o)reinterpret_cast<void*>(sdk::GameAssembly +
            offsets::IntEncryptOffset);

        return EncryptMethod(value, key);
    }

    inline int EncryptBool(bool value, uint8_t key)
    {
        typedef int (*EncryptMethod_o)(bool, uint8_t);

        EncryptMethod_o EncryptMethod = (EncryptMethod_o)reinterpret_cast<void*>(sdk::GameAssembly +
            offsets::BoolEncryptOffset);

        return EncryptMethod(value, key);
    }

    inline bool DecryptBool(CodeStage_AntiCheat_ObscuredTypes_ObscuredBool_o value)
    {
        typedef bool (*DecryptMethod_o)(int, uint8_t);
        DecryptMethod_o DecryptMethod = (DecryptMethod_o)reinterpret_cast<void*>(sdk::GameAssembly + offsets::
            BoolDecryptOffset);
        return DecryptMethod(value.fields.hiddenValue, value.fields.currentCryptoKey);
    }

    inline bool IsMirrorDungeon()
    {
        typedef bool (*IsMirrorMethod_o)();
        IsMirrorMethod_o IsMirror = (IsMirrorMethod_o)reinterpret_cast<void*>(sdk::GameAssembly + offsets::IsMirrorDungeonOffset);

        return IsMirror();
    }

    //inline int GetUserLunacy()
    //{
    //    try {
    //        typedef int (*GetUserLunacyMethod_o)();
    //        GetUserLunacyMethod_o getLunacy = (GetUserLunacyMethod_o)reinterpret_cast<void*>(sdk::GameAssembly + offsets::GetItemsFromUserOffset);
    //        std::cout << getLunacy << "\n";
    //        return getLunacy();
    //    }
    //    catch (...)
    //    {
    //        return 0;
    //    }

    //}

#pragma endregion

#pragma region Hooks
    inline bool (__fastcall*RollCoin_o)(CoinModel_o*, float, BattleActionModel_o*);

    inline bool __stdcall RollCoin_h(CoinModel_o* __this, float prob, BattleActionModel_o* action)
    {
        // std::cout << "=================================\n";
        // std::cout << "Rolled: " << prob << "\n";
        // std::cout << "Skill Power: " << action->fields._skillPowerResultValue << "\n";
        // std::cout << "Unit: " << action->fields._model->fields._unitDataModel->fields._faction << "\n";

        try
        {
            if (action == nullptr)
            {
                prob += vars::allyProb;
                return RollCoin_o(__this, prob, action);
            }
            if (GetFaction(action->fields._model) == 0)
            {
                //std::cout << "Ally Player Gain Coin" << "\n";
                prob += vars::allyProb;
            }
            else
            {
                //std::cout << "Enemy Player Lose Coin" << "\n";
                prob += vars::enemyProb;
            }       
        }catch(std::exception e){
            prob = vars::allyProb;
        }
        

        //std::cout << "=================================\n";
        return RollCoin_o(__this, prob, action);
    }

    inline bool (__fastcall*RollCoinAction_o)(CoinModel_o*, float, BattleActionModel_o*);

    inline bool __stdcall RollCoinAction_h(CoinModel_o* __this, float prob, BattleActionModel_o* action)
    {
        // std::cout << "=================================\n";
        // std::cout << "Rolled Action: " << prob << "\n";
        try
        {
            if (action == nullptr)
            {
                prob += vars::allyProb;
                return RollCoinAction_o(__this, prob, action);
            }
            if (GetFaction(action->fields._model) == 0)
            {
                //std::cout << "Ally Player Gain Coin" << "\n";
                prob += vars::allyProb;
            }
            else
            {
                //std::cout << "Enemy Player Lose Coin" << "\n";
                prob += vars::enemyProb;
            }
        }catch (std::exception e)
        {
            prob = vars::allyProb;
        }

        //std::cout << "=================================\n";
        return RollCoinAction_o(__this, prob, action);
    }

    inline bool (__fastcall*RollCoinParry_o)(CoinModel_o*, float, BattleActionModel_o*, BattleActionModel_o*);

    inline bool __stdcall RollCoinParry_h(CoinModel_o* __this, float prob, BattleActionModel_o* action,
                                          BattleActionModel_o* oppoAction)
    {
        //std::cout << "=================================\n";
        //std::cout << "Rolled Parry: " << prob << "\n";

        try
        {
            if (action == nullptr)
            {
                prob += vars::allyProb;
                return RollCoinParry_o(__this, prob, action, oppoAction);
            }
            if (GetFaction(action->fields._model) == 0)
            {
                //std::cout << "Ally Player Gain Coin" << "\n";
                prob += vars::allyProb;
            }
            else
            {
                //std::cout << "Enemy Player Lose Coin" << "\n";
                prob = vars::enemyProb;
            }
        }catch(std::exception e)
        {
            prob = vars::allyProb;
        }

        //std::cout << "=================================\n";
        return RollCoinParry_o(__this, prob, action, oppoAction);
    }



    inline void (_fastcall*StartDetection_o)();

    inline void __stdcall StartDetection_h()
    {
        std::cout << "DETECTION 1F DEACTIVATED\n";
        return;
    }

    inline void (_fastcall*StartDetectionA_o)(System_Action_string__o*);

    inline void __stdcall StartDetectionA_h(System_Action_string__o* callback)
    {
        std::cout << "DETECTION AF DEACTIVATED\n";
        return;
    }

    inline void (__fastcall*StartDetectionAutomatically_o)(CodeStage_AntiCheat_Detectors_InjectionDetector_o*);

    inline void __stdcall StartDetectionAutomatically_h(CodeStage_AntiCheat_Detectors_InjectionDetector_o* __this)
    {
        std::cout << "DETECTION BF DEACTIVATED\n";
        return;
    }


    inline void (__fastcall*AddUnit_o)(BattleObjectManager_o* __this, BattleUnitModel_o* unitModel, int32_t level,
                                       int32_t gaksungLevel);

    inline void __stdcall AddUnit_h(BattleObjectManager_o* __this, BattleUnitModel_o* unitModel, int32_t level,
                                    int32_t gaksungLevel)
    {
        if (GetFaction(unitModel) == 0)
        {
            vars::currentAllyUnits.push_back(unitModel);
            // std::cout << "======================\n";
            // std::cout << "ADDED UNIT: " << GetString(
            //     unitModel->fields._unitDataModel->fields._classInfo->fields.appearance) << "\n";
            // std::cout << "FACTION: PLAYER" << "\n";
            // std::cout << "LEVEL: " << level << "\n";
            // std::cout << "GAKSUNG LEVEL: " << gaksungLevel << "\n";
            auto unitName = GetString(unitModel->fields._unitDataModel->fields._classInfo->fields.appearance);
            if (config.savedStats.contains(unitName))
            {
                auto& stats = config.savedStats[unitName];

                unitModel->fields._unitDataModel->fields._maxHp.fields.hiddenValue = EncryptInt(
                    stats.maxHp, unitModel->fields._unitDataModel->fields._maxHp.fields.currentCryptoKey);
                unitModel->fields._state->fields._hp.fields.hiddenValue = EncryptInt(
                    stats.lastHp != 0 && Functions::IsMirrorDungeon() ? stats.lastHp : stats.maxHp, unitModel->fields._state->fields._hp.fields.currentCryptoKey);
                unitModel->fields._state->fields._maxHp.fields.hiddenValue = EncryptInt(
                    stats.maxHp, unitModel->fields._state->fields._maxHp.fields.currentCryptoKey);

                for (int i = 0; i < unitModel->fields._unitDataModel->fields._skillList->fields._size; i++)
                {
                    auto skill = unitModel->fields._unitDataModel->fields._skillList->fields._items->m_Items[i];
                    auto skillName = GetString(skill->fields._skillData->fields.skillName);
                    if (stats.skills.contains(skillName))
                    {
                        skill->fields._skillData->fields.defaultSkillPower.fields.hiddenValue = EncryptInt(
                            stats.skills[skillName].dmg, skill->fields._skillData->fields.defaultSkillPower.fields.currentCryptoKey);
                    }

                }

                for (int i = 0; i < unitModel->fields._unitDataModel->fields._egoSkillModelList->fields._size; i++)
                {
                    auto skill = unitModel->fields._unitDataModel->fields._egoSkillModelList->fields._items->m_Items[i];
                    auto skillName = GetString(skill->fields._skillData->fields.skillName);
                    if (stats.egoSkills.contains(skillName))
                    {
                        skill->fields._skillData->fields.defaultSkillPower.fields.hiddenValue = EncryptInt(
                            stats.egoSkills[skillName].dmg, skill->fields._skillData->fields.defaultSkillPower.fields.currentCryptoKey);
                    }
                }
            }

            if (vars::use_constant)
            {
                unitModel->fields._unitDataModel->fields._maxHp.fields.hiddenValue = EncryptInt(
                    vars::hp, unitModel->fields._unitDataModel->fields._maxHp.fields.currentCryptoKey);
                unitModel->fields._state->fields._hp.fields.hiddenValue = EncryptInt(
                    vars::hp, unitModel->fields._state->fields._hp.fields.currentCryptoKey);
                unitModel->fields._state->fields._maxHp.fields.hiddenValue = EncryptInt(
                    vars::hp, unitModel->fields._state->fields._maxHp.fields.currentCryptoKey);


                for (int i = 0; i < unitModel->fields._unitDataModel->fields._skillList->fields._size; i++)
                {
                    auto skill = unitModel->fields._unitDataModel->fields._skillList->fields._items->m_Items[i];
                    skill->fields._skillData->fields.defaultSkillPower.fields.hiddenValue = EncryptInt(
                        vars::allySd, skill->fields._skillData->fields.defaultSkillPower.fields.currentCryptoKey);
                }

                for (int i = 0; i < unitModel->fields._unitDataModel->fields._egoSkillModelList->fields._size; i++)
                {
                    auto skill = unitModel->fields._unitDataModel->fields._egoSkillModelList->fields._items->m_Items[i];
                    skill->fields._skillData->fields.defaultSkillPower.fields.hiddenValue = EncryptInt(
                        vars::allyEd, skill->fields._skillData->fields.defaultSkillPower.fields.currentCryptoKey);
                }
            }

            // std::cout << "======================\n";
        }
        else
        {
            vars::currentEnemyUnits.push_back(unitModel);
            if (vars::use_insta_win)
            {
                bool immortal = DecryptBool(unitModel->fields._state->fields._isImmortal);
                if (immortal)
                {
                    unitModel->fields._state->fields._isImmortal.fields.hiddenValue = EncryptBool(false, unitModel->fields._state->fields._isImmortal.fields.currentCryptoKey);
                }
                unitModel->fields._state->fields._isDead.fields.hiddenValue = EncryptBool(true, unitModel->fields._state->fields._isDead.fields.currentCryptoKey);

            }
            if (vars::use_constant && !vars::use_constant_enemy)
            {
                unitModel->fields._unitDataModel->fields._maxHp.fields.hiddenValue = EncryptInt(
                    vars::hpEnemy, unitModel->fields._unitDataModel->fields._maxHp.fields.currentCryptoKey);
                unitModel->fields._state->fields._hp.fields.hiddenValue = EncryptInt(
                    vars::hpEnemy, unitModel->fields._state->fields._hp.fields.currentCryptoKey);
                unitModel->fields._state->fields._maxHp.fields.hiddenValue = EncryptInt(
                    vars::hpEnemy, unitModel->fields._state->fields._maxHp.fields.currentCryptoKey);
                for (int i = 0; i < unitModel->fields._unitDataModel->fields._skillList->fields._size; i++)
                {
                    auto skill = unitModel->fields._unitDataModel->fields._skillList->fields._items->m_Items[i];
                    skill->fields._skillData->fields.defaultSkillPower.fields.hiddenValue = EncryptInt(
                        vars::enemySd, skill->fields._skillData->fields.defaultSkillPower.fields.currentCryptoKey);
                }
            }
        }

        return AddUnit_o(__this, unitModel, level, gaksungLevel);
    }

    void (__fastcall*OnStageEnd_o)(BattleObjectManager_o*, bool);

    void __stdcall OnStageEnd_h(BattleObjectManager_o* __this, bool onClear)
    {
        // std::cout << "ON STAGE END CALLED\n";
        // std::cout << "onClear: " << onClear << "\n";
        if (Functions::IsMirrorDungeon())
        {
            auto units = __this->fields._allUnitDictionary->fields._entries->m_Items;
            for (int i = 0; i < __this->fields._allUnitDictionary->fields._count; i++)
            {
                auto key = units[i].fields.key;
                auto unit = reinterpret_cast<BattleObjectManager_BattleUnit_o*>(units[i].fields.value);
                auto unitName = GetString(unit->fields._model->fields._unitDataModel->fields._classInfo->fields.appearance);
                if (config.savedStats.contains(unitName))
                {
                    config.savedStats[unitName].lastHp = DecryptInt(unit->fields._model->fields._state->fields._hp);
                }
            }
        }

        vars::currentAllyUnits.clear();
        vars::currentEnemyUnits.clear();
        return OnStageEnd_o(__this, onClear);
    }

    int(__fastcall* GetNeedResourceCount_o)(BattleEgoModel_o*, int32_t, bool);
    int __stdcall GetNeedResourceCount_h(BattleEgoModel_o* __this, int32_t attributeType, bool isOverClock)
    {
        if (vars::infinite_ego)
        {
            auto items = __this->fields._egoRequirement->fields._entries->m_Items;
            auto items2 = __this->fields._upgradeRequirement->fields._entries->m_Items;

            if (__this->fields._egoRequirement->fields._count != 0)
            {
                for (int i = 0; i < __this->fields._egoRequirement->fields._count; i++)
                {
                    auto key = reinterpret_cast<int>(items[i].fields.key);
                    auto value = reinterpret_cast<BattleEgoModel_DefaultRecord_o*>(items[i].fields.value);
                    if (value == nullptr)
                        continue;
                    //std::cout << "TYPE: " << key << "\n";
                    //std::cout << "COST: " << value->fields._defaultCost << "\n";

                    value->fields._defaultCost = -99;
                    value->fields._overClockCost = 0;
                    value->fields._usedCost = 0;
                }
            }

            if (__this->fields._upgradeRequirement->fields._count != 0)
            {
                for (int i = 0; i < __this->fields._upgradeRequirement->fields._count; i++)
                {
                    auto value = reinterpret_cast<BattleEgoModel_UpgradeRecord_o*>(items2[i].fields.value);
                    if (value == nullptr)
                        continue;

                    value->fields._defaultCost = -99;
                    value->fields._usedCost = 0;
                }
            }
        }

        return GetNeedResourceCount_o(__this, attributeType, isOverClock);
        //std::cout << "RESOURCE NEEDED " << result << " FROM TYPE " << attributeType << "\n";
    }

    void(__fastcall* BEUpdate_o)(BattleyeManager_o*);
    void __stdcall BEUpdate_h(BattleyeManager_o* __this)
    {
        std::cout << "BE UPDATE CALLED\n";
        return;
    }

    void(__fastcall* UpdateData_o)(GameClasses::UserDataManager* __this, Server_UpdatedFormat_o* updated);
    void __stdcall UpdateData_h(GameClasses::UserDataManager* __this, Server_UpdatedFormat_o* updated)
    {
        std::cout << "DATA CALLED\n";
        if (__this->fields._items != nullptr && __this->fields._items->fields._itemList != nullptr && __this->fields._items->fields._itemList->fields._list != nullptr)
        {
            if (__this->fields._items->fields._itemList->fields._list->fields._size != 0)
                GameClasses::userData = __this;
        }
        return UpdateData_o(__this, updated);
    }

#pragma endregion
}
