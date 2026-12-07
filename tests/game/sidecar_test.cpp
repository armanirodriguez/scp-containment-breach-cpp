// The sidecar of saves with mods (save/sidecar.cpp) on a temporary directory: a round trip through the hooks, the
// check of a save's mods, saves without mods, and a malformed file.
#include "check.h"
#include "game.h"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <process.h>
#include <algorithm>
#include <array>
#include <string_view>

namespace fs = std::filesystem;
using namespace std::string_literals;

namespace {

void write(const fs::path &file, std::string_view text) {
	fs::create_directories(file.parent_path());
	std::ofstream(file, std::ios::binary) << text;
}

std::string read(const fs::path &file) {
	std::ifstream in(file, std::ios::binary);
	return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

ModList modList(std::initializer_list<std::pair<const char *, const char *>> mods) {
	ModList l;
	for (const auto &[id, version] : mods) l.active.push_back({.id = id, .name = id, .version = version});
	return l;
}

// The folder of a save as SaveGame gets it, with its trailing backslash.
std::string saveDir(const fs::path &dir) {
	fs::create_directories(dir);
	return dir.string() + "\\";
}

} // namespace

void testSidecar() {
	fs::path dir = fs::temp_directory_path() / ("scpcb_sidecar_test_" + std::to_string(_getpid()));
	std::error_code ec;
	fs::remove_all(dir, ec);

	ModList mods = modList({{"a", "1.0"}, {"B", ""}});
	Registries reg;
	core::Registry<ModSaveHooks> &hooks = reg.saveHooks;
	ModValues got;
	int loads = 0;
	const ModValues saved = {{"x", "1"}, {"y", " two = words "}, {"bad=key", "v"}, {"[k", "v"}, {"z", "line\nbreak"}, {"", "e"}};
	const auto onLoad = [&](const ModValues &v) {
		got = v;
		loads++;
	};
	check(hooks.add("a", {.onSave = [&] { return saved; }, .onLoad = onLoad}) != nullptr, "the hooks of a are registered");

	const std::string s1 = saveDir(dir / "s1");
	writeSidecar(s1, mods, reg);
	check(read(dir / "s1" / "mods.ini") == "[mods]\na=1.0\nB=\n[mod:a]\nx=1\ny= two = words \n",
	    "the mods with their versions, then a's data without the pairs that the format cannot hold");
	loadSidecar(s1, mods, reg);
	check(loads == 1 && got == ModValues{{"x", "1"}, {"y", " two = words "}}, "onLoad gets the saved pairs back");
	check(missingMods(s1, mods).empty() && missingMods(s1, modList({{"A", ""}, {"b", "2"}, {"c", ""}})).empty(),
	    "all the save's mods are active (ids ignore case, versions do not count)");
	check(missingMods(s1, modList({{"a", ""}})) == "B", "a missing mod is named");
	check(missingMods(s1, {}) == "B, a", "without mods every mod of the save is missing, in the order of their bytes");

	const std::string s2 = saveDir(dir / "s2");
	check(missingMods(s2, {}).empty() && missingMods(s2, mods).empty(), "a save without a sidecar loads, with or without mods");
	loadSidecar(s2, mods, reg);
	check(loads == 2 && got.empty(), "onLoad of a save without a sidecar gets nothing");
	ModList none;
	loadSidecar(s1, none, reg);
	check(loads == 2, "without active mods loading reads nothing and calls nothing");
	writeSidecar(s2, {}, reg);
	check(!fs::exists(dir / "s2" / "mods.ini"), "without mods nothing is written");
	writeSidecar(s1, {}, reg);
	check(!fs::exists(dir / "s1" / "mods.ini"), "a save without mods deletes the sidecar of an older save with them");

	write(dir / "s3" / "mods.ini", "garbage\n[\n[mods\nmods]\n=x\n[mods]\r\n\nno equals\n=\n\0=1\nd=1\r\n[mod:A]\nq=\n[mod:a]\nq=later\n"s);
	const std::string s3 = saveDir(dir / "s3");
	check(missingMods(s3, {}) == "\0, d"s, "a malformed sidecar: the lines that fit the format count");
	loadSidecar(s3, mods, reg);
	check(loads == 3 && got == ModValues{{"q", ""}}, "the first section whose name matches gives the data");

	// The NPC types of mods: their bytes in [npcs], mapped to the bytes the types have when the save is loaded.
	Registries types;
	(void)types.npcTypes.add("guard", {.legacyId = 3});
	(void)types.npcTypes.add("m_x", {.legacyId = 128, .modKey = "m_x"});
	(void)types.npcTypes.add("m_y", {.legacyId = 129, .modKey = "m_y"});
	const std::string s4 = saveDir(dir / "s4");
	writeSidecar(s4, modList({{"m", "2"}}), types);
	check(read(dir / "s4" / "mods.ini") == "[mods]\nm=2\n[npcs]\n128=m_x\n129=m_y\n", "[npcs] lists the types of mods by byte");
	check(read(dir / "s1" / "mods.ini").find("[npcs]") == std::string::npos, "no [npcs] without types of mods");

	core::Registry<NpcType> now;
	(void)now.add("guard", {.legacyId = 3});
	(void)now.add("m_z", {.legacyId = 128, .modKey = "m_z"});
	(void)now.add("m_y", {.legacyId = 129, .modKey = "m_y"});
	(void)now.add("m_x", {.legacyId = 130, .modKey = "m_x"});
	const auto unchanged = [](const std::array<int, 256> &kinds, std::initializer_list<int> except) {
		for (int b = 0; b < 256; b++)
			if (std::ranges::find(except, b) == except.end() && kinds[b] != b) return false;
		return true;
	};
	std::array<int, 256> kinds = npcKindMap(s4, modList({{"m", ""}}), now);
	check(kinds[128] == 130 && kinds[129] == 129 && unchanged(kinds, {128}), "a byte of [npcs] becomes the byte of its key now");
	check(unchanged(npcKindMap(s4, {}, now), {}), "without active mods every byte stays");
	check(unchanged(npcKindMap(s2, modList({{"m", ""}}), now), {}), "without a sidecar every byte stays");
	write(dir / "s5" / "mods.ini", "[mods]\nm=\n[npcs]\n128=m_gone\n129= m_x\n127=m_x\n255=m_x\nx=m_x\n0130=m_x\n254x=m_none\n");
	kinds = npcKindMap(saveDir(dir / "s5"), modList({{"m", ""}}), now);
	check(kinds[128] == 0 && kinds[129] == 0 && unchanged(kinds, {128, 129}),
	    "a key no type has now gives 0 (the key is not trimmed); bytes out of 128 to 254 are ignored");
	check(missingNpcTypes(saveDir(dir / "s5"), modList({{"m", ""}}), now) == "m_gone,  m_x",
	    "the save list names the keys that give 0, and not those of lines that are ignored");
	check(missingNpcTypes(s4, modList({{"m", ""}}), now).empty(), "no type is missing when all moved to other bytes");
	check(missingNpcTypes(saveDir(dir / "s5"), {}, now).empty() && missingNpcTypes(s2, modList({{"m", ""}}), now).empty(),
	    "none without active mods or without a sidecar");

	// The unlocked mod achievements: [achievements], given back on loading where they are registered.
	ModList unlocked = modList({{"m", ""}});
	unlocked.achievements = {"m_b", "m_a"};
	writeSidecar(saveDir(dir / "s6"), unlocked, types);
	check(read(dir / "s6" / "mods.ini") == "[mods]\nm=\n[npcs]\n128=m_x\n129=m_y\n[achievements]\nm_a=1\nm_b=1\n",
	    "[achievements] lists the unlocked mod achievements in the order of their keys");
	check(read(dir / "s4" / "mods.ini").find("[achievements]") == std::string::npos, "no [achievements] without unlocked ones");
	Registries achv;
	(void)achv.achievements.add("s0", {.key = "s0", .index = 0});
	(void)achv.achievements.add("m_a", {.key = "m_a", .index = kBaseAchievementCount});
	write(dir / "s7" / "mods.ini", "[mods]\nm=\n[achievements]\nm_a=1\nm_gone=1\ns0=1\n");
	ModList loaded = modList({{"m", ""}});
	loaded.achievements = {"m_old"};
	loadSidecar(saveDir(dir / "s7"), loaded, achv);
	check(loaded.achievements == std::set<std::string, std::less<>>{"m_a"},
	    "loading sets the save's mod achievements that are registered, and only those");
	loadSidecar(s2, loaded, achv);
	check(loaded.achievements.empty(), "a save without a sidecar has none");

	fs::remove_all(dir, ec);
	check(!fs::exists(dir), "the temporary directory is gone");
}
