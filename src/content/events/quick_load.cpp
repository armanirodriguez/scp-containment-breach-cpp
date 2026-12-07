#include "game.h"
#include "content/register_base.h"

// The quick-load handlers of the events (docs/ARCHITECTURE.md 7.5): each loads an event's models and NPCs step by
// step, one step a frame, while the player plays on. QuickLoadEvents (event/event_system.cpp) keeps the cursor
// QuickLoad_CurrEvent, the percentage and CatchErrors. extract.py moves them here from the chain of QuickLoadEvents
// with the job tools/refactor/jobs/M25/quick_load.json. Each handler is the body of its branch, token for token.

static void registerQuickLoads(core::Registry<EventType> &reg) {
}

void content::registerEventsQuickLoad(Registries &reg) {
	registerQuickLoads(reg.events);
}
