// Machine-translated from Achievements.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

#include <algorithm>
#include <iterator>

// achievement menu & messages by InnocentSam

void GiveAchievement(Achv achv, int showMessage) {
	int achvname = int(achv);
	if (Achievements(achvname) != 1) {
		Achievements(achvname) = 1;
		if (AchvMSGenabled & showMessage) {
			int loc2 = GetINISectionLocation("Data\\achievementstrings.ini", "s" + bbStr(achvname));
			std::string AchievementName = GetINIString2("Data\\achievementstrings.ini", loc2, "string1");
			// Msg = "Achievement Unlocked - "+AchievementName
			// MsgTimer=70*7
			CreateAchievementMsg(achvname, AchievementName);
		}
	}
}

void GiveAchievement(std::string_view key, int showMessage) {
	Game &g = game();
	const AchievementDef *def = g.reg.achievements.find(key);
	if (def == nullptr) {
		DebugLog("GiveAchievement: there is no achievement " + std::string(key));
	} else if (def->index < kBaseAchievementCount) {
		GiveAchievement(Achv(def->index), showMessage);
	} else if (g.mods.achievements.insert(def->key).second && (AchvMSGenabled & showMessage)) {
		CreateAchievementMsg(def->index, def->title);
	}
}

void AchievementTooltip(int achvno) {
	const AchievementDef &def = baseAchievement(achvno);
	float scale = float(GraphicHeight) / 768.0f;

	AASetFont(Font3);
	int width = AAStringWidth(def.title);
	AASetFont(Font1);
	if (AAStringWidth(def.description) > width) {
		width = AAStringWidth(def.description);
	}
	width = bbInt(float(width) + 20.0f * MenuScale);

	int height = bbInt(38.0f * scale);

	Color(25, 25, 25);
	Rect(bbInt(float(ScaledMouseX()) + 20.0f * MenuScale), bbInt(float(ScaledMouseY()) + 20.0f * MenuScale), width, height, 1);
	Color(150, 150, 150);
	Rect(bbInt(float(ScaledMouseX()) + 20.0f * MenuScale), bbInt(float(ScaledMouseY()) + 20.0f * MenuScale), width, height, 0);
	AASetFont(Font3);
	AAText(bbInt(float(ScaledMouseX()) + 20.0f * MenuScale + float(width >> 1)), bbInt(float(ScaledMouseY()) + 35.0f * MenuScale), def.title, 1, 1);
	AASetFont(Font1);
	AAText(bbInt(float(ScaledMouseX()) + 20.0f * MenuScale + float(width >> 1)), bbInt(float(ScaledMouseY()) + 55.0f * MenuScale), def.description, 1, 1);
}

void DrawAchvIMG(int x, int y, int achvno) {
	int row = 0;
	float scale = float(GraphicHeight) / 768.0f;
	int SeparationConst2 = bbInt(76.0f * scale);
	//	If achvno >= 0 And achvno < 4 Then
	//		row = achvno
	//	ElseIf achvno >= 3 And achvno <= 6 Then
	//		row = achvno-3
	//	ElseIf achvno >= 7 And achvno <= 10 Then
	//		row = achvno-7
	//	ElseIf achvno >= 11 And achvno <= 14 Then
	//		row = achvno-11
	//	ElseIf achvno >= 15 And achvno <= 18 Then
	//		row = achvno-15
	//	ElseIf achvno >= 19 And achvno <= 22 Then
	//		row = achvno-19
	//	ElseIf achvno >= 24 And achvno <= 26 Then
	//		row = achvno-24
	//	EndIf
	row = achvno % 4;
	Color(0, 0, 0);
	Rect(x + row * SeparationConst2, y, bbInt(64.0f * scale), bbInt(64.0f * scale), 1);
	if (Achievements(achvno) == 1) {
		DrawImage(AchvIMG(achvno), x + row * SeparationConst2, y);
	} else {
		DrawImage(AchvLocked, x + row * SeparationConst2, y);
	}
	Color(50, 50, 50);

	Rect(x + row * SeparationConst2, y, bbInt(64.0f * scale), bbInt(64.0f * scale), 0);
}

bbRef<AchievementMsg> CreateAchievementMsg(int id, std::string txt) {
	bbRef<AchievementMsg> amsg = bbNew<AchievementMsg>();

	amsg->achvID = id;
	amsg->txt = txt;
	amsg->msgx = 0.0f;
	amsg->msgtime = FPSfactor2;
	amsg->msgID = CurrAchvMSGID;
	CurrAchvMSGID++;

	return amsg;
}

void UpdateAchievementMsg() {
	bbRef<AchievementMsg> amsg, amsg2;
	float scale = float(GraphicHeight) / 768.0f;
	int width = bbInt(264.0f * scale);
	int height = bbInt(84.0f * scale);
	int x = 0, y = 0;

	for (amsg = bbFirst<AchievementMsg>(); amsg != nullptr; amsg = bbAfter(amsg)) {
		if (bbNe(amsg->msgtime, 0.0f)) {
			x = bbInt(float(GraphicWidth) + amsg->msgx);
			y = GraphicHeight - height;
			for (amsg2 = bbFirst<AchievementMsg>(); amsg2 != nullptr; amsg2 = bbAfter(amsg2)) {
				if (amsg2 != amsg) {
					if (amsg2->msgID > amsg->msgID) {
						y -= height;
					}
				}
			}
			DrawFrame(x, y, width, height);
			Color(0, 0, 0);
			Rect(bbInt(float(x) + 10.0f * scale), bbInt(float(y) + 10.0f * scale), bbInt(64.0f * scale), bbInt(64.0f * scale), 1);
			DrawImage(AchvIMG(amsg->achvID), bbInt(float(x) + 10.0f * scale), bbInt(float(y) + 10.0f * scale));
			Color(50, 50, 50);
			Rect(bbInt(float(x) + 10.0f * scale), bbInt(float(y) + 10.0f * scale), bbInt(64.0f * scale), bbInt(64.0f * scale), 0);
			Color(255, 255, 255);
			AASetFont(Font1);
			RowText("Achievement Unlocked - " + amsg->txt, bbInt(float(x) + 84.0f * scale), bbInt(float(y) + 10.0f * scale), bbInt(float(width) - 94.0f * scale), bbInt(float(y) - 20.0f * scale));
			if (amsg->msgtime > 0.0f && amsg->msgtime < 490.0f) {
				amsg->msgtime += FPSfactor2;
				if (amsg->msgx > double(-width)) {
					amsg->msgx = Max(amsg->msgx - 4.0f * FPSfactor2, float(-width));
				}
			} else if (amsg->msgtime >= 490.0f) {
				amsg->msgtime = -1.0f;
			} else if (bbEq(amsg->msgtime, -1.0f)) {
				if (amsg->msgx < 0.0f) {
					amsg->msgx = Min(amsg->msgx + 4.0f * FPSfactor2, 0.0f);
				} else {
					amsg->msgtime = 0.0f;
				}
			}
		} else {
			bbDelete(amsg);
		}
	}
}

const AchievementDef &baseAchievement(int index) {
	// The base achievements are registered first, in index order.
	return game().reg.achievements.begin()[index];
}

AchievementDef readAchievementDef(int index) {
	AchievementDef def{.key = "s" + bbStr(index), .index = index};
	int loc2 = GetINISectionLocation("Data\\achievementstrings.ini", def.key);
	def.title = GetINIString2("Data\\achievementstrings.ini", loc2, "string1");
	def.description = GetINIString2("Data\\achievementstrings.ini", loc2, "AchvDesc");

	def.image = GetINIString2("Data\\achievementstrings.ini", loc2, "image");
	return def;
}

// Registers the mod achievements after the base ones, with the indexes from kBaseAchievementCount on, which are their
// slots in AchvIMG. One whose image does not load is skipped, with a log line in the console.
static void registerModAchievements(std::vector<AchievementDef> &defs) {
	int index = kBaseAchievementCount;
	for (AchievementDef &def : defs) {
		const std::string file = "GFX\\menu\\achievements\\" + def.image + ".jpg";
		int img = LoadImage(file);
		if (img == 0) {
			const std::string line = "achievementstrings.ini [" + def.key + "] is skipped: cannot load the image " + file;
			DebugLog(line);
			CreateConsoleMsg(line, 255, 150, 0);
			continue;
		}
		AchvIMG(index) = ResizeImage2(img, bbInt(float(ImageWidth(img) * GraphicHeight) / 768.0f), bbInt(float(ImageHeight(img) * GraphicHeight) / 768.0f));
		def.index = index++;
		(void)game().reg.achievements.add(def.key, def); // the keys of mods cannot be "s<index>"
	}
}

// Top-level statements of Achievements.bb, in program order.
void bbInclude_Achievements() {
	// main-program variables declared by use or inside a block
	int i = 0;
	std::vector<AchievementDef> modDefs = modAchievements(game().mods); // none without mods

	Achievements.dim(kBaseAchievementCount);
	AchvMSGenabled = GetINIInt("options.ini", "options", "achievement popup enabled");
	AchvIMG.dim(kBaseAchievementCount + int(modDefs.size())); // the images of mod achievements follow the base ones
	for (i = 0; i <= kBaseAchievementCount - 1; i++) {
		AchievementDef def = readAchievementDef(i);

		AchvIMG(i) = LoadImage_Strict("GFX\\menu\\achievements\\" + def.image + ".jpg");
		AchvIMG(i) = ResizeImage2(AchvIMG(i), bbInt(float(ImageWidth(AchvIMG(i)) * GraphicHeight) / 768.0f), bbInt(float(ImageHeight(AchvIMG(i)) * GraphicHeight) / 768.0f));
		if (game().reg.achievements.add(def.key, def) == nullptr) RuntimeError("Duplicate achievement " + def.key);
	}
	AchvLocked = LoadImage_Strict("GFX\\menu\\achievements\\achvlocked.jpg");
	AchvLocked = ResizeImage2(AchvLocked, bbInt(float(ImageWidth(AchvLocked) * GraphicHeight) / 768.0f), bbInt(float(ImageHeight(AchvLocked) * GraphicHeight) / 768.0f));
	CurrAchvMSGID = 0;
	registerModAchievements(modDefs);
}

void drawModAchievementPages(int x, int y, int achvXImg, int separation, float scale) {
	const Game &g = game();
	const int count = int(std::distance(g.reg.achievements.begin(), g.reg.achievements.end())) - kBaseAchievementCount;
	if (count <= 0) return;
	const int basePages = (kBaseAchievementCount + 11) / 12, lastPage = basePages + (count + 11) / 12;
	if (AchievementsMenu >= basePages && AchievementsMenu < lastPage) { // the base pages before the last have their own
		if (DrawButton(bbInt(float(x) + 341.0f * MenuScale), bbInt(float(y) + 344.0f * MenuScale), bbInt(50.0f * MenuScale),
		        bbInt(60.0f * MenuScale), ">"))
			AchievementsMenu++;
	}
	if (AchievementsMenu <= basePages) return;
	const int first = kBaseAchievementCount + (AchievementsMenu - basePages - 1) * 12, size = bbInt(64.0f * scale);
	const int shown = std::min(12, kBaseAchievementCount + count - first);
	const auto at = [&](int i) { return std::pair(achvXImg + i % 4 * separation, bbInt(float(y) + float((i >> 2) * 120) * MenuScale)); };
	for (int i = 0; i < shown; i++) { // as DrawAchvIMG draws a base one
		const AchievementDef &def = g.reg.achievements.begin()[first + i];
		const auto [ix, iy] = at(i);
		Color(0, 0, 0);
		Rect(ix, iy, size, size, 1);
		DrawImage(g.mods.achievements.contains(def.key) ? AchvIMG(def.index) : AchvLocked, ix, iy);
		Color(50, 50, 50);
		Rect(ix, iy, size, size, 0);
	}
	for (int i = 0; i < shown; i++) {
		const auto [ix, iy] = at(i);
		if (MouseOn(ix, iy, size, size)) {
			AchievementTooltip(first + i);
			break;
		}
	}
}
