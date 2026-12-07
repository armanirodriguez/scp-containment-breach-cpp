#pragma once

// The rooms of the base game (docs/ARCHITECTURE.md 7.6). game.h includes this header in front of app/game_state.h,
// because Registries holds the room registry by value. The fill handlers are in rooms_lcz.cpp, rooms_hcz.cpp,
// rooms_ez.cpp and rooms_special.cpp beside it, and register.cpp registers them.
#include <functional>

struct Game;
struct Registries;

// The locals of FillRoom (world/fill_room.cpp) that its branches use. FillRoom owns one per call, zeroed as the
// locals were, and a fill handler binds the members its body names, so it sees them as its branch did
// (CONVENTIONS.md 4.15). extract.py writes the members.
struct FillScratch {
	bbRef<Emitter> em;
	int Glasstex = 0;
	int n = 0;
	int temp = 0;
	int tex = 0;
	int chance_ = 0;
	int temp3 = 0;
	int msh = 0;
	int tempint = 0;
	int sf = 0;
	int b = 0;
	int t = 0;
	int terrain = 0;
	int entity = 0;
	float x = 0.0f;
	float z = 0.0f;
	float dz = 0.0f;
	float y = 0.0f;
	float angle = 0.0f;
	float scale = 0.0f;
	bbRef<WayPoint> w;
	bbRef<WayPoint> w2;
	std::string tempstr;
	std::string tempstr2;
	std::string texname;
	bbRef<Door> d;
	bbRef<Door> d2;
	bbRef<SecurityCam> sc;
	bbRef<Decal> de;
	bbRef<Room> r2;
	bbRef<Item> it;
	int i = 0;
	int xtemp = 0;
	int ytemp = 0;
	int ztemp = 0;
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
