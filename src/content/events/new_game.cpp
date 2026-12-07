#include "game.h"
#include "content/register_base.h"

// The new-game presets of the events (docs/ARCHITECTURE.md 7.5): startNewGame (app/startup.cpp) calls them once the
// events of a new game are placed. extract.py moved them here from InitNewGame (now startNewGame) with the job
// tools/refactor/jobs/M25/new_game.json. Each handler is the body of its branch, token for token.

static void onNewGameRoom2nuke(bbRef<Event> &e, Game &g) {
	e->EventState = 1.0f;
	DebugLog("room2nuke");
}

static void onNewGameRoom106(bbRef<Event> &e, Game &g) {
	e->EventState2 = 1.0f;
	DebugLog("room106");
}

static void onNewGameRoom2sl(bbRef<Event> &e, Game &g) {
	e->EventState3 = 1.0f;
	DebugLog("room2sl");
}

static void registerNewGame(core::Registry<EventType> &reg) {
	content::set(reg, "room2nuke", &EventType::onNewGame, onNewGameRoom2nuke);
	content::set(reg, "room106", &EventType::onNewGame, onNewGameRoom106);
	content::set(reg, "room2sl", &EventType::onNewGame, onNewGameRoom2sl);
}

void content::registerEventsNewGame(Registries &reg) {
	registerNewGame(reg.events);
}
