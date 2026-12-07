#pragma once

// The events of the base game (docs/ARCHITECTURE.md 7.5). game.h includes this header in front of
// app/game_state.h, because Registries holds the events registry by value. The update handlers are in
// content/events/events_lcz.cpp, events_hcz.cpp and events_ez.cpp, and in a file of their own for the events over
// about 300 lines (alarm.cpp, 173.cpp, room2tunnel.cpp, pocketdimension.cpp, room2servers.cpp, room035.cpp,
// room2sl.cpp); the quick-load handlers are in content/events/quick_load.cpp and the new-game presets in
// new_game.cpp. content/events/register.cpp registers them. content/events/spawn_rules.cpp places the events of a
// new game.
#include <functional>

struct Game;
struct Registries;

// What an update handler tells UpdateEvents. StopAll is the Blitz Exit out of the event loop (the old goto
// bb_exit1): it skips this event's CatchErrors and still runs the explosion tail.
enum class EventFlow {
	Next,
	StopAll,
};

// The former locals of UpdateEvents that the update code uses, zeroed once per call of UpdateEvents as they were:
// a value can flow from one event's update into the next one's (CONVENTIONS.md 4.15).
struct EventScratch {
	int tex = 0;
	int ia = 0;
	int ib = 0;
	int ic = 0;
	int id = 0;
	int tempInt = 0;
	int tempInt2 = 0;
	int ix = 0;
	int iy = 0;
	int oldSeed = 0;
	int dir = 0;
	int firstX = 0;
	int lastX = 0;
	int firstY = 0;
	int lastY = 0;
	int sf = 0;
	int b = 0;
	int t = 0;
	int aa = 0;
	int prevGenLever = 0;
	int nazi = 0;
	int sound = 0;
	int place = 0;
	bbRef<Door> do_;
	bbRef<Door> dr;
	bbRef<WayPoint> w;
	bbRef<WayPoint> wayp;
	bbRef<Decal> de;
	bbRef<Decal> d;
	float fdir = 0.0f;
	float tempF = 0.0f;
	float tempF2 = 0.0f;
	float tempF3 = 0.0f;
	float bb = 0.0f;
	float cc = 0.0f;
	float ang = 0.0f;
	float scale = 0.0f;
	float xspawn = 0.0f;
	float zspawn = 0.0f;
	bbVec<int, 8> Meshes;
	std::string texname;
	bbRef<ItemTemplate> itt;
	bbRef<Dummy1499> du;
	float dist = 0.0f;
	int i = 0;
	int temp = 0;
	int pvt = 0;
	std::string strtemp;
	bbRef<Particle> p;
	bbRef<Npc> n;
	bbRef<Room> r;
	bbRef<Event> e2;
	bbRef<Item> it;
	bbRef<Item> it2;
	bbRef<Emitter> em;
	bbRef<SecurityCam> sc;
	std::string CurrTrigger = "";
	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;
	float angle = 0.0f;
};

// The former locals of QuickLoadEvents that the quick-load code uses, zeroed once per call of QuickLoadEvents as
// they were.
struct QuickLoadScratch {
	bbRef<Npc> n;
	int i = 0;
	float x = 0.0f;
	float z = 0.0f;
};

// An entry of the events registry; the key is the event name. UpdateEvents calls update for every event of that
// name, every frame. QuickLoadEvents calls quickLoad for the event that is being quick-loaded (QuickLoad_CurrEvent),
// once a frame until it is done. startNewGame calls onNewGame for every event of that name, once the events are
// placed.
struct EventType {
	std::function<EventFlow(bbRef<Event> &e, Game &g, EventScratch &s)> update;
	std::function<void(bbRef<Event> &e, Game &g, QuickLoadScratch &s)> quickLoad;
	std::function<void(bbRef<Event> &e, Game &g)> onNewGame;
};

namespace content {
void registerEventsLcz(Registries &reg); // content/events/events_lcz.cpp
void registerEventsHcz(Registries &reg); // content/events/events_hcz.cpp
void registerEventsEz(Registries &reg); // content/events/events_ez.cpp
void registerEventsAlarm(Registries &reg); // content/events/alarm.cpp
void registerEvents173(Registries &reg); // content/events/173.cpp
void registerEventsRoom2tunnel(Registries &reg); // content/events/room2tunnel.cpp
void registerEventsPocketdimension(Registries &reg); // content/events/pocketdimension.cpp
void registerEventsRoom2servers(Registries &reg); // content/events/room2servers.cpp
void registerEventsRoom035(Registries &reg); // content/events/room035.cpp
void registerEventsRoom2sl(Registries &reg); // content/events/room2sl.cpp
void registerEventsQuickLoad(Registries &reg); // content/events/quick_load.cpp
void registerEventsNewGame(Registries &reg); // content/events/new_game.cpp

void baseSpawnRules(); // content/events/spawn_rules.cpp: places the base game's events (InitEvents calls it)
} // namespace content
