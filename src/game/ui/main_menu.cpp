// Machine-translated from Menu.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

int MenuBack;
int MenuText;
int Menu173;

std::string RandomSeed;

bbArray<int> MenuBlinkTimer;
bbArray<int> MenuBlinkDuration;
// Countdown to the next grey menu string. MenuBlinkTimer(1) did this as an int, and the rounded
// MenuBlinkTimer(1) - FPSfactor never moved above 140 FPS (FPSfactor below 0.5), so the strings never showed.
float MenuStrTimer;

std::string MenuStr;
int MenuStrX, MenuStrY;

int MainMenuTab;

int IntroEnabled;

std::string SavePath;
std::string SaveMSG;

// nykyisen tallennuksen nimi ja samalla missa kansiossa tallennustiedosto sijaitsee saves-kansiossa
std::string CurrSave;

int SaveGameAmount;
bbArray<std::string> SaveGames;
bbArray<std::string> SaveGameTime;
bbArray<std::string> SaveGameDate;
bbArray<std::string> SaveGameVersion;

int SavedMapsAmount;
bbArray<std::string> SavedMaps;
bbArray<std::string> SavedMapsAuthor;

std::string SelectedMap;

int CurrLoadGamePage;

void UpdateMainMenu() {
	int i = 0, n = 0, Dir = 0, test = 0, key = 0;
	std::string txt, file;
	float tx = 0.0f, ty = 0.0f, tw = 0.0f, th = 0.0f;
	bbRef<Sound> snd;
	bbRef<AAFont> font;
	int x = 0, y = 0, width = 0, height = 0, temp = 0;

	Color(0, 0, 0);
	Rect(0, 0, GraphicWidth, GraphicHeight, 1);

	ShowPointer();

	DrawImage(MenuBack, 0, 0);

	if (MilliSecs2() % MenuBlinkTimer(0) >= Rand(MenuBlinkDuration(0))) {
		DrawImage(Menu173, GraphicWidth - ImageWidth(Menu173), GraphicHeight - ImageHeight(Menu173));
	}

	if (Rand(300) == 1) {
		MenuBlinkTimer(0) = Rand(4000, 8000);
		MenuBlinkDuration(0) = Rand(200, 500);
	}

	AASetFont(Font1);

	MenuStrTimer -= FPSfactor;
	if (MenuStrTimer < float(MenuBlinkDuration(1))) {
		Color(50, 50, 50);
		int tmp = Rand(-5, 5);
		AAText(MenuStrX + Rand(-5, 5), MenuStrY + tmp, MenuStr, 1);
		if (MenuStrTimer < 0.0f) {
			MenuStrTimer = float(Rand(700, 800));
			MenuBlinkDuration(1) = Rand(10, 35);
			MenuStrX = bbInt(float(Rand(700, 1000)) * MenuScale);
			MenuStrY = bbInt(float(Rand(100, 600)) * MenuScale);

			switch (Rand(0, 22)) {
				case 0:
				case 2:
				case 3: {
					MenuStr = "DON'T BLINK";
					break;
				}
				case 4:
				case 5: {
					MenuStr = "Secure. Contain. Protect.";
					break;
				}
				case 6:
				case 7:
				case 8: {
					MenuStr = "You want happy endings? Fuck you.";
					break;
				}
				case 9:
				case 10:
				case 11: {
					MenuStr = "Sometimes we would have had time to scream.";
					break;
				}
				case 12:
				case 19: {
					MenuStr = "NIL";
					break;
				}
				case 13: {
					MenuStr = "NO";
					break;
				}
				case 14: {
					MenuStr = "black white black white black white gray";
					break;
				}
				case 15: {
					MenuStr = "Stone does not care";
					break;
				}
				case 16: {
					MenuStr = "9341";
					break;
				}
				case 17: {
					MenuStr = "It controls the doors";
					break;
				}
				case 18: {
					MenuStr = "e8m106]af173o+079m895w914";
					break;
				}
				case 20: {
					MenuStr = "It has taken over everything";
					break;
				}
				case 21: {
					MenuStr = "The spiral is growing";
					break;
				}
				case 22: {
					MenuStr = Chr(34) + "Some kind of gestalt effect due to massive reality damage." + Chr(34);
					break;
				}
			}
		}
	}

	AASetFont(Font2);

	DrawImage(MenuText, (GraphicWidth >> 1) - (ImageWidth(MenuText) >> 1), bbInt(float(GraphicHeight) - 20.0f * MenuScale - float(ImageHeight(MenuText))));

	if (double(GraphicWidth) > 1240.0f * MenuScale) {
		DrawTiledImageRect(MenuWhite, 0, 5, 512.0f, 7.0f * MenuScale, bbInt(985.0f * MenuScale), bbInt(407.0f * MenuScale), bbInt(float(GraphicWidth) - 1240.0f * MenuScale + 300.0f), bbInt(7.0f * MenuScale));
	}

	if (!MouseDown1) {
		OnSliderID = 0;
	}

	if (MainMenuTab == 0) {
		for (i = 0; i <= 3; i++) {
			temp = 0;
			x = bbInt(159.0f * MenuScale);
			y = bbInt(float(286 + 100 * i) * MenuScale);

			width = bbInt(400.0f * MenuScale);
			height = bbInt(70.0f * MenuScale);

			temp = MouseHit1 & MouseOn(x, y, width, height);

			switch (i) {
				case 0: {
					txt = "NEW GAME";
					RandomSeed = "";
					if (temp) {
						if (Rand(15) == 1) {
							switch (Rand(13)) {
								case 1: {
									RandomSeed = "NIL";
									break;
								}
								case 2: {
									RandomSeed = "NO";
									break;
								}
								case 3: {
									RandomSeed = "d9341";
									break;
								}
								case 4: {
									RandomSeed = "5CP_I73";
									break;
								}
								case 5: {
									RandomSeed = "DONTBLINK";
									break;
								}
								case 6: {
									RandomSeed = "CRUNCH";
									break;
								}
								case 7: {
									RandomSeed = "die";
									break;
								}
								case 8: {
									RandomSeed = "HTAED";
									break;
								}
								case 9: {
									RandomSeed = "rustledjim";
									break;
								}
								case 10: {
									RandomSeed = "larry";
									break;
								}
								case 11: {
									RandomSeed = "JORGE";
									break;
								}
								case 12: {
									RandomSeed = "dirtymetal";
									break;
								}
								case 13: {
									RandomSeed = "whatpumpkin";
									break;
								}
							}
						} else {
							n = Rand(4, 8);
							for (i = 1; i <= n; i++) {
								if (Rand(3) == 1) {
									RandomSeed += bbStr(Rand(0, 9));
								} else {
									RandomSeed += Chr(Rand(97, 122));
								}
							}
						}

						// RandomSeed = MilliSecs()
						MainMenuTab = 1;
					}
					break;
				}
				case 1: {
					txt = "LOAD GAME";
					if (temp) {
						LoadSaveGames();
						MainMenuTab = 2;
					}
					break;
				}
				case 2: {
					txt = "OPTIONS";
					if (temp) MainMenuTab = 3;
					break;
				}
				case 3: {
					txt = "QUIT";
					if (temp) {
						// DeInitExt
						// alDestroy()
						// FMOD_Pause(MusicCHN)
						// FMOD_CloseStream(CurrMusicStream)
						// FMOD_Close()
						// FMOD_StopStream(CurrMusicStream)
						FSOUND_Stream_Stop(CurrMusicStream);
						// FSOUND_Close()
						End();
					}
					break;
				}
			}

			DrawButton(x, y, width, height, txt);

			// rect(x + 4, y + 4, width - 8, height - 8)
			// color 255, 255, 255
			// text(x + width / 2, y + height / 2, Str, True, True)
		}

	} else {
		x = bbInt(159.0f * MenuScale);
		y = bbInt(286.0f * MenuScale);

		width = bbInt(400.0f * MenuScale);
		height = bbInt(70.0f * MenuScale);

		DrawFrame(x, y, width, height);

		if (DrawButton(bbInt(float(x + width) + 20.0f * MenuScale), y, bbInt(580.0f * MenuScale - float(width) - 20.0f * MenuScale), height, "BACK", 0)) {
			switch (MainMenuTab) {
				case 1: {
					PutINIValue(OptionFile, "options", "intro enabled", bbStr(IntroEnabled));
					MainMenuTab = 0;
					break;
				}
				case 2: {
					CurrLoadGamePage = 0;
					MainMenuTab = 0;
					break;
				}
				case 3:
				case 5:
				case 6:
				case 7: { // save the options
					SaveOptionsINI();

					UserTrackCheck = 0;
					UserTrackCheck2 = 0;

					AntiAlias(Opt_AntiAlias);
					MainMenuTab = 0;
					break;
				}
				case 4: { // move back to the "new game" tab
					MainMenuTab = 1;
					CurrLoadGamePage = 0;
					MouseHit1 = 0;
					break;
				}
				default: {
					MainMenuTab = 0;
				}
			}
		}

		switch (MainMenuTab) {
			case 1: { // New game

				x = bbInt(159.0f * MenuScale);
				y = bbInt(286.0f * MenuScale);

				width = bbInt(400.0f * MenuScale);
				height = bbInt(70.0f * MenuScale);

				Color(255, 255, 255);
				AASetFont(Font2);
				AAText(x + (width >> 1), y + (height >> 1), "NEW GAME", 1, 1);

				x = bbInt(160.0f * MenuScale);
				y = bbInt(float(y + height) + 20.0f * MenuScale);
				width = bbInt(580.0f * MenuScale);
				height = bbInt(330.0f * MenuScale);

				DrawFrame(x, y, width, height);

				AASetFont(Font1);

				AAText(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 20.0f * MenuScale), "Name:");
				CurrSave = InputBox(bbInt(float(x) + 150.0f * MenuScale), bbInt(float(y) + 15.0f * MenuScale), bbInt(200.0f * MenuScale), bbInt(30.0f * MenuScale), CurrSave, 1);
				CurrSave = Left(CurrSave, 15);
				CurrSave = Replace(CurrSave, ":", "");
				CurrSave = Replace(CurrSave, ".", "");
				CurrSave = Replace(CurrSave, "/", "");
				CurrSave = Replace(CurrSave, "\\", "");
				CurrSave = Replace(CurrSave, "<", "");
				CurrSave = Replace(CurrSave, ">", "");
				CurrSave = Replace(CurrSave, "|", "");
				CurrSave = Replace(CurrSave, "?", "");
				CurrSave = Replace(CurrSave, Chr(34), "");
				CurrSave = Replace(CurrSave, "*", "");

				Color(255, 255, 255);
				if (SelectedMap == "") {
					AAText(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 60.0f * MenuScale), "Map seed:");
					RandomSeed = Left(InputBox(bbInt(float(x) + 150.0f * MenuScale), bbInt(float(y) + 55.0f * MenuScale), bbInt(200.0f * MenuScale), bbInt(30.0f * MenuScale), RandomSeed, 3), 15);
				} else {
					AAText(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 60.0f * MenuScale), "Selected map:");
					Color(255, 255, 255);
					Rect(bbInt(float(x) + 150.0f * MenuScale), bbInt(float(y) + 55.0f * MenuScale), bbInt(200.0f * MenuScale), bbInt(30.0f * MenuScale));
					Color(0, 0, 0);
					Rect(bbInt(float(x) + 150.0f * MenuScale + 2.0f), bbInt(float(y) + 55.0f * MenuScale + 2.0f), bbInt(200.0f * MenuScale - 4.0f), bbInt(30.0f * MenuScale - 4.0f));

					Color(255, 0, 0);
					if (Len(SelectedMap) > 15) {
						AAText(bbInt(float(x) + 150.0f * MenuScale + 100.0f * MenuScale), bbInt(float(y) + 55.0f * MenuScale + 15.0f * MenuScale), Left(SelectedMap, 14) + "...", 1, 1);
					} else {
						AAText(bbInt(float(x) + 150.0f * MenuScale + 100.0f * MenuScale), bbInt(float(y) + 55.0f * MenuScale + 15.0f * MenuScale), SelectedMap, 1, 1);
					}

					if (DrawButton(bbInt(float(x) + 370.0f * MenuScale), bbInt(float(y) + 55.0f * MenuScale), bbInt(120.0f * MenuScale), bbInt(30.0f * MenuScale), "Deselect", 0)) {
						SelectedMap = "";
					}
				}

				AAText(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 110.0f * MenuScale), "Enable intro sequence:");
				IntroEnabled = DrawTick(bbInt(float(x) + 280.0f * MenuScale), bbInt(float(y) + 110.0f * MenuScale), IntroEnabled);

				// Local modeName$, modeDescription$, selectedDescription$
				AAText(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 150.0f * MenuScale), "Difficulty:");
				for (i = SAFE; i <= CUSTOM; i++) {
					if (DrawTick(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + float(180 + 30 * i) * MenuScale), SelectedDifficulty == difficulties(i))) SelectedDifficulty = difficulties(i);
					Color(difficulties(i)->r, difficulties(i)->g, difficulties(i)->b);
					AAText(bbInt(float(x) + 60.0f * MenuScale), bbInt(float(y) + float(180 + 30 * i) * MenuScale), difficulties(i)->name);
				}

				Color(255, 255, 255);
				DrawFrame(bbInt(float(x) + 150.0f * MenuScale), bbInt(float(y) + 155.0f * MenuScale), bbInt(410.0f * MenuScale), bbInt(150.0f * MenuScale));

				if (SelectedDifficulty->customizable) {
					SelectedDifficulty->permaDeath = DrawTick(bbInt(float(x) + 160.0f * MenuScale), bbInt(float(y) + 165.0f * MenuScale), SelectedDifficulty->permaDeath);
					AAText(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 165.0f * MenuScale), "Permadeath");

					if (DrawTick(bbInt(float(x) + 160.0f * MenuScale), bbInt(float(y) + 195.0f * MenuScale), SelectedDifficulty->saveType == SAVEANYWHERE && !SelectedDifficulty->permaDeath, SelectedDifficulty->permaDeath)) {
						SelectedDifficulty->saveType = SAVEANYWHERE;
					} else {
						SelectedDifficulty->saveType = SAVEONSCREENS;
					}

					AAText(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 195.0f * MenuScale), "Save anywhere");

					SelectedDifficulty->aggressiveNPCs = DrawTick(bbInt(float(x) + 160.0f * MenuScale), bbInt(float(y) + 225.0f * MenuScale), SelectedDifficulty->aggressiveNPCs);
					AAText(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 225.0f * MenuScale), "Aggressive NPCs");

					// Other factor's difficulty
					Color(255, 255, 255);
					DrawImage(ArrowIMG(1), bbInt(float(x) + 155.0f * MenuScale), bbInt(float(y) + 251.0f * MenuScale));
					if (MouseHit1) {
						if (ImageRectOverlap(ArrowIMG(1), bbInt(float(x) + 155.0f * MenuScale), bbInt(float(y) + 251.0f * MenuScale), ScaledMouseX(), ScaledMouseY(), 0, 0)) {
							if (SelectedDifficulty->otherFactors < HARD) {
								SelectedDifficulty->otherFactors++;
							} else {
								SelectedDifficulty->otherFactors = EASY;
							}
							PlaySound_Strict(ButtonSFX);
						}
					}
					Color(255, 255, 255);
					switch (SelectedDifficulty->otherFactors) {
						case EASY: {
							AAText(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 255.0f * MenuScale), "Other difficulty factors: Easy");
							break;
						}
						case NORMAL: {
							AAText(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 255.0f * MenuScale), "Other difficulty factors: Normal");
							break;
						}
						case HARD: {
							AAText(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 255.0f * MenuScale), "Other difficulty factors: Hard");
							break;
						}
					}
				} else {
					RowText(SelectedDifficulty->description, bbInt(float(x) + 160.0f * MenuScale), bbInt(float(y) + 160.0f * MenuScale), bbInt(390.0f * MenuScale), 200);
				}

				if (DrawButton(x, bbInt(float(y + height) + 20.0f * MenuScale), bbInt(160.0f * MenuScale), bbInt(70.0f * MenuScale), "Load map", 0)) {
					MainMenuTab = 4;
					LoadSavedMaps();
				}

				AASetFont(Font2);

				if (DrawButton(bbInt(float(x) + 420.0f * MenuScale), bbInt(float(y + height) + 20.0f * MenuScale), bbInt(160.0f * MenuScale), bbInt(70.0f * MenuScale), "START", 0)) {
					if (CurrSave == "") CurrSave = "untitled";

					if (RandomSeed == "") {
						RandomSeed = bbStr(bbAbs(MilliSecs()));
					}

					SeedRnd(GenerateSeedNumber(RandomSeed));

					int SameFound = 0;

					for (i = 1; i <= SaveGameAmount; i++) {
						if (SaveGames(i - 1) == CurrSave) SameFound++;
					}

					if (SameFound > 0) CurrSave = CurrSave + " (" + bbStr(SameFound + 1) + ")";

					LoadEntities();
					LoadAllSounds();
					InitNewGame();
					MainMenuOpen = 0;
					FlushKeys();
					FlushMouse();

					PutINIValue(OptionFile, "options", "intro enabled", bbStr(IntroEnabled));
				}

				break;
			}
			case 2: { // load game

				y = bbInt(float(y + height) + 20.0f * MenuScale);
				width = bbInt(580.0f * MenuScale);
				// height = 300 * MenuScale
				height = bbInt(510.0f * MenuScale);

				DrawFrame(x, y, width, height);

				x = bbInt(159.0f * MenuScale);
				y = bbInt(286.0f * MenuScale);

				width = bbInt(400.0f * MenuScale);
				height = bbInt(70.0f * MenuScale);

				Color(255, 255, 255);
				AASetFont(Font2);
				AAText(x + (width >> 1), y + (height >> 1), "LOAD GAME", 1, 1);

				x = bbInt(160.0f * MenuScale);
				y = bbInt(float(y + height) + 20.0f * MenuScale);
				width = bbInt(580.0f * MenuScale);
				height = bbInt(296.0f * MenuScale);

				// AASetFont Font1

				AASetFont(Font2);

				if (double(CurrLoadGamePage) < Ceil(float(SaveGameAmount) / 6.0f) - 1.0f && SaveMSG == "") {
					if (DrawButton(bbInt(float(x) + 530.0f * MenuScale), bbInt(float(y) + 510.0f * MenuScale), bbInt(50.0f * MenuScale), bbInt(55.0f * MenuScale), ">")) {
						CurrLoadGamePage++;
					}
				} else {
					DrawFrame(bbInt(float(x) + 530.0f * MenuScale), bbInt(float(y) + 510.0f * MenuScale), bbInt(50.0f * MenuScale), bbInt(55.0f * MenuScale));
					Color(100, 100, 100);
					AAText(bbInt(float(x) + 555.0f * MenuScale), bbInt(float(y) + 537.5f * MenuScale), ">", 1, 1);
				}
				if (CurrLoadGamePage > 0 && SaveMSG == "") {
					if (DrawButton(x, bbInt(float(y) + 510.0f * MenuScale), bbInt(50.0f * MenuScale), bbInt(55.0f * MenuScale), "<")) {
						CurrLoadGamePage--;
					}
				} else {
					DrawFrame(x, bbInt(float(y) + 510.0f * MenuScale), bbInt(50.0f * MenuScale), bbInt(55.0f * MenuScale));
					Color(100, 100, 100);
					AAText(bbInt(float(x) + 25.0f * MenuScale), bbInt(float(y) + 537.5f * MenuScale), "<", 1, 1);
				}

				DrawFrame(bbInt(float(x) + 50.0f * MenuScale), bbInt(float(y) + 510.0f * MenuScale), bbInt(float(width) - 100.0f * MenuScale), bbInt(55.0f * MenuScale));

				AAText(bbInt(float(x) + float(width) / 2.0f), bbInt(float(y) + 536.0f * MenuScale), "Page " + bbStr(bbInt(Max(float(CurrLoadGamePage + 1), 1.0f))) + "/" + bbStr(bbInt(Max(float(bbInt(Ceil(float(SaveGameAmount) / 6.0f))), 1.0f))), 1, 1);

				AASetFont(Font1);

				if (double(CurrLoadGamePage) > Ceil(float(SaveGameAmount) / 6.0f) - 1.0f) {
					CurrLoadGamePage--;
				}

				if (SaveGameAmount == 0) {
					AAText(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 20.0f * MenuScale), "No saved games.");
				} else {
					x = bbInt(float(x) + 20.0f * MenuScale);
					y = bbInt(float(y) + 20.0f * MenuScale);

					for (i = 1 + 6 * CurrLoadGamePage; i <= 6 + 6 * CurrLoadGamePage; i++) {
						if (i <= SaveGameAmount) {
							DrawFrame(x, y, bbInt(540.0f * MenuScale), bbInt(70.0f * MenuScale));

							if (SaveGameVersion(i - 1) != CompatibleNumber && SaveGameVersion(i - 1) != "1.3.10") {
								Color(255, 0, 0);
							} else {
								Color(255, 255, 255);
							}

							AAText(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 10.0f * MenuScale), SaveGames(i - 1));
							AAText(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 28.0f * MenuScale), SaveGameTime(i - 1)); // y + (10+23) * MenuScale
							AAText(bbInt(float(x) + 120.0f * MenuScale), bbInt(float(y) + 28.0f * MenuScale), SaveGameDate(i - 1));
							AAText(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 46.0f * MenuScale), SaveGameVersion(i - 1));

							if (SaveMSG == "") {
								if (SaveGameVersion(i - 1) != CompatibleNumber && SaveGameVersion(i - 1) != "1.3.10") {
									DrawFrame(bbInt(float(x) + 280.0f * MenuScale), bbInt(float(y) + 20.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(30.0f * MenuScale));
									Color(255, 0, 0);
									AAText(bbInt(float(x) + 330.0f * MenuScale), bbInt(float(y) + 34.0f * MenuScale), "Load", 1, 1);
								} else {
									if (DrawButton(bbInt(float(x) + 280.0f * MenuScale), bbInt(float(y) + 20.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(30.0f * MenuScale), "Load", 0)) {
										LoadEntities();
										LoadAllSounds();
										LoadGame(SavePath + SaveGames(i - 1) + "\\");
										CurrSave = SaveGames(i - 1);
										InitLoadGame();
										MainMenuOpen = 0;
									}
								}

								if (DrawButton(bbInt(float(x) + 400.0f * MenuScale), bbInt(float(y) + 20.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(30.0f * MenuScale), "Delete", 0)) {
									SaveMSG = SaveGames(i - 1);
									DebugLog(SaveMSG);
									break;
								}
							} else {
								DrawFrame(bbInt(float(x) + 280.0f * MenuScale), bbInt(float(y) + 20.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(30.0f * MenuScale));
								if (SaveGameVersion(i - 1) != CompatibleNumber && SaveGameVersion(i - 1) != "1.3.10") {
									Color(255, 0, 0);
								} else {
									Color(100, 100, 100);
								}
								AAText(bbInt(float(x) + 330.0f * MenuScale), bbInt(float(y) + 34.0f * MenuScale), "Load", 1, 1);

								DrawFrame(bbInt(float(x) + 400.0f * MenuScale), bbInt(float(y) + 20.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(30.0f * MenuScale));
								Color(100, 100, 100);
								AAText(bbInt(float(x) + 450.0f * MenuScale), bbInt(float(y) + 34.0f * MenuScale), "Delete", 1, 1);
							}

							y = bbInt(float(y) + 80.0f * MenuScale);
						} else {
							break;
						}
					}

					if (SaveMSG != "") {
						x = bbInt(740.0f * MenuScale);
						y = bbInt(376.0f * MenuScale);
						DrawFrame(x, y, bbInt(420.0f * MenuScale), bbInt(200.0f * MenuScale));
						RowText("Are you sure you want to delete this save?", bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 15.0f * MenuScale), bbInt(400.0f * MenuScale), bbInt(200.0f * MenuScale));
						// AAText(x + 20 * MenuScale, y + 15 * MenuScale, "Are you sure you want to delete this save?")
						if (DrawButton(bbInt(float(x) + 50.0f * MenuScale), bbInt(float(y) + 150.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(30.0f * MenuScale), "Yes", 0)) {
							DeleteFile(CurrentDir() + SavePath + SaveMSG + "\\save.txt");
							DeleteDir(CurrentDir() + SavePath + SaveMSG);
							SaveMSG = "";
							LoadSaveGames();
						}
						if (DrawButton(bbInt(float(x) + 250.0f * MenuScale), bbInt(float(y) + 150.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(30.0f * MenuScale), "No", 0)) {
							SaveMSG = "";
						}
					}
				}

				break;
			}
			case 3:
			case 5:
			case 6:
			case 7: { // options

				x = bbInt(159.0f * MenuScale);
				y = bbInt(286.0f * MenuScale);

				width = bbInt(400.0f * MenuScale);
				height = bbInt(70.0f * MenuScale);

				Color(255, 255, 255);
				AASetFont(Font2);
				AAText(x + (width >> 1), y + (height >> 1), "OPTIONS", 1, 1);

				x = bbInt(160.0f * MenuScale);
				y = bbInt(float(y + height) + 20.0f * MenuScale);
				width = bbInt(580.0f * MenuScale);
				height = bbInt(60.0f * MenuScale);
				DrawFrame(x, y, width, height);

				Color(0, 255, 0);
				if (MainMenuTab == 3) {
					Rect(bbInt(float(x) + 15.0f * MenuScale), bbInt(float(y) + 10.0f * MenuScale), bbInt(float(width / 5) + 10.0f * MenuScale), bbInt(float(height >> 1) + 10.0f * MenuScale), 1);
				} else if (MainMenuTab == 5) {
					Rect(bbInt(float(x) + 155.0f * MenuScale), bbInt(float(y) + 10.0f * MenuScale), bbInt(float(width / 5) + 10.0f * MenuScale), bbInt(float(height >> 1) + 10.0f * MenuScale), 1);
				} else if (MainMenuTab == 6) {
					Rect(bbInt(float(x) + 295.0f * MenuScale), bbInt(float(y) + 10.0f * MenuScale), bbInt(float(width / 5) + 10.0f * MenuScale), bbInt(float(height >> 1) + 10.0f * MenuScale), 1);
				} else if (MainMenuTab == 7) {
					Rect(bbInt(float(x) + 435.0f * MenuScale), bbInt(float(y) + 10.0f * MenuScale), bbInt(float(width / 5) + 10.0f * MenuScale), bbInt(float(height >> 1) + 10.0f * MenuScale), 1);
				}

				Color(255, 255, 255);
				if (DrawButton(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 15.0f * MenuScale), width / 5, height >> 1, "GRAPHICS", 0)) MainMenuTab = 3;
				if (DrawButton(bbInt(float(x) + 160.0f * MenuScale), bbInt(float(y) + 15.0f * MenuScale), width / 5, height >> 1, "AUDIO", 0)) MainMenuTab = 5;
				if (DrawButton(bbInt(float(x) + 300.0f * MenuScale), bbInt(float(y) + 15.0f * MenuScale), width / 5, height >> 1, "CONTROLS", 0)) MainMenuTab = 6;
				if (DrawButton(bbInt(float(x) + 440.0f * MenuScale), bbInt(float(y) + 15.0f * MenuScale), width / 5, height >> 1, "ADVANCED", 0)) MainMenuTab = 7;

				AASetFont(Font1);
				y = bbInt(float(y) + 70.0f * MenuScale);

				if (MainMenuTab != 5) {
					UserTrackCheck = 0;
					UserTrackCheck2 = 0;
				}

				tx = float(x + width);
				ty = float(y);
				tw = 400.0f * MenuScale;
				th = 150.0f * MenuScale;

				// DrawOptionsTooltip(tx,ty,tw,th,"")

				if (MainMenuTab == 3) { // Graphics
					// height = 380 * MenuScale
					height = bbInt(330.0f * MenuScale);
					DrawFrame(x, y, width, height);

					y = bbInt(float(y) + 20.0f * MenuScale);

					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Enable bump mapping:");
					BumpEnabled = DrawTick(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), BumpEnabled);
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale)) & int(OnSliderID == 0)) {
						// DrawTooltip("Not available in this version")
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "bump");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "VSync:");
					Vsync = DrawTick(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), Vsync);
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale)) & int(OnSliderID == 0)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "vsync");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Anti-aliasing:");
					Opt_AntiAlias = DrawTick(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), Opt_AntiAlias);
					// AAText(x + 20 * MenuScale, y + 15 * MenuScale, "(fullscreen mode only)")
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale)) & int(OnSliderID == 0)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "antialias");
					}

					y = bbInt(float(y) + 30.0f * MenuScale); // 40

					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Enable room lights:");
					EnableRoomLights = DrawTick(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), EnableRoomLights);
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale)) & int(OnSliderID == 0)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "roomlights");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					// Local prevGamma# = ScreenGamma
					ScreenGamma = SlideBar(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + 6.0f * MenuScale), bbInt(150.0f * MenuScale), ScreenGamma * 50.0f) / 50.0f;
					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Screen gamma");
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + 6.0f * MenuScale), bbInt(150.0f * MenuScale + 14.0f), 20) & int(OnSliderID == 0)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "gamma", ScreenGamma);
					}

					y = bbInt(float(y) + 50.0f * MenuScale);

					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Particle amount:");
					ParticleAmount = Slider3(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + 6.0f * MenuScale), bbInt(150.0f * MenuScale), ParticleAmount, 2, "MINIMAL", "REDUCED", "FULL");
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) - 6.0f * MenuScale), bbInt(150.0f * MenuScale + 14.0f), 20) & int(OnSliderID == 0) || OnSliderID == 2) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "particleamount", float(ParticleAmount));
					}

					y = bbInt(float(y) + 50.0f * MenuScale);

					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Texture LOD Bias:");
					TextureDetails = Slider5(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + 6.0f * MenuScale), bbInt(150.0f * MenuScale), TextureDetails, 3, "0.8", "0.4", "0.0", "-0.4", "-0.8");
					switch (TextureDetails) {
						case 0: {
							TextureFloat = 0.8f;
							break;
						}
						case 1: {
							TextureFloat = 0.4f;
							break;
						}
						case 2: {
							TextureFloat = 0.0f;
							break;
						}
						case 3: {
							TextureFloat = -0.4f;
							break;
						}
						case 4: {
							TextureFloat = -0.8f;
							break;
						}
					}
					TextureLodBias(TextureFloat);
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) - 6.0f * MenuScale), bbInt(150.0f * MenuScale + 14.0f), 20) & int(OnSliderID == 0) || OnSliderID == 3) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th + 100.0f * MenuScale), "texquality");
					}

					y = bbInt(float(y) + 50.0f * MenuScale);

					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Save textures in the VRAM:");
					EnableVRam = DrawTick(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), EnableVRam);
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale)) & int(OnSliderID == 0)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "vram");
					}

				} else if (MainMenuTab == 5) { // Audio
					height = bbInt(220.0f * MenuScale);
					DrawFrame(x, y, width, height);

					y = bbInt(float(y) + 20.0f * MenuScale);

					MusicVolume = SlideBar(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(150.0f * MenuScale), MusicVolume * 100.0f) / 100.0f;
					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Music volume:");
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(150.0f * MenuScale + 14.0f), 20)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "musicvol", MusicVolume);
					}

					y = bbInt(float(y) + 40.0f * MenuScale);

					// SFXVolume = (SlideBar(x + 310*MenuScale, y-4*MenuScale, 150*MenuScale, SFXVolume*100.0)/100.0)
					PrevSFXVolume = SlideBar(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(150.0f * MenuScale), SFXVolume * 100.0f) / 100.0f;
					SFXVolume = PrevSFXVolume;
					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Sound volume:");
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(150.0f * MenuScale + 14.0f), 20)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "soundvol", PrevSFXVolume);
					}
					// If MouseDown1 Then
					//	If MouseX() >= x And MouseX() <= x + width + 14 And MouseY() >= y And MouseY() <= y + 20 Then
					//		PlayTestSound(True)
					//	Else
					//		PlayTestSound(False)
					//	EndIf
					// Else
					//	PlayTestSound(False)
					// EndIf

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Sound auto-release:");
					EnableSFXRelease = DrawTick(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), EnableSFXRelease);
					if (EnableSFXRelease_Prev != EnableSFXRelease) {
						if (EnableSFXRelease) {
							for (snd = bbFirst<Sound>(); snd != nullptr; snd = bbAfter(snd)) {
								for (i = 0; i <= 31; i++) {
									if (snd->channels[i] != 0) {
										if (ChannelPlaying(snd->channels[i])) {
											StopChannel(snd->channels[i]);
										}
									}
								}
								if (snd->internalHandle != 0) {
									FreeSound(snd->internalHandle);
									snd->internalHandle = 0;
								}
								snd->releaseTime = 0;
							}
						} else {
							for (snd = bbFirst<Sound>(); snd != nullptr; snd = bbAfter(snd)) {
								if (snd->internalHandle == 0) snd->internalHandle = LoadSound(snd->name);
							}
						}
						EnableSFXRelease_Prev = EnableSFXRelease;
					}
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th + 220.0f * MenuScale), "sfxautorelease");
					}
					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Enable user tracks:");
					EnableUserTracks = DrawTick(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), EnableUserTracks);
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "usertrack");
					}

					if (EnableUserTracks) {
						y = bbInt(float(y) + 30.0f * MenuScale);
						Color(255, 255, 255);
						AAText(bbInt(float(x) + 20.0f * MenuScale), y, "User track mode:");
						UserTrackMode = DrawTick(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), UserTrackMode);
						if (UserTrackMode) {
							AAText(bbInt(float(x) + 350.0f * MenuScale), bbInt(float(y) + MenuScale), "Repeat");
						} else {
							AAText(bbInt(float(x) + 350.0f * MenuScale), bbInt(float(y) + MenuScale), "Random");
						}
						if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
							DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "usertrackmode");
						}
						if (DrawButton(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 30.0f * MenuScale), bbInt(190.0f * MenuScale), bbInt(25.0f * MenuScale), "Scan for User Tracks", 0)) {
							DebugLog("User Tracks Check Started");

							UserTrackCheck = 0;
							UserTrackCheck2 = 0;

							Dir = ReadDir("SFX\\Radio\\UserTracks\\");
							for (;;) {
								file = NextFile(Dir);
								if (file == "") break;
								if (FileType("SFX\\Radio\\UserTracks\\" + file) == 1) {
									UserTrackCheck++;
									test = LoadSound("SFX\\Radio\\UserTracks\\" + file);
									if (test != 0) {
										UserTrackCheck2++;
									}
									FreeSound(test);
								}
							}
							CloseDir(Dir);

							DebugLog("User Tracks Check Ended");
						}
						if (MouseOn(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 30.0f * MenuScale), bbInt(190.0f * MenuScale), bbInt(25.0f * MenuScale))) {
							DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "usertrackscan");
						}
						if (UserTrackCheck > 0) {
							AAText(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 100.0f * MenuScale), "User tracks found (" + bbStr(UserTrackCheck2) + "/" + bbStr(UserTrackCheck) + " successfully loaded)");
						}
					} else {
						UserTrackCheck = 0;
					}
				} else if (MainMenuTab == 6) { // Controls
					height = bbInt(270.0f * MenuScale);
					DrawFrame(x, y, width, height);

					y = bbInt(float(y) + 20.0f * MenuScale);

					MouseSens = SlideBar(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(150.0f * MenuScale), (MouseSens + 0.5f) * 100.0f) / 100.0f - 0.5f;
					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Mouse sensitivity:");
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(150.0f * MenuScale + 14.0f), 20)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "mousesensitivity", MouseSens);
					}

					y = bbInt(float(y) + 40.0f * MenuScale);

					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Invert mouse Y-axis:");
					InvertMouse = DrawTick(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), InvertMouse);
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "mouseinvert");
					}

					y = bbInt(float(y) + 40.0f * MenuScale);

					MouseSmooth = SlideBar(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(150.0f * MenuScale), MouseSmooth * 50.0f) / 50.0f;
					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Mouse smoothing:");
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(150.0f * MenuScale + 14.0f), 20)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "mousesmoothing", MouseSmooth);
					}

					Color(255, 255, 255);

					y = bbInt(float(y) + 30.0f * MenuScale);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Control configuration:");
					y = bbInt(float(y) + 10.0f * MenuScale);

					AAText(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 20.0f * MenuScale), "Move Forward");
					InputBox(bbInt(float(x) + 160.0f * MenuScale), bbInt(float(y) + 20.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_UP), 255.0f))), 5);
					AAText(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 40.0f * MenuScale), "Strafe Left");
					InputBox(bbInt(float(x) + 160.0f * MenuScale), bbInt(float(y) + 40.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_LEFT), 255.0f))), 3);
					AAText(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 60.0f * MenuScale), "Move Backward");
					InputBox(bbInt(float(x) + 160.0f * MenuScale), bbInt(float(y) + 60.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_DOWN), 255.0f))), 6);
					AAText(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 80.0f * MenuScale), "Strafe Right");
					InputBox(bbInt(float(x) + 160.0f * MenuScale), bbInt(float(y) + 80.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_RIGHT), 255.0f))), 4);
					AAText(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 100.0f * MenuScale), "Quick Save");
					InputBox(bbInt(float(x) + 160.0f * MenuScale), bbInt(float(y) + 100.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_SAVE), 255.0f))), 11);

					AAText(bbInt(float(x) + 280.0f * MenuScale), bbInt(float(y) + 20.0f * MenuScale), "Manual Blink");
					InputBox(bbInt(float(x) + 470.0f * MenuScale), bbInt(float(y) + 20.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_BLINK), 255.0f))), 7);
					AAText(bbInt(float(x) + 280.0f * MenuScale), bbInt(float(y) + 40.0f * MenuScale), "Sprint");
					InputBox(bbInt(float(x) + 470.0f * MenuScale), bbInt(float(y) + 40.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_SPRINT), 255.0f))), 8);
					AAText(bbInt(float(x) + 280.0f * MenuScale), bbInt(float(y) + 60.0f * MenuScale), "Open/Close Inventory");
					InputBox(bbInt(float(x) + 470.0f * MenuScale), bbInt(float(y) + 60.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_INV), 255.0f))), 9);
					AAText(bbInt(float(x) + 280.0f * MenuScale), bbInt(float(y) + 80.0f * MenuScale), "Crouch");
					InputBox(bbInt(float(x) + 470.0f * MenuScale), bbInt(float(y) + 80.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_CROUCH), 255.0f))), 10);
					AAText(bbInt(float(x) + 280.0f * MenuScale), bbInt(float(y) + 100.0f * MenuScale), "Open/Close Console");
					InputBox(bbInt(float(x) + 470.0f * MenuScale), bbInt(float(y) + 100.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_CONSOLE), 255.0f))), 12);

					if (MouseOn(bbInt(float(x) + 20.0f * MenuScale), y, bbInt(float(width) - 40.0f * MenuScale), bbInt(120.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "controls");
					}

					for (i = 0; i <= 227; i++) {
						if (KeyHit(i)) {
							key = i;
							break;
						}
					}
					if (key != 0) {
						switch (SelectedInputBox) {
							case 3: {
								KEY_LEFT = key;
								break;
							}
							case 4: {
								KEY_RIGHT = key;
								break;
							}
							case 5: {
								KEY_UP = key;
								break;
							}
							case 6: {
								KEY_DOWN = key;
								break;
							}
							case 7: {
								KEY_BLINK = key;
								break;
							}
							case 8: {
								KEY_SPRINT = key;
								break;
							}
							case 9: {
								KEY_INV = key;
								break;
							}
							case 10: {
								KEY_CROUCH = key;
								break;
							}
							case 11: {
								KEY_SAVE = key;
								break;
							}
							case 12: {
								KEY_CONSOLE = key;
								break;
							}
						}
						SelectedInputBox = 0;
					}
				} else if (MainMenuTab == 7) { // Advanced
					height = bbInt(320.0f * MenuScale);
					DrawFrame(x, y, width, height);

					y = bbInt(float(y) + 20.0f * MenuScale);

					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Show HUD:");
					HUDenabled = DrawTick(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), HUDenabled);
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "hud");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Enable console:");
					CanOpenConsole = DrawTick(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), CanOpenConsole);
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "consoleenable");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Open console on error:");
					ConsoleOpening = DrawTick(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), ConsoleOpening);
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "consoleerror");
					}

					y = bbInt(float(y) + 50.0f * MenuScale);

					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Achievement popups:");
					AchvMSGenabled = DrawTick(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), AchvMSGenabled);
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "achpopup");
					}

					y = bbInt(float(y) + 50.0f * MenuScale);

					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Show FPS:");
					ShowFPS = DrawTick(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), ShowFPS);
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "showfps");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Framelimit:");
					Color(255, 255, 255);
					if (DrawTick(bbInt(float(x) + 310.0f * MenuScale), y, CurrFrameLimit > 0.0f)) {
						// CurrFrameLimit# = (SlideBar(x + 150*MenuScale, y+30*MenuScale, 100*MenuScale, CurrFrameLimit#*50.0)/50.0)
						// CurrFrameLimit = Max(CurrFrameLimit, 0.1)
						// Framelimit% = CurrFrameLimit#*100.0
						CurrFrameLimit = SlideBar(bbInt(float(x) + 150.0f * MenuScale), bbInt(float(y) + 30.0f * MenuScale), bbInt(100.0f * MenuScale), CurrFrameLimit * 99.0f) / 99.0f;
						CurrFrameLimit = Max(CurrFrameLimit, 0.01f);
						Framelimit = bbInt(19.0f + CurrFrameLimit * 100.0f);
						Color(255, 255, 0);
						AAText(bbInt(float(x) + 25.0f * MenuScale), bbInt(float(y) + 25.0f * MenuScale), bbStr(Framelimit) + " FPS");
					} else {
						CurrFrameLimit = 0.0f;
						Framelimit = 0;
					}
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "framelimit", float(Framelimit));
					}
					if (MouseOn(bbInt(float(x) + 150.0f * MenuScale), bbInt(float(y) + 30.0f * MenuScale), bbInt(100.0f * MenuScale + 14.0f), 20)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "framelimit", float(Framelimit));
					}

					y = bbInt(float(y) + 80.0f * MenuScale);

					Color(255, 255, 255);
					AAText(bbInt(float(x) + 20.0f * MenuScale), y, "Antialiased text:");
					AATextEnable = DrawTick(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), AATextEnable);
					if (AATextEnable_Prev != AATextEnable) {
						for (font = bbFirst<AAFont>(); font != nullptr; font = bbAfter(font)) {
							FreeFont(font->lowResFont);
							if (!AATextEnable) {
								FreeTexture(font->texture);
								FreeImage(font->backup);
							}
							bbDelete(font);
						}
						if (!AATextEnable) {
							FreeEntity(AATextCam);
							// For i%=0 To 149
							//	FreeEntity AATextSprite[i]
							// Next
						}
						InitAAFont();
						Font1 = AALoadFont("GFX\\font\\cour\\Courier New.ttf", bbInt(18.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);
						Font2 = AALoadFont("GFX\\font\\courbd\\Courier New.ttf", bbInt(58.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);
						Font3 = AALoadFont("GFX\\font\\DS-DIGI\\DS-Digital.ttf", bbInt(22.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);
						Font4 = AALoadFont("GFX\\font\\DS-DIGI\\DS-Digital.ttf", bbInt(60.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);
						Font5 = AALoadFont("GFX\\font\\Journal\\Journal.ttf", bbInt(58.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);
						ConsoleFont = AALoadFont("Blitz", bbInt(22.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0, 1);
						// ReloadAAFont()
						AATextEnable_Prev = AATextEnable;
					}
					if (MouseOn(bbInt(float(x) + 310.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "antialiastext");
					}
				}
				break;
			}
			case 4: { // load map
				y = bbInt(float(y + height) + 20.0f * MenuScale);
				width = bbInt(580.0f * MenuScale);
				height = bbInt(510.0f * MenuScale);

				DrawFrame(x, y, width, height);

				x = bbInt(159.0f * MenuScale);
				y = bbInt(286.0f * MenuScale);

				width = bbInt(400.0f * MenuScale);
				height = bbInt(70.0f * MenuScale);

				Color(255, 255, 255);
				AASetFont(Font2);
				AAText(x + (width >> 1), y + (height >> 1), "LOAD MAP", 1, 1);

				x = bbInt(160.0f * MenuScale);
				y = bbInt(float(y + height) + 20.0f * MenuScale);
				width = bbInt(580.0f * MenuScale);
				height = bbInt(350.0f * MenuScale);

				AASetFont(Font2);

				tx = float(x + width);
				ty = float(y);
				tw = 400.0f * MenuScale;
				th = 150.0f * MenuScale;

				if (double(CurrLoadGamePage) < Ceil(float(SavedMapsAmount) / 6.0f) - 1.0f) {
					if (DrawButton(bbInt(float(x) + 530.0f * MenuScale), bbInt(float(y) + 510.0f * MenuScale), bbInt(50.0f * MenuScale), bbInt(55.0f * MenuScale), ">")) {
						CurrLoadGamePage++;
					}
				} else {
					DrawFrame(bbInt(float(x) + 530.0f * MenuScale), bbInt(float(y) + 510.0f * MenuScale), bbInt(50.0f * MenuScale), bbInt(55.0f * MenuScale));
					Color(100, 100, 100);
					AAText(bbInt(float(x) + 555.0f * MenuScale), bbInt(float(y) + 537.5f * MenuScale), ">", 1, 1);
				}
				if (CurrLoadGamePage > 0) {
					if (DrawButton(x, bbInt(float(y) + 510.0f * MenuScale), bbInt(50.0f * MenuScale), bbInt(55.0f * MenuScale), "<")) {
						CurrLoadGamePage--;
					}
				} else {
					DrawFrame(x, bbInt(float(y) + 510.0f * MenuScale), bbInt(50.0f * MenuScale), bbInt(55.0f * MenuScale));
					Color(100, 100, 100);
					AAText(bbInt(float(x) + 25.0f * MenuScale), bbInt(float(y) + 537.5f * MenuScale), "<", 1, 1);
				}

				DrawFrame(bbInt(float(x) + 50.0f * MenuScale), bbInt(float(y) + 510.0f * MenuScale), bbInt(float(width) - 100.0f * MenuScale), bbInt(55.0f * MenuScale));

				AAText(bbInt(float(x) + float(width) / 2.0f), bbInt(float(y) + 536.0f * MenuScale), "Page " + bbStr(bbInt(Max(float(CurrLoadGamePage + 1), 1.0f))) + "/" + bbStr(bbInt(Max(float(bbInt(Ceil(float(SavedMapsAmount) / 6.0f))), 1.0f))), 1, 1);

				AASetFont(Font1);

				if (double(CurrLoadGamePage) > Ceil(float(SavedMapsAmount) / 6.0f) - 1.0f) {
					CurrLoadGamePage--;
				}

				AASetFont(Font1);

				if (SavedMaps(0) == "") {
					AAText(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 20.0f * MenuScale), "No saved maps. Use the Map Creator to create new maps.");
				} else {
					x = bbInt(float(x) + 20.0f * MenuScale);
					y = bbInt(float(y) + 20.0f * MenuScale);
					for (i = 1 + 6 * CurrLoadGamePage; i <= 6 + 6 * CurrLoadGamePage; i++) {
						if (i <= SavedMapsAmount) {
							DrawFrame(x, y, bbInt(540.0f * MenuScale), bbInt(70.0f * MenuScale));

							AAText(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 10.0f * MenuScale), SavedMaps(i - 1));
							AAText(bbInt(float(x) + 20.0f * MenuScale), bbInt(float(y) + 37.0f * MenuScale), SavedMapsAuthor(i - 1));

							if (DrawButton(bbInt(float(x) + 400.0f * MenuScale), bbInt(float(y) + 20.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(30.0f * MenuScale), "Load", 0)) {
								SelectedMap = SavedMaps(i - 1);
								MainMenuTab = 1;
							}
							if (MouseOn(bbInt(float(x) + 400.0f * MenuScale), bbInt(float(y) + 20.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(30.0f * MenuScale))) {
								DrawMapCreatorTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), SavedMaps(i - 1));
							}

							y = bbInt(float(y) + 80.0f * MenuScale);
						} else {
							break;
						}
					}
				}
				break;
			}
		}
	}

	Color(255, 255, 255);
	AASetFont(ConsoleFont);
	AAText(20, GraphicHeight - 30, "v" + VersionNumber);

	// DrawTiledImageRect(MenuBack, 985 * MenuScale, 860 * MenuScale, 200 * MenuScale, 20 * MenuScale, 1200 * MenuScale, 866 * MenuScale, 300, 20 * MenuScale)

	if (Fullscreen) DrawImage(CursorIMG, ScaledMouseX(), ScaledMouseY());

	AASetFont(Font1);
}

void DrawOptionsTooltip(int x, int y, int width, int height, const std::string &option, float value, int ingame) {
	float fx = float(x) + 6.0f * MenuScale;
	float fy = float(y) + 6.0f * MenuScale;
	float fw = float(width) - 12.0f * MenuScale;
	float fh = float(height) - 12.0f * MenuScale;
	int lines = 0, lines2 = 0;
	std::string txt = "";
	std::string txt2 = "";
	int R = 0, G = 0, B = 0;
	int usetestimg = 0, extraspace = 0;

	AASetFont(Font1);
	Color(255, 255, 255);
	// Graphic options
	if (std::string sel = Lower(option); sel == "bump") {
		txt = Chr(34) + "Bump mapping" + Chr(34) + " is used to simulate bumps and dents by distorting the lightmaps.";
		txt2 = "This option cannot be changed in-game.";
		R = 255;
	} else if (sel == "vsync") {
		txt = Chr(34) + "Vertical sync" + Chr(34) + " waits for the display to finish its current refresh cycle before calculating the next frame, preventing issues such as ";
		txt += "screen tearing. This ties the game's frame rate to your display's refresh rate and may cause some input lag.";
	} else if (sel == "antialias") {
		txt = Chr(34) + "Anti-Aliasing" + Chr(34) + " is used to smooth the rendered image before displaying in order to reduce aliasing around the edges of models.";
		txt2 = "This option only takes effect in fullscreen.";
		R = 255;
	} else if (sel == "roomlights") {
		txt = "Toggles the artificial lens flare effect generated over specific light sources.";
	} else if (sel == "gamma") {
		txt = Chr(34) + "Gamma correction" + Chr(34) + " is used to achieve a good brightness factor to balance out your display's gamma if the game appears either too dark or bright. ";
		txt += "Setting it too high or low can cause the graphics to look less detailed.";
		R = 255;
		G = 255;
		B = 255;
		txt2 = "Current value: " + bbStr(bbInt(value * 100.0f)) + "% (default is 100%)";
	} else if (sel == "texquality") {
		txt = Chr(34) + "Texture LOD Bias" + Chr(34) + " affects the distance at which texture detail will change to prevent aliasing. Change this option if textures flicker or look too blurry.";
	} else if (sel == "particleamount") {
		txt = "Determines the amount of particles that can be rendered per tick.";
		if (bbEq(value, 0.0f)) {
			R = 255;
			txt2 = "Only smoke emitters will produce particles.";
		} else if (bbEq(value, 1.0f)) {
			R = 255;
			G = 255;
			txt2 = "Only a few particles will be rendered per tick.";
		} else if (bbEq(value, 2.0f)) {
			G = 255;
			txt2 = "All particles are rendered.";
		}
	} else if (sel == "vram") {
		txt = "Textures that are stored in the Video-RAM will load faster, but this also has negative effects on the texture quality as well.";
		txt2 = "This option cannot be changed in-game.";
		R = 255;
		// Sound options
	} else if (sel == "musicvol") {
		txt = "Adjusts the volume of background music. Sliding the bar fully to the left will mute all music.";
		R = 255;
		G = 255;
		B = 255;
		txt2 = "Current value: " + bbStr(bbInt(value * 100.0f)) + "% (default is 50%)";
	} else if (sel == "soundvol") {
		txt = "Adjusts the volume of sound effects. Sliding the bar fully to the left will mute all sounds.";
		R = 255;
		G = 255;
		B = 255;
		txt2 = "Current value: " + bbStr(bbInt(value * 100.0f)) + "% (default is 100%)";
	} else if (sel == "sfxautorelease") {
		txt = Chr(34) + "Sound auto-release" + Chr(34) + " will free a sound from memory if it not used after 5 seconds. Prevents memory allocation issues.";
		R = 255;
		txt2 = "This option cannot be changed in-game.";
	} else if (sel == "usertrack") {
		txt = "Toggles the ability to play custom tracks over channel 1 of the radio. These tracks are loaded from the " + Chr(34) + "SFX\\Radio\\UserTracks\\" + Chr(34);
		txt = txt + " directory. Press " + Chr(34) + "1" + Chr(34) + " when the radio is selected to change track.";
		R = 255;
		txt2 = "This option cannot be changed in-game.";
	} else if (sel == "usertrackmode") {
		txt = "Sets the playing mode for the custom tracks. " + Chr(34) + "Repeat" + Chr(34) + " plays every file in alphabetical order. " + Chr(34) + "Random" + Chr(34) + " chooses the ";
		txt += "next track at random.";
		R = 255;
		G = 255;
		txt2 = "Note that the random mode does not prevent previously played tracks from repeating.";
	} else if (sel == "usertrackscan") {
		txt = "Re-checks the user tracks directory for any new or removed sound files.";
		// Control options
	} else if (sel == "mousesensitivity") {
		txt = "Adjusts the speed of the mouse pointer.";
		R = 255;
		G = 255;
		B = 255;
		txt2 = "Current value: " + bbStr(bbInt((0.5f + value) * 100.0f)) + "% (default is 50%)";
	} else if (sel == "mouseinvert") {
		txt = Chr(34) + "Invert mouse Y-axis" + Chr(34) + " is self-explanatory.";
	} else if (sel == "mousesmoothing") {
		txt = "Adjusts the amount of smoothing of the mouse pointer.";
		R = 255;
		G = 255;
		B = 255;
		txt2 = "Current value: " + bbStr(bbInt(value * 100.0f)) + "% (default is 100%)";
	} else if (sel == "controls") {
		txt = "Configure the in-game control scheme.";
		// Advanced options
	} else if (sel == "hud") {
		txt = "Display the blink and stamina meters.";
	} else if (sel == "consoleenable") {
		txt = "Toggles the use of the developer console. Can be used in-game by pressing " + KeyName(KEY_CONSOLE) + ".";
	} else if (sel == "consoleerror") {
		txt = Chr(34) + "Open console on error" + Chr(34) + " is self-explanatory.";
	} else if (sel == "achpopup") {
		txt = "Displays a pop-up notification when an achievement is unlocked.";
	} else if (sel == "showfps") {
		txt = "Displays the frames per second counter at the top left-hand corner.";
	} else if (sel == "framelimit") {
		txt = "Limits the frame rate that the game can run at to a desired value.";
		if (value > 0.0f && value < 60.0f) {
			R = 255;
			G = 255;
			txt2 = "Usually, 60 FPS or higher is preferred. If you are noticing excessive stuttering at this setting, try lowering it to make your framerate more consistent.";
		}
	} else if (sel == "antialiastext") {
		txt = Chr(34) + "Antialiased text" + Chr(34) + " smooths out the text before displaying. Makes text easier to read at high resolutions.";
	}

	lines = GetLineAmount(txt, bbInt(fw), bbInt(fh));
	if (usetestimg) {
		extraspace = bbInt(210.0f * MenuScale);
	}
	if (txt2 == "") {
		DrawFrame(x, y, width, bbInt(float(AAStringHeight(txt) * lines) + float(10 + lines) * MenuScale + float(extraspace)));
	} else {
		lines2 = GetLineAmount(txt2, bbInt(fw), bbInt(fh));
		int tmp = AAStringHeight(txt);
		DrawFrame(x, y, width, bbInt(float(tmp * lines) + float(10 + lines) * MenuScale + float(AAStringHeight(txt2) * lines2) + float(10 + lines2) * MenuScale + float(extraspace)));
	}
	RowText(txt, bbInt(fx), bbInt(fy), bbInt(fw), bbInt(fh));
	if (txt2 != "") {
		Color(R, G, B);
		RowText(txt2, bbInt(fx), bbInt(fy + float(AAStringHeight(txt) * lines) + float(5 + lines) * MenuScale), bbInt(fw), bbInt(fh));
	}
	if (usetestimg) {
		MidHandle(Menu_TestIMG);
		if (txt2 == "") {
			DrawImage(Menu_TestIMG, x + (width >> 1), bbInt(float(y) + 100.0f * MenuScale + (float(AAStringHeight(txt) * lines) + float(10 + lines) * MenuScale)));
		} else {
			int tmp2 = AAStringHeight(txt);
			DrawImage(Menu_TestIMG, x + (width >> 1), bbInt(float(y) + 100.0f * MenuScale + (float(tmp2 * lines) + float(10 + lines) * MenuScale + float(AAStringHeight(txt2) * lines2) + float(10 + lines2) * MenuScale)));
		}
	}
}

void DrawMapCreatorTooltip(int x, int y, int width, int height, std::string mapname) {
	std::string author, descr;
	int ramount = 0, hasForest = 0, hasMT = 0;
	float fx = float(x) + 6.0f * MenuScale;
	float fy = float(y) + 6.0f * MenuScale;
	float fw = float(width) - 12.0f * MenuScale;
	float fh = float(height) - 12.0f * MenuScale;
	int lines = 0;

	AASetFont(Font1);
	Color(255, 255, 255);

	bbVec<std::string, 6> txt;
	if (Right(mapname, 6) == "cbmap2") {
		txt[0] = Left(mapname, Len(mapname) - 7);
		int f = OpenFile("Map Creator\\Maps\\" + mapname);

		author = ReadLine(f);
		descr = ReadLine(f);
		ReadByte(f);
		ReadByte(f);
		ramount = ReadInt(f);
		if (ReadInt(f) > 0) {
			hasForest = 1;
		} else {
			hasForest = 0;
		}
		if (ReadInt(f) > 0) {
			hasMT = 1;
		} else {
			hasMT = 0;
		}

		CloseFile(f);
	} else {
		txt[0] = Left(mapname, Len(mapname) - 6);
		author = "[Unknown]";
		descr = "[No description]";
		ramount = 0;
		hasForest = 0;
		hasMT = 0;
	}
	txt[1] = "Made by: " + author;
	txt[2] = "Description: " + descr;
	if (ramount > 0) {
		txt[3] = "Room amount: " + bbStr(ramount);
	} else {
		txt[3] = "Room amount: [Unknown]";
	}
	if (hasForest) {
		txt[4] = "Has custom forest: Yes";
	} else {
		txt[4] = "Has custom forest: No";
	}
	if (hasMT) {
		txt[5] = "Has custom maintenance tunnel: Yes";
	} else {
		txt[5] = "Has custom maintenance tunnel: No";
	}

	lines = GetLineAmount(txt[2], bbInt(fw), bbInt(fh));
	int tmp = AAStringHeight(txt[0]);
	DrawFrame(x, y, width, bbInt(float(tmp * 6 + AAStringHeight(txt[2]) * lines) + 5.0f * MenuScale));

	Color(255, 255, 255);
	AAText(bbInt(fx), bbInt(fy), txt[0]);
	AAText(bbInt(fx), bbInt(fy + float(AAStringHeight(txt[0]))), txt[1]);
	RowText(txt[2], bbInt(fx), bbInt(fy + float(AAStringHeight(txt[0]) * 2)), bbInt(fw), bbInt(fh));
	int tmp2 = AAStringHeight(txt[0]);
	AAText(bbInt(fx), bbInt(fy + (float(tmp2 * 2 + AAStringHeight(txt[2]) * lines) + 5.0f * MenuScale)), txt[3]);
	int tmp3 = AAStringHeight(txt[0]);
	AAText(bbInt(fx), bbInt(fy + (float(tmp3 * 3 + AAStringHeight(txt[2]) * lines) + 5.0f * MenuScale)), txt[4]);
	int tmp4 = AAStringHeight(txt[0]);
	AAText(bbInt(fx), bbInt(fy + (float(tmp4 * 4 + AAStringHeight(txt[2]) * lines) + 5.0f * MenuScale)), txt[5]);
}

void ChangeMenu_TestIMG(std::string change) {
	if (Menu_TestIMG != 0) FreeImage(Menu_TestIMG);
	AmbientLightRoomTex = CreateTexture(2, 2, 257);
	TextureBlend(AmbientLightRoomTex, 5);
	SetBuffer(TextureBuffer(AmbientLightRoomTex));
	ClsColor(0, 0, 0);
	Cls();
	SetBuffer(BackBuffer());
	Menu_TestIMG = Create3DIcon(200, 200, "GFX\\map\\room3z3_opt.rmesh", 0.0f, -0.75f, 1.0f, 0.0f, 0.0f, 0.0f, menuroomscale, menuroomscale, menuroomscale, 1);
	ScaleImage(Menu_TestIMG, MenuScale, MenuScale);
	MaskImage(Menu_TestIMG, 255, 0, 255);
	FreeTexture(AmbientLightRoomTex);
	AmbientLightRoomTex = 0;

	CurrMenu_TestIMG = change;
}


// Top-level statements of Menu.bb, in program order.
void bbInclude_Menu() {
	int i = 0;

	MenuBack = LoadImage_Strict("GFX\\menu\\back.jpg");
	MenuText = LoadImage_Strict("GFX\\menu\\scptext.jpg");
	Menu173 = LoadImage_Strict("GFX\\menu\\173back.jpg");
	MenuWhite = LoadImage_Strict("GFX\\menu\\menuwhite.jpg");
	MenuBlack = LoadImage_Strict("GFX\\menu\\menublack.jpg");
	MaskImage(MenuBlack, 255, 255, 0);
	QuickLoadIcon = LoadImage_Strict("GFX\\menu\\QuickLoading.png");

	ResizeImage(MenuBack, float(ImageWidth(MenuBack)) * MenuScale, float(ImageHeight(MenuBack)) * MenuScale);
	ResizeImage(MenuText, float(ImageWidth(MenuText)) * MenuScale, float(ImageHeight(MenuText)) * MenuScale);
	ResizeImage(Menu173, float(ImageWidth(Menu173)) * MenuScale, float(ImageHeight(Menu173)) * MenuScale);
	ResizeImage(QuickLoadIcon, float(ImageWidth(QuickLoadIcon)) * MenuScale, float(ImageHeight(QuickLoadIcon)) * MenuScale);

	for (i = 0; i <= 3; i++) {
		ArrowIMG(i) = LoadImage_Strict("GFX\\menu\\arrow.png");
		RotateImage(ArrowIMG(i), float(90 * i));
		HandleImage(ArrowIMG(i), 0, 0);
	}
	MenuBlinkTimer.dim(2);
	MenuBlinkDuration.dim(2);
	MenuBlinkTimer(0) = 1;
	MenuStrTimer = 1.0f;
	IntroEnabled = GetINIInt(OptionFile, "options", "intro enabled");
	SavePath = "Saves\\";
	SaveGames.dim(SaveGameAmount + 1);
	SaveGameTime.dim(SaveGameAmount + 1);
	SaveGameDate.dim(SaveGameAmount + 1);
	SaveGameVersion.dim(SaveGameAmount + 1);
	SavedMapsAmount = 0;
	SavedMaps.dim(SavedMapsAmount + 1);
	SavedMapsAuthor.dim(SavedMapsAmount + 1);

	LoadSaveGames();
	CurrLoadGamePage = 0;
	QuickLoadPercent = -1;
	QuickLoadPercent_DisplayTimer = 0.0f;
	OnSliderID = 0;
	ScrollBarY = 0.0f;
	ScrollMenuHeight = 0.0f;
}
