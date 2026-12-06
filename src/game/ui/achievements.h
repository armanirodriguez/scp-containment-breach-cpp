#pragma once

// ---- Achievements.bb
constexpr int MAXACHIEVEMENTS = 37;

constexpr int Achv008 = 0;
constexpr int Achv012 = 1;
constexpr int Achv035 = 2;
constexpr int Achv049 = 3;
constexpr int Achv055 = 4;
constexpr int Achv079 = 5;
constexpr int Achv096 = 6;
constexpr int Achv106 = 7;
constexpr int Achv148 = 8;
constexpr int Achv205 = 9;
constexpr int Achv294 = 10;
constexpr int Achv372 = 11;
constexpr int Achv420 = 12;
constexpr int Achv427 = 13;
constexpr int Achv500 = 14;
constexpr int Achv513 = 15;
constexpr int Achv714 = 16;
constexpr int Achv789 = 17;
constexpr int Achv860 = 18;
constexpr int Achv895 = 19;
constexpr int Achv914 = 20;
constexpr int Achv939 = 21;
constexpr int Achv966 = 22;
constexpr int Achv970 = 23;
constexpr int Achv1025 = 24;
constexpr int Achv1048 = 25;
constexpr int Achv1123 = 26;

constexpr int AchvMaynard = 27;
constexpr int AchvHarp = 28;
constexpr int AchvSNAV = 29;
constexpr int AchvOmni = 30;
constexpr int AchvConsole = 31;
constexpr int AchvTesla = 32;
constexpr int AchvPD = 33;

constexpr int Achv1162 = 34;
constexpr int Achv1499 = 35;

constexpr int AchvKeter = 36;

// ---- Achievements.bb

struct AchievementMsg : bbObj {
	int achvID = 0;
	std::string txt;
	float msgx = 0.0f;
	float msgtime = 0.0f;
	int msgID = 0;
};

extern bbArray<int> Achievements;
extern int UsedConsole;
extern int AchievementsMenu;
extern int AchvMSGenabled;
extern bbArray<std::string> AchievementStrings;
extern bbArray<std::string> AchievementDescs;
extern bbArray<int> AchvIMG;
extern int AchvLocked;
extern int CurrAchvMSGID;

void GiveAchievement(int achvname, int showMessage = 1);
void AchievementTooltip(int achvno);
void DrawAchvIMG(int x, int y, int achvno);
bbRef<AchievementMsg> CreateAchievementMsg(int id, std::string txt);
void UpdateAchievementMsg();
void bbInclude_Achievements();
