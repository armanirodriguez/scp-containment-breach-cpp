// The world dump of the replay oracle (tools/regress.py, docs/ARCHITECTURE.md 14). With BB_DUMPWORLD set, every map
// generation and every load appends the rooms, the MapTemp grid, the events, the items and the NPCs to worlddump.txt
// in the working directory, so that a changed random sequence shows as a changed line.
//
// The dump only reads. It calls no Rand, creates and changes nothing, and never goes through a Null reference
// (that would log an error, which becomes on-screen text). Without the variable nothing here runs.
#include "game.h"

#include <format>
#include <fstream>
#include <string_view>

namespace {

// The live objects of a Blitz type in list order, as plain pointers: no reference is taken or released.
template <class T>
T *firstLive() {
	return static_cast<T *>(bbStep(&bbHead<T>(), &bbObj::bb_next));
}
template <class T>
T *nextLive(T *o) {
	return static_cast<T *>(bbStep(o, &bbObj::bb_next));
}

// Items and NPCs keep their position in the engine. EntityX/Y/Z only read it, as SaveGame does.
std::string position(int entity) {
	if (entity == 0) return "no entity";
	const float x = EntityX(entity, 1);
	const float y = EntityY(entity, 1);
	const float z = EntityZ(entity, 1);
	return std::format("{} {} {}", x, y, z);
}

} // namespace

void dumpWorld(std::string_view cause) {
	static const bool enabled = std::getenv("BB_DUMPWORLD") != nullptr;
	if (!enabled) return;

	std::ofstream out("worlddump.txt", std::ios::app);
	out << std::format("== {} seed={}\n", cause, RandomSeed);

	int index = 0;
	for (Rooms *r = firstLive<Rooms>(); r; r = nextLive(r), index++) {
		const RoomTemplates *rt = static_cast<RoomTemplates *>(r->RoomTemplate.live());
		out << std::format("room {} {} x={} z={} angle={} zone={}\n", index, rt ? rt->Name : "(no template)", r->x, r->z, r->angle, r->zone);
	}

	// One line per second index of MapTemp(x, y). The whole array, read in place: MapTemp(x, y) logs when out of range.
	if (!MapTemp.scale.empty()) {
		const size_t width = size_t(MapTemp.scale[0]);
		for (size_t row = 0; row < MapTemp.data.size(); row += width) {
			out << "maptemp";
			for (size_t x = 0; x < width; x++) out << ' ' << MapTemp.data[row + x];
			out << '\n';
		}
	}

	index = 0;
	for (Events *e = firstLive<Events>(); e; e = nextLive(e), index++) {
		int room = -1; // the place of the event's room in the room list above
		int at = 0;
		for (Rooms *r = firstLive<Rooms>(); r; r = nextLive(r), at++) {
			if (r == e->room.live()) room = at;
		}
		out << std::format("event {} {} room={} state={} {} {} str={}\n", index, e->EventName, room, e->EventState, e->EventState2, e->EventState3, e->EventStr);
	}

	index = 0;
	for (Items *it = firstLive<Items>(); it; it = nextLive(it), index++) {
		const ItemTemplates *itt = static_cast<ItemTemplates *>(it->itemtemplate.live());
		out << std::format("item {} {} [{}] at {}\n", index, it->name, itt ? itt->tempname : "(no template)", position(it->collider));
	}

	index = 0;
	for (NPCs *n = firstLive<NPCs>(); n; n = nextLive(n), index++) {
		out << std::format("npc {} type={} at {} state={}\n", index, n->NPCtype, position(n->Collider), n->State);
	}
}
