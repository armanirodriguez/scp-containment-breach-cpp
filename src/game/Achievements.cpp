// Machine-translated from Achievements.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

// achievement menu & messages by InnocentSam

bbArray<int> Achievements;

int UsedConsole;

int AchievementsMenu;
int AchvMSGenabled;
bbArray<std::string> AchievementStrings;
bbArray<std::string> AchievementDescs;
bbArray<int> AchvIMG;

int AchvLocked;

void GiveAchievement(int achvname, int showMessage) {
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

void AchievementTooltip(int achvno) {
	float scale = float(GraphicHeight) / 768.0f;

	AASetFont(Font3);
	int width = AAStringWidth(AchievementStrings(achvno));
	AASetFont(Font1);
	if (AAStringWidth(AchievementDescs(achvno)) > width) {
		width = AAStringWidth(AchievementDescs(achvno));
	}
	width = bbInt(float(width) + 20.0f * MenuScale);

	int height = bbInt(38.0f * scale);

	Color(25, 25, 25);
	Rect(bbInt(float(ScaledMouseX()) + 20.0f * MenuScale), bbInt(float(ScaledMouseY()) + 20.0f * MenuScale), width, height, 1);
	Color(150, 150, 150);
	Rect(bbInt(float(ScaledMouseX()) + 20.0f * MenuScale), bbInt(float(ScaledMouseY()) + 20.0f * MenuScale), width, height, 0);
	AASetFont(Font3);
	AAText(bbInt(float(ScaledMouseX()) + 20.0f * MenuScale + float(width >> 1)), bbInt(float(ScaledMouseY()) + 35.0f * MenuScale), AchievementStrings(achvno), 1, 1);
	AASetFont(Font1);
	AAText(bbInt(float(ScaledMouseX()) + 20.0f * MenuScale + float(width >> 1)), bbInt(float(ScaledMouseY()) + 55.0f * MenuScale), AchievementDescs(achvno), 1, 1);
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

int CurrAchvMSGID;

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

// ~IDEal Editor Parameters:
// ~F#31#48
// ~C#Blitz3D

// main-program variables declared by use or inside a block
static int loc2;
static std::string image;

// Top-level statements of Achievements.bb, in program order.
void bbInclude_Achievements() {
	Achievements.dim(MAXACHIEVEMENTS);
	AchvMSGenabled = GetINIInt("options.ini", "options", "achievement popup enabled");
	AchievementStrings.dim(MAXACHIEVEMENTS);
	AchievementDescs.dim(MAXACHIEVEMENTS);
	AchvIMG.dim(MAXACHIEVEMENTS);
	for (i = 0; i <= MAXACHIEVEMENTS - 1; i++) {
		loc2 = GetINISectionLocation("Data\\achievementstrings.ini", "s" + bbStr(i));
		AchievementStrings(i) = GetINIString2("Data\\achievementstrings.ini", loc2, "string1");
		AchievementDescs(i) = GetINIString2("Data\\achievementstrings.ini", loc2, "AchvDesc");

		image = GetINIString2("Data\\achievementstrings.ini", loc2, "image");

		AchvIMG(i) = LoadImage_Strict("GFX\\menu\\achievements\\" + image + ".jpg");
		AchvIMG(i) = ResizeImage2(AchvIMG(i), bbInt(float(ImageWidth(AchvIMG(i)) * GraphicHeight) / 768.0f), bbInt(float(ImageHeight(AchvIMG(i)) * GraphicHeight) / 768.0f));
	}
	AchvLocked = LoadImage_Strict("GFX\\menu\\achievements\\achvlocked.jpg");
	AchvLocked = ResizeImage2(AchvLocked, bbInt(float(ImageWidth(AchvLocked) * GraphicHeight) / 768.0f), bbInt(float(ImageHeight(AchvLocked) * GraphicHeight) / 768.0f));
	CurrAchvMSGID = 0;
}
