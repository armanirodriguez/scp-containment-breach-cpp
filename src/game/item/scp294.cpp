#include "game.h"

void Use294() {
	int loc = 0, sep1 = 0, sep2 = 0, r = 0, g = 0, b = 0, glow = 0;
	float alpha = 0.0f;
	bbRef<Items> it;
	float x = 0.0f, y = 0.0f;
	int xtemp = 0, ytemp = 0;
	std::string strtemp;
	int temp = 0;

	ShowPointer();

	x = float((GraphicWidth >> 1) - (ImageWidth(Panel294) >> 1));
	y = float((GraphicHeight >> 1) - (ImageHeight(Panel294) >> 1));
	DrawImage(Panel294, bbInt(x), bbInt(y));
	if (Fullscreen) DrawImage(CursorIMG, ScaledMouseX(), ScaledMouseY());

	temp = 1;
	if (PlayerRoom->SoundCHN != 0) temp = 0;

	AAText(bbInt(x + 907.0f), bbInt(y + 185.0f), Input294, 1, 1);

	if (temp) {
		if (MouseHit1) {
			xtemp = bbInt(Floor((float(ScaledMouseX()) - x - 228.0f) / 35.5f));
			ytemp = bbInt(Floor((float(ScaledMouseY()) - y - 342.0f) / 36.5f));

			if (ytemp >= 0 && ytemp < 5) {
				if (xtemp >= 0 && xtemp < 10) PlaySound_Strict(ButtonSFX);
			}

			strtemp = "";

			temp = 0;

			switch (ytemp) {
				case 0: {
					strtemp = bbStr((xtemp + 1) % 10);
					break;
				}
				case 1: {
					switch (xtemp) {
						case 0: {
							strtemp = "Q";
							break;
						}
						case 1: {
							strtemp = "W";
							break;
						}
						case 2: {
							strtemp = "E";
							break;
						}
						case 3: {
							strtemp = "R";
							break;
						}
						case 4: {
							strtemp = "T";
							break;
						}
						case 5: {
							strtemp = "Y";
							break;
						}
						case 6: {
							strtemp = "U";
							break;
						}
						case 7: {
							strtemp = "I";
							break;
						}
						case 8: {
							strtemp = "O";
							break;
						}
						case 9: {
							strtemp = "P";
							break;
						}
					}
					break;
				}
				case 2: {
					switch (xtemp) {
						case 0: {
							strtemp = "A";
							break;
						}
						case 1: {
							strtemp = "S";
							break;
						}
						case 2: {
							strtemp = "D";
							break;
						}
						case 3: {
							strtemp = "F";
							break;
						}
						case 4: {
							strtemp = "G";
							break;
						}
						case 5: {
							strtemp = "H";
							break;
						}
						case 6: {
							strtemp = "J";
							break;
						}
						case 7: {
							strtemp = "K";
							break;
						}
						case 8: {
							strtemp = "L";
							break;
						}
						case 9: { // dispense
							temp = 1;
							break;
						}
					}
					break;
				}
				case 3: {
					switch (xtemp) {
						case 0: {
							strtemp = "Z";
							break;
						}
						case 1: {
							strtemp = "X";
							break;
						}
						case 2: {
							strtemp = "C";
							break;
						}
						case 3: {
							strtemp = "V";
							break;
						}
						case 4: {
							strtemp = "B";
							break;
						}
						case 5: {
							strtemp = "N";
							break;
						}
						case 6: {
							strtemp = "M";
							break;
						}
						case 7: {
							strtemp = "-";
							break;
						}
						case 8: {
							strtemp = " ";
							break;
						}
						case 9: {
							Input294 = Left(Input294, bbInt(Max(float(Len(Input294) - 1), 0.0f)));
							break;
						}
					}
					break;
				}
				case 4: {
					strtemp = " ";
					break;
				}
			}

			Input294 += strtemp;

			Input294 = Left(Input294, bbInt(Min(float(Len(Input294)), 15.0f)));

			if (temp & int(Input294 != "")) { // dispense
				Input294 = Trim(Lower(Input294));
				if (Left(Input294, bbInt(Min(7.0f, float(Len(Input294))))) == "cup of ") {
					Input294 = Right(Input294, Len(Input294) - 7);
				} else if (Left(Input294, bbInt(Min(9.0f, float(Len(Input294))))) == "a cup of ") {
					Input294 = Right(Input294, Len(Input294) - 9);
				}

				if (Input294 != "") {
					loc = GetINISectionLocation("DATA\\SCP-294.ini", Input294);
				}

				if (loc > 0) {
					strtemp = GetINIString2("DATA\\SCP-294.ini", loc, "dispensesound");
					if (strtemp == "") {
						PlayerRoom->SoundCHN = PlaySound_Strict(LoadTempSound("SFX\\SCP\\294\\dispense1.ogg"));
					} else {
						PlayerRoom->SoundCHN = PlaySound_Strict(LoadTempSound(strtemp));
					}

					if (GetINIInt2("DATA\\SCP-294.ini", loc, "explosion") == 1) {
						ExplosionTimer = 135.0f;
						DeathMSG = GetINIString2("DATA\\SCP-294.ini", loc, "deathmessage");
					}

					strtemp = GetINIString2("DATA\\SCP-294.ini", loc, "color");

					sep1 = Instr(strtemp, ",", 1);
					sep2 = Instr(strtemp, ",", sep1 + 1);
					r = bbInt(Trim(Left(strtemp, sep1 - 1)));
					g = bbInt(Trim(Mid(strtemp, sep1 + 1, sep2 - sep1 - 1)));
					b = bbInt(Trim(Right(strtemp, Len(strtemp) - sep2)));

					alpha = bbFloat(GetINIString2("DATA\\SCP-294.ini", loc, "alpha", "1.0"));
					glow = GetINIInt2("DATA\\SCP-294.ini", loc, "glow");
					// If alpha = 0 Then alpha = 1.0
					if (glow) alpha = -alpha;

					it = CreateItem("Cup", "cup", EntityX(PlayerRoom->Objects[1], 1), EntityY(PlayerRoom->Objects[1], 1), EntityZ(PlayerRoom->Objects[1], 1), r, g, b, alpha);
					it->name = "Cup of " + Input294;
					EntityType(it->collider, HIT_ITEM);

				} else {
					// out of range
					Input294 = "OUT OF RANGE";
					PlayerRoom->SoundCHN = PlaySound_Strict(LoadTempSound("SFX\\SCP\\294\\outofrange.ogg"));
				}
			}

		} // if mousehit1

		if (MouseHit2 || !Using294) {
			HidePointer();
			Using294 = 0;
			Input294 = "";
			MouseXSpeed();
			MouseYSpeed();
			MouseZSpeed();
			mouse_x_speed_1 = 0.0f;
			mouse_y_speed_1 = 0.0f;
		}

	} else { // playing a dispensing sound
		if (Input294 != "OUT OF RANGE") Input294 = "DISPENSING...";

		if (!ChannelPlaying(PlayerRoom->SoundCHN)) {
			if (Input294 != "OUT OF RANGE") {
				HidePointer();
				Using294 = 0;
				MouseXSpeed();
				MouseYSpeed();
				MouseZSpeed();
				mouse_x_speed_1 = 0.0f;
				mouse_y_speed_1 = 0.0f;
				bbRef<Events> e;
				for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
					if (e->room == PlayerRoom) {
						e->EventState2 = 0.0f;
						break;
					}
				}
			}
			Input294 = "";
			PlayerRoom->SoundCHN = 0;
		}
	}
}

// Update any ailments inflicted by SCP-294 drinks.
void Update294() {
	int pvt = 0;
	bbRef<Decals> de;
	CatchErrors("Uncaught (Update294)");

	if (CameraShakeTimer > 0.0f) {
		CameraShakeTimer -= FPSfactor / 70.0f;
		CameraShake = 2.0f;
	}

	if (VomitTimer > 0.0f) {
		DebugLog(bbStr(VomitTimer));
		VomitTimer -= FPSfactor / 70.0f;

		if (MilliSecs2() % 1600 < Rand(200, 400)) {
			if (bbEq(BlurTimer, 0.0f)) BlurTimer = Rnd(10.0f, 20.0f) * 70.0f;
			CameraShake = Rnd(0.0f, 2.0f);
		}

		//		If (MilliSecs2() Mod 1000) < Rand(1200) Then

		if ((Rand(50) == 50) & (MilliSecs2() % 4000 < 200)) PlaySound_Strict(CoughSFX(Rand(0, 2)));

		// Regurgitate when timer is below 10 seconds. (ew)
		if ((VomitTimer < 10.0f) & (Rnd(0.0f, 500.0f * VomitTimer) < 2.0f)) {
			if (!ChannelPlaying(VomitCHN) && !Regurgitate) {
				VomitCHN = PlaySound_Strict(LoadTempSound("SFX\\SCP\\294\\Retch" + bbStr(Rand(1, 2)) + ".ogg"));
				Regurgitate = MilliSecs2() + 50;
			}
		}

		if (Regurgitate > MilliSecs2() && Regurgitate != 0) {
			mouse_y_speed_1 += 1.0f;
		} else {
			Regurgitate = 0;
		}

	} else if (VomitTimer < 0.0f) { // vomit
		VomitTimer -= FPSfactor / 70.0f;

		if (VomitTimer > -5.0f) {
			if (MilliSecs2() % 400 < 50) CameraShake = 4.0f;
			mouse_x_speed_1 = 0.0f;
			Playable = 0;
		} else {
			Playable = 1;
		}

		if (!Vomit) {
			BlurTimer = 2800.0f;
			VomitSFX = LoadSound_Strict("SFX\\SCP\\294\\Vomit.ogg");
			VomitCHN = PlaySound_Strict(VomitSFX);
			PrevInjuries = Injuries;
			PrevBloodloss = Bloodloss;
			Injuries = 1.5f;
			Bloodloss = 70.0f;
			EyeIrritation = 630.0f;

			pvt = CreatePivot();
			PositionEntity(pvt, EntityX(Camera), EntityY(Collider) - 0.05f, EntityZ(Camera));
			TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
			EntityPick(pvt, 0.3f);
			de = CreateDecal(5, PickedX(), PickedY() + 0.005f, PickedZ(), 90.0f, 180.0f, 0.0f);
			de->Size = 0.001f;
			de->SizeChange = 0.001f;
			de->MaxSize = 0.6f;
			EntityAlpha(de->obj, 1.0f);
			EntityColor(de->obj, 0.0f, Rnd(200.0f, 255.0f), 0.0f);
			ScaleSprite(de->obj, de->Size, de->Size);
			FreeEntity(pvt);
			Vomit = 1;
		}

		UpdateDecals();

		mouse_y_speed_1 += Max(1.0f + VomitTimer / 10.0f, 0.0f);

		if (VomitTimer < -15.0f) {
			FreeSound_Strict(VomitSFX);
			VomitTimer = 0.0f;
			if (KillTimer >= 0.0f) {
				PlaySound_Strict(BreathSFX(0, 0));
			}
			Injuries = PrevInjuries;
			Bloodloss = PrevBloodloss;
			Vomit = 0;
		}
	}

	CatchErrors("Update294");
}
