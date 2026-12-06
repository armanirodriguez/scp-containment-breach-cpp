#include "game.h"

void DrawEnding() {
	int i = 0;

	ShowPointer();

	FPSfactor = 0.0f;
	// EndingTimer=EndingTimer-FPSfactor2
	if (EndingTimer > -2000.0f) {
		EndingTimer = Max(EndingTimer - FPSfactor2, -1111.0f);
	} else {
		EndingTimer -= FPSfactor2;
	}

	GiveAchievement(Achv::Scp055);
	if (!UsedConsole) GiveAchievement(Achv::Console);
	if (SelectedDifficulty->name == "Keter") GiveAchievement(Achv::Keter);
	int x = 0, y = 0, width = 0, height = 0, temp = 0;
	bbRef<ItemTemplate> itt;
	bbRef<Room> r;

	if (std::string sel = Lower(SelectedEnding); sel == "b2" || sel == "a1") {
		ClsColor(bbInt(Max(255.0f + EndingTimer * 2.8f, 0.0f)), bbInt(Max(255.0f + EndingTimer * 2.8f, 0.0f)), bbInt(Max(255.0f + EndingTimer * 2.8f, 0.0f)));
	} else {
		ClsColor(0, 0, 0);
	}

	ShouldPlay = 66;

	Cls();

	if (EndingTimer < -200.0f) {
		if (BreathCHN != 0) {
			if (ChannelPlaying(BreathCHN)) {
				StopChannel(BreathCHN);
				Stamina = 100.0f;
			}
		}

		// If EndingTimer <-400 Then
		//	ShouldPlay = 13
		// EndIf

		if (EndingScreen == 0) {
			EndingScreen = LoadImage_Strict("GFX\\endingscreen.pt");

			ShouldPlay = 23;
			CurrMusicVolume = MusicVolume;

			CurrMusicVolume = MusicVolume;
			StopStream_Strict(MusicCHN);
			MusicCHN = StreamSound_Strict("SFX\\Music\\" + Music(23) + ".ogg", CurrMusicVolume, 0);
			NowPlaying = ShouldPlay;

			PlaySound_Strict(LightSFX);
		}

		if (EndingTimer > -700.0f) {
			// -200 -> -700
			// Max(50 - (Abs(KillTimer)-200),0)    =    0->50
			if (double(Rand(1, 150)) < Min(bbAbs(EndingTimer) - 200.0f, 155.0f)) {
				DrawImage(EndingScreen, (GraphicWidth >> 1) - 400, (GraphicHeight >> 1) - 400);
			} else {
				Color(0, 0, 0);
				Rect(100, 100, GraphicWidth - 200, GraphicHeight - 200);
				Color(255, 255, 255);
			}

			if (EndingTimer + FPSfactor2 > -450.0f && EndingTimer <= -450.0f) {
				if (std::string sel2 = Lower(SelectedEnding); sel2 == "a1" || sel2 == "a2") {
					PlaySound_Strict(LoadTempSound("SFX\\Ending\\GateA\\Ending" + SelectedEnding + ".ogg"));
				} else if (sel2 == "b1" || sel2 == "b2" || sel2 == "b3") {
					PlaySound_Strict(LoadTempSound("SFX\\Ending\\GateB\\Ending" + SelectedEnding + ".ogg"));
				}
			}

		} else {
			DrawImage(EndingScreen, (GraphicWidth >> 1) - 400, (GraphicHeight >> 1) - 400);

			if (EndingTimer < -1000.0f && EndingTimer > -2000.0f) {
				width = ImageWidth(PauseMenuIMG);
				height = ImageHeight(PauseMenuIMG);
				x = (GraphicWidth >> 1) - (width >> 1);
				y = (GraphicHeight >> 1) - (height >> 1);

				DrawImage(PauseMenuIMG, x, y);

				Color(255, 255, 255);
				AASetFont(Font2);
				AAText(bbInt(float(x + (width >> 1)) + 40.0f * MenuScale), bbInt(float(y) + 20.0f * MenuScale), "THE END", 1);
				AASetFont(Font1);

				if (AchievementsMenu == 0) {
					x = bbInt(float(x) + 132.0f * MenuScale);
					y = bbInt(float(y) + 122.0f * MenuScale);

					int roomamount = 0, roomsfound = 0;
					for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
						roomamount++;
						roomsfound += r->found;
					}

					int docamount = 0, docsfound = 0;
					for (itt = bbFirst<ItemTemplate>(); itt != nullptr; itt = bbAfter(itt)) {
						if (itt->tempname == "paper") {
							docamount++;
							docsfound += itt->found;
						}
					}

					int scpsEncountered = 1; // SCP-173
					for (i = int(Achv::Scp008); i <= int(Achv::Scp1123); i++) {
						scpsEncountered += Achievements(i);
					}
					scpsEncountered += Achievements(int(Achv::Scp1162)) + Achievements(int(Achv::Scp1499));

					int achievementsUnlocked = 0;
					for (i = 0; i <= kBaseAchievementCount - 1; i++) {
						achievementsUnlocked += Achievements(i);
					}

					AAText(x, y, "SCPs encountered: " + bbStr(scpsEncountered));
					AAText(x, bbInt(float(y) + 20.0f * MenuScale), "Achievements unlocked: " + bbStr(achievementsUnlocked) + "/" + bbStr(kBaseAchievementCount));
					AAText(x, bbInt(float(y) + 40.0f * MenuScale), "Rooms found: " + bbStr(roomsfound) + "/" + bbStr(roomamount));
					AAText(x, bbInt(float(y) + 60.0f * MenuScale), "Documents discovered: " + bbStr(docsfound) + "/" + bbStr(docamount));
					AAText(x, bbInt(float(y) + 80.0f * MenuScale), "Items refined in SCP-914: " + bbStr(RefinedItems));

					x = (GraphicWidth >> 1) - (width >> 1);
					y = (GraphicHeight >> 1) - (height >> 1);
					x += width >> 1;
					y = bbInt(float(y + height) - 100.0f * MenuScale);

					if (DrawButton(bbInt(float(x) - 145.0f * MenuScale), bbInt(float(y) - 200.0f * MenuScale), bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "ACHIEVEMENTS", 1)) {
						AchievementsMenu = 1;
					}

					//					If DrawButton(x-145*MenuScale,y-100*MenuScale,390*MenuScale,60*MenuScale,"MAIN MENU", True) Then
					//						NullGame()
					//						StopStream_Strict(MusicCHN)
					//						;Music(21) = LoadSound_Strict("SFX\Ending\MenuBreath.ogg")
					//						ShouldPlay = 21
					//						MenuOpen = False
					//						MainMenuOpen = True
					//						MainMenuTab = 0
					//						CurrSave = ""
					//						FlushKeys()
					//					EndIf

					if (DrawButton(bbInt(float(x) - 145.0f * MenuScale), bbInt(float(y) - 100.0f * MenuScale), bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "MAIN MENU", 1)) {
						ShouldPlay = 24;
						NowPlaying = ShouldPlay;
						for (i = 0; i <= 9; i++) {
							if (TempSounds[i] != 0) {
								FreeSound_Strict(TempSounds[i]);
								TempSounds[i] = 0;
							}
						}
						StopStream_Strict(MusicCHN);
						MusicCHN = StreamSound_Strict("SFX\\Music\\" + Music(NowPlaying) + ".ogg", 0.0f, Mode);
						SetStreamVolume_Strict(MusicCHN, 1.0f * MusicVolume);
						FlushKeys();
						EndingTimer = -2000.0f;
						InitCredits();
					}
				} else {
					ShouldPlay = 23;
					DrawMenu();
				}
				// Credits
			} else if (EndingTimer <= -2000.0f) {
				ShouldPlay = 24;
				DrawCredits();
			}
		}
	}

	if (Fullscreen) DrawImage(CursorIMG, ScaledMouseX(), ScaledMouseY());

	AASetFont(Font1);
}

void InitCredits() {
	bbRef<CreditsLine> cl;
	int file = OpenFile("Credits.txt");
	std::string l;

	CreditsFont = LoadFont_Strict("GFX\\font\\cour\\Courier New.ttf", bbInt(21.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);
	CreditsFont2 = LoadFont_Strict("GFX\\font\\courbd\\Courier New.ttf", bbInt(35.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);

	if (CreditsScreen == 0) {
		CreditsScreen = LoadImage_Strict("GFX\\creditsscreen.pt");
	}

	do {
		l = ReadLine(file);
		cl = bbNew<CreditsLine>();
		cl->txt = l;
	} while (!Eof(file));

	bbDelete(bbFirst<CreditsLine>());
	CreditsTimer = 0.0f;
}

void DrawCredits() {
	float credits_Y = (EndingTimer + 2000.0f) / 2.0f + float(GraphicHeight + 10);
	bbRef<CreditsLine> cl;
	int id = 0;
	int endlinesamount = 0;
	bbRef<CreditsLine> LastCreditLine;

	Cls();

	if (Rand(1, 300) > 1) {
		DrawImage(CreditsScreen, (GraphicWidth >> 1) - 400, (GraphicHeight >> 1) - 400);
	}

	id = 0;
	endlinesamount = 0;
	LastCreditLine = nullptr;
	Color(255, 255, 255);
	for (cl = bbFirst<CreditsLine>(); cl != nullptr; cl = bbAfter(cl)) {
		cl->id = id;
		if (Left(cl->txt, 1) == "*") {
			SetFont(CreditsFont2);
			if (cl->stay == 0) {
				Text(GraphicWidth >> 1, bbInt(credits_Y + float(24 * cl->id) * MenuScale), Right(cl->txt, Len(cl->txt) - 1), 1);
			}
		} else if (Left(cl->txt, 1) == "/") {
			LastCreditLine = bbBefore(cl);
		} else {
			SetFont(CreditsFont);
			if (cl->stay == 0) {
				Text(GraphicWidth >> 1, bbInt(credits_Y + float(24 * cl->id) * MenuScale), cl->txt, 1);
			}
		}
		if (LastCreditLine != nullptr) {
			if (cl->id > LastCreditLine->id) {
				cl->stay = 1;
			}
		}
		if (cl->stay) {
			endlinesamount++;
		}
		id++;
	}
	if (credits_Y + float(24 * LastCreditLine->id) * MenuScale < double(-StringHeight(LastCreditLine->txt))) {
		CreditsTimer += 0.5f * FPSfactor2;
		if (CreditsTimer >= 0.0f && CreditsTimer < 255.0f) {
			Color(bbInt(Max(Min(CreditsTimer, 255.0f), 0.0f)), bbInt(Max(Min(CreditsTimer, 255.0f), 0.0f)), bbInt(Max(Min(CreditsTimer, 255.0f), 0.0f)));
		} else if (CreditsTimer >= 255.0f) {
			Color(255, 255, 255);
			if (CreditsTimer > 500.0f) {
				CreditsTimer = -255.0f;
			}
		} else {
			Color(bbInt(Max(Min(-CreditsTimer, 255.0f), 0.0f)), bbInt(Max(Min(-CreditsTimer, 255.0f), 0.0f)), bbInt(Max(Min(-CreditsTimer, 255.0f), 0.0f)));
			if (CreditsTimer >= -1.0f) {
				CreditsTimer = -1.0f;
			}
		}
		DebugLog(bbStr(CreditsTimer));
	}
	if (bbNe(CreditsTimer, 0.0f)) {
		for (cl = bbFirst<CreditsLine>(); cl != nullptr; cl = bbAfter(cl)) {
			if (cl->stay) {
				SetFont(CreditsFont);
				if (Left(cl->txt, 1) == "/") {
					Text(GraphicWidth >> 1, bbInt(float((GraphicHeight >> 1) + (endlinesamount >> 1)) + float(24 * cl->id) * MenuScale), Right(cl->txt, Len(cl->txt) - 1), 1);
				} else {
					Text(GraphicWidth >> 1, bbInt(float(GraphicHeight >> 1) + float(24 * (cl->id - LastCreditLine->id)) * MenuScale - float((endlinesamount >> 1) * 24) * MenuScale), cl->txt, 1);
				}
			}
		}
	}

	if (GetKey()) CreditsTimer = -1.0f;

	if (bbEq(CreditsTimer, -1.0f)) {
		FreeFont(CreditsFont);
		FreeFont(CreditsFont2);
		FreeImage(CreditsScreen);
		CreditsScreen = 0;
		FreeImage(EndingScreen);
		EndingScreen = 0;
		bbDeleteEach<CreditsLine>();
		NullGame(0);
		StopStream_Strict(MusicCHN);
		ShouldPlay = 21;
		MenuOpen = 0;
		MainMenuOpen = 1;
		MainMenuTab = 0;
		CurrSave = "";
		FlushKeys();
	}
}
