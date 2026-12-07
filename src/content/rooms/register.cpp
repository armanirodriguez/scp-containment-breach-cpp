#include "game.h"
#include "content/register_base.h"

// The fill hooks of the rooms (docs/ARCHITECTURE.md 7.6), one handler file per zone and rooms_special.cpp for the
// rooms of no one zone (gates, checkpoints, rooms that several zones share, 173, the dimensions). extract.py moves
// them there from the chain of FillRoom (world/fill_room.cpp) with the jobs in tools/refactor/jobs/M26 and M27.
void content::registerRooms(Registries &reg) {
	registerRoomsLcz(reg);
	registerRoomsHcz(reg);
	registerRoomsEz(reg);
	registerRoomsSpecial(reg);
}
