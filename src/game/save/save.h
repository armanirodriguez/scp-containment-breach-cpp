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
//   [mod:<id>]      the key=value lines that the mod's onSave gave (ModSaveHooks in mod/mod_manager.h)
// The text after the first = is the value, untrimmed. Lines that are neither a section nor hold an = are skipped.
// writeSidecar, called after save.txt is written: with active mods it writes the file, without them it deletes one
// that a save under the same name made with mods left behind.
void writeSidecar(const std::string &dir, const ModList &mods, const core::Registry<ModSaveHooks> &hooks);
// The ids of the save's mods that are not active, separated by ", ", or "" when it can be loaded. A save without a
// sidecar (made without mods, or by v1.3.11) can always be loaded.
[[nodiscard]] std::string missingMods(const std::string &dir, const ModList &mods);
// Called at the end of loading: gives each active mod with an onLoad its section, empty when the save has none.
// Without active mods it does nothing.
void loadSidecar(const std::string &dir, const ModList &mods, const core::Registry<ModSaveHooks> &hooks);
