// The merged data files (mod/data_merge.cpp): the merge rules, what GetINIString reads from a merged file, and
// mergeDataFiles on a temporary directory.
#include "check.h"
#include "game.h"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <process.h>
#include <string_view>

namespace fs = std::filesystem;

namespace {

void write(const fs::path &file, std::string_view text) {
	fs::create_directories(file.parent_path());
	std::ofstream(file, std::ios::binary) << text;
}

std::string read(const fs::path &file) {
	std::ifstream in(file, std::ios::binary);
	return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

// A base file with what GetINIString does not take for what it looks like.
const std::string kBase = "; header comment = not a key\n"
                          "orphan = 1\n" // before the first section: GetINIString never reads it
                          "[NPC]\n"
                          "speed = 38.0\n"
                          "; speed = 99\n" // the key "; speed"
                          "scale = 0.35\n"
                          "Speed = 7\n" // the second line of the key: GetINIString reads the first
                          "\n"
                          "[npc ]\n" // the section "npc "
                          "speed = 1\n"
                          " [npc]\n" // not a section, it does not start with [
                          "[NPC]\n" // the second section of the name: GetINIString never reads it
                          "speed = 2\n"
                          "[Gone]\n"
                          "a = 1\n"
                          "[gone]\n"
                          "b = 2\n"
                          "[Last]\n"
                          "x = 1"; // no line break at the end

// The lower priority: CR LF.
const std::string kMod1 = "; my mod\r\n"
                          "early = 5\r\n"
                          "[npc]\r\n"
                          "SPEED=40\r\n"
                          "  scale  =  0.5\r\n"
                          "newkey = hello\r\n"
                          ";speed = 1000\r\n"
                          "noequals\r\n"
                          "remove = 0\r\n"
                          "[npc ]\r\n"
                          "added = 1\r\n" // after " [npc]", which belongs to [npc ]
                          "[GONE]\r\n"
                          "remove = 1\r\n"
                          "[nothere]\r\n"
                          "remove = 1\r\n"
                          "[New]\r\n"
                          "; new section comment\r\n"
                          "k = v\r\n";

// The higher priority: CR alone, and a byte order mark in front of the first section.
const std::string kMod2 = "\xEF\xBB\xBF[NPC]\rspeed = 50\r[new]\rk = w\rk2 = z\r";

const std::string kMerged = "; header comment = not a key\n"
                            "orphan = 1\n"
                            "[NPC]\n"
                            "speed = 50\n"
                            "; speed = 99\n"
                            "scale =  0.5\n"
                            "Speed = 7\n"
                            "newkey = hello\n"
                            "\n"
                            "[npc ]\n"
                            "speed = 1\n"
                            " [npc]\n"
                            "added = 1\n"
                            "[NPC]\n"
                            "speed = 2\n"
                            "[Last]\n"
                            "x = 1\n"
                            "[New]\n"
                            "; new section comment\n"
                            "k = w\n"
                            "k2 = z\n";

void testRules() {
	std::vector<std::string> log;
	const std::string mixed = "[a]\r\nx = 1\n\r\r\n y=2\r[b]";
	check(mergeIni(mixed, {}, log) == mixed && log.empty(), "without mods the base comes back byte for byte");
	check(mergeIni(mixed, {{"m", "; only a comment\n"}}, log) == mixed && log.empty(), "a mod with no section changes nothing");

	const std::string merged = mergeIni(kBase, {{"mod1", kMod1}, {"mod2", kMod2}}, log);
	check(merged == kMerged, "patch in place, add a key, remove, append, and the higher priority applied last");
	check(log == std::vector<std::string>{"mod1: early = 5 stands before the first section and is ignored", "mod1: there is no section [nothere] to remove"},
	    "a key before the first section and a remove of nothing are logged");

	log.clear();
	check(mergeIni("[a]\r\nx = 1\r\n", {{"m", "[a]\ny=2\n[b]\nz=3"}}, log) == "[a]\r\nx = 1\r\ny=2\r\n[b]\r\nz=3\r\n",
	    "added lines end like the base's first line");
	check(mergeIni("", {{"m", "[a]\nk=1\n"}}, log) == "[a]\r\nk=1\r\n", "a file the game lacks: the mod's sections, CR LF");
	check(mergeIni("[a]\nk=1\n", {{"m", "[a]\nremove = 1\n[a]\nk=2\n"}}, log) == "[a]\nk=2\n",
	    "a section after a remove of its name is new");
	check(mergeIni("[a]\n\n\n[b]\n", {{"m", "[A]\nk=1\n"}}, log) == "[a]\nk=1\n\n\n[b]\n",
	    "a key goes behind the section's last line that is not blank, here its header");
	check(log.empty(), "nothing else was logged");
}

// GetINIString on the base and the merged file: the mods' values where they gave one, the base's elsewhere.
void testGetIniString(const fs::path &dir) {
	write(dir / "base.ini", kBase);
	write(dir / "merged.ini", kMerged);
	const std::string base = (dir / "base.ini").string(), merged = (dir / "merged.ini").string();
	struct Lookup {
		const char *section, *key, *base, *merged;
	};
	const Lookup lookups[] = {
	    {"npc", "speed", "38.0", "50"},
	    {"NPC", "SCALE", "0.35", "0.5"},
	    {"npc", "newkey", "-", "hello"},
	    {"npc", "; speed", "99", "99"},
	    {"npc ", "speed", "1", "1"},
	    {"npc ", "added", "-", "1"},
	    {"gone", "a", "1", "-"},
	    {"GONE", "b", "-", "-"}, // the second [gone] was never read, and is gone now
	    {"new", "k", "-", "w"},
	    {"New", "k2", "-", "z"},
	    {"last", "x", "1", "1"},
	    {"npc", "orphan", "-", "-"},
	};
	for (const Lookup &l : lookups) {
		const std::string what = std::string(l.section) + "/" + l.key;
		check(GetINIString(base, l.section, l.key, "-") == l.base, ("base.ini " + what).c_str());
		check(GetINIString(merged, l.section, l.key, "-") == l.merged, ("merged.ini " + what).c_str());
	}
}

void testFiles(const fs::path &dir) {
	const fs::path root = dir / "mods", base = dir / "base";
	write(base / "Data" / "x.ini", "[s]\nk = base\nother = 1\n");
	write(root / "a" / "Data" / "x.ini", "[s]\nk = a\n");
	write(root / "a" / "Data" / "readme.txt", "[s]\nk = txt\n");
	write(root / "a" / "Data" / "sub" / "z.ini", "[z]\n");
	write(root / "b" / "Data" / "X.INI", "[s]\nk = b\n");
	write(root / "b" / "Data" / "new.ini", "[n]\nv = 1\n");
	write(root / "c" / "GFX" / "f.txt", "");
	write(root / ".merged" / "Data" / "old.ini", "[old]\n");
	write(root / ".merged" / "GFX" / "f.txt", "");
	ModList mods;
	for (const char *id : {"b", "a", "c", "notinstalled"}) mods.active.push_back({.id = id, .name = id});
	std::vector<std::string> log;
	const auto baseFile = [&](const std::string &rel) { return (base / rel).string(); };

	check(mergeDataFiles(root.string(), mods, baseFile, log) && log.empty(), "the merge is done, without problems");
	const fs::path out = root / ".merged" / "Data";
	check(read(out / "x.ini") == "[s]\nk = b\nother = 1\n", "the base with a, then b, applied");
	check(read(out / "new.ini") == "[n]\r\nv = 1\r\n", "a file the game lacks");
	check(!fs::exists(out / "old.ini") && !fs::exists(root / ".merged" / "GFX"), "the old merge is gone");
	check(!fs::exists(out / "z.ini") && !fs::exists(out / "readme.txt"), "only Data/*.ini files are merged");

	ModList plain;
	plain.active.push_back({.id = "c", .name = "c"});
	check(!mergeDataFiles(root.string(), plain, baseFile, log) && fs::exists(out / "x.ini") && log.empty(),
	    "without a mod's data file nothing is merged and mods/.merged is left alone");

	// A lone surrogate: a name that no code page can spell, so path::string() throws for it.
	const fs::path wide = dir / "wide";
	write(wide / "w" / "Data" / fs::path(L"bad\xD800.ini"), "[s]\nk = bad\n");
	write(wide / "w" / "Data" / fs::path(L"bad\xD800.txt"), "");
	write(wide / "w" / "Data" / "x.ini", "[s]\nk = w\n");
	ModList w;
	w.active.push_back({.id = "w", .name = "w"});
	check(mergeDataFiles(wide.string(), w, baseFile, log) &&
	        log == std::vector<std::string>{(wide / "w" / "Data").generic_string() + ": a file whose name has characters the game cannot use is skipped"},
	    "a data file whose name the code page cannot spell is skipped with a log line, other files without one");
	check(read(wide / ".merged" / "Data" / "x.ini") == "[s]\nk = w\nother = 1\n", "the mod's other data files are merged");
}

} // namespace

void testDataMerge() {
	fs::path dir = fs::temp_directory_path() / ("scpcb_data_merge_test_" + std::to_string(_getpid()));
	std::error_code ec;
	fs::remove_all(dir, ec);
	testRules();
	testGetIniString(dir);
	testFiles(dir);
	fs::remove_all(dir, ec);
	check(!fs::exists(dir), "the temporary directory is gone");
}
