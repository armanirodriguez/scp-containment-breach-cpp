// The achievement enum and the loading of the base achievement definitions (docs/ARCHITECTURE.md 7.10).
#include "check.h"
#include "game.h"

#include <array>
#include <string_view>

namespace {

struct Legacy {
	Achv achv;
	int index; // the old constant's value
	std::string_view name; // the old constant's name, which is also the image name in achievementstrings.ini
};

constexpr std::array<Legacy, kBaseAchievementCount> kLegacy{{
    {Achv::Scp008, 0, "Achv008"},
    {Achv::Scp012, 1, "Achv012"},
    {Achv::Scp035, 2, "Achv035"},
    {Achv::Scp049, 3, "Achv049"},
    {Achv::Scp055, 4, "Achv055"},
    {Achv::Scp079, 5, "Achv079"},
    {Achv::Scp096, 6, "Achv096"},
    {Achv::Scp106, 7, "Achv106"},
    {Achv::Scp148, 8, "Achv148"},
    {Achv::Scp205, 9, "Achv205"},
    {Achv::Scp294, 10, "Achv294"},
    {Achv::Scp372, 11, "Achv372"},
    {Achv::Scp420, 12, "Achv420"},
    {Achv::Scp427, 13, "Achv427"},
    {Achv::Scp500, 14, "Achv500"},
    {Achv::Scp513, 15, "Achv513"},
    {Achv::Scp714, 16, "Achv714"},
    {Achv::Scp789, 17, "Achv789"},
    {Achv::Scp860, 18, "Achv860"},
    {Achv::Scp895, 19, "Achv895"},
    {Achv::Scp914, 20, "Achv914"},
    {Achv::Scp939, 21, "Achv939"},
    {Achv::Scp966, 22, "Achv966"},
    {Achv::Scp970, 23, "Achv970"},
    {Achv::Scp1025, 24, "Achv1025"},
    {Achv::Scp1048, 25, "Achv1048"},
    {Achv::Scp1123, 26, "Achv1123"},
    {Achv::Maynard, 27, "AchvMaynard"},
    {Achv::Harp, 28, "AchvHarp"},
    {Achv::Snav, 29, "AchvSNAV"},
    {Achv::Omni, 30, "AchvOmni"},
    {Achv::Console, 31, "AchvConsole"},
    {Achv::Tesla, 32, "AchvTesla"},
    {Achv::Pd, 33, "AchvPD"},
    {Achv::Scp1162, 34, "Achv1162"},
    {Achv::Scp1499, 35, "Achv1499"},
    {Achv::Keter, 36, "AchvKeter"},
}};

constexpr bool enumMatchesLegacy() {
	for (int i = 0; i < kBaseAchievementCount; i++)
		if (int(kLegacy[i].achv) != kLegacy[i].index || kLegacy[i].index != i) return false;
	return true;
}
static_assert(enumMatchesLegacy(), "Achv has the values of the old Achv* constants");
static_assert(kBaseAchievementCount == 37, "the base count was MAXACHIEVEMENTS = 37");

} // namespace

void testAchievements() {
	// game_tests runs in the repository root, so the base data file is found as the game finds it.
	for (const Legacy &l : kLegacy) {
		AchievementDef def = readAchievementDef(l.index);
		check(def.key == "s" + bbStr(l.index), "the key of a base achievement is its ini section s<index>");
		check(def.index == l.index, "readAchievementDef keeps the index");
		check(def.image == l.name, "the image of each base achievement is named like its old constant");
		check(!def.title.empty() && !def.description.empty(), "every base achievement has a title and a description");
	}
	AchievementDef keter = readAchievementDef(int(Achv::Keter));
	check(keter.title == "Survival In a Nightmare", "title is string1");
	check(keter.description == "Beat the game on Keter difficulty.", "description is AchvDesc");
}
