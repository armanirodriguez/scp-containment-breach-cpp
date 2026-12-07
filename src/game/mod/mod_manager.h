#pragma once

// The mod manager (docs/ARCHITECTURE.md 15.1-15.3): which mods are active, and in which order.
//
// A mod is a directory mods/<id>. Directories whose names start with a dot are not mods, and neither are those whose
// names the ANSI code page cannot spell (with a log line). A directory whose name starts with [ or holds = is a
// disabled mod, because the sidecar of saves (save/save.h) cannot hold its id. Ids compare without regard to case, as
// folder names do on Windows. A mod may have a mod.ini:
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
#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <utility>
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

// Start-up: scans "mods", stores the result in g.mods, merges the data files of the active mods (below), gives the
// engine the order of the active mods (bbSetModOrder), with ".merged" first when there was something to merge, and
// writes the log lines to the debug log and the console.
void startMods(Game &g);

// Merged data files (docs/ARCHITECTURE.md 15.4, mod/data_merge.cpp). For every Data/*.ini that an active mod
// ships, startMods writes mods/.merged/Data/<file>: the base game's file with the mods' copies applied to it, lowest
// priority first. When no active mod ships one, nothing is written, and a mods/.merged of an earlier start is not
// used; otherwise mods/.merged is built anew.
//
// Lines, sections and keys are found as GetINIString (core/ini.cpp) finds them, so a mod changes what the game reads:
// - a line ends at a CR, an LF or a CR LF;
// - a line that starts with [ starts a section, which runs up to the next such line. Its name is the text between
//   the first and the last character, in lower case: "[Room1]" names room1, "[room1] " and " [room1]" do not;
// - a key is the text before the first =, trimmed and in lower case; the key of ";speed = 1" is ";speed";
// - GetINIString reads the first section of a name, and in it the first line of a key.
// A mod's copy is applied section by section, in its order:
// - "remove = 1" (the first remove line of the section decides) deletes every section of that name;
// - a section that the merged text does not have yet is appended at its end, as the mod wrote it;
// - otherwise each key line of the mod's section sets the first line of that key in the first section of that
//   name to the base line's text up to its = and the mod's text after its =; a key the section lacks is added
//   after its last line that is not blank. Lines without =, keys that start with ; and remove are not applied.
// Lines before the mod's first section are ignored, with a log line for a key. The base text stays byte for byte
// apart from the lines changed; an added line ends like the base's first line (CR LF when the base has none).
// A byte order mark at the start of a mod's copy is dropped.

// The merged text of one file: base and the mods' copies (a name for the log, the text), lowest priority first.
[[nodiscard]] std::string mergeIni(std::string_view base, const std::vector<std::pair<std::string, std::string>> &mods,
    std::vector<std::string> &log);

// Writes root/.merged/Data/<file> for every Data/*.ini that a mod in mods.active ships. baseFile("Data/<file>") is the
// path of the base game's file; a missing one counts as empty. Returns whether root/.merged now holds the merge:
// false, with nothing changed, when no active mod ships a data file, and false when root/.merged cannot be cleared.
// Problems go to log, one line each.
bool mergeDataFiles(const std::string &root, const ModList &mods,
    const std::function<std::string(const std::string &)> &baseFile, std::vector<std::string> &log);

// A mod's own data in saves (docs/ARCHITECTURE.md 15.7), registered in Registries::saveHooks under the mod's id.
// SaveGame stores what onSave gives in the save's sidecar (save/save.h), and loading the save gives it back to
// onLoad, empty when the save has none. A key must not be empty, start with [ or hold = or a line break, and a value
// must not hold a line break; a pair that does is not saved, with a log line.
using ModValues = std::map<std::string, std::string>;
struct ModSaveHooks {
	std::function<ModValues()> onSave;
	std::function<void(const ModValues &)> onLoad;
};
