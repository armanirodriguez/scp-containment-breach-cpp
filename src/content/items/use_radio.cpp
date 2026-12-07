#include "game.h"
#include "content/register_base.h"

// Item use hooks (docs/ARCHITECTURE.md 7.7): the radios and the battery.
// extract.py moves them here from the selected-item chain of DrawGUI (ui/hud.cpp) with
// tools/refactor/jobs/M29/use_radio.json. Each handler is the body of its branch, token for token.

static UseResult useBattery(core::Ref<Item> &item, Game &g, HudScratch &s) {
	// InvOpen = True
	return UseResult::Next;
}

static UseResult useRadio(core::Ref<Item> &item, Game &g, HudScratch &s) {
	int &temp = s.temp;
	int &x = s.x;
	int &y = s.y;
	int &i = s.i;
	std::string &strtemp = s.strtemp;
	if (SelectedItem->state <= 100.0f) SelectedItem->state = Max(0.0f, SelectedItem->state - FPSfactor * 0.004f);

	if (SelectedItem->itemtemplate->img == 0) {
		SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);
		MaskImage(SelectedItem->itemtemplate->img, 255, 0, 255);
	}

	// radiostate(5) = has the "use the number keys" -message been shown yet (true/false)
	// radiostate(6) = a timer for the "code channel"
	// RadioState(7) = another timer for the "code channel"

	if (bbEq(RadioState(5), 0.0f)) {
		Msg = "Use the numbered keys 1 through 5 to cycle between various channels.";
		MsgTimer = 350.0f;
		RadioState(5) = 1.0f;
		RadioState(0) = -1.0f;
	}

	strtemp = "";

	x = GraphicWidth - ImageWidth(SelectedItem->itemtemplate->img); // + 120
	y = GraphicHeight - ImageHeight(SelectedItem->itemtemplate->img); // - 30

	DrawImage(SelectedItem->itemtemplate->img, x, y);

	if (SelectedItem->state > 0.0f) {
		if (PlayerRoom->roomTemplate->Name == "pocketdimension" || CoffinDistance < 4.0f) {
			ResumeChannel(RadioCHN(5));
			if (ChannelPlaying(RadioCHN(5)) == 0) RadioCHN(5) = PlaySound_Strict(RadioStatic);
		} else {
			switch (bbInt(SelectedItem->state2)) {
				case 0: { // randomkanava
					ResumeChannel(RadioCHN(0));
					strtemp = "        USER TRACK PLAYER - ";
					if (!EnableUserTracks) {
						if (ChannelPlaying(RadioCHN(0)) == 0) RadioCHN(0) = PlaySound_Strict(RadioStatic);
						strtemp += "NOT ENABLED     ";
					} else if (UserTrackMusicAmount < 1) {
						if (ChannelPlaying(RadioCHN(0)) == 0) RadioCHN(0) = PlaySound_Strict(RadioStatic);
						strtemp += "NO TRACKS FOUND     ";
					} else {
						if (!ChannelPlaying(RadioCHN(0))) {
							if (!UserTrackFlag) {
								if (UserTrackMode) {
									if (RadioState(0) < double(UserTrackMusicAmount - 1)) {
										RadioState(0) += 1.0f;
									} else {
										RadioState(0) = 0.0f;
									}
									UserTrackFlag = 1;
								} else {
									RadioState(0) = float(Rand(0, UserTrackMusicAmount - 1));
								}
							}
							if (CurrUserTrack != 0) {
								FreeSound_Strict(CurrUserTrack);
								CurrUserTrack = 0;
							}
							CurrUserTrack = LoadSound_Strict("SFX\\Radio\\UserTracks\\" + UserTrackName(bbInt(RadioState(0))));
							RadioCHN(0) = PlaySound_Strict(CurrUserTrack);
							DebugLog("CurrTrack: " + bbStr(RadioState(0)));
							DebugLog(UserTrackName(bbInt(RadioState(0))));
						} else {
							strtemp = strtemp + Upper(UserTrackName(bbInt(RadioState(0)))) + "          ";
							UserTrackFlag = 0;
						}

						if (KeyHit(2)) {
							PlaySound_Strict(RadioSquelch);
							if (!UserTrackFlag) {
								if (UserTrackMode) {
									if (RadioState(0) < double(UserTrackMusicAmount - 1)) {
										RadioState(0) += 1.0f;
									} else {
										RadioState(0) = 0.0f;
									}
									UserTrackFlag = 1;
								} else {
									RadioState(0) = float(Rand(0, UserTrackMusicAmount - 1));
								}
							}
							if (CurrUserTrack != 0) {
								FreeSound_Strict(CurrUserTrack);
								CurrUserTrack = 0;
							}
							CurrUserTrack = LoadSound_Strict("SFX\\Radio\\UserTracks\\" + UserTrackName(bbInt(RadioState(0))));
							RadioCHN(0) = PlaySound_Strict(CurrUserTrack);
							DebugLog("CurrTrack: " + bbStr(RadioState(0)));
							DebugLog(UserTrackName(bbInt(RadioState(0))));
						}
					}
					break;
				}
				case 1: { // halytyskanava
					DebugLog(bbStr(RadioState(1)));

					ResumeChannel(RadioCHN(1));
					strtemp = "        WARNING - CONTAINMENT BREACH          ";
					if (ChannelPlaying(RadioCHN(1)) == 0) {
						if (RadioState(1) >= 5.0f) {
							RadioCHN(1) = PlaySound_Strict(RadioSFX(1, 1));
							RadioState(1) = 0.0f;
						} else {
							RadioState(1) += 1.0f;
							RadioCHN(1) = PlaySound_Strict(RadioSFX(1, 0));
						}
					}

					break;
				}
				case 2: { // scp-radio
					ResumeChannel(RadioCHN(2));
					strtemp = "        SCP Foundation On-Site Radio          ";
					if (ChannelPlaying(RadioCHN(2)) == 0) {
						RadioState(2) += 1.0f;
						if (bbEq(RadioState(2), 17.0f)) RadioState(2) = 1.0f;
						if (bbEq(Floor(RadioState(2) / 2.0f), Ceil(RadioState(2) / 2.0f))) { // parillinen, soitetaan normiviesti
							RadioCHN(2) = PlaySound_Strict(RadioSFX(2, bbInt(RadioState(2) / 2.0f)));
						} else { // pariton, soitetaan musiikkia
							RadioCHN(2) = PlaySound_Strict(RadioSFX(2, 0));
						}
					}
					break;
				}
				case 3: {
					ResumeChannel(RadioCHN(3));
					strtemp = "             EMERGENCY CHANNEL - RESERVED FOR COMMUNICATION IN THE EVENT OF A CONTAINMENT BREACH         ";
					if (ChannelPlaying(RadioCHN(3)) == 0) RadioCHN(3) = PlaySound_Strict(RadioStatic);

					if (MTFtimer > 0.0f) {
						RadioState(3) += Max(float(Rand(-10, 1)), 0.0f);
						if (float sel6 = RadioState(3); bbEq(sel6, 40.0f)) {
							if (!RadioState3(0)) {
								RadioCHN(3) = PlaySound_Strict(LoadTempSound("SFX\\Character\\MTF\\Random1.ogg"));
								RadioState(3) += 1.0f;
								RadioState3(0) = 1;
							}
						} else if (bbEq(sel6, 400.0f)) {
							if (!RadioState3(1)) {
								RadioCHN(3) = PlaySound_Strict(LoadTempSound("SFX\\Character\\MTF\\Random2.ogg"));
								RadioState(3) += 1.0f;
								RadioState3(1) = 1;
							}
						} else if (bbEq(sel6, 800.0f)) {
							if (!RadioState3(2)) {
								RadioCHN(3) = PlaySound_Strict(LoadTempSound("SFX\\Character\\MTF\\Random3.ogg"));
								RadioState(3) += 1.0f;
								RadioState3(2) = 1;
							}
						} else if (bbEq(sel6, 1200.0f)) {
							if (!RadioState3(3)) {
								RadioCHN(3) = PlaySound_Strict(LoadTempSound("SFX\\Character\\MTF\\Random4.ogg"));
								RadioState(3) += 1.0f;
								RadioState3(3) = 1;
							}
						} else if (bbEq(sel6, 1600.0f)) {
							if (!RadioState3(4)) {
								RadioCHN(3) = PlaySound_Strict(LoadTempSound("SFX\\Character\\MTF\\Random5.ogg"));
								RadioState(3) += 1.0f;
								RadioState3(4) = 1;
							}
						} else if (bbEq(sel6, 2000.0f)) {
							if (!RadioState3(5)) {
								RadioCHN(3) = PlaySound_Strict(LoadTempSound("SFX\\Character\\MTF\\Random6.ogg"));
								RadioState(3) += 1.0f;
								RadioState3(5) = 1;
							}
						} else if (bbEq(sel6, 2400.0f)) {
							if (!RadioState3(6)) {
								RadioCHN(3) = PlaySound_Strict(LoadTempSound("SFX\\Character\\MTF\\Random7.ogg"));
								RadioState(3) += 1.0f;
								RadioState3(6) = 1;
							}
						}
					}
					break;
				}
				case 4: {
					ResumeChannel(RadioCHN(6)); // taustalle kohinaa
					if (ChannelPlaying(RadioCHN(6)) == 0) RadioCHN(6) = PlaySound_Strict(RadioStatic);

					ResumeChannel(RadioCHN(4));
					if (ChannelPlaying(RadioCHN(4)) == 0) {
						if (RemoteDoorOn == 0 && bbEq(RadioState(8), 0.0f)) {
							RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\radio\\Chatter3.ogg"));
							RadioState(8) = 1.0f;
						} else {
							RadioState(4) += Max(float(Rand(-10, 1)), 0.0f);

							if (float sel7 = RadioState(4); bbEq(sel7, 10.0f)) {
								if (!Contained106) {
									if (!RadioState4(0)) {
										RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\radio\\OhGod.ogg"));
										RadioState(4) += 1.0f;
										RadioState4(0) = 1;
									}
								}
							} else if (bbEq(sel7, 100.0f)) {
								if (!RadioState4(1)) {
									RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\radio\\Chatter2.ogg"));
									RadioState(4) += 1.0f;
									RadioState4(1) = 1;
								}
							} else if (bbEq(sel7, 158.0f)) {
								if (bbEq(MTFtimer, 0.0f) && !RadioState4(2)) {
									RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\radio\\franklin1.ogg"));
									RadioState(4) += 1.0f;
									RadioState(2) = 1.0f;
								}
							} else if (bbEq(sel7, 200.0f)) {
								if (!RadioState4(3)) {
									RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\radio\\Chatter4.ogg"));
									RadioState(4) += 1.0f;
									RadioState4(3) = 1;
								}
							} else if (bbEq(sel7, 260.0f)) {
								if (!RadioState4(4)) {
									RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\SCP\\035\\RadioHelp1.ogg"));
									RadioState(4) += 1.0f;
									RadioState4(4) = 1;
								}
							} else if (bbEq(sel7, 300.0f)) {
								if (!RadioState4(5)) {
									RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\radio\\Chatter1.ogg"));
									RadioState(4) += 1.0f;
									RadioState4(5) = 1;
								}
							} else if (bbEq(sel7, 350.0f)) {
								if (!RadioState4(6)) {
									RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\radio\\franklin2.ogg"));
									RadioState(4) += 1.0f;
									RadioState4(6) = 1;
								}
							} else if (bbEq(sel7, 400.0f)) {
								if (!RadioState4(7)) {
									RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\SCP\\035\\RadioHelp2.ogg"));
									RadioState(4) += 1.0f;
									RadioState4(7) = 1;
								}
							} else if (bbEq(sel7, 450.0f)) {
								if (!RadioState4(8)) {
									RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\radio\\franklin3.ogg"));
									RadioState(4) += 1.0f;
									RadioState4(8) = 1;
								}
							} else if (bbEq(sel7, 600.0f)) {
								if (!RadioState4(9)) {
									RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\radio\\franklin4.ogg"));
									RadioState(4) += 1.0f;
									RadioState4(9) = 1;
								}
							}
						}
					}

					break;
				}
				case 5: {
					ResumeChannel(RadioCHN(5));
					if (ChannelPlaying(RadioCHN(5)) == 0) RadioCHN(5) = PlaySound_Strict(RadioStatic);
					break;
				}
			}

			x += 66;
			y += 419;

			Color(30, 30, 30);

			if (SelectedItem->state <= 100.0f) {
				// Text (x - 60, y - 20, "BATTERY")
				for (i = 0; i <= 4; i++) {
					Rect(x, y + 8 * i, 43 - i * 6, 4, Ceil(SelectedItem->state / 20.0f) > double(4 - i));
				}
			}

			AASetFont(Font3);
			AAText(x + 60, y, "CHN");

			if (SelectedItem->itemtemplate->tempname == "veryfineradio") { // "KOODIKANAVA"
				ResumeChannel(RadioCHN(0));
				if (ChannelPlaying(RadioCHN(0)) == 0) RadioCHN(0) = PlaySound_Strict(RadioStatic);

				// radiostate(7)=kuinka mones piippaus menossa
				// radiostate(8)=kuinka mones access coden numero menossa
				RadioState(6) += FPSfactor;
				temp = bbInt(Mid(bbStr(AccessCode), bbInt(RadioState(8) + 1.0f), 1));
				if (RadioState(6) - FPSfactor <= RadioState(7) * 50.0f && RadioState(6) > RadioState(7) * 50.0f) {
					PlaySound_Strict(RadioBuzz);
					RadioState(7) += 1.0f;
					if (RadioState(7) >= double(temp)) {
						RadioState(7) = 0.0f;
						RadioState(6) = -100.0f;
						RadioState(8) += 1.0f;
						if (bbEq(RadioState(8), 4.0f)) {
							RadioState(8) = 0.0f;
							RadioState(6) = -200.0f;
						}
					}
				}

				strtemp = "";
				for (i = 0; i <= Rand(5, 30); i++) {
					strtemp += Chr(Rand(1, 100));
				}

				AASetFont(Font4);
				AAText(x + 97, y + 16, bbStr(Rand(0, 9)), 1, 1);

			} else {
				for (i = 2; i <= 6; i++) {
					if (KeyHit(i)) {
						if (bbNe(SelectedItem->state2, double(i - 2))) { // pausetetaan nykyinen radiokanava
							PlaySound_Strict(RadioSquelch);
							if (RadioCHN(bbInt(SelectedItem->state2)) != 0) PauseChannel(RadioCHN(bbInt(SelectedItem->state2)));
						}
						SelectedItem->state2 = float(i - 2);
						// jos nykyista kanavaa ollaan soitettu, laitetaan jatketaan toistoa samasta kohdasta
						if (RadioCHN(bbInt(SelectedItem->state2)) != 0) ResumeChannel(RadioCHN(bbInt(SelectedItem->state2)));
					}
				}

				AASetFont(Font4);
				AAText(x + 97, y + 16, bbStr(bbInt(SelectedItem->state2 + 1.0f)), 1, 1);
			}

			AASetFont(Font3);
			if (strtemp != "") {
				strtemp = Right(Left(strtemp, MilliSecs2() / 300 % Len(strtemp)), 10);
				AAText(x + 32, y + 33, strtemp);
			}

			AASetFont(Font1);
		}
	}
	return UseResult::Next;
}

static void registerRadio(core::Registry<ItemKind> &reg) {
	content::add(reg, "battery", {.use = useBattery});
	content::add(reg, "radio", {.use = useRadio});
	content::add(reg, "18vradio", {.use = useRadio});
	content::add(reg, "fineradio", {.use = useRadio});
	content::add(reg, "veryfineradio", {.use = useRadio});
}

void content::registerItemsRadio(Registries &reg) {
	registerRadio(reg.itemKinds);
}
