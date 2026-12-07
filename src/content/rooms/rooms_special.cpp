#include "game.h"
#include "content/register_base.h"

// The fill hooks of the rooms outside the three zones: the gates, the checkpoints between the zones and the
// dimensions (docs/ARCHITECTURE.md 7.6). extract.py moves them here from FillRoom (world/fill_room.cpp) with the
// jobs in tools/refactor/jobs/M26 and M27. Each handler is the body of its branch, token for token.

static void registerFills(core::Registry<RoomType> &reg) {
}

void content::registerRoomsSpecial(Registries &reg) {
	registerFills(reg.rooms);
}
