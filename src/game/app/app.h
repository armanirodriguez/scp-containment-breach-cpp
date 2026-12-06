#pragma once

// ---- Main.bb

constexpr int MaxDTextures = 8;

// ---- Main.bb

// ---------------------------------------------------------------------------------------------------

struct MEMORYSTATUS : bbObj {
	int dwLength = 0;
	int dwMemoryLoad = 0;
	int dwTotalPhys = 0;
	int dwAvailPhys = 0;
	int dwTotalPageFile = 0;
	int dwAvailPageFile = 0;
	int dwTotalVirtual = 0;
	int dwAvailVirtual = 0;
};

extern bbArray<std::string> KeyName;
extern int i;
extern const bbDataItem bbData[];

void bbInclude_KeyName();
int MilliSecs2();
void LoadEntities();
void InitNewGame();
void InitLoadGame();
void NullGame(int playbuttonsfx = 1);
void SaveOptionsINI();
int ScaledMouseX();
int ScaledMouseY();
void CatchErrors(std::string location);
void PlayStartupVideos();
void ProjectImage(int img, float w, float h, int Quad, int Texture);
int CreateQuad();
void ResetInput();
void bbMain();

// WorldDump.cpp: with BB_DUMPWORLD set, appends the state of the world to worlddump.txt (the oracle compares it)
void dumpWorld(std::string_view cause);
