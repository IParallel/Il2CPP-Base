#pragma once
#include "json.h"
#include "input_util.h"

using namespace nlohmann;

struct SkillStats {
	std::string name;
	int dmg;
};

struct EgoStats {
	std::string name;
	int dmg;
};

struct CharacterStats {
	std::string characterName;
	int lastHp = 0;
	int maxHp;
	std::map<std::string, SkillStats> skills;
	std::map<std::string, EgoStats> egoSkills;
};

class Config {
public:
	std::map<std::string, CharacterStats> savedStats;
	std::string key;
	KeyBind menu_key;
	void Load();
	void Save();
	std::string getAppDataPath();
	std::string getSaveFolder();
};

inline Config config;