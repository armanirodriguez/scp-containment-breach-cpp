// The sidecar of saves with mods (save/sidecar.cpp) on a temporary directory: a round trip through the hooks, the
// check of a save's mods, saves without mods, and a malformed file.
#include "check.h"
#include "game.h"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <process.h>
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

	const ModList mods = modList({{"a", "1.0"}, {"B", ""}});
	core::Registry<ModSaveHooks> hooks;
	ModValues got;
	int loads = 0;
	const ModValues saved = {{"x", "1"}, {"y", " two = words "}, {"bad=key", "v"}, {"[k", "v"}, {"z", "line\nbreak"}, {"", "e"}};
	const auto onLoad = [&](const ModValues &v) {
		got = v;
		loads++;
	};
	check(hooks.add("a", {.onSave = [&] { return saved; }, .onLoad = onLoad}) != nullptr, "the hooks of a are registered");

	const std::string s1 = saveDir(dir / "s1");
	writeSidecar(s1, mods, hooks);
	check(read(dir / "s1" / "mods.ini") == "[mods]\na=1.0\nB=\n[mod:a]\nx=1\ny= two = words \n",
	    "the mods with their versions, then a's data without the pairs that the format cannot hold");
	loadSidecar(s1, mods, hooks);
	check(loads == 1 && got == ModValues{{"x", "1"}, {"y", " two = words "}}, "onLoad gets the saved pairs back");
	check(missingMods(s1, mods).empty() && missingMods(s1, modList({{"A", ""}, {"b", "2"}, {"c", ""}})).empty(),
	    "all the save's mods are active (ids ignore case, versions do not count)");
	check(missingMods(s1, modList({{"a", ""}})) == "B", "a missing mod is named");
	check(missingMods(s1, {}) == "B, a", "without mods every mod of the save is missing, in the order of their bytes");

	const std::string s2 = saveDir(dir / "s2");
	check(missingMods(s2, {}).empty() && missingMods(s2, mods).empty(), "a save without a sidecar loads, with or without mods");
	loadSidecar(s2, mods, hooks);
	check(loads == 2 && got.empty(), "onLoad of a save without a sidecar gets nothing");
	loadSidecar(s1, {}, hooks);
	check(loads == 2, "without active mods loading reads nothing and calls nothing");
	writeSidecar(s2, {}, hooks);
	check(!fs::exists(dir / "s2" / "mods.ini"), "without mods nothing is written");
	writeSidecar(s1, {}, hooks);
	check(!fs::exists(dir / "s1" / "mods.ini"), "a save without mods deletes the sidecar of an older save with them");

	write(dir / "s3" / "mods.ini", "garbage\n[\n[mods\nmods]\n=x\n[mods]\r\n\nno equals\n=\n\0=1\nd=1\r\n[mod:A]\nq=\n[mod:a]\nq=later\n"s);
	const std::string s3 = saveDir(dir / "s3");
	check(missingMods(s3, {}) == "\0, d"s, "a malformed sidecar: the lines that fit the format count");
	loadSidecar(s3, mods, hooks);
	check(loads == 3 && got == ModValues{{"q", ""}}, "the first section whose name matches gives the data");

	fs::remove_all(dir, ec);
	check(!fs::exists(dir), "the temporary directory is gone");
}
