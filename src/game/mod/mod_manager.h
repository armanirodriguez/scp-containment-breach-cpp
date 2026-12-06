#pragma once

// The mod manager (docs/ARCHITECTURE.md 15.1-15.3): which mods are active, and in which order.
//
// A mod is a directory mods/<id>. Directories whose names start with a dot are not mods. Ids compare without
// regard to case, as folder names do on Windows. A mod may have a mod.ini:
//
//   [mod]
//   name = My Lab           shown by the console command "mods"; the id when missing
//   version = 1.2           free text
//   requires = base, util   ids of mods that must be installed and active, separated by commas
//
// Lines are "key = value". Blank lines and lines that start with ; are skipped, and section and key names ignore
// case. A mod without a mod.ini is a plain file overlay with no requirements.
//
// mods/load_order.txt lists ids in priority order, one per line, and the first one wins. A line "-<id>" disables
// that mod. Blank lines and lines that start with ; are skipped; a line that names no installed mod is ignored, with
// a log line. Mods the file does not list follow the listed ones in alphabetical order, compared with _stricmp as the
// engine's own scan of mods/ does. Without the file every mod is in that order.
//
// A mod whose requirement is missing or disabled is disabled too, and so is every mod in a cycle of requirements.
// A required mod should have a lower priority than the mod that requires it; otherwise a warning is logged.
#include <string>
#include <vector>

struct Game;

struct ModInfo {
	std::string id; // the directory name under mods/
	std::string name; // [mod] name, or the id
	std::string version; // [mod] version, or ""
	std::vector<std::string> required; // [mod] requires
	std::string disabledReason; // why the mod is disabled; "" while it is active
};

struct ModList {
	std::vector<ModInfo> active; // in priority order: the first one wins
	std::vector<ModInfo> disabled; // in the same order as they would have had
	std::vector<std::string> log; // the problems found, one line each, for the log and the console
};

// Reads the mods in root ("mods" in the game). Without that directory the lists are empty and there is no log.
[[nodiscard]] ModList scanMods(const std::string &root);

// Start-up: scans "mods", stores the result in g.mods, gives the engine the order of the active mods
// (bbSetModOrder) and writes the log lines to the debug log and the console.
void startMods(Game &g);
