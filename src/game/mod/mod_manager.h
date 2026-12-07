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
#include <optional>
#include <set>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

struct Game;
struct NpcType;
struct Refine914;
struct AchievementDef;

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
	// The mod achievements unlocked in the current game, by key (GiveAchievement in ui/achievements.h); the save's
	// sidecar holds them, resetSession empties the set.
	std::set<std::string, std::less<>> achievements;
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

// The sections of an INI text as GetINIString reads them (the rules of the merge above; data_merge.cpp): the first
// section of each name, in the order of the text, with the first line of each key. Names and keys are in lower
// case, and a value is the trimmed text after the first =, as GetINIString returns it. Lines before the first
// section and lines without = are left out.
struct IniSection {
	std::string name;
	std::vector<std::pair<std::string, std::string>> keys; // key and value, in the order of their lines
};
[[nodiscard]] std::vector<IniSection> iniSections(std::string_view text);

// The data content of mods (docs/ARCHITECTURE.md 15.5, mod/mod_data.cpp): keys that only mods give, read from the
// merged data files (15.4) and only while a mod is active. The base game's files have none of them.
//
// Room fill entries, keys in a room's section of Data/rooms.ini, <n> being one or more digits:
//   item<n> = name|tempname|x|y|z                        an item, by the name and tempname of its template
//   door<n> = x|y|z|angle[|open[|big[|keycard[|code]]]]  a door: open 0 or 1, big 0 to 3, keycard and code as
//                                                         CreateDoor takes them; 0 and "" where left out
//   npc<n> = kind|x|y|z                                   an NPC, by the key of its type ("classd", "guard")
// Fields are trimmed. x, y, z and angle are finite decimal floats, the others decimal ints. x, y and z are room
// units, the units of the room's mesh that the fill code multiplies by RoomScale. A room's entries run in the order
// of their lines:
// - FillRoom creates the items and doors after the room's fill hook and before the shared tail, where the fill code
//   places them: at the room's position, parented to the room, which turns them with it.
// - The NPCs come once the rooms of a new map are turned, because they are not parented to their room: at the end
//   of InitEvents for a generated map, at the end of LoadMap for a custom one. A loaded save brings back the NPCs
//   it holds, so they do not come again.
// An entry whose item template or NPC type does not exist is skipped, with a log line in the console.
struct RoomFillEntry {
	enum class Kind {
		Item,
		Door,
		Npc,
	};
	Kind kind = Kind::Item;
	std::string key; // "item1": for the log
	std::string name, tempname; // item: the template's name and tempname; npc: the type's key, in lower case
	float x = 0.0f, y = 0.0f, z = 0.0f, angle = 0.0f;
	int open = 0, big = 0, keycard = 0;
	std::string code;
};
using RoomFill = std::map<std::string, std::vector<RoomFillEntry>, std::less<>>; // by room template name
// The entries of an INI text. A malformed one is left out, with a log line.
[[nodiscard]] RoomFill parseRoomFill(std::string_view ini, std::vector<std::string> &log);
// Creates the items and doors of r's entries. Without active mods it does nothing.
void fillRoomFromData(const bbRef<Room> &r, Game &g);
// Creates the NPCs of the entries of every room. Without active mods it does nothing.
void spawnRoomNpcs(Game &g);

// Spawn rules, the sections of Data/events.ini that have a key spawn:
//   [<event>]
//   spawn = <room>  the name of a room template
//   id = <n>        as CreateEvent takes it: the n-th room of that name that has no event yet; 0 where left out
//   prob = <p>      as CreateEvent takes it: the chance per room, which overrides id; 0 where left out
// The event's name is the section's (in lower case), and the room's is put in lower case. The rules run after the
// base game's (InitEvents, so on a generated map), in the order of their sections. id is a decimal int and prob a
// finite decimal float. A rule whose event has no registered code, or whose room does not exist, is skipped with a
// log line in the console.
struct SpawnRule {
	std::string event, room;
	int id = 0;
	float prob = 0.0f;
};
// The rules of an INI text. A malformed one is left out, with a log line.
[[nodiscard]] std::vector<SpawnRule> parseSpawnRules(std::string_view ini, std::vector<std::string> &log);
// Runs the rules of the game's Data/events.ini. Without active mods it does nothing.
void spawnModEvents(Game &g);

// NPC types of mods, the sections of Data/NPCs.ini that have a key base:
//   [<key>]                 the type's key, the section's name in lower case
//   base = <type>           the key of a type registered before it ("guard", "scp939"), which the new type copies:
//                           its create, update and speed hooks and its mtfName. Create runs as for that type (the
//                           NPC has its NPCtype meanwhile), then the overrides below apply to the NPC it made
//   texture = <file>        a texture put on the NPC's model (n->obj)
//   scale = <factor>        multiplies the size of the NPC's model; a finite number above 0, 1 where left out
//   speed = <speed>         the NPC's speed in the units of NPCs.ini (n->Speed = speed / 100), before the
//                           difficulty's factor; the base type's where left out
//   consoleNames = <names>  the names the spawn command takes, separated by commas: the key where left out, none
//                           where empty. It puts the NPC where it puts most kinds and says "<key> spawned."
// The meshes and the AI stay the base type's: the AI uses the animation frames of its mesh. The new types get the
// NPC bytes 128 to 254 of save.txt in the order they are added; the sidecar of a save (save/save.h) maps them.
struct ModNpcType {
	std::string key, base, texture;
	float scale = 1.0f;
	std::optional<float> speed;
	std::vector<std::string> consoleNames; // trimmed and in lower case
};
// The types of an INI text. A malformed one is left out, with a log line.
[[nodiscard]] std::vector<ModNpcType> parseModNpcTypes(std::string_view ini, std::vector<std::string> &log);
// Adds the types to types after those it holds, each with the next free NPC byte from 128 on. A type whose key is
// taken, whose base is no type with a create hook, or for which no byte up to 254 is left is skipped; so is a
// console name that is no single word or that a type has already, and a texture whose file the game cannot find
// (through the overlay). Each gets a log line.
void addModNpcTypes(core::Registry<NpcType> &types, const std::vector<ModNpcType> &mods, std::vector<std::string> &log);
// At the end of content::registerNpcs: adds the types of the game's Data/NPCs.ini. Without active mods it does nothing.
void registerModNpcTypes(core::Registry<NpcType> &types, const ModList &mods);

// SCP-914 recipes of mods, the sections of Data/scp914.ini, a file that only mods have:
//   [<item name>]           a recipe for the items whose template has that name
//   [kind:<tempname>]       a recipe for the items whose template has that tempname
//   rough = <step>          and coarse, 1:1, fine and very fine: what the setting makes of the item
// A step is one of
//   keep                    the item comes out as it went in; also where a setting is left out
//   remove                  the item is gone
//   decal <id> [size]       the item is gone and a decal lies in the output booth: id 0 to 20 as CreateDecal takes
//                           it, size a finite number above 0, 0.12 where left out
//   item <name>|<tempname>  the item becomes one of that template
//   npc <type>              the item is gone and an NPC of that type (its key) stands in the output booth
// Names and tempnames are matched in any case. Use914 asks for a recipe of the item's name, then for one of its
// tempname, and a mod's recipe comes before the registered one of its key: a data recipe replaces the base recipe.
// A step whose item template or NPC type does not exist when it runs keeps the item, with a log line in the console.
struct Recipe914Step {
	enum class Kind {
		Keep,
		Remove,
		Decal,
		Item,
		Npc,
	};
	Kind kind = Kind::Keep;
	int decal = 0;
	float size = 0.12f;
	std::string name, tempname; // item: the template's name and tempname; npc: the type's key, in lower case
};
struct ModRecipe914 {
	std::string key; // the item name or tempname, in lower case
	bool byKind = false; // [kind:<tempname>]
	std::map<std::string, Recipe914Step> steps; // by setting
};
// The recipes of an INI text. A malformed recipe or step is left out, with a log line.
[[nodiscard]] std::vector<ModRecipe914> parseRecipes914(std::string_view ini, std::vector<std::string> &log);
// The recipe of the game's Data/scp914.ini for an item name, or for a tempname (byKind), or nullptr. Without active
// mods it is nullptr.
[[nodiscard]] const Refine914 *modRecipe914(const Game &g, const std::string &key, bool byKind);

// Mod achievements, the sections of Data/achievementstrings.ini whose names start with the id of an active mod (in
// any case), an underscore and more:
//   [<modid>_<name>]  the key, the section's name in lower case
//   string1 = <title>
//   AchvDesc = <description>
//   image = <name>    the image GFX/menu/achievements/<name>.jpg, through the overlay
// A section without an image, or whose key holds = (the sidecar of saves could not hold it), is skipped with a log
// line. bbInclude_Achievements registers them after the base achievements, in the order of their sections, and
// skips one whose image does not load. Their unlocked flags are not in save.txt but in the sidecar (save/save.h),
// and the achievements menu lists them on pages after the base ones.
[[nodiscard]] std::vector<AchievementDef> parseModAchievements(std::string_view ini, const ModList &mods,
    std::vector<std::string> &log);
// The achievements of the game's Data/achievementstrings.ini; the log goes to the console. Without active mods none.
[[nodiscard]] std::vector<AchievementDef> modAchievements(const ModList &mods);

// Source mods (docs/ARCHITECTURE.md 15.6; mod/mod_api.h is the header a mod includes): the C++ code of a mod, its
// src/*.cpp, compiled into an exe. Each exe of the game has a table of the mods it holds, generated by CMakeLists.txt
// (scpcb_source_mods): the id, which is the mod's folder name, and the function register_<id> that the mod defines.
struct ModContext;
struct Registries;
struct SourceMod {
	const char *id;
	void (*registerMod)(ModContext &ctx);
};
// The table of this exe.
[[nodiscard]] std::span<const SourceMod> sourceMods();
// Calls the register function of every mod of table that is active in mods, lowest priority first, so that the mod
// listed first has the last word. A mod of table that is disabled or not installed is not registered. The end of
// content::registerBase calls it, after the base content and the data content of mods.
void registerSourceMods(Registries &reg, const ModList &mods, std::span<const SourceMod> table);
