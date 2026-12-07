#include "game.h"

bbRef<Event> CreateEvent(std::string eventname, std::string roomname, int id, float prob) {
	// roomname = the name of the room(s) you want the event to be assigned to

	// the id-variable determines which of the rooms the event is assigned to,
	// 0 will assign it to the first generated room, 1 to the second, etc

	// the prob-variable can be used to randomly assign events into some rooms
	// 0.5 means that there's a 50% chance that event is assigned to the rooms
	// 1.0 means that the event is assigned to every room
	// the id-variable is ignored if prob <> 0.0

	int i = 0, temp = 0;
	bbRef<Event> e, e2;
	bbRef<Room> r;

	if (bbEq(prob, 0.0f)) {
		for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
			if (roomname == "" || roomname == r->roomTemplate->Name) {
				temp = 0;
				for (e2 = bbFirst<Event>(); e2 != nullptr; e2 = bbAfter(e2)) {
					if (e2->room == r) {
						temp = 1;
						break;
					}
				}

				i++;
				if (i >= id && temp == 0) {
					e = bbNew<Event>();
					e->EventName = eventname;
					e->room = r;
					return e;
				}
			}
		}
	} else {
		for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
			if (roomname == "" || roomname == r->roomTemplate->Name) {
				temp = 0;
				for (e2 = bbFirst<Event>(); e2 != nullptr; e2 = bbAfter(e2)) {
					if (e2->room == r) {
						temp = 1;
						break;
					}
				}

				if (Rnd(0.0f, 1.0f) < prob && temp == 0) {
					e = bbNew<Event>();
					e->EventName = eventname;
					e->room = r;
				}
			}
		}
	}

	return nullptr;
}

// Places the events of a new game on a generated map (docs/ARCHITECTURE.md 7.5): the base game's rules, then
// those of mods. Then come the NPCs that mods put in rooms (Data/rooms.ini), now that every room is turned.
void InitEvents() {
	content::baseSpawnRules();
	spawnModEvents(game()); // the spawn rules of mods (Data/events.ini, docs/ARCHITECTURE.md 15.5)
	spawnRoomNpcs(game());
}

void RemoveEvent(bbRef<Event> e) {
	if (e->Sound != 0) FreeSound_Strict(e->Sound);
	if (e->Sound2 != 0) FreeSound_Strict(e->Sound2);
	if (e->img != 0) FreeImage(e->img);
	bbDelete(e);
}

void QuickLoadEvents() {
	Game &g = game(); // what the quick-load handlers receive
	CatchErrors("Uncaught (QuickLoadEvents)");

	if (QuickLoad_CurrEvent == nullptr) {
		QuickLoadPercent = -1;
		return;
	}

	bbRef<Event> e = QuickLoad_CurrEvent;

	bbRef<Room> r;
	bbRef<SecurityCam> sc, sc2;
	float scale = 0.0f;
	int pvt = 0;
	QuickLoadScratch s;
	bbRef<Npc> &n = s.n;
	int tex = 0;
	int &i = s.i;
	float &x = s.x;
	float &z = s.z;

	// might be a good idea to use QuickLoadPercent to determine the "steps" of the loading process
	// instead of magic values in e\eventState and e\eventStr

	if (core::coverage::on() && core::get(e)) core::coverage::hit("quickload", e->EventName);
	if (const EventType *type = g.reg.events.find(e->EventName); type != nullptr && type->quickLoad) type->quickLoad(e, g, s);

	CatchErrors("QuickLoadEvents " + e->EventName);
}
