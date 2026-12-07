#pragma once

void SaveGame(std::string file);
void LoadGame(std::string file);
void LoadGameQuick(std::string file);
void LoadSaveGames();
void LoadSavedMaps();
void LoadMap(std::string file);

// The sidecar of a save with mods, <dir>mods.ini (save/sidecar.cpp, docs/ARCHITECTURE.md 15.7); dir is the save's
// folder with its trailing backslash, as SaveGame and the loaders get it. save.txt itself never changes for mods.
//   [mods]          the active mods in priority order, one line <id>=<version> each
//   [npcs]          the NPC types of mods (legacyId 128 to 254), one line <NPC byte>=<key> each; only when there are any
//   [achievements]  the unlocked mod achievements (ModList::achievements), one line <key>=1 each; only when there are any
//   [mod:<id>]      the key=value lines that the mod's onSave gave (ModSaveHooks in mod/mod_manager.h)
// The text after the first = is the value, untrimmed. Lines that are neither a section nor hold an = are skipped.
// writeSidecar, called after save.txt is written: with active mods it writes the file, without them it deletes one
// that a save under the same name made with mods left behind.
void writeSidecar(const std::string &dir, const ModList &mods, const Registries &reg);
// The NPC bytes of the save's save.txt mapped to today's NPC types: a byte that [npcs] lists becomes the legacyId of
// the type of its key, or 0 (no type, with a log line) when no type has that key now (the save list refuses such a
// save: missingNpcTypes, as an NPC without a type has no entities); every other byte stays. A save's mod types change
// bytes when the mods add other types, or add them in another order. Without active mods, or without a sidecar, every
// byte stays.
[[nodiscard]] std::array<int, 256> npcKindMap(const std::string &dir, const ModList &mods, const core::Registry<NpcType> &types);
// The ids of the save's mods that are not active, separated by ", ", or "" when it can be loaded. A save without a
// sidecar (made without mods, or by v1.3.11) can always be loaded.
[[nodiscard]] std::string missingMods(const std::string &dir, const ModList &mods);
// The keys of the save's [npcs] that no NPC type has now (a mod renamed or dropped the type, or it was skipped),
// separated by ", ", or "" when there are none. Without active mods it is "": npcKindMap maps nothing then.
[[nodiscard]] std::string missingNpcTypes(const std::string &dir, const ModList &mods, const core::Registry<NpcType> &types);
// Called at the end of loading: sets mods.achievements to the save's mod achievements that are registered, and gives
// each active mod with an onLoad its section, empty when the save has none. Without active mods it does nothing.
void loadSidecar(const std::string &dir, ModList &mods, const Registries &reg);
