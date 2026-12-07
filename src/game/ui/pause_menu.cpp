#include "game.h"

void DrawMenu() {
	int i = 0, key = 0, z = 0;
	bbRef<AAFont> font;
	bbRef<Room> r;
	CatchErrors("Uncaught (DrawMenu)");

	int x = 0, y = 0, width = 0, height = 0;
	if (api_GetFocus() == 0) { // Game is out of focus -> pause the game
		if (!Using294) {
			MenuOpen = 1;
			PauseSounds();
		}
		Delay(1000); // Reduce the CPU take while game is not in focus
	}
	if (MenuOpen) {
		// DebugLog AchievementsMenu+"|"+OptionsMenu+"|"+QuitMSG

		if (PlayerRoom->roomTemplate->Name != "exit1" && PlayerRoom->roomTemplate->Name != "gatea") {
			if (bbEq(StopHidingTimer, 0.0f)) {
				if ((EntityDistance(Curr173->Collider, Collider) < 4.0f) | (EntityDistance(Curr106->Collider, Collider) < 4.0f)) {
					StopHidingTimer = 1.0f;
				}
			} else if (StopHidingTimer < 40.0f) {
				if (KillTimer >= 0.0f) {
					StopHidingTimer += FPSfactor2; // FPSfactor is 0 while the menu is open

					if (StopHidingTimer >= 40.0f) {
						PlaySound_Strict(HorrorSFX(15));
						Msg = "STOP HIDING";
						MsgTimer = 420.0f;
						MenuOpen = 0;
						ResumeSounds(); // as the Resume button does
						MouseXSpeed();
						MouseYSpeed();
						MouseZSpeed();
						mouse_x_speed_1 = 0.0f;
						mouse_y_speed_1 = 0.0f;
						return;
					}
				}
			}
		}

		InvOpen = 0;

		width = ImageWidth(PauseMenuIMG);
		height = ImageHeight(PauseMenuIMG);
		x = (GraphicWidth >> 1) - (width >> 1);
		y = (GraphicHeight >> 1) - (height >> 1);

		DrawImage(PauseMenuIMG, x, y);

		Color(255, 255, 255);

		x = bbInt(float(x) + 132.0f * MenuScale);
		y = bbInt(float(y) + 122.0f * MenuScale);

		if (!MouseDown1) {
			OnSliderID = 0;
		}

		if (AchievementsMenu > 0) {
			AASetFont(Font2);
			AAText(x, bbInt(float(y) - 77.0f * MenuScale), "ACHIEVEMENTS", 0, 1);
			AASetFont(Font1);
		} else if (OptionsMenu > 0) {
			AASetFont(Font2);
			AAText(x, bbInt(float(y) - 77.0f * MenuScale), "OPTIONS", 0, 1);
			AASetFont(Font1);
		} else if (QuitMSG > 0) {
			AASetFont(Font2);
			AAText(x, bbInt(float(y) - 77.0f * MenuScale), "QUIT?", 0, 1);
			AASetFont(Font1);
		} else if (KillTimer >= 0.0f) {
			AASetFont(Font2);
			AAText(x, bbInt(float(y) - 77.0f * MenuScale), "PAUSED", 0, 1);
			AASetFont(Font1);
		} else {
			AASetFont(Font2);
			AAText(x, bbInt(float(y) - 77.0f * MenuScale), "YOU DIED", 0, 1);
			AASetFont(Font1);
		}

		int AchvXIMG = bbInt(float(x) + 22.0f * MenuScale);
		float scale = float(GraphicHeight) / 768.0f;
		int SeparationConst = bbInt(76.0f * scale);
		int imgsize = 64;

		if (AchievementsMenu <= 0 && OptionsMenu <= 0 && QuitMSG <= 0) {
			AASetFont(Font1);
			AAText(x, y, "Difficulty: " + SelectedDifficulty->name);
			AAText(x, bbInt(float(y) + 20.0f * MenuScale), "Save: " + CurrSave);
			AAText(x, bbInt(float(y) + 40.0f * MenuScale), "Map seed: " + RandomSeed);
		} else if (AchievementsMenu <= 0 && OptionsMenu > 0 && QuitMSG <= 0 && KillTimer >= 0.0f) {
			if (DrawButton(bbInt(float(x) + 101.0f * MenuScale), bbInt(float(y) + 390.0f * MenuScale), bbInt(230.0f * MenuScale), bbInt(60.0f * MenuScale), "Back")) {
				AchievementsMenu = 0;
				OptionsMenu = 0;
				QuitMSG = 0;
				MouseHit1 = 0;
				SaveOptionsINI();

				AntiAlias(Opt_AntiAlias);
				TextureLodBias(TextureFloat);
			}

			Color(0, 255, 0);
			if (OptionsMenu == 1) {
				Rect(bbInt(float(x) - 10.0f * MenuScale), bbInt(float(y) - 5.0f * MenuScale), bbInt(110.0f * MenuScale), bbInt(40.0f * MenuScale), 1);
			} else if (OptionsMenu == 2) {
				Rect(bbInt(float(x) + 100.0f * MenuScale), bbInt(float(y) - 5.0f * MenuScale), bbInt(110.0f * MenuScale), bbInt(40.0f * MenuScale), 1);
			} else if (OptionsMenu == 3) {
				Rect(bbInt(float(x) + 210.0f * MenuScale), bbInt(float(y) - 5.0f * MenuScale), bbInt(110.0f * MenuScale), bbInt(40.0f * MenuScale), 1);
			} else if (OptionsMenu == 4) {
				Rect(bbInt(float(x) + 320.0f * MenuScale), bbInt(float(y) - 5.0f * MenuScale), bbInt(110.0f * MenuScale), bbInt(40.0f * MenuScale), 1);
			}

			if (DrawButton(bbInt(float(x) - 5.0f * MenuScale), y, bbInt(100.0f * MenuScale), bbInt(30.0f * MenuScale), "GRAPHICS", 0)) OptionsMenu = 1;
			if (DrawButton(bbInt(float(x) + 105.0f * MenuScale), y, bbInt(100.0f * MenuScale), bbInt(30.0f * MenuScale), "AUDIO", 0)) OptionsMenu = 2;
			if (DrawButton(bbInt(float(x) + 215.0f * MenuScale), y, bbInt(100.0f * MenuScale), bbInt(30.0f * MenuScale), "CONTROLS", 0)) OptionsMenu = 3;
			if (DrawButton(bbInt(float(x) + 325.0f * MenuScale), y, bbInt(100.0f * MenuScale), bbInt(30.0f * MenuScale), "ADVANCED", 0)) OptionsMenu = 4;

			float tx = float((GraphicWidth >> 1) + (width >> 1));
			float ty = float(y);
			float tw = 400.0f * MenuScale;
			float th = 150.0f * MenuScale;

			Color(255, 255, 255);
			switch (OptionsMenu) {
				case 1: { // Graphics
					AASetFont(Font1);
					y = bbInt(float(y) + 50.0f * MenuScale);

					Color(100, 100, 100);
					AAText(x, y, "Enable bump mapping:");
					BumpEnabled = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), BumpEnabled, 1);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale)) & int(OnSliderID == 0)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "bump");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "VSync:");
					Vsync = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), Vsync);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale)) & int(OnSliderID == 0)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "vsync");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Anti-aliasing:");
					Opt_AntiAlias = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), Opt_AntiAlias);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale)) & int(OnSliderID == 0)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "antialias");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Enable room lights:");
					EnableRoomLights = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), EnableRoomLights);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale)) & int(OnSliderID == 0)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "roomlights");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					ScreenGamma = SlideBar(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + 6.0f * MenuScale), bbInt(100.0f * MenuScale), ScreenGamma * 50.0f) / 50.0f;
					Color(255, 255, 255);
					AAText(x, y, "Screen gamma");
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + 6.0f * MenuScale), bbInt(100.0f * MenuScale + 14.0f), 20) & int(OnSliderID == 0)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "gamma", ScreenGamma);
					}

					// y = y + 50*MenuScale

					y = bbInt(float(y) + 50.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Particle amount:");
					ParticleAmount = Slider3(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + 6.0f * MenuScale), bbInt(100.0f * MenuScale), ParticleAmount, 2, "MINIMAL", "REDUCED", "FULL");
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) - 6.0f * MenuScale), bbInt(100.0f * MenuScale + 14.0f), 20) & int(OnSliderID == 0) || OnSliderID == 2) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "particleamount", float(ParticleAmount));
					}

					y = bbInt(float(y) + 50.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Texture LOD Bias:");
					TextureDetails = Slider5(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + 6.0f * MenuScale), bbInt(100.0f * MenuScale), TextureDetails, 3, "0.8", "0.4", "0.0", "-0.4", "-0.8");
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
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) - 6.0f * MenuScale), bbInt(100.0f * MenuScale + 14.0f), 20) & int(OnSliderID == 0) || OnSliderID == 3) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th + 100.0f * MenuScale), "texquality");
					}

					y = bbInt(float(y) + 50.0f * MenuScale);
					Color(100, 100, 100);
					AAText(x, y, "Save textures in the VRAM:");
					EnableVRam = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), EnableVRam, 1);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale)) & int(OnSliderID == 0)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "vram");
					}

					break;
				}
				case 2: { // Audio
					AASetFont(Font1);
					y = bbInt(float(y) + 50.0f * MenuScale);

					MusicVolume = SlideBar(bbInt(float(x) + 250.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(100.0f * MenuScale), MusicVolume * 100.0f) / 100.0f;
					Color(255, 255, 255);
					AAText(x, y, "Music volume:");
					if (MouseOn(bbInt(float(x) + 250.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(100.0f * MenuScale + 14.0f), 20)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "musicvol", MusicVolume);
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					PrevSFXVolume = SlideBar(bbInt(float(x) + 250.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(100.0f * MenuScale), PrevSFXVolume * 100.0f) / 100.0f;
					if (!DeafPlayer) SFXVolume = PrevSFXVolume;
					Color(255, 255, 255);
					AAText(x, y, "Sound volume:");
					if (MouseOn(bbInt(float(x) + 250.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(100.0f * MenuScale + 14.0f), 20)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "soundvol", PrevSFXVolume);
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(100, 100, 100);
					AAText(x, y, "Sound auto-release:");
					EnableSFXRelease = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), EnableSFXRelease, 1);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th + 220.0f * MenuScale), "sfxautorelease");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(100, 100, 100);
					AAText(x, y, "Enable user tracks:");
					EnableUserTracks = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), EnableUserTracks, 1);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "usertrack");
					}

					if (EnableUserTracks) {
						y = bbInt(float(y) + 30.0f * MenuScale);
						Color(255, 255, 255);
						AAText(x, y, "User track mode:");
						UserTrackMode = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), UserTrackMode);
						if (UserTrackMode) {
							AAText(x, bbInt(float(y) + 20.0f * MenuScale), "Repeat");
						} else {
							AAText(x, bbInt(float(y) + 20.0f * MenuScale), "Random");
						}
						if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
							DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "usertrackmode");
						}
						// DrawButton(x, y + 30 * MenuScale, 190 * MenuScale, 25 * MenuScale, "Scan for User Tracks",False)
						// If MouseOn(x,y+30*MenuScale,190*MenuScale,25*MenuScale)
						//	DrawOptionsTooltip(tx,ty,tw,th,"usertrackscan")
						// EndIf
					}
					break;
				}
				case 3: { // Controls
					AASetFont(Font1);
					y = bbInt(float(y) + 50.0f * MenuScale);

					MouseSens = SlideBar(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(100.0f * MenuScale), (MouseSens + 0.5f) * 100.0f) / 100.0f - 0.5f;
					Color(255, 255, 255);
					AAText(x, y, "Mouse sensitivity:");
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(100.0f * MenuScale + 14.0f), 20)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "mousesensitivity", MouseSens);
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Invert mouse Y-axis:");
					InvertMouse = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), InvertMouse);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "mouseinvert");
					}

					y = bbInt(float(y) + 40.0f * MenuScale);

					MouseSmooth = SlideBar(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(100.0f * MenuScale), MouseSmooth * 50.0f) / 50.0f;
					Color(255, 255, 255);
					AAText(x, y, "Mouse smoothing:");
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(100.0f * MenuScale + 14.0f), 20)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "mousesmoothing", MouseSmooth);
					}

					Color(255, 255, 255);

					y = bbInt(float(y) + 30.0f * MenuScale);
					AAText(x, y, "Control configuration:");
					y = bbInt(float(y) + 10.0f * MenuScale);

					AAText(x, bbInt(float(y) + 20.0f * MenuScale), "Move Forward");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 20.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_UP), 255.0f))), 5);
					AAText(x, bbInt(float(y) + 40.0f * MenuScale), "Strafe Left");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 40.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_LEFT), 255.0f))), 3);
					AAText(x, bbInt(float(y) + 60.0f * MenuScale), "Move Backward");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 60.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_DOWN), 255.0f))), 6);
					AAText(x, bbInt(float(y) + 80.0f * MenuScale), "Strafe Right");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 80.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_RIGHT), 255.0f))), 4);

					AAText(x, bbInt(float(y) + 100.0f * MenuScale), "Manual Blink");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 100.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_BLINK), 255.0f))), 7);
					AAText(x, bbInt(float(y) + 120.0f * MenuScale), "Sprint");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 120.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_SPRINT), 255.0f))), 8);
					AAText(x, bbInt(float(y) + 140.0f * MenuScale), "Open/Close Inventory");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 140.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_INV), 255.0f))), 9);
					AAText(x, bbInt(float(y) + 160.0f * MenuScale), "Crouch");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 160.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_CROUCH), 255.0f))), 10);
					AAText(x, bbInt(float(y) + 180.0f * MenuScale), "Quick Save");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 180.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_SAVE), 255.0f))), 11);
					AAText(x, bbInt(float(y) + 200.0f * MenuScale), "Open/Close Console");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 200.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_CONSOLE), 255.0f))), 12);

					if (MouseOn(x, y, bbInt(300.0f * MenuScale), bbInt(220.0f * MenuScale))) {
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
					break;
				}
				case 4: { // Advanced
					AASetFont(Font1);
					y = bbInt(float(y) + 50.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Show HUD:");
					HUDenabled = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), HUDenabled);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "hud");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Enable console:");
					CanOpenConsole = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), CanOpenConsole);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "consoleenable");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Open console on error:");
					ConsoleOpening = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), ConsoleOpening);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "consoleerror");
					}

					y = bbInt(float(y) + 50.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Achievement popups:");
					AchvMSGenabled = DrawTick(bbInt(float(x) + 270.0f * MenuScale), y, AchvMSGenabled);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "achpopup");
					}

					y = bbInt(float(y) + 50.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Show FPS:");
					ShowFPS = DrawTick(bbInt(float(x) + 270.0f * MenuScale), y, ShowFPS);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "showfps");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Framelimit:");

					Color(255, 255, 255);
					if (DrawTick(bbInt(float(x) + 270.0f * MenuScale), y, CurrFrameLimit > 0.0f)) {
						// CurrFrameLimit# = (SlideBar(x + 150*MenuScale, y+30*MenuScale, 100*MenuScale, CurrFrameLimit#*50.0)/50.0)
						// CurrFrameLimit = Max(CurrFrameLimit, 0.1)
						// Framelimit% = CurrFrameLimit#*100.0
						CurrFrameLimit = SlideBar(bbInt(float(x) + 150.0f * MenuScale), bbInt(float(y) + 30.0f * MenuScale), bbInt(100.0f * MenuScale), CurrFrameLimit * 99.0f) / 99.0f;
						CurrFrameLimit = Max(CurrFrameLimit, 0.01f);
						Framelimit = bbInt(19.0f + CurrFrameLimit * 100.0f);
						Color(255, 255, 0);
						AAText(bbInt(float(x) + 5.0f * MenuScale), bbInt(float(y) + 25.0f * MenuScale), bbStr(Framelimit) + " FPS");
					} else {
						CurrFrameLimit = 0.0f;
						Framelimit = 0;
					}
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "framelimit", float(Framelimit));
					}
					if (MouseOn(bbInt(float(x) + 150.0f * MenuScale), bbInt(float(y) + 30.0f * MenuScale), bbInt(100.0f * MenuScale + 14.0f), 20)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "framelimit", float(Framelimit));
					}

					y = bbInt(float(y) + 80.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Antialiased text:");
					AATextEnable = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), AATextEnable);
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
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "antialiastext");
					}
					break;
				}
			}
		} else if (AchievementsMenu <= 0 && OptionsMenu <= 0 && QuitMSG > 0 && KillTimer >= 0.0f) {
			int QuitButton = 60;
			if (SelectedDifficulty->saveType == SAVEONQUIT || SelectedDifficulty->saveType == SAVEANYWHERE) {
				std::string RN = PlayerRoom->roomTemplate->Name;
				int AbleToSave = 1;
				if (RN == "173" || RN == "exit1" || RN == "gatea") AbleToSave = 0;
				if (!CanSave) AbleToSave = 0;
				if (AbleToSave) {
					QuitButton = 140;
					if (DrawButton(x, bbInt(float(y) + 60.0f * MenuScale), bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "Save & Quit")) {
						DropSpeed = 0.0f;
						SaveGame(SavePath + CurrSave + "\\");
						resetSession();
						MenuOpen = 0;
						MainMenuOpen = 1;
						MainMenuTab = 0;
						CurrSave = "";
						FlushKeys();
					}
				}
			}

			if (DrawButton(x, bbInt(float(y) + float(QuitButton) * MenuScale), bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "Quit")) {
				resetSession();
				MenuOpen = 0;
				MainMenuOpen = 1;
				MainMenuTab = 0;
				CurrSave = "";
				FlushKeys();
			}

			if (DrawButton(bbInt(float(x) + 101.0f * MenuScale), bbInt(float(y) + 344.0f * MenuScale), bbInt(230.0f * MenuScale), bbInt(60.0f * MenuScale), "Back")) {
				AchievementsMenu = 0;
				OptionsMenu = 0;
				QuitMSG = 0;
				MouseHit1 = 0;
			}
		} else {
			if (DrawButton(bbInt(float(x) + 101.0f * MenuScale), bbInt(float(y) + 344.0f * MenuScale), bbInt(230.0f * MenuScale), bbInt(60.0f * MenuScale), "Back")) {
				AchievementsMenu = 0;
				OptionsMenu = 0;
				QuitMSG = 0;
				MouseHit1 = 0;
			}

			if (AchievementsMenu > 0) {
				// DebugLog AchievementsMenu
				const int achievementsPage = AchievementsMenu; // the page before the buttons below change it
				if (double(AchievementsMenu) <= Floor(float(kBaseAchievementCount - 1) / 12.0f)) {
					if (DrawButton(bbInt(float(x) + 341.0f * MenuScale), bbInt(float(y) + 344.0f * MenuScale), bbInt(50.0f * MenuScale), bbInt(60.0f * MenuScale), ">")) {
						AchievementsMenu++;
					}
				}
				if (AchievementsMenu > 1) {
					if (DrawButton(bbInt(float(x) + 41.0f * MenuScale), bbInt(float(y) + 344.0f * MenuScale), bbInt(50.0f * MenuScale), bbInt(60.0f * MenuScale), "<")) {
						AchievementsMenu--;
					}
				}

				for (i = 0; i <= 11; i++) {
					if (i + (AchievementsMenu - 1) * 12 < kBaseAchievementCount) {
						DrawAchvIMG(AchvXIMG, bbInt(float(y) + float((i >> 2) * 120) * MenuScale), i + (AchievementsMenu - 1) * 12);
					} else {
						break;
					}
				}

				for (i = 0; i <= 11; i++) {
					if (i + (AchievementsMenu - 1) * 12 < kBaseAchievementCount) {
						if (MouseOn(AchvXIMG + i % 4 * SeparationConst, bbInt(float(y) + float((i >> 2) * 120) * MenuScale), bbInt(64.0f * scale), bbInt(64.0f * scale))) {
							AchievementTooltip(i + (AchievementsMenu - 1) * 12);
							break;
						}
					} else {
						break;
					}
				}
				drawModAchievementPages(achievementsPage, x, y, AchvXIMG, SeparationConst, scale);
			}
		}

		y += 10;

		if (AchievementsMenu <= 0 && OptionsMenu <= 0 && QuitMSG <= 0) {
			if (KillTimer >= 0.0f) {
				y = bbInt(float(y) + 72.0f * MenuScale);

				if (DrawButton(x, y, bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "Resume", 1, 1)) {
					MenuOpen = 0;
					ResumeSounds();
					MouseXSpeed();
					MouseYSpeed();
					MouseZSpeed();
					mouse_x_speed_1 = 0.0f;
					mouse_y_speed_1 = 0.0f;
				}

				y = bbInt(float(y) + 75.0f * MenuScale);
				if (!SelectedDifficulty->permaDeath) {
					if (GameSaved) {
						if (DrawButton(x, y, bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "Load Game")) {
							DrawLoading(0);

							MenuOpen = 0;
							LoadGameQuick(SavePath + CurrSave + "\\");

							MoveMouse(viewport_center_x, viewport_center_y);
							AASetFont(Font1);
							HidePointer();

							FlushKeys();
							FlushMouse();
							Playable = 1;

							UpdateRooms();

							for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
								x = bbInt(bbAbs(EntityX(Collider) - EntityX(r->obj)));
								z = bbInt(bbAbs(EntityZ(Collider) - EntityZ(r->obj)));

								if (double(x) < 12.0f && double(z) < 12.0f) {
									MapFound(bbInt(Floor(EntityX(r->obj) / 8.0f)), bbInt(Floor(EntityZ(r->obj) / 8.0f))) = bbInt(Max(float(MapFound(bbInt(Floor(EntityX(r->obj) / 8.0f)), bbInt(Floor(EntityZ(r->obj) / 8.0f)))), 1.0f));
									if (double(x) < 4.0f && double(z) < 4.0f) {
										if (bbAbs(EntityY(Collider) - EntityY(r->obj)) < 1.5f) PlayerRoom = r;
										MapFound(bbInt(Floor(EntityX(r->obj) / 8.0f)), bbInt(Floor(EntityZ(r->obj) / 8.0f))) = 1;
									}
								}
							}

							DrawLoading(100);

							DropSpeed = 0.0f;

							UpdateWorld(0.0f);

							PrevTime = MilliSecs();
							FPSfactor = 0.0f;

							ResetInput();
						}
					} else {
						DrawFrame(x, y, bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale));
						Color(100, 100, 100);
						AASetFont(Font2);
						AAText(bbInt(float(x) + 390.0f * MenuScale / 2.0f), bbInt(float(y) + 60.0f * MenuScale / 2.0f), "Load Game", 1, 1);
					}
					y = bbInt(float(y) + 75.0f * MenuScale);
				}

				if (DrawButton(x, y, bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "Achievements")) AchievementsMenu = 1;
				y = bbInt(float(y) + 75.0f * MenuScale);
				if (DrawButton(x, y, bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "Options")) OptionsMenu = 1;
				y = bbInt(float(y) + 75.0f * MenuScale);
			} else {
				y = bbInt(float(y) + 104.0f * MenuScale);
				if (GameSaved & int(!SelectedDifficulty->permaDeath)) {
					if (DrawButton(x, y, bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "Load Game")) {
						DrawLoading(0);

						MenuOpen = 0;
						LoadGameQuick(SavePath + CurrSave + "\\");

						MoveMouse(viewport_center_x, viewport_center_y);
						AASetFont(Font1);
						HidePointer();

						FlushKeys();
						FlushMouse();
						Playable = 1;

						UpdateRooms();

						for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
							x = bbInt(bbAbs(EntityX(Collider) - EntityX(r->obj)));
							z = bbInt(bbAbs(EntityZ(Collider) - EntityZ(r->obj)));

							if (double(x) < 12.0f && double(z) < 12.0f) {
								MapFound(bbInt(Floor(EntityX(r->obj) / 8.0f)), bbInt(Floor(EntityZ(r->obj) / 8.0f))) = bbInt(Max(float(MapFound(bbInt(Floor(EntityX(r->obj) / 8.0f)), bbInt(Floor(EntityZ(r->obj) / 8.0f)))), 1.0f));
								if (double(x) < 4.0f && double(z) < 4.0f) {
									if (bbAbs(EntityY(Collider) - EntityY(r->obj)) < 1.5f) PlayerRoom = r;
									MapFound(bbInt(Floor(EntityX(r->obj) / 8.0f)), bbInt(Floor(EntityZ(r->obj) / 8.0f))) = 1;
								}
							}
						}

						DrawLoading(100);

						DropSpeed = 0.0f;

						UpdateWorld(0.0f);

						PrevTime = MilliSecs();
						FPSfactor = 0.0f;

						ResetInput();
					}
				} else {
					DrawButton(x, y, bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "");
					Color(50, 50, 50);
					AAText(bbInt(float(x) + 185.0f * MenuScale), bbInt(float(y) + 30.0f * MenuScale), "Load Game", 1, 1);
				}
				if (DrawButton(x, bbInt(float(y) + 80.0f * MenuScale), bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "Quit to Menu")) {
					resetSession();
					MenuOpen = 0;
					MainMenuOpen = 1;
					MainMenuTab = 0;
					CurrSave = "";
					FlushKeys();
				}
				y = bbInt(float(y) + 80.0f * MenuScale);
			}

			if (KillTimer >= 0.0f && !MainMenuOpen) {
				if (DrawButton(x, y, bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "Quit")) {
					QuitMSG = 1;
				}
			}

			AASetFont(Font1);
			if (KillTimer < 0.0f) RowText(DeathMSG, x, bbInt(float(y) + 80.0f * MenuScale), bbInt(390.0f * MenuScale), bbInt(600.0f * MenuScale));
		}

		if (Fullscreen) DrawImage(CursorIMG, ScaledMouseX(), ScaledMouseY());

	} else if (StopHidingTimer < 40.0f) {
		StopHidingTimer = 0.0f; // only a pause that began near 173 or 106 counts
	}

	AASetFont(Font1);

	CatchErrors("DrawMenu");
}
