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
// a value can flow from one event's update into the next one's (CONVENTIONS.md 4.15). By the rule of
// docs/ARCHITECTURE.md 7.3 none can be a handler local (M32, tools/refactor/extract.py analyse): each is bound by
// a handler that does not write it first at its top level. Each member names who reads the value it carries in from
// an earlier event of the loop; "nobody" means that every handler writes it before reading it, on every path.
struct EventScratch {
	int tex = 0; // carried value read by: nobody
	int ia = 0; // carried value read by: nobody
	int ib = 0; // carried value read by: nobody
	int ic = 0; // carried value read by: nobody
	int id = 0; // carried value read by: nobody
	int tempInt = 0; // carried value read by: nobody
	int tempInt2 = 0; // carried value read by: nobody
	int ix = 0; // carried value read by: nobody
	int iy = 0; // carried value read by: nobody
	int oldSeed = 0; // BUG?: read by updateRoom2tunnel: its branch for a loaded grid ends in SeedRnd(oldSeed) unset
	int dir = 0; // carried value read by: nobody
	int firstX = 0; // carried value read by: nobody
	int lastX = 0; // BUG?: never reset by updateRoom2tunnel (its -1 resets name firstX and lastY twice); its failure test reads it
	int firstY = 0; // BUG?: never reset (see lastX); updateRoom2tunnel places Objects[0] with it when no cell qualifies, which its failure test misses
	int lastY = 0; // carried value read by: nobody
	int sf = 0; // carried value read by: nobody
	int b = 0; // carried value read by: nobody
	int t = 0; // carried value read by: nobody
	int aa = 0; // carried value read by: nobody
	int prevGenLever = 0; // carried value read by: nobody
	int nazi = 0; // carried value read by: nobody
	int sound = 0; // carried value read by: nobody
	int place = 0; // carried value read by: nobody
	bbRef<Door> do_; // carried value read by: nobody
	bbRef<Door> dr; // carried value read by: nobody
	bbRef<WayPoint> w; // carried value read by: nobody
	bbRef<WayPoint> wayp; // carried value read by: nobody
	bbRef<Decal> de; // carried value read by: nobody (updateRoom2servers writes it in a loop that always runs)
	bbRef<Decal> d; // carried value read by: nobody
	float fdir = 0.0f; // carried value read by: nobody
	float tempF = 0.0f; // carried value read by: nobody
	float tempF2 = 0.0f; // carried value read by: nobody
	float tempF3 = 0.0f; // carried value read by: nobody
	float bb = 0.0f; // carried value read by: nobody
	float cc = 0.0f; // carried value read by: nobody
	float ang = 0.0f; // carried value read by: nobody
	float scale = 0.0f; // carried value read by: nobody
	float xspawn = 0.0f; // carried value read by: nobody
	float zspawn = 0.0f; // carried value read by: nobody
	bbVec<int, 8> Meshes; // carried value read by: nobody (updateRoom2tunnel writes elements 0-6 before it reads them)
	std::string texname; // carried value read by: nobody
	bbRef<ItemTemplate> itt; // carried value read by: nobody
	bbRef<Dummy1499> du; // carried value read by: nobody
	float dist = 0.0f; // carried value read by: nobody
	int i = 0; // carried value read by: nobody; the explosion tail of UpdateEvents uses it too
	int temp = 0; // carried value read by: nobody
	int pvt = 0; // carried value read by: nobody
	std::string strtemp; // carried value read by: nobody (update173 writes it in every case of its switch on Rand(3))
	bbRef<Particle> p; // carried value read by: nobody; the explosion tail of UpdateEvents uses it too
	bbRef<Npc> n; // carried value read by: nobody
	bbRef<Room> r; // carried value read by: nobody
	bbRef<Event> e2; // carried value read by: nobody
	bbRef<Item> it; // carried value read by: nobody
	bbRef<Item> it2; // carried value read by: nobody
	bbRef<Emitter> em; // carried value read by: nobody
	bbRef<SecurityCam> sc; // carried value read by: nobody
	std::string CurrTrigger = ""; // carried value read by: nobody
	float x = 0.0f; // BUG?: read by update173 on the first frame of the intro (EventState3 == 1), before it computes x
	float y = 0.0f; // BUG?: read by update173 with x (see x)
	float z = 0.0f; // BUG?: read by update173 with x (see x)
	float angle = 0.0f; // carried value read by: nobody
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
// once a frame until it is done. InitNewGame calls onNewGame for every event of that name, once the events are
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
