// The data content of mods (mod/mod_data.cpp): the sections as GetINIString reads them, and the room fill entries
// and spawn rules of the test mod tests/data/mods/m38lab merged into the game's data files.
#include "check.h"
#include "game.h"

#include <algorithm>
#include <fstream>
#include <iterator>

namespace {

std::string read(const std::string &file) {
	std::ifstream in(file, std::ios::binary);
	return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

void testIniSections() {
	const std::vector<IniSection> sections = iniSections("k = before\r\n"
	                                                     "[One]\r\n"
	                                                     " Key =  a = b \r\n"
	                                                     "key = second\n"
	                                                     "no equals\r"
	                                                     "=empty key\n"
	                                                     " [x]\n" // no section: it does not start with [
	                                                     "[two]\n"
	                                                     "[ONE]\n" // GetINIString reads the first section of a name
	                                                     "k = later\n");
	check(sections.size() == 2 && sections[0].name == "one" && sections[1].name == "two", "the first section of each name");
	check(sections[0].keys == std::vector<std::pair<std::string, std::string>>{{"key", "a = b"}},
	    "the first line of a key, its value trimmed; lines without a key are left out");
	check(sections[1].keys.empty(), "an empty section");
}

void testRoomFill(const std::string &base, const std::string &merged) {
	using Kind = RoomFillEntry::Kind;
	std::vector<std::string> log;
	check(parseRoomFill(base, log).empty() && log.empty(), "the game's Data/rooms.ini has no fill entries");

	const RoomFill fill = parseRoomFill(merged, log);
	check(fill.size() == 2 && fill.contains("room2") && fill.contains("m38lab_room"), "entries of a base room and a mod's room");
	const std::vector<RoomFillEntry> &room2 = fill.at("room2");
	check(room2.size() == 4, "the four good entries of room2");
	if (room2.size() == 4) {
		const RoomFillEntry &item = room2[0], &door = room2[1], &npc = room2[2], &full = room2[3];
		check(item.kind == Kind::Item && item.key == "item1" && item.name == "Level 1 Key Card" && item.tempname == "key1" &&
		        item.x == 0.0f && item.y == 200.0f && item.z == -300.5f,
		    "an item: trimmed names and the position");
		check(door.kind == Kind::Door && door.x == 0.0f && door.y == 0.0f && door.z == 512.0f && door.angle == 90.0f &&
		        door.open == 0 && door.big == 0 && door.keycard == 0 && door.code.empty(),
		    "a door with CreateDoor's defaults");
		check(npc.kind == Kind::Npc && npc.name == "classd" && npc.x == 10.0f && npc.y == 20.0f && npc.z == 30.0f,
		    "an NPC, its kind in lower case");
		check(full.kind == Kind::Door && full.x == -1.5f && full.y == 200.0f && full.angle == 180.0f && full.open == 1 &&
		        full.big == 2 && full.keycard == -1 && full.code == "1234",
		    "a door with every field");
	}
	const std::vector<RoomFillEntry> &lab = fill.at("m38lab_room");
	check(lab.size() == 1 && lab[0].key == "npc7" && lab[0].name == "guard", "the entry of the mod's room, other keys ignored");

	check(log.size() == 10, "each malformed entry is logged");
	check(!log.empty() && log[0] == "rooms.ini [room2] item2 = Level 1 Key Card|key1|1|2 is skipped: it must be name|tempname|x|y|z",
	    "the log line names the room, the entry and the format");
	for (const char *key : {"item3", "item4", "door3", "door4", "door5", "door6", "door7", "npc2", "npc3"}) {
		const std::string start = std::string("rooms.ini [room2] ") + key + " = ";
		check(std::ranges::any_of(log, [&](const std::string &l) { return l.starts_with(start); }), (start + "is logged").c_str());
	}
}

void testSpawnRules(const std::string &base, const std::string &merged) {
	std::vector<std::string> log;
	check(parseSpawnRules(base, log).empty() && log.empty(), "the game's Data/events.ini has no spawn rules");

	const std::vector<SpawnRule> rules = parseSpawnRules(merged, log);
	check(rules.size() == 3, "the three good rules");
	if (rules.size() == 3) {
		check(rules[0].event == "alarm" && rules[0].room == "start" && rules[0].id == 0 && rules[0].prob == 0.0f,
		    "spawn added to a base section; id and prob 0 where left out");
		check(rules[1].event == "m38lab_flicker" && rules[1].room == "room2" && rules[1].id == 0 && rules[1].prob == 0.5f,
		    "a new section, the names in lower case, a chance");
		check(rules[2].event == "173" && rules[2].room == "lockroom" && rules[2].id == 2 && rules[2].prob == 0.0f,
		    "a base event in a new section, by id");
	}
	const std::string bad = " is skipped: spawn must name a room, id be a whole number and prob a number";
	check(log == std::vector<std::string>{"events.ini [m38lab_nospawn]" + bad, "events.ini [m38lab_badid]" + bad, "events.ini [m38lab_badprob]" + bad},
	    "each malformed rule is logged");
}

} // namespace

void testModData() {
	testIniSections();
	std::vector<std::string> log;
	const std::string rooms = read("Data/rooms.ini"), events = read("Data/events.ini");
	check(!rooms.empty() && !events.empty(), "Data/rooms.ini and Data/events.ini are read");
	testRoomFill(rooms, mergeIni(rooms, {{"m38lab", read("tests/data/mods/m38lab/Data/rooms.ini")}}, log));
	testSpawnRules(events, mergeIni(events, {{"m38lab", read("tests/data/mods/m38lab/Data/events.ini")}}, log));
	check(log.empty(), "the test mod merges without problems");
}
