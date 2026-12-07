#include "game.h"
#include "content/register_base.h"

// The update handler of the event pocketdimension, SCP-106's pocket dimension (docs/ARCHITECTURE.md 7.5), in a file
// of its own because it is over about 300 lines. extract.py moves it here from the event chain in
// event/update_events.cpp with the job tools/refactor/jobs/M24/pocketdimension.json. The handler is the body of its
// branch, token for token.

static void registerUpdates(core::Registry<EventType> &reg) {
}

void content::registerEventsPocketdimension(Registries &reg) {
	registerUpdates(reg.events);
}
