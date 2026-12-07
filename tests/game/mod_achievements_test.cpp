// The achievements of mods: the sections [<modid>_<name>] of Data/achievementstrings.ini (mod/mod_data.cpp), read
// from the test mod tests/data/mods/m39lab merged into the game's file, and GiveAchievement by key
// (ui/achievements.cpp).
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

void testModAchievements() {
	ModList mods;
	mods.active.push_back({.id = "M39lab"});
	std::vector<std::string> log;
	const std::string base = read("Data/achievementstrings.ini");
	check(!base.empty() && parseModAchievements(base, mods, log).empty() && log.empty(),
	    "the game's Data/achievementstrings.ini has no achievements of mods");

	const std::string merged = mergeIni(base, {{"m39lab", read("tests/data/mods/m39lab/Data/achievementstrings.ini")}}, log);
	check(log.empty(), "the test mod merges without problems");
	check(parseModAchievements(merged, {}, log).empty() && log.empty(), "without active mods there are none");
	const std::vector<AchievementDef> defs = parseModAchievements(merged, mods, log);
	check(defs.size() == 2, "two sections start with the id of an active mod and _ and have more after it");
	if (defs.size() == 2) {
		check(defs[0].key == "m39lab_first" && defs[0].title == "First Steps" && defs[0].description == "Walked into the lab." &&
		        defs[0].image == "Achv008" && defs[0].index == -1,
		    "the key in lower case, string1, AchvDesc and image");
		check(defs[1].key == "m39lab_second" && defs[1].title == "Second" && defs[1].description.empty() && defs[1].image == "Achv012",
		    "the id in any case; the description empty where left out");
	}
	check(log == std::vector<std::string>{"achievementstrings.ini [m39lab_noimage] is skipped: it has no image", "achievementstrings.ini [m39lab_a=b] is skipped: its key holds ="},
	    "each skipped achievement is logged");

	// GiveAchievement by key, on the game's registries. game_tests reads no options.ini, so no message is shown.
	Game &g = game();
	(void)g.reg.achievements.add("m39lab_test", {.key = "m39lab_test", .index = kBaseAchievementCount, .title = "Test"});
	GiveAchievement("m39lab_test");
	GiveAchievement("m39lab_unknown");
	check(g.mods.achievements == std::set<std::string, std::less<>>{"m39lab_test"}, "a mod achievement is unlocked by its key");
	GiveAchievement("m39lab_test");
	check(g.mods.achievements.size() == 1, "a second time changes nothing");
	g.mods.achievements.clear();
	Achievements.dim(kBaseAchievementCount); // cleared, before and after
	(void)g.reg.achievements.add("s5", {.key = "s5", .index = 5});
	GiveAchievement("s5", 0);
	check(Achievements(5) == 1 && g.mods.achievements.empty(), "a base key gives the base achievement");
	Achievements.dim(kBaseAchievementCount);
}
