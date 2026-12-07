// The mod manager: scan, load order and requirements (mod_manager.h has the file formats).
#include "game.h"
#include "mod/mod_api.h"

#include "bbpath.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <string.h>
#include <string_view>

namespace fs = std::filesystem;

namespace {

std::string trim(std::string_view s) {
	size_t b = s.find_first_not_of(" \t\r\n");
	if (b == std::string_view::npos) return "";
	return std::string(s.substr(b, s.find_last_not_of(" \t\r\n") - b + 1));
}

bool sameText(const std::string &a, const std::string &b) {
	return _stricmp(a.c_str(), b.c_str()) == 0;
}

// The trimmed lines of a text file, without blank lines and ; comments. A missing file has none.
std::vector<std::string> readLines(const fs::path &file) {
	std::vector<std::string> lines;
	std::ifstream in(file);
	std::string line;
	for (bool first = true; std::getline(in, line); first = false) {
		if (first && line.starts_with("\xEF\xBB\xBF")) line.erase(0, 3); // the byte order mark some editors write
		if (std::string t = trim(line); !t.empty() && t[0] != ';') lines.push_back(std::move(t));
	}
	return lines;
}

ModInfo readMod(const fs::path &dir, const std::string &id) {
	ModInfo m{.id = id, .name = id};
	bool inMod = false;
	for (const std::string &line : readLines(dir / "mod.ini")) {
		size_t eq = line.find('=');
		if (line[0] == '[') {
			inMod = sameText(line, "[mod]");
		} else if (inMod && eq != std::string::npos) {
			std::string key = trim(std::string_view(line).substr(0, eq));
			std::string value = trim(std::string_view(line).substr(eq + 1));
			if (sameText(key, "name") && !value.empty()) {
				m.name = value;
			} else if (sameText(key, "version")) {
				m.version = value;
			} else if (sameText(key, "requires")) {
				for (size_t p = 0; p <= value.size();) {
					size_t comma = std::min(value.find(',', p), value.size());
					std::string r = trim(std::string_view(value).substr(p, comma - p));
					if (!r.empty()) m.required.push_back(r);
					p = comma + 1;
				}
			}
		}
	}
	return m;
}

} // namespace

ModList scanMods(const std::string &root) {
	ModList out;
	std::vector<ModInfo> mods;
	std::error_code ec;
	for (fs::directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
		if (!it->is_directory(ec)) continue;
		std::string id;
		try {
			id = it->path().filename().string();
		} catch (const std::system_error &) { // a name the ANSI code page cannot spell, as the engine's listDir skips
			out.log.push_back(root + ": a folder whose name has characters the game cannot use is not a mod");
			continue;
		}
		if (id[0] != '.') mods.push_back(readMod(it->path(), id));
	}
	std::sort(mods.begin(), mods.end(), [](const ModInfo &a, const ModInfo &b) {
		return _stricmp(a.id.c_str(), b.id.c_str()) < 0; // as bbResolvePath sorts its scan
	});
	auto find = [&](const std::string &id) -> ModInfo * {
		for (ModInfo &m : mods)
			if (sameText(m.id, id)) return &m;
		return nullptr;
	};
	auto active = [](const ModInfo *m) { return m && m->disabledReason.empty(); };
	auto disable = [&](ModInfo *m, const std::string &reason) {
		m->disabledReason = reason;
		out.log.push_back("Mod " + m->id + " is disabled: " + reason);
	};

	// The sidecar of saves (save/save.h) has a line <id>=<version> per mod, which such an id would break.
	for (ModInfo &m : mods)
		if (m.id[0] == '[' || m.id.find('=') != std::string::npos) disable(&m, "its folder name starts with [ or holds =");

	// The load order: the listed mods, then the others alphabetically.
	std::vector<ModInfo *> order;
	for (const std::string &line : readLines(fs::path(root) / "load_order.txt")) {
		bool off = line[0] == '-';
		std::string id = off ? trim(std::string_view(line).substr(1)) : line;
		ModInfo *m = find(id);
		if (!m) {
			out.log.push_back("load_order.txt: there is no mod " + id + ", the line is ignored");
		} else if (off) {
			m->disabledReason = "load_order.txt disables it";
		} else if (std::ranges::find(order, m) == order.end()) {
			order.push_back(m);
		}
	}
	for (ModInfo &m : mods)
		if (std::ranges::find(order, &m) == order.end()) order.push_back(&m);

	// A cycle of requirements disables every mod in it: a mod is in one when a requirement leads back to it.
	auto leadsTo = [&](ModInfo *from, const ModInfo *to) {
		std::vector<ModInfo *> todo{from}, seen;
		while (!todo.empty()) {
			ModInfo *m = todo.back();
			todo.pop_back();
			if (!active(m) || std::ranges::find(seen, m) != seen.end()) continue;
			if (m == to) return true;
			seen.push_back(m);
			for (const std::string &r : m->required) todo.push_back(find(r));
		}
		return false;
	};
	std::vector<std::pair<ModInfo *, std::string>> cycles;
	for (ModInfo *m : order) {
		if (!active(m)) continue;
		for (const std::string &r : m->required) {
			if (leadsTo(find(r), m)) {
				cycles.emplace_back(m, r);
				break;
			}
		}
	}
	for (const auto &[m, r] : cycles) disable(m, "it requires " + r + " in a cycle of requirements");

	// A missing or disabled requirement disables the mod, and that may disable the mods that require it.
	for (bool changed = true; changed;) {
		changed = false;
		for (ModInfo *m : order) {
			if (!active(m)) continue;
			for (const std::string &r : m->required) {
				const ModInfo *q = find(r);
				if (active(q)) continue;
				disable(m, "it requires " + r + (q ? ", which is disabled" : ", which is not installed"));
				changed = true;
				break;
			}
		}
	}

	for (ModInfo *m : order) (active(m) ? out.active : out.disabled).push_back(*m);

	// A required mod should have a lower priority than the mods that require it.
	for (size_t i = 0; i < out.active.size(); i++) {
		const std::string &id = out.active[i].id;
		for (const std::string &r : out.active[i].required) {
			for (size_t j = 0; j < i; j++) {
				if (sameText(out.active[j].id, r)) {
					out.log.push_back("Mod " + id + " requires " + r + ", which has a higher priority: list " + r + " after " + id +
					    " in load_order.txt");
				}
			}
		}
	}
	return out;
}

void startMods(Game &g) {
	g.mods = scanMods("mods");
	std::vector<std::string> ids;
	for (const ModInfo &m : g.mods.active) ids.push_back(m.id);
	if (!ids.empty()) {
		bbSetModOrder({}); // the merge reads the base game's files
		if (mergeDataFiles("mods", g.mods, bbResolvePath, g.mods.log)) ids.insert(ids.begin(), ".merged");
	}
	bbSetModOrder(ids);
	for (const std::string &line : g.mods.log) {
		DebugLog(line);
		CreateConsoleMsg(line, 255, 150, 0);
	}
}

void ModContext::log(const std::string &line) const {
	DebugLog(id + ": " + line);
	CreateConsoleMsg(id + ": " + line, 255, 150, 0);
}

void registerSourceMods(Registries &reg, const ModList &mods, std::span<const SourceMod> table) {
	for (auto m = mods.active.rbegin(); m != mods.active.rend(); ++m) {
		for (const SourceMod &s : table) {
			if (!sameText(m->id, s.id)) continue;
			ModContext ctx{m->id, reg};
			s.registerMod(ctx);
		}
	}
}
