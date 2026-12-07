// The data content of mods: the fill entries of rooms, the spawn rules of events, the NPC types, the SCP-914
// recipes and the achievements (docs/ARCHITECTURE.md 15.5; mod_manager.h has the formats). Mod files are untrusted
// (15.9): a bad entry is skipped with a log line.
#include "game.h"

#include "bbpath.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iterator>

namespace {

void report(const std::vector<std::string> &log) {
	for (const std::string &line : log) {
		DebugLog(line);
		CreateConsoleMsg(line, 255, 150, 0);
	}
}

// The text of Data/<name> as the game reads it: through the overlay, so the merge of the mods' copies (15.4).
std::string readData(const std::string &name) {
	std::ifstream in(bbResolvePath("Data\\" + name), std::ios::binary);
	return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

// The fields of a value, split at sep and trimmed.
std::vector<std::string> fields(const std::string &value, char sep = '|') {
	std::vector<std::string> out;
	for (size_t p = 0;;) {
		const size_t bar = value.find(sep, p);
		out.push_back(Trim(value.substr(p, bar == std::string::npos ? bar : bar - p)));
		if (bar == std::string::npos) return out;
		p = bar + 1;
	}
}

// The whole text as a finite float, rounded once like a literal (CONVENTIONS.md 4.13), or as a decimal int.
bool toFloat(const std::string &s, float &out) {
	const char *end = s.data() + s.size();
	const auto [p, ec] = std::from_chars(s.data(), end, out);
	return ec == std::errc() && p == end && std::isfinite(out);
}
bool toInt(const std::string &s, int &out) {
	const char *end = s.data() + s.size();
	const auto [p, ec] = std::from_chars(s.data(), end, out);
	return ec == std::errc() && p == end;
}

// The prefix and one or more digits: "item12".
bool numbered(const std::string &key, std::string_view prefix) {
	return key.size() > prefix.size() && key.starts_with(prefix) &&
	    key.find_first_not_of("0123456789", prefix.size()) == std::string::npos;
}

// As CreateItem finds the template.
bool hasItemTemplate(const std::string &name, const std::string &tempname) {
	for (bbRef<ItemTemplate> it = bbFirst<ItemTemplate>(); it != nullptr; it = bbAfter(it))
		if (Lower(it->name) == Lower(name) && Lower(it->tempname) == Lower(tempname)) return true;
	return false;
}

// Runs the step of a mod's recipe for setting where Use914 would run a base recipe, and returns the new item or Null.
core::Ref<Item> refineFromData(const ModRecipe914 &r, core::Ref<Item> &item, const std::string &setting, float x, float y,
    float z, Game &g) {
	using Kind = Recipe914Step::Kind;
	const auto found = r.steps.find(setting);
	const Recipe914Step keep, &step = found == r.steps.end() ? keep : found->second;
	const NpcType *type = step.kind == Kind::Npc ? g.reg.npcTypes.find(step.name) : nullptr;
	std::string missing;
	if (step.kind == Kind::Item && !hasItemTemplate(step.name, step.tempname))
		missing = "there is no item template " + step.name + "|" + step.tempname;
	else if (step.kind == Kind::Npc && (type == nullptr || !type->create))
		missing = "there is no NPC type " + step.name;
	if (!missing.empty())
		report({"scp914.ini [" + std::string(r.byKind ? "kind:" : "") + r.key + "] " + setting + " keeps the item: " + missing});
	const Kind kind = missing.empty() ? step.kind : Kind::Keep;
	if (kind == Kind::Keep) { // as the final else of Use914
		PositionEntity(item->collider, x, y, z);
		ResetEntity(item->collider);
		return nullptr;
	}
	core::Ref<Item> it2;
	if (kind == Kind::Decal) { // as the base recipes make their decals
		bbRef<Decal> d = CreateDecal(step.decal, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = step.size;
		ScaleSprite(d->obj, d->Size, d->Size);
	} else if (kind == Kind::Item) {
		it2 = CreateItem(step.name, step.tempname, x, y, z);
	} else if (kind == Kind::Npc) {
		CreateNPC(type->legacyId, x, y, z);
	}
	RemoveItem(item);
	return it2;
}

bool hasRoomTemplate(const std::string &name) {
	for (bbRef<RoomTemplate> rt = bbFirst<RoomTemplate>(); rt != nullptr; rt = bbAfter(rt))
		if (rt->Name == name) return true;
	return false;
}

// The entries of the game's Data/rooms.ini whose item template or NPC type exists, read at the first use: the
// files and the registries do not change while the game runs.
const RoomFill &roomFill(const Game &g) {
	static const RoomFill fill = [&g] {
		std::vector<std::string> log;
		RoomFill out = parseRoomFill(readData("rooms.ini"), log);
		for (auto &[room, entries] : out) {
			std::erase_if(entries, [&](const RoomFillEntry &e) {
				std::string missing;
				if (e.kind == RoomFillEntry::Kind::Item && !hasItemTemplate(e.name, e.tempname)) {
					missing = "there is no item template " + e.name + "|" + e.tempname;
				} else if (e.kind == RoomFillEntry::Kind::Npc) {
					const NpcType *type = g.reg.npcTypes.find(e.name);
					if (type == nullptr || !type->create) missing = "there is no NPC type " + e.name;
				}
				if (!missing.empty()) log.push_back("rooms.ini [" + room + "] " + e.key + " is skipped: " + missing);
				return !missing.empty();
			});
		}
		report(log);
		return out;
	}();
	return fill;
}

} // namespace

RoomFill parseRoomFill(std::string_view ini, std::vector<std::string> &log) {
	using Kind = RoomFillEntry::Kind;
	RoomFill fill;
	for (const IniSection &s : iniSections(ini)) {
		for (const auto &[key, value] : s.keys) {
			RoomFillEntry e{.key = key};
			const std::vector<std::string> f = fields(value);
			const size_t n = f.size();
			bool ok = false;
			const char *format = nullptr;
			if (numbered(key, "item")) {
				e.kind = Kind::Item;
				format = "name|tempname|x|y|z";
				ok = n == 5 && !f[0].empty() && !f[1].empty() && toFloat(f[2], e.x) && toFloat(f[3], e.y) && toFloat(f[4], e.z);
				if (ok) {
					e.name = f[0];
					e.tempname = f[1];
				}
			} else if (numbered(key, "door")) {
				e.kind = Kind::Door;
				format = "x|y|z|angle[|open[|big[|keycard[|code]]]], open 0 or 1, big 0 to 3";
				ok = n >= 4 && n <= 8 && toFloat(f[0], e.x) && toFloat(f[1], e.y) && toFloat(f[2], e.z) && toFloat(f[3], e.angle) &&
				    (n < 5 || (toInt(f[4], e.open) && e.open >= 0 && e.open <= 1)) &&
				    (n < 6 || (toInt(f[5], e.big) && e.big >= 0 && e.big <= 3)) && (n < 7 || toInt(f[6], e.keycard));
				if (n == 8) e.code = f[7];
			} else if (numbered(key, "npc")) {
				e.kind = Kind::Npc;
				format = "kind|x|y|z";
				ok = n == 4 && !f[0].empty() && toFloat(f[1], e.x) && toFloat(f[2], e.y) && toFloat(f[3], e.z);
				if (ok) e.name = Lower(f[0]);
			} else {
				continue;
			}
			if (ok)
				fill[s.name].push_back(std::move(e));
			else
				log.push_back("rooms.ini [" + s.name + "] " + key + " = " + value + " is skipped: it must be " + format);
		}
	}
	return fill;
}

void fillRoomFromData(const bbRef<Room> &r, Game &g) {
	if (g.mods.active.empty()) return;
	const RoomFill &fill = roomFill(g);
	const auto entries = fill.find(r->roomTemplate->Name);
	if (entries == fill.end()) return;
	for (const RoomFillEntry &e : entries->second) {
		const float x = r->x + e.x * RoomScale, y = r->y + e.y * RoomScale, z = r->z + e.z * RoomScale;
		if (e.kind == RoomFillEntry::Kind::Item) {
			bbRef<Item> it = CreateItem(e.name, e.tempname, x, y, z);
			EntityParent(it->collider, r->obj);
		} else if (e.kind == RoomFillEntry::Kind::Door) {
			CreateDoor(r->zone, x, y, z, e.angle, r, e.open, e.big, e.keycard, e.code);
		}
	}
}

void spawnRoomNpcs(Game &g) {
	if (g.mods.active.empty()) return;
	const RoomFill &fill = roomFill(g);
	for (bbRef<Room> r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
		const auto entries = fill.find(r->roomTemplate->Name);
		if (entries == fill.end()) continue;
		for (const RoomFillEntry &e : entries->second) {
			if (e.kind != RoomFillEntry::Kind::Npc) continue;
			TFormPoint(e.x, e.y, e.z, r->obj, 0); // through the turned room, as events place their NPCs
			CreateNPC(g.reg.npcTypes.find(e.name)->legacyId, TFormedX(), TFormedY(), TFormedZ());
		}
	}
}

std::vector<SpawnRule> parseSpawnRules(std::string_view ini, std::vector<std::string> &log) {
	std::vector<SpawnRule> rules;
	for (const IniSection &s : iniSections(ini)) {
		const auto value = [&](std::string_view key) -> const std::string * {
			const auto it = std::ranges::find_if(s.keys, [&](const auto &k) { return k.first == key; });
			return it == s.keys.end() ? nullptr : &it->second;
		};
		const std::string *spawn = value("spawn"), *id = value("id"), *prob = value("prob");
		if (spawn == nullptr) continue;
		SpawnRule rule{.event = s.name, .room = Lower(*spawn)};
		if (!rule.room.empty() && (id == nullptr || toInt(*id, rule.id)) && (prob == nullptr || toFloat(*prob, rule.prob)))
			rules.push_back(std::move(rule));
		else
			log.push_back("events.ini [" + s.name + "] is skipped: spawn must name a room, id be a whole number and prob a number");
	}
	return rules;
}

void spawnModEvents(Game &g) {
	if (g.mods.active.empty()) return;
	std::vector<std::string> log;
	for (const SpawnRule &rule : parseSpawnRules(readData("events.ini"), log)) {
		if (g.reg.events.find(rule.event) == nullptr)
			log.push_back("events.ini [" + rule.event + "] is skipped: no code is registered for the event " + rule.event);
		else if (!hasRoomTemplate(rule.room))
			log.push_back("events.ini [" + rule.event + "] is skipped: there is no room " + rule.room);
		else
			CreateEvent(rule.event, rule.room, rule.id, rule.prob);
	}
	report(log);
}

std::vector<ModNpcType> parseModNpcTypes(std::string_view ini, std::vector<std::string> &log) {
	std::vector<ModNpcType> types;
	for (const IniSection &s : iniSections(ini)) {
		const auto value = [&](std::string_view key) -> const std::string * {
			const auto it = std::ranges::find_if(s.keys, [&](const auto &k) { return k.first == key; });
			return it == s.keys.end() ? nullptr : &it->second;
		};
		const std::string *base = value("base"), *texture = value("texture"), *scale = value("scale"), *speed = value("speed"),
		                  *names = value("consolenames");
		if (base == nullptr) continue;
		ModNpcType t{.key = s.name, .base = Lower(*base), .texture = texture ? *texture : ""};
		float f = 0.0f;
		const bool ok = !t.key.empty() && !t.base.empty() && (scale == nullptr || (toFloat(*scale, t.scale) && t.scale > 0.0f)) &&
		    (speed == nullptr || toFloat(*speed, f));
		if (speed != nullptr) t.speed = f;
		t.consoleNames = names ? fields(Lower(*names), ',') : std::vector<std::string>{t.key};
		std::erase(t.consoleNames, "");
		if (ok)
			types.push_back(std::move(t));
		else
			log.push_back("NPCs.ini [" + s.name + "] is skipped: base must name an NPC type, scale be a number above 0 and speed a number");
	}
	return types;
}

void addModNpcTypes(core::Registry<NpcType> &types, const std::vector<ModNpcType> &mods, std::vector<std::string> &log) {
	for (const ModNpcType &m : mods) {
		const std::string head = "NPCs.ini [" + m.key + "] ";
		const NpcType *base = types.find(m.base);
		int id = 128;
		for (const NpcType &t : types) id = std::max(id, t.legacyId + 1);
		const char *skip = types.find(m.key) != nullptr ? "the key is taken"
		    : base == nullptr || !base->create          ? "base names no NPC type that can be created"
		    : id > 254                                  ? "no NPC byte is left"
		                                                : nullptr;
		if (skip != nullptr) {
			log.push_back(head + "is skipped: " + skip);
			continue;
		}
		NpcType t = *base;
		t.legacyId = id;
		t.modKey = m.key;
		t.consoleNames.clear();
		for (const std::string &name : m.consoleNames) {
			if (name.find_first_of(" \t") != std::string::npos || findNpcConsoleName(types, name) != nullptr ||
			    std::ranges::find(t.consoleNames, name) != t.consoleNames.end())
				log.push_back(head + "consoleNames: " + name + " is skipped: it is not one word, or a type has it");
			else
				t.consoleNames.push_back(name);
		}
		std::string texture = m.texture;
		std::error_code ec;
		if (!texture.empty() && !std::filesystem::is_regular_file(bbResolvePath(texture), ec)) {
			log.push_back(head + "texture is skipped: there is no file " + texture);
			texture.clear();
		}
		t.create = [create = base->create, baseId = base->legacyId, id, texture, scale = m.scale,
		               speed = m.speed](core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
			n->NPCtype = baseId; // the base hook counts and copies the NPCs of its own kind
			create(n, g, s);
			n->NPCtype = id;
			if (n->obj == 0) return;
			if (!texture.empty()) {
				const int tex = LoadTexture(texture);
				if (tex != 0) {
					EntityTexture(n->obj, tex);
					FreeTexture(tex);
				}
			}
			if (scale != 1.0f) { // the length of each axis of the model's matrix is its scale on that axis
				const auto axis = [&](int row) {
					const float x = GetMatElement(n->obj, row, 0), y = GetMatElement(n->obj, row, 1), z = GetMatElement(n->obj, row, 2);
					return std::sqrt(x * x + y * y + z * z);
				};
				const float sx = axis(0) * scale, sy = axis(1) * scale, sz = axis(2) * scale;
				ScaleEntity(n->obj, sx, sy, sz);
			}
			if (speed) n->Speed = *speed / 100.0f;
		};
		t.consoleSpawned = [id, key = m.key](core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
			const float x = EntityX(Collider), y = EntityY(Collider) + 0.2f, z = EntityZ(Collider);
			n = CreateNPC(id, x, y, z);
			consoleMSG = key + " spawned.";
		};
		(void)types.add(m.key, std::move(t));
	}
}

void registerModNpcTypes(core::Registry<NpcType> &types, const ModList &mods) {
	if (mods.active.empty()) return;
	std::vector<std::string> log;
	addModNpcTypes(types, parseModNpcTypes(readData("NPCs.ini"), log), log);
	report(log);
}

std::vector<ModRecipe914> parseRecipes914(std::string_view ini, std::vector<std::string> &log) {
	using Kind = Recipe914Step::Kind;
	static const std::string settings[] = {"rough", "coarse", "1:1", "fine", "very fine"};
	std::vector<ModRecipe914> recipes;
	for (const IniSection &s : iniSections(ini)) {
		ModRecipe914 r{.key = s.name, .byKind = s.name.starts_with("kind:")};
		if (r.byKind) r.key.erase(0, 5);
		if (r.key.empty()) {
			log.push_back("scp914.ini [" + s.name + "] is skipped: it names no item");
			continue;
		}
		for (const auto &[setting, value] : s.keys) {
			const std::string head = "scp914.ini [" + s.name + "] " + setting;
			if (std::ranges::find(settings, setting) == std::end(settings)) {
				log.push_back(head + " is skipped: the settings are rough, coarse, 1:1, fine and very fine");
				continue;
			}
			const size_t space = value.find(' ');
			const std::string verb = Lower(value.substr(0, space)), rest = space == std::string::npos ? "" : Trim(value.substr(space));
			Recipe914Step step;
			bool ok = false;
			if (verb == "keep" || verb == "remove") {
				step.kind = verb == "keep" ? Kind::Keep : Kind::Remove;
				ok = rest.empty();
			} else if (verb == "decal") {
				step.kind = Kind::Decal;
				const size_t gap = rest.find(' ');
				ok = toInt(rest.substr(0, gap), step.decal) && step.decal >= 0 && step.decal <= 20 &&
				    (gap == std::string::npos || (toFloat(Trim(rest.substr(gap)), step.size) && step.size > 0.0f));
			} else if (verb == "item") {
				step.kind = Kind::Item;
				const std::vector<std::string> f = fields(rest);
				ok = f.size() == 2 && !f[0].empty() && !f[1].empty();
				if (ok) {
					step.name = f[0];
					step.tempname = f[1];
				}
			} else if (verb == "npc") {
				step.kind = Kind::Npc;
				step.name = Lower(rest);
				ok = !rest.empty();
			}
			if (ok)
				r.steps[setting] = std::move(step);
			else
				log.push_back(head + " = " + value +
				    " is skipped: it must be keep, remove, decal <id 0 to 20> [size], item <name>|<tempname> or npc <type>");
		}
		recipes.push_back(std::move(r));
	}
	return recipes;
}

const Refine914 *modRecipe914(const Game &g, const std::string &key, bool byKind) {
	if (g.mods.active.empty()) return nullptr;
	// The recipes of the game's Data/scp914.ini by name and by tempname, read at the first use.
	static const std::array<std::map<std::string, Refine914, std::less<>>, 2> recipes = [] {
		std::vector<std::string> log;
		std::array<std::map<std::string, Refine914, std::less<>>, 2> out;
		for (const ModRecipe914 &r : parseRecipes914(readData("scp914.ini"), log)) {
			const auto refine = [r](core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &gm,
			                        Refine914Scratch &) { return refineFromData(r, item, setting, x, y, z, gm); };
			out[r.byKind].emplace(r.key, Refine914{.refine = refine});
		}
		report(log);
		return out;
	}();
	const auto it = recipes[byKind].find(Lower(key));
	return it == recipes[byKind].end() ? nullptr : &it->second;
}

std::vector<AchievementDef> parseModAchievements(std::string_view ini, const ModList &mods, std::vector<std::string> &log) {
	std::vector<AchievementDef> defs;
	for (const IniSection &s : iniSections(ini)) {
		if (std::ranges::none_of(mods.active, [&](const ModInfo &m) {
			    const std::string prefix = Lower(m.id) + "_";
			    return s.name.size() > prefix.size() && s.name.starts_with(prefix);
		    }))
			continue;
		const auto value = [&](std::string_view key) {
			const auto it = std::ranges::find_if(s.keys, [&](const auto &k) { return k.first == key; });
			return it == s.keys.end() ? std::string() : it->second;
		};
		AchievementDef def{.key = s.name, .title = value("string1"), .description = value("achvdesc"), .image = value("image")};
		if (def.image.empty())
			log.push_back("achievementstrings.ini [" + s.name + "] is skipped: it has no image");
		else if (def.key.find('=') != std::string::npos)
			log.push_back("achievementstrings.ini [" + s.name + "] is skipped: its key holds =");
		else
			defs.push_back(std::move(def));
	}
	return defs;
}

std::vector<AchievementDef> modAchievements(const ModList &mods) {
	if (mods.active.empty()) return {};
	std::vector<std::string> log;
	std::vector<AchievementDef> defs = parseModAchievements(readData("achievementstrings.ini"), mods, log);
	report(log);
	return defs;
}
