#include "game.h"
#include "content/register_base.h"

// The update handler of the event room2tunnel, the maintenance tunnel maze (docs/ARCHITECTURE.md 7.5), in a file of
// its own because it is over about 300 lines. extract.py moves it here from the event chain in
// event/update_events.cpp with the job tools/refactor/jobs/M23/room2tunnel.json. The handler is the body of its
// branch, token for token.

static void registerUpdates(core::Registry<EventType> &reg) {
}

void content::registerEventsRoom2tunnel(Registries &reg) {
	registerUpdates(reg.events);
}
