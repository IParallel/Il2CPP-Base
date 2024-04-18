#include "Config.h"
#include <fstream>
#include <iostream>
#include "xorstr.h"

void Config::Load() {

	std::ifstream i(getSaveFolder() + "\\config.json");
	json config;
	try {
		if (i.fail())
		{
			Save();
			i.close();
			return;
		}

		std::stringstream data;
		data << i.rdbuf();
		config = nlohmann::json::parse(data.str());

		key = config[XorStr("key")];

		for (auto& character : config.items())
		{
			auto& characterName = character.key();
			if (characterName == "key" || characterName == "menu_key")
				continue;
			auto& values = character.value();
			CharacterStats stats;

			stats.characterName = characterName;
			stats.maxHp = values["max_hp"];

			for (auto& skills : values["skills"].items())
			{
				SkillStats skillStats;
				auto& skillName = skills.key();
				auto& skillValues = skills.value();
				stats.skills[skillName] = skillStats;
				stats.skills[skillName].name = skillValues["name"];
				stats.skills[skillName].dmg = skillValues["dmg"];
			}

			for (auto& egoSkills : values["egos"].items())
			{
				EgoStats egoStats;
				auto& egoName = egoSkills.key();
				auto& egoValues = egoSkills.value();
				stats.egoSkills[egoName] = egoStats;
				stats.egoSkills[egoName].name = egoValues["name"];
				stats.egoSkills[egoName].dmg = egoValues["dmg"];
			}

			savedStats[characterName] = stats;
		}

		menu_key = KeyBind(config[XorStr("menu_key")].get<std::string>().c_str());

		i.close();
	}
	catch (...){
		i.close();
		Save();
	}


}


void Config::Save() {
	std::ofstream o(getSaveFolder() + "\\config.json");
	json config;
	try {
		config["key"] = key;
		config["menu_key"] = menu_key.toString();
		for (auto& stats : savedStats)
		{
			auto& characterName = stats.first;
			auto& stat = stats.second;

			config[characterName]["character_name"] = stat.characterName;
			config[characterName]["max_hp"] = stat.maxHp;

			for (auto& skills : stat.skills)
			{
				auto& skillName = skills.first;
				auto& skill = skills.second;

				config[characterName]["skills"][skillName]["name"] = skill.name;
				config[characterName]["skills"][skillName]["dmg"] = skill.dmg;
			}

			for (auto& egos : stat.egoSkills)
			{
				auto& egoName = egos.first;
				auto& skill = egos.second;

				config[characterName]["egos"][egoName]["name"] = skill.name;
				config[characterName]["egos"][egoName]["dmg"] = skill.dmg;
			}
		}

		o << config.dump(4, (char)32, false, json::error_handler_t::ignore);

		o.close();
	}
	catch (std::exception e)
	{
		o.close();
		std::cout << e.what() << "\n";
	}
}


std::string Config::getSaveFolder()
{
	return getAppDataPath() + "\\BELLO\\LIMBONIA";
}

std::string Config::getAppDataPath() {
	std::string appDataPath = std::getenv("LOCALAPPDATA");

	return appDataPath;
}