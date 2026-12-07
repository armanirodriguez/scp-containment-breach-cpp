#include "game.h"

// Function SetSaveMSG(txt$)
//
//	Save_MSG = txt
//	Save_MSG_Timer = 0.0
//	Save_MSG_Y = 0.0
//
// End Function
//
// Function UpdateSaveMSG()
//	Local scale# = GraphicHeight/768.0
//	;Local width% = 200*scale
//	Local width = AAStringWidth(Save_MSG)+20*scale
//	Local height% = 30*scale
//	Local x% = (GraphicWidth/2)-(width/2)
//	Local y% = (-height)+Save_MSG_Y
//
//	If Save_MSG <> ""
//		If Save_MSG_Timer < 70*5
//			If Save_MSG_Y < height
//				Save_MSG_Y = Min(Save_MSG_Y+2*FPSfactor2,height)
//			Else
//				Save_MSG_Y = height
//			EndIf
//			Save_MSG_Timer = Save_MSG_Timer + FPSfactor2
//		Else
//			If Save_MSG_Y > 0
//				Save_MSG_Y = Max(Save_MSG_Y-2*FPSfactor2,0)
//			Else
//				Save_MSG = ""
//				Save_MSG_Timer = 0.0
//				Save_MSG_Y = 0.0
//			EndIf
//		EndIf
//		DrawFrame(x,y,width,height)
//		Color 255,255,255
//		AASetFont Font1
//		AAText(GraphicWidth/2,y+(height/2),Save_MSG,True,True)
//	EndIf
//
// End Function

// --------------------------------------- GUI, menu etc ------------------------------------------------

void DrawGUI() {
	Game &g = game(); // what the item use handlers receive
	int width = 0, height = 0, offset = 0, pvt = 0, c = 0, ri = 0, x1 = 0, y1 = 0, x3 = 0, y3 = 0;
	bbRef<Event> ev;
	bbRef<Npc> npc, np;
	bbRef<Chunk> ch;
	float projY = 0.0f, scale = 0.0f, dist = 0.0f;
	bbRef<Item> added, a_it;
	std::string b, b2, IN;
	bbRef<Room> r;
	CatchErrors("Uncaught (DrawGUI)");

	int temp = 0, x = 0, y = 0, z = 0, i = 0;
	float yawvalue = 0.0f, pitchvalue = 0.0f;
	float x2 = 0.0f, y2 = 0.0f, z2 = 0.0f;
	int n = 0, xtemp = 0, ytemp = 0;
	std::string strtemp;

	bbRef<Event> e;
	bbRef<Item> it;

	if (MenuOpen || ConsoleOpen || SelectedDoor != nullptr || InvOpen || OtherOpen != nullptr || EndingTimer < 0.0f) {
		ShowPointer();
	} else {
		HidePointer();
	}

	if (PlayerRoom->roomTemplate->Name == "pocketdimension") {
		for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
			if (e->room == PlayerRoom) {
				if (bbFloat(e->EventStr) < 1000.0f) {
					if (e->EventState > 600.0f) {
						if (BlinkTimer < -3.0f && BlinkTimer > -10.0f) {
							if (e->img == 0) {
								if ((BlinkTimer > -5.0f) & (Rand(30) == 1)) {
									PlaySound_Strict(DripSFX(0));
									if (e->img == 0) e->img = LoadImage_Strict("GFX\\npcs\\106face.jpg");
								}
							} else {
								int tmp = Rand(390, 310);
								DrawImage(e->img, (GraphicWidth >> 1) - tmp, (GraphicHeight >> 1) - Rand(290, 310));
							}
						} else {
							if (e->img != 0) {
								FreeImage(e->img);
								e->img = 0;
							}
						}

						break;
					}
				} else {
					if (BlinkTimer < -3.0f && BlinkTimer > -10.0f) {
						if (e->img == 0) {
							if (BlinkTimer > -5.0f) {
								if (e->img == 0) {
									e->img = LoadImage_Strict("GFX\\kneelmortal.pd");
									if (ChannelPlaying(e->SoundCHN)) {
										StopChannel(e->SoundCHN);
									}
									e->SoundCHN = PlaySound_Strict(e->Sound);
								}
							}
						} else {
							int tmp2 = Rand(390, 310);
							DrawImage(e->img, (GraphicWidth >> 1) - tmp2, (GraphicHeight >> 1) - Rand(290, 310));
						}
					} else {
						if (e->img != 0) {
							FreeImage(e->img);
							e->img = 0;
						}
						if (BlinkTimer < -3.0f) {
							if (!ChannelPlaying(e->SoundCHN)) {
								e->SoundCHN = PlaySound_Strict(e->Sound);
							}
						} else {
							if (ChannelPlaying(e->SoundCHN)) {
								StopChannel(e->SoundCHN);
							}
						}
					}

					break;
				}
			}
		}
	}

	if (ClosestButton != 0 && SelectedDoor == nullptr && InvOpen == 0 && MenuOpen == 0 && OtherOpen == nullptr) {
		temp = CreatePivot();
		PositionEntity(temp, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
		PointEntity(temp, ClosestButton);
		yawvalue = WrapAngle(EntityYaw(Camera) - EntityYaw(temp));
		if (yawvalue > 90.0f && yawvalue <= 180.0f) yawvalue = 90.0f;
		if (yawvalue > 180.0f && yawvalue < 270.0f) yawvalue = 270.0f;
		pitchvalue = WrapAngle(EntityPitch(Camera) - EntityPitch(temp));
		if (pitchvalue > 90.0f && pitchvalue <= 180.0f) pitchvalue = 90.0f;
		if (pitchvalue > 180.0f && pitchvalue < 270.0f) pitchvalue = 270.0f;

		FreeEntity(temp);

		DrawImage(HandIcon, bbInt(float(GraphicWidth >> 1) + Sin(yawvalue) * float(GraphicWidth / 3) - 32.0f), bbInt(float(GraphicHeight >> 1) - Sin(pitchvalue) * float(GraphicHeight / 3) - 32.0f));

		if (MouseUp1) {
			MouseUp1 = 0;
			if (ClosestDoor != nullptr) {
				if (ClosestDoor->Code != "") {
					SelectedDoor = ClosestDoor;
				} else if (Playable) {
					PlaySound2(ButtonSFX, Camera, ClosestButton);
					UseDoor(ClosestDoor, 1);
				}
			}
		}
	}

	if (ClosestItem != nullptr) {
		yawvalue = -DeltaYaw(Camera, ClosestItem->collider);
		if (yawvalue > 90.0f && yawvalue <= 180.0f) yawvalue = 90.0f;
		if (yawvalue > 180.0f && yawvalue < 270.0f) yawvalue = 270.0f;
		pitchvalue = -DeltaPitch(Camera, ClosestItem->collider);
		if (pitchvalue > 90.0f && pitchvalue <= 180.0f) pitchvalue = 90.0f;
		if (pitchvalue > 180.0f && pitchvalue < 270.0f) pitchvalue = 270.0f;

		DrawImage(HandIcon2, bbInt(float(GraphicWidth >> 1) + Sin(yawvalue) * float(GraphicWidth / 3) - 32.0f), bbInt(float(GraphicHeight >> 1) - Sin(pitchvalue) * float(GraphicHeight / 3) - 32.0f));
	}

	if (DrawHandIcon) DrawImage(HandIcon, (GraphicWidth >> 1) - 32, (GraphicHeight >> 1) - 32);
	for (i = 0; i <= 3; i++) {
		if (DrawArrowIcon(i)) {
			x = (GraphicWidth >> 1) - 32;
			y = (GraphicHeight >> 1) - 32;
			switch (i) {
				case 0: {
					y = y - 64 - 5;
					break;
				}
				case 1: {
					x = x + 64 + 5;
					break;
				}
				case 2: {
					y = y + 64 + 5;
					break;
				}
				case 3: {
					x = x - 5 - 64;
					break;
				}
			}
			DrawImage(HandIcon, x, y);
			Color(0, 0, 0);
			Rect(x + 4, y + 4, 64 - 8, 64 - 8);
			DrawImage(ArrowIMG(i), x + 21, y + 21);
			DrawArrowIcon(i) = 0;
		}
	}

	if (Using294) Use294();

	if (HUDenabled) {
		width = 204;
		height = 20;
		x = 80;
		y = GraphicHeight - 95;

		Color(255, 255, 255);
		Rect(x, y, width, height, 0);
		for (i = 1; i <= bbInt(float(width - 2) * (BlinkTimer / BLINKFREQ) / 10.0f); i++) {
			DrawImage(BlinkMeterIMG, x + 3 + 10 * (i - 1), y + 3);
		}
		Color(0, 0, 0);
		Rect(x - 50, y, 30, 30);

		if (EyeIrritation > 0.0f) {
			Color(200, 0, 0);
			Rect(x - 50 - 3, y - 3, 30 + 6, 30 + 6);
		}

		Color(255, 255, 255);
		Rect(x - 50 - 1, y - 1, 30 + 2, 30 + 2, 0);

		DrawImage(BlinkIcon, x - 50, y);

		y = GraphicHeight - 55;
		Color(255, 255, 255);
		Rect(x, y, width, height, 0);
		for (i = 1; i <= bbInt(float(width - 2) * (Stamina / 100.0f) / 10.0f); i++) {
			DrawImage(StaminaMeterIMG, x + 3 + 10 * (i - 1), y + 3);
		}

		Color(0, 0, 0);
		Rect(x - 50, y, 30, 30);

		Color(255, 255, 255);
		Rect(x - 50 - 1, y - 1, 30 + 2, 30 + 2, 0);
		if (Crouch) {
			DrawImage(CrouchIcon, x - 50, y);
		} else {
			DrawImage(SprintIcon, x - 50, y);
		}

		if (DebugHUD) {
			Color(255, 255, 255);
			AASetFont(ConsoleFont);

			// Text x + 250, 50, "Zone: " + (EntityZ(Collider)/8.0)
			AAText(x - 50, 50, "Player Position: (" + f2s(EntityX(Collider), 3) + ", " + f2s(EntityY(Collider), 3) + ", " + f2s(EntityZ(Collider), 3) + ")");
			AAText(x - 50, 70, "Camera Position: (" + f2s(EntityX(Camera), 3) + ", " + f2s(EntityY(Camera), 3) + ", " + f2s(EntityZ(Camera), 3) + ")");
			AAText(x - 50, 100, "Player Rotation: (" + f2s(EntityPitch(Collider), 3) + ", " + f2s(EntityYaw(Collider), 3) + ", " + f2s(EntityRoll(Collider), 3) + ")");
			AAText(x - 50, 120, "Camera Rotation: (" + f2s(EntityPitch(Camera), 3) + ", " + f2s(EntityYaw(Camera), 3) + ", " + f2s(EntityRoll(Camera), 3) + ")");
			AAText(x - 50, 150, "Room: " + PlayerRoom->roomTemplate->Name);
			for (ev = bbFirst<Event>(); ev != nullptr; ev = bbAfter(ev)) {
				if (ev->room == PlayerRoom) {
					AAText(x - 50, 170, "Room event: " + ev->EventName);
					AAText(x - 50, 190, "state: " + bbStr(ev->EventState));
					AAText(x - 50, 210, "state2: " + bbStr(ev->EventState2));
					AAText(x - 50, 230, "state3: " + bbStr(ev->EventState3));
					AAText(x - 50, 250, "str: " + ev->EventStr);
					break;
				}
			}
			AAText(x - 50, 280, "Room coordinates: (" + bbStr(Floor(EntityX(PlayerRoom->obj) / 8.0f + 0.5f)) + ", " + bbStr(Floor(EntityZ(PlayerRoom->obj) / 8.0f + 0.5f)) + ", angle: " + bbStr(PlayerRoom->angle) + ")");
			AAText(x - 50, 300, "Stamina: " + f2s(Stamina, 3));
			AAText(x - 50, 320, "Death timer: " + f2s(KillTimer, 3));
			AAText(x - 50, 340, "Blink timer: " + f2s(BlinkTimer, 3));
			AAText(x - 50, 360, "Injuries: " + bbStr(Injuries));
			AAText(x - 50, 380, "Bloodloss: " + bbStr(Bloodloss));
			if (Curr173 != nullptr) {
				AAText(x - 50, 410, "SCP - 173 Position (collider): (" + f2s(EntityX(Curr173->Collider), 3) + ", " + f2s(EntityY(Curr173->Collider), 3) + ", " + f2s(EntityZ(Curr173->Collider), 3) + ")");
				AAText(x - 50, 430, "SCP - 173 Position (obj): (" + f2s(EntityX(Curr173->obj), 3) + ", " + f2s(EntityY(Curr173->obj), 3) + ", " + f2s(EntityZ(Curr173->obj), 3) + ")");
				// Text x - 50, 410, "SCP - 173 Idle: " + Curr173\Idle
				AAText(x - 50, 450, "SCP - 173 State: " + bbStr(Curr173->State));
			}
			if (Curr106 != nullptr) {
				AAText(x - 50, 470, "SCP - 106 Position: (" + f2s(EntityX(Curr106->obj), 3) + ", " + f2s(EntityY(Curr106->obj), 3) + ", " + f2s(EntityZ(Curr106->obj), 3) + ")");
				AAText(x - 50, 490, "SCP - 106 Idle: " + bbStr(Curr106->Idle));
				AAText(x - 50, 510, "SCP - 106 State: " + bbStr(Curr106->State));
			}
			offset = 0;
			for (npc = bbFirst<Npc>(); npc != nullptr; npc = bbAfter(npc)) {
				if (npc->NPCtype == NPCtype096) {
					AAText(x - 50, 530, "SCP - 096 Position: (" + f2s(EntityX(npc->obj), 3) + ", " + f2s(EntityY(npc->obj), 3) + ", " + f2s(EntityZ(npc->obj), 3) + ")");
					AAText(x - 50, 550, "SCP - 096 Idle: " + bbStr(npc->Idle));
					AAText(x - 50, 570, "SCP - 096 State: " + bbStr(npc->State));
					AAText(x - 50, 590, "SCP - 096 Speed: " + f2s(npc->CurrSpeed, 5));
				}
				if (npc->NPCtype == NPCtypeMTF) {
					AAText(x - 50, 620 + 60 * offset, "MTF " + bbStr(offset) + " Position: (" + f2s(EntityX(npc->obj), 3) + ", " + f2s(EntityY(npc->obj), 3) + ", " + f2s(EntityZ(npc->obj), 3) + ")");
					AAText(x - 50, 640 + 60 * offset, "MTF " + bbStr(offset) + " State: " + bbStr(npc->State));
					AAText(x - 50, 660 + 60 * offset, "MTF " + bbStr(offset) + " LastSeen: " + bbStr(npc->LastSeen));
					offset++;
				}
			}
			if (PlayerRoom->roomTemplate->Name == "dimension1499") {
				AAText(x + 350, 50, "Current Chunk X/Z: (" + bbStr(bbInt((EntityX(Collider) + 20.0f) / 40.0f)) + ", " + bbStr(bbInt((EntityZ(Collider) + 20.0f) / 40.0f)) + ")");
				int CH_Amount = 0;
				for (ch = bbFirst<Chunk>(); ch != nullptr; ch = bbAfter(ch)) {
					CH_Amount++;
				}
				AAText(x + 350, 70, "Current Chunk Amount: " + bbStr(CH_Amount));
			} else {
				AAText(x + 350, 50, "Current Room Position: (" + bbStr(PlayerRoom->x) + ", " + bbStr(PlayerRoom->y) + ", " + bbStr(PlayerRoom->z) + ")");
			}
			{ // GlobalMemoryStatus gets the fields of m as its memory block
				int bbBlock = CreateBank(32);
				PokeInt(bbBlock, 0, m->dwLength);
				PokeInt(bbBlock, 4, m->dwMemoryLoad);
				PokeInt(bbBlock, 8, m->dwTotalPhys);
				PokeInt(bbBlock, 12, m->dwAvailPhys);
				PokeInt(bbBlock, 16, m->dwTotalPageFile);
				PokeInt(bbBlock, 20, m->dwAvailPageFile);
				PokeInt(bbBlock, 24, m->dwTotalVirtual);
				PokeInt(bbBlock, 28, m->dwAvailVirtual);
				GlobalMemoryStatus(bbBlock);
				m->dwLength = PeekInt(bbBlock, 0);
				m->dwMemoryLoad = PeekInt(bbBlock, 4);
				m->dwTotalPhys = PeekInt(bbBlock, 8);
				m->dwAvailPhys = PeekInt(bbBlock, 12);
				m->dwTotalPageFile = PeekInt(bbBlock, 16);
				m->dwAvailPageFile = PeekInt(bbBlock, 20);
				m->dwTotalVirtual = PeekInt(bbBlock, 24);
				m->dwAvailVirtual = PeekInt(bbBlock, 28);
				FreeBank(bbBlock);
			}
			AAText(x + 350, 90, bbStr((m->dwAvailPhys >> 10) >> 10) + " MB/" + bbStr((m->dwTotalPhys >> 10) >> 10) + " MB (" + bbStr(m->dwAvailPhys >> 10) + " KB/" + bbStr(m->dwTotalPhys >> 10) + " KB)");
			AAText(x + 350, 110, "Triangles rendered: " + bbStr(CurrTrisAmount));
			AAText(x + 350, 130, "Active textures: " + bbStr(ActiveTextures()));
			AAText(x + 350, 150, "SCP-427 state (secs): " + bbStr(bbInt(I_427->Timer / 70.0f)));
			AAText(x + 350, 170, "SCP-008 infection: " + bbStr(Infect));
			for (i = 0; i <= 5; i++) {
				AAText(x + 350, 190 + 20 * i, "SCP-1025 State " + bbStr(i) + ": " + bbStr(SCP1025state[i]));
			}
			if (SelectedMonitor != nullptr) {
				AAText(x + 350, 310, "Current monitor: " + bbStr(SelectedMonitor->ScrObj));
			} else {
				AAText(x + 350, 310, "Current monitor: NULL");
			}

			AASetFont(Font1);
		}
	}

	if (SelectedScreen != nullptr) {
		DrawImage(SelectedScreen->img, (GraphicWidth >> 1) - (ImageWidth(SelectedScreen->img) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedScreen->img) >> 1));

		if (MouseUp1 || MouseHit2) {
			FreeImage(SelectedScreen->img);
			SelectedScreen->img = 0;
			SelectedScreen = nullptr;
			MouseUp1 = 0;
		}
	}

	int PrevInvOpen = InvOpen, MouseSlot = 66;

	int shouldDrawHUD = 1;
	if (SelectedDoor != nullptr) {
		SelectedItem = nullptr;

		if (shouldDrawHUD) {
			pvt = CreatePivot();
			PositionEntity(pvt, EntityX(ClosestButton, 1), EntityY(ClosestButton, 1), EntityZ(ClosestButton, 1));
			RotateEntity(pvt, 0.0f, EntityYaw(ClosestButton, 1) - 180.0f, 0.0f);
			MoveEntity(pvt, 0.0f, 0.0f, 0.22f);
			PositionEntity(Camera, EntityX(pvt), EntityY(pvt), EntityZ(pvt));
			PointEntity(Camera, ClosestButton);
			FreeEntity(pvt);

			CameraProject(Camera, EntityX(ClosestButton, 1), EntityY(ClosestButton, 1) + MeshHeight(ButtonOBJ) * 0.015f, EntityZ(ClosestButton, 1));
			projY = ProjectedY();
			CameraProject(Camera, EntityX(ClosestButton, 1), EntityY(ClosestButton, 1) - MeshHeight(ButtonOBJ) * 0.015f, EntityZ(ClosestButton, 1));
			scale = (ProjectedY() - projY) / 462.0f;

			x = bbInt(float(GraphicWidth >> 1) - float(ImageWidth(KeypadHUD)) * scale / 2.0f);
			y = bbInt(float(GraphicHeight >> 1) - float(ImageHeight(KeypadHUD)) * scale / 2.0f);

			AASetFont(Font3);
			if (KeypadMSG != "") {
				KeypadTimer -= FPSfactor2;

				if (std::fmod(KeypadTimer, 70.0f) < 35.0f) AAText(GraphicWidth >> 1, bbInt(float(y) + 124.0f * scale), KeypadMSG, 1, 1);
				if (KeypadTimer <= 0.0f) {
					KeypadMSG = "";
					SelectedDoor = nullptr;
					MouseXSpeed();
					MouseYSpeed();
					MouseZSpeed();
					mouse_x_speed_1 = 0.0f;
					mouse_y_speed_1 = 0.0f;
				}
			} else {
				AAText(GraphicWidth >> 1, bbInt(float(y) + 70.0f * scale), "ACCESS CODE: ", 1, 1);
				AASetFont(Font4);
				AAText(GraphicWidth >> 1, bbInt(float(y) + 124.0f * scale), KeypadInput, 1, 1);
			}

			x = bbInt(float(x) + 44.0f * scale);
			y = bbInt(float(y) + 249.0f * scale);

			for (n = 0; n <= 3; n++) {
				for (i = 0; i <= 2; i++) {
					xtemp = x + bbInt(58.5f * scale * float(n));
					ytemp = bbInt(float(y) + 67.0f * scale * float(i));

					temp = 0;
					if (MouseOn(xtemp, ytemp, bbInt(54.0f * scale), bbInt(65.0f * scale)) & int(KeypadMSG == "")) {
						if (MouseUp1) {
							PlaySound_Strict(ButtonSFX);

							switch (n + 1 + i * 4) {
								case 1:
								case 2:
								case 3: {
									KeypadInput += bbStr(n + 1 + i * 4);
									break;
								}
								case 4: {
									KeypadInput += "0";
									break;
								}
								case 5:
								case 6:
								case 7: {
									KeypadInput += bbStr(n + 1 + i * 4 - 1);
									break;
								}
								case 8: { // enter
									if (KeypadInput == SelectedDoor->Code) {
										PlaySound_Strict(ScannerSFX1);

										if (SelectedDoor->Code == bbStr(AccessCode)) {
											GiveAchievement(Achv::Maynard);
										} else if (SelectedDoor->Code == "7816") {
											GiveAchievement(Achv::Harp);
										}

										SelectedDoor->locked = 0;
										UseDoor(SelectedDoor, 1);
										SelectedDoor = nullptr;
										MouseXSpeed();
										MouseYSpeed();
										MouseZSpeed();
										mouse_x_speed_1 = 0.0f;
										mouse_y_speed_1 = 0.0f;
									} else {
										PlaySound_Strict(ScannerSFX2);
										KeypadMSG = "ACCESS DENIED";
										KeypadTimer = 210.0f;
										KeypadInput = "";
									}
									break;
								}
								case 9:
								case 10:
								case 11: {
									KeypadInput += bbStr(n + 1 + i * 4 - 2);
									break;
								}
								case 12: {
									KeypadInput = "";
									break;
								}
							}

							if (Len(KeypadInput) > 4) KeypadInput = Left(KeypadInput, 4);
						}

					} else {
						temp = 0;
					}
				}
			}

			if (Fullscreen) DrawImage(CursorIMG, ScaledMouseX(), ScaledMouseY());

			if (MouseHit2) {
				SelectedDoor = nullptr;
				MouseXSpeed();
				MouseYSpeed();
				MouseZSpeed();
				mouse_x_speed_1 = 0.0f;
				mouse_y_speed_1 = 0.0f;
			}
		} else {
			SelectedDoor = nullptr;
		}
	} else {
		KeypadInput = "";
		KeypadTimer = 0.0f;
		KeypadMSG = "";
	}

	if (KeyHit(1) & int(bbEq(EndingTimer, 0.0f)) & int(!Using294)) {
		if (MenuOpen || InvOpen) {
			ResumeSounds();
			if (OptionsMenu != 0) SaveOptionsINI();
			MouseXSpeed();
			MouseYSpeed();
			MouseZSpeed();
			mouse_x_speed_1 = 0.0f;
			mouse_y_speed_1 = 0.0f;
		} else {
			PauseSounds();
		}
		MenuOpen = !MenuOpen;

		AchievementsMenu = 0;
		OptionsMenu = 0;
		QuitMSG = 0;

		SelectedDoor = nullptr;
		SelectedScreen = nullptr;
		SelectedMonitor = nullptr;
		if (SelectedItem != nullptr) {
			if (Instr(SelectedItem->itemtemplate->tempname, "vest") | Instr(SelectedItem->itemtemplate->tempname, "hazmatsuit")) {
				if (!WearingVest && !WearingHazmat) {
					DropItem(SelectedItem);
				}
				SelectedItem = nullptr;
			}
		}
	}

	int spacing = 0;
	bbRef<Item> PrevOtherOpen;

	int OtherSize = 0, OtherAmount = 0;

	int isEmpty = 0;

	int isMouseOn = 0;

	int closedInv = 0;

	if (OtherOpen != nullptr) {
		if (PlayerRoom->roomTemplate->Name == "gatea") {
			HideEntity(Fog);
			CameraFogRange(Camera, 5.0f, 30.0f);
			CameraFogColor(Camera, 200.0f, 200.0f, 200.0f);
			CameraClsColor(Camera, 200.0f, 200.0f, 200.0f);
			CameraRange(Camera, 0.05f, 30.0f);
		} else if ((PlayerRoom->roomTemplate->Name == "exit1") & (EntityY(Collider) > 1040.0f * RoomScale)) {
			HideEntity(Fog);
			CameraFogRange(Camera, 5.0f, 45.0f);
			CameraFogColor(Camera, 200.0f, 200.0f, 200.0f);
			CameraClsColor(Camera, 200.0f, 200.0f, 200.0f);
			CameraRange(Camera, 0.05f, 60.0f);
		}

		PrevOtherOpen = OtherOpen;
		OtherSize = OtherOpen->invSlots; // Int(OtherOpen\state2)

		for (i = 0; i <= OtherSize - 1; i++) {
			if (OtherOpen->SecondInv[i] != nullptr) {
				OtherAmount++;
			}
		}

		// If OtherAmount > 0 Then
		//	OtherOpen\state = 1.0
		// Else
		//	OtherOpen\state = 0.0
		// EndIf
		InvOpen = 0;
		SelectedDoor = nullptr;
		int tempX = 0;

		width = 70;
		height = 70;
		spacing = 35;

		x = (GraphicWidth >> 1) - ((((width * MaxItemAmount) >> 1) + spacing * (MaxItemAmount / 2 - 1)) >> 1);
		y = (GraphicHeight >> 1) - ((height * OtherSize / 5 + spacing * (OtherSize / 5 - 1)) >> 1); // height

		ItemAmount = 0;
		for (n = 0; n <= OtherSize - 1; n++) {
			isMouseOn = 0;
			if ((ScaledMouseX() > x) & (ScaledMouseX() < x + width)) {
				if ((ScaledMouseY() > y) & (ScaledMouseY() < y + height)) {
					isMouseOn = 1;
				}
			}

			if (isMouseOn) {
				MouseSlot = n;
				Color(255, 0, 0);
				Rect(x - 1, y - 1, width + 2, height + 2);
			}

			DrawFrame(x, y, width, height, x % 64, x % 64);

			if (OtherOpen == nullptr) break;

			if (OtherOpen->SecondInv[n] != nullptr) {
				if (SelectedItem != OtherOpen->SecondInv[n] || isMouseOn) DrawImage(OtherOpen->SecondInv[n]->invimg, x + (width >> 1) - 32, y + (height >> 1) - 32);
			}
			DebugLog("otheropen: " + bbStr(int(OtherOpen != nullptr)));
			if (OtherOpen->SecondInv[n] != nullptr && SelectedItem != OtherOpen->SecondInv[n]) {
				// drawimage(OtherOpen\SecondInv[n].InvIMG, x + width / 2 - 32, y + height / 2 - 32)
				if (isMouseOn) {
					Color(255, 255, 255);
					AAText(x + (width >> 1), y + height + spacing - 15, OtherOpen->SecondInv[n]->itemtemplate->name, 1);
					if (SelectedItem == nullptr) {
						if (MouseHit1) {
							SelectedItem = OtherOpen->SecondInv[n];
							MouseHit1 = 0;

							if (DoubleClick) {
								if (OtherOpen->SecondInv[n]->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(OtherOpen->SecondInv[n]->itemtemplate->sound));
								OtherOpen = nullptr;
								closedInv = 1;
								InvOpen = 0;
								DoubleClick = 0;
							}
						}
					} else {
					}
				}

				ItemAmount++;
			} else {
				if (isMouseOn & MouseHit1) {
					for (z = 0; z <= OtherSize - 1; z++) {
						if (OtherOpen->SecondInv[z] == SelectedItem) OtherOpen->SecondInv[z] = nullptr;
					}
					OtherOpen->SecondInv[n] = SelectedItem;
				}
			}

			x = x + width + spacing;
			tempX++;
			if (tempX == 5) {
				tempX = 0;
				y += height * 2;
				x = (GraphicWidth >> 1) - ((((width * MaxItemAmount) >> 1) + spacing * (MaxItemAmount / 2 - 1)) >> 1);
			}
		}

		if (SelectedItem != nullptr) {
			if (MouseDown1) {
				if (MouseSlot == 66) {
					DrawImage(SelectedItem->invimg, ScaledMouseX() - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), ScaledMouseY() - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));
				} else if (SelectedItem != PrevOtherOpen->SecondInv[MouseSlot]) {
					DrawImage(SelectedItem->invimg, ScaledMouseX() - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), ScaledMouseY() - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));
				}
			} else {
				if (MouseSlot == 66) {
					if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));

					ShowEntity(SelectedItem->collider);
					PositionEntity(SelectedItem->collider, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
					RotateEntity(SelectedItem->collider, EntityPitch(Camera), EntityYaw(Camera), 0.0f);
					MoveEntity(SelectedItem->collider, 0.0f, -0.1f, 0.1f);
					RotateEntity(SelectedItem->collider, 0.0f, float(Rand(360)), 0.0f);
					ResetEntity(SelectedItem->collider);
					// move the item so that it doesn't overlap with other items
					// For it.Items = Each Items
					//	If it <> SelectedItem And it\Picked = False Then
					//		x = Abs(EntityX(SelectedItem\collider, True)-EntityX(it\collider, True))
					//		If x < 0.2 Then
					//			z = Abs(EntityZ(SelectedItem\collider, True)-EntityZ(it\collider, True))
					//			If z < 0.2 Then
					//				While (x+z)<0.25
					//					MoveEntity(SelectedItem\collider, 0, 0, 0.025)
					//					x = Abs(EntityX(SelectedItem\collider, True)-EntityX(it\collider, True))
					//					z = Abs(EntityZ(SelectedItem\collider, True)-EntityZ(it\collider, True))
					//				Wend
					//			EndIf
					//		EndIf
					//	EndIf
					// Next

					SelectedItem->DropSpeed = 0.0f;

					SelectedItem->Picked = 0;
					for (z = 0; z <= OtherSize - 1; z++) {
						if (OtherOpen->SecondInv[z] == SelectedItem) OtherOpen->SecondInv[z] = nullptr;
					}

					isEmpty = 1;
					if (OtherOpen->itemtemplate->tempname == "wallet") {
						for (z = 0; z <= OtherSize - 1; z++) {
							if (OtherOpen->SecondInv[z] != nullptr) {
								std::string name = OtherOpen->SecondInv[z]->itemtemplate->tempname;
								if (name != "25ct" && name != "coin" && name != "key" && name != "scp860" && name != "scp714") {
									isEmpty = 0;
									break;
								}
							}
						}
					} else {
						for (z = 0; z <= OtherSize - 1; z++) {
							if (OtherOpen->SecondInv[z] != nullptr) {
								isEmpty = 0;
								break;
							}
						}
					}

					if (isEmpty) {
						if (OtherOpen->itemtemplate->tempname == "clipboard") {
							OtherOpen->invimg = OtherOpen->itemtemplate->invimg2;
							SetAnimTime(OtherOpen->model, 17.0f);
						} else if (OtherOpen->itemtemplate->tempname == "wallet") {
							SetAnimTime(OtherOpen->model, 0.0f);
						}
					}

					SelectedItem = nullptr;
					OtherOpen = nullptr;
					closedInv = 1;

					MoveMouse(viewport_center_x, viewport_center_y);
				} else {
					if (PrevOtherOpen->SecondInv[MouseSlot] == nullptr) {
						for (z = 0; z <= OtherSize - 1; z++) {
							if (PrevOtherOpen->SecondInv[z] == SelectedItem) PrevOtherOpen->SecondInv[z] = nullptr;
						}
						PrevOtherOpen->SecondInv[MouseSlot] = SelectedItem;
						SelectedItem = nullptr;
					} else if (PrevOtherOpen->SecondInv[MouseSlot] != SelectedItem) {
						{
							Msg = "You cannot combine these two items.";
							MsgTimer = 350.0f;
						}
					}
				}
				SelectedItem = nullptr;
			}
		}

		if (Fullscreen) DrawImage(CursorIMG, ScaledMouseX(), ScaledMouseY());
		if (closedInv & int(!InvOpen)) {
			ResumeSounds();
			OtherOpen = nullptr;
			MouseXSpeed();
			MouseYSpeed();
			MouseZSpeed();
			mouse_x_speed_1 = 0.0f;
			mouse_y_speed_1 = 0.0f;
		}

	} else if (InvOpen) {
		if (PlayerRoom->roomTemplate->Name == "gatea") {
			HideEntity(Fog);
			CameraFogRange(Camera, 5.0f, 30.0f);
			CameraFogColor(Camera, 200.0f, 200.0f, 200.0f);
			CameraClsColor(Camera, 200.0f, 200.0f, 200.0f);
			CameraRange(Camera, 0.05f, 30.0f);
		} else if ((PlayerRoom->roomTemplate->Name == "exit1") & (EntityY(Collider) > 1040.0f * RoomScale)) {
			HideEntity(Fog);
			CameraFogRange(Camera, 5.0f, 45.0f);
			CameraFogColor(Camera, 200.0f, 200.0f, 200.0f);
			CameraClsColor(Camera, 200.0f, 200.0f, 200.0f);
			CameraRange(Camera, 0.05f, 60.0f);
		}

		SelectedDoor = nullptr;

		width = 70;
		height = 70;
		spacing = 35;

		x = (GraphicWidth >> 1) - ((((width * MaxItemAmount) >> 1) + spacing * (MaxItemAmount / 2 - 1)) >> 1);
		y = (GraphicHeight >> 1) - height;

		ItemAmount = 0;
		for (n = 0; n <= MaxItemAmount - 1; n++) {
			isMouseOn = 0;
			if ((ScaledMouseX() > x) & (ScaledMouseX() < x + width)) {
				if ((ScaledMouseY() > y) & (ScaledMouseY() < y + height)) {
					isMouseOn = 1;
				}
			}

			if (Inventory(n) != nullptr) {
				Color(200, 200, 200);
				if (std::string sel = Inventory(n)->itemtemplate->tempname; sel == "gasmask") {
					if (WearingGasMask == 1) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "supergasmask") {
					if (WearingGasMask == 2) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "gasmask3") {
					if (WearingGasMask == 3) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "hazmatsuit") {
					if (WearingHazmat == 1) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "hazmatsuit2") {
					if (WearingHazmat == 2) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "hazmatsuit3") {
					if (WearingHazmat == 3) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "vest") {
					if (WearingVest == 1) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "finevest") {
					if (WearingVest == 2) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "scp714") {
					if (Wearing714 == 1) Rect(x - 3, y - 3, width + 6, height + 6);
					// BoH items
					// Case "ring"
					//	If Wearing714=2 Then Rect(x - 3, y - 3, width + 6, height + 6)
					// Case "scp178"
					//	If Wearing178=1 Then Rect(x - 3, y - 3, width + 6, height + 6)
					// Case "glasses"
					//	If Wearing178=2 Then Rect(x - 3, y - 3, width + 6, height + 6)
				} else if (sel == "nvgoggles") {
					if (WearingNightVision == 1) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "supernv") {
					if (WearingNightVision == 2) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "scp1499") {
					if (Wearing1499 == 1) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "super1499") {
					if (Wearing1499 == 2) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "finenvgoggles") {
					if (WearingNightVision == 3) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "scp427") {
					if (I_427->Using == 1) Rect(x - 3, y - 3, width + 6, height + 6);
				}
			}

			if (isMouseOn) {
				MouseSlot = n;
				Color(255, 0, 0);
				Rect(x - 1, y - 1, width + 2, height + 2);
			}

			Color(255, 255, 255);
			DrawFrame(x, y, width, height, x % 64, x % 64);

			if (Inventory(n) != nullptr) {
				if (SelectedItem != Inventory(n) || isMouseOn) {
					DrawImage(Inventory(n)->invimg, x + (width >> 1) - 32, y + (height >> 1) - 32);
				}
			}

			if (Inventory(n) != nullptr && SelectedItem != Inventory(n)) {
				// drawimage(Inventory(n).InvIMG, x + width / 2 - 32, y + height / 2 - 32)
				if (isMouseOn) {
					if (SelectedItem == nullptr) {
						if (MouseHit1) {
							SelectedItem = Inventory(n);
							MouseHit1 = 0;

							if (DoubleClick) {
								if ((WearingHazmat > 0) & (Instr(SelectedItem->itemtemplate->tempname, "hazmatsuit") == 0)) {
									Msg = "You cannot use any items while wearing a hazmat suit.";
									MsgTimer = 350.0f;
									SelectedItem = nullptr;
									return;
								}
								if (Inventory(n)->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(Inventory(n)->itemtemplate->sound));
								InvOpen = 0;
								DoubleClick = 0;
							}
						}

						AASetFont(Font1);
						Color(0, 0, 0);
						AAText(x + (width >> 1) + 1, y + height + spacing - 15 + 1, Inventory(n)->name, 1);
						Color(255, 255, 255);
						AAText(x + (width >> 1), y + height + spacing - 15, Inventory(n)->name, 1);
					}
				}

				ItemAmount++;
			} else {
				if (isMouseOn & MouseHit1) {
					for (z = 0; z <= MaxItemAmount - 1; z++) {
						if (Inventory(z) == SelectedItem) Inventory(z) = nullptr;
					}
					Inventory(n) = SelectedItem;
				}
			}

			x = x + width + spacing;
			if (n == 4) {
				y += height * 2;
				x = (GraphicWidth >> 1) - ((((width * MaxItemAmount) >> 1) + spacing * (MaxItemAmount / 2 - 1)) >> 1);
			}
		}

		if (SelectedItem != nullptr) {
			if (MouseDown1) {
				if (MouseSlot == 66) {
					DrawImage(SelectedItem->invimg, ScaledMouseX() - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), ScaledMouseY() - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));
				} else if (SelectedItem != Inventory(MouseSlot)) {
					DrawImage(SelectedItem->invimg, ScaledMouseX() - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), ScaledMouseY() - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));
				}
			} else {
				if (MouseSlot == 66) {
					if (SelectedItem->itemtemplate->tempname == "vest" || SelectedItem->itemtemplate->tempname == "finevest" || SelectedItem->itemtemplate->tempname == "hazmatsuit" || SelectedItem->itemtemplate->tempname == "hazmatsuit2" || SelectedItem->itemtemplate->tempname == "hazmatsuit3") {
						Msg = "Double click on this item to take it off.";
						MsgTimer = 350.0f;
					} else if (SelectedItem->itemtemplate->tempname == "scp1499" || SelectedItem->itemtemplate->tempname == "super1499") {
						if (Wearing1499 > 0) {
							Msg = "Double click on this item to take it off.";
							MsgTimer = 350.0f;
						} else {
							DropItem(SelectedItem);
							SelectedItem = nullptr;
							InvOpen = 0;
						}
					} else {
						DropItem(SelectedItem);
						SelectedItem = nullptr;
						InvOpen = 0;
					}

					MoveMouse(viewport_center_x, viewport_center_y);
				} else {
					if (Inventory(MouseSlot) == nullptr) {
						for (z = 0; z <= MaxItemAmount - 1; z++) {
							if (Inventory(z) == SelectedItem) Inventory(z) = nullptr;
						}
						Inventory(MouseSlot) = SelectedItem;
						SelectedItem = nullptr;
					} else if (Inventory(MouseSlot) != SelectedItem) {
						if (SelectedItem->itemtemplate->tempname == "paper" || SelectedItem->itemtemplate->tempname == "key1" || SelectedItem->itemtemplate->tempname == "key2" || SelectedItem->itemtemplate->tempname == "key3" || SelectedItem->itemtemplate->tempname == "key4" || SelectedItem->itemtemplate->tempname == "key5" || SelectedItem->itemtemplate->tempname == "key6" || SelectedItem->itemtemplate->tempname == "misc" || SelectedItem->itemtemplate->tempname == "oldpaper" || SelectedItem->itemtemplate->tempname == "badge" || SelectedItem->itemtemplate->tempname == "ticket" || SelectedItem->itemtemplate->tempname == "25ct" || SelectedItem->itemtemplate->tempname == "coin" || SelectedItem->itemtemplate->tempname == "key" || SelectedItem->itemtemplate->tempname == "scp860") {
							if (Inventory(MouseSlot)->itemtemplate->tempname == "clipboard") {
								// Add an item to clipboard
								added = nullptr;
								b = SelectedItem->itemtemplate->tempname;
								b2 = SelectedItem->itemtemplate->name;
								if ((b != "misc" && b != "25ct" && b != "coin" && b != "key" && b != "scp860" && b != "scp714") || (b2 == "Playing Card" || b2 == "Mastercard")) {
									for (c = 0; c <= Inventory(MouseSlot)->invSlots - 1; c++) {
										if (Inventory(MouseSlot)->SecondInv[c] == nullptr) {
											if (SelectedItem != nullptr) {
												Inventory(MouseSlot)->SecondInv[c] = SelectedItem;
												Inventory(MouseSlot)->state = 1.0f;
												SetAnimTime(Inventory(MouseSlot)->model, 0.0f);
												Inventory(MouseSlot)->invimg = Inventory(MouseSlot)->itemtemplate->invimg;

												for (ri = 0; ri <= MaxItemAmount - 1; ri++) {
													if (Inventory(ri) == SelectedItem) {
														Inventory(ri) = nullptr;
														PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
													}
												}
												added = SelectedItem;
												SelectedItem = nullptr;
												break;
											}
										}
									}
									if (SelectedItem != nullptr) {
										Msg = "The paperclip is not strong enough to hold any more items.";
									} else {
										if (added->itemtemplate->tempname == "paper" || added->itemtemplate->tempname == "oldpaper") {
											Msg = "This document was added to the clipboard.";
										} else if (added->itemtemplate->tempname == "badge") {
											Msg = added->itemtemplate->name + " was added to the clipboard.";
										} else {
											Msg = "The " + added->itemtemplate->name + " was added to the clipboard.";
										}
									}
									MsgTimer = 350.0f;
								} else {
									Msg = "You cannot combine these two items.";
									MsgTimer = 350.0f;
								}
							} else if (Inventory(MouseSlot)->itemtemplate->tempname == "wallet") {
								// Add an item to clipboard
								added = nullptr;
								b = SelectedItem->itemtemplate->tempname;
								b2 = SelectedItem->itemtemplate->name;
								if ((b != "misc" && b != "paper" && b != "oldpaper") || (b2 == "Playing Card" || b2 == "Mastercard")) {
									for (c = 0; c <= Inventory(MouseSlot)->invSlots - 1; c++) {
										if (Inventory(MouseSlot)->SecondInv[c] == nullptr) {
											if (SelectedItem != nullptr) {
												Inventory(MouseSlot)->SecondInv[c] = SelectedItem;
												Inventory(MouseSlot)->state = 1.0f;
												if (b != "25ct" && b != "coin" && b != "key" && b != "scp860") {
													SetAnimTime(Inventory(MouseSlot)->model, 3.0f);
												}
												Inventory(MouseSlot)->invimg = Inventory(MouseSlot)->itemtemplate->invimg;

												for (ri = 0; ri <= MaxItemAmount - 1; ri++) {
													if (Inventory(ri) == SelectedItem) {
														Inventory(ri) = nullptr;
														PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
													}
												}
												added = SelectedItem;
												SelectedItem = nullptr;
												break;
											}
										}
									}
									if (SelectedItem != nullptr) {
										Msg = "The wallet is full.";
									} else {
										Msg = "You put " + added->itemtemplate->name + " into the wallet.";
									}

									MsgTimer = 350.0f;
								} else {
									Msg = "You cannot combine these two items.";
									MsgTimer = 350.0f;
								}
							} else {
								Msg = "You cannot combine these two items.";
								MsgTimer = 350.0f;
							}
							SelectedItem = nullptr;

						} else if (SelectedItem->itemtemplate->tempname == "battery" || SelectedItem->itemtemplate->tempname == "bat") {
							if (std::string sel2 = Inventory(MouseSlot)->itemtemplate->name; sel2 == "S-NAV Navigator" || sel2 == "S-NAV 300 Navigator" || sel2 == "S-NAV 310 Navigator") {
								if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
								RemoveItem(SelectedItem);
								SelectedItem = nullptr;
								Inventory(MouseSlot)->state = 100.0f;
								Msg = "You replaced the navigator's battery.";
								MsgTimer = 350.0f;
							} else if (sel2 == "S-NAV Navigator Ultimate") {
								Msg = "There seems to be no place for batteries in this navigator.";
								MsgTimer = 350.0f;
							} else if (sel2 == "Radio Transceiver") {
								if (std::string sel3 = Inventory(MouseSlot)->itemtemplate->tempname; sel3 == "fineradio" || sel3 == "veryfineradio") {
									Msg = "There seems to be no place for batteries in this radio.";
									MsgTimer = 350.0f;
								} else if (sel3 == "18vradio") {
									Msg = "The battery does not fit inside this radio.";
									MsgTimer = 350.0f;
								} else if (sel3 == "radio") {
									if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
									RemoveItem(SelectedItem);
									SelectedItem = nullptr;
									Inventory(MouseSlot)->state = 100.0f;
									Msg = "You replaced the radio's battery.";
									MsgTimer = 350.0f;
								}
							} else if (sel2 == "Night Vision Goggles") {
								std::string nvname = Inventory(MouseSlot)->itemtemplate->tempname;
								if (nvname == "nvgoggles" || nvname == "supernv") {
									if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
									RemoveItem(SelectedItem);
									SelectedItem = nullptr;
									Inventory(MouseSlot)->state = 1000.0f;
									Msg = "You replaced the goggles' battery.";
									MsgTimer = 350.0f;
								} else {
									Msg = "There seems to be no place for batteries in these night vision goggles.";
									MsgTimer = 350.0f;
								}
							} else {
								Msg = "You cannot combine these two items.";
								MsgTimer = 350.0f;
							}
						} else if (SelectedItem->itemtemplate->tempname == "18vbat") {
							if (std::string sel4 = Inventory(MouseSlot)->itemtemplate->name; sel4 == "S-NAV Navigator" || sel4 == "S-NAV 300 Navigator" || sel4 == "S-NAV 310 Navigator") {
								Msg = "The battery does not fit inside this navigator.";
								MsgTimer = 350.0f;
							} else if (sel4 == "S-NAV Navigator Ultimate") {
								Msg = "There seems to be no place for batteries in this navigator.";
								MsgTimer = 350.0f;
							} else if (sel4 == "Radio Transceiver") {
								if (std::string sel5 = Inventory(MouseSlot)->itemtemplate->tempname; sel5 == "fineradio" || sel5 == "veryfineradio") {
									Msg = "There seems to be no place for batteries in this radio.";
									MsgTimer = 350.0f;
								} else if (sel5 == "18vradio") {
									if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
									RemoveItem(SelectedItem);
									SelectedItem = nullptr;
									Inventory(MouseSlot)->state = 100.0f;
									Msg = "You replaced the radio's battery.";
									MsgTimer = 350.0f;
								}
							} else {
								Msg = "You cannot combine these two items.";
								MsgTimer = 350.0f;
							}
						} else {
							Msg = "You cannot combine these two items.";
							MsgTimer = 350.0f;
						}
					}
				}
				SelectedItem = nullptr;
			}
		}

		if (Fullscreen) DrawImage(CursorIMG, ScaledMouseX(), ScaledMouseY());

		if (InvOpen == 0) {
			ResumeSounds();
			MouseXSpeed();
			MouseYSpeed();
			MouseZSpeed();
			mouse_x_speed_1 = 0.0f;
			mouse_y_speed_1 = 0.0f;
		}
	} else { // invopen = False

		if (SelectedItem != nullptr) {
			if (core::coverage::on() && core::get(SelectedItem->itemtemplate)) core::coverage::hit("item", SelectedItem->itemtemplate->tempname);
			if (SelectedItem->itemtemplate->tempname == "nvgoggles") {
				if (Wearing1499 == 0 && WearingHazmat == 0) {
					if (WearingNightVision == 1) {
						Msg = "You removed the goggles.";
						CameraFogFar = StoredCameraFogFar;
					} else {
						Msg = "You put on the goggles.";
						if (WearingNightVision) CameraFogFar = StoredCameraFogFar;
						WearingGasMask = 0;
						WearingNightVision = 0;
						StoredCameraFogFar = CameraFogFar;
						CameraFogFar = 30.0f;
					}

					WearingNightVision = !WearingNightVision;
				} else if (Wearing1499 > 0) {
					Msg = "You need to take off SCP-1499 in order to put on the goggles.";
				} else {
					Msg = "You need to take off the hazmat suit in order to put on the goggles.";
				}
				SelectedItem = nullptr;
				MsgTimer = 350.0f;
			} else if (SelectedItem->itemtemplate->tempname == "supernv") {
				if (Wearing1499 == 0 && WearingHazmat == 0) {
					if (WearingNightVision == 2) {
						Msg = "You removed the goggles.";
						CameraFogFar = StoredCameraFogFar;
					} else {
						Msg = "You put on the goggles.";
						if (WearingNightVision) CameraFogFar = StoredCameraFogFar;
						WearingGasMask = 0;
						WearingNightVision = 0;
						StoredCameraFogFar = CameraFogFar;
						CameraFogFar = 30.0f;
					}

					WearingNightVision = int(!WearingNightVision) * 2;
				} else if (Wearing1499 > 0) {
					Msg = "You need to take off SCP-1499 in order to put on the goggles.";
				} else {
					Msg = "You need to take off the hazmat suit in order to put on the goggles.";
				}
				SelectedItem = nullptr;
				MsgTimer = 350.0f;
			} else if (SelectedItem->itemtemplate->tempname == "finenvgoggles") {
				if (Wearing1499 == 0 && WearingHazmat == 0) {
					if (WearingNightVision == 3) {
						Msg = "You removed the goggles.";
						CameraFogFar = StoredCameraFogFar;
					} else {
						Msg = "You put on the goggles.";
						if (WearingNightVision) CameraFogFar = StoredCameraFogFar;
						WearingGasMask = 0;
						WearingNightVision = 0;
						StoredCameraFogFar = CameraFogFar;
						CameraFogFar = 30.0f;
					}

					WearingNightVision = int(!WearingNightVision) * 3;
				} else if (Wearing1499 > 0) {
					Msg = "You need to take off SCP-1499 in order to put on the goggles.";
				} else {
					Msg = "You need to take off the hazmat suit in order to put on the goggles.";
				}
				SelectedItem = nullptr;
				MsgTimer = 350.0f;
			} else if (SelectedItem->itemtemplate->tempname == "ring") {
				if (Wearing714 == 2) {
					Msg = "You removed the ring.";
					Wearing714 = 0;
				} else {
					// Achievements(Achv714)=True
					Msg = "You put on the ring.";
					Wearing714 = 2;
				}
				MsgTimer = 350.0f;
				SelectedItem = nullptr;
			} else if (SelectedItem->itemtemplate->tempname == "1123") {
				if (!(Wearing714 == 1)) {
					if (PlayerRoom->roomTemplate->Name != "room1123") {
						ShowEntity(Light);
						LightFlash = 7.0f;
						PlaySound_Strict(LoadTempSound("SFX\\SCP\\1123\\Touch.ogg"));
						DeathMSG = "Subject D-9341 was shot dead after attempting to attack a member of Nine-Tailed Fox. Surveillance tapes show that the subject had been ";
						DeathMSG = DeathMSG + "wandering around the site approximately 9 minutes prior, shouting the phrase " + Chr(34) + "get rid of the four pests" + Chr(34);
						DeathMSG += " in chinese. SCP-1123 was found in [REDACTED] nearby, suggesting the subject had come into physical contact with it. How ";
						DeathMSG += "exactly SCP-1123 was removed from its containment chamber is still unknown.";
						Kill();
						return;
					}
					for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
						if (e->EventName == "room1123") {
							if (bbEq(e->EventState, 0.0f)) {
								ShowEntity(Light);
								LightFlash = 3.0f;
								PlaySound_Strict(LoadTempSound("SFX\\SCP\\1123\\Touch.ogg"));
							}
							e->EventState = Max(1.0f, e->EventState);
							break;
						}
					}
				}
			} else if (SelectedItem->itemtemplate->tempname == "battery") {
				// InvOpen = True
			} else if (SelectedItem->itemtemplate->tempname == "key1" || SelectedItem->itemtemplate->tempname == "key2" || SelectedItem->itemtemplate->tempname == "key3" || SelectedItem->itemtemplate->tempname == "key4" || SelectedItem->itemtemplate->tempname == "key5" || SelectedItem->itemtemplate->tempname == "key6" || SelectedItem->itemtemplate->tempname == "keyomni" || SelectedItem->itemtemplate->tempname == "scp860" || SelectedItem->itemtemplate->tempname == "hand" || SelectedItem->itemtemplate->tempname == "hand2" || SelectedItem->itemtemplate->tempname == "25ct") {
				DrawImage(SelectedItem->itemtemplate->invimg, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));
			} else if (SelectedItem->itemtemplate->tempname == "scp513") {
				PlaySound_Strict(LoadTempSound("SFX\\SCP\\513\\Bell1.ogg"));

				if (Curr5131 == nullptr) {
					Curr5131 = CreateNPC(NPCtype5131, 0.0f, 0.0f, 0.0f);
				}
				SelectedItem = nullptr;
			} else if (SelectedItem->itemtemplate->tempname == "scp500") {
				if (CanUseItem(0, 0, 1)) {
					GiveAchievement(Achv::Scp500);

					if (Infect > 0.0f) {
						Msg = "You swallowed the pill. Your nausea is fading.";
					} else {
						Msg = "You swallowed the pill.";
					}
					MsgTimer = 490.0f;

					DeathTimer = 0.0f;
					Infect = 0.0f;
					Stamina = 100.0f;
					for (i = 0; i <= 5; i++) {
						SCP1025state[i] = 0.0f;
					}
					if (StaminaEffect > 1.0f) {
						StaminaEffect = 1.0f;
						StaminaEffectTimer = 0.0f;
					}

					RemoveItem(SelectedItem);
					SelectedItem = nullptr;
				}
			} else if (SelectedItem->itemtemplate->tempname == "veryfinefirstaid") {
				if (CanUseItem(0, 0, 1)) {
					switch (Rand(5)) {
						case 1: {
							Injuries = 3.5f;
							Msg = "You started bleeding heavily.";
							MsgTimer = 490.0f;
							break;
						}
						case 2: {
							Injuries = 0.0f;
							Bloodloss = 0.0f;
							Msg = "Your wounds are healing up rapidly.";
							MsgTimer = 490.0f;
							break;
						}
						case 3: {
							Injuries = Max(0.0f, Injuries - Rnd(0.5f, 3.5f));
							Bloodloss = Max(0.0f, Bloodloss - Rnd(10.0f, 100.0f));
							Msg = "You feel much better.";
							MsgTimer = 490.0f;
							break;
						}
						case 4: {
							BlurTimer = 10000.0f;
							Bloodloss = 0.0f;
							Msg = "You feel nauseated.";
							MsgTimer = 490.0f;
							break;
						}
						case 5: {
							BlinkTimer = -10.0f;
							std::string roomname = PlayerRoom->roomTemplate->Name;
							if (int(roomname == "dimension1499" || roomname == "gatea") | ((roomname == "exit1") & (EntityY(Collider) > 1040.0f * RoomScale))) {
								Injuries = 2.5f;
								Msg = "You started bleeding heavily.";
								MsgTimer = 490.0f;
							} else {
								for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
									if (r->roomTemplate->Name == "pocketdimension") {
										PositionEntity(Collider, EntityX(r->obj), 0.8f, EntityZ(r->obj));
										ResetEntity(Collider);
										UpdateDoors();
										UpdateRooms();
										PlaySound_Strict(Use914SFX);
										DropSpeed = 0.0f;
										Curr106->State = -2500.0f;
										break;
									}
								}
								Msg = "For some inexplicable reason, you find yourself inside the pocket dimension.";
								MsgTimer = 560.0f;
							}
							break;
						}
					}

					RemoveItem(SelectedItem);
				}
			} else if (SelectedItem->itemtemplate->tempname == "firstaid" || SelectedItem->itemtemplate->tempname == "finefirstaid" || SelectedItem->itemtemplate->tempname == "firstaid2") {
				if (bbEq(Bloodloss, 0.0f) && bbEq(Injuries, 0.0f)) {
					Msg = "You do not need to use a first aid kit right now.";
					MsgTimer = 350.0f;
					SelectedItem = nullptr;
				} else {
					if (CanUseItem(0, 1, 1)) {
						CurrSpeed = CurveValue(0.0f, CurrSpeed, 5.0f);
						Crouch = 1;

						DrawImage(SelectedItem->itemtemplate->invimg, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));

						width = 300;
						height = 20;
						x = (GraphicWidth >> 1) - (width >> 1);
						y = (GraphicHeight >> 1) + 80;
						Rect(x, y, width + 4, height, 0);
						for (i = 1; i <= bbInt(float(width - 2) * (SelectedItem->state / 100.0f) / 10.0f); i++) {
							DrawImage(BlinkMeterIMG, x + 3 + 10 * (i - 1), y + 3);
						}

						SelectedItem->state = Min(SelectedItem->state + FPSfactor / 5.0f, 100.0f);

						if (bbEq(SelectedItem->state, 100.0f)) {
							if (SelectedItem->itemtemplate->tempname == "finefirstaid") {
								Bloodloss = 0.0f;
								Injuries = Max(0.0f, Injuries - 2.0f);
								if (bbEq(Injuries, 0.0f)) {
									Msg = "You bandaged the wounds and took a painkiller. You feel fine.";
								} else if (Injuries > 1.0f) {
									Msg = "You bandaged the wounds and took a painkiller, but you were not able to stop the bleeding.";
								} else {
									Msg = "You bandaged the wounds and took a painkiller, but you still feel sore.";
								}
								MsgTimer = 350.0f;
								RemoveItem(SelectedItem);
							} else {
								Bloodloss = Max(0.0f, Bloodloss - float(Rand(10, 20)));
								if (Injuries >= 2.5f) {
									Msg = "The wounds were way too severe to staunch the bleeding completely.";
									Injuries = Max(2.5f, Injuries - Rnd(0.3f, 0.7f));
								} else if (Injuries > 1.0f) {
									Injuries = Max(0.5f, Injuries - Rnd(0.5f, 1.0f));
									if (Injuries > 1.0f) {
										Msg = "You bandaged the wounds but were unable to staunch the bleeding completely.";
									} else {
										Msg = "You managed to stop the bleeding.";
									}
								} else {
									if (Injuries > 0.5f) {
										Injuries = 0.5f;
										Msg = "You took a painkiller, easing the pain slightly.";
									} else {
										Injuries = 0.5f;
										Msg = "You took a painkiller, but it still hurts to walk.";
									}
								}

								if (SelectedItem->itemtemplate->tempname == "firstaid2") {
									switch (Rand(6)) {
										case 1: {
											SuperMan = 1;
											Msg = "You have becomed overwhelmedwithadrenalineholyshitWOOOOOO~!";
											break;
										}
										case 2: {
											InvertMouse = !InvertMouse;
											Msg = "You suddenly find it very difficult to turn your head.";
											break;
										}
										case 3: {
											BlurTimer = 5000.0f;
											Msg = "You feel nauseated.";
											break;
										}
										case 4: {
											BlinkEffect = 0.6f;
											BlinkEffectTimer = float(Rand(20, 30));
											break;
										}
										case 5: {
											Bloodloss = 0.0f;
											Injuries = 0.0f;
											Msg = "You bandaged the wounds. The bleeding stopped completely and you feel fine.";
											break;
										}
										case 6: {
											Msg = "You bandaged the wounds and blood started pouring heavily through the bandages.";
											Injuries = 3.5f;
											break;
										}
									}
								}

								MsgTimer = 350.0f;
								RemoveItem(SelectedItem);
							}
						}
					}
				}
			} else if (SelectedItem->itemtemplate->tempname == "eyedrops") {
				if (CanUseItem(0, 0, 0)) {
					if (!(Wearing714 == 1)) { // wtf is this
						BlinkEffect = 0.6f;
						BlinkEffectTimer = float(Rand(20, 30));
						BlurTimer = 200.0f;
					}
					RemoveItem(SelectedItem);
				}
			} else if (SelectedItem->itemtemplate->tempname == "fineeyedrops") {
				if (CanUseItem(0, 0, 0)) {
					if (!(Wearing714 == 1)) {
						BlinkEffect = 0.4f;
						BlinkEffectTimer = float(Rand(30, 40));
						Bloodloss = Max(Bloodloss - 1.0f, 0.0f);
						BlurTimer = 200.0f;
					}
					RemoveItem(SelectedItem);
				}
			} else if (SelectedItem->itemtemplate->tempname == "supereyedrops") {
				if (CanUseItem(0, 0, 0)) {
					if (!(Wearing714 == 1)) {
						BlinkEffect = 0.0f;
						BlinkEffectTimer = 60.0f;
						EyeStuck = 10000.0f;
					}
					BlurTimer = 1000.0f;
					RemoveItem(SelectedItem);
				}
			} else if (SelectedItem->itemtemplate->tempname == "paper" || SelectedItem->itemtemplate->tempname == "ticket") {
				if (SelectedItem->itemtemplate->img == 0) {
					if (SelectedItem->itemtemplate->name == "Burnt Note") {
						SelectedItem->itemtemplate->img = LoadImage_Strict("GFX\\items\\bn.it");
						SetBuffer(ImageBuffer(SelectedItem->itemtemplate->img));
						Color(0, 0, 0);
						AAText(277, 469, bbStr(AccessCode), 1, 1);
						Color(255, 255, 255);
						SetBuffer(BackBuffer());
					} else if (SelectedItem->itemtemplate->name == "Document SCP-372") {
						SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);
						SelectedItem->itemtemplate->img = ResizeImage2(SelectedItem->itemtemplate->img, bbInt(float(ImageWidth(SelectedItem->itemtemplate->img)) * MenuScale), bbInt(float(ImageHeight(SelectedItem->itemtemplate->img)) * MenuScale));

						SetBuffer(ImageBuffer(SelectedItem->itemtemplate->img));
						Color(37, 45, 137);
						AASetFont(Font5);
						temp = AccessCode * 3 % 10000;
						if (temp < 1000) temp += 1000;
						AAText(bbInt(383.0f * MenuScale), bbInt(734.0f * MenuScale), bbStr(temp), 1, 1);
						Color(255, 255, 255);
						SetBuffer(BackBuffer());
					} else if (SelectedItem->itemtemplate->name == "Movie Ticket") {
						// don't resize because it messes up the masking
						SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);

						if (bbEq(SelectedItem->state, 0.0f)) {
							Msg = Chr(34) + "Hey, I remember this movie!" + Chr(34);
							MsgTimer = 700.0f;
							PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\NostalgiaCancer" + bbStr(Rand(1, 5)) + ".ogg"));
							SelectedItem->state = 1.0f;
						}
					} else {
						SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);
						SelectedItem->itemtemplate->img = ResizeImage2(SelectedItem->itemtemplate->img, bbInt(float(ImageWidth(SelectedItem->itemtemplate->img)) * MenuScale), bbInt(float(ImageHeight(SelectedItem->itemtemplate->img)) * MenuScale));
					}

					MaskImage(SelectedItem->itemtemplate->img, 255, 0, 255);
				}

				DrawImage(SelectedItem->itemtemplate->img, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->img) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->img) >> 1));
			} else if (SelectedItem->itemtemplate->tempname == "scp1025") {
				GiveAchievement(Achv::Scp1025);
				if (SelectedItem->itemtemplate->img == 0) {
					SelectedItem->state = float(Rand(0, 5));
					SelectedItem->itemtemplate->img = LoadImage_Strict("GFX\\items\\1025\\1025_" + bbStr(bbInt(SelectedItem->state)) + ".jpg");
					SelectedItem->itemtemplate->img = ResizeImage2(SelectedItem->itemtemplate->img, bbInt(float(ImageWidth(SelectedItem->itemtemplate->img)) * MenuScale), bbInt(float(ImageHeight(SelectedItem->itemtemplate->img)) * MenuScale));

					MaskImage(SelectedItem->itemtemplate->img, 255, 0, 255);
				}

				if (!Wearing714) SCP1025state[bbInt(SelectedItem->state)] = Max(1.0f, SCP1025state[bbInt(SelectedItem->state)]);

				DrawImage(SelectedItem->itemtemplate->img, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->img) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->img) >> 1));
			} else if (SelectedItem->itemtemplate->tempname == "cup") {
				if (CanUseItem(0, 0, 1)) {
					SelectedItem->name = Trim(Lower(SelectedItem->name));
					if (Left(SelectedItem->name, bbInt(Min(6.0f, float(Len(SelectedItem->name))))) == "cup of") {
						SelectedItem->name = Right(SelectedItem->name, Len(SelectedItem->name) - 7);
					} else if (Left(SelectedItem->name, bbInt(Min(8.0f, float(Len(SelectedItem->name))))) == "a cup of") {
						SelectedItem->name = Right(SelectedItem->name, Len(SelectedItem->name) - 9);
					}

					// the state of refined items is more than 1.0 (fine setting increases it by 1, very fine doubles it)
					x2 = SelectedItem->state + 1.0f;

					std::string iniStr = "DATA\\SCP-294.ini";

					int loc = GetINISectionLocation(iniStr, SelectedItem->name);

					// Stop

					strtemp = GetINIString2(iniStr, loc, "message");
					if (strtemp != "") {
						Msg = strtemp;
						MsgTimer = 420.0f;
					}

					int tmp3 = GetINIInt2(iniStr, loc, "lethal");
					if (tmp3 | GetINIInt2(iniStr, loc, "deathtimer")) {
						DeathMSG = GetINIString2(iniStr, loc, "deathmessage");
						if (GetINIInt2(iniStr, loc, "lethal")) Kill();
					}
					BlurTimer = float(GetINIInt2(iniStr, loc, "blur") * 70); // *temp
					if (bbEq(VomitTimer, 0.0f)) VomitTimer = float(GetINIInt2(iniStr, loc, "vomit"));
					CameraShakeTimer = bbFloat(GetINIString2(iniStr, loc, "camerashake"));
					Injuries = Max(Injuries + bbFloat(GetINIString2(iniStr, loc, "damage")), 0.0f); // *temp
					Bloodloss = Max(Bloodloss + float(GetINIInt2(iniStr, loc, "blood loss")), 0.0f); // *temp
					strtemp = GetINIString2(iniStr, loc, "sound");
					if (strtemp != "") {
						PlaySound_Strict(LoadTempSound(strtemp));
					}
					if (GetINIInt2(iniStr, loc, "stomachache")) SCP1025state[3] = 1.0f;

					DeathTimer = float(GetINIInt2(iniStr, loc, "deathtimer") * 70);

					BlinkEffect = bbFloat(GetINIString2(iniStr, loc, "blink effect", "1.0")) * x2;
					BlinkEffectTimer = bbFloat(GetINIString2(iniStr, loc, "blink effect timer", "1.0")) * x2;

					StaminaEffect = bbFloat(GetINIString2(iniStr, loc, "stamina effect", "1.0")) * x2;
					StaminaEffectTimer = bbFloat(GetINIString2(iniStr, loc, "stamina effect timer", "1.0")) * x2;

					strtemp = GetINIString2(iniStr, loc, "refusemessage");
					if (strtemp != "") {
						Msg = strtemp;
						MsgTimer = 420.0f;
					} else {
						it = CreateItem("Empty Cup", "emptycup", 0.0f, 0.0f, 0.0f);
						it->Picked = 1;
						for (i = 0; i <= MaxItemAmount - 1; i++) {
							if (Inventory(i) == SelectedItem) {
								Inventory(i) = it;
								break;
							}
						}
						EntityType(it->collider, HIT_ITEM);

						RemoveItem(SelectedItem);
					}

					SelectedItem = nullptr;
				}
			} else if (SelectedItem->itemtemplate->tempname == "syringe") {
				if (CanUseItem(0, 1, 1)) {
					HealTimer = 30.0f;
					StaminaEffect = 0.5f;
					StaminaEffectTimer = 20.0f;

					Msg = "You injected yourself with the syringe and feel a slight adrenaline rush.";
					MsgTimer = 560.0f;

					RemoveItem(SelectedItem);
				}
			} else if (SelectedItem->itemtemplate->tempname == "finesyringe") {
				if (CanUseItem(0, 1, 1)) {
					HealTimer = Rnd(20.0f, 40.0f);
					StaminaEffect = Rnd(0.5f, 0.8f);
					StaminaEffectTimer = Rnd(20.0f, 30.0f);

					Msg = "You injected yourself with the syringe and feel an adrenaline rush.";
					MsgTimer = 560.0f;

					RemoveItem(SelectedItem);
				}
			} else if (SelectedItem->itemtemplate->tempname == "veryfinesyringe") {
				if (CanUseItem(0, 1, 1)) {
					switch (Rand(3)) {
						case 1: {
							HealTimer = Rnd(40.0f, 60.0f);
							StaminaEffect = 0.1f;
							StaminaEffectTimer = 30.0f;
							Msg = "You injected yourself with the syringe and feel a huge adrenaline rush.";
							break;
						}
						case 2: {
							SuperMan = 1;
							Msg = "You injected yourself with the syringe and feel a humongous adrenaline rush.";
							break;
						}
						case 3: {
							VomitTimer = 30.0f;
							Msg = "You injected yourself with the syringe and feel a pain in your stomach.";
							break;
						}
					}

					MsgTimer = 560.0f;
					RemoveItem(SelectedItem);
				}
			} else if (SelectedItem->itemtemplate->tempname == "radio" || SelectedItem->itemtemplate->tempname == "18vradio" || SelectedItem->itemtemplate->tempname == "fineradio" || SelectedItem->itemtemplate->tempname == "veryfineradio") {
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
			} else if (SelectedItem->itemtemplate->tempname == "cigarette") {
				if (CanUseItem(0, 0, 1)) {
					if (bbEq(SelectedItem->state, 0.0f)) {
						SelectedItem->state = 1.0f; // before the switch: cases 3 and 6 delete the item
						switch (Rand(6)) {
							case 1: {
								Msg = Chr(34) + "I don't have anything to light it with. Umm, what about that... Nevermind." + Chr(34);
								break;
							}
							case 2: {
								Msg = "You are unable to get lit.";
								break;
							}
							case 3: {
								Msg = Chr(34) + "I quit that a long time ago." + Chr(34);
								RemoveItem(SelectedItem);
								break;
							}
							case 4: {
								Msg = Chr(34) + "Even if I wanted one, I have nothing to light it with." + Chr(34);
								break;
							}
							case 5: {
								Msg = Chr(34) + "Could really go for one now... Wish I had a lighter." + Chr(34);
								break;
							}
							case 6: {
								Msg = Chr(34) + "Don't plan on starting, even at a time like this." + Chr(34);
								RemoveItem(SelectedItem);
								break;
							}
						}
					} else {
						Msg = "You are unable to get lit.";
					}

					MsgTimer = 350.0f;
				}
			} else if (SelectedItem->itemtemplate->tempname == "420") {
				if (CanUseItem(0, 0, 1)) {
					if (Wearing714 == 1) {
						Msg = Chr(34) + "DUDE WTF THIS SHIT DOESN'T EVEN WORK" + Chr(34);
					} else {
						Msg = Chr(34) + "MAN DATS SUM GOOD ASS SHIT" + Chr(34);
						Injuries = Max(Injuries - 0.5f, 0.0f);
						BlurTimer = 500.0f;
						GiveAchievement(Achv::Scp420);
						PlaySound_Strict(LoadTempSound("SFX\\Music\\420J.ogg"));
					}
					MsgTimer = 350.0f;
					RemoveItem(SelectedItem);
				}
			} else if (SelectedItem->itemtemplate->tempname == "420s") {
				if (CanUseItem(0, 0, 1)) {
					if (Wearing714 == 1) {
						Msg = Chr(34) + "DUDE WTF THIS SHIT DOESN'T EVEN WORK" + Chr(34);
					} else {
						DeathMSG = "Subject D-9341 found in a comatose state in [DATA REDACTED]. The subject was holding what appears to be a cigarette while smiling widely. ";
						DeathMSG += "Chemical analysis of the cigarette has been inconclusive, although it seems to contain a high concentration of an unidentified chemical ";
						DeathMSG += "whose molecular structure is remarkably similar to that of tetrahydrocannabinol.";
						Msg = Chr(34) + "UH WHERE... WHAT WAS I DOING AGAIN... MAN I NEED TO TAKE A NAP..." + Chr(34);
						KillTimer = -1.0f;
					}
					MsgTimer = 420.0f;
					RemoveItem(SelectedItem);
				}
			} else if (SelectedItem->itemtemplate->tempname == "scp714") {
				if (Wearing714 == 1) {
					Msg = "You removed the ring.";
					Wearing714 = 0;
				} else {
					GiveAchievement(Achv::Scp714);
					Msg = "You put on the ring.";
					Wearing714 = 1;
				}
				MsgTimer = 350.0f;
				SelectedItem = nullptr;
			} else if (SelectedItem->itemtemplate->tempname == "hazmatsuit" || SelectedItem->itemtemplate->tempname == "hazmatsuit2" || SelectedItem->itemtemplate->tempname == "hazmatsuit3") {
				if (WearingVest == 0) {
					CurrSpeed = CurveValue(0.0f, CurrSpeed, 5.0f);

					DrawImage(SelectedItem->itemtemplate->invimg, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));

					width = 300;
					height = 20;
					x = (GraphicWidth >> 1) - (width >> 1);
					y = (GraphicHeight >> 1) + 80;
					Rect(x, y, width + 4, height, 0);
					for (i = 1; i <= bbInt(float(width - 2) * (SelectedItem->state / 100.0f) / 10.0f); i++) {
						DrawImage(BlinkMeterIMG, x + 3 + 10 * (i - 1), y + 3);
					}

					SelectedItem->state = Min(SelectedItem->state + FPSfactor / 4.0f, 100.0f);

					if (bbEq(SelectedItem->state, 100.0f)) {
						if (WearingHazmat > 0) {
							Msg = "You removed the hazmat suit.";
							WearingHazmat = 0;
							DropItem(SelectedItem);
						} else {
							if (SelectedItem->itemtemplate->tempname == "hazmatsuit") {
								// Msg = "Hazmat1."
								WearingHazmat = 1;
							} else if (SelectedItem->itemtemplate->tempname == "hazmatsuit2") {
								// Msg = "Hazmat2."
								WearingHazmat = 2;
							} else {
								// Msg = "Hazmat3."
								WearingHazmat = 3;
							}
							if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
							Msg = "You put on the hazmat suit.";
							if (WearingNightVision) CameraFogFar = StoredCameraFogFar;
							WearingGasMask = 0;
							WearingNightVision = 0;
						}
						SelectedItem->state = 0.0f;
						MsgTimer = 350.0f;
						SelectedItem = nullptr;
					}
				}
			} else if (SelectedItem->itemtemplate->tempname == "vest" || SelectedItem->itemtemplate->tempname == "finevest") {
				CurrSpeed = CurveValue(0.0f, CurrSpeed, 5.0f);

				DrawImage(SelectedItem->itemtemplate->invimg, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));

				width = 300;
				height = 20;
				x = (GraphicWidth >> 1) - (width >> 1);
				y = (GraphicHeight >> 1) + 80;
				Rect(x, y, width + 4, height, 0);
				for (i = 1; i <= bbInt(float(width - 2) * (SelectedItem->state / 100.0f) / 10.0f); i++) {
					DrawImage(BlinkMeterIMG, x + 3 + 10 * (i - 1), y + 3);
				}

				SelectedItem->state = Min(SelectedItem->state + FPSfactor / (2.0f + 0.5f * float(SelectedItem->itemtemplate->tempname == "finevest")), 100.0f);

				if (bbEq(SelectedItem->state, 100.0f)) {
					if (WearingVest > 0) {
						Msg = "You removed the vest.";
						WearingVest = 0;
						DropItem(SelectedItem);
					} else {
						if (SelectedItem->itemtemplate->tempname == "vest") {
							Msg = "You put on the vest and feel slightly encumbered.";
							WearingVest = 1;
						} else {
							Msg = "You put on the vest and feel heavily encumbered.";
							WearingVest = 2;
						}
						if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
					}
					SelectedItem->state = 0.0f;
					MsgTimer = 350.0f;
					SelectedItem = nullptr;
				}
			} else if (SelectedItem->itemtemplate->tempname == "gasmask" || SelectedItem->itemtemplate->tempname == "supergasmask" || SelectedItem->itemtemplate->tempname == "gasmask3") {
				if (Wearing1499 == 0 && WearingHazmat == 0) {
					if (WearingGasMask) {
						Msg = "You removed the gas mask.";
					} else {
						if (SelectedItem->itemtemplate->tempname == "supergasmask") {
							Msg = "You put on the gas mask and you can breathe easier.";
						} else {
							Msg = "You put on the gas mask.";
						}
						if (WearingNightVision) CameraFogFar = StoredCameraFogFar;
						WearingNightVision = 0;
						WearingGasMask = 0;
					}
					if (SelectedItem->itemtemplate->tempname == "gasmask3") {
						if (WearingGasMask == 0) {
							WearingGasMask = 3;
						} else {
							WearingGasMask = 0;
						}
					} else if (SelectedItem->itemtemplate->tempname == "supergasmask") {
						if (WearingGasMask == 0) {
							WearingGasMask = 2;
						} else {
							WearingGasMask = 0;
						}
					} else {
						WearingGasMask = !WearingGasMask;
					}
				} else if (Wearing1499 > 0) {
					Msg = "You need to take off SCP-1499 in order to put on the gas mask.";
				} else {
					Msg = "You need to take off the hazmat suit in order to put on the gas mask.";
				}
				SelectedItem = nullptr;
				MsgTimer = 350.0f;
			} else if (SelectedItem->itemtemplate->tempname == "navigator" || SelectedItem->itemtemplate->tempname == "nav") {

				if (SelectedItem->itemtemplate->img == 0) {
					SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);
					MaskImage(SelectedItem->itemtemplate->img, 255, 0, 255);
				}

				if (SelectedItem->state <= 100.0f) SelectedItem->state = Max(0.0f, SelectedItem->state - FPSfactor * 0.005f);

				x = bbInt(float(GraphicWidth) - float(ImageWidth(SelectedItem->itemtemplate->img)) * 0.5f + 20.0f);
				y = bbInt(float(GraphicHeight) - float(ImageHeight(SelectedItem->itemtemplate->img)) * 0.4f - 85.0f);
				width = 287;
				height = 256;

				int PlayerX = 0, PlayerZ = 0;

				DrawImage(SelectedItem->itemtemplate->img, x - (ImageWidth(SelectedItem->itemtemplate->img) >> 1), y - (ImageHeight(SelectedItem->itemtemplate->img) >> 1) + 85);

				AASetFont(Font3);

				int NavWorks = 1;
				if (PlayerRoom->roomTemplate->Name == "pocketdimension" || PlayerRoom->roomTemplate->Name == "dimension1499") {
					NavWorks = 0;
				} else if (PlayerRoom->roomTemplate->Name == "room860") {
					for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
						if (e->EventName == "room860") {
							if (bbEq(e->EventState, 1.0f)) {
								NavWorks = 0;
							}
							break;
						}
					}
				}

				if (!NavWorks) {
					if (MilliSecs2() % 1000 > 300) {
						Color(200, 0, 0);
						AAText(x, y + (height >> 1) - 80, "ERROR 06", 1);
						AAText(x, y + (height >> 1) - 60, "LOCATION UNKNOWN", 1);
					}
				} else {
					if ((SelectedItem->state > 0.0f) & (Rnd(CoffinDistance + 15.0f) > 1.0f || PlayerRoom->roomTemplate->Name != "coffin")) {
						PlayerX = bbInt(Floor((EntityX(PlayerRoom->obj) + 8.0f) / 8.0f + 0.5f));
						PlayerZ = bbInt(Floor((EntityZ(PlayerRoom->obj) + 8.0f) / 8.0f + 0.5f));

						SetBuffer(ImageBuffer(NavBG));
						int xx = x - (ImageWidth(SelectedItem->itemtemplate->img) >> 1);
						int yy = y - (ImageHeight(SelectedItem->itemtemplate->img) >> 1) + 85;
						DrawImage(SelectedItem->itemtemplate->img, xx, yy);

						x = bbInt(float(x - 12) + std::fmod(EntityX(Collider) - 4.0f + 8.0f, 8.0f) * 3.0f);
						y = bbInt(float(y + 12) - std::fmod(EntityZ(Collider) - 4.0f + 8.0f, 8.0f) * 3.0f);
						for (x2 = Max(0.0f, float(PlayerX - 6)); x2 <= Min(float(MapWidth), float(PlayerX + 6)); x2 += 1.0f) {
							for (z2 = Max(0.0f, float(PlayerZ - 6)); z2 <= Min(float(MapHeight), float(PlayerZ + 6)); z2 += 1.0f) {
								if ((CoffinDistance > 16.0f) | (Rnd(16.0f) < CoffinDistance)) {
									if (MapTemp(bbInt(x2), bbInt(z2)) > 0 && (MapFound(bbInt(x2), bbInt(z2)) > 0 || SelectedItem->itemtemplate->name == "S-NAV 310 Navigator" || SelectedItem->itemtemplate->name == "S-NAV Navigator Ultimate")) {
										int drawx = bbInt(float(x) + (float(PlayerX - 1) - x2) * 24.0f), drawy = bbInt(float(y) - (float(PlayerZ - 1) - z2) * 24.0f);

										if (x2 + 1.0f <= double(MapWidth)) {
											if (MapTemp(bbInt(x2 + 1.0f), bbInt(z2)) == 0) {
												DrawImage(NavImages(3), drawx - 12, drawy - 12);
											}
										} else {
											DrawImage(NavImages(3), drawx - 12, drawy - 12);
										}
										if (x2 - 1.0f >= 0.0f) {
											if (MapTemp(bbInt(x2 - 1.0f), bbInt(z2)) == 0) {
												DrawImage(NavImages(1), drawx - 12, drawy - 12);
											}
										} else {
											DrawImage(NavImages(1), drawx - 12, drawy - 12);
										}
										if (z2 - 1.0f >= 0.0f) {
											if (MapTemp(bbInt(x2), bbInt(z2 - 1.0f)) == 0) {
												DrawImage(NavImages(0), drawx - 12, drawy - 12);
											}
										} else {
											DrawImage(NavImages(0), drawx - 12, drawy - 12);
										}
										if (z2 + 1.0f <= double(MapHeight)) {
											if (MapTemp(bbInt(x2), bbInt(z2 + 1.0f)) == 0) {
												DrawImage(NavImages(2), drawx - 12, drawy - 12);
											}
										} else {
											DrawImage(NavImages(2), drawx - 12, drawy - 12);
										}
									}
								}
							}
						}

						SetBuffer(BackBuffer());
						DrawImageRect(NavBG, xx + 80, yy + 70, xx + 80, yy + 70, 270, 230);
						Color(30, 30, 30);
						if (SelectedItem->itemtemplate->name == "S-NAV Navigator") Color(100, 0, 0);
						Rect(xx + 80, yy + 70, 270, 230, 0);

						x = bbInt(float(GraphicWidth) - float(ImageWidth(SelectedItem->itemtemplate->img)) * 0.5f + 20.0f);
						y = bbInt(float(GraphicHeight) - float(ImageHeight(SelectedItem->itemtemplate->img)) * 0.4f - 85.0f);

						if (SelectedItem->itemtemplate->name == "S-NAV Navigator") {
							Color(100, 0, 0);
						} else {
							Color(30, 30, 30);
						}
						if (MilliSecs2() % 1000 > 300) {
							if (SelectedItem->itemtemplate->name != "S-NAV 310 Navigator" && SelectedItem->itemtemplate->name != "S-NAV Navigator Ultimate") {
								AAText(x - (width >> 1) + 10, y - (height >> 1) + 10, "MAP DATABASE OFFLINE");
							}

							yawvalue = EntityYaw(Collider) - 90.0f;
							x1 = bbInt(float(x) + Cos(yawvalue) * 6.0f);
							y1 = bbInt(float(y) - Sin(yawvalue) * 6.0f);
							x2 = float(x) + Cos(yawvalue - 140.0f) * 5.0f;
							y2 = float(y) - Sin(yawvalue - 140.0f) * 5.0f;
							x3 = bbInt(float(x) + Cos(yawvalue + 140.0f) * 5.0f);
							y3 = bbInt(float(y) - Sin(yawvalue + 140.0f) * 5.0f);

							Line(x1, y1, bbInt(x2), bbInt(y2));
							Line(x1, y1, x3, y3);
							Line(bbInt(x2), bbInt(y2), x3, y3);
						}

						int SCPs_found = 0;
						if ((SelectedItem->itemtemplate->name == "S-NAV Navigator Ultimate") & (MilliSecs2() % 600 < 400)) {
							if (Curr173 != nullptr) {
								dist = EntityDistance(Camera, Curr173->obj);
								dist = Ceil(dist / 8.0f) * 8.0f;
								if (dist < 8.0f * 4.0f) {
									Color(100, 0, 0);
									Oval(bbInt(float(x) - dist * 3.0f), bbInt(float(y - 7) - dist * 3.0f), bbInt(dist * 3.0f * 2.0f), bbInt(dist * 3.0f * 2.0f), 0);
									AAText(x - (width >> 1) + 10, y - (height >> 1) + 30, "SCP-173");
									SCPs_found++;
								}
							}
							if (Curr106 != nullptr) {
								dist = EntityDistance(Camera, Curr106->obj);
								if (dist < 8.0f * 4.0f) {
									Color(100, 0, 0);
									Oval(bbInt(float(x) - dist * 1.5f), bbInt(float(y - 7) - dist * 1.5f), bbInt(dist * 3.0f), bbInt(dist * 3.0f), 0);
									AAText(x - (width >> 1) + 10, y - (height >> 1) + 30 + 20 * SCPs_found, "SCP-106");
									SCPs_found++;
								}
							}
							if (Curr096 != nullptr) {
								dist = EntityDistance(Camera, Curr096->obj);
								if (dist < 8.0f * 4.0f) {
									Color(100, 0, 0);
									Oval(bbInt(float(x) - dist * 1.5f), bbInt(float(y - 7) - dist * 1.5f), bbInt(dist * 3.0f), bbInt(dist * 3.0f), 0);
									AAText(x - (width >> 1) + 10, y - (height >> 1) + 30 + 20 * SCPs_found, "SCP-096");
									SCPs_found++;
								}
							}
							for (np = bbFirst<Npc>(); np != nullptr; np = bbAfter(np)) {
								if (np->NPCtype == NPCtype049) {
									dist = EntityDistance(Camera, np->obj);
									if (dist < 8.0f * 4.0f) {
										if (!np->HideFromNVG) {
											Color(100, 0, 0);
											Oval(bbInt(float(x) - dist * 1.5f), bbInt(float(y - 7) - dist * 1.5f), bbInt(dist * 3.0f), bbInt(dist * 3.0f), 0);
											AAText(x - (width >> 1) + 10, y - (height >> 1) + 30 + 20 * SCPs_found, "SCP-049");
											SCPs_found++;
										}
									}
									break;
								}
							}
							if (PlayerRoom->roomTemplate->Name == "coffin") {
								if (CoffinDistance < 8.0f) {
									dist = Rnd(4.0f, 8.0f);
									Color(100, 0, 0);
									Oval(bbInt(float(x) - dist * 1.5f), bbInt(float(y - 7) - dist * 1.5f), bbInt(dist * 3.0f), bbInt(dist * 3.0f), 0);
									AAText(x - (width >> 1) + 10, y - (height >> 1) + 30 + 20 * SCPs_found, "SCP-895");
								}
							}
						}

						Color(30, 30, 30);
						if (SelectedItem->itemtemplate->name == "S-NAV Navigator") Color(100, 0, 0);
						if (SelectedItem->state <= 100.0f) {
							// AAText (x - width/2 + 10, y - height/2 + 10, "BATTERY")
							// xtemp = x - width/2 + 10
							// ytemp = y - height/2 + 30
							// Line xtemp, ytemp, xtemp+20, ytemp
							// Line xtemp, ytemp+100, xtemp+20, ytemp+100
							// Line xtemp, ytemp, xtemp, ytemp+100
							// Line xtemp+20, ytemp, xtemp+20, ytemp+100
							//
							// AASetFont Font4
							// For i = 1 To Ceil(SelectedItem\state / 10.0)
							//	AAText (xtemp+11, ytemp+i*10-26, "-", True)
							//	;Rect(x - width/2, y+i*15, 40 - i * 6, 5, Ceil(SelectedItem\state / 20.0) > 4 - i)
							// Next
							// AASetFont Font3

							xtemp = x - (width >> 1) + 196;
							ytemp = y - (height >> 1) + 10;
							Rect(xtemp, ytemp, 80, 20, 0);

							for (i = 1; i <= bbInt(Ceil(SelectedItem->state / 10.0f)); i++) {
								DrawImage(NavImages(4), xtemp + i * 8 - 6, ytemp + 4);
							}

							AASetFont(Font3);
						}
					}
				}
				// new Items in SCP:CB 1.3
			} else if (SelectedItem->itemtemplate->tempname == "scp1499" || SelectedItem->itemtemplate->tempname == "super1499") {
				if (WearingHazmat > 0) {
					Msg = "You are not able to wear SCP-1499 and a hazmat suit at the same time.";
					MsgTimer = 350.0f;
					SelectedItem = nullptr;
					return;
				}

				CurrSpeed = CurveValue(0.0f, CurrSpeed, 5.0f);

				DrawImage(SelectedItem->itemtemplate->invimg, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));

				width = 300;
				height = 20;
				x = (GraphicWidth >> 1) - (width >> 1);
				y = (GraphicHeight >> 1) + 80;
				Rect(x, y, width + 4, height, 0);
				for (i = 1; i <= bbInt(float(width - 2) * (SelectedItem->state / 100.0f) / 10.0f); i++) {
					DrawImage(BlinkMeterIMG, x + 3 + 10 * (i - 1), y + 3);
				}

				SelectedItem->state = Min(SelectedItem->state + FPSfactor, 100.0f);

				if (bbEq(SelectedItem->state, 100.0f)) {
					if (Wearing1499 > 0) {
						// Msg = "1499remove."
						Wearing1499 = 0;
						// DropItem(SelectedItem)
						if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
					} else {
						if (SelectedItem->itemtemplate->tempname == "scp1499") {
							// Msg = "scp1499."
							Wearing1499 = 1;
						} else {
							// Msg = "super1499."
							Wearing1499 = 2;
						}
						if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
						GiveAchievement(Achv::Scp1499);
						if (WearingNightVision) CameraFogFar = StoredCameraFogFar;
						WearingGasMask = 0;
						WearingNightVision = 0;
						for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
							if (r->roomTemplate->Name == "dimension1499") {
								BlinkTimer = -1.0f;
								NTF_1499PrevRoom = PlayerRoom;
								NTF_1499PrevX = EntityX(Collider);
								NTF_1499PrevY = EntityY(Collider);
								NTF_1499PrevZ = EntityZ(Collider);

								if (bbEq(NTF_1499X, 0.0f) && bbEq(NTF_1499Y, 0.0f) && bbEq(NTF_1499Z, 0.0f)) {
									PositionEntity(Collider, r->x + 6086.0f * RoomScale, r->y + 304.0f * RoomScale, r->z + 2292.5f * RoomScale);
									RotateEntity(Collider, 0.0f, 90.0f, 0.0f, 1);
								} else {
									PositionEntity(Collider, NTF_1499X, NTF_1499Y + 0.05f, NTF_1499Z);
								}
								ResetEntity(Collider);
								UpdateDoors();
								UpdateRooms();
								for (it = bbFirst<Item>(); it != nullptr; it = bbAfter(it)) {
									it->disttimer = 0.0f;
								}
								PlayerRoom = r;
								PlaySound_Strict(LoadTempSound("SFX\\SCP\\1499\\Enter.ogg"));
								NTF_1499X = 0.0f;
								NTF_1499Y = 0.0f;
								NTF_1499Z = 0.0f;
								if (Curr096 != nullptr) {
									if (Curr096->SoundChn != 0) {
										SetStreamVolume_Strict(Curr096->SoundChn, 0.0f);
									}
								}
								for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
									if (e->EventName == "dimension1499") {
										if (EntityDistance(e->room->obj, Collider) > 8300.0f * RoomScale) {
											if (e->EventState2 < 5.0f) {
												e->EventState2 += 1.0f;
											}
										}
										break;
									}
								}
								break;
							}
						}
					}
					SelectedItem->state = 0.0f;
					// MsgTimer = 70 * 5
					SelectedItem = nullptr;
				}
			} else if (SelectedItem->itemtemplate->tempname == "badge") {
				if (SelectedItem->itemtemplate->img == 0) {
					SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);
					// SelectedItem\itemtemplate\img = ResizeImage2(SelectedItem\itemtemplate\img, ImageWidth(SelectedItem\itemtemplate\img) * MenuScale, ImageHeight(SelectedItem\itemtemplate\img) * MenuScale)

					MaskImage(SelectedItem->itemtemplate->img, 255, 0, 255);
				}

				DrawImage(SelectedItem->itemtemplate->img, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->img) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->img) >> 1));

				if (bbEq(SelectedItem->state, 0.0f)) {
					PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\NostalgiaCancer" + bbStr(Rand(6, 10)) + ".ogg"));
					if (SelectedItem->itemtemplate->name == "Old Badge") {
						Msg = Chr(34) + "Huh? This guy looks just like me!" + Chr(34);
						MsgTimer = 700.0f;
					}

					SelectedItem->state = 1.0f;
				}
			} else if (SelectedItem->itemtemplate->tempname == "key") {
				if (bbEq(SelectedItem->state, 0.0f)) {
					PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\NostalgiaCancer" + bbStr(Rand(6, 10)) + ".ogg"));

					Msg = Chr(34) + "Isn't this the key to that old shack? The one where I... No, it can't be." + Chr(34);
					MsgTimer = 700.0f;
				}

				SelectedItem->state = 1.0f;
				SelectedItem = nullptr;
			} else if (SelectedItem->itemtemplate->tempname == "oldpaper") {
				if (SelectedItem->itemtemplate->img == 0) {
					SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);
					SelectedItem->itemtemplate->img = ResizeImage2(SelectedItem->itemtemplate->img, bbInt(float(ImageWidth(SelectedItem->itemtemplate->img)) * MenuScale), bbInt(float(ImageHeight(SelectedItem->itemtemplate->img)) * MenuScale));

					MaskImage(SelectedItem->itemtemplate->img, 255, 0, 255);
				}

				DrawImage(SelectedItem->itemtemplate->img, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->img) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->img) >> 1));

				if (bbEq(SelectedItem->state, 0.0f)) {
					if (SelectedItem->itemtemplate->name == "Disciplinary Hearing DH-S-4137-17092") {
						BlurTimer = 1000.0f;

						Msg = Chr(34) + "Why does this seem so familiar?" + Chr(34);
						MsgTimer = 700.0f;
						PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\NostalgiaCancer" + bbStr(Rand(6, 10)) + ".ogg"));
						SelectedItem->state = 1.0f;
					}
				}
			} else if (SelectedItem->itemtemplate->tempname == "coin") {
				if (bbEq(SelectedItem->state, 0.0f)) {
					PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\NostalgiaCancer" + bbStr(Rand(1, 5)) + ".ogg"));
				}

				Msg = "";

				SelectedItem->state = 1.0f;
				DrawImage(SelectedItem->itemtemplate->invimg, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));
			} else if (SelectedItem->itemtemplate->tempname == "scp427") {
				if (I_427->Using == 1) {
					Msg = "You closed the locket.";
					I_427->Using = 0;
				} else {
					GiveAchievement(Achv::Scp427);
					Msg = "You opened the locket.";
					I_427->Using = 1;
				}
				MsgTimer = 350.0f;
				SelectedItem = nullptr;
			} else if (SelectedItem->itemtemplate->tempname == "pill") {
				if (CanUseItem(0, 0, 1)) {
					Msg = "You swallowed the pill.";
					MsgTimer = 490.0f;

					RemoveItem(SelectedItem);
					SelectedItem = nullptr;
				}
			} else if (SelectedItem->itemtemplate->tempname == "scp500death") {
				if (CanUseItem(0, 0, 1)) {
					Msg = "You swallowed the pill.";
					MsgTimer = 490.0f;

					if (I_427->Timer < 25200.0f) {
						I_427->Timer = 25200.0f;
					}

					RemoveItem(SelectedItem);
					SelectedItem = nullptr;
				}
			} else {
				// check if the item is an inventory-type object
				if (SelectedItem->invSlots > 0) {
					DoubleClick = 0;
					MouseHit1 = 0;
					MouseDown1 = 0;
					LastMouseHit1 = 0;
					OtherOpen = SelectedItem;
					SelectedItem = nullptr;
				}
			}

			if (SelectedItem != nullptr) {
				if (SelectedItem->itemtemplate->img != 0) {
					IN = SelectedItem->itemtemplate->tempname;
					if (IN == "paper" || IN == "badge" || IN == "oldpaper" || IN == "ticket") {
						for (a_it = bbFirst<Item>(); a_it != nullptr; a_it = bbAfter(a_it)) {
							if (a_it != SelectedItem) {
								std::string IN2 = a_it->itemtemplate->tempname;
								if (IN2 == "paper" || IN2 == "badge" || IN2 == "oldpaper" || IN2 == "ticket") {
									if (a_it->itemtemplate->img != 0) {
										if (a_it->itemtemplate->img != SelectedItem->itemtemplate->img) {
											FreeImage(a_it->itemtemplate->img);
											a_it->itemtemplate->img = 0;
										}
									}
								}
							}
						}
					}
				}
			}

			if (MouseHit2) {
				EntityAlpha(Dark, 0.0f);

				IN = SelectedItem->itemtemplate->tempname;
				if (IN == "scp1025") {
					if (SelectedItem->itemtemplate->img != 0) FreeImage(SelectedItem->itemtemplate->img);
					SelectedItem->itemtemplate->img = 0;
				} else if (IN == "firstaid" || IN == "finefirstaid" || IN == "firstaid2") {
					SelectedItem->state = 0.0f;
				} else if (IN == "vest" || IN == "finevest") {
					SelectedItem->state = 0.0f;
					if (!WearingVest) {
						DropItem(SelectedItem, 0);
					}
				} else if (IN == "hazmatsuit" || IN == "hazmatsuit2" || IN == "hazmatsuit3") {
					SelectedItem->state = 0.0f;
					if (!WearingHazmat) {
						DropItem(SelectedItem, 0);
					}
				} else if (IN == "scp1499" || IN == "super1499") {
					SelectedItem->state = 0.0f;
					// If (Not Wearing1499)
					//	DropItem(SelectedItem,False)
					// EndIf
				}

				if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
				SelectedItem = nullptr;
			}
		}
	}

	if (SelectedItem == nullptr) {
		for (i = 0; i <= 6; i++) {
			if (RadioCHN(i) != 0) {
				if (ChannelPlaying(RadioCHN(i))) PauseChannel(RadioCHN(i));
			}
		}
	}

	for (it = bbFirst<Item>(); it != nullptr; it = bbAfter(it)) {
		if (it != SelectedItem) {
			if (it->itemtemplate->tempname == "firstaid" || it->itemtemplate->tempname == "finefirstaid" || it->itemtemplate->tempname == "firstaid2" || it->itemtemplate->tempname == "vest" || it->itemtemplate->tempname == "finevest" || it->itemtemplate->tempname == "hazmatsuit" || it->itemtemplate->tempname == "hazmatsuit2" || it->itemtemplate->tempname == "hazmatsuit3" || it->itemtemplate->tempname == "scp1499" || it->itemtemplate->tempname == "super1499") {
				it->state = 0.0f;
			}
		}
	}

	if (PrevInvOpen & int(!InvOpen)) MoveMouse(viewport_center_x, viewport_center_y);

	CatchErrors("DrawGUI");
}
