#pragma once

// ======== constants

// ---- FMod.bb
constexpr int Freq = 44100; // Hz
constexpr int Channels = 64; // Standartwert
constexpr int Flags = 0;
constexpr int Mode = 2; // Mode = 2 means that the sounds play in a loop
constexpr int F_Offset = 0;
constexpr int Lenght = 0;
constexpr int MaxVol = 255;
constexpr int MinVol = 0;
constexpr int PanLeft = 0;
constexpr int PanRight = 255;
constexpr int PanMid = -1;
constexpr int AllChannel = -3;
constexpr int FreeChannel = -1;

// ---- StrictLoads.bb

struct Sound : bbObj {
	int internalHandle = 0;
	std::string name;
	bbVec<int, 33> channels;
	int releaseTime = 0;
};

struct Stream : bbObj {
	int sfx = 0;
	int chn = 0;
};
