// The mod manager (mod/mod_manager.cpp) on temporary directories, and the engine's resolver with bbSetModOrder.
#include "check.h"
#include "game.h"

#include "bbpath.h"

#include <filesystem>
#include <fstream>
#include <process.h>
#include <string_view>

namespace fs = std::filesystem;

namespace {

void write(const fs::path &file, std::string_view text) {
	fs::create_directories(file.parent_path());
	std::ofstream(file, std::ios::binary) << text;
}

std::string ids(const std::vector<ModInfo> &mods) {
	std::string s;
	for (const ModInfo &m : mods) s += (s.empty() ? "" : ",") + m.id;
	return s;
}

const ModInfo *byId(const std::vector<ModInfo> &mods, std::string_view id) {
	for (const ModInfo &m : mods)
		if (m.id == id) return &m;
	return nullptr;
}

bool logged(const ModList &l, std::string_view a, std::string_view b) {
	for (const std::string &line : l.log)
		if (line.find(a) != std::string::npos && line.find(b) != std::string::npos) return true;
	return false;
}

void testScanAndModIni(const fs::path &dir) {
	ModList none = scanMods((dir / "nothing").string());
	check(none.active.empty() && none.disabled.empty() && none.log.empty(), "no mods directory: no mods, no log");

	fs::path root = dir / "scan";
	write(root / "B" / "GFX" / "x.txt", "");
	write(root / "a" / "mod.ini", "\xEF\xBB\xBF; a comment\r\n[other]\r\nname = Not This\r\n[MOD]\r\n  Name  =  Mod A  \r\n"
	                              "VERSION=1.2 beta\r\nrequires = c , ,B\r\n\r\n[other]\r\nversion = 9\r\n");
	write(root / "c" / "mod.ini", "[mod]\nname =\n");
	write(root / ".merged" / "Data" / "x.ini", "");
	write(root / "load_order.txt.bak", "");
	ModList l = scanMods(root.string());
	check(ids(l.active) == "a,B,c", "the mods are in _stricmp order, dot folders and files are skipped");
	check(l.disabled.empty() && l.log.empty(), "nothing is disabled or logged");
	if (const ModInfo *a = byId(l.active, "a")) {
		check(a->name == "Mod A" && a->version == "1.2 beta", "name and version come from [mod], trimmed");
		check(a->required == std::vector<std::string>{"c", "B"}, "requires is a comma list; empty entries are dropped");
	}
	if (const ModInfo *b = byId(l.active, "B")) {
		check(b->name == "B" && b->version.empty() && b->required.empty(), "a mod without mod.ini");
	}
	if (const ModInfo *c = byId(l.active, "c")) check(c->name == "c", "an empty name is the id");
}

void testLoadOrder(const fs::path &dir) {
	fs::path root = dir / "order";
	for (const char *id : {"alpha", "Beta", "gamma", "delta"}) write(root / id / "x.txt", "");
	write(root / "load_order.txt", "; priority order\n\ngamma\n  nosuchmod  \n-ALPHA\nBETA\nGamma\n-ghost\n");
	ModList l = scanMods(root.string());
	check(ids(l.active) == "gamma,Beta,delta", "listed mods first in file order, then the others alphabetically");
	check(ids(l.disabled) == "alpha", "-id disables a mod, ids ignore case");
	check(l.disabled.size() == 1 && l.disabled[0].disabledReason == "load_order.txt disables it", "the reason of -id");
	check(logged(l, "load_order.txt", "nosuchmod") && logged(l, "load_order.txt", "ghost") && l.log.size() == 2,
	    "unknown ids are ignored with a log line each, and -alpha is not logged");
}

void testRequirements(const fs::path &dir) {
	fs::path root = dir / "requires";
	auto mod = [&](const char *id, const char *req) {
		write(root / id / "mod.ini", std::string("[mod]\nrequires = ") + req + "\n");
	};
	mod("base", "");
	mod("needsbase", "BASE"); // ids ignore case here too
	mod("missing", "nothere");
	mod("onmissing", "missing");
	mod("onoff", "off");
	mod("off", "");
	mod("cyc1", "cyc2");
	mod("cyc2", "cyc3");
	mod("cyc3", "cyc1");
	mod("oncycle", "base, cyc2");
	mod("self", "self");
	write(root / "load_order.txt", "-off\nneedsbase\n");
	ModList l = scanMods(root.string());
	check(ids(l.active) == "needsbase,base", "only base and the mod that needs it stay active");
	check(ids(l.disabled) == "cyc1,cyc2,cyc3,missing,off,oncycle,onmissing,onoff,self",
	    "the others are disabled, in load order");
	check(logged(l, "missing is disabled", "nothere, which is not installed"), "a missing requirement");
	check(logged(l, "onoff is disabled", "off, which is disabled"), "a requirement disabled by load_order.txt");
	check(logged(l, "onmissing is disabled", "missing, which is disabled"), "a requirement disabled by its own requirement");
	check(logged(l, "cyc1 is disabled", "cyc2 in a cycle") && logged(l, "cyc2 is disabled", "cyc3 in a cycle") &&
	        logged(l, "cyc3 is disabled", "cyc1 in a cycle"),
	    "every mod of a cycle is disabled for the cycle");
	check(logged(l, "self is disabled", "self in a cycle"), "a mod that requires itself");
	check(logged(l, "oncycle is disabled", "cyc2, which is disabled"), "a mod that requires a mod of a cycle");
	check(l.log.size() == 8, "one log line per disabled mod, none for -off");
	if (const ModInfo *m = byId(l.disabled, "missing")) {
		check(m->disabledReason == "it requires nothere, which is not installed", "the reason");
	}

	write(root / "load_order.txt", "-off\nbase\nneedsbase\n");
	ModList w = scanMods(root.string());
	check(ids(w.active) == "base,needsbase" && logged(w, "needsbase requires BASE", "higher priority"),
	    "a required mod of higher priority gives a warning and stays active");
}

void testResolver(const fs::path &dir) {
	fs::path game = dir / "game";
	write(game / "mods" / ".merged" / "GFX" / "f.txt", "");
	write(game / "mods" / "a" / "GFX" / "f.txt", "");
	write(game / "mods" / "b" / "GFX" / "f.txt", "");
	std::error_code ec;
	fs::path cwd = fs::current_path();
	fs::current_path(game);
	// game_tests never called the setter before, so this is the scan, which skips dot folders
	check(bbResolvePath("GFX\\f.txt") == "mods/a/GFX/f.txt", "the scan skips dot folders and is alphabetical");
	bbSetModOrder({"b", "a"});
	check(bbResolvePath("GFX\\f.txt") == "mods/b/GFX/f.txt", "the set order wins over the alphabet");
	check(bbResolvePath("GFX/g.txt") == "GFX/g.txt", "a file no mod has is the path itself");
	bbSetModOrder({});
	check(bbResolvePath("GFX/f.txt") == "GFX/f.txt", "an empty order means no mods, and no scan");
	fs::current_path(cwd, ec);
}

} // namespace

void testModManager() {
	fs::path dir = fs::temp_directory_path() / ("scpcb_mod_manager_test_" + std::to_string(_getpid()));
	std::error_code ec;
	fs::remove_all(dir, ec);
	testScanAndModIni(dir);
	testLoadOrder(dir);
	testRequirements(dir);
	testResolver(dir);
	fs::remove_all(dir, ec);
	check(!fs::exists(dir), "the temporary directory is gone");
}
