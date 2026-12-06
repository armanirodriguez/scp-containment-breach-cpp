#pragma once

// ---- Difficulty.bb

constexpr int SAFE = 0;
constexpr int EUCLID = 1;
constexpr int KETER = 2;
constexpr int CUSTOM = 3;

constexpr int SAVEANYWHERE = 0;
constexpr int SAVEONQUIT = 1;
constexpr int SAVEONSCREENS = 2;

constexpr int EASY = 0;
constexpr int NORMAL = 1;
constexpr int HARD = 2;

// ---- Difficulty.bb
struct Difficulty : bbObj {
	std::string name;
	std::string description;
	int permaDeath = 0;
	int aggressiveNPCs = 0;
	int saveType = 0;
	int otherFactors = 0;

	int r = 0;
	int g = 0;
	int b = 0;

	int customizable = 0;
};

extern bbArray<bbRef<Difficulty>> difficulties;
extern bbRef<Difficulty> SelectedDifficulty;

void bbInclude_Difficulty();
