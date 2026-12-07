#pragma once

// ---- Achievements.bb
// The base achievements. The count was MAXACHIEVEMENTS; everything that counts achievements uses it (the menu
// pages, the end screen, the keycard odds of SCP-914 and the save bytes), also when mods add achievements. The
// achievements of mods (mod/mod_manager.h) come after them in the registry and have the indexes from 37 on.
constexpr int kBaseAchievementCount = 37;

// The legacy indexes: the save byte and the section "s<index>" of Data/achievementstrings.ini. The values were the
// constants Achv<name>; a number became Scp<number>, AchvSNAV is Snav and AchvPD is Pd.
enum class Achv : int {
	Scp008 = 0,
	Scp012 = 1,
	Scp035 = 2,
	Scp049 = 3,
	Scp055 = 4,
	Scp079 = 5,
	Scp096 = 6,
	Scp106 = 7,
	Scp148 = 8,
	Scp205 = 9,
	Scp294 = 10,
	Scp372 = 11,
	Scp420 = 12,
	Scp427 = 13,
	Scp500 = 14,
	Scp513 = 15,
	Scp714 = 16,
	Scp789 = 17,
	Scp860 = 18,
	Scp895 = 19,
	Scp914 = 20,
	Scp939 = 21,
	Scp966 = 22,
	Scp970 = 23,
	Scp1025 = 24,
	Scp1048 = 25,
	Scp1123 = 26,
	Maynard = 27,
	Harp = 28,
	Snav = 29,
	Omni = 30,
	Console = 31,
	Tesla = 32,
	Pd = 33,
	Scp1162 = 34,
	Scp1499 = 35,
	Keter = 36,
};

// An entry of the achievements registry (ARCHITECTURE.md 7.10). The base entries have the key "s<index>" and
// are registered in index order by bbInclude_Achievements.
struct AchievementDef {
	std::string key;
	int index = -1;
	std::string title; // string1
	std::string description; // AchvDesc
	std::string image; // the file GFX/menu/achievements/<image>.jpg
};

// ---- Achievements.bb

struct AchievementMsg : bbObj {
	int achvID = 0;
	std::string txt;
	float msgx = 0.0f;
	float msgtime = 0.0f;
	int msgID = 0;
};

void GiveAchievement(Achv achv, int showMessage = 1);
// The achievement of a registry key. A mod achievement ("<modid>_<name>") is unlocked in Game::mods.achievements,
// with the message a base one shows; a base key ("s<index>") gives that base achievement; an unknown key does
// nothing (a line in the debug log).
void GiveAchievement(std::string_view key, int showMessage = 1);
void AchievementTooltip(int achvno);
void DrawAchvIMG(int x, int y, int achvno);
bbRef<AchievementMsg> CreateAchievementMsg(int id, std::string txt);
void UpdateAchievementMsg();
// The registry entry of the base achievement with this legacy index (0 to kBaseAchievementCount - 1), or of the
// mod achievement with this index (from kBaseAchievementCount on).
[[nodiscard]] const AchievementDef &baseAchievement(int index);
// Base achievement <index> from its section of Data/achievementstrings.ini: string1, AchvDesc and image, read in
// that order.
[[nodiscard]] AchievementDef readAchievementDef(int index);
void bbInclude_Achievements();
// The pages of the mod achievements in the achievements menu, after the base pages, twelve to a page: the ">" button
// from the last base page on, and on a page of them its achievements and the tooltip under the mouse. page is
// AchievementsMenu before this frame's base buttons ran: the ">" is decided on it, as the base ">" is, so that the
// click that moves the base ">" from page 3 to 4 cannot press this one in the same place too. The other arguments
// are the locals of the menu. Without mod achievements it does nothing.
void drawModAchievementPages(int page, int x, int y, int achvXImg, int separation, float scale);
