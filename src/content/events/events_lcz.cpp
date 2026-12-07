#include "game.h"
#include "content/register_base.h"

// The update handlers of the small events whose rooms rooms.ini lists in the Light Containment Zone
// (docs/ARCHITECTURE.md 7.5). extract.py moves them here from the event chain in event/update_events.cpp with the
// jobs in tools/refactor/jobs/M21. Each handler is the body of its branch, token for token.

static void registerUpdates(core::Registry<EventType> &reg) {
}

void content::registerEventsLcz(Registries &reg) {
	registerUpdates(reg.events);
}
