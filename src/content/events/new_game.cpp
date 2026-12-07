#include "game.h"
#include "content/register_base.h"

// The new-game presets of the events (docs/ARCHITECTURE.md 7.5): InitNewGame (app/startup.cpp) calls them once the
// events of a new game are placed. extract.py moves them here from InitNewGame with the job
// tools/refactor/jobs/M25/new_game.json. Each handler is the body of its branch, token for token.

static void registerNewGame(core::Registry<EventType> &reg) {
}

void content::registerEventsNewGame(Registries &reg) {
	registerNewGame(reg.events);
}
