#include "game.h"
#include "content/register_base.h"

// The events domain registers one handler file after the other (docs/ARCHITECTURE.md 7.2). Append new files;
// never reorder.
void content::registerEvents(Registries &reg) {
	registerEventsLcz(reg);
	registerEventsHcz(reg);
	registerEventsEz(reg);
	registerEventsAlarm(reg);
	registerEvents173(reg);
	registerEventsRoom2tunnel(reg);
	registerEventsPocketdimension(reg);
	registerEventsRoom2servers(reg);
	registerEventsRoom035(reg);
	registerEventsRoom2sl(reg);
	registerEventsQuickLoad(reg); // after the update handlers: content::set adds the hook to their entries
	registerEventsNewGame(reg);
}
