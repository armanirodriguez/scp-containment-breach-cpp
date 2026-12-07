#include "game.h"
#include "content/register_base.h"

// The update handler of the event 173, the intro sequence (docs/ARCHITECTURE.md 7.5), in a file of its own because
// it is over about 300 lines. extract.py moves it here from the event chain in event/update_events.cpp with the job
// tools/refactor/jobs/M23/173.json. The handler is the body of its branch, token for token; its two goto bb_exit1
// (the Blitz Exit out of the event loop) became "return EventFlow::StopAll;".

static EventFlow update173(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &tex = s.tex;
	bbRef<Door> &do_ = s.do_;
	bbRef<WayPoint> &w = s.w;
	float &dist = s.dist;
	int &i = s.i;
	int &temp = s.temp;
	int &pvt = s.pvt;
	std::string &strtemp = s.strtemp;
	bbRef<Room> &r = s.r;
	bbRef<Emitter> &em = s.em;
	bbRef<SecurityCam> &sc = s.sc;
	float &x = s.x;
	float &y = s.y;
	float &z = s.z;
	// the intro sequence

	if (KillTimer >= 0.0f && bbEq(e->EventState2, 0.0f)) {
		PlayerZone = 0;

		if (e->EventState3 > 0.0f) {
			ShouldPlay = 13;

			// slow the player down to match his speed to the guards
			CurrSpeed = Min(CurrSpeed - CurrSpeed * (0.008f / EntityDistance(e->room->NPC[3]->Collider, Collider)) * FPSfactor, CurrSpeed);

			if (e->EventState3 < 170.0f) {
				if (bbEq(e->EventState3, 1.0f)) {
					PositionEntity(Camera, x, y, z);
					HideEntity(Collider);
					PositionEntity(Collider, x, 0.302f, z);
					RotateEntity(Camera, -70.0f, 0.0f, 0.0f);

					CurrMusicVolume = MusicVolume;

					SwitchMusicStream(13, CurrMusicVolume, Mode); // ShouldPlay is 13

					PlaySound_Strict(IntroSFX(11));
					BlurTimer = 500.0f;
					ShowEntity(Light);
					EntityAlpha(Light, 0.5f);
				}

				if (e->EventState3 < 3.0f) {
					e->EventState3 += FPSfactor / 100.0f;
				} else if (e->EventState3 < 15.0f || e->EventState3 >= 50.0f) {
					e->EventState3 += FPSfactor / 30.0f;
				}

				if (e->EventState3 < 15.0f) {
					x = EntityX(e->room->obj) - (3224.0f + 1024.0f) * RoomScale;
					y = 136.0f * RoomScale;
					z = EntityZ(e->room->obj) + 8.0f * RoomScale;

					if (e->EventState3 < 14.0f) {
						mouse_x_speed_1 = 0.0f;
						mouse_y_speed_1 = 0.0f;

						if (e->EventState3 - FPSfactor / 30.0f < 12.0f && e->EventState3 > 12.0f) PlaySound2(StepSFX(0, 0, 0), Camera, Collider, 8.0f, 0.3f);

						ShowEntity(Light);
						EntityAlpha(Light, 0.9f - e->EventState3 / 2.0f);

						x += (EntityX(e->room->obj) - (3048.0f + 1024.0f) * RoomScale - x) * Max((e->EventState3 - 10.0f) / 4.0f, 0.0f);

						if (e->EventState3 < 10.0f) {
							y += 0.2f * Min(Max((e->EventState3 - 3.0f) / 5.0f, 0.0f), 1.0f);
						} else {
							y = y + 0.2f + (0.302f + 0.6f - (y + 0.2f)) * Max((e->EventState3 - 10.0f) / 4.0f, 0.0f);
						}

						z += (EntityZ(e->room->obj) + 104.0f * RoomScale - z) * Min(Max((e->EventState3 - 3.0f) / 5.0f, 0.0f), 1.0f);

						// I'm sorry you have to see this
						RotateEntity(Camera, -70.0f + 70.0f * Min(Max((e->EventState3 - 3.0f) / 5.0f, 0.0f), 1.0f) + Sin(e->EventState3 * 12.857f) * 5.0f, -60.0f * Max((e->EventState3 - 10.0f) / 4.0f, 0.0f), Sin(e->EventState3 * 25.7f) * 8.0f);

						PositionEntity(Camera, x, y, z);
						HideEntity(Collider);
						PositionEntity(Collider, x, 0.302f, z);
						DropSpeed = 0.0f;
					} else {
						HideEntity(Light);

						PositionEntity(Collider, EntityX(Collider), 0.302f, EntityZ(Collider));
						ResetEntity(Collider);
						ShowEntity(Collider);
						DropSpeed = 0.0f;
						e->EventState3 = 15.0f;
						Msg = "Pick up the paper on the desk.";
						MsgTimer = 490.0f;
					}

					user_camera_pitch = 0.0f;
					RotateEntity(Collider, 0.0f, EntityYaw(Camera), 0.0f);

				} else if (e->EventState3 < 40.0f) {
					if (Inventory(0) != nullptr) {
						Msg = "Press " + KeyName(KEY_INV) + " to open the inventory.";
						MsgTimer = 490.0f;
						e->EventState3 = 40.0f;
						return EventFlow::StopAll;
					}
				}

				if (SelectedItem != nullptr) {
					e->EventState3 += FPSfactor / 5.0f;
				}

			} else if (e->EventState3 >= 150.0f && e->EventState3 < 700.0f) {
				if (bbEq(e->room->NPC[3]->State, 7.0f)) {
					if (e->room->NPC[3]->Sound2 == 0) {
						e->room->NPC[3]->Sound2 = LoadSound_Strict("SFX\\Room\\Intro\\Guard\\Ulgrin\\BeforeDoorOpen.ogg");
						e->room->NPC[3]->SoundChn2 = PlaySound2(e->room->NPC[3]->Sound2, Camera, e->room->NPC[3]->Collider);
						DebugLog("Playing guard sound before cell opening");
					}

					UpdateSoundOrigin(e->room->NPC[3]->SoundChn2, Camera, e->room->NPC[3]->Collider);

					if (!ChannelPlaying(e->room->NPC[3]->SoundChn2)) {
						// BlinkTimer = -10

						e->room->NPC[3]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\Guard\\Ulgrin\\ExitCell.ogg");
						e->room->NPC[3]->SoundChn = PlaySound2(e->room->NPC[3]->Sound, Camera, e->room->NPC[3]->Collider);

						// e\room\NPC[3]\State = 7
						// e\room\NPC[4]\State = 7
						// e\room\NPC[5]\State = 7
						e->room->NPC[3]->State = 9.0f;
						e->room->NPC[4]->State = 9.0f;
						e->room->NPC[5]->State = 9.0f;

						e->room->RoomDoors[6]->locked = 0;
						UseDoor(e->room->RoomDoors[6], 0);
						e->room->RoomDoors[6]->locked = 1;
					}
				} else {
					FreeSound_Strict(e->room->NPC[3]->Sound2);

					// PointEntity e\room\NPC[3]\obj, Collider
					// RotateEntity e\room\NPC[3]\Collider, 0, EntityYaw(e\room\NPC[3]\obj), 0

					// PointEntity e\room\NPC[4]\obj, Collider
					// RotateEntity e\room\NPC[4]\Collider, 0, EntityYaw(e\room\NPC[4]\obj), 0

					e->EventState3 = Min(e->EventState3 + FPSfactor / 4.0f, 699.0f);

					// outside the cell
					if (Distance(EntityX(Collider), EntityZ(Collider), PlayerRoom->x - 4096.0f * RoomScale, PlayerRoom->z + 192.0f * RoomScale) > 1.5f) {
						// e\room\NPC[3]\State = 5
						// e\room\NPC[3]\EnemyX = EntityX(Collider)
						// e\room\NPC[3]\EnemyY = EntityY(Collider)
						// e\room\NPC[3]\EnemyZ = EntityZ(Collider)

						if (e->EventState3 > 250.0f) {
							if (e->room->NPC[3]->SoundChn != 0) {
								if (ChannelPlaying(e->room->NPC[3]->SoundChn)) StopChannel(e->room->NPC[3]->SoundChn);
							}
							FreeSound_Strict(e->room->NPC[3]->Sound);
							e->room->NPC[3]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\Guard\\Ulgrin\\Escort" + bbStr(Rand(1, 2)) + ".ogg");
							e->room->NPC[3]->SoundChn = PlaySound2(e->room->NPC[3]->Sound, Camera, e->room->NPC[3]->Collider);

							// e\room\NPC[3]\PathStatus = FindPath(e\room\NPC[3],PlayerRoom\x-1584*RoomScale, 0.3, PlayerRoom\z-1040*RoomScale)
							// e\room\NPC[4]\PathStatus = FindPath(e\room\NPC[4],PlayerRoom\x-1584*RoomScale, 0.3, PlayerRoom\z-1040*RoomScale)
							e->room->NPC[3]->PathStatus = FindPath(e->room->NPC[3], PlayerRoom->x - 320.0f * RoomScale, 0.3f, PlayerRoom->z - 704.0f * RoomScale);
							e->room->NPC[4]->PathStatus = FindPath(e->room->NPC[4], PlayerRoom->x - 320.0f * RoomScale, 0.3f, PlayerRoom->z - 704.0f * RoomScale);

							e->EventState3 = 710.0f;
						}
					} else { // inside the cell
						e->room->NPC[3]->State = 9.0f;
						// PointEntity e\room\NPC[3]\Collider, Collider
						// RotateEntity e\room\NPC[3]\Collider, 0, EntityYaw(e\room\NPC[3]\Collider), 0

						if (e->EventState3 - FPSfactor / 4.0f < 350.0f && e->EventState3 >= 350.0f) {
							FreeSound_Strict(e->room->NPC[3]->Sound);
							e->room->NPC[3]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\Guard\\Ulgrin\\ExitCellRefuse" + bbStr(Rand(1, 2)) + ".ogg");
							e->room->NPC[3]->SoundChn = PlaySound2(e->room->NPC[3]->Sound, Camera, e->room->NPC[3]->Collider);
						} else if (e->EventState3 - FPSfactor / 4.0f < 550.0f && e->EventState3 >= 550.0f) {
							FreeSound_Strict(e->room->NPC[3]->Sound);
							e->room->NPC[3]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\Guard\\Ulgrin\\CellGas" + bbStr(Rand(1, 2)) + ".ogg");
							e->room->NPC[3]->SoundChn = PlaySound2(e->room->NPC[3]->Sound, Camera, e->room->NPC[3]->Collider);
						} else if (e->EventState3 > 630.0f) {
							PositionEntity(Collider, EntityX(Collider), EntityY(Collider), Min(EntityZ(Collider), EntityZ(e->room->obj, 1) + 490.0f * RoomScale));
							if (e->room->RoomDoors[6]->open == 1) {
								e->room->RoomDoors[6]->locked = 0;
								UseDoor(e->room->RoomDoors[6], 0);
								e->room->RoomDoors[6]->locked = 1;

								em = CreateEmitter(PlayerRoom->x - (2976.0f + 1024.0f) * RoomScale, 373.0f * RoomScale, PlayerRoom->z + 204.0f * RoomScale, 0);
								TurnEntity(em->Obj, 90.0f, 0.0f, 0.0f, 1);
								em->RandAngle = 7.0f;
								em->Speed = 0.03f;
								em->SizeChange = 0.003f;
								em->room = PlayerRoom;

								em = CreateEmitter(PlayerRoom->x - (3168.0f + 1024.0f) * RoomScale, 373.0f * RoomScale, PlayerRoom->z + 204.0f * RoomScale, 0);
								TurnEntity(em->Obj, 90.0f, 0.0f, 0.0f, 1);
								em->RandAngle = 7.0f;
								em->Speed = 0.03f;
								em->SizeChange = 0.003f;
								em->room = PlayerRoom;
							}

							EyeIrritation = Max(EyeIrritation + FPSfactor * 4.0f, 1.0f);
						}
					}
				}
			} else if (e->EventState3 < 800.0f) {
				e->EventState3 += FPSfactor / 4.0f;

				// e\room\NPC[3]\State = 5
				// e\room\NPC[3]\EnemyX = EntityX(Collider)
				// e\room\NPC[3]\EnemyY = EntityY(Collider)
				// e\room\NPC[3]\EnemyZ = EntityZ(Collider)

				if (bbNe(e->room->NPC[5]->State, 11.0f)) {
					if (int(EntityDistance(e->room->NPC[3]->Collider, e->room->NPC[5]->Collider) > 5.0f) & int(EntityDistance(e->room->NPC[4]->Collider, e->room->NPC[5]->Collider) > 5.0f)) {
						if (EntityDistance(e->room->NPC[5]->Collider, Collider) < 3.5f) {
							e->room->NPC[5]->State = 11.0f;
							e->room->NPC[5]->State3 = 1.0f;
							e->room->NPC[5]->SoundChn2 = PlaySound2(e->room->NPC[5]->Sound2, Camera, e->room->NPC[5]->Collider);
							e->room->NPC[5]->Reload = 210.0f;
						}
					}
				}
			} else if (e->EventState3 < 900.0f) {
				e->room->NPC[4]->Angle = 0.0f;

				if (EntityX(Collider) < EntityX(e->room->obj, 1) - 5376.0f * RoomScale && e->EventStr == "") {
					if (Rand(3) == 1) {
						// e\EventStr = "scripted\scripted"+Rand(1,6)+".ogg|off.ogg|"
						e->EventStr = "scripted\\scripted" + bbStr(Rand(1, 5)) + ".ogg|off.ogg|";
					} else {
						// generate the PA message
						e->EventStr = "1\\attention" + bbStr(Rand(1, 2)) + ".ogg";
						switch (Rand(3)) {
							case 1: {
								strtemp = "crew";
								e->EventStr = e->EventStr + "|2\\crew" + bbStr(Rand(0, 5)) + ".ogg";
								break;
							}
							case 2: {
								strtemp = "scientist";
								e->EventStr = e->EventStr + "|2\\scientist" + bbStr(Rand(0, 19)) + ".ogg";
								break;
							}
							case 3: {
								strtemp = "security";
								e->EventStr = e->EventStr + "|2\\security" + bbStr(Rand(0, 5)) + ".ogg";
								break;
							}
						}
						if (Rand(2) == 1 && strtemp == "scientist") { // call on line...
							e->EventStr += "|3\\callonline.ogg";

							e->EventStr = e->EventStr + "|numbers\\" + bbStr(Rand(1, 9)) + ".ogg";
							if (Rand(2) == 1) e->EventStr = e->EventStr + "|numbers\\" + bbStr(Rand(1, 9)) + ".ogg";
						} else {
							e->EventStr = e->EventStr + "|3\\report" + bbStr(Rand(0, 1)) + ".ogg";

							if (strtemp == "crew") {
								e->EventStr = e->EventStr + "|4\\crew" + bbStr(Rand(0, 6)) + ".ogg";
								if (Rand(2) == 1) e->EventStr = e->EventStr + "|5\\crew" + bbStr(Rand(0, 6)) + ".ogg";
							} else if (strtemp == "scientist") {
								e->EventStr = e->EventStr + "|4\\scientist" + bbStr(Rand(0, 7)) + ".ogg";
								if (Rand(2) == 1) e->EventStr += "|5\\scientist0.ogg";
							} else if (strtemp == "security") {
								e->EventStr = e->EventStr + "|4\\security" + bbStr(Rand(0, 5)) + ".ogg";
								if (Rand(2) == 1) e->EventStr = e->EventStr + "|5\\security" + bbStr(Rand(1, 2)) + ".ogg";
							}
						}
						e->EventStr += "|off.ogg|";
					}
				}

				if (e->room->NPC[6] != nullptr) { // the scientist
					if (bbEq(e->room->NPC[6]->State, 0.0f)) {
						if (e->room->RoomDoors[7]->open) {
							if (Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->obj, 1) - 3328.0f * RoomScale, EntityZ(e->room->obj, 1) - 1232.0f * RoomScale) < 5.0f) {
								e->room->NPC[6]->State = 1.0f;
								if (e->EventStr == "done") {
									PlaySound_Strict(LoadTempSound("SFX\\Room\\Intro\\PA\\scripted\\announcement" + bbStr(Rand(1, 7)) + ".ogg"));
								}
							}
						}
					} else {
						if (EntityZ(e->room->NPC[6]->Collider) > EntityZ(e->room->obj, 1) - 64.0f * RoomScale) {
							RotateEntity(e->room->NPC[6]->Collider, 0.0f, CurveAngle(90.0f, EntityYaw(e->room->NPC[6]->Collider), 15.0f), 0.0f);
							if (e->room->RoomDoors[7]->open) UseDoor(e->room->RoomDoors[7], 0);
							if (e->room->RoomDoors[7]->openstate < 1.0f) e->room->NPC[6]->State = 0.0f;
						}
					}
				}

				if (e->room->NPC[8] != nullptr) { // the 2 guards and ClassD
					if (bbEq(e->room->NPC[8]->State, 7.0f)) {
						// If e\room\RoomDoors[7]\open Then
						if (Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->obj, 1) - 6688.0f * RoomScale, EntityZ(e->room->obj, 1) - 1252.0f * RoomScale) < 2.5f) {
							e->room->NPC[8]->State = 10.0f;
							e->room->NPC[9]->State = 1.0f;
							e->room->NPC[10]->State = 10.0f;
						}
					} else {
						if (EntityX(e->room->NPC[8]->Collider) < EntityX(e->room->obj, 1) - 7100.0f * RoomScale) {
							for (i = 8; i <= 10; i++) {
								e->room->NPC[i]->State = 0.0f;
							}
						}
					}
				}

				e->room->NPC[5]->SoundChn = LoopSound2(e->room->NPC[5]->Sound, e->room->NPC[5]->SoundChn, Camera, e->room->NPC[5]->obj, 2.0f, 0.5f);

				if (e->EventStr != "" && e->EventStr != "done") {
					if (e->SoundCHN == 0) {
						e->SoundCHN = PlaySound_Strict(LoadTempSound("SFX\\Room\\Intro\\PA\\on.ogg"));
					}
					if (ChannelPlaying(e->SoundCHN) == 0) {
						strtemp = Left(e->EventStr, Instr(e->EventStr, "|", 1) - 1);
						e->SoundCHN = PlaySound_Strict(LoadTempSound("SFX\\Room\\Intro\\PA\\" + strtemp));
						e->EventStr = Right(e->EventStr, Len(e->EventStr) - Len(strtemp) - 1);
						if (e->EventStr == "") {
							FreeSound_Strict(e->room->NPC[3]->Sound);
							temp = Rand(1, 5);
							e->room->NPC[3]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\Guard\\Conversation" + bbStr(temp) + "a.ogg");
							e->room->NPC[3]->SoundChn = PlaySound2(e->room->NPC[3]->Sound, Camera, e->room->NPC[3]->Collider);
							e->room->NPC[4]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\Guard\\Conversation" + bbStr(temp) + "b.ogg");
							e->room->NPC[4]->SoundChn = PlaySound2(e->room->NPC[4]->Sound, Camera, e->room->NPC[4]->Collider);
							e->EventStr = "done";
						}
					}
				}

				dist = Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->NPC[3]->Collider), EntityZ(e->room->NPC[3]->Collider));

				if (dist < 3.0f) {
					e->room->NPC[3]->State3 = Min(Max(e->room->NPC[3]->State3 - FPSfactor, 0.0f), 50.0f);
				} else {
					e->room->NPC[3]->State3 = Max(e->room->NPC[3]->State3 + FPSfactor, 50.0f);
					if (e->room->NPC[3]->State3 >= 560.0f && e->room->NPC[3]->State3 - FPSfactor < 560.0f && bbEq(e->room->NPC[3]->State, 7.0f)) {
						if (e->room->NPC[4]->SoundChn != 0) {
							if (ChannelPlaying(e->room->NPC[4]->SoundChn)) StopChannel(e->room->NPC[4]->SoundChn);
						}

						if (e->room->NPC[3]->State2 < 2.0f) {
							FreeSound_Strict(e->room->NPC[3]->Sound);
							e->room->NPC[3]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\Guard\\Ulgrin\\EscortRefuse" + bbStr(Rand(1, 2)) + ".ogg");
							e->room->NPC[3]->SoundChn = PlaySound2(e->room->NPC[3]->Sound, Camera, e->room->NPC[3]->Collider);
							e->room->NPC[3]->State3 = 50.0f;
							e->room->NPC[3]->State2 = 3.0f;
						} else if (bbEq(e->room->NPC[3]->State2, 3.0f)) {
							FreeSound_Strict(e->room->NPC[3]->Sound);
							e->room->NPC[3]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\Guard\\Ulgrin\\EscortPissedOff" + bbStr(Rand(1, 2)) + ".ogg");
							e->room->NPC[3]->SoundChn = PlaySound2(e->room->NPC[3]->Sound, Camera, e->room->NPC[3]->Collider);
							e->room->NPC[3]->State3 = 50.0f;
							e->room->NPC[3]->State2 = 4.0f;
						} else if (bbEq(e->room->NPC[3]->State2, 4.0f)) {
							FreeSound_Strict(e->room->NPC[3]->Sound);
							e->room->NPC[3]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\Guard\\Ulgrin\\EscortKill" + bbStr(Rand(1, 2)) + ".ogg");
							e->room->NPC[3]->SoundChn = PlaySound2(e->room->NPC[3]->Sound, Camera, e->room->NPC[3]->Collider);
							e->room->NPC[3]->State3 = 50.0f + 70.0f * 2.5f;
							e->room->NPC[3]->State2 = 5.0f;
						} else if (bbEq(e->room->NPC[3]->State2, 5.0f)) {
							e->room->NPC[3]->State = 11.0f;
							e->room->NPC[4]->State = 11.0f;
							e->room->NPC[5]->State = 11.0f;
							e->room->NPC[3]->State3 = 1.0f;
							e->room->NPC[4]->State3 = 1.0f;
							e->room->NPC[5]->State3 = 1.0f;
						}
					}
					if (bbNe(e->room->NPC[5]->State, 11.0f)) {
						if (int(EntityDistance(e->room->NPC[3]->Collider, e->room->NPC[5]->Collider) > 5.0f) & int(EntityDistance(e->room->NPC[4]->Collider, e->room->NPC[5]->Collider) > 5.0f)) {
							if (EntityDistance(e->room->NPC[5]->Collider, Collider) < 3.5f) {
								e->room->NPC[5]->State = 11.0f;
								e->room->NPC[5]->State3 = 1.0f;
								e->room->NPC[5]->SoundChn2 = PlaySound2(e->room->NPC[5]->Sound2, Camera, e->room->NPC[5]->Collider);
								e->room->NPC[5]->Reload = 210.0f;
							}
						}
					}
				}

				if (bbEq(e->room->NPC[5]->State, 11.0f)) {
					UpdateSoundOrigin(e->room->NPC[5]->SoundChn2, Camera, e->room->NPC[5]->Collider);
				}

				if (bbNe(e->room->NPC[3]->State, 11.0f)) {
					if (dist < Min(Max(4.0f - e->room->NPC[3]->State3 * 0.05f, 1.5f), 4.0f)) {
						if (e->room->NPC[3]->PathStatus != 1) {
							e->room->NPC[3]->State = 7.0f;
							PointEntity(e->room->NPC[3]->obj, Collider);
							RotateEntity(e->room->NPC[3]->Collider, 0.0f, CurveValue(EntityYaw(e->room->NPC[3]->obj), EntityYaw(e->room->NPC[3]->Collider), 20.0f), 0.0f, 1);

							if (e->room->NPC[3]->PathStatus == 2) {
								// e\room\NPC[3]\PathStatus = FindPath(e\room\NPC[3],EntityX(e\room\obj,True)-1584*RoomScale, 0.3, EntityZ(e\room\obj,True)-1040*RoomScale)
								e->room->NPC[3]->PathStatus = FindPath(e->room->NPC[3], PlayerRoom->x - 320.0f * RoomScale, 0.3f, PlayerRoom->z - 704.0f * RoomScale);
								e->room->NPC[4]->PathStatus = FindPath(e->room->NPC[4], PlayerRoom->x - 320.0f * RoomScale, 0.3f, PlayerRoom->z - 704.0f * RoomScale);
								e->room->NPC[3]->State = 3.0f;
							}
						} else {
							e->room->NPC[3]->State = 3.0f;
						}
					} else {
						e->room->NPC[3]->State = 7.0f;
						PointEntity(e->room->NPC[3]->obj, Collider);
						RotateEntity(e->room->NPC[3]->Collider, 0.0f, CurveValue(EntityYaw(e->room->NPC[3]->obj), EntityYaw(e->room->NPC[3]->Collider), 20.0f), 0.0f, 1);

						if (dist > 5.5f) {
							e->room->NPC[3]->PathStatus = 2;
							if (bbEq(e->room->NPC[3]->State2, 0.0f)) {
								FreeSound_Strict(e->room->NPC[3]->Sound);
								e->room->NPC[3]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\Guard\\Ulgrin\\EscortRun.ogg");
								e->room->NPC[3]->SoundChn = PlaySound2(e->room->NPC[3]->Sound, Camera, e->room->NPC[3]->Collider);
								PlaySound2(e->Sound, Camera, e->room->NPC[3]->Collider);
								e->room->NPC[3]->State2 = 1.0f;
							}

							e->room->NPC[3]->State = 5.0f;
							e->room->NPC[3]->EnemyX = EntityX(Collider);
							e->room->NPC[3]->EnemyY = EntityY(Collider);
							e->room->NPC[3]->EnemyZ = EntityZ(Collider);
							// e\room\NPC[3]\PathStatus = FindPath(e\room\NPC[3],EntityY(Collider), 0.3, EntityZ(Collider))
						}
					}

					// PointEntity e\room\NPC[5]\obj, Collider
					// RotateEntity e\room\NPC[5]\Collider, 0, CurveAngle(EntityYaw(e\room\NPC[5]\obj),EntityYaw(e\room\NPC[5]\Collider),30), 0

					dist = EntityDistance(Collider, e->room->NPC[4]->Collider);
					if ((dist > 1.5f) & (EntityDistance(e->room->NPC[3]->Collider, Collider) < EntityDistance(e->room->NPC[3]->Collider, e->room->NPC[4]->Collider))) {
						e->room->NPC[4]->State = 3.0f;

					} else {
						e->room->NPC[4]->State = 5.0f;
						e->room->NPC[4]->EnemyX = EntityX(Collider);
						e->room->NPC[4]->EnemyY = EntityY(Collider);
						e->room->NPC[4]->EnemyZ = EntityZ(Collider);
					}
				}

				dist = Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->RoomDoors[2]->frameobj, 1), EntityZ(e->room->RoomDoors[2]->frameobj, 1));

				if (Distance(EntityX(e->room->NPC[3]->Collider), EntityZ(e->room->NPC[3]->Collider), EntityX(e->room->RoomDoors[2]->frameobj, 1), EntityZ(e->room->RoomDoors[2]->frameobj, 1)) < 4.5f && dist < 5.0f) {
					e->room->NPC[0] = CreateNPC(NPCtypeGuard, EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1));
					e->room->NPC[0]->Angle = 180.0f;

					e->room->NPC[1] = CreateNPC(NPCtypeD, EntityX(e->room->Objects[1], 1), 0.5f, EntityZ(e->room->Objects[1], 1));
					PointEntity(e->room->NPC[1]->Collider, e->room->Objects[5]);

					e->room->NPC[2] = CreateNPC(NPCtypeD, EntityX(e->room->Objects[2], 1), 0.5f, EntityZ(e->room->Objects[2], 1));
					PointEntity(e->room->NPC[2]->Collider, e->room->Objects[5]);
					ChangeNPCTextureID(e->room->NPC[2], 6);
					// EntityTexture e\room\NPC[2]\obj, DTextures[7]
					// FreeTexture DTextures[7]
					e->room->NPC[3]->State = 9.0f;

					if (e->room->NPC[7]->SoundChn != 0) {
						if (ChannelPlaying(e->room->NPC[7]->SoundChn)) {
							StopChannel(e->room->NPC[7]->SoundChn);
							FreeSound_Strict(e->room->NPC[7]->Sound);
							e->room->NPC[7]->Sound = {};
						}
					}

					FreeEntity(e->room->Objects[9]);
					e->room->Objects[9] = {};
					FreeEntity(e->room->Objects[10]);
					e->room->Objects[10] = {};

					if (e->room->NPC[5] != nullptr) {
						RemoveNPC(e->room->NPC[5]);
					}

					for (i = 8; i <= 10; i++) {
						if (e->room->NPC[i] != nullptr) {
							RemoveNPC(e->room->NPC[i]);
						}
					}

					FreeSound_Strict(e->room->NPC[3]->Sound);
					e->room->NPC[3]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\Guard\\Ulgrin\\EscortDone" + bbStr(Rand(1, 5)) + ".ogg");
					e->room->NPC[3]->SoundChn = PlaySound2(e->room->NPC[3]->Sound, Camera, e->room->NPC[3]->Collider);

					PositionEntity(e->room->NPC[6]->Collider, EntityX(e->room->obj, 1) - 1190.0f * RoomScale, 450.0f * RoomScale, EntityZ(e->room->obj, 1) + 456.0f * RoomScale, 1);
					ResetEntity(e->room->NPC[6]->Collider);
					PointEntity(e->room->NPC[6]->Collider, e->room->obj);
					e->room->NPC[6]->CurrSpeed = 0.0f;
					e->room->NPC[6]->State = 0.0f;

					e->EventState3 = 905.0f; // 910

					e->room->RoomDoors[3]->locked = 0;
					UseDoor(e->room->RoomDoors[3], 0);
					e->room->RoomDoors[3]->locked = 1;

					e->room->NPC[4]->State = 9.0f;

					// e\room\RoomDoors[2]\locked = False
					// UseDoor(e\room\RoomDoors[2],False)
					// e\room\RoomDoors[2]\locked = True
				}
			} else if (e->EventState3 <= 905.0f) {
				if (!ChannelPlaying(e->room->NPC[3]->SoundChn) && e->room->NPC[3]->Frame < 358.0f) {
					e->room->NPC[3]->State = 8.0f;
					FreeSound_Strict(e->room->NPC[3]->Sound);
					e->room->NPC[3]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\Guard\\Ulgrin\\OhAndByTheWay.ogg");
					e->room->NPC[3]->SoundChn = PlaySound2(e->room->NPC[3]->Sound, Camera, e->room->NPC[3]->Collider);
					SetNPCFrame(e->room->NPC[3], 358.0f);
				} else if (e->room->NPC[3]->Frame >= 358.0f) {
					PointEntity(e->room->NPC[3]->Collider, Collider);
					RotateEntity(e->room->NPC[3]->Collider, 0.0f, EntityYaw(e->room->NPC[3]->Collider), 0.0f);

					if (e->room->NPC[3]->Frame <= 481.5f) {
						float prevAnimFrame = e->room->NPC[3]->Frame;
						AnimateNPC(e->room->NPC[3], 358.0f, 482.0f, 0.4f, 0);
					} else {
						AnimateNPC(e->room->NPC[3], 483.0f, 607.0f, 0.2f, 1);
						if (EntityDistance(Collider, e->room->NPC[3]->Collider) < 1.5f) {
							if (EntityInView(e->room->NPC[3]->obj, Camera)) {
								DrawHandIcon = 1;

								if (MouseHit1) {
									SelectedItem = CreateItem("Document SCP-173", "paper", 0.0f, 0.0f, 0.0f);
									EntityType(SelectedItem->collider, HIT_ITEM);

									PickItem(SelectedItem);

									e->room->RoomDoors[2]->locked = 0;
									UseDoor(e->room->RoomDoors[2], 0);
									e->room->RoomDoors[2]->locked = 1;
									e->EventState3 = 910.0f;
									SetNPCFrame(e->room->NPC[3], 608.0f);
								}
							}
						}
					}
				}
			} else {
				if (e->room->NPC[3]->Frame <= 620.5f && bbEq(e->room->NPC[3]->State, 8.0f)) {
					AnimateNPC(e->room->NPC[3], 608.0f, 621.0f, 0.4f, 0);
				} else {
					e->room->NPC[3]->Angle = EntityYaw(e->room->NPC[3]->Collider);
					e->room->NPC[3]->State = 9.0f;
					e->room->NPC[4]->State = 9.0f;
					if (Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->obj), EntityZ(e->room->obj)) < 4.0f) {
						e->room->RoomDoors[2]->locked = 0;
						UseDoor(e->room->RoomDoors[2], 0);
						e->room->RoomDoors[2]->locked = 1;
						e->EventState3 = 0.0f;
						e->room->NPC[3]->State = 0.0f;
						e->room->NPC[4]->State = 0.0f;

						UseDoor(e->room->RoomDoors[1], 0);
					}
				}
			}

			// the scientist sitting at his desk
			if (e->room->NPC[7] != nullptr) {
				RotateEntity(e->room->NPC[7]->Collider, 0.0f, 180.0f + Sin(float(MilliSecs2() / 20)) * 3.0f, 0.0f, 1);
				PositionEntity(e->room->NPC[7]->Collider, EntityX(e->room->obj, 1) - 3361.0f * RoomScale, -315.0f * RoomScale, EntityZ(e->room->obj, 1) - 2165.0f * RoomScale);
				ResetEntity(e->room->NPC[7]->Collider);

				e->room->NPC[7]->State = 6.0f;
				SetNPCFrame(e->room->NPC[7], 182.0f);

				if (bbEq(e->room->NPC[6]->State, 1.0f) && e->room->NPC[7]->Sound != 0) {
					if (e->room->NPC[7]->SoundChn != 0) {
						if (!ChannelPlaying(e->room->NPC[7]->SoundChn)) {
							FreeSound_Strict(e->room->NPC[7]->Sound);
							e->room->NPC[7]->Sound = {};
						}
					}

					if (e->room->NPC[7]->Sound != 0) e->room->NPC[7]->SoundChn = LoopSound2(e->room->NPC[7]->Sound, e->room->NPC[7]->SoundChn, Camera, e->room->NPC[7]->Collider, 7.0f);
				}
			}

			for (i = 3; i <= 4; i++) {
				if (e->room->NPC[i]->Sound != 0) {
					if (ChannelPlaying(e->room->NPC[i]->SoundChn) == 0) {
						FreeSound_Strict(e->room->NPC[i]->Sound);
						e->room->NPC[i]->Sound = {};
					} else {
						e->room->NPC[i]->SoundChn = LoopSound2(e->room->NPC[i]->Sound, e->room->NPC[i]->SoundChn, Camera, e->room->NPC[i]->Collider);
					}
				}
			}

		} else {
			// ambience inside the chamber
			if (IntroSFX(18) != 0) e->SoundCHN2 = LoopSound2(IntroSFX(18), e->SoundCHN2, Camera, e->room->Objects[4], 6.0f);

			if (bbEq(e->EventState, 0.0f)) {
				if (PlayerRoom == e->room) {
					IntroSFX(0) = LoadSound_Strict("SFX\\Room\\Intro\\Scientist\\Franklin\\EnterChamber.ogg");
					IntroSFX(1) = LoadSound_Strict("SFX\\Room\\Intro\\Scientist\\Franklin\\Approach173.ogg");
					IntroSFX(2) = LoadSound_Strict("SFX\\Room\\Intro\\Scientist\\Franklin\\Problem.ogg");
					for (i = 4; i <= 6; i++) {
						IntroSFX(i) = LoadSound_Strict("SFX\\Room\\Intro\\Scientist\\Franklin\\Refuse" + bbStr(i - 3) + ".ogg");
					}
					IntroSFX(16) = LoadSound_Strict("SFX\\Room\\Intro\\Horror.ogg");
					IntroSFX(17) = LoadSound_Strict("SFX\\Room\\Intro\\See173.ogg");
					IntroSFX(18) = LoadSound_Strict("SFX\\Room\\Intro\\173Chamber.ogg");

					Curr173->Idle = 1.0f;

					float tmp = Rnd(-0.3f, 0.3f);
					e->room->NPC[3] = CreateNPC(NPCtypeGuard, e->room->x - 4096.0f * RoomScale + tmp, 0.3f, e->room->z + float(Rand(860, 896)) * RoomScale);
					RotateEntity(e->room->NPC[3]->Collider, 0.0f, float(e->room->angle + 180), 0.0f);
					e->room->NPC[3]->State = 7.0f;
					e->room->NPC[4] = CreateNPC(NPCtypeGuard, e->room->x - 3840.0f * RoomScale, 0.3f, e->room->z + 768.0f * RoomScale);
					RotateEntity(e->room->NPC[4]->Collider, 0.0f, float(e->room->angle + 135), 0.0f);
					e->room->NPC[4]->State = 7.0f;
					// SetNPCFrame(e\room\NPC[4], Rnd(1035, 1326))
					e->room->NPC[5] = CreateNPC(NPCtypeGuard, e->room->x - 8288.0f * RoomScale, 0.3f, e->room->z + 1096.0f * RoomScale);
					e->room->NPC[5]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\Guard\\Music" + bbStr(Rand(1, 5)) + ".ogg");
					RotateEntity(e->room->NPC[5]->Collider, 0.0f, float(e->room->angle + 180), 0.0f, 1);
					e->room->NPC[5]->State = 7.0f;
					e->room->NPC[5]->Sound2 = LoadSound_Strict("SFX\\Room\\Intro\\Guard\\PlayerEscape.ogg");
					e->room->NPC[6] = CreateNPC(NPCtypeD, e->room->x - 3712.0f * RoomScale, -0.3f, e->room->z - 2208.0f * RoomScale);
					// tex = LoadTexture_Strict("GFX\npcs\scientist2.jpg")
					// EntityTexture e\room\NPC[6]\obj, DTextures[4]
					// FreeTexture tex
					ChangeNPCTextureID(e->room->NPC[6], 3);
					e->room->NPC[7] = CreateNPC(NPCtypeD, e->room->x - 3712.0f * RoomScale, -0.3f, e->room->z - 2208.0f * RoomScale);
					// tex = LoadTexture_Strict("GFX\npcs\scientist.jpg")
					e->room->NPC[7]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\Scientist\\Conversation.ogg");
					// EntityTexture e\room\NPC[7]\obj, DTextures[3]
					// FreeTexture tex
					ChangeNPCTextureID(e->room->NPC[7], 2);
					pvt = CreatePivot();
					RotateEntity(pvt, 90.0f, 0.0f, 0.0f);

					e->room->NPC[8] = CreateNPC(NPCtypeGuard, e->room->x - 3800.0f * RoomScale, 1.0f, e->room->z - 3900.0f * RoomScale);
					e->room->NPC[8]->State = 7.0f;
					e->room->NPC[9] = CreateNPC(NPCtypeD, e->room->x - 4000.0f * RoomScale, 1.1f, e->room->z - 3900.0f * RoomScale);
					e->room->NPC[9]->State2 = 1.0f;
					tex = LoadTexture_Strict("GFX\\npcs\\classd3.jpg");
					EntityTexture(e->room->NPC[9]->obj, tex);
					FreeTexture(tex);
					e->room->NPC[10] = CreateNPC(NPCtypeGuard, e->room->x - 4200.0f * RoomScale, 1.0f, e->room->z - 3900.0f * RoomScale);
					e->room->NPC[10]->State = 7.0f;

					for (i = 8; i <= 10; i++) {
						PositionEntity(pvt, EntityX(e->room->NPC[i]->Collider), EntityY(e->room->NPC[i]->Collider), EntityZ(e->room->NPC[i]->Collider));
						EntityPick(pvt, 20.0f);
						if (PickedEntity() != 0) {
							PositionEntity(e->room->NPC[i]->Collider, PickedX(), PickedY(), PickedZ(), 1);
							AlignToVector(e->room->NPC[i]->Collider, -PickedNX(), -PickedNY(), -PickedNZ(), 3);
							RotateEntity(e->room->NPC[i]->Collider, 0.0f, 90.0f, 0.0f);
						}
					}

					FreeEntity(pvt);

					PositionEntity(Curr173->Collider, EntityX(e->room->Objects[5], 1), 0.5f, EntityZ(e->room->Objects[5], 1));
					ResetEntity(Curr173->Collider);

					PositionEntity(Collider, PlayerRoom->x - 4096.0f * RoomScale, 0.3f, PlayerRoom->z + 192.0f * RoomScale);
					ResetEntity(Collider);

					e->EventState = 1.0f;
					e->EventState3 = 1.0f;
				}
			} else if (e->EventState < 10000.0f) {
				if (e->room->NPC[6]->SoundChn != 0) {
					if (ChannelPlaying(e->room->NPC[6]->SoundChn)) {
						e->room->NPC[6]->State = 6.0f;
						// PointEntity e\room\NPC[6]\Collider, e\room\obj
						if (AnimTime(e->room->NPC[6]->obj) >= 325.0f) {
							Animate2(e->room->NPC[6]->obj, AnimTime(e->room->NPC[6]->obj), 326, 328, 0.02f, 0);
						} else {
							Animate2(e->room->NPC[6]->obj, AnimTime(e->room->NPC[6]->obj), 320, 328, 0.05f, 0);
						}
					} else {
						Animate2(e->room->NPC[6]->obj, AnimTime(e->room->NPC[6]->obj), 328, 320, -0.02f, 0);
					}
				}

				if (IntroSFX(17) != 0) {
					if (EntityVisible(Curr173->Collider, Collider)) {
						if (EntityInView(Curr173->obj, Camera)) {
							Msg = "Press " + KeyName(KEY_BLINK) + " to blink.";
							MsgTimer = 280.0f;
							PlaySound_Strict(IntroSFX(17));
							IntroSFX(17) = {};
						}
					}
				}

				e->EventState = Min(e->EventState + FPSfactor / 3.0f, 5000.0f);
				if (e->EventState >= 130.0f && e->EventState - FPSfactor / 3.0f < 130.0f) {
					e->room->NPC[6]->SoundChn = PlaySound_Strict(IntroSFX(0));
				} else if (e->EventState > 230.0f) {
					temp = 1;
					for (i = 1; i <= 2; i++) {
						if (Distance(EntityX(e->room->NPC[i]->Collider), EntityZ(e->room->NPC[i]->Collider), EntityX(e->room->Objects[i + 2], 1), EntityZ(e->room->Objects[i + 2], 1)) > 0.3f) {
							PointEntity(e->room->NPC[i]->obj, e->room->Objects[i + 2]);
							RotateEntity(e->room->NPC[i]->Collider, 0.0f, CurveValue(EntityYaw(e->room->NPC[i]->obj), EntityYaw(e->room->NPC[i]->Collider), 15.0f), 0.0f);
							// moveentity(e\room\npc(i).Collider, 0, 0, 0.015 * FPSfactor)
							if (e->EventState > double(200 + i * 30)) e->room->NPC[i]->State = 1.0f;
							temp = 0;
						} else {
							e->room->NPC[i]->State = 0.0f;

							PointEntity(e->room->NPC[i]->obj, e->room->Objects[5]);
							RotateEntity(e->room->NPC[i]->Collider, 0.0f, CurveValue(EntityYaw(e->room->NPC[i]->obj), EntityYaw(e->room->NPC[i]->Collider), 15.0f), 0.0f);
						}
					}

					if (EntityX(Collider) < EntityX(e->room->obj) + 408.0f * RoomScale) {
						if (e->EventState >= 450.0f && e->EventState - FPSfactor / 3.0f < 450.0f) { // "mene huoneeseen"
							e->room->NPC[6]->SoundChn = PlaySound_Strict(IntroSFX(4));
						} else if (e->EventState >= 650.0f && e->EventState - FPSfactor / 3.0f < 650.0f) { // "viimeinen varoitus, 5 sek aikaa"
							e->room->NPC[6]->SoundChn = PlaySound_Strict(IntroSFX(5));
						} else if (e->EventState >= 850.0f && e->EventState - FPSfactor / 3.0f < 850.0f) { // "fire at will"
							UseDoor(e->room->RoomDoors[1], 0);
							// e\room\RoomDoors[1]\open = False
							e->room->NPC[6]->SoundChn = PlaySound_Strict(IntroSFX(6));
						} else if (e->EventState > 1000.0f) {
							e->room->NPC[0]->State = 1.0f;
							e->room->NPC[0]->State2 = 10.0f;
							e->room->NPC[0]->State3 = 1.0f;
							e->room->NPC[3]->State = 11.0f;
							e->room->RoomDoors[2]->locked = 0;
							UseDoor(e->room->RoomDoors[2], 0);
							e->room->RoomDoors[2]->locked = 1;
							e->EventState2 = 1.0f;
							return EventFlow::StopAll;
						}

						if (e->EventState > 850.0f) {
							PositionEntity(Collider, Min(EntityX(Collider), EntityX(e->room->obj) + 352.0f * RoomScale), EntityY(Collider), EntityZ(Collider));
						}
					} else if (temp == 1) { // pelaaja ja molemmat npc:t huoneessa
						e->EventState = 10000.0f;
						UseDoor(e->room->RoomDoors[1], 0);
					}
				}

				e->room->NPC[6]->State = 7.0f;
				PointEntity(e->room->NPC[6]->obj, Collider);
				RotateEntity(e->room->NPC[6]->Collider, 0.0f, CurveValue(EntityYaw(e->room->NPC[6]->obj), EntityYaw(e->room->NPC[6]->Collider), 20.0f), 0.0f, 1);

				PositionEntity(Curr173->Collider, EntityX(e->room->Objects[5], 1), EntityY(Curr173->Collider), EntityZ(e->room->Objects[5], 1));
				RotateEntity(Curr173->Collider, 0.0f, 0.0f, 0.0f, 1);
				ResetEntity(Curr173->Collider);
			} else if (e->EventState < 14000.0f) { // player is inside the room
				e->EventState = Min(e->EventState + FPSfactor, 13000.0f);

				if (e->EventState < 10300.0f) {
					PositionEntity(Collider, Max(EntityX(Collider), EntityX(e->room->obj) + 352.0f * RoomScale), EntityY(Collider), EntityZ(Collider));
				}

				e->room->NPC[6]->State = 6.0f;
				PointEntity(e->room->NPC[6]->obj, Curr173->Collider);
				RotateEntity(e->room->NPC[6]->Collider, 0.0f, CurveValue(EntityYaw(e->room->NPC[6]->obj), EntityYaw(e->room->NPC[6]->Collider), 50.0f), 0.0f, 1);

				if (e->EventState >= 10300.0f && e->EventState - FPSfactor < 10300.0f) { // "please approach SCP-173..."
					e->SoundCHN = PlaySound_Strict(IntroSFX(1));
					PositionEntity(Collider, Max(EntityX(Collider), EntityX(e->room->obj) + 352.0f * RoomScale), EntityY(Collider), EntityZ(Collider));
				} else if (e->EventState >= 10440.0f && e->EventState - FPSfactor < 10440.0f) { // the door opens
					UseDoor(e->room->RoomDoors[1], 0);
					e->SoundCHN = PlaySound_Strict(IntroSFX(7)); // bang
				} else if (e->EventState >= 10740.0f && e->EventState - FPSfactor < 10740.0f) { // "there seems to be a problem..."
					e->SoundCHN = PlaySound_Strict(IntroSFX(2));
				} else if (e->EventState >= 11145.0f && e->EventState - FPSfactor < 11145.0f) { // "I don't like this"
					e->SoundCHN = PlaySound_Strict(IntroSFX(10));
					e->room->NPC[1]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\ClassD\\DontLikeThis.ogg");
					PlaySound2(e->room->NPC[1]->Sound, Camera, e->room->NPC[2]->Collider);
				} else if (e->EventState >= 11561.0f && e->EventState - FPSfactor < 11561.0f) { // lights go out
					e->EventState = 14000.0f;
					PlaySound_Strict(IntroSFX(16));
					e->room->NPC[2]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\ClassD\\Breen.ogg");
					PlaySound2(e->room->NPC[2]->Sound, Camera, e->room->NPC[1]->Collider);
				}

				// Guard Alert
				if (e->EventState >= 10440.0f && e->EventState - FPSfactor < 11561.0f) {
					if (EntityX(Collider) < EntityX(e->room->RoomDoors[1]->frameobj, 1)) {
						if (bbNe(e->room->NPC[0]->State, 12.0f)) {
							e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\Guard\\Balcony\\Alert" + bbStr(Rand(1, 2)) + ".ogg");
							e->room->NPC[0]->SoundChn = PlaySound2(e->room->NPC[0]->Sound, Camera, e->room->NPC[0]->Collider, 20.0f);
							e->room->NPC[0]->State = 12.0f;
							e->room->NPC[0]->State2 = 1.0f;
						}
					}
				}

				if (e->EventState > 10300.0f) {
					if (e->EventState > 10560.0f) {
						if (e->EventState < 10750.0f) {
							e->room->NPC[1]->State = 1.0f;
							e->room->NPC[1]->CurrSpeed = 0.005f;
						} else {
							e->room->NPC[1]->State = 0.0f;
							e->room->NPC[1]->CurrSpeed = CurveValue(0.0f, e->room->NPC[1]->CurrSpeed, 10.0f);
						}
					}

					if (AnimTime(e->room->NPC[6]->obj) >= 325.0f) {
						Animate2(e->room->NPC[6]->obj, AnimTime(e->room->NPC[6]->obj), 326, 328, 0.02f, 0);
					} else {
						Animate2(e->room->NPC[6]->obj, AnimTime(e->room->NPC[6]->obj), 320, 328, 0.05f, 0);
					}
				}

				PositionEntity(Curr173->Collider, EntityX(e->room->Objects[5], 1), EntityY(Curr173->Collider), EntityZ(e->room->Objects[5], 1));
				RotateEntity(Curr173->Collider, 0.0f, 0.0f, 0.0f, 1);
				ResetEntity(Curr173->Collider);
			} else if (e->EventState < 20000.0f) {
				pvt = CreatePivot();
				PositionEntity(pvt, EntityX(Camera), EntityY(Curr173->Collider, 1) - 0.05f, EntityZ(Camera));
				PointEntity(pvt, Curr173->Collider);
				RotateEntity(Collider, EntityPitch(Collider), CurveAngle(EntityYaw(pvt), EntityYaw(Collider), 40.0f), 0.0f);

				TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
				user_camera_pitch = CurveAngle(EntityPitch(pvt), user_camera_pitch + 90.0f, 40.0f);
				user_camera_pitch -= 90.0f;
				FreeEntity(pvt);

				e->room->NPC[6]->State = 6.0f;
				PointEntity(e->room->NPC[6]->obj, Curr173->Collider);
				RotateEntity(e->room->NPC[6]->Collider, 0.0f, CurveValue(EntityYaw(e->room->NPC[6]->obj), EntityYaw(e->room->NPC[6]->Collider), 20.0f), 0.0f, 1);
				Animate2(e->room->NPC[6]->obj, AnimTime(e->room->NPC[6]->obj), 357, 381, 0.05f);

				e->EventState = Min(e->EventState + FPSfactor, 19000.0f);
				if (e->EventState < 14100.0f) { // lights go out and 173 kills the first Class D

					// 14000-14030
					if (e->EventState < 14060.0f) {
						BlinkTimer = Max((14000.0f - e->EventState) / 2.0f - Rnd(0.0f, 1.0f), -10.0f);
						// 0-60,   90-640
						if (bbEq(BlinkTimer, -10.0f)) {
							PointEntity(Curr173->Collider, e->room->NPC[1]->obj);
							RotateEntity(Curr173->Collider, 0.0f, EntityYaw(Curr173->Collider), 0.0f);
							MoveEntity(Curr173->Collider, 0.0f, 0.0f, Curr173->Speed * 0.6f * FPSfactor);

							Curr173->SoundChn = LoopSound2(StoneDragSFX, Curr173->SoundChn, Camera, Curr173->Collider, 10.0f, Curr173->State);

							Curr173->State = CurveValue(1.0f, Curr173->State, 3.0f);

						} else {
							Curr173->State = Max(0.0f, Curr173->State - FPSfactor / 20.0f);
						}
					} else if (e->EventState < 14065.0f) {
						BlinkTimer = -10.0f;
						if (bbEq(e->room->NPC[1]->State, 0.0f)) PlaySound2(NeckSnapSFX(Rand(0, 2)), Camera, Curr173->Collider);

						// e\room\NPC[0]\State=8
						SetAnimTime(e->room->NPC[1]->obj, 0.0f);
						e->room->NPC[1]->State = 6.0f;
						PositionEntity(Curr173->Collider, EntityX(e->room->NPC[1]->obj), EntityY(Curr173->Collider), EntityZ(e->room->NPC[1]->obj));
						ResetEntity(Curr173->Collider);
						PointEntity(Curr173->Collider, e->room->NPC[2]->Collider);

						e->room->NPC[2]->State = 3.0f;
						RotateEntity(e->room->NPC[2]->Collider, 0.0f, EntityYaw(e->room->NPC[2]->Collider), 0.0f);
						Animate2(e->room->NPC[2]->obj, AnimTime(e->room->NPC[2]->obj), 406, 382, -0.01f * 15.0f);
						MoveEntity(e->room->NPC[2]->Collider, 0.0f, 0.0f, -0.01f * FPSfactor);

						// Guard WTF
						e->room->NPC[0]->State = 12.0f;
						if (e->room->NPC[0]->Sound != 0) {
							StopChannel(e->room->NPC[0]->SoundChn);
							FreeSound_Strict(e->room->NPC[0]->Sound);
							e->room->NPC[0]->Sound = {};
						}
						e->room->NPC[0]->Angle = 180.0f;
						e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\Guard\\Balcony\\WTF" + bbStr(Rand(1, 2)) + ".ogg");
						e->room->NPC[0]->SoundChn = PlaySound2(e->room->NPC[0]->Sound, Camera, e->room->NPC[0]->Collider, 20.0f);
						e->room->NPC[0]->State2 = 0.0f;
					} else {
						Animate2(e->room->NPC[1]->obj, AnimTime(e->room->NPC[1]->obj), 0, 19, 0.2f, 0);
						if (e->room->NPC[2]->Sound == 0) {
							e->room->NPC[2]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\ClassD\\Gasp.ogg");
							PlaySound2(e->room->NPC[2]->Sound, Camera, e->room->NPC[2]->Collider, 8.0f);
						}
					}

					if (e->EventState > 14080.0f && e->EventState - FPSfactor < 14080.0f) PlaySound_Strict(IntroSFX(12));
					CameraShake = 3.0f;
				} else if (e->EventState < 14200.0f) { // kills the other class d
					Animate2(e->room->NPC[1]->obj, AnimTime(e->room->NPC[1]->obj), 0, 19, 0.2f, 0);

					// Animate2(e\room\NPC[0]\obj, AnimTime(e\room\NPC[0]\obj), 110, 120, 0.2, False)
					e->room->NPC[0]->State = 8.0f;
					if (e->EventState > 14105.0f) {
						if (bbNe(e->room->NPC[2]->State, 6.0f)) PlaySound2(NeckSnapSFX(1), Camera, e->room->NPC[2]->Collider, 8.0f);
						e->room->NPC[2]->State = 6.0f;
						PositionEntity(Curr173->Collider, EntityX(e->room->NPC[2]->obj), EntityY(Curr173->Collider), EntityZ(e->room->NPC[2]->obj));
						ResetEntity(Curr173->Collider);
						PointEntity(Curr173->Collider, Collider);
					}
					if (e->EventState < 14130.0f) {
						SetAnimTime(e->room->NPC[2]->obj, 50.0f);
						BlinkTimer = -10.0f;
						LightBlink = 1.0f;
					} else {
						Animate2(e->room->NPC[2]->obj, AnimTime(e->room->NPC[2]->obj), 50, 60, 0.2f, 0);
						Curr173->Idle = 0.0f;
					}
					if (e->EventState > 14100.0f && e->EventState - FPSfactor < 14100.0f) PlaySound_Strict(IntroSFX(8));
					if (e->EventState < 14150.0f) CameraShake = 5.0f;
				} else {
					Animate2(e->room->NPC[2]->obj, AnimTime(e->room->NPC[2]->obj), 45, 60, 0.2f, 0);
					if (e->EventState > 14300.0f) {
						if (e->EventState > 14600.0f && e->EventState < 14700.0f) {
							BlinkTimer = -10.0f;
							LightBlink = 1.0f;
						}
						if (EntityX(Collider) < EntityX(e->room->obj) + 448.0f * RoomScale) e->EventState = 20000.0f;
					}
				}
			} else if (e->EventState < 30000.0f) {
				e->EventState = Min(e->EventState + FPSfactor, 30000.0f);
				if (e->EventState < 20100.0f) {
					CameraShake = 2.0f;
				} else {
					if (e->EventState < 20200.0f) { // lights go out again and 173 teleports next to the guard
						if (e->EventState > 20105.0f && e->EventState - FPSfactor < 20105.0f) {
							PlaySound_Strict(IntroSFX(9));
							PositionEntity(e->room->NPC[0]->Collider, EntityX(e->room->obj) - 160.0f * RoomScale, EntityY(e->room->NPC[0]->Collider) + 0.1f, EntityZ(e->room->obj) + 1280.0f * RoomScale);
							ResetEntity(e->room->NPC[0]->Collider);

							// Guard OhShit
							if (e->room->NPC[0]->Sound != 0) {
								StopChannel(e->room->NPC[0]->SoundChn);
								FreeSound_Strict(e->room->NPC[0]->Sound);
								e->room->NPC[0]->Sound = {};
							}
							e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\Guard\\Balcony\\OhSh.ogg");
							e->room->NPC[0]->SoundChn = PlaySound2(e->room->NPC[0]->Sound, Camera, e->room->NPC[0]->Collider, 20.0f);
						}
						if (e->EventState > 20105.0f) {
							Curr173->Idle = 1.0f;
							PointEntity(e->room->NPC[0]->Collider, Curr173->obj);
							PositionEntity(Curr173->Collider, EntityX(e->room->obj) - 608.0f * RoomScale, EntityY(e->room->obj) + 480.0f * RoomScale, EntityZ(e->room->obj) + 1312.0f * RoomScale);
							ResetEntity(Curr173->Collider);
							PointEntity(Curr173->Collider, e->room->NPC[0]->Collider);
						}

						BlinkTimer = -10.0f;
						LightBlink = 1.0f;
						CameraShake = 3.0f;
					} else if (e->EventState < 20300.0f) { // lights on, the guard starts shooting at 173
						PointEntity(e->room->NPC[0]->Collider, Curr173->Collider);
						MoveEntity(e->room->NPC[0]->Collider, 0.0f, 0.0f, -0.002f);
						e->room->NPC[0]->State = 2.0f;
						UpdateSoundOrigin(e->room->NPC[0]->SoundChn, Camera, e->room->NPC[0]->Collider, 20.0f);
						if (e->EventState > 20260.0f && e->EventState - FPSfactor < 20260.0f) PlaySound_Strict(IntroSFX(12));
					} else { // lights out, guard dies

						if (e->EventState - FPSfactor < 20300.0f) {
							BlinkTimer = -10.0f;
							LightBlink = 1.0f;
							CameraShake = 3.0f;
							PlaySound_Strict(IntroSFX(11));
							PlaySound2(NeckSnapSFX(1), Camera, e->room->NPC[0]->Collider, 8.0f);

							Curr173->Idle = 0.0f;

							e->SoundCHN = PlaySound_Strict(IntroSFX(15));

							PositionEntity(Curr173->Collider, EntityX(PlayerRoom->obj) - 400.0f * RoomScale, 100.0f, EntityZ(PlayerRoom->obj) + 1072.0f * RoomScale);
							ResetEntity(Curr173->Collider);

							for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
								if (r->roomTemplate->Name == "start") {
									DebugLog("tostart");
									// Msg = "Press "+KeyName(KEY_SAVE)+" to save."
									// MsgTimer = 70*8

									PlayerRoom = r;

									x = EntityX(r->obj, 1) + 3712.0f * RoomScale;
									y = 384.0f * RoomScale;
									z = EntityZ(r->obj, 1) + 1312.0f * RoomScale;

									PositionEntity(Collider, x + (EntityX(Collider) - EntityX(e->room->obj)), y + EntityY(Collider) + 0.4f, z + (EntityZ(Collider) - EntityZ(e->room->obj)));
									DropSpeed = 0.0f;
									ResetEntity(Collider);

									for (i = 0; i <= 2; i++) {
										PositionEntity(e->room->NPC[i]->Collider, x + (EntityX(e->room->NPC[i]->Collider) - EntityX(e->room->obj)), y + EntityY(e->room->NPC[i]->Collider) + 0.4f, z + (EntityZ(e->room->NPC[i]->Collider) - EntityZ(e->room->obj)));
										ResetEntity(e->room->NPC[i]->Collider);
									}

									ShouldPlay = 0;

									for (i = 0; i <= 9; i++) {
										FreeSound_Strict(IntroSFX(i));
									}
									for (i = 16; i <= 18; i++) {
										FreeSound_Strict(IntroSFX(i));
									}

									r->NPC[0] = e->room->NPC[0];
									r->NPC[0]->State = 8.0f;

									for (do_ = bbFirst<Door>(); do_ != nullptr; do_ = bbAfter(do_)) {
										if (do_->room == e->room) {
											RemoveDoor(do_);
										}
									}

									for (w = bbFirst<WayPoint>(); w != nullptr; w = bbAfter(w)) {
										if (w->room == e->room) {
											FreeEntity(w->obj);
											bbDelete(w);
										}
									}

									for (i = 3; i <= 4; i++) {
										RemoveNPC(e->room->NPC[i]);
									}
									r->NPC[1] = e->room->NPC[6];
									// RemoveNPC(e\room\NPC[7])

									FreeEntity(e->room->obj);
									bbDelete(e->room);

									for (sc = bbFirst<SecurityCam>(); sc != nullptr; sc = bbAfter(sc)) {
										if (sc->room == e->room) bbDelete(sc);
									}

									ShowEntity(Fog);
									AmbientLight(float(Brightness), float(Brightness), float(Brightness));
									CameraFogRange(Camera, CameraFogNear, CameraFogFar);
									CameraFogMode(Camera, 1);

									e->EventState2 = 1.0f;

									// For i = 8 To 10
									//	RemoveNPC(e\room\NPC[i])
									// Next

									break;
								}
							}
						}
					}
				}
			}
		}

	} else {
		if (KillTimer < 0.0f) {
			if (bbEq(e->room->NPC[3]->State, 11.0f)) {
				LoadEventSound(e, "SFX\\Room\\Intro\\Guard\\Ulgrin\\EscortTerminated.ogg");
				PlaySound_Strict(e->Sound);
			}
		}

		for (i = 0; i <= 6; i++) {
			if (IntroSFX(i) != 0) {
				FreeSound_Strict(IntroSFX(i));
				IntroSFX(i) = {};
			}
		}
		FreeSound_Strict(IntroSFX(16));
		IntroSFX(16) = {};

		e->EventState2 = 1.0f;
	}

	if (PlayerRoom == e->room) {
		if (e->EventState >= 10.0f) {
			CameraRange(Camera, 0.05f, 15.0f);
			if (e->room->NPC[7] != nullptr) {
				RemoveNPC(e->room->NPC[7]);
			}
		} else {
			CameraRange(Camera, 0.05f, 40.0f);
		}
		CameraFogMode(Camera, 0);
		AmbientLight(140.0f, 140.0f, 140.0f);
		HideEntity(Fog);

		LightVolume = 4.0f;
		TempLightVolume = 4.0f;
	} else {
		DebugLog("delete intro event");
		RemoveEvent(e);
	}
	return EventFlow::Next;
}

static void registerUpdates(core::Registry<EventType> &reg) {
	content::add(reg, "173", {.update = update173});
}

void content::registerEvents173(Registries &reg) {
	registerUpdates(reg.events);
}
