#pragma once

// The rooms of the base game (docs/ARCHITECTURE.md 7.6). game.h includes this header in front of app/game_state.h,
// because Registries holds the room registry by value. The fill handlers are in rooms_lcz.cpp, rooms_hcz.cpp,
// rooms_ez.cpp and rooms_special.cpp beside it, and register.cpp registers them.
#include <functional>

struct Game;
struct Registries;

// The locals of FillRoom (world/fill_room.cpp) that its branches use. FillRoom owns one per call, zeroed as the
// locals were, and a fill handler binds the members its body names, so it sees them as its branch did
// (CONVENTIONS.md 4.15). extract.py writes the members. FillRoom runs one fill handler per call, so by the rule of
// docs/ARCHITECTURE.md 7.3 every local that FillRoom itself does not use is a local of the handlers (M32:
// tools/refactor/extract.py analyse). Only i is left, because FillRoom's tail uses it too.
struct FillScratch {
	int i = 0; // carried value read by: nobody (each fill handler and FillRoom's tail write it before reading it)
};

// An entry of the room registry. The key is the room template name (the section of Data/rooms.ini). FillRoom
// calls fill for a new room, before the shared tail (lights, screens, waypoints, trigger boxes, sound emitters).
struct RoomType {
	std::function<void(bbRef<Room> &r, Game &g, FillScratch &s)> fill;
};

namespace content {
void registerRoomsLcz(Registries &reg); // content/rooms/rooms_lcz.cpp
void registerRoomsHcz(Registries &reg); // content/rooms/rooms_hcz.cpp
void registerRoomsEz(Registries &reg); // content/rooms/rooms_ez.cpp
void registerRoomsSpecial(Registries &reg); // content/rooms/rooms_special.cpp
} // namespace content
