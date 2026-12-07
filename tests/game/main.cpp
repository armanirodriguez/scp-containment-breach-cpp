// game_tests: unit tests of the game, linked with the game's objects (scpcb_game). It opens no window and
// does not start the engine.
// To add tests: write a function void testName() in its own file, declare it here and call it in main.
#include "check.h"

#include <cstdio>

void testMath(); // math_test.cpp
void testBlitz(); // blitz_test.cpp
void testRegistry(); // registry_test.cpp
void testAchievements(); // achievements_test.cpp
void testItemTemplates(); // item_templates_test.cpp
void testRegisterBase(); // register_base_test.cpp
void testNpcTypes(); // npc_types_test.cpp
void testSaveIo(); // save_io_test.cpp
void testDataMerge(); // data_merge_test.cpp
void testSidecar(); // sidecar_test.cpp
void testModData(); // mod_data_test.cpp
void testModsHelp(); // mods_help_test.cpp
void testModNpcTypes(); // mod_npcs_test.cpp
void testModRecipes914(); // mod_recipes_test.cpp
void testModAchievements(); // mod_achievements_test.cpp
void testSourceMods(); // source_mods_test.cpp
void testExampleMod(); // example_mod_test.cpp
void testModManager(); // mod_manager_test.cpp

static int failures = 0;

void check(bool ok, const char *claim, std::source_location at) {
	if (ok) return;
	++failures;
	std::printf("FAILED %s:%u: %s\n", at.file_name(), static_cast<unsigned>(at.line()), claim);
}

int main() {
	testMath();
	testBlitz();
	testRegistry();
	testAchievements();
	testItemTemplates();
	testRegisterBase();
	testNpcTypes();
	testSaveIo();
	testDataMerge();
	testSidecar();
	testModData();
	testModsHelp();
	testModNpcTypes();
	testModRecipes914();
	testModAchievements();
	testSourceMods();
	testExampleMod();
	testModManager();

	if (failures != 0) {
		std::printf("game_tests: FAIL (%d checks failed)\n", failures);
		return 1;
	}
	// ctest looks for this line, not for the exit code.
	std::printf("game_tests: PASS\n");
	return 0;
}
