// The data of the example mod, tests/data/mods/example: merged into the game's files (mod/data_merge.cpp), every
// file reads without a problem and gives what the mod means to add (mod/mod_data.cpp, item/item_templates.cpp).
#include "check.h"
#include "game.h"

#include <fstream>
#include <iterator>

namespace {

std::string read(const std::string &file) {
	std::ifstream in(file, std::ios::binary);
	return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

} // namespace

void testExampleMod() {
	ModList mods;
	mods.active.push_back({.id = "example"});
	std::vector<std::string> log;
	const auto merged = [&](const std::string &file) {
		return mergeIni(read("Data/" + file), {{"example", read("tests/data/mods/example/Data/" + file)}}, log);
	};

	std::string error;
	const std::vector<ItemTemplateSpec> items = parseItemTemplates(merged("items.ini"), error);
	check(error.empty() && !items.empty() && items.back().name == "Example Note" && items.back().tempname == "paper",
	    "the item comes after the base templates");

	const RoomFill fill = parseRoomFill(merged("rooms.ini"), log);
	const auto room = fill.find("room2scps");
	check(fill.size() == 1 && room != fill.end() && room->second.size() == 3 && room->second[0].name == "Example Note" &&
	        room->second[1].open == 1 && room->second[2].name == "example_janitor",
	    "room2scps gets the note, an open door and the janitor");

	const std::vector<SpawnRule> rules = parseSpawnRules(merged("events.ini"), log);
	check(rules.size() == 1 && rules[0].event == "example_lab" && rules[0].room == "room2scps", "the event goes into room2scps");

	const std::vector<ModNpcType> types = parseModNpcTypes(merged("NPCs.ini"), log);
	check(types.size() == 1 && types[0].key == "example_janitor" && types[0].base == "classd" && types[0].scale == 1.1f &&
	        types[0].consoleNames == std::vector<std::string>{"janitor", "example_janitor"},
	    "the janitor is a Class-D");

	const std::vector<ModRecipe914> recipes = parseRecipes914(merged("scp914.ini"), log);
	check(recipes.size() == 1 && recipes[0].key == "example note" && recipes[0].steps.size() == 5 &&
	        recipes[0].steps.at("1:1").kind == Recipe914Step::Kind::Item && recipes[0].steps.at("1:1").tempname == "key1",
	    "SCP-914 has a step for the note on every setting");

	const std::vector<AchievementDef> achievements = parseModAchievements(merged("achievementstrings.ini"), mods, log);
	check(achievements.size() == 1 && achievements[0].key == "example_visitor" && achievements[0].image == "Achv714",
	    "the achievement example_visitor");

	check(log.empty(), "nothing is skipped");
}
