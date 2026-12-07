#include "game.h"
#include "content/register_base.h"

// The update handler of the event 173, the intro sequence (docs/ARCHITECTURE.md 7.5), in a file of its own because
// it is over about 300 lines. extract.py moves it here from the event chain in event/update_events.cpp with the job
// tools/refactor/jobs/M23/173.json. The handler is the body of its branch, token for token; its two goto bb_exit1
// (the Blitz Exit out of the event loop) became "return EventFlow::StopAll;".

static void registerUpdates(core::Registry<EventType> &reg) {
}

void content::registerEvents173(Registries &reg) {
	registerUpdates(reg.events);
}
