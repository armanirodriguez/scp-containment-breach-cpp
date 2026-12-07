// The data content of mods: the fill entries of rooms and the spawn rules of events (docs/ARCHITECTURE.md 15.5;
// mod_manager.h has the formats). Mod files are untrusted (15.9): a bad entry is skipped with a log line.
#include "game.h"

#include "bbpath.h"

#include <algorithm>
#include <charconv>
#include <cmath>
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

// The fields of a value, split at | and trimmed.
std::vector<std::string> fields(const std::string &value) {
	std::vector<std::string> out;
	for (size_t p = 0;;) {
		const size_t bar = value.find('|', p);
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
