// Machine-translated from Menu.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

int MenuBack;
int MenuText;
int Menu173;
int QuickLoadIcon;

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

int SelectedInputBox;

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
				// [Block]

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

				// [End Block]
				break;
			}
			case 2: { // load game
				// [Block]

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

				// [End Block]
				break;
			}
			case 3:
			case 5:
			case 6:
			case 7: { // options
				// [Block]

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
					// [Block]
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

					// [End Block]
				} else if (MainMenuTab == 5) { // Audio
					// [Block]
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
					// [End Block]
				} else if (MainMenuTab == 6) { // Controls
					// [Block]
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
					// [End Block]
				} else if (MainMenuTab == 7) { // Advanced
					// [Block]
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
					// [End Block]
				}
				// [End Block]
				break;
			}
			case 4: { // load map
				// [Block]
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
				// [End Block]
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

void UpdateLauncher() {
	int n = 0, lock = 0;
	MenuScale = 1.0f;

	Graphics3DExt(LauncherWidth, LauncherHeight, 0, 2);

	// InitExt

	SetBuffer(BackBuffer());

	RealGraphicWidth = GraphicWidth;
	RealGraphicHeight = GraphicHeight;

	Font1 = LoadFont_Strict("GFX\\font\\cour\\Courier New.ttf", 18, 0, 0, 0);
	SetFont(Font1);
	MenuWhite = LoadImage_Strict("GFX\\menu\\menuwhite.jpg");
	MenuBlack = LoadImage_Strict("GFX\\menu\\menublack.jpg");
	MaskImage(MenuBlack, 255, 255, 0);
	LauncherIMG = LoadImage_Strict("GFX\\menu\\launcher.jpg");
	ButtonSFX = LoadSound_Strict("SFX\\Interact\\Button.ogg");
	int i = 0;

	for (i = 0; i <= 3; i++) {
		ArrowIMG(i) = LoadImage_Strict("GFX\\menu\\arrow.png");
		RotateImage(ArrowIMG(i), float(90 * i));
		HandleImage(ArrowIMG(i), 0, 0);
	}

	for (i = 1; i <= TotalGFXModes; i++) {
		int samefound = 0;
		for (n = 0; n <= TotalGFXModes - 1; n++) {
			if ((GfxModeWidths(n) == GfxModeWidth(i)) & (GfxModeHeights(n) == GfxModeHeight(i))) {
				samefound = 1;
				break;
			}
		}
		if (samefound == 0) {
			if ((GraphicWidth == GfxModeWidth(i)) & (GraphicHeight == GfxModeHeight(i))) SelectedGFXMode = GFXModes;
			GfxModeWidths(GFXModes) = GfxModeWidth(i);
			GfxModeHeights(GFXModes) = GfxModeHeight(i);
			GFXModes++;
		}
	}

	BlinkMeterIMG = LoadImage_Strict("GFX\\blinkmeter.jpg");
	// [C++ port] CheckForUpdates()

	AppTitle("SCP - Containment Breach Launcher");

	for (;;) {
		// Cls
		Color(0, 0, 0);
		Rect(0, 0, LauncherWidth, LauncherHeight, 1);

		MouseHit1 = MouseHit(1);

		Color(255, 255, 255);
		DrawImage(LauncherIMG, 0, 0);

		Text(20, 240 - 65, "Resolution: ");

		int x = 40;
		int y = 270 - 65;
		for (i = 0; i <= GFXModes - 1; i++) {
			Color(0, 0, 0);
			if (SelectedGFXMode == i) Rect(x - 1, y - 1, 100, 20, 0);

			Text(x, y, bbStr(GfxModeWidths(i)) + "x" + bbStr(GfxModeHeights(i)));
			if (MouseOn(x - 1, y - 1, 100, 20)) {
				Color(100, 100, 100);
				Rect(x - 1, y - 1, 100, 20, 0);
				if (MouseHit1) SelectedGFXMode = i;
			}

			y += 20;
			if (y >= 250 - 65 + (LauncherHeight - 80 - 260)) {
				y = 270 - 65;
				x += 100;
			}
		}

		// -----------------------------------------------------------------
		Color(255, 255, 255);
		x = 30;
		y = 369;
		Rect(x - 10, y, 340, 95);
		Text(x - 10, y - 25, "Graphics:");

		y += 10;
		for (i = 1; i <= CountGfxDrivers(); i++) {
			Color(0, 0, 0);
			if (SelectedGFXDriver == i) Rect(x - 1, y - 1, 290, 20, 0);
			// text(x, y, bbGfxDriverName(i))
			LimitText(GfxDriverName(i), x, y, 290, 0);
			if (MouseOn(x - 1, y - 1, 290, 20)) {
				Color(100, 100, 100);
				Rect(x - 1, y - 1, 290, 20, 0);
				if (MouseHit1) SelectedGFXDriver = i;
			}

			y += 20;
		}

		Fullscreen = DrawTick(40 + 430 - 15, 260 - 55 + 5 - 8, Fullscreen, BorderlessWindowed);
		BorderlessWindowed = DrawTick(40 + 430 - 15, 260 - 55 + 35, BorderlessWindowed);
		lock = 0;

		if (BorderlessWindowed || !Fullscreen) lock = 1;
		Bit16Mode = DrawTick(40 + 430 - 15, 260 - 55 + 65 + 8, Bit16Mode, lock);
		LauncherEnabled = DrawTick(40 + 430 - 15, 260 - 55 + 95 + 8, LauncherEnabled);

		if (BorderlessWindowed) {
			Color(255, 0, 0);
			Fullscreen = 0;
		} else {
			Color(255, 255, 255);
		}

		Text(40 + 430 + 15, 262 - 55 + 5 - 8, "Fullscreen");
		Color(255, 255, 255);
		Text(40 + 430 + 15, 262 - 55 + 35 - 8, "Borderless", 0, 0);
		Text(40 + 430 + 15, 262 - 55 + 35 + 12, "windowed mode", 0, 0);

		if (BorderlessWindowed || !Fullscreen) {
			Color(255, 0, 0);
			Bit16Mode = 0;
		} else {
			Color(255, 255, 255);
		}

		Text(40 + 430 + 15, 262 - 55 + 65 + 8, "16 Bit");
		Color(255, 255, 255);
		Text(40 + 430 + 15, 262 - 55 + 95 + 8, "Use launcher");

		if (!BorderlessWindowed) {
			if (Fullscreen) {
				Text(40 + 260 + 15, 262 - 55 + 140, "Current Resolution: " + (bbStr(GfxModeWidths(SelectedGFXMode)) + "x" + bbStr(GfxModeHeights(SelectedGFXMode)) + "," + bbStr(16 + 16 * int(!Bit16Mode))));
			} else {
				Text(40 + 260 + 15, 262 - 55 + 140, "Current Resolution: " + (bbStr(GfxModeWidths(SelectedGFXMode)) + "x" + bbStr(GfxModeHeights(SelectedGFXMode)) + ",32"));
			}
		} else {
			Text(40 + 260 + 15, 262 - 55 + 140, "Current Resolution: " + bbStr(GfxModeWidths(SelectedGFXMode)) + "x" + bbStr(GfxModeHeights(SelectedGFXMode)) + ",32");
			if (GfxModeWidths(SelectedGFXMode) < G_viewport_width) {
				Text(40 + 260 + 65, 262 - 55 + 160, "(upscaled to");
				Text(40 + 260 + 65, 262 - 55 + 180, bbStr(G_viewport_width) + "x" + bbStr(G_viewport_height) + ",32)");
			} else if (GfxModeWidths(SelectedGFXMode) > G_viewport_width) {
				Text(40 + 260 + 65, 262 - 55 + 160, "(downscaled to");
				Text(40 + 260 + 65, 262 - 55 + 180, bbStr(G_viewport_width) + "x" + bbStr(G_viewport_height) + ",32)");
			}
		}

		// [C++ port] UpdateCheckEnabled = DrawTick(LauncherWidth - 275, LauncherHeight - 50, UpdateCheckEnabled)
		Color(255, 255, 255);
		// [C++ port] Text LauncherWidth-250,LauncherHeight-70,"Check for"
		// [C++ port] Text LauncherWidth-250,LauncherHeight-50,"updates on"
		// [C++ port] Text LauncherWidth-250,LauncherHeight-30,"launch"

		if (DrawButton(LauncherWidth - 30 - 90, LauncherHeight - 50 - 55, 100, 30, "LAUNCH", 0, 0, 0)) {
			GraphicWidth = GfxModeWidths(SelectedGFXMode);
			GraphicHeight = GfxModeHeights(SelectedGFXMode);
			RealGraphicWidth = GraphicWidth;
			RealGraphicHeight = GraphicHeight;
			break;
		}

		if (DrawButton(LauncherWidth - 30 - 90, LauncherHeight - 50, 100, 30, "EXIT", 0, 0, 0)) End();
		Flip();
	}

	PutINIValue(OptionFile, "options", "width", bbStr(GfxModeWidths(SelectedGFXMode)));
	PutINIValue(OptionFile, "options", "height", bbStr(GfxModeHeights(SelectedGFXMode)));
	if (Fullscreen) {
		PutINIValue(OptionFile, "options", "fullscreen", "true");
	} else {
		PutINIValue(OptionFile, "options", "fullscreen", "false");
	}
	if (LauncherEnabled) {
		PutINIValue(OptionFile, "launcher", "launcher enabled", "true");
	} else {
		PutINIValue(OptionFile, "launcher", "launcher enabled", "false");
	}
	if (BorderlessWindowed) {
		PutINIValue(OptionFile, "options", "borderless windowed", "true");
	} else {
		PutINIValue(OptionFile, "options", "borderless windowed", "false");
	}
	if (Bit16Mode) {
		PutINIValue(OptionFile, "options", "16bit", "true");
	} else {
		PutINIValue(OptionFile, "options", "16bit", "false");
	}
	PutINIValue(OptionFile, "options", "gfx driver", bbStr(SelectedGFXDriver));
	// [C++ port] If UpdateCheckEnabled Then
	// [C++ port] PutINIValue(OptionFile, "options", "check for updates", "true")
	// [C++ port] Else
	// [C++ port] PutINIValue(OptionFile, "options", "check for updates", "false")
	// [C++ port] EndIf
}

void DrawTiledImageRect(int img, int srcX, int srcY, float srcwidth, float srcheight, int x, int y, int width, int height) {
	int x2 = x;
	while (x2 < x + width) {
		int y2 = y;
		while (y2 < y + height) {
			if (float(x2) + srcwidth > double(x + width)) srcwidth -= Max(float(x2) + srcwidth - float(x + width), 1.0f);
			if (float(y2) + srcheight > double(y + height)) srcheight -= Max(float(y2) + srcheight - float(y + height), 1.0f);
			DrawImageRect(img, x2, y2, srcX, srcY, bbInt(srcwidth), bbInt(srcheight));
			y2 = bbInt(float(y2) + srcheight);
		}
		x2 = bbInt(float(x2) + srcwidth);
	}
}

void InitLoadingScreens(std::string file) {
	std::string TemporaryString;
	int i = 0;
	bbRef<LoadingScreens> ls;

	int f = OpenFile(file);

	while (!Eof(f)) {
		TemporaryString = Trim(ReadLine(f));
		if (Left(TemporaryString, 1) == "[") {
			TemporaryString = Mid(TemporaryString, 2, Len(TemporaryString) - 2);

			ls = bbNew<LoadingScreens>();
			LoadingScreenAmount++;
			ls->ID = LoadingScreenAmount;

			ls->title = TemporaryString;
			ls->imgpath = GetINIString(file, TemporaryString, "image path");

			for (i = 0; i <= 4; i++) {
				ls->txt[i] = GetINIString(file, TemporaryString, "text" + bbStr(i + 1));
				if (ls->txt[i] != "") ls->txtamount++;
			}

			ls->disablebackground = GetINIInt(file, TemporaryString, "disablebackground");

			if (std::string sel = Lower(GetINIString(file, TemporaryString, "align x")); sel == "left") {
				ls->alignx = -1;
			} else if (sel == "middle" || sel == "center") {
				ls->alignx = 0;
			} else if (sel == "right") {
				ls->alignx = 1;
			}

			if (std::string sel2 = Lower(GetINIString(file, TemporaryString, "align y")); sel2 == "top" || sel2 == "up") {
				ls->aligny = -1;
			} else if (sel2 == "middle" || sel2 == "center") {
				ls->aligny = 0;
			} else if (sel2 == "bottom" || sel2 == "down") {
				ls->aligny = 1;
			}
		}
	}

	CloseFile(f);
}

void DrawLoading(int percent, int shortloading) {
	int temp = 0, firstloop = 0, i = 0;
	bbRef<LoadingScreens> ls;
	std::string strtemp;

	int x = 0, y = 0;

	if (percent == 0) {
		LoadingScreenText = 0;

		temp = Rand(1, LoadingScreenAmount);
		for (ls = bbFirst<LoadingScreens>(); ls != nullptr; ls = bbAfter(ls)) {
			if (ls->ID == temp) {
				if (ls->img == 0) ls->img = LoadImage_Strict("Loadingscreens\\" + ls->imgpath);
				SelectedLoadingScreen = ls;
				break;
			}
		}
	}

	firstloop = 1;
	do {
		// Color 0,0,0
		// Rect 0,0,GraphicWidth,GraphicHeight,True
		// Color 255, 255, 255
		ClsColor(0, 0, 0);
		Cls();

		// Cls(True,False)

		if (percent > 20) {
			UpdateMusic();
		}

		if (shortloading == 0) {
			if (double(percent) > 100.0f / float(SelectedLoadingScreen->txtamount) * float(LoadingScreenText + 1)) {
				LoadingScreenText++;
			}
		}

		if (!SelectedLoadingScreen->disablebackground) {
			DrawImage(LoadingBack, (GraphicWidth >> 1) - (ImageWidth(LoadingBack) >> 1), (GraphicHeight >> 1) - (ImageHeight(LoadingBack) >> 1));
		}

		if (SelectedLoadingScreen->alignx == 0) {
			x = (GraphicWidth >> 1) - (ImageWidth(SelectedLoadingScreen->img) >> 1);
		} else if (SelectedLoadingScreen->alignx == 1) {
			x = GraphicWidth - ImageWidth(SelectedLoadingScreen->img);
		} else {
			x = 0;
		}

		if (SelectedLoadingScreen->aligny == 0) {
			y = (GraphicHeight >> 1) - (ImageHeight(SelectedLoadingScreen->img) >> 1);
		} else if (SelectedLoadingScreen->aligny == 1) {
			y = GraphicHeight - ImageHeight(SelectedLoadingScreen->img);
		} else {
			y = 0;
		}

		DrawImage(SelectedLoadingScreen->img, x, y);

		int width = 300, height = 20;
		x = (GraphicWidth >> 1) - (width >> 1);
		y = (GraphicHeight >> 1) + 30 - 100;

		Rect(x, y, width + 4, height, 0);
		for (i = 1; i <= bbInt(float(width - 2) * (float(percent) / 100.0f) / 10.0f); i++) {
			DrawImage(BlinkMeterIMG, x + 3 + 10 * (i - 1), y + 3);
		}

		if (SelectedLoadingScreen->title == "CWM") {
			if (!shortloading) {
				if (firstloop) {
					if (percent == 0) {
						PlaySound_Strict(LoadTempSound("SFX\\SCP\\990\\cwm1.cwm"));
					} else if (percent == 100) {
						PlaySound_Strict(LoadTempSound("SFX\\SCP\\990\\cwm2.cwm"));
					}
				}
			}

			AASetFont(Font2);
			strtemp = "";
			temp = Rand(2, 9);
			for (i = 0; i <= temp; i++) {
				strtemp += Chr(Rand(48, 122));
			}
			AAText(GraphicWidth >> 1, (GraphicHeight >> 1) + 80, strtemp, 1, 1);

			if (percent == 0) {
				if (Rand(5) == 1) {
					switch (Rand(2)) {
						case 1: {
							SelectedLoadingScreen->txt[0] = "It will happen on " + CurrentDate() + ".";
							break;
						}
						case 2: {
							SelectedLoadingScreen->txt[0] = CurrentTime();
							break;
						}
					}
				} else {
					switch (Rand(13)) {
						case 1: {
							SelectedLoadingScreen->txt[0] = "A very fine radio might prove to be useful.";
							break;
						}
						case 2: {
							SelectedLoadingScreen->txt[0] = "ThIS PLaCE WiLL BUrN";
							break;
						}
						case 3: {
							SelectedLoadingScreen->txt[0] = "You cannot control it.";
							break;
						}
						case 4: {
							SelectedLoadingScreen->txt[0] = "eof9nsd3jue4iwe1fgj";
							break;
						}
						case 5: {
							SelectedLoadingScreen->txt[0] = "YOU NEED TO TRUST IT";
							break;
						}
						case 6: {
							SelectedLoadingScreen->txt[0] = "Look my friend in the eye when you address him, isn't that the way of the gentleman?";
							break;
						}
						case 7: {
							SelectedLoadingScreen->txt[0] = "???____??_???__????n?";
							break;
						}
						case 8:
						case 9: {
							SelectedLoadingScreen->txt[0] = "Jorge has been expecting you.";
							break;
						}
						case 10: {
							SelectedLoadingScreen->txt[0] = "???????????";
							break;
						}
						case 11: {
							SelectedLoadingScreen->txt[0] = "Make her a member of the midnight crew.";
							break;
						}
						case 12: {
							SelectedLoadingScreen->txt[0] = "oncluded that coming here was a mistake. We have to turn back.";
							break;
						}
						case 13: {
							SelectedLoadingScreen->txt[0] = "This alloy contains the essence of my life.";
							break;
						}
					}
				}
			}

			strtemp = SelectedLoadingScreen->txt[0];
			temp = Len(SelectedLoadingScreen->txt[0]) - Rand(5);
			for (i = 0; i <= Rand(10, 15); i++) { // temp
				int tmp2 = Rand(1, Len(strtemp) - 1);
				strtemp = Replace(SelectedLoadingScreen->txt[0], Mid(SelectedLoadingScreen->txt[0], tmp2, 1), Chr(Rand(130, 250)));
			}
			AASetFont(Font1);
			RowText(strtemp, (GraphicWidth >> 1) - 200, (GraphicHeight >> 1) + 120, 400, 300, 1);
		} else {
			Color(0, 0, 0);
			AASetFont(Font2);
			AAText((GraphicWidth >> 1) + 1, (GraphicHeight >> 1) + 80 + 1, SelectedLoadingScreen->title, 1, 1);
			AASetFont(Font1);
			RowText(SelectedLoadingScreen->txt[LoadingScreenText], (GraphicWidth >> 1) - 200 + 1, (GraphicHeight >> 1) + 120 + 1, 400, 300, 1);

			Color(255, 255, 255);
			AASetFont(Font2);
			AAText(GraphicWidth >> 1, (GraphicHeight >> 1) + 80, SelectedLoadingScreen->title, 1, 1);
			AASetFont(Font1);
			RowText(SelectedLoadingScreen->txt[LoadingScreenText], (GraphicWidth >> 1) - 200, (GraphicHeight >> 1) + 120, 400, 300, 1);
		}

		Color(0, 0, 0);
		AAText((GraphicWidth >> 1) + 1, (GraphicHeight >> 1) - 100 + 1, "LOADING - " + bbStr(percent) + " %", 1, 1);
		Color(255, 255, 255);
		AAText(GraphicWidth >> 1, (GraphicHeight >> 1) - 100, "LOADING - " + bbStr(percent) + " %", 1, 1);

		if (percent == 100) {
			if (firstloop & int(SelectedLoadingScreen->title != "CWM")) PlaySound_Strict(LoadTempSound("SFX\\Horror\\Horror8.ogg"));
			AAText(GraphicWidth >> 1, GraphicHeight - 50, "PRESS ANY KEY TO CONTINUE", 1, 1);
		} else {
			FlushKeys();
			FlushMouse();
		}

		if (BorderlessWindowed) {
			if (RealGraphicWidth != GraphicWidth || RealGraphicHeight != GraphicHeight) {
				SetBuffer(TextureBuffer(fresize_texture));
				ClsColor(0, 0, 0);
				Cls();
				CopyRect(0, 0, GraphicWidth, GraphicHeight, 1024 - (GraphicWidth >> 1), 1024 - (GraphicHeight >> 1), BackBuffer(), TextureBuffer(fresize_texture));
				SetBuffer(BackBuffer());
				ClsColor(0, 0, 0);
				Cls();
				ScaleRender(0.0f, 0.0f, 2050.0f / float(GraphicWidth) * AspectRatioRatio, 2050.0f / float(GraphicWidth) * AspectRatioRatio);
				// might want to replace Float(GraphicWidth) with Max(GraphicWidth,GraphicHeight) if portrait sizes cause issues
				// everyone uses landscape so it's probably a non-issue
			}
		}

		// not by any means a perfect solution
		// Not even proper gamma correction but it's a nice looking alternative that works in windowed mode
		if (ScreenGamma > 1.0f) {
			CopyRect(0, 0, RealGraphicWidth, RealGraphicHeight, 1024 - (RealGraphicWidth >> 1), 1024 - (RealGraphicHeight >> 1), BackBuffer(), TextureBuffer(fresize_texture));
			EntityBlend(fresize_image, 1);
			ClsColor(0, 0, 0);
			Cls();
			ScaleRender(-1.0f / float(RealGraphicWidth), 1.0f / float(RealGraphicWidth), 2048.0f / float(RealGraphicWidth), 2048.0f / float(RealGraphicWidth));
			EntityFX(fresize_image, 1 + 32);
			EntityBlend(fresize_image, 3);
			EntityAlpha(fresize_image, ScreenGamma - 1.0f);
			ScaleRender(-1.0f / float(RealGraphicWidth), 1.0f / float(RealGraphicWidth), 2048.0f / float(RealGraphicWidth), 2048.0f / float(RealGraphicWidth));
		} else if (ScreenGamma < 1.0f) { // todo: maybe optimize this if it's too slow, alternatively give players the option to disable gamma
			CopyRect(0, 0, RealGraphicWidth, RealGraphicHeight, 1024 - (RealGraphicWidth >> 1), 1024 - (RealGraphicHeight >> 1), BackBuffer(), TextureBuffer(fresize_texture));
			EntityBlend(fresize_image, 1);
			ClsColor(0, 0, 0);
			Cls();
			ScaleRender(-1.0f / float(RealGraphicWidth), 1.0f / float(RealGraphicWidth), 2048.0f / float(RealGraphicWidth), 2048.0f / float(RealGraphicWidth));
			EntityFX(fresize_image, 1 + 32);
			EntityBlend(fresize_image, 2);
			EntityAlpha(fresize_image, 1.0f);
			SetBuffer(TextureBuffer(fresize_texture2));
			ClsColor(bbInt(255.0f * ScreenGamma), bbInt(255.0f * ScreenGamma), bbInt(255.0f * ScreenGamma));
			Cls();
			SetBuffer(BackBuffer());
			ScaleRender(-1.0f / float(RealGraphicWidth), 1.0f / float(RealGraphicWidth), 2048.0f / float(RealGraphicWidth), 2048.0f / float(RealGraphicWidth));
			SetBuffer(TextureBuffer(fresize_texture2));
			ClsColor(0, 0, 0);
			Cls();
			SetBuffer(BackBuffer());
		}
		EntityFX(fresize_image, 1);
		EntityBlend(fresize_image, 1);
		EntityAlpha(fresize_image, 1.0f);

		Flip(0);

		firstloop = 0;
		if (percent != 100) break;

	} while ([&] { int tmp = GetKey(); return !(int(tmp != 0) | MouseHit(1)); }());
}

std::string rInput(std::string aString) {
	int value = GetKey();
	int length = Len(aString);

	if (value == 8) {
		value = 0;
		if (length > 0) aString = Left(aString, length - 1);
	}

	if (value == 13 || value == 0) {
		return aString;
	} else if ((((value > 0 && value < 7) || value > 26) && value < 32) || value == 9) {
		return aString;
	} else {
		aString += Chr(value);
		return aString;
	}
	return "";
}

std::string InputBox(int x, int y, int width, int height, std::string Txt, int ID) {
	// TextBox(x,y,width,height,Txt$)
	Color(255, 255, 255);
	DrawTiledImageRect(MenuWhite, x % 256, y % 256, 512.0f, 512.0f, x, y, width, height);
	// Rect(x, y, width, height)
	Color(0, 0, 0);

	int MouseOnBox = 0;
	if (MouseOn(x, y, width, height)) {
		Color(50, 50, 50);
		MouseOnBox = 1;
		if (MouseHit1) {
			SelectedInputBox = ID;
			FlushKeys();
		}
	}

	Rect(x + 2, y + 2, width - 4, height - 4);
	Color(255, 255, 255);

	if (int(!MouseOnBox) & MouseHit1 & int(SelectedInputBox == ID)) SelectedInputBox = 0;

	if (SelectedInputBox == ID) {
		Txt = rInput(Txt);
		if (MilliSecs2() % 800 < 400) Rect(x + (width >> 1) + (AAStringWidth(Txt) >> 1) + 2, y + (height >> 1) - 5, 2, 12);
	}

	AAText(x + (width >> 1), y + (height >> 1), Txt, 1, 1);

	return Txt;
}

void DrawFrame(int x, int y, int width, int height, int xoffset, int yoffset) {
	Color(255, 255, 255);
	DrawTiledImageRect(MenuWhite, xoffset, y % 256, 512.0f, 512.0f, x, y, width, height);

	DrawTiledImageRect(MenuBlack, yoffset, y % 256, 512.0f, 512.0f, bbInt(float(x) + 3.0f * MenuScale), bbInt(float(y) + 3.0f * MenuScale), bbInt(float(width) - 6.0f * MenuScale), bbInt(float(height) - 6.0f * MenuScale));
}

int DrawButton(int x, int y, int width, int height, std::string txt, int bigfont, int waitForMouseUp, int usingAA) {
	int clicked = 0;

	DrawFrame(x, y, width, height);
	if (MouseOn(x, y, width, height)) {
		Color(30, 30, 30);
		if (MouseHit1 & int(!waitForMouseUp) || MouseUp1 & waitForMouseUp) {
			clicked = 1;
			PlaySound_Strict(ButtonSFX);
		}
		Rect(x + 4, y + 4, width - 8, height - 8);
	} else {
		Color(0, 0, 0);
	}

	Color(255, 255, 255);
	if (usingAA) {
		if (bigfont) {
			AASetFont(Font2);
		} else {
			AASetFont(Font1);
		}
		AAText(x + (width >> 1), y + (height >> 1), txt, 1, 1);
	} else {
		if (bigfont) {
			SetFont(Font2);
		} else {
			SetFont(Font1);
		}
		Text(x + (width >> 1), y + (height >> 1), txt, 1, 1);
	}

	return clicked;
}

int DrawButton2(int x, int y, int width, int height, std::string txt, int bigfont) {
	int clicked = 0;

	DrawFrame(x, y, width, height);
	int hit = MouseHit(1);
	if (MouseOn(x, y, width, height)) {
		Color(30, 30, 30);
		if (hit) {
			clicked = 1;
			PlaySound_Strict(ButtonSFX);
		}
		Rect(x + 4, y + 4, width - 8, height - 8);
	} else {
		Color(0, 0, 0);
	}

	Color(255, 255, 255);
	if (bigfont) {
		SetFont(Font2);
	} else {
		SetFont(Font1);
	}
	Text(x + (width >> 1), y + (height >> 1), txt, 1, 1);

	return clicked;
}

int DrawTick(int x, int y, int selected, int locked) {
	int width = bbInt(20.0f * MenuScale), height = bbInt(20.0f * MenuScale);

	Color(255, 255, 255);
	DrawTiledImageRect(MenuWhite, x % 256, y % 256, 512.0f, 512.0f, x, y, width, height);
	// Rect(x, y, width, height)

	int Highlight = MouseOn(x, y, width, height) & int(!locked);

	if (Highlight) {
		Color(50, 50, 50);
		if (MouseHit1) {
			selected = !selected;
			PlaySound_Strict(ButtonSFX);
		}
	} else {
		Color(0, 0, 0);
	}

	Rect(x + 2, y + 2, width - 4, height - 4);

	if (selected) {
		if (Highlight) {
			Color(255, 255, 255);
		} else {
			Color(200, 200, 200);
		}
		DrawTiledImageRect(MenuWhite, x % 256, y % 256, 512.0f, 512.0f, x + 4, y + 4, width - 8, height - 8);
		// Rect(x + 4, y + 4, width - 8, height - 8)
	}

	Color(255, 255, 255);

	return selected;
}

float SlideBar(int x, int y, int width, float value) {
	if (MouseDown1 & int(OnSliderID == 0)) {
		if ((ScaledMouseX() >= x) & (ScaledMouseX() <= x + width + 14) & int(ScaledMouseY() >= y) & int(ScaledMouseY() <= y + 20)) {
			value = Min(Max(float((ScaledMouseX() - x) * 100 / width), 0.0f), 100.0f);
		}
	}

	Color(255, 255, 255);
	Rect(x, y, width + 14, 20, 0);

	DrawImage(BlinkMeterIMG, bbInt(float(x) + float(width) * value / 100.0f + 3.0f), y + 3);

	Color(170, 170, 170);
	AAText(bbInt(float(x) - 50.0f * MenuScale), bbInt(float(y) + 4.0f * MenuScale), "LOW");
	AAText(bbInt(float(x + width) + 38.0f * MenuScale), bbInt(float(y) + 4.0f * MenuScale), "HIGH");

	return value;
}

void RowText(std::string A, int X, int Y, int W, int H, int align, float Leading) {
	// Display A$ starting at X,Y - no wider than W And no taller than H (all in pixels).
	// Leading is optional extra vertical spacing in pixels

	if (H < 1) H = 2048;

	int LinesShown = 0;
	int Height = bbInt(float(AAStringHeight(A)) + Leading);
	std::string b;

	while (Len(A) > 0) {
		int space = Instr(A, " ");
		if (space == 0) space = Len(A);
		std::string temp = Left(A, space);
		std::string trimmed = Trim(temp); // we might ignore a final space
		int extra = 0; // we haven't ignored it yet
		// ignore final space If doing so would make a word fit at End of Line:
		int tmp = AAStringWidth(b + temp);
		if ((tmp > W) & (AAStringWidth(b + trimmed) <= W)) {
			temp = trimmed;
			extra = 1;
		}

		if (AAStringWidth(b + temp) > W) { // too big, so Print what will fit
			if (align) {
				AAText(X + (W >> 1) - (AAStringWidth(b) >> 1), LinesShown * Height + Y, b);
			} else {
				AAText(X, LinesShown * Height + Y, b);
			}

			LinesShown++;
			b = "";
		} else { // append it To b$ (which will eventually be printed) And remove it from A$
			b += temp;
			A = Right(A, Len(A) - (Len(temp) + extra));
		}

		if ((LinesShown + 1) * Height > H) break; // the Next Line would be too tall, so leave
	}

	if (b != "" && LinesShown + 1 <= H) {
		if (align) {
			AAText(X + (W >> 1) - (AAStringWidth(b) >> 1), LinesShown * Height + Y, b); // Print any remaining Text If it'll fit vertically
		} else {
			AAText(X, LinesShown * Height + Y, b); // Print any remaining Text If it'll fit vertically
		}
	}
}

void RowText2(std::string A, int X, int Y, int W, int H, int align, float Leading) {
	// Display A$ starting at X,Y - no wider than W And no taller than H (all in pixels).
	// Leading is optional extra vertical spacing in pixels

	if (H < 1) H = 2048;

	int LinesShown = 0;
	int Height = bbInt(float(StringHeight(A)) + Leading);
	std::string b;

	while (Len(A) > 0) {
		int space = Instr(A, " ");
		if (space == 0) space = Len(A);
		std::string temp = Left(A, space);
		std::string trimmed = Trim(temp); // we might ignore a final space
		int extra = 0; // we haven't ignored it yet
		// ignore final space If doing so would make a word fit at End of Line:
		if ((StringWidth(b + temp) > W) & (StringWidth(b + trimmed) <= W)) {
			temp = trimmed;
			extra = 1;
		}

		if (StringWidth(b + temp) > W) { // too big, so Print what will fit
			if (align) {
				Text(X + (W >> 1) - (StringWidth(b) >> 1), LinesShown * Height + Y, b);
			} else {
				Text(X, LinesShown * Height + Y, b);
			}

			LinesShown++;
			b = "";
		} else { // append it To b$ (which will eventually be printed) And remove it from A$
			b += temp;
			A = Right(A, Len(A) - (Len(temp) + extra));
		}

		if ((LinesShown + 1) * Height > H) break; // the Next Line would be too tall, so leave
	}

	if (b != "" && LinesShown + 1 <= H) {
		if (align) {
			Text(X + (W >> 1) - (StringWidth(b) >> 1), LinesShown * Height + Y, b); // Print any remaining Text If it'll fit vertically
		} else {
			Text(X, LinesShown * Height + Y, b); // Print any remaining Text If it'll fit vertically
		}
	}
}

int GetLineAmount(std::string A, int W, int H, float Leading) {
	// Display A$ starting at X,Y - no wider than W And no taller than H (all in pixels).
	// Leading is optional extra vertical spacing in pixels

	if (H < 1) H = 2048;

	int LinesShown = 0;
	int Height = bbInt(float(AAStringHeight(A)) + Leading);
	std::string b;

	while (Len(A) > 0) {
		int space = Instr(A, " ");
		if (space == 0) space = Len(A);
		std::string temp = Left(A, space);
		std::string trimmed = Trim(temp); // we might ignore a final space
		int extra = 0; // we haven't ignored it yet
		// ignore final space If doing so would make a word fit at End of Line:
		int tmp = AAStringWidth(b + temp);
		if ((tmp > W) & (AAStringWidth(b + trimmed) <= W)) {
			temp = trimmed;
			extra = 1;
		}

		if (AAStringWidth(b + temp) > W) { // too big, so Print what will fit

			LinesShown++;
			b = "";
		} else { // append it To b$ (which will eventually be printed) And remove it from A$
			b += temp;
			A = Right(A, Len(A) - (Len(temp) + extra));
		}

		if ((LinesShown + 1) * Height > H) break; // the Next Line would be too tall, so leave
	}

	return LinesShown + 1;
}

int GetLineAmount2(std::string A, int W, int H, float Leading) {
	// Display A$ starting at X,Y - no wider than W And no taller than H (all in pixels).
	// Leading is optional extra vertical spacing in pixels

	if (H < 1) H = 2048;

	int LinesShown = 0;
	int Height = bbInt(float(StringHeight(A)) + Leading);
	std::string b;

	while (Len(A) > 0) {
		int space = Instr(A, " ");
		if (space == 0) space = Len(A);
		std::string temp = Left(A, space);
		std::string trimmed = Trim(temp); // we might ignore a final space
		int extra = 0; // we haven't ignored it yet
		// ignore final space If doing so would make a word fit at End of Line:
		if ((StringWidth(b + temp) > W) & (StringWidth(b + trimmed) <= W)) {
			temp = trimmed;
			extra = 1;
		}

		if (StringWidth(b + temp) > W) { // too big, so Print what will fit

			LinesShown++;
			b = "";
		} else { // append it To b$ (which will eventually be printed) And remove it from A$
			b += temp;
			A = Right(A, Len(A) - (Len(temp) + extra));
		}

		if ((LinesShown + 1) * Height > H) break; // the Next Line would be too tall, so leave
	}

	return LinesShown + 1;
}

int LimitText(const std::string &txt, int x, int y, int width, int usingAA) {
	int TextLength = 0;
	int UnFitting = 0;
	int LetterWidth = 0;
	if (usingAA) {
		if (txt == "" || width == 0) return 0;
		TextLength = AAStringWidth(txt);
		UnFitting = TextLength - width;
		if (UnFitting <= 0) { // mahtuu
			AAText(x, y, txt);
		} else { // ei mahdu
			LetterWidth = TextLength / Len(txt);

			AAText(x, y, Left(txt, bbInt(Max(float(Len(txt) - UnFitting / LetterWidth - 4), 1.0f))) + "...");
		}
	} else {
		if (txt == "" || width == 0) return 0;
		TextLength = StringWidth(txt);
		UnFitting = TextLength - width;
		if (UnFitting <= 0) { // mahtuu
			Text(x, y, txt);
		} else { // ei mahdu
			LetterWidth = TextLength / Len(txt);

			Text(x, y, Left(txt, bbInt(Max(float(Len(txt) - UnFitting / LetterWidth - 4), 1.0f))) + "...");
		}
	}
	return 0;
}

void DrawTooltip(const std::string &message) {
	float scale = float(GraphicHeight) / 768.0f;

	int width = bbInt(float(AAStringWidth(message)) + 20.0f * MenuScale);

	Color(25, 25, 25);
	Rect(ScaledMouseX() + 20, ScaledMouseY(), width, bbInt(19.0f * scale), 1);
	Color(150, 150, 150);
	Rect(ScaledMouseX() + 20, ScaledMouseY(), width, bbInt(19.0f * scale), 0);
	AASetFont(Font1);
	AAText(bbInt(float(ScaledMouseX()) + 20.0f * MenuScale + float(width >> 1)), bbInt(float(ScaledMouseY()) + 12.0f * MenuScale), message, 1, 1);
}

int QuickLoadPercent;
float QuickLoadPercent_DisplayTimer;
bbRef<Events> QuickLoad_CurrEvent;

void DrawQuickLoading() {
	if (QuickLoadPercent > -1) {
		MidHandle(QuickLoadIcon);
		DrawImage(QuickLoadIcon, GraphicWidth - 90, GraphicHeight - 150);
		Color(255, 255, 255);
		AASetFont(Font1);
		AAText(GraphicWidth - 100, GraphicHeight - 90, "LOADING: " + bbStr(QuickLoadPercent) + "%", 1);
		if (QuickLoadPercent > 99) {
			if (QuickLoadPercent_DisplayTimer < 70.0f) {
				QuickLoadPercent_DisplayTimer = Min(QuickLoadPercent_DisplayTimer + FPSfactor, 70.0f);
			} else {
				QuickLoadPercent = -1;
			}
		}
		QuickLoadEvents();
	} else {
		QuickLoadPercent = -1;
		QuickLoadPercent_DisplayTimer = 0.0f;
		QuickLoad_CurrEvent = nullptr;
	}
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
	// [Block]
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
		// [End Block]
		// Sound options
		// [Block]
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
		// [End Block]
		// Control options
		// [Block]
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
		// [End Block]
		// Advanced options
		// [Block]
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
		// [End Block]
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

int OnSliderID;

int Slider3(int x, int y, int width, int value, int ID, const std::string &val1, const std::string &val2, const std::string &val3) {
	if (MouseDown1) {
		if ((ScaledMouseX() >= x) & (ScaledMouseX() <= x + width + 14) & int(ScaledMouseY() >= y - 8) & int(ScaledMouseY() <= y + 10)) {
			OnSliderID = ID;
		}
	}

	Color(200, 200, 200);
	Rect(x, y, width + 14, 10, 1);
	Rect(x, y - 8, 4, 14, 1);
	Rect(x + (width >> 1) + 5, y - 8, 4, 14, 1);
	Rect(x + width + 10, y - 8, 4, 14, 1);

	if (ID == OnSliderID) {
		if (ScaledMouseX() <= x + 8) {
			value = 0;
		} else if ((ScaledMouseX() >= x + (width >> 1)) & (ScaledMouseX() <= x + (width >> 1) + 8)) {
			value = 1;
		} else if (ScaledMouseX() >= x + width) {
			value = 2;
		}
		Color(0, 255, 0);
		Rect(x, y, width + 14, 10, 1);
	} else {
		if ((ScaledMouseX() >= x) & (ScaledMouseX() <= x + width + 14) & int(ScaledMouseY() >= y - 8) & int(ScaledMouseY() <= y + 10)) {
			Color(0, 200, 0);
			Rect(x, y, width + 14, 10, 0);
		}
	}

	if (value == 0) {
		DrawImage(BlinkMeterIMG, x, y - 8);
	} else if (value == 1) {
		DrawImage(BlinkMeterIMG, x + (width >> 1) + 3, y - 8);
	} else {
		DrawImage(BlinkMeterIMG, x + width + 6, y - 8);
	}

	Color(170, 170, 170);
	if (value == 0) {
		AAText(x + 2, bbInt(float(y + 10) + MenuScale), val1, 1);
	} else if (value == 1) {
		AAText(x + (width >> 1) + 7, bbInt(float(y + 10) + MenuScale), val2, 1);
	} else {
		AAText(x + width + 12, bbInt(float(y + 10) + MenuScale), val3, 1);
	}

	return value;
}

int Slider4(int x, int y, int width, int value, int ID, const std::string &val1, const std::string &val2, const std::string &val3, const std::string &val4) {
	if (MouseDown1) {
		if ((ScaledMouseX() >= x) & (ScaledMouseX() <= x + width + 14) & int(ScaledMouseY() >= y - 8) & int(ScaledMouseY() <= y + 10)) {
			OnSliderID = ID;
		}
	}

	Color(200, 200, 200);
	Rect(x, y, width + 14, 10, 1);
	Rect(x, y - 8, 4, 14, 1); // 1
	Rect(bbInt(float(x) + float(width) * (1.0f / 3.0f) + 10.0f / 3.0f), y - 8, 4, 14, 1); // 2
	Rect(bbInt(float(x) + float(width) * (2.0f / 3.0f) + 20.0f / 3.0f), y - 8, 4, 14, 1); // 3
	Rect(x + width + 10, y - 8, 4, 14, 1); // 4

	if (ID == OnSliderID) {
		if (ScaledMouseX() <= x + 8) {
			value = 0;
		} else if ((double(ScaledMouseX()) >= float(x) + float(width) * (1.0f / 3.0f)) & (double(ScaledMouseX()) <= float(x) + float(width) * (1.0f / 3.0f) + 8.0f)) {
			value = 1;
		} else if ((double(ScaledMouseX()) >= float(x) + float(width) * (2.0f / 3.0f)) & (double(ScaledMouseX()) <= float(x) + float(width) * (2.0f / 3.0f) + 8.0f)) {
			value = 2;
		} else if (ScaledMouseX() >= x + width) {
			value = 3;
		}
		Color(0, 255, 0);
		Rect(x, y, width + 14, 10, 1);
	} else {
		if ((ScaledMouseX() >= x) & (ScaledMouseX() <= x + width + 14) & int(ScaledMouseY() >= y - 8) & int(ScaledMouseY() <= y + 10)) {
			Color(0, 200, 0);
			Rect(x, y, width + 14, 10, 0);
		}
	}

	if (value == 0) {
		DrawImage(BlinkMeterIMG, x, y - 8);
	} else if (value == 1) {
		DrawImage(BlinkMeterIMG, bbInt(float(x) + float(width) * (1.0f / 3.0f) + 2.0f), y - 8);
	} else if (value == 2) {
		DrawImage(BlinkMeterIMG, bbInt(float(x) + float(width) * (2.0f / 3.0f) + 4.0f), y - 8);
	} else {
		DrawImage(BlinkMeterIMG, x + width + 6, y - 8);
	}

	Color(170, 170, 170);
	if (value == 0) {
		AAText(x + 2, bbInt(float(y + 10) + MenuScale), val1, 1);
	} else if (value == 1) {
		AAText(bbInt(float(x) + float(width) * (1.0f / 3.0f) + 2.0f + 10.0f / 3.0f), bbInt(float(y + 10) + MenuScale), val2, 1);
	} else if (value == 2) {
		AAText(bbInt(float(x) + float(width) * (2.0f / 3.0f) + 2.0f + 10.0f / 3.0f * 2.0f), bbInt(float(y + 10) + MenuScale), val3, 1);
	} else {
		AAText(x + width + 12, bbInt(float(y + 10) + MenuScale), val4, 1);
	}

	return value;
}

int Slider5(int x, int y, int width, int value, int ID, const std::string &val1, const std::string &val2, const std::string &val3, const std::string &val4, const std::string &val5) {
	if (MouseDown1) {
		if ((ScaledMouseX() >= x) & (ScaledMouseX() <= x + width + 14) & int(ScaledMouseY() >= y - 8) & int(ScaledMouseY() <= y + 10)) {
			OnSliderID = ID;
		}
	}

	Color(200, 200, 200);
	Rect(x, y, width + 14, 10, 1);
	Rect(x, y - 8, 4, 14, 1); // 1
	Rect(bbInt(float(x + (width >> 2)) + 2.5f), y - 8, 4, 14, 1); // 2
	Rect(x + (width >> 1) + 5, y - 8, 4, 14, 1); // 3
	Rect(bbInt(float(x) + float(width) * 0.75f + 7.5f), y - 8, 4, 14, 1); // 4
	Rect(x + width + 10, y - 8, 4, 14, 1); // 5

	if (ID == OnSliderID) {
		if (ScaledMouseX() <= x + 8) {
			value = 0;
		} else if ((ScaledMouseX() >= x + (width >> 2)) & (ScaledMouseX() <= x + (width >> 2) + 8)) {
			value = 1;
		} else if ((ScaledMouseX() >= x + (width >> 1)) & (ScaledMouseX() <= x + (width >> 1) + 8)) {
			value = 2;
		} else if ((double(ScaledMouseX()) >= float(x) + float(width) * 0.75f) & (double(ScaledMouseX()) <= float(x) + float(width) * 0.75f + 8.0f)) {
			value = 3;
		} else if (ScaledMouseX() >= x + width) {
			value = 4;
		}
		Color(0, 255, 0);
		Rect(x, y, width + 14, 10, 1);
	} else {
		if ((ScaledMouseX() >= x) & (ScaledMouseX() <= x + width + 14) & int(ScaledMouseY() >= y - 8) & int(ScaledMouseY() <= y + 10)) {
			Color(0, 200, 0);
			Rect(x, y, width + 14, 10, 0);
		}
	}

	if (value == 0) {
		DrawImage(BlinkMeterIMG, x, y - 8);
	} else if (value == 1) {
		DrawImage(BlinkMeterIMG, bbInt(float(x + (width >> 2)) + 1.5f), y - 8);
	} else if (value == 2) {
		DrawImage(BlinkMeterIMG, x + (width >> 1) + 3, y - 8);
	} else if (value == 3) {
		DrawImage(BlinkMeterIMG, bbInt(float(x) + float(width) * 0.75f + 4.5f), y - 8);
	} else {
		DrawImage(BlinkMeterIMG, x + width + 6, y - 8);
	}

	Color(170, 170, 170);
	if (value == 0) {
		AAText(x + 2, bbInt(float(y + 10) + MenuScale), val1, 1);
	} else if (value == 1) {
		AAText(bbInt(float(x + (width >> 2)) + 4.5f), bbInt(float(y + 10) + MenuScale), val2, 1);
	} else if (value == 2) {
		AAText(x + (width >> 1) + 7, bbInt(float(y + 10) + MenuScale), val3, 1);
	} else if (value == 3) {
		AAText(bbInt(float(x) + float(width) * 0.75f + 9.5f), bbInt(float(y + 10) + MenuScale), val4, 1);
	} else {
		AAText(x + width + 12, bbInt(float(y + 10) + MenuScale), val5, 1);
	}

	return value;
}

int Slider7(int x, int y, int width, int value, int ID, const std::string &val1, const std::string &val2, const std::string &val3, const std::string &val4, const std::string &val5, const std::string &val6, const std::string &val7) {
	if (MouseDown1) {
		if ((ScaledMouseX() >= x) & (ScaledMouseX() <= x + width + 14) & int(ScaledMouseY() >= y - 8) & int(ScaledMouseY() <= y + 10)) {
			OnSliderID = ID;
		}
	}

	Color(200, 200, 200);
	Rect(x, y, width + 14, 10, 1);
	Rect(x, y - 8, 4, 14, 1); // 1
	Rect(bbInt(float(x) + float(width) * (1.0f / 6.0f) + 10.0f / 6.0f), y - 8, 4, 14, 1); // 2
	Rect(bbInt(float(x) + float(width) * (2.0f / 6.0f) + 20.0f / 6.0f), y - 8, 4, 14, 1); // 3
	Rect(bbInt(float(x) + float(width) * (3.0f / 6.0f) + 30.0f / 6.0f), y - 8, 4, 14, 1); // 4
	Rect(bbInt(float(x) + float(width) * (4.0f / 6.0f) + 40.0f / 6.0f), y - 8, 4, 14, 1); // 5
	Rect(bbInt(float(x) + float(width) * (5.0f / 6.0f) + 50.0f / 6.0f), y - 8, 4, 14, 1); // 6
	Rect(x + width + 10, y - 8, 4, 14, 1); // 7

	if (ID == OnSliderID) {
		if (ScaledMouseX() <= x + 8) {
			value = 0;
		} else if ((double(ScaledMouseX()) >= float(x) + float(width) * (1.0f / 6.0f)) & (double(ScaledMouseX()) <= float(x) + float(width) * (1.0f / 6.0f) + 8.0f)) {
			value = 1;
		} else if ((double(ScaledMouseX()) >= float(x) + float(width) * (2.0f / 6.0f)) & (double(ScaledMouseX()) <= float(x) + float(width) * (2.0f / 6.0f) + 8.0f)) {
			value = 2;
		} else if ((double(ScaledMouseX()) >= float(x) + float(width) * (3.0f / 6.0f)) & (double(ScaledMouseX()) <= float(x) + float(width) * (3.0f / 6.0f) + 8.0f)) {
			value = 3;
		} else if ((double(ScaledMouseX()) >= float(x) + float(width) * (4.0f / 6.0f)) & (double(ScaledMouseX()) <= float(x) + float(width) * (4.0f / 6.0f) + 8.0f)) {
			value = 4;
		} else if ((double(ScaledMouseX()) >= float(x) + float(width) * (5.0f / 6.0f)) & (double(ScaledMouseX()) <= float(x) + float(width) * (5.0f / 6.0f) + 8.0f)) {
			value = 5;
		} else if (ScaledMouseX() >= x + width) {
			value = 6;
		}
		Color(0, 255, 0);
		Rect(x, y, width + 14, 10, 1);
	} else {
		if ((ScaledMouseX() >= x) & (ScaledMouseX() <= x + width + 14) & int(ScaledMouseY() >= y - 8) & int(ScaledMouseY() <= y + 10)) {
			Color(0, 200, 0);
			Rect(x, y, width + 14, 10, 0);
		}
	}

	if (value == 0) {
		DrawImage(BlinkMeterIMG, x, y - 8);
	} else if (value == 1) {
		DrawImage(BlinkMeterIMG, bbInt(float(x) + float(width) * (1.0f / 6.0f) + 1.0f), y - 8);
	} else if (value == 2) {
		DrawImage(BlinkMeterIMG, bbInt(float(x) + float(width) * (2.0f / 6.0f) + 2.0f), y - 8);
	} else if (value == 3) {
		DrawImage(BlinkMeterIMG, bbInt(float(x) + float(width) * (3.0f / 6.0f) + 3.0f), y - 8);
	} else if (value == 4) {
		DrawImage(BlinkMeterIMG, bbInt(float(x) + float(width) * (4.0f / 6.0f) + 4.0f), y - 8);
	} else if (value == 5) {
		DrawImage(BlinkMeterIMG, bbInt(float(x) + float(width) * (5.0f / 6.0f) + 5.0f), y - 8);
	} else {
		DrawImage(BlinkMeterIMG, x + width + 6, y - 8);
	}

	Color(170, 170, 170);
	if (value == 0) {
		AAText(x + 2, bbInt(float(y + 10) + MenuScale), val1, 1);
	} else if (value == 1) {
		AAText(bbInt(float(x) + float(width) * (1.0f / 6.0f) + 2.0f + 10.0f / 6.0f), bbInt(float(y + 10) + MenuScale), val2, 1);
	} else if (value == 2) {
		AAText(bbInt(float(x) + float(width) * (2.0f / 6.0f) + 2.0f + 10.0f / 6.0f * 2.0f), bbInt(float(y + 10) + MenuScale), val3, 1);
	} else if (value == 3) {
		AAText(bbInt(float(x) + float(width) * (3.0f / 6.0f) + 2.0f + 10.0f / 6.0f * 3.0f), bbInt(float(y + 10) + MenuScale), val4, 1);
	} else if (value == 4) {
		AAText(bbInt(float(x) + float(width) * (4.0f / 6.0f) + 2.0f + 10.0f / 6.0f * 4.0f), bbInt(float(y + 10) + MenuScale), val5, 1);
	} else if (value == 5) {
		AAText(bbInt(float(x) + float(width) * (5.0f / 6.0f) + 2.0f + 10.0f / 6.0f * 5.0f), bbInt(float(y + 10) + MenuScale), val6, 1);
	} else {
		AAText(x + width + 12, bbInt(float(y + 10) + MenuScale), val7, 1);
	}

	return value;
}

int OnBar;
float ScrollBarY;
float ScrollMenuHeight;

float DrawScrollBar(int x, int y, int width, int height, int barx, int bary, int barwidth, int barheight, float bar, int dir) {
	// 0 = vaakasuuntainen, 1 = pystysuuntainen

	int MouseSpeedX = MouseXSpeed();
	int MouseSpeedY = MouseYSpeed();

	Color(0, 0, 0);
	// Rect(x, y, width, height)
	Button(barx, bary, barwidth, barheight, "");

	if (dir == 0) { // vaakasuunnassa
		if (height > 10) {
			Color(250, 250, 250);
			Rect(barx + (barwidth >> 1), bbInt(float(bary) + 5.0f * MenuScale), bbInt(2.0f * MenuScale), barheight - 10);
			Rect(bbInt(float(barx + (barwidth >> 1)) - 3.0f * MenuScale), bbInt(float(bary) + 5.0f * MenuScale), bbInt(2.0f * MenuScale), barheight - 10);
			Rect(bbInt(float(barx + (barwidth >> 1)) + 3.0f * MenuScale), bbInt(float(bary) + 5.0f * MenuScale), bbInt(2.0f * MenuScale), barheight - 10);
		}
	} else { // pystysuunnassa
		if (width > 10) {
			Color(250, 250, 250);
			Rect(bbInt(float(barx) + 4.0f * MenuScale), bary + (barheight >> 1), bbInt(float(barwidth) - 10.0f * MenuScale), bbInt(2.0f * MenuScale));
			Rect(bbInt(float(barx) + 4.0f * MenuScale), bbInt(float(bary + (barheight >> 1)) - 3.0f * MenuScale), bbInt(float(barwidth) - 10.0f * MenuScale), bbInt(2.0f * MenuScale));
			Rect(bbInt(float(barx) + 4.0f * MenuScale), bbInt(float(bary + (barheight >> 1)) + 3.0f * MenuScale), bbInt(float(barwidth) - 10.0f * MenuScale), bbInt(2.0f * MenuScale));
		}
	}

	if ((MouseX() > barx) & (MouseX() < barx + barwidth)) {
		if ((MouseY() > bary) & (MouseY() < bary + barheight)) {
			OnBar = 1;
		} else {
			if (!MouseDown1) {
				OnBar = 0;
			}
		}
	} else {
		if (!MouseDown1) {
			OnBar = 0;
		}
	}

	if (MouseDown1) {
		if (OnBar) {
			if (dir == 0) {
				return Min(Max(bar + float(MouseSpeedX) / float(width - barwidth), 0.0f), 1.0f);
			} else {
				return Min(Max(bar + float(MouseSpeedY) / float(height - barheight), 0.0f), 1.0f);
			}
		}
	}

	return bar;
}

int Button(int x, int y, int width, int height, std::string txt, int disabled) {
	int Pushed = 0;

	Color(50, 50, 50);
	if (!disabled) {
		if ((MouseX() > x) & (MouseX() < x + width)) {
			if ((MouseY() > y) & (MouseY() < y + height)) {
				if (MouseDown1) {
					Pushed = 1;
					Color(30, 30, 30);
				} else {
					Color(bbInt(Min(50.0f * 1.2f, 255.0f)), bbInt(Min(50.0f * 1.2f, 255.0f)), bbInt(Min(50.0f * 1.2f, 255.0f)));
				}
			}
		}
	}

	if (Pushed) {
		Rect(x, y, width, height);
		Color(133, 130, 125);
		Rect(bbInt(float(x) + 1.0f * MenuScale), bbInt(float(y) + 1.0f * MenuScale), bbInt(float(width) - 1.0f * MenuScale), bbInt(float(height) - 1.0f * MenuScale), 0);
		Color(10, 10, 10);
		Rect(x, y, width, height, 0);
		Color(250, 250, 250);
		Line(x, bbInt(float(y + height) - 1.0f * MenuScale), bbInt(float(x + width) - 1.0f * MenuScale), bbInt(float(y + height) - 1.0f * MenuScale));
		Line(bbInt(float(x + width) - 1.0f * MenuScale), y, bbInt(float(x + width) - 1.0f * MenuScale), bbInt(float(y + height) - 1.0f * MenuScale));
	} else {
		Rect(x, y, width, height);
		Color(133, 130, 125);
		Rect(x, y, bbInt(float(width) - 1.0f * MenuScale), bbInt(float(height) - 1.0f * MenuScale), 0);
		Color(250, 250, 250);
		Rect(x, y, width, height, 0);
		Color(10, 10, 10);
		Line(x, y + height - 1, x + width - 1, y + height - 1);
		Line(x + width - 1, y, x + width - 1, y + height - 1);
	}

	Color(255, 255, 255);
	if (disabled) Color(70, 70, 70);
	Text(x + (width >> 1), bbInt(float(y + (height >> 1)) - 1.0f * MenuScale), txt, 1, 1);

	Color(0, 0, 0);

	if (Pushed & MouseHit1) {
		PlaySound_Strict(ButtonSFX);
		return 1;
	}
	return 0;
}

// ~IDEal Editor Parameters:
// ~F#33#499#4AB#4B5#4E8#5C3#5D6#5F3#5FA#615#629#64A#662#693#6C4#6EA#710#72D#73E#756
// ~F#764#787#79F#7A8#7D9#7ED#821#867#8A9
// ~C#Blitz3D

// Top-level statements of Menu.bb, in program order.
void bbInclude_Menu() {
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
