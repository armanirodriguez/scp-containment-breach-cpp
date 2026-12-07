// The sidecar of a save with mods (save/save.h has the format).
#include "game.h"

#include <algorithm>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <numeric>
#include <string.h>

namespace {

bool sameText(const std::string &a, const std::string &b) {
	return _stricmp(a.c_str(), b.c_str()) == 0;
}

// The sections of a sidecar by name. A missing file has none; a line that fits no rule, and an empty key, are skipped.
std::map<std::string, ModValues> readSidecar(const std::string &file) {
	std::map<std::string, ModValues> sections;
	std::ifstream in(file, std::ios::binary);
	ModValues *section = nullptr;
	for (std::string line; std::getline(in, line);) {
		if (line.ends_with('\r')) line.pop_back();
		const size_t eq = line.find('=');
		if (line.starts_with('[') && line.ends_with(']'))
			section = &sections[line.substr(1, line.size() - 2)];
		else if (section && eq != std::string::npos && eq > 0)
			section->emplace(line.substr(0, eq), line.substr(eq + 1));
	}
	return sections;
}

void report(const std::string &line) {
	DebugLog(line);
	CreateConsoleMsg(line, 255, 150, 0);
}

// The NPC byte that the key of an [npcs] line names, 128 to 254, or 0 when it is no such number.
int npcByte(const std::string &text) {
	int b = 0;
	const auto [end, ec] = std::from_chars(text.data(), text.data() + text.size(), b);
	return ec == std::errc() && end == text.data() + text.size() && b >= 128 && b <= 254 ? b : 0;
}

} // namespace

void writeSidecar(const std::string &dir, const ModList &mods, const Registries &reg) {
	const std::string file = dir + "mods.ini";
	if (mods.active.empty()) {
		std::error_code ec;
		std::filesystem::remove(file, ec); // else the save would stay tied to the mods of the old one
		return;
	}
	std::string text = "[mods]\n";
	for (const ModInfo &m : mods.active) text += m.id + "=" + m.version + "\n";
	std::string npcs;
	for (const NpcType &t : reg.npcTypes)
		if (t.legacyId >= 128) npcs += std::to_string(t.legacyId) + "=" + t.modKey + "\n";
	if (!npcs.empty()) text += "[npcs]\n" + npcs;
	if (!mods.achievements.empty()) text += "[achievements]\n";
	for (const std::string &key : mods.achievements) text += key + "=1\n";
	for (const ModInfo &m : mods.active) {
		const ModSaveHooks *h = reg.saveHooks.find(m.id);
		if (!h || !h->onSave) continue;
		text += "[mod:" + m.id + "]\n";
		for (const auto &[key, value] : h->onSave()) {
			if (key.empty() || key[0] == '[' || key.find_first_of("=\r\n") != std::string::npos ||
			    value.find_first_of("\r\n") != std::string::npos) {
				report("Mod " + m.id + ": the save data " + key.substr(0, key.find_first_of("\r\n")) +
				    " is not saved, its key or value is not allowed in mods.ini");
				continue;
			}
			text += key + "=" + value + "\n";
		}
	}
	std::ofstream out(file, std::ios::binary);
	out << text;
	out.close();
	if (!out) report("Cannot write " + file);
}

std::string missingMods(const std::string &dir, const ModList &mods) {
	std::string missing;
	std::map<std::string, ModValues> sections = readSidecar(dir + "mods.ini");
	for (const auto &[id, version] : sections["mods"]) {
		if (std::ranges::none_of(mods.active, [&](const ModInfo &m) { return sameText(m.id, id); }))
			missing += (missing.empty() ? "" : ", ") + id;
	}
	return missing;
}

std::string missingNpcTypes(const std::string &dir, const ModList &mods, const core::Registry<NpcType> &types) {
	std::string missing;
	if (mods.active.empty()) return missing;
	std::map<std::string, ModValues> sections = readSidecar(dir + "mods.ini");
	for (const auto &[byte, key] : sections["npcs"])
		if (npcByte(byte) != 0 && types.find(key) == nullptr) missing += (missing.empty() ? "" : ", ") + key;
	return missing;
}

void loadSidecar(const std::string &dir, ModList &mods, const Registries &reg) {
	if (mods.active.empty()) return;
	std::map<std::string, ModValues> sections = readSidecar(dir + "mods.ini");
	mods.achievements.clear();
	for (const auto &[key, value] : sections["achievements"]) {
		const AchievementDef *def = reg.achievements.find(key);
		if (def != nullptr && def->index >= kBaseAchievementCount) mods.achievements.insert(key);
	}
	for (const ModInfo &m : mods.active) {
		const ModSaveHooks *h = reg.saveHooks.find(m.id);
		if (!h || !h->onLoad) continue;
		const auto it = std::ranges::find_if(sections, [&](const auto &s) { return sameText(s.first, "mod:" + m.id); });
		h->onLoad(it == sections.end() ? ModValues{} : it->second);
	}
}

std::array<int, 256> npcKindMap(const std::string &dir, const ModList &mods, const core::Registry<NpcType> &types) {
	std::array<int, 256> kinds;
	std::iota(kinds.begin(), kinds.end(), 0);
	if (mods.active.empty()) return kinds;
	std::map<std::string, ModValues> sections = readSidecar(dir + "mods.ini");
	for (const auto &[byte, key] : sections["npcs"]) {
		const int b = npcByte(byte);
		if (b == 0) continue;
		const NpcType *type = types.find(key);
		kinds[b] = type != nullptr ? type->legacyId : 0;
		if (kinds[b] == 0) report("The save's NPC type " + key + " is not there now: its NPCs are loaded without a type");
	}
	return kinds;
}
