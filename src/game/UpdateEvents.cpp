// Machine-translated from UpdateEvents.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

void UpdateEvents() {
	int tex = 0, ia = 0, ib = 0, ic = 0, id = 0, tempInt = 0, tempInt2 = 0, ix = 0, iy = 0, oldSeed = 0, dir = 0, firstX = 0, lastX = 0, firstY = 0, lastY = 0, sf = 0, b = 0, t = 0, Achv1074 = 0, aa = 0, prevGenLever = 0, nazi = 0, sound = 0, place = 0;
	bbRef<Doors> do_, dr;
	bbRef<WayPoints> w, wayp;
	bbRef<Decals> de, d;
	float fdir = 0.0f, tempF = 0.0f, tempF2 = 0.0f, tempF3 = 0.0f, bb = 0.0f, cc = 0.0f, ang = 0.0f, scale = 0.0f, xspawn = 0.0f, zspawn = 0.0f;
	bbVec<int, 8> Meshes;
	std::string tempStr, texname;
	bbRef<ItemTemplates> itt;
	bbRef<Dummy1499> du;
	CatchErrors("Uncaught (UpdateEvents)");
	float dist = 0.0f;
	int i = 0, temp = 0, pvt = 0;
	std::string strtemp;
	int j = 0, k = 0;

	bbRef<Particles> p;
	bbRef<NPCs> n;
	bbRef<Rooms> r;
	bbRef<Events> e, e2;
	bbRef<Items> it, it2;
	bbRef<Emitters> em;
	bbRef<SecurityCams> sc, sc2;

	std::string CurrTrigger = "";

	float x = 0.0f, y = 0.0f, z = 0.0f;

	float angle = 0.0f;

	CurrStepSFX = 0;

	UpdateRooms();

	for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
		do { // flat else-if chain
			if (e->EventName == "exit1") {
				// [Block]
				if (RemoteDoorOn == 0) {
					e->room->RoomDoors[4]->locked = 1;
				} else if (RemoteDoorOn & int(bbEq(e->EventState3, 0.0f))) {
					e->room->RoomDoors[4]->locked = 0;
					if (e->room->RoomDoors[4]->open) {
						if ((e->room->RoomDoors[4]->openstate > 50.0f) | (EntityDistance(Collider, e->room->RoomDoors[4]->frameobj) < 0.5f)) {
							e->room->RoomDoors[4]->openstate = Min(e->room->RoomDoors[4]->openstate, 50.0f);
							e->room->RoomDoors[4]->open = 0;
							PlaySound2(LoadTempSound("SFX\\Door\\DoorError.ogg"), Camera, e->room->RoomDoors[4]->frameobj);
						}
					}
				} else {
					e->room->RoomDoors[4]->locked = 0;

					if (Curr096 != nullptr) {
						if (bbEq(Curr096->State, 0.0f) || bbEq(Curr096->State, 5.0f)) {
							e->EventState2 = UpdateElevators(e->EventState2, e->room->RoomDoors[0], e->room->RoomDoors[1], e->room->Objects[8], e->room->Objects[9], e);
						} else {
							e->EventState2 = Update096ElevatorEvent(e, e->EventState2, e->room->RoomDoors[0], e->room->Objects[8]);
						}
					} else {
						e->EventState2 = UpdateElevators(e->EventState2, e->room->RoomDoors[0], e->room->RoomDoors[1], e->room->Objects[8], e->room->Objects[9], e);
					}

					EntityAlpha(Fog, 1.0f);
				}
				// [End Block]
				break;
			}
			if (e->EventName == "alarm") { // the alarm in the starting room
				// [Block]

				if (e->room->RoomDoors[5] == nullptr) {
					for (i = 0; i <= 3; i++) {
						if (e->room->AdjDoor[i] != nullptr) {
							e->room->RoomDoors[5] = e->room->AdjDoor[i];
							e->room->RoomDoors[5]->open = 1;
							break;
						}
					}
				}
				if (bbEq(e->EventState, 0.0f)) {
					if (PlayerRoom == e->room) {
						e->room->RoomDoors[2]->open = 1;

						ShowEntity(Fog);
						AmbientLight(float(Brightness), float(Brightness), float(Brightness));
						CameraFogRange(Camera, CameraFogNear, CameraFogFar);
						CameraFogMode(Camera, 1);
						if (SelectedDifficulty->saveType == SAVEANYWHERE) {
							Msg = "Press " + KeyName(KEY_SAVE) + " to save.";
							MsgTimer = 280.0f;
							// SetSaveMSG("Press "+KeyName(KEY_SAVE)+" to save.")
						} else if (SelectedDifficulty->saveType == SAVEONSCREENS) {
							Msg = "Saving is only permitted on clickable monitors scattered throughout the facility.";
							MsgTimer = 560.0f;
							// SetSaveMSG("Saving is only permitted on clickable monitors scattered throughout the facility.")
						}

						Curr173->Idle = 0.0f;

						while (e->room->RoomDoors[1]->openstate < 180.0f) {
							e->room->RoomDoors[1]->openstate = Min(180.0f, e->room->RoomDoors[1]->openstate + 0.8f);
							MoveEntity(e->room->RoomDoors[1]->obj, Sin(e->room->RoomDoors[1]->openstate) / 180.0f, 0.0f, 0.0f);
							MoveEntity(e->room->RoomDoors[1]->obj2, -Sin(e->room->RoomDoors[1]->openstate) / 180.0f, 0.0f, 0.0f);
						}

						if (e->room->NPC[0] != nullptr) {
							SetNPCFrame(e->room->NPC[0], 74.0f);
							e->room->NPC[0]->State = 8.0f;
						}

						if (e->room->NPC[1] == nullptr) {
							e->room->NPC[1] = CreateNPC(NPCtypeD, 0.0f, 0.0f, 0.0f);
							ChangeNPCTextureID(e->room->NPC[1], 3);
							// tex = LoadTexture_Strict("GFX\npcs\scientist2.jpg")
							e->room->NPC[1]->texture = "GFX\\npcs\\scientist2.jpg";
							// EntityTexture e\room\NPC[1]\obj, tex
							// FreeTexture tex
							ChangeNPCTextureID(e->room->NPC[1], 3);
						}
						PositionEntity(e->room->NPC[1]->Collider, e->room->x, 0.5f, e->room->z - 1.0f, 1);
						ResetEntity(e->room->NPC[1]->Collider);
						SetNPCFrame(e->room->NPC[1], 210.0f);

						if (e->room->NPC[2] == nullptr) {
							e->room->NPC[2] = CreateNPC(NPCtypeGuard, 0.0f, 0.0f, 0.0f);
						}
						// x-240
						PositionEntity(e->room->NPC[2]->Collider, e->room->x, 0.5f, e->room->z + 528.0f * RoomScale, 1);
						ResetEntity(e->room->NPC[2]->Collider);
						e->room->NPC[2]->State = 7.0f;
						PointEntity(e->room->NPC[2]->Collider, e->room->NPC[1]->Collider);

						if (e->room->NPC[0] == nullptr) {
							e->room->NPC[3] = CreateNPC(NPCtypeGuard, EntityX(e->room->Objects[2], 1), EntityY(e->room->Objects[2], 1), EntityZ(e->room->Objects[2], 1));
							// e\room\NPC[3]\Angle = 180
							RotateEntity(e->room->NPC[3]->Collider, 0.0f, 90.0f, 0.0f);
							SetNPCFrame(e->room->NPC[3], 286.0f);
							e->room->NPC[3]->State = 8.0f;
							MoveEntity(e->room->NPC[3]->Collider, 1.0f, 0.0f, 0.0f);

							e->room->NPC[4] = CreateNPC(NPCtypeD, EntityX(e->room->Objects[3], 1), 0.5f, EntityZ(e->room->Objects[3], 1));
							// PointEntity(e\room\NPC[4]\Collider, e\room\Objects[7])
							SetNPCFrame(e->room->NPC[4], 19.0f);
							e->room->NPC[4]->State = 3.0f;
							RotateEntity(e->room->NPC[4]->Collider, 0.0f, 270.0f, 0.0f);
							MoveEntity(e->room->NPC[4]->Collider, 0.0f, 0.0f, 2.65f);

							e->room->NPC[5] = CreateNPC(NPCtypeD, EntityX(e->room->Objects[4], 1), 0.5f, EntityZ(e->room->Objects[4], 1));
							ChangeNPCTextureID(e->room->NPC[5], 6);
							// PointEntity(e\room\NPC[5]\Collider, e\room\Objects[7])
							SetNPCFrame(e->room->NPC[5], 19.0f);
							e->room->NPC[5]->State = 3.0f;
							RotateEntity(e->room->NPC[5]->Collider, 0.0f, 270.0f, 0.0f);
							// tex = LoadTexture_Strict("GFX\npcs\classd2.jpg")

							//	e\room\NPC[5]\texture = "GFX\npcs\classd2.jpg"
							// EntityTexture e\room\NPC[5]\obj, tex
							// FreeTexture tex

							MoveEntity(e->room->NPC[5]->Collider, 0.25f, 0.0f, 3.0f);
							RotateEntity(e->room->NPC[5]->Collider, 0.0f, 0.0f, 0.0f);

							x = EntityX(e->room->obj, 1) + 3712.0f * RoomScale;
							y = 384.0f * RoomScale;
							z = EntityZ(e->room->obj, 1) + 1312.0f * RoomScale;

							for (i = 3; i <= 5; i++) {
								PositionEntity(e->room->NPC[i]->Collider, x + (EntityX(e->room->NPC[i]->Collider) - EntityX(e->room->obj)), y + EntityY(e->room->NPC[i]->Collider) + 0.4f, z + (EntityZ(e->room->NPC[i]->Collider) - EntityZ(e->room->obj)));
								ResetEntity(e->room->NPC[i]->Collider);
							}
						}

						e->EventState = 1.0f;
					}
				} else {
					if (e->room->NPC[0] != nullptr) AnimateNPC(e->room->NPC[0], 249.0f, 286.0f, 0.4f, 0);

					CurrTrigger = CheckTriggers();

					if (CurrTrigger == "173scene_timer") {
						e->EventState += FPSfactor;
					} else if (CurrTrigger == "173scene_activated") {
						e->EventState = Max(e->EventState, 500.0f);
					}

					if (e->EventState < 850.0f) {
						PositionEntity(Curr173->Collider, e->room->x + 32.0f * RoomScale, 0.31f, e->room->z + 1072.0f * RoomScale, 1);
						HideEntity(Curr173->obj);
					}

					if (e->EventState >= 500.0f) {
						e->EventState += FPSfactor;

						if (bbEq(e->EventState2, 0.0f)) {
							// CanSave = False
							ShowEntity(Curr173->obj);
							if (int(e->EventState > 900.0f) & e->room->RoomDoors[5]->open) {
								if (e->EventState - FPSfactor <= 900.0f) {
									e->room->NPC[1]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\WhatThe.ogg");
									e->room->NPC[1]->SoundChn = PlaySound2(e->room->NPC[1]->Sound, Camera, e->room->NPC[1]->Collider);
								}
								e->room->NPC[1]->State = 3.0f;
								e->room->NPC[1]->CurrSpeed = CurveValue(-0.008f, e->room->NPC[1]->CurrSpeed, 5.0f);
								AnimateNPC(e->room->NPC[1], 260.0f, 236.0f, e->room->NPC[1]->CurrSpeed * 18.0f);
								RotateEntity(e->room->NPC[1]->Collider, 0.0f, 0.0f, 0.0f);

								if (e->EventState > 900.0f + 2.5f * 70.0f) {
									if (bbNe(e->room->NPC[2]->State, 1.0f)) {
										e->room->NPC[2]->CurrSpeed = CurveValue(-0.012f, e->room->NPC[2]->CurrSpeed, 5.0f);
										AnimateNPC(e->room->NPC[2], 39.0f, 76.0f, e->room->NPC[2]->CurrSpeed * 40.0f);
										MoveEntity(e->room->NPC[2]->Collider, 0.0f, 0.0f, e->room->NPC[2]->CurrSpeed * FPSfactor);
										e->room->NPC[2]->State = 8.0f;

										// z-512
										if (EntityZ(e->room->NPC[2]->Collider) < e->room->z) {
											PointEntity(e->room->NPC[2]->obj, e->room->NPC[1]->Collider);
											RotateEntity(e->room->NPC[2]->Collider, 0.0f, CurveAngle(EntityYaw(e->room->NPC[2]->obj) - 180.0f, EntityYaw(e->room->NPC[2]->Collider), 15.0f), 0.0f);
										} else {
											RotateEntity(e->room->NPC[2]->Collider, 0.0f, 0.0f, 0.0f);
										}
									}
								}

								if (e->EventState < 1180.0f) {
									PositionEntity(Curr173->Collider, e->room->x + 32.0f * RoomScale, 0.31f, e->room->z + 1072.0f * RoomScale, 1);
									RotateEntity(Curr173->Collider, 0.0f, 190.0f, 0.0f);

									if (e->EventState > 970.0f && e->EventState < 900.0f + 2.5f * 70.0f) {
										AnimateNPC(e->room->NPC[2], 1539.0f, 1553.0f, 0.2f, 0);
										PointEntity(e->room->NPC[2]->obj, Curr173->Collider);
										RotateEntity(e->room->NPC[2]->Collider, 0.0f, CurveAngle(EntityYaw(e->room->NPC[2]->obj), EntityYaw(e->room->NPC[2]->Collider), 15.0f), 0.0f);
									}

								} else {
									if (e->EventState - FPSfactor < 1180.0f) {
										PlaySound_Strict(IntroSFX(11));
										LightBlink = 3.0f;
										PlaySound2(StoneDragSFX, Camera, Curr173->Collider);
										PointEntity(Curr173->Collider, e->room->NPC[2]->Collider);
										if (EntityY(Collider) < 320.0f * RoomScale) BlinkTimer = -10.0f;
									}

									PositionEntity(Curr173->Collider, e->room->x - 96.0f * RoomScale, 0.31f, e->room->z + 592.0f * RoomScale, 1);
									RotateEntity(Curr173->Collider, 0.0f, 190.0f, 0.0f);

									if (bbNe(e->room->NPC[2]->State, 1.0f) && KillTimer >= 0.0f) {
										if (EntityZ(e->room->NPC[2]->Collider) < e->room->z - 1150.0f * RoomScale) {
											e->room->RoomDoors[5]->open = 0;
											LightBlink = 3.0f;
											PlaySound_Strict(IntroSFX(11));
											BlinkTimer = -10.0f;
											PlaySound2(StoneDragSFX, Camera, Curr173->Collider);
											if ((EntityDistance(Curr173->Collider, Collider) < 2.5f) & (bbAbs(EntityY(Collider) - EntityY(Curr173->Collider)) < 1.0f)) {
												PositionEntity(Curr173->Collider, EntityX(Collider), EntityY(Collider), EntityZ(Collider));
											} else {
												PositionEntity(Curr173->Collider, 0.0f, 0.0f, 0.0f);
											}
											ResetEntity(Curr173->Collider);
											Msg = "Hold " + KeyName(KEY_SPRINT) + " to run.";
											MsgTimer = 560.0f;
										}
									}
								}

								// If Ulgrin can see the player then start shooting at them.
								if (int(CurrTrigger == "173scene_end") & EntityVisible(e->room->NPC[2]->Collider, Collider) & int(!NoTarget)) {
									e->room->NPC[2]->State = 1.0f;
									e->room->NPC[2]->State3 = 1.0f;
								} else if (bbEq(e->room->NPC[2]->State, 1.0f) & !EntityVisible(e->room->NPC[2]->Collider, Collider)) {
									e->room->NPC[2]->State = 0.0f;
									e->room->NPC[2]->State3 = 0.0f;
								}

								if (bbEq(e->room->NPC[2]->State, 1.0f)) e->room->RoomDoors[5]->open = 1;
							} else {
								CanSave = 1;
								if (bbNe(e->room->NPC[2]->State, 1.0f)) {
									if (EntityX(Collider) < e->room->x + 1384.0f * RoomScale) e->EventState = Max(e->EventState, 900.0f);

									if (bbEq(e->room->RoomDoors[5]->openstate, 0.0f)) {
										// HideEntity e\room\NPC[1]\obj
										// HideEntity e\room\NPC[1]\Collider
										//
										// HideEntity e\room\NPC[2]\obj
										// HideEntity e\room\NPC[2]\Collider

										if (e->room->NPC[1] != nullptr) RemoveNPC(e->room->NPC[1]);
										if (e->room->NPC[2] != nullptr) RemoveNPC(e->room->NPC[2]);

										e->EventState2 = 1.0f;
									}
								}
							}
						}

						//	If e\EventState > 900+3*70 And e\EventState < 900+4*70 Then
						//		CameraShake = 0.2
						//	ElseIf e\EventState > 900+32.3*70 And e\EventState < 900+34*70
						//		CameraShake = 0.4
						//	ElseIf e\EventState > 900+51*70 And e\EventState < 900+53.5*70
						//		CameraShake = 1.0
						//	ElseIf e\EventState > 900+57.5*70 And e\EventState < 900+58.5*70
						//		CameraShake = 0.4
						//	EndIf

						PositionEntity(e->room->Objects[0], EntityX(e->room->Objects[0], 1), -Max(e->EventState - 1300.0f, 0.0f) / 4500.0f, EntityZ(e->room->Objects[0], 1), 1);
						RotateEntity(e->room->Objects[0], -Max(e->EventState - 1320.0f, 0.0f) / 130.0f, 0.0f, -Max(e->EventState - 1300.0f, 0.0f) / 40.0f, 1);

						PositionEntity(e->room->Objects[1], EntityX(e->room->Objects[1], 1), -Max(e->EventState - 1800.0f, 0.0f) / 5000.0f, EntityZ(e->room->Objects[1], 1), 1);
						RotateEntity(e->room->Objects[1], -Max(e->EventState - 2040.0f, 0.0f) / 135.0f, 0.0f, -Max(e->EventState - 2040.0f, 0.0f) / 43.0f, 1);

						if (EntityDistance(e->room->Objects[0], Collider) < 2.5f) {
							if (Rand(300) == 2) PlaySound2(DecaySFX(Rand(1, 3)), Camera, e->room->Objects[0], 3.0f);
						}
					}

					if (e->EventState < 2000.0f) {
						if (e->SoundCHN == 0) {
							e->SoundCHN = PlaySound_Strict(AlarmSFX(0));
						} else {
							if (!ChannelPlaying(e->SoundCHN)) e->SoundCHN = PlaySound_Strict(AlarmSFX(0));
						}
					}

					if (e->EventState3 < 11.0f) {
						if (!ChannelPlaying(e->SoundCHN2)) {
							e->EventState3 += 1.0f;

							if (e->Sound2 != 0) {
								FreeSound_Strict(e->Sound2);
								e->Sound2 = 0;
							}

							e->Sound2 = LoadSound_Strict("SFX\\Alarm\\Alarm2_" + bbStr(bbInt(e->EventState3)) + ".ogg");
							e->SoundCHN2 = PlaySound_Strict(e->Sound2);
						} else {
							if (bbInt(e->EventState3) == 8) CameraShake = 1.0f;
						}
					}

					if (std::fmod(e->EventState, 600.0f) > 300.0f && std::fmod(e->EventState + FPSfactor, 600.0f) < 300.0f) {
						i = bbInt(Floor((e->EventState - 5000.0f) / 600.0f) + 1.0f);

						if (i == 0) PlaySound_Strict(LoadTempSound("SFX\\Room\\Intro\\PA\\scripted\\scripted6.ogg"));

						if (i > 0 && i < 26) {
							if (!CommotionState(i)) { // Prevents the same commotion file from playing more then once.
								PlaySound_Strict(LoadTempSound("SFX\\Room\\Intro\\Commotion\\Commotion" + bbStr(i) + ".ogg"));
								CommotionState(i) = 1;
							}
						}

						if (i > 26) {
							if (e->room->NPC[0] != nullptr) RemoveNPC(e->room->NPC[0]);
							// If e\room\NPC[1] <> Null Then RemoveNPC(e\room\NPC[1])
							// If e\room\NPC[2] <> Null Then RemoveNPC(e\room\NPC[2])

							FreeEntity(e->room->Objects[0]);
							FreeEntity(e->room->Objects[1]);
							e->room->Objects[0] = 0;
							e->room->Objects[1] = 0;

							DebugLog("delete alarm");

							RemoveEvent(e);
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "173") { // the intro sequence
				// [Block]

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

								StopStream_Strict(MusicCHN);
								MusicCHN = StreamSound_Strict("SFX\\Music\\" + Music(13) + ".ogg", CurrMusicVolume, Mode);
								NowPlaying = ShouldPlay;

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
									goto bb_exit1;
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
											em->Room = PlayerRoom;

											em = CreateEmitter(PlayerRoom->x - (3168.0f + 1024.0f) * RoomScale, 373.0f * RoomScale, PlayerRoom->z + 204.0f * RoomScale, 0);
											TurnEntity(em->Obj, 90.0f, 0.0f, 0.0f, 1);
											em->RandAngle = 7.0f;
											em->Speed = 0.03f;
											em->SizeChange = 0.003f;
											em->Room = PlayerRoom;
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
										e->room->NPC[7]->Sound = 0;
									}
								}

								FreeEntity(e->room->Objects[9]);
								e->room->Objects[9] = 0;
								FreeEntity(e->room->Objects[10]);
								e->room->Objects[10] = 0;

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
										e->room->NPC[7]->Sound = 0;
									}
								}

								if (e->room->NPC[7]->Sound != 0) e->room->NPC[7]->SoundChn = LoopSound2(e->room->NPC[7]->Sound, e->room->NPC[7]->SoundChn, Camera, e->room->NPC[7]->Collider, 7.0f);
							}
						}

						for (i = 3; i <= 4; i++) {
							if (e->room->NPC[i]->Sound != 0) {
								if (ChannelPlaying(e->room->NPC[i]->SoundChn) == 0) {
									FreeSound_Strict(e->room->NPC[i]->Sound);
									e->room->NPC[i]->Sound = 0;
								} else {
									e->room->NPC[i]->SoundChn = LoopSound2(e->room->NPC[i]->Sound, e->room->NPC[i]->SoundChn, Camera, e->room->NPC[i]->Collider);
								}
							}
						}

					} else {
						// ambience inside the chamber
						if (IntroSFX(18) != 0) e->SoundCHN2 = LoopSound2(IntroSFX(18), e->SoundCHN2, Camera, e->room->Objects[4], 6.0f);

						// [Block]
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
										IntroSFX(17) = 0;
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
										goto bb_exit1;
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
										e->room->NPC[0]->Sound = 0;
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
											e->room->NPC[0]->Sound = 0;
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

										for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
											if (r->RoomTemplate->Name == "start") {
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

												for (do_ = bbFirst<Doors>(); do_ != nullptr; do_ = bbAfter(do_)) {
													if (do_->room == e->room) {
														RemoveDoor(do_);
													}
												}

												for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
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

												for (sc = bbFirst<SecurityCams>(); sc != nullptr; sc = bbAfter(sc)) {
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

						// [End block]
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
							IntroSFX(i) = 0;
						}
					}
					FreeSound_Strict(IntroSFX(16));
					IntroSFX(16) = 0;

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
				// [End Block]
				break;
			}
			if (e->EventName == "buttghost") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (EntityDistance(Collider, e->room->Objects[0]) < 1.8f) {
						if (bbEq(e->EventState, 0.0f)) {
							GiveAchievement(Achv789);
							e->SoundCHN = PlaySound2(ButtGhostSFX, Camera, e->room->Objects[0]);
							e->EventState = 1.0f;
						} else {
							if (!ChannelPlaying(e->SoundCHN)) {
								RemoveEvent(e);
							}
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "checkpoint") {
				// [Block]
				if (PlayerRoom == e->room) {
					// If e\room\RoomDoors[0]\open <> e\EventState Then
					//	If e\Sound = 0 Then LoadEventSound(e,"SFX\Door\DoorCheckpoint.Ogg")
					//	PlaySound_Strict e\Sound
					// EndIf

					// play a sound clip when the player passes through the gate
					if (bbEq(e->EventState2, 0.0f)) {
						if (EntityZ(Collider) < e->room->z) {
							if (PlayerZone == 1) {
								PlaySound_Strict(LoadTempSound("SFX\\Ambient\\ToZone2.ogg"));
							} else {
								PlaySound_Strict(LoadTempSound("SFX\\Ambient\\ToZone3.ogg"));
							}
							e->EventState2 = 1.0f;
						}
					}

					if (bbEq(e->EventState3, 0.0f)) {
						if (Rand(2) == 1) {
							GiveAchievement(Achv1048);
							e->room->Objects[1] = LoadAnimMesh_Strict("GFX\\npcs\\scp-1048.b3d");
							ScaleEntity(e->room->Objects[1], 0.05f, 0.05f, 0.05f);
							PositionEntity(e->room->Objects[1], EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1));
							SetAnimTime(e->room->Objects[1], 267.0f);
						}

						e->EventState3 = 1.0f;
					} else if (e->room->Objects[1] != 0) {
						if (bbEq(e->EventState3, 1.0f)) {
							PointEntity(e->room->Objects[1], Collider);
							RotateEntity(e->room->Objects[1], -90.0f, EntityYaw(e->room->Objects[1]), 0.0f);
							angle = WrapAngle(DeltaYaw(Collider, e->room->Objects[1]));
							if (angle < 40.0f || angle > 320.0f) e->EventState3 = 2.0f;
						} else if (bbEq(e->EventState3, 2.0f)) {
							PointEntity(e->room->Objects[1], Collider);
							RotateEntity(e->room->Objects[1], -90.0f, EntityYaw(e->room->Objects[1]), 0.0f);
							Animate2(e->room->Objects[1], AnimTime(e->room->Objects[1]), 267, 283, 0.3f, 0);
							if (bbEq(AnimTime(e->room->Objects[1]), 283.0f)) e->EventState3 = 3.0f;
						} else if (bbEq(e->EventState3, 3.0f)) {
							Animate2(e->room->Objects[1], AnimTime(e->room->Objects[1]), 283, 267, -0.2f, 0);
							if (bbEq(AnimTime(e->room->Objects[1]), 267.0f)) e->EventState3 = 4.0f;
						} else if (bbEq(e->EventState3, 4.0f)) {
							angle = WrapAngle(DeltaYaw(Collider, e->room->Objects[1]));
							if (angle > 90.0f && angle < 270.0f) {
								FreeEntity(e->room->Objects[1]);
								e->room->Objects[1] = 0;
								e->EventState3 = 5.0f;
							}
						}
					}
				}

				if (e->room->RoomTemplate->Name == "checkpoint2") {
					for (e2 = bbFirst<Events>(); e2 != nullptr; e2 = bbAfter(e2)) {
						if (e2->EventName == "008") {
							if (bbEq(e2->EventState, 2.0f)) {
								if (e->room->RoomDoors[0]->locked) {
									TurnCheckpointMonitorsOff(1);
									e->room->RoomDoors[0]->locked = 0;
									e->room->RoomDoors[1]->locked = 0;
								}
							} else {
								if (e->room->dist < 12.0f) {
									UpdateCheckpointMonitors(1);
									e->room->RoomDoors[0]->locked = 1;
									e->room->RoomDoors[1]->locked = 1;
								}
							}
						}
					}
				} else {
					for (e2 = bbFirst<Events>(); e2 != nullptr; e2 = bbAfter(e2)) {
						if (e2->EventName == "room2sl") {
							if (bbEq(e2->EventState3, 0.0f)) {
								if (e->room->dist < 12.0f) {
									TurnCheckpointMonitorsOff(0);
									e->room->RoomDoors[0]->locked = 0;
									e->room->RoomDoors[1]->locked = 0;
								}
							} else {
								if (e->room->dist < 12.0f) {
									UpdateCheckpointMonitors(0);
									e->room->RoomDoors[0]->locked = 1;
									e->room->RoomDoors[1]->locked = 1;
								}
							}
						}
					}
				}

				if (bbNe(double(e->room->RoomDoors[0]->open), e->EventState)) {
					if (e->Sound == 0) LoadEventSound(e, "SFX\\Door\\DoorCheckpoint.ogg");
					e->SoundCHN = PlaySound2(e->Sound, Camera, e->room->RoomDoors[0]->obj);
					e->SoundCHN2 = PlaySound2(e->Sound, Camera, e->room->RoomDoors[1]->obj);
				}

				e->EventState = float(e->room->RoomDoors[0]->open);

				if (ChannelPlaying(e->SoundCHN)) {
					UpdateSoundOrigin(e->SoundCHN, Camera, e->room->RoomDoors[0]->obj);
				}
				if (ChannelPlaying(e->SoundCHN2)) {
					UpdateSoundOrigin(e->SoundCHN2, Camera, e->room->RoomDoors[1]->obj);
				}
				// [End Block]
				break;
			}
			if (e->EventName == "coffin" || e->EventName == "coffin106") {
				// [Block]

				if (e->EventState < double(MilliSecs2())) {
					// SCP-079 starts broadcasting 895 camera feed on monitors after leaving the first zone
					if (PlayerZone > 0) {
						if (EntityPitch(e->room->Levers[0], 1) > 0.0f) { // camera feed on
							for (sc = bbFirst<SecurityCams>(); sc != nullptr; sc = bbAfter(sc)) {
								if (sc->CoffinEffect == 0 && sc->room->RoomTemplate->Name != "room106" && sc->room->RoomTemplate->Name != "room205") sc->CoffinEffect = 2;
								if (sc->room == e->room) sc->Screen = 1;
							}
						} else { // camera feed off
							for (sc = bbFirst<SecurityCams>(); sc != nullptr; sc = bbAfter(sc)) {
								if (sc->CoffinEffect != 1) sc->CoffinEffect = 0;
								if (sc->room == e->room) sc->Screen = 0;
							}
						}
					}

					e->EventState = float(MilliSecs2() + 3000);
				}

				if (PlayerRoom == e->room) {
					CoffinDistance = EntityDistance(Collider, e->room->Objects[1]);
					if (CoffinDistance < 1.5f) {
						GiveAchievement(Achv895);
						if (!Contained106 && e->EventName == "coffin106" && bbEq(e->EventState2, 0.0f)) {
							de = CreateDecal(0, EntityX(e->room->Objects[1], 1), -1531.0f * RoomScale, EntityZ(e->room->Objects[1], 1), 90.0f, float(Rand(360)), 0.0f);
							de->Size = 0.05f;
							de->SizeChange = 0.001f;
							EntityAlpha(de->obj, 0.8f);
							UpdateDecals();

							if (Curr106->State > 0.0f) {
								PositionEntity(Curr106->Collider, EntityX(e->room->Objects[1], 1), -10240.0f * RoomScale, EntityZ(e->room->Objects[1], 1));
								Curr106->State = -0.1f;
								ShowEntity(Curr106->obj);
								e->EventState2 = 1.0f;
							}
						}
					} else if (CoffinDistance < 3.0f) {
						if (e->room->NPC[0] == nullptr) {
							e->room->NPC[0] = CreateNPC(NPCtypeGuard, e->room->x, e->room->y, e->room->z);
							RotateEntity(e->room->NPC[0]->Collider, 0.0f, float(e->room->angle + 90), 0.0f);
							e->room->NPC[0]->State = 8.0f;
							// 270, 286, 0.4, False
							SetNPCFrame(e->room->NPC[0], 270.0f);
							e->room->NPC[0]->GravityMult = 0.0f;
							e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\Room\\895Chamber\\GuardIdle" + bbStr(Rand(1, 3)) + ".ogg");
							e->room->NPC[0]->SoundChn = PlaySound2(e->room->NPC[0]->Sound, Camera, e->room->NPC[0]->Collider);
							e->room->NPC[0]->IsDead = 1;
							e->room->NPC[0]->FallingPickDistance = 0.0f;
						}
					} else if (CoffinDistance > 5.0f) {
						if (e->room->NPC[0] != nullptr) {
							if (e->room->NPC[0]->PrevState == 0) {
								if (ChannelPlaying(e->room->NPC[0]->SoundChn)) {
									StopChannel(e->room->NPC[0]->SoundChn);
								}
								FreeSound_Strict(e->room->NPC[0]->Sound);
								e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\Room\\895Chamber\\GuardScream" + bbStr(Rand(1, 3)) + ".ogg");
								e->room->NPC[0]->SoundChn = PlaySound2(e->room->NPC[0]->Sound, Camera, e->room->NPC[0]->Collider, 100.0f);
								e->room->NPC[0]->PrevState = 1;
								e->room->NPC[0]->State2 = 0.0f;
							}
						}
					}

					if (e->room->NPC[0] != nullptr) {
						UpdateSoundOrigin(e->room->NPC[0]->SoundChn, Camera, e->room->NPC[0]->Collider, 100.0f);
						if (e->room->NPC[0]->PrevState == 0) {
							e->room->NPC[0]->GravityMult = 0.0f;
						} else if (e->room->NPC[0]->PrevState == 1) {
							if (e->room->NPC[0]->State2 < 70.0f) {
								e->room->NPC[0]->State2 += FPSfactor;
								e->room->NPC[0]->GravityMult = 0.0f;
							} else {
								e->room->NPC[0]->GravityMult = 1.0f;
							}
							if (EntityY(e->room->NPC[0]->Collider) > -1531.0f * RoomScale + 0.35f) {
								dist = EntityDistance(Collider, e->room->NPC[0]->Collider);
								if (dist < 0.8f) { // get the player out of the way
									fdir = point_direction(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(e->room->NPC[0]->Collider, 1), EntityZ(e->room->NPC[0]->Collider, 1));
									TranslateEntity(Collider, Cos(-fdir + 90.0f) * (dist - 0.8f) * (dist - 0.8f), 0.0f, Sin(-fdir + 90.0f) * (dist - 0.8f) * (dist - 0.8f));
								}

								if (EntityY(e->room->NPC[0]->Collider) > 0.6f) EntityType(e->room->NPC[0]->Collider, 0);
							} else {
								e->EventState += FPSfactor;
								AnimateNPC(e->room->NPC[0], 270.0f, 286.0f, 0.4f, 0);
								if (e->Sound == 0) {
									LoadEventSound(e, "SFX\\General\\BodyFall.ogg");
									e->SoundCHN = PlaySound_Strict(e->Sound);

									de = CreateDecal(3, EntityX(e->room->obj), -1531.0f * RoomScale, EntityZ(e->room->obj), 90.0f, float(Rand(360)), 0.0f);
									de->Size = 0.4f;
									ScaleSprite(de->obj, de->Size, de->Size);
									UpdateDecals();
								}
								if (bbEq(e->room->NPC[0]->Frame, 286.0f)) {
									e->room->NPC[0]->PrevState = 2;
								}
							}
							if (e->room->NPC[0]->SoundChn2 == 0) {
								e->room->NPC[0]->Sound2 = LoadSound_Strict("SFX\\Room\\895Chamber\\GuardRadio.ogg");
								e->room->NPC[0]->SoundChn2 = LoopSound2(e->room->NPC[0]->Sound2, e->room->NPC[0]->SoundChn2, Camera, e->room->NPC[0]->Collider, 5.0f);
							}
						} else if (e->room->NPC[0]->PrevState == 2) {
							if (!ChannelPlaying(e->SoundCHN) && e->Sound != 0) {
								FreeSound_Strict(e->Sound);
								e->Sound = 0;
								e->SoundCHN = 0;
							}
							if (!ChannelPlaying(e->room->NPC[0]->SoundChn) && e->room->NPC[0]->Sound != 0) {
								FreeSound_Strict(e->room->NPC[0]->Sound);
								e->room->NPC[0]->Sound = 0;
								e->room->NPC[0]->SoundChn = 0;
							}
							if (e->room->NPC[0]->Sound2 == 0) {
								e->room->NPC[0]->Sound2 = LoadSound_Strict("SFX\\Room\\895Chamber\\GuardRadio.ogg");
							}
							e->room->NPC[0]->SoundChn2 = LoopSound2(e->room->NPC[0]->Sound2, e->room->NPC[0]->SoundChn2, Camera, e->room->NPC[0]->Collider, 5.0f);
						}
					}

					if (WearingNightVision > 0) {
						int hasBatteryFor895 = 0;
						for (i = 0; i <= MaxItemAmount - 1; i++) {
							if (Inventory(i) != nullptr) {
								if ((WearingNightVision == 1 && Inventory(i)->itemtemplate->tempname == "nvgoggles") || (WearingNightVision == 2 && Inventory(i)->itemtemplate->tempname == "supernv") || (WearingNightVision == 3 && Inventory(i)->itemtemplate->tempname == "finenvgoggles")) {
									if (Inventory(i)->state > 0.0f || WearingNightVision == 3) {
										hasBatteryFor895 = 1;
										break;
									}
								}
							}
						}
						if (int(CoffinDistance < 4.0f) & hasBatteryFor895 & int(!Wearing714)) {
							tempF = point_direction(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(e->room->Objects[1], 1), EntityZ(e->room->Objects[1], 1));
							tempF2 = EntityYaw(Collider);
							tempF3 = angleDist(tempF + 90.0f + Sin(WrapAngle(e->EventState3 / 10.0f)), tempF2);
							TurnEntity(Collider, 0.0f, tempF3 / 4.0f, 0.0f, 1);
							tempF = bbAbs(point_distance(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(e->room->Objects[1], 1), EntityZ(e->room->Objects[1], 1)));
							tempF2 = -60.0f * Min(Max((2.0f - tempF) / 2.0f, 0.0f), 1.0f);
							user_camera_pitch = user_camera_pitch * 0.8f + tempF2 * 0.2f;

							Sanity -= FPSfactor * 1.1f / float(WearingNightVision);
							RestoreSanity = 0;
							BlurTimer = Sin(float(MilliSecs2() / 10)) * bbAbs(Sanity);

							if (VomitTimer < 0.0f) {
								RestoreSanity = 0;
								Sanity = -1010.0f;
							}

							if (Sanity < -1000.0f) {
								if (WearingNightVision > 1) {
									DeathMSG = Chr(34) + "Class D viewed SCP-895 through a pair of digital night vision goggles, presumably enhanced by SCP-914. It might be possible that the subject ";
									DeathMSG = DeathMSG + "was able to resist the memetic effects partially through these goggles. The goggles have been stored for further study." + Chr(34);
								} else {
									DeathMSG = Chr(34) + "Class D viewed SCP-895 through a pair of digital night vision goggles, killing him." + Chr(34);
								}
								EntityTexture(NVOverlay, NVTexture);
								if (VomitTimer < -10.0f) {
									Kill();
								}
							} else if (Sanity < -800.0f) {
								if (Rand(3) == 1) EntityTexture(NVOverlay, NVTexture);
								if (Rand(6) < 5) {
									EntityTexture(NVOverlay, GorePics(Rand(0, 5)));
									for (i = 0; i <= MaxItemAmount - 1; i++) {
										if (Inventory(i) != nullptr) {
											if ((WearingNightVision == 1 && Inventory(i)->itemtemplate->tempname == "nvgoggles") || (WearingNightVision == 2 && Inventory(i)->itemtemplate->tempname == "supernv") || (WearingNightVision == 3 && Inventory(i)->itemtemplate->tempname == "finenvgoggles")) {
												if (bbEq(Inventory(i)->state2, 1.0f)) PlaySound_Strict(HorrorSFX(1));
												Inventory(i)->state2 = 2.0f;
												break;
											}
										}
									}
								}
								BlurTimer = 1000.0f;
								if (bbEq(VomitTimer, 0.0f)) {
									VomitTimer = 1.0f;
								}
							} else if (Sanity < -500.0f) {
								if (Rand(7) == 1) EntityTexture(NVOverlay, NVTexture);
								if (Rand(50) == 1) {
									EntityTexture(NVOverlay, GorePics(Rand(0, 5)));
									for (i = 0; i <= MaxItemAmount - 1; i++) {
										if (Inventory(i) != nullptr) {
											if ((WearingNightVision == 1 && Inventory(i)->itemtemplate->tempname == "nvgoggles") || (WearingNightVision == 2 && Inventory(i)->itemtemplate->tempname == "supernv") || (WearingNightVision == 3 && Inventory(i)->itemtemplate->tempname == "finenvgoggles")) {
												if (bbEq(Inventory(i)->state2, 0.0f)) PlaySound_Strict(HorrorSFX(0));
												Inventory(i)->state2 = 1.0f;
												break;
											}
										}
									}
								}
							} else {
								EntityTexture(NVOverlay, NVTexture);
								for (i = 0; i <= MaxItemAmount - 1; i++) {
									if (Inventory(i) != nullptr) {
										if ((WearingNightVision == 1 && Inventory(i)->itemtemplate->tempname == "nvgoggles") || (WearingNightVision == 2 && Inventory(i)->itemtemplate->tempname == "supernv") || (WearingNightVision == 3 && Inventory(i)->itemtemplate->tempname == "finenvgoggles")) {
											Inventory(i)->state2 = 0.0f;
										}
									}
								}
							}
						}
					}

					if (e->EventState3 > 0.0f) e->EventState3 = Max(e->EventState3 - FPSfactor, 0.0f);
					if (bbEq(e->EventState3, 0.0f)) {
						e->EventState3 = -1.0f;
						EntityTexture(NVOverlay, NVTexture);
						if (WearingNightVision == 1) {
							EntityColor(NVOverlay, 0.0f, 255.0f, 0.0f);
						} else if (WearingNightVision == 2) {
							EntityColor(NVOverlay, 0.0f, 100.0f, 255.0f);
						}
					}

					ShouldPlay = 66;

					if (UpdateLever(e->room->Levers[0])) {
						for (sc = bbFirst<SecurityCams>(); sc != nullptr; sc = bbAfter(sc)) {
							if (sc->CoffinEffect == 0 && sc->room->RoomTemplate->Name != "room106" && sc->room->RoomTemplate->Name != "room205") sc->CoffinEffect = 2;
							if (sc->CoffinEffect == 1) EntityBlend(sc->ScrOverlay, 3);
							if (sc->room == e->room) sc->Screen = 1;
						}
					} else {
						for (sc = bbFirst<SecurityCams>(); sc != nullptr; sc = bbAfter(sc)) {
							if (sc->CoffinEffect != 1) sc->CoffinEffect = 0;
							if (sc->CoffinEffect == 1) EntityBlend(sc->ScrOverlay, 0);
							if (sc->room == e->room) sc->Screen = 0;
						}
					}
				} else {
					CoffinDistance = e->room->dist;
				}
				// [End Block]
				break;
			}
			if (e->EventName == "endroom106") {
				// [Block]
				if (!Contained106) {
					if (bbEq(e->EventState, 0.0f)) {
						if (e->room->dist < 8.0f && e->room->dist > 0.0f) {
							if (Curr106->State < 0.0f) {
								RemoveEvent(e);
							} else {
								e->room->RoomDoors[0]->open = 1;

								e->room->NPC[0] = CreateNPC(NPCtypeD, EntityX(e->room->RoomDoors[0]->obj, 1), 0.5f, EntityZ(e->room->RoomDoors[0]->obj, 1));

								ChangeNPCTextureID(e->room->NPC[0], 4);

								PointEntity(e->room->NPC[0]->Collider, e->room->obj);
								RotateEntity(e->room->NPC[0]->Collider, 0.0f, EntityYaw(e->room->NPC[0]->Collider), 0.0f, 1);
								MoveEntity(e->room->NPC[0]->Collider, 0.0f, 0.0f, 0.5f);

								e->room->RoomDoors[0]->open = 0;
								PlaySound2(LoadTempSound("SFX\\Door\\EndroomDoor.ogg"), Camera, e->room->obj, 15.0f);

								e->EventState = 1.0f;
							}
						}
					} else if (bbEq(e->EventState, 1.0f)) {
						if (PlayerRoom == e->room) {
							// PlaySound_Strict(CloseDoorSFX(1,0))
							// PlaySound_Strict(DecaySFX(0))
							// e\room\RoomDoors[0]\open = False
							e->room->NPC[0]->State = 1.0f;
							e->EventState = 2.0f;

							e->Sound = LoadSound_Strict("SFX\\Character\\Janitor\\106Abduct.ogg");
							PlaySound_Strict(e->Sound);

							if (e->SoundCHN != 0) StopChannel(e->SoundCHN);
						} else if (e->room->dist < 8.0f) {
							if (e->Sound == 0) e->Sound = LoadSound_Strict("SFX\\Character\\Janitor\\Idle.ogg");
							e->SoundCHN = LoopSound2(e->Sound, e->SoundCHN, Camera, e->room->NPC[0]->obj, 15.0f);
						}
					} else if (bbEq(e->EventState, 2.0f)) {
						dist = EntityDistance(e->room->NPC[0]->Collider, e->room->obj);
						if (dist < 1.5f) {
							de = CreateDecal(0, EntityX(e->room->obj), 0.01f, EntityZ(e->room->obj), 90.0f, float(Rand(360)), 0.0f);
							de->Size = 0.05f;
							de->SizeChange = 0.008f;
							de->Timer = 10000.0f;
							UpdateDecals();
							e->EventState = 3.0f;

							// PlaySound_Strict(DecaySFX(1))
						}
					} else {
						dist = Distance(EntityX(e->room->NPC[0]->Collider), EntityZ(e->room->NPC[0]->Collider), EntityX(e->room->obj), EntityZ(e->room->obj));
						PositionEntity(Curr106->obj, EntityX(e->room->obj, 1), 0.0f, EntityZ(e->room->obj, 1));
						// ResetEntity(Curr106\Collider)
						PointEntity(Curr106->obj, e->room->NPC[0]->Collider);
						RotateEntity(Curr106->obj, 0.0f, EntityYaw(Curr106->obj), 0.0f, 1);

						Curr106->Idle = 1.0f;

						if (dist < 0.4f) {
							if (bbEq(e->room->NPC[0]->State, 1.0f)) {
								// PlaySound_Strict(HorrorSFX(10))
								SetNPCFrame(e->room->NPC[0], 41.0f);
							}
							e->EventState += FPSfactor / 2.0f;
							e->room->NPC[0]->State = 6.0f;
							e->room->NPC[0]->CurrSpeed = CurveValue(0.0f, e->room->NPC[0]->CurrSpeed, 25.0f);
							PositionEntity(e->room->NPC[0]->Collider, CurveValue(EntityX(e->room->obj, 1), EntityX(e->room->NPC[0]->Collider), 25.0f), 0.3f - e->EventState / 70.0f, CurveValue(EntityZ(e->room->obj, 1), EntityZ(e->room->NPC[0]->Collider), 25.0f));
							ResetEntity(e->room->NPC[0]->Collider);

							// TurnEntity(e\room\NPC[0]\Collider,0,0,0.5*FPSfactor)
							AnimateNPC(e->room->NPC[0], 41.0f, 58.0f, 0.1f, 0);

							AnimateNPC(Curr106, 206.0f, 112.0f, -1.0f, 0);
						} else {
							AnimateNPC(Curr106, 112.0f, 206.0f, 1.5f, 0);
						}
						CurrSpeed = Min(CurrSpeed - CurrSpeed * (0.15f / EntityDistance(e->room->NPC[0]->Collider, Collider)) * FPSfactor, CurrSpeed);
						if (e->EventState > 100.0f) {
							// PlaySound2(OldManSFX(Rand(1,2)), Camera, e\room\NPC[0]\Collider)

							PositionEntity(Curr106->obj, EntityX(Curr106->Collider), -100.0f, EntityZ(Curr106->Collider), 1);
							PositionEntity(Curr106->Collider, EntityX(Curr106->Collider), -100.0f, EntityZ(Curr106->Collider), 1);

							Curr106->Idle = 0.0f;
							if (EntityDistance(Collider, e->room->obj) < 2.5f) Curr106->State = -0.1f;

							RemoveNPC(e->room->NPC[0]);

							RemoveEvent(e);
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "gateaentrance") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (RemoteDoorOn == 0) {
						e->room->RoomDoors[1]->locked = 1;
					} else if (RemoteDoorOn & int(bbEq(e->EventState3, 0.0f))) {
						e->room->RoomDoors[1]->locked = 0;
						if (e->room->RoomDoors[1]->open) {
							if ((e->room->RoomDoors[1]->openstate > 50.0f) | (EntityDistance(Collider, e->room->RoomDoors[1]->frameobj) < 0.5f)) {
								e->room->RoomDoors[1]->openstate = Min(e->room->RoomDoors[1]->openstate, 50.0f);
								e->room->RoomDoors[1]->open = 0;
								PlaySound2(LoadTempSound("SFX\\Door\\DoorError.ogg"), Camera, e->room->RoomDoors[1]->frameobj);
							}
						}
					} else {
						e->room->RoomDoors[1]->locked = 0;
						bbRef<Rooms> gatea = nullptr;
						for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
							if (r->RoomTemplate->Name == "gatea") {
								gatea = r;
								break;
							}
						}

						if (Curr096 != nullptr) {
							if (bbEq(Curr096->State, 0.0f) || bbEq(Curr096->State, 5.0f)) {
								e->EventState = UpdateElevators(e->EventState, e->room->RoomDoors[0], gatea->RoomDoors[1], e->room->Objects[0], e->room->Objects[1], e);
							} else {
								e->EventState = Update096ElevatorEvent(e, e->EventState, e->room->RoomDoors[0], e->room->Objects[0]);
							}
						} else {
							e->EventState = UpdateElevators(e->EventState, e->room->RoomDoors[0], gatea->RoomDoors[1], e->room->Objects[0], e->room->Objects[1], e);
						}
						if (Contained106 == 0) {
							if (e->EventState < -1.5f && e->EventState + FPSfactor >= -1.5f) {
								PlaySound_Strict(OldManSFX(3));
							}
						}

						if (EntityDistance(Collider, e->room->Objects[1]) < 4.0f) {
							gatea->RoomDoors[1]->locked = 1;
							PlayerRoom = gatea;
							RemoveEvent(e);
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "lockroom173") {
				// [Block]
				if (e->room->dist < 6.0f && e->room->dist > 0.0f) {
					if (Curr173->Idle > 1.0f) {
						RemoveEvent(e);
					} else {
						if (!EntityInView(Curr173->Collider, Camera) | (EntityDistance(Curr173->Collider, Collider) > 15.0f)) {
							PositionEntity(Curr173->Collider, e->room->x + Cos(float(225 - 90 + e->room->angle)) * 2.0f, 0.6f, e->room->z + Sin(float(225 - 90 + e->room->angle)) * 2.0f);
							ResetEntity(Curr173->Collider);
							RemoveEvent(e);
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "lockroom096") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (Curr096 == nullptr) {
						Curr096 = CreateNPC(NPCtype096, EntityX(e->room->obj, 1), 0.3f, EntityZ(e->room->obj, 1));
						RotateEntity(Curr096->Collider, 0.0f, float(e->room->angle + 45), 0.0f, 1);
					}
					RemoveEvent(e);
				}
				// [End Block]
				break;
			}
			if (e->EventName == "pj") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (bbEq(e->EventState, 0.0f)) {
						if (EntityDistance(Collider, e->room->obj) < 2.5f) {
							PlaySound_Strict(RustleSFX(Rand(0, 2)));
							CreateNPC(NPCtype372, 0.0f, 0.0f, 0.0f);
							e->EventState = 1.0f;
							RemoveEvent(e);
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "pocketdimension") {
				// [Block]

				// eventstate: a timer for scaling the tunnels in the starting room
				// eventstate2:
				// 0 if the player is in the starting room
				// 1 if in the room with the throne, moving pillars, plane etc
				// 12-15 if player is in the room with the tall pillars
				// (goes down from 15 to 12 And 106 teleports from pillar to another, pillars being room\objects[12 to 15])
				// eventstate3:
				// 1 when appearing in the tunnel that looks like the tunnels in hcz
				// 2 after opening the door in the tunnel
				// otherwise 0

				if (PlayerRoom == e->room) {
					ShowEntity(e->room->obj);

					PlayerFallingPickDistance = 0.0f;

					Injuries += FPSfactor * 5e-05f;
					PrevSecondaryLightOn = SecondaryLightOn;
					SecondaryLightOn = 1.0f;

					if ((EntityY(Collider) < 2000.0f * RoomScale) | (EntityY(Collider) > 2608.0f * RoomScale)) CurrStepSFX = 1;

					if (e->Sound == 0) LoadEventSound(e, "SFX\\Room\\PocketDimension\\Rumble.ogg");
					if (e->Sound2 == 0) e->Sound2 = LoadEventSound(e, "SFX\\Room\\PocketDimension\\PrisonVoices.ogg", 1);

					if (bbEq(e->EventState, 0.0f)) {
						CameraFogColor(Camera, 0.0f, 0.0f, 0.0f);
						CameraClsColor(Camera, 0.0f, 0.0f, 0.0f);
						e->EventState = 0.1f;
					}

					if ((EntityY(Collider) < 2000.0f * RoomScale || bbEq(e->EventState3, 0.0f)) | (EntityY(Collider) > 2608.0f * RoomScale)) {
						ShouldPlay = 3;
					} else {
						ShouldPlay = 0;
					}

					ScaleEntity(e->room->obj, RoomScale, RoomScale * (1.0f + Sin(e->EventState / 14.0f) * 0.2f), RoomScale);
					for (i = 0; i <= 7; i++) {
						ScaleEntity(e->room->Objects[i], RoomScale * (1.0f + bbAbs(Sin(e->EventState / 21.0f + float(i) * 45.0f) * 0.1f)), RoomScale * (1.0f + Sin(e->EventState / 14.0f + float(i) * 20.0f) * 0.1f), RoomScale, 1);
					}
					ScaleEntity(e->room->Objects[9], RoomScale * (1.5f + bbAbs(Sin(e->EventState / 21.0f + float(i) * 45.0f) * 0.1f)), RoomScale * (1.0f + Sin(e->EventState / 14.0f + float(i) * 20.0f) * 0.1f), RoomScale, 1);

					e->EventState += FPSfactor;

					if (bbEq(e->EventState2, 0.0f)) {
						e->room->RoomDoors[0]->open = 0;
						e->room->RoomDoors[1]->open = 0;

						if (Curr106->State > 0.0f) { // 106 circles around the starting room
							angle = std::fmod(e->EventState / 10.0f, 360.0f);
							PositionEntity(Curr106->Collider, EntityX(e->room->obj), 0.2f + 0.35f + Sin(e->EventState / 14.0f + float(i) * 20.0f) * 0.4f, EntityX(e->room->obj));
							RotateEntity(Curr106->Collider, 0.0f, angle, 0.0f);
							MoveEntity(Curr106->Collider, 0.0f, 0.0f, 6.0f - Sin(e->EventState / 10.0f));
							AnimateNPC(Curr106, 55.0f, 104.0f, 0.5f);
							RotateEntity(Curr106->Collider, 0.0f, angle + 90.0f, 0.0f);
							Curr106->Idle = 1.0f;
							ShowEntity(Curr106->obj);
							ShowEntity(Curr106->Collider);
							ResetEntity(Curr106->Collider);
							Curr106->GravityMult = 0.0f;
							Curr106->DropSpeed = 0.0f;
							PositionEntity(Curr106->obj, EntityX(Curr106->Collider), EntityY(Curr106->Collider) - 0.15f, EntityZ(Curr106->Collider));
							RotateEntity(Curr106->obj, 0.0f, EntityYaw(Curr106->Collider), 0.0f);

							if (e->EventState > 4550.0f) {
								if (Rand(800) == 1) {
									PlaySound_Strict(HorrorSFX(8));
									Curr106->State = -0.1f;
									Curr106->Idle = 0.0f;
									e->EventState = 601.0f;
								}
							}
						}
					}

					if (EntityDistance(Collider, Curr106->Collider) < 0.3f) { // 106 attacks if close enough to player
						Curr106->Idle = 0.0f;
						Curr106->State = -10.0f;
					}

					if (bbEq(e->EventState2, 1.0f)) { // in the second room

						PositionEntity(e->room->Objects[9], EntityX(e->room->Objects[8], 1) + 3384.0f * RoomScale, 0.0f, EntityZ(e->room->Objects[8], 1));

						TranslateEntity(e->room->Objects[9], Cos(e->EventState * 0.8f) * 5.0f, 0.0f, Sin(e->EventState * 1.6f) * 4.0f, 1);
						RotateEntity(e->room->Objects[9], 0.0f, e->EventState * 2.0f, 0.0f);

						PositionEntity(e->room->Objects[10], EntityX(e->room->Objects[8], 1), 0.0f, EntityZ(e->room->Objects[8], 1) + 3384.0f * RoomScale);

						TranslateEntity(e->room->Objects[10], Sin(e->EventState * 1.6f) * 4.0f, 0.0f, Cos(e->EventState * 0.8f) * 5.0f, 1);
						RotateEntity(e->room->Objects[10], 0.0f, e->EventState * 2.0f, 0.0f);

						if (bbEq(e->EventState3, 1.0f) || bbEq(e->EventState3, 2.0f)) { // the "trick room"
							if (bbEq(e->EventState3, 1.0f) && (e->room->RoomDoors[0]->openstate > 150.0f || e->room->RoomDoors[1]->openstate > 150.0f)) {
								PlaySound_Strict(LoadTempSound("SFX\\Horror\\Horror16.ogg"));
								BlurTimer = 800.0f;
								e->EventState3 = 2.0f;
							}

							if (EntityY(Collider) < 5.0f) e->EventState3 = 0.0f;
						} else {
							// the trenches
							if (EntityY(Collider) > 6.0f) {
								ShouldPlay = 15;

								CameraFogColor(Camera, 38.0f, 55.0f, 47.0f);
								CameraClsColor(Camera, 38.0f, 55.0f, 47.0f);

								if (EntityX(e->room->Objects[20], 1) < EntityX(e->room->Objects[8], 1) - 4000.0f * RoomScale) {
									e->SoundCHN2 = PlaySound_Strict(e->Sound2);

									PositionEntity(e->room->Objects[20], EntityX(Collider, 1) + 4000.0f * RoomScale, 12.0f, EntityZ(Collider, 1));
								}

								MoveEntity(Collider, 0.0f, Min(12.0f - EntityY(Collider), 0.0f) * FPSfactor, 0.0f);

								x = -FPSfactor * RoomScale * 4.0f;
								y = 17.0f - bbAbs(EntityX(Collider) - EntityX(e->room->Objects[20])) * 0.5f - EntityY(e->room->Objects[20]);
								z = EntityZ(Collider, 1) - EntityZ(e->room->Objects[20]);
								TranslateEntity(e->room->Objects[20], x, y, z, 1);
								RotateEntity(e->room->Objects[20], -90.0f - (EntityX(Collider) - EntityX(e->room->Objects[20])) * 1.5f, -90.0f, 0.0f, 1);

								// check if the plane can see the player
								int safe = 0;
								for (i = 0; i <= 2; i++) {
									switch (i) {
										case 0: {
											x = -1452.0f * RoomScale;
											z = -37.0f * RoomScale;
											break;
										}
										case 1: {
											x = -121.0f * RoomScale;
											z = 188.0f * RoomScale;
											break;
										}
										case 2: {
											x = 1223.0f * RoomScale;
											z = -196.0f * RoomScale;
											break;
										}
									}

									x += EntityX(e->room->Objects[8], 1);
									z += EntityZ(e->room->Objects[8], 1);

									if (Distance(EntityX(Collider), EntityZ(Collider), x, z) < 200.0f * RoomScale) {
										safe = 1;
										break;
									}
								}

								dist = EntityDistance(Collider, e->room->Objects[20]);

								if (int(e->SoundCHN2 != 0) & ChannelPlaying(e->SoundCHN2)) {
									e->SoundCHN2 = LoopSound2(e->Sound2, e->SoundCHN2, Camera, Camera, 10.0f, 0.3f + float(!safe) * 0.6f);
								}

								if (safe) {
									EntityTexture(e->room->Objects[20], e->room->Objects[18]);
								} else if (dist < 8.0f) {
									e->SoundCHN = LoopSound2(e->Sound, e->SoundCHN, Camera, e->room->Objects[20], 8.0f);
									EntityTexture(e->room->Objects[20], e->room->Objects[19]);
									Injuries += (8.0f - dist) * FPSfactor * 0.0003f;

									if (dist < 7.0f) {
										pvt = CreatePivot();
										PositionEntity(pvt, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
										PointEntity(pvt, e->room->Objects[20]);
										TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
										user_camera_pitch = CurveAngle(EntityPitch(pvt), user_camera_pitch + 90.0f, 10.0f);
										user_camera_pitch -= 90.0f;
										RotateEntity(Collider, EntityPitch(Collider), CurveAngle(EntityYaw(pvt), EntityYaw(Collider), 10.0f), 0.0f);
										FreeEntity(pvt);
									}
								}

								CameraShake = Max(4.0f + float(!safe) * 4.0f - dist, 0.0f);

								// check if player is at the sinkhole (the exit from the trench room)
								if (EntityY(Collider) < 8.5f) {
									LoadEventSound(e, "SFX\\Room\\PocketDimension\\Rumble.ogg");
									LoadEventSound(e, "SFX\\Room\\PocketDimension\\PrisonVoices.ogg", 1);

									// move to the "exit room"
									BlurTimer = 1500.0f;
									e->EventState2 = 1.0f;
									BlinkTimer = -10.0f;

									PositionEntity(Collider, EntityX(e->room->Objects[8], 1) - 400.0f * RoomScale, -304.0f * RoomScale, EntityZ(e->room->Objects[8], 1));
									ResetEntity(Collider);

									CameraFogColor(Camera, 0.0f, 0.0f, 0.0f);
									CameraClsColor(Camera, 0.0f, 0.0f, 0.0f);
								}

							} else {
								e->EventState3 = 0.0f;

								for (i = 9; i <= 10; i++) {
									dist = Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->Objects[i], 1), EntityZ(e->room->Objects[i], 1));
									if (dist < 6.0f) {
										if (dist < 100.0f * RoomScale) {
											pvt = CreatePivot();
											PositionEntity(pvt, EntityX(e->room->Objects[i], 1), EntityY(Collider), EntityZ(e->room->Objects[i], 1));

											PointEntity(pvt, Collider);
											RotateEntity(pvt, 0.0f, float(bbInt(EntityYaw(pvt) / 90.0f) * 90), 0.0f, 1);
											MoveEntity(pvt, 0.0f, 0.0f, 100.0f * RoomScale);
											PositionEntity(Collider, EntityX(pvt), EntityY(Collider), EntityZ(pvt));

											FreeEntity(pvt);

											if (bbEq(KillTimer, 0.0f)) {
												DeathMSG = "In addition to the decomposed appearance typical of SCP-106's victims, the body exhibits injuries that have not been observed before: ";
												DeathMSG += "massive skull fracture, three broken ribs, fractured shoulder and multiple heavy lacerations.";

												PlaySound_Strict(LoadTempSound("SFX\\Room\\PocketDimension\\Impact.ogg"));
												KillTimer = -1.0f;
											}
										}
										if (bbFloat(e->EventStr) < 1000.0f) {
											e->SoundCHN = LoopSound2(e->Sound, e->SoundCHN, Camera, e->room->Objects[i], 6.0f);
										}
									}
								}

								pvt = CreatePivot();
								PositionEntity(pvt, EntityX(e->room->Objects[8], 1) - 1536.0f * RoomScale, 500.0f * RoomScale, EntityZ(e->room->Objects[8], 1) + 608.0f * RoomScale);
								if (EntityDistance(pvt, Collider) < 5.0f) {
									e->SoundCHN2 = LoopSound2(e->Sound2, e->SoundCHN2, Camera, pvt, 3.0f);
								}
								FreeEntity(pvt);

								// 106's eyes
								ShowEntity(e->room->Objects[17]);
								PositionEntity(e->room->Objects[17], EntityX(e->room->Objects[8], 1), 1376.0f * RoomScale, EntityZ(e->room->Objects[8], 1) - 2848.0f * RoomScale);
								PointEntity(e->room->Objects[17], Collider);
								TurnEntity(e->room->Objects[17], 0.0f, 180.0f, 0.0f);

								temp = bbInt(EntityDistance(Collider, e->room->Objects[17]));
								if (double(temp) < 2000.0f * RoomScale) {
									Injuries += FPSfactor / 4000.0f;
									e->EventStr = bbStr(bbFloat(e->EventStr) + FPSfactor / 1000.0f);

									// If Injuries > 1.0 Then
									if (bbFloat(e->EventStr) > 1.0f && bbFloat(e->EventStr) < 1000.0f) {
										PlaySound_Strict(LoadTempSound("SFX\\Room\\PocketDimension\\Kneel.ogg"));
										LoadEventSound(e, "SFX\\Room\\PocketDimension\\Screech.ogg");
										e->EventStr = "1000.0";
										DebugLog("Loaded screech sound");
									}

									Sanity = Max(Sanity - FPSfactor / float(temp) / 8.0f, -1000.0f);

									// e\SoundCHN = LoopSound2(OldManSFX(4), e\SoundCHN, Camera, e\room\Objects[17], 5.0, 0.6)

									CurrCameraZoom = Max(CurrCameraZoom, (Sin(float(MilliSecs2()) / 20.0f) + 1.0f) * 15.0f * Max((6.0f - float(temp)) / 6.0f, 0.0f));

									pvt = CreatePivot();
									PositionEntity(pvt, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
									PointEntity(pvt, e->room->Objects[17]);
									TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
									user_camera_pitch = CurveAngle(EntityPitch(pvt), user_camera_pitch + 90.0f, Min(Max(15000.0f / -Sanity, 15.0f), 500.0f));
									user_camera_pitch -= 90.0f;
									RotateEntity(Collider, EntityPitch(Collider), CurveAngle(EntityYaw(pvt), EntityYaw(Collider), Min(Max(15000.0f / -Sanity, 15.0f), 500.0f)), 0.0f);
									FreeEntity(pvt);

									// teleport the player to the trenches
									if (Crouch) {
										BlinkTimer = -10.0f;
										PositionEntity(Collider, EntityX(e->room->Objects[8], 1) - 1344.0f * RoomScale, 2944.0f * RoomScale, EntityZ(e->room->Objects[8], 1) - 1184.0f * RoomScale);
										ResetEntity(Collider);
										Crouch = 0;

										LoadEventSound(e, "SFX\\Room\\PocketDimension\\Explosion.ogg");
										LoadEventSound(e, "SFX\\Room\\PocketDimension\\TrenchPlane.ogg", 1);
										PositionEntity(e->room->Objects[20], EntityX(e->room->Objects[8], 1) - 1000.0f, 0.0f, 0.0f, 1);

										e->EventStr = "0.0";
									}
								} else if (EntityY(Collider) < -180.0f * RoomScale) { // the "exit room"
									temp = bbInt(Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->Objects[8], 1) + 1024.0f * RoomScale, EntityZ(e->room->Objects[8], 1)));
									if (double(temp) < 640.0f * RoomScale) {
										BlurTimer = (640.0f * RoomScale - float(temp)) * 3000.0f;

										e->SoundCHN2 = LoopSound2(DecaySFX(Rand(1, 3)), e->SoundCHN2, Camera, Collider, 2.0f, (640.0f * RoomScale - float(temp)) * bbAbs(CurrSpeed) * 100.0f);
										CurrSpeed = CurveValue(0.0f, CurrSpeed, float(temp * 10));

										if (double(temp) < 130.0f * RoomScale) {
											for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
												if (r->RoomTemplate->Name == "room2shaft") {
													GiveAchievement(AchvPD);
													e->EventState = 0.0f;
													e->EventState2 = 0.0f;

													SecondaryLightOn = PrevSecondaryLightOn;
													PrevSecondaryLightOn = 0.0f;

													BlinkTimer = -10.0f;
													LightBlink = 5.0f;

													BlurTimer = 1500.0f;

													PlayerRoom = r;

													PlaySound_Strict(LoadTempSound("SFX\\Room\\PocketDimension\\Exit.ogg"));

													TeleportEntity(Collider, EntityX(r->Objects[0], 1), 0.4f, EntityZ(r->Objects[0], 1), 0.3f, 1);

													UpdateRooms();
													UpdateDoors();
													Curr106->State = 10000.0f;
													Curr106->Idle = 0.0f;

													de = CreateDecal(0, EntityX(r->Objects[0], 1), EntityY(r->Objects[0], 1), EntityZ(r->Objects[0], 1), 270.0f, float(Rand(360)), 0.0f);
													TeleportEntity(de->obj, EntityX(r->Objects[0], 1), EntityY(r->Objects[0], 1) + 0.6f, EntityZ(r->Objects[0], 1), 0.0f, 1, 4.0f, 1);

													for (e2 = bbFirst<Events>(); e2 != nullptr; e2 = bbAfter(e2)) {
														if (e2->EventName == "room2sl") {
															e2->EventState3 = 0.0f;
															UpdateLever(e2->room->Levers[0]);
															RotateEntity(e2->room->Levers[0], 0.0f, EntityYaw(e2->room->Levers[0]), 0.0f);
															TurnCheckpointMonitorsOff(0);
															break;
														}
													}
													break;
													return;
												}
											}
										}
									}
								}
							}
						}

						if (EntityY(Collider) < -1600.0f * RoomScale) {
							if (EntityDistance(Collider, e->room->Objects[8]) > 4750.0f * RoomScale) {
								CameraFogColor(Camera, 0.0f, 0.0f, 0.0f);
								CameraClsColor(Camera, 0.0f, 0.0f, 0.0f);

								DropSpeed = 0.0f;
								BlurTimer = 500.0f;
								BlurTimer = 1500.0f;
								PositionEntity(Collider, EntityX(e->room->obj, 1), 0.4f, EntityX(e->room->obj, 1));
								for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
									if (r->RoomTemplate->Name == "room106") {
										e->EventState = 0.0f;
										e->EventState2 = 0.0f;

										TeleportEntity(Collider, EntityX(r->Objects[10], 1), 0.4f, EntityZ(r->Objects[10], 1), 0.3f, 1);

										GiveAchievement(AchvPD);
										SecondaryLightOn = PrevSecondaryLightOn;
										PrevSecondaryLightOn = 0.0f;

										Curr106->State = 10000.0f;
										Curr106->Idle = 0.0f;

										for (e2 = bbFirst<Events>(); e2 != nullptr; e2 = bbAfter(e2)) {
											if (e2->EventName == "room2sl") {
												e2->EventState3 = 0.0f;
												UpdateLever(e2->room->Levers[0]);
												RotateEntity(e2->room->Levers[0], 0.0f, EntityYaw(e2->room->Levers[0]), 0.0f);
												TurnCheckpointMonitorsOff(0);
												break;
											}
										}
										break;
										return;
									}
								}
								ResetEntity(Collider);

								e->EventState2 = 0.0f;
								UpdateDoorsTimer = 0.0f;
								UpdateDoors();
								UpdateRooms();
							} else { // the player is not at the exit, must've fallen down

								if (KillTimer >= 0.0f) {
									PlaySound_Strict(HorrorSFX(8));
									DeathMSG = "In addition to the decomposed appearance typical of the victims of SCP-106, the subject seems to have suffered multiple heavy fractures to both of his legs.";
								}
								KillTimer = Min(-1.0f, KillTimer);
								BlurTimer = 3000.0f;
							}
						}

						UpdateDoorsTimer = 0.0f;
						UpdateDoors();
						UpdateRooms();

					} else if (bbEq(e->EventState2, 0.0f)) {
						dist = EntityDistance(Collider, e->room->obj);

						if (dist > 1700.0f * RoomScale) {
							BlinkTimer = -10.0f;

							switch (Rand(25)) {
								case 1:
								case 2:
								case 3:
								case 4: {
									PlaySound_Strict(OldManSFX(3));

									pvt = CreatePivot();
									PositionEntity(pvt, EntityX(Collider), EntityY(Collider), EntityZ(Collider));

									PointEntity(pvt, e->room->obj);
									MoveEntity(pvt, 0.0f, 0.0f, dist * 1.9f);
									PositionEntity(Collider, EntityX(pvt), EntityY(Collider), EntityZ(pvt));
									ResetEntity(Collider);

									MoveEntity(pvt, 0.0f, 0.0f, 0.8f);
									PositionEntity(e->room->Objects[10], EntityX(pvt), 0.0f, EntityZ(pvt));
									RotateEntity(e->room->Objects[10], 0.0f, EntityYaw(pvt), 0.0f, 1);

									FreeEntity(pvt);
									break;
								}
								case 5:
								case 6:
								case 7:
								case 8:
								case 9:
								case 10: {
									e->EventState2 = 1.0f;
									BlinkTimer = -10.0f;
									PlaySound_Strict(OldManSFX(3));

									PositionEntity(Collider, EntityX(e->room->Objects[8], 1), 0.5f, EntityZ(e->room->Objects[8], 1));
									ResetEntity(Collider);
									break;
								}
								case 11:
								case 12: { // middle of the large starting room
									BlurTimer = 500.0f;
									PositionEntity(Collider, EntityX(e->room->obj), 0.5f, EntityZ(e->room->obj));
									break;
								}
								case 13:
								case 14:
								case 15: { // "exit room"
									BlurTimer = 1500.0f;
									e->EventState2 = 1.0f;
									BlinkTimer = -10.0f;

									PositionEntity(Collider, EntityX(e->room->Objects[8], 1) - 400.0f * RoomScale, -304.0f * RoomScale, EntityZ(e->room->Objects[8], 1));
									ResetEntity(Collider);
									break;
								}
								case 16:
								case 17:
								case 18:
								case 19: {
									BlurTimer = 1500.0f;
									for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
										if (r->RoomTemplate->Name == "tunnel") {
											GiveAchievement(AchvPD);
											e->EventState = 0.0f;
											e->EventState2 = 0.0f;

											SecondaryLightOn = PrevSecondaryLightOn;
											PrevSecondaryLightOn = 0.0f;
											TeleportEntity(Collider, EntityX(r->obj, 1), 0.4f, EntityZ(r->obj, 1), 0.3f, 1);
											Curr106->State = 250.0f;
											Curr106->Idle = 0.0f;

											for (e2 = bbFirst<Events>(); e2 != nullptr; e2 = bbAfter(e2)) {
												if (e2->EventName == "room2sl") {
													e2->EventState3 = 0.0f;
													UpdateLever(e2->room->Levers[0]);
													RotateEntity(e2->room->Levers[0], 0.0f, EntityYaw(e2->room->Levers[0]), 0.0f);
													TurnCheckpointMonitorsOff(0);
													break;
												}
											}
											break;
											return;
										}
									}
									break;
								}
								case 20:
								case 21:
								case 22: { // the tower room
									BlinkTimer = -10.0f;
									PositionEntity(Collider, EntityX(e->room->Objects[12], 1), 0.6f, EntityZ(e->room->Objects[12], 1));
									ResetEntity(Collider);
									e->EventState2 = 15.0f;
									break;
								}
								case 23:
								case 24:
								case 25: {
									BlurTimer = 1500.0f;
									e->EventState2 = 1.0f;
									e->EventState3 = 1.0f;
									BlinkTimer = -10.0f;

									PlaySound_Strict(OldManSFX(3));

									PositionEntity(Collider, EntityX(e->room->Objects[8], 1), 2288.0f * RoomScale, EntityZ(e->room->Objects[8], 1));
									ResetEntity(Collider);
									break;
								}
							}

							UpdateDoorsTimer = 0.0f;
							UpdateDoors();
							UpdateRooms();
						}
					} else { // pillar room
						CameraFogColor(Camera, 38.0f * 0.5f, 55.0f * 0.5f, 47.0f * 0.5f);
						CameraClsColor(Camera, 38.0f * 0.5f, 55.0f * 0.5f, 47.0f * 0.5f);

						if (ParticleAmount > 0) {
							if (Rand(800) == 1) {
								angle = EntityYaw(Camera, 1) + Rnd(150.0f, 210.0f);
								p = CreateParticle(EntityX(Collider) + Cos(angle) * 7.5f, 0.0f, EntityZ(Collider) + Sin(angle) * 7.5f, 3, 4.0f, 0.0f, 2500);
								EntityBlend(p->obj, 2);
								// EntityFX(p\obj, 1)
								p->speed = 0.01f;
								p->SizeChange = 0.0f;
								PointEntity(p->pvt, Camera);
								TurnEntity(p->pvt, 0.0f, 145.0f, 0.0f, 1);
								TurnEntity(p->pvt, float(Rand(10, 20)), 0.0f, 0.0f, 1);
							}
						}

						if (e->EventState2 > 12.0f) {
							Curr106->Idle = 1.0f;
							PositionEntity(Curr106->Collider, EntityX(e->room->Objects[bbInt(e->EventState2)], 1), 0.27f, EntityZ(e->room->Objects[bbInt(e->EventState2)], 1));

							PointEntity(Curr106->Collider, Camera);
							TurnEntity(Curr106->Collider, 0.0f, Sin(float(MilliSecs2() / 20)) * 6.0f, 0.0f, 1);
							MoveEntity(Curr106->Collider, 0.0f, 0.0f, Sin(float(MilliSecs2() / 15)) * 0.06f);

							ShowEntity(Curr106->obj);
							ShowEntity(Curr106->Collider);
							ResetEntity(Curr106->Collider);
							Curr106->GravityMult = 0.0f;
							Curr106->DropSpeed = 0.0f;
							PositionEntity(Curr106->obj, EntityX(Curr106->Collider), EntityY(Curr106->Collider) - 0.15f, EntityZ(Curr106->Collider));
							RotateEntity(Curr106->obj, 0.0f, EntityYaw(Curr106->Collider), 0.0f);

							if (Rand(750) == 1 && e->EventState2 > 12.0f) {
								BlinkTimer = -10.0f;
								e->EventState2 -= 1.0f;
								PlaySound_Strict(HorrorSFX(8));
							}

							if (bbEq(e->EventState2, 12.0f)) {
								CameraShake = 1.0f;
								PositionEntity(Curr106->Collider, EntityX(e->room->Objects[bbInt(e->EventState2)], 1), -1.0f, EntityZ(e->room->Objects[bbInt(e->EventState2)], 1));
								Curr106->State = -10.0f;
								ResetEntity(Curr106->Collider);
							}

						} else {
							Curr106->State = -10.0f;
							Curr106->Idle = 0.0f;
						}

						if (EntityY(Collider) < -1600.0f * RoomScale) {
							// player is at the exit
							if (Distance(EntityX(e->room->Objects[16], 1), EntityZ(e->room->Objects[16], 1), EntityX(Collider), EntityZ(Collider)) < 144.0f * RoomScale) {
								CameraFogColor(Camera, 0.0f, 0.0f, 0.0f);
								CameraClsColor(Camera, 0.0f, 0.0f, 0.0f);

								DropSpeed = 0.0f;
								BlurTimer = 500.0f;
								PositionEntity(Collider, EntityX(e->room->obj), 0.5f, EntityZ(e->room->obj));
								ResetEntity(Collider);
								e->EventState2 = 0.0f;
								UpdateDoorsTimer = 0.0f;
								UpdateDoors();
								UpdateRooms();
							} else { // somewhere else -> must've fallen down
								if (KillTimer >= 0.0f) PlaySound_Strict(HorrorSFX(8));
								KillTimer = Min(-1.0f, KillTimer);
								BlurTimer = 3000.0f;
							}
						}
					}

				} else {
					HideEntity(e->room->obj);
					// CameraClsColor Camera, 0,0,0
					e->EventState = 0.0f;
					e->EventState2 = 0.0f;
					e->EventState3 = 0.0f;
					e->EventStr = "0.0";
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2cafeteria") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (!Using294) {
						if (EntityDistance(e->room->Objects[0], Collider) < 1.5f) {
							GiveAchievement(Achv294);
							if (EntityInView(e->room->Objects[0], Camera)) {
								DrawHandIcon = 1;
								if (MouseHit1) {
									temp = 1;
									for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
										if (it->Picked == 0) {
											if (bbEq(EntityX(it->collider) - EntityX(e->room->Objects[1], 1), 0.0f)) {
												if (bbEq(EntityZ(it->collider) - EntityZ(e->room->Objects[1], 1), 0.0f)) {
													temp = 0;
													break;
												}
											}
										}
									}
									int inserted = 0;
									if (e->EventState2 < 2.0f) {
										if (SelectedItem != nullptr) {
											if (SelectedItem->itemtemplate->tempname == "25ct" || SelectedItem->itemtemplate->tempname == "coin") {
												RemoveItem(SelectedItem);
												SelectedItem = nullptr;
												e->EventState2 += 1.0f;
												PlaySound_Strict(LoadTempSound("SFX\\SCP\\294\\coin_drop.ogg"));
												inserted = 1;
											}
										}
									}
									if (bbEq(e->EventState2, 2.0f)) {
										Using294 = temp;
										if (Using294) MouseHit1 = 0;
									} else if (bbEq(e->EventState2, 1.0f) && !inserted) {
										Using294 = 0;
										Msg = "You need to insert another Quarter in order to use this machine.";
										MsgTimer = 350.0f;
									} else if (!inserted) {
										Using294 = 0;
										Msg = "You need to insert two Quarters in order to use this machine.";
										MsgTimer = 350.0f;
									}
								}
							}
						}
					}
				}

				if (bbEq(e->EventState, 0.0f)) {
					CreateNPC(NPCtype066, EntityX(e->room->obj), 0.5f, EntityZ(e->room->obj));
					e->EventState = 1.0f;
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2ccont") {
				// [Block]
				if (PlayerRoom == e->room) {
					EntityPick(Camera, 1.5f);

					if (PickedEntity() == e->room->Objects[3]) {
						if (bbEq(e->EventState, 0.0f)) {
							e->EventState = Max(e->EventState, 1.0f);
							PlaySound_Strict(HorrorSFX(7));
							PlaySound_Strict(LeverSFX);
						}
					}

					// Primary Lighting
					UpdateLever(e->room->Objects[1]);

					// Secondary Lighting
					int prevstate2 = bbInt(e->EventState2);
					e->EventState2 = float(UpdateLever(e->room->Objects[3]));
					if (bbNe(double(prevstate2), e->EventState2) && e->EventState > 0.0f) PlaySound2(LightSFX, Camera, e->room->Objects[3]);
					if (bbInt(e->EventState2)) {
						SecondaryLightOn = CurveValue(1.0f, SecondaryLightOn, 10.0f);
					} else {
						SecondaryLightOn = CurveValue(0.0f, SecondaryLightOn, 10.0f);
					}

					// Remote Door Control
					RemoteDoorOn = UpdateLever(e->room->Objects[5]);

					if (e->EventState > 0.0f && e->EventState < 200.0f) {
						e->EventState += FPSfactor;
						RotateEntity(e->room->Objects[3], CurveValue(-85.0f, EntityPitch(e->room->Objects[3]), 5.0f), EntityYaw(e->room->Objects[3]), 0.0f);
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2closets") {
				// [Block]
				if (bbEq(e->EventState, 0.0f)) {
					if (PlayerRoom == e->room && Curr173->Idle < 2.0f) {
						if (e->EventStr == "" && QuickLoadPercent == -1) {
							QuickLoadPercent = 0;
							QuickLoad_CurrEvent = e;
							e->EventStr = "load0";
						}
					}
				} else {
					e->EventState += FPSfactor;
					if (e->EventState < 70.0f * 3.5f) {
						RotateEntity(e->room->NPC[1]->Collider, 0.0f, CurveAngle(float(e->room->angle + 90), EntityYaw(e->room->NPC[1]->Collider), 100.0f), 0.0f, 1);

						e->room->NPC[0]->State = 1.0f;
						if (e->EventState > 70.0f * 3.2f && e->EventState - FPSfactor <= 70.0f * 3.2f) PlaySound2(IntroSFX(15), Camera, e->room->obj, 15.0f);
					} else if (e->EventState < 70.0f * 6.5f) {
						if (e->EventState - FPSfactor < 70.0f * 3.5f) {
							e->room->NPC[0]->State = 0.0f;
							e->room->NPC[1]->SoundChn = PlaySound2(e->room->NPC[1]->Sound, Camera, e->room->NPC[1]->Collider, 12.0f);
						}

						if (e->EventState > 70.0f * 4.5f) {
							PointEntity(e->room->NPC[0]->obj, e->room->obj);
							RotateEntity(e->room->NPC[0]->Collider, 0.0f, CurveAngle(EntityYaw(e->room->NPC[0]->obj), EntityYaw(e->room->NPC[0]->Collider), 30.0f), 0.0f, 1);
						}
						PointEntity(e->room->NPC[1]->obj, e->room->obj);
						TurnEntity(e->room->NPC[1]->obj, 0.0f, Sin(e->EventState) * 25.0f, 0.0f);
						RotateEntity(e->room->NPC[1]->Collider, 0.0f, CurveAngle(EntityYaw(e->room->NPC[1]->obj), EntityYaw(e->room->NPC[1]->Collider), 30.0f), 0.0f, 1);
					} else {
						if (e->EventState - FPSfactor < 70.0f * 6.5f) {
							PlaySound_Strict(HorrorSFX(0));
							PlaySound_Strict(LightSFX);
						}
						BlinkTimer = Max((70.0f * 6.5f - e->EventState) / 5.0f - Rnd(0.0f, 2.0f), -10.0f);
						if (bbEq(BlinkTimer, -10.0f)) {
							if (e->EventState > 70.0f * 7.5f && e->EventState - FPSfactor <= 70.0f * 7.5f) {
								PlaySound2(NeckSnapSFX(0), Camera, e->room->NPC[0]->Collider, 8.0f);
								// Wallet spawning (with 3 coins)
								it = CreateItem("Wallet", "wallet", EntityX(e->room->NPC[0]->Collider, 1), EntityY(e->room->NPC[0]->Collider, 1), EntityZ(e->room->NPC[0]->Collider, 1));
								EntityType(it->collider, HIT_ITEM);
								PointEntity(it->collider, e->room->NPC[1]->Collider);
								MoveEntity(it->collider, -0.4f, 0.0f, -0.2f);
								TeleportEntity(it->collider, EntityX(it->collider), EntityY(it->collider), EntityZ(it->collider), -0.02f, 1, 10.0f);
								for (i = 0; i <= 1; i++) {
									it2 = CreateItem("Quarter", "25ct", 1.0f, 1.0f, 1.0f);
									it2->Picked = 1;
									it2->Dropped = -1;
									it2->itemtemplate->found = 1;
									it->SecondInv[i] = it2;
									HideEntity(it2->collider);
									EntityType(it2->collider, HIT_ITEM);
								}
							}
							if (e->EventState > 70.0f * 8.0f && e->EventState - FPSfactor <= 70.0f * 8.0f) {
								PlaySound2(NeckSnapSFX(1), Camera, e->room->NPC[1]->Collider, 8.0f);
							}
							SetNPCFrame(e->room->NPC[0], 60.0f);
							e->room->NPC[0]->State = 8.0f;

							SetNPCFrame(e->room->NPC[1], 19.0f);
							e->room->NPC[1]->State = 6.0f;
						}

						if (e->EventState > 70.0f * 8.5f) {
							PositionEntity(Curr173->Collider, (EntityX(e->room->Objects[0], 1) + EntityX(e->room->Objects[1], 1)) / 2.0f, EntityY(e->room->Objects[0], 1), (EntityZ(e->room->Objects[0], 1) + EntityZ(e->room->Objects[1], 1)) / 2.0f);
							PointEntity(Curr173->Collider, Collider);
							ResetEntity(Curr173->Collider);
							RemoveEvent(e);
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2doors173") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (bbEq(e->EventState, 0.0f) && bbEq(Curr173->Idle, 0.0f)) {
						if (!EntityInView(Curr173->obj, Camera)) {
							e->EventState = 1.0f;
							PositionEntity(Curr173->Collider, EntityX(e->room->Objects[0], 1), 0.5f, EntityZ(e->room->Objects[0], 1));
							ResetEntity(Curr173->Collider);
							RemoveEvent(e);
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2elevator") {
				// [Block]
				if (bbEq(e->EventState, 0.0f)) {
					if (e->room->dist < 8.0f && e->room->dist > 0.0f) {
						e->room->NPC[0] = CreateNPC(NPCtypeGuard, EntityX(e->room->obj, 1), 0.5f, EntityZ(e->room->obj, 1));
						PointEntity(e->room->NPC[0]->Collider, Collider);
						RotateEntity(e->room->NPC[0]->Collider, 0.0f, EntityYaw(e->room->NPC[0]->Collider), 0.0f, 1);

						e->EventState = 1.0f;
					}
				} else {
					if (bbEq(e->EventState, 1.0f)) {
						if ((e->room->dist < 5.0f) | (Rand(700) == 1)) {
							e->EventState = 2.0f;

							e->room->NPC[0]->State = 5.0f;
							e->room->NPC[0]->EnemyX = EntityX(e->room->Objects[1], 1);
							e->room->NPC[0]->EnemyY = EntityY(e->room->Objects[1], 1);
							e->room->NPC[0]->EnemyZ = EntityZ(e->room->Objects[1], 1);
						}
					} else if (bbEq(e->EventState, 2.0f)) {
						if (EntityDistance(e->room->NPC[0]->Collider, e->room->Objects[1]) < 2.0f) {
							e->room->RoomDoors[0]->open = 0;
							PlaySound2(CloseDoorSFX(3, 0), Camera, e->room->RoomDoors[0]->obj, 8.0f);

							PlaySound_Strict(LoadTempSound("SFX\\Room\\Room2ElevatorDeath.ogg"));

							e->EventState = 2.05f;
						}
					} else if (e->EventState < 910.0f) {
						e->EventState += FPSfactor;
						// 6.7 - 7.4
						// 8.6 - 10
						if (e->EventState > 6.7f * 70.0f && e->EventState < 7.4f * 70.0f) {
							CameraShake = 7.4f - e->EventState / 70.0f;
						} else if (e->EventState > 8.6f * 70.0f && e->EventState < 10.6f * 70.0f) {
							CameraShake = 10.6f - e->EventState / 70.0f;
						} else if (e->EventState > 12.6f * 70.0f) {
							CameraShake = 0.0f;
							if (e->EventState - FPSfactor < 12.6f * 70.0f && e->room->NPC[0] != nullptr) {
								RemoveNPC(e->room->NPC[0]);
								e->room->NPC[0] = nullptr;

								de = CreateDecal(3, EntityX(e->room->Objects[0], 1), 0.0005f, EntityZ(e->room->Objects[0], 1), 90.0f, Rnd(360.0f), 0.0f);

								de = CreateDecal(17, EntityX(e->room->Objects[0], 1), 0.002f, EntityZ(e->room->Objects[0], 1), 90.0f, Rnd(360.0f), 0.0f);
								de->Size = 0.5f;

								de = CreateDecal(3, EntityX(e->room->Objects[1], 1), EntityY(e->room->Objects[1], 1), EntityZ(e->room->Objects[1], 1), 0.0f, float(e->room->angle + 270), 0.0f);
								de->Size = 0.9f;
							}
							e->room->RoomDoors[0]->locked = 0;
						}
					} else {
						if (e->room->RoomDoors[0]->open) {
							e->room->RoomDoors[0]->locked = 1;
							RemoveEvent(e);
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2elevator2") {
				// [Block]
				if (e->room->dist < 8.0f && e->room->dist > 0.0f) {
					de = CreateDecal(3, EntityX(e->room->Objects[0], 1), 0.0005f, EntityZ(e->room->Objects[0], 1), 90.0f, Rnd(360.0f), 0.0f);

					e->room->NPC[0] = CreateNPC(NPCtypeD, EntityX(e->room->Objects[0], 1), 0.5f, EntityZ(e->room->Objects[0], 1));
					ChangeNPCTextureID(e->room->NPC[0], 0);

					RotateEntity(e->room->NPC[0]->Collider, 0.0f, EntityYaw(e->room->obj) - 80.0f, 0.0f, 1);

					SetNPCFrame(e->room->NPC[0], 19.0f);
					e->room->NPC[0]->State = 8.0f;

					RemoveEvent(e);
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2fan") {
				// [Block]
				// eventstate1 = timer for turning the fan on/off
				// eventstate2 = fan on/off
				// eventstate3 = the speed of the fan
				if (PlayerRoom == e->room) {
					TurnEntity(e->room->Objects[0], e->EventState3 * FPSfactor, 0.0f, 0.0f);
					if (e->EventState3 > 0.01f) {
						e->room->SoundCHN = LoopSound2(RoomAmbience[9], e->room->SoundCHN, Camera, e->room->Objects[0], 5.0f, e->EventState3 / 4.0f);
					}
					e->EventState3 = CurveValue(e->EventState2 * 5.0f, e->EventState3, 150.0f);
				}

				if (e->room->dist < 16.0f) {
					if (e->EventState < 0.0f) {
						e->EventState = float(Rand(15, 30) * 70);
						temp = bbInt(e->EventState2);
						e->EventState2 = float(Rand(0, 1));
						if (PlayerRoom != e->room) {
							e->EventState3 = e->EventState2 * 5.0f;
						} else {
							if (temp == 0 && bbEq(e->EventState2, 1.0f)) { // turn on the fan
								PlaySound2(LoadTempSound("SFX\\ambient\\Room ambience\\FanOn.ogg"), Camera, e->room->Objects[0], 8.0f);
							} else if (temp == 1 && bbEq(e->EventState2, 0.0f)) { // turn off the fan
								PlaySound2(LoadTempSound("SFX\\ambient\\Room ambience\\FanOff.ogg"), Camera, e->room->Objects[0], 8.0f);
							}
						}
					} else {
						e->EventState -= FPSfactor;
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2nuke") {
				// [Block]
				if (PlayerRoom == e->room) {
					e->EventState2 = UpdateElevators(e->EventState2, e->room->RoomDoors[0], e->room->RoomDoors[1], e->room->Objects[4], e->room->Objects[5], e);

					e->EventState = float(UpdateLever(e->room->Objects[1]));
					UpdateLever(e->room->Objects[3]);
				}

				if (bbEq(e->EventState3, 0.0f)) {
					n = CreateNPC(NPCtypeD, EntityX(e->room->Objects[6], 1), 0.5f, EntityZ(e->room->Objects[6], 1));
					RotateEntity(n->Collider, 0.0f, float(e->room->angle + 90), 0.0f);
					n->State = 3.0f;
					SetNPCFrame(n, 40.0f);
					n->IsDead = 1;
					n->texture = "GFX\\npcs\\body2.jpg";
					tex = LoadTexture_Strict(n->texture);
					EntityTexture(n->obj, tex);
					FreeTexture(tex);
					e->EventState3 = 1.0f;
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2offices2") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (BlinkTimer < -8.0f && BlinkTimer > -12.0f) {
						temp = Rand(1, 4);
						PositionEntity(e->room->Objects[0], EntityX(e->room->Objects[temp], 1), EntityY(e->room->Objects[temp], 1), EntityZ(e->room->Objects[temp], 1), 1);
						RotateEntity(e->room->Objects[0], 0.0f, Rnd(360.0f), 0.0f);
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2offices3") {
				// [Block]
				if (PlayerRoom == e->room) {
					e->EventState += FPSfactor;
					if (e->EventState > 700.0f) {
						if (EntityDistance(e->room->RoomDoors[0]->obj, Collider) > 0.5f) {
							if (EntityInView(e->room->RoomDoors[0]->obj, Camera) == 0) {
								DebugLog("%@@= \\ {2E6C2=FD gi`h]c");
								e->room->RoomDoors[0]->open = 0;
								RemoveEvent(e);
							}
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2tesla") {
				// [Block]
				temp = 1;
				if (e->EventState2 > 70.0f * 3.5f && e->EventState2 < 6300.0f) temp = 0;

				if (temp & int(EntityY(Collider, 1) > EntityY(e->room->obj, 1)) & int(EntityY(Collider, 1) < 4.0f)) {
					if (e->Sound == 0) e->Sound = LoadSound_Strict("SFX\\Room\\Tesla\\Shock.ogg");

					if (bbEq(e->EventState, 0.0f)) {
						if (e->room->dist < 8.0f) {
							HideEntity(e->room->Objects[3]);
							if (MilliSecs2() % 1500 < 800) {
								ShowEntity(e->room->Objects[4]);
							} else {
								HideEntity(e->room->Objects[4]);
							}

							if (e->SoundCHN == 0) { // humming when the player isn't close
								e->SoundCHN = PlaySound2(TeslaIdleSFX, Camera, e->room->Objects[3], 4.0f, 0.5f);
							} else {
								if (!ChannelPlaying(e->SoundCHN)) e->SoundCHN = PlaySound2(TeslaIdleSFX, Camera, e->room->Objects[3], 4.0f, 0.5f);
							}

							for (i = 0; i <= 2; i++) {
								if (Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->Objects[i], 1), EntityZ(e->room->Objects[i], 1)) < 300.0f * RoomScale) {
									// play the activation sound
									if (KillTimer >= 0.0f) {
										PlayerSoundVolume = Max(8.0f, PlayerSoundVolume);
										StopChannel(e->SoundCHN);
										e->SoundCHN = PlaySound2(TeslaActivateSFX, Camera, e->room->Objects[3], 4.0f, 0.5f);
										e->EventState = 1.0f;
										break;
									}
								}
							}

							int temp2 = 1;
							for (e2 = bbFirst<Events>(); e2 != nullptr; e2 = bbAfter(e2)) {
								if (e2->EventName == e->EventName && e2 != e) {
									if (e2->EventStr != "") {
										temp2 = 0;
										e->EventStr = "done";
										break;
									}
								}
							}

							int temp3 = 0;
							if (temp2) {
								if (e->EventStr == "" && PlayerRoom == e->room) {
									if (EntityDistance(e->room->Objects[5], Collider) < EntityDistance(e->room->Objects[6], Collider)) {
										temp3 = 6;
									} else {
										temp3 = 5;
									}

									e->room->NPC[0] = CreateNPC(NPCtypeClerk, EntityX(e->room->Objects[temp3], 1), 0.5f, EntityZ(e->room->Objects[temp3], 1));
									PointEntity(e->room->NPC[0]->Collider, e->room->Objects[2]);
									e->room->NPC[0]->State = 2.0f;
									e->EventStr = "step1";
									e->EventState = 0.0f;
									e->EventState2 = 0.0f;
									e->EventState3 = 0.0f;
								}
							}
						} else {
							HideEntity(e->room->Objects[4]);
						}

						if (Curr106->State < -10.0f && bbEq(e->EventState, 0.0f)) {
							for (i = 0; i <= 2; i++) {
								if (Distance(EntityX(Curr106->Collider), EntityZ(Curr106->Collider), EntityX(e->room->Objects[i], 1), EntityZ(e->room->Objects[i], 1)) < 300.0f * RoomScale) {
									// play the activation sound
									if (KillTimer >= 0.0f) {
										StopChannel(e->SoundCHN);
										e->SoundCHN = PlaySound2(TeslaActivateSFX, Camera, e->room->Objects[3], 4.0f, 0.5f);
										HideEntity(e->room->Objects[4]);
										e->EventState = 1.0f;
										Curr106->State = float(70 * 60 * Rand(10, 13));
										GiveAchievement(AchvTesla);
										break;
									}
								}
							}
						}
					} else {
						e->EventState += FPSfactor;
						if (e->EventState <= 40.0f) {
							HideEntity(e->room->Objects[3]);
							if (MilliSecs2() % 100 < 50) {
								ShowEntity(e->room->Objects[4]);
							} else {
								HideEntity(e->room->Objects[4]);
							}
						} else {
							if (e->room->dist < 2.0f) {
								if (e->EventState - FPSfactor <= 40.0f) PlaySound_Strict(e->Sound);
							} else {
								if (e->EventState - FPSfactor <= 40.0f) PlaySound2(e->Sound, Camera, e->room->Objects[2]);
							}
							if (e->EventState < 70.0f) {
								if (KillTimer >= 0.0f) {
									for (i = 0; i <= 2; i++) {
										if (Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->Objects[i], 1), EntityZ(e->room->Objects[i], 1)) < 250.0f * RoomScale) {
											ShowEntity(Light);
											LightFlash = 0.4f;
											CameraShake = 1.0f;
											Kill();
											DeathMSG = "Subject D-9341 killed by the Tesla gate at [REDACTED].";
										}
									}
								}

								if (e->EventStr == "step1") {
									e->room->NPC[0]->State = 3.0f;
								}

								if (Curr106->State < -10.0f) {
									for (i = 0; i <= 2; i++) {
										if (Distance(EntityX(Curr106->Collider), EntityZ(Curr106->Collider), EntityX(e->room->Objects[i], 1), EntityZ(e->room->Objects[i], 1)) < 250.0f * RoomScale) {
											ShowEntity(Light);
											LightFlash = 0.3f;
											if (ParticleAmount > 0) {
												for (i = 0; i <= 5 + 5 * (ParticleAmount - 1); i++) {
													p = CreateParticle(EntityX(Curr106->Collider, 1), EntityY(Curr106->Collider, 1), EntityZ(Curr106->Collider, 1), 0, 0.015f, -0.2f, 250);
													p->size = 0.03f;
													p->gravity = -0.2f;
													p->lifetime = 200.0f;
													p->SizeChange = 0.005f;
													p->speed = 0.001f;
													float tmp2 = Rnd(360.0f);
													RotateEntity(p->pvt, Rnd(360.0f), tmp2, 0.0f, 1);
												}
											}
											Curr106->State = -20000.0f;
											TranslateEntity(Curr106->Collider, 0.0f, -50.0f, 0.0f, 1);
										}
									}
								}

								HideEntity(e->room->Objects[3]);
								HideEntity(e->room->Objects[4]);

								if (Rand(5) < 5) {
									PositionTexture(TeslaTexture, 0.0f, Rnd(0.0f, 1.0f));
									ShowEntity(e->room->Objects[3]);
								}
							} else {
								if (e->EventState - FPSfactor < 70.0f) {
									StopChannel(e->SoundCHN);
									e->SoundCHN = PlaySound2(TeslaPowerUpSFX, Camera, e->room->Objects[3], 4.0f, 0.5f);
								}
								HideEntity(e->room->Objects[3]);

								if (e->EventState > 150.0f) e->EventState = 0.0f;
							}
						}
					}
				} else {
					HideEntity(e->room->Objects[4]);
				}

				if (e->room->NPC[0] != nullptr) {
					if (e->EventStr == "step1" && bbNe(e->room->NPC[0]->State, 3.0f)) {
						if (bbEq(e->EventState, 0.0f)) {
							for (i = 0; i <= 2; i++) {
								if (Distance(EntityX(e->room->NPC[0]->Collider), EntityZ(e->room->NPC[0]->Collider), EntityX(e->room->Objects[i], 1), EntityZ(e->room->Objects[i], 1)) < 400.0f * RoomScale) {
									StopChannel(e->SoundCHN);
									e->SoundCHN = PlaySound2(TeslaActivateSFX, Camera, e->room->Objects[3], 4.0f, 0.5f);
									HideEntity(e->room->Objects[4]);
									e->EventState = 1.0f;
									break;
								}
							}
						}
					} else if (e->EventStr == "step1" && bbEq(e->room->NPC[0]->State, 3.0f)) {
						e->room->NPC[0]->CurrSpeed = 0.0f;
						AnimateNPC(e->room->NPC[0], 41.0f, 60.0f, 0.5f, 0);
						if (bbEq(e->room->NPC[0]->Frame, 60.0f)) {
							e->room->NPC[0]->IsDead = 1;
							e->EventStr = "step2";
							SetNPCFrame(e->room->NPC[0], 57.0f);
						}
					} else if (e->EventStr == "step2") {
						AnimateNPC(e->room->NPC[0], 57.0f, 60.0f, 0.5f, 0);
						if (bbEq(e->room->NPC[0]->Frame, 60.0f)) {
							e->EventStr = "0";
						}
					} else if (e->EventStr != "" && e->EventStr != "step1" && e->EventStr != "done") {
						if (bbFloat(e->EventStr) < 700.0f) {
							if (ParticleAmount > 0) {
								if (Rand(20 - 10 * (ParticleAmount - 1)) == 1) {
									// p.Particles = CreateParticle(EntityX(e\room\NPC[0]\Collider),EntityY(e\room\NPC[0]\obj)+0.05,EntityZ(e\room\NPC[0]\Collider),6,0.05,0,60)
									p = CreateParticle(EntityX(e->room->NPC[0]->Collider), EntityY(e->room->NPC[0]->obj) + 0.05f, EntityZ(e->room->NPC[0]->Collider), 0, 0.05f, 0.0f, 60);
									p->speed = 0.002f;
									RotateEntity(p->pvt, 0.0f, EntityYaw(e->room->NPC[0]->Collider), 0.0f);
									float tmp3 = Rnd(-0.1f, 0.1f);
									MoveEntity(p->pvt, tmp3, 0.0f, 0.1f + Rnd(0.0f, 0.5f));
									RotateEntity(p->pvt, -90.0f, EntityYaw(e->room->NPC[0]->Collider), 0.0f);
									p->Achange = -0.02f;
								}
							}
							e->EventStr = bbStr(bbFloat(e->EventStr) + FPSfactor);
						} else {
							e->EventStr = "done";
						}
					}
				}

				if (PlayerRoom->RoomTemplate->Name != "pocketdimension" && PlayerRoom->RoomTemplate->Name != "room860") {
					if (bbEq(e->EventState2, 0.0f)) {
						if (e->EventState3 <= 0.0f) {
							temp = 0;
							for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
								if (n->NPCtype == NPCtypeMTF) {
									if (bbAbs(EntityX(n->Collider) - EntityX(e->room->obj, 1)) < 4.0f) {
										if (bbAbs(EntityZ(n->Collider) - EntityZ(e->room->obj, 1)) < 4.0f) {
											temp = 1;
											if (bbEq(e->EventState2, 0.0f)) {
												n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\Tesla0.ogg");
												PlayMTFSound(n->Sound, n);

												// LoadEventSound(e,"SFX\Character\MTF\Tesla1.ogg")
												// e\SoundCHN = PlaySound_Strict (e\Sound)
												// PlayAnnouncement("SFX\Character\MTF\Tesla"+Rand(1,3)+".ogg")
												n->Idle = 700.0f;
												e->EventState2 = 7000.0f;
											}
										}
									}
								}
							}
							if (temp == 0) e->EventState2 = 70.0f * 3.5f;
							e->EventState3 += 140.0f;
						} else {
							e->EventState3 -= FPSfactor;
						}
					} else {
						if (e->EventState2 >= 6440.0f && e->EventState2 - FPSfactor < 6440.0f) {
							PlayAnnouncement("SFX\\Character\\MTF\\Tesla" + bbStr(Rand(1, 3)) + ".ogg");
						}

						e->EventState2 = Max(e->EventState2 - FPSfactor, 0.0f);
					}
				}

				// [End Block]
				break;
			}
			if (e->EventName == "room2trick") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (EntityDistance(e->room->obj, Collider) < 2.0f) {
						if ((EntityDistance(Collider, Curr173->obj) < 6.0f) | (EntityDistance(Collider, Curr106->obj) < 6.0f)) {
							RemoveEvent(e);
						} else {
							DebugLog("%@@= \\ {2E6C2=FD gi`h]c");

							pvt = CreatePivot();
							PositionEntity(pvt, EntityX(Collider), EntityY(Collider), EntityZ(Collider));
							PointEntity(pvt, e->room->obj);
							RotateEntity(pvt, 0.0f, EntityYaw(pvt), 0.0f, 1);
							MoveEntity(pvt, 0.0f, 0.0f, EntityDistance(pvt, e->room->obj) * 2.0f);

							// CameraShake = 5.0
							// BlurTimer = 100

							BlinkTimer = -10.0f;

							PlaySound_Strict(HorrorSFX(11)); // DripSFX(0)

							PositionEntity(Collider, EntityX(pvt), EntityY(pvt) + 0.05f, EntityZ(pvt));
							UpdateWorld();
							// ResetEntity Collider

							TurnEntity(Collider, 0.0f, 180.0f, 0.0f);

							FreeEntity(pvt);
							RemoveEvent(e);
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2tunnel") {
				// [Block]

				if ((EntityY(Collider, 1) >= 8.0f) & (EntityY(Collider, 1) <= 12.0f)) {
					if ((EntityX(Collider, 1) >= e->room->x - 6.0f) & (EntityX(Collider, 1) <= e->room->x + 2.0f * float(gridsz) + 6.0f)) {
						if ((EntityZ(Collider, 1) >= e->room->z - 6.0f) & (EntityZ(Collider, 1) <= e->room->z + 2.0f * float(gridsz) + 6.0f)) {
							PlayerRoom = e->room;
						}
					}
				}

				if (PlayerRoom == e->room) {
					// [Block]

					if (I_Zone->HasCustomMT) {
						if (e->room->grid->Meshes[0] == 0) {
							PlaceGrid_MapCreator(e->room);
						}
					}

					if (e->room->grid == nullptr) {
						e->room->grid = bbNew<Grids>();

						oldSeed = RndSeed();
						SeedRnd(GenerateSeedNumber(RandomSeed));

						dir = Rand(0, 1) << 1;
						// 0 = right
						// 1 = up
						// 2 = left
						// 3 = down

						ix = gridsz / 2 + Rand(-2, 2);
						iy = gridsz / 2 + Rand(-2, 2);

						e->room->grid->grid[ix + iy * gridsz] = 1;

						if (dir == 2) {
							e->room->grid->grid[ix + 1 + iy * gridsz] = 1;
						} else {
							e->room->grid->grid[ix - 1 + iy * gridsz] = 1;
						}

						int count = 2;

						while (count < 100) {
							int tmp4 = Rand(1, 5);
							tempInt = bbShl(tmp4, Rand(1, 2));
							for (i = 1; i <= tempInt; i++) {
								tempInt2 = 1;

								switch (dir) {
									case 0: {
										if (ix < gridsz - 2 - i % 2) {
											ix++;
										} else {
											tempInt2 = 0;
										}
										break;
									}
									case 1: {
										if (iy < gridsz - 2 - i % 2) {
											iy++;
										} else {
											tempInt2 = 0;
										}
										break;
									}
									case 2: {
										if (ix > 1 + i % 2) {
											ix--;
										} else {
											tempInt2 = 0;
										}
										break;
									}
									case 3: {
										if (iy > 1 + i % 2) {
											iy--;
										} else {
											tempInt2 = 0;
										}
										break;
									}
								}

								if (tempInt2) {
									if (e->room->grid->grid[ix + iy * gridsz] == 0) {
										e->room->grid->grid[ix + iy * gridsz] = 1;
										count++;
									}
								} else {
									break;
								}
							}
							dir += (Rand(0, 1) << 1) - 1;
							while (dir < 0) {
								dir += 4;
							}
							while (dir > 3) {
								dir -= 4;
							}
						}

						// generate the tunnels
						for (iy = 0; iy <= gridsz - 1; iy++) {
							for (ix = 0; ix <= gridsz - 1; ix++) {
								if (e->room->grid->grid[ix + iy * gridsz] > 0) {
									e->room->grid->grid[ix + iy * gridsz] = int(e->room->grid->grid[ix + (iy + 1) * gridsz] > 0) + int(e->room->grid->grid[ix + (iy - 1) * gridsz] > 0) + int(e->room->grid->grid[ix + 1 + iy * gridsz] > 0) + int(e->room->grid->grid[ix - 1 + iy * gridsz] > 0);
								}
							}
						}

						int maxX = gridsz - 1;
						int canRetry = 0;

						for (ix = 0; ix <= maxX; ix++) {
							for (iy = 0; iy <= gridsz - 1; iy++) {
								if (e->room->grid->grid[ix + 1 + iy * gridsz] > 0) {
									maxX = ix;
									if (e->room->grid->grid[ix + 1 + (iy + 1) * gridsz] < 3 && e->room->grid->grid[ix + 1 + (iy - 1) * gridsz] < 3) {
										canRetry = 1;
										if (Rand(0, 1) == 1) {
											e->room->grid->grid[ix + 1 + iy * gridsz] = e->room->grid->grid[ix + 1 + iy * gridsz] + 1;
											e->room->grid->grid[ix + iy * gridsz] = 7; // generator room
											canRetry = 0;
											break;
										}
									}
								}
							}
							if (canRetry) ix--;
						}

						firstX = -1;
						lastY = -1;
						firstX = -1;
						lastY = -1;

						for (iy = 0; iy <= gridsz - 1; iy++) {
							for (ix = 0; ix <= gridsz - 1; ix++) {
								if (e->room->grid->grid[ix + iy * gridsz] == 2) {
									if (e->room->grid->grid[ix + 1 + iy * gridsz] > 0 && e->room->grid->grid[ix - 1 + iy * gridsz] > 0) { // horizontal
										if (firstX == -1 || firstY == -1) {
											if (e->room->grid->grid[ix - 1 + iy * gridsz] < 3 && e->room->grid->grid[ix + 1 + iy * gridsz] < 3 && e->room->grid->grid[ix + (iy - 1) * gridsz] < 3 && e->room->grid->grid[ix + (iy + 1) * gridsz] < 3) {
												if (e->room->grid->grid[ix - 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix + 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix + 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix - 1 + (iy + 1) * gridsz] < 1) {
													firstX = ix;
													firstY = iy;
												}
											}
										}
										if (e->room->grid->grid[ix - 1 + iy * gridsz] < 3 && e->room->grid->grid[ix + 1 + iy * gridsz] < 3 && e->room->grid->grid[ix + (iy - 1) * gridsz] < 3 && e->room->grid->grid[ix + (iy + 1) * gridsz] < 3) {
											if (e->room->grid->grid[ix - 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix + 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix + 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix - 1 + (iy + 1) * gridsz] < 1) {
												lastX = ix;
												lastY = iy;
											}
										}
									} else if (e->room->grid->grid[ix + (iy + 1) * gridsz] > 0 && e->room->grid->grid[ix + (iy - 1) * gridsz] > 0) { // vertical
										if (firstX == -1 || firstY == -1) {
											if (e->room->grid->grid[ix - 1 + iy * gridsz] < 3 && e->room->grid->grid[ix + 1 + iy * gridsz] < 3 && e->room->grid->grid[ix + (iy - 1) * gridsz] < 3 && e->room->grid->grid[ix + (iy + 1) * gridsz] < 3) {
												if (e->room->grid->grid[ix - 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix + 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix + 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix - 1 + (iy + 1) * gridsz] < 1) {
													firstX = ix;
													firstY = iy;
												}
											}
										}
										if (e->room->grid->grid[ix - 1 + iy * gridsz] < 3 && e->room->grid->grid[ix + 1 + iy * gridsz] < 3 && e->room->grid->grid[ix + (iy - 1) * gridsz] < 3 && e->room->grid->grid[ix + (iy + 1) * gridsz] < 3) {
											if (e->room->grid->grid[ix - 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix + 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix + 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix - 1 + (iy + 1) * gridsz] < 1) {
												lastX = ix;
												lastY = iy;
											}
										}
									}
								}
							}
						}

						if (lastX == firstX && lastY == firstY) {
							RuntimeError("The maintenance tunnels could not be generated properly!");
						}

						// place the tunnels

						for (i = 0; i <= 6; i++) {
							//		Select True
							//			Case i=2
							//				tempStr="2c"
							//			Case i>2
							//				tempStr=Str(i)
							//			Default
							//				tempStr=Str(i+1)
							//		End Select
							Meshes[i] = CopyEntity(OBJTunnel(i));
							// Meshes[i]=LoadRMesh("GFX\map\mt"+tempStr+".rmesh",Null)
							DebugLog(bbStr(i));
							HideEntity(Meshes[i]);
						}
						//	Meshes[5]=CopyEntity(OBJTunnel(5))
						//	Meshes[5]=LoadRMesh("GFX\map\mt_elevator.rmesh",Null)
						//	HideEntity Meshes[5]
						//	Meshes[6]=CopyEntity(OBJTunnel(6))
						//	Meshes[6]=LoadRMesh("GFX\map\mt_generator.rmesh",Null)
						//	HideEntity Meshes[6]

						FreeTextureCache();

						tempInt = 0;

						for (iy = 0; iy <= gridsz - 1; iy++) {
							for (ix = 0; ix <= gridsz - 1; ix++) {
								if (e->room->grid->grid[ix + iy * gridsz] > 0) {
									switch (e->room->grid->grid[ix + iy * gridsz]) {
										case 1:
										case 7: {
											tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz] - 1]);

											if (e->room->grid->grid[ix + 1 + iy * gridsz] > 0) {
												RotateEntity(tempInt, 0.0f, 90.0f, 0.0f);
												e->room->grid->angles[ix + iy * gridsz] = 1;
											} else if (e->room->grid->grid[ix - 1 + iy * gridsz] > 0) {
												RotateEntity(tempInt, 0.0f, 270.0f, 0.0f);
												e->room->grid->angles[ix + iy * gridsz] = 3;
											} else if (e->room->grid->grid[ix + (iy + 1) * gridsz] > 0) {
												RotateEntity(tempInt, 0.0f, 180.0f, 0.0f);
												e->room->grid->angles[ix + iy * gridsz] = 2;
											} else {
												RotateEntity(tempInt, 0.0f, 0.0f, 0.0f);
												e->room->grid->angles[ix + iy * gridsz] = 0;
											}
											break;
										}
										case 2: {
											if ((ix == firstX && iy == firstY) || (ix == lastX && iy == lastY)) {
												e->room->grid->grid[ix + iy * gridsz] = 6;
											}

											if (e->room->grid->grid[ix + 1 + iy * gridsz] > 0 && e->room->grid->grid[ix - 1 + iy * gridsz] > 0) { // horizontal
												tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz] - 1]);

												AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 368.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);

												tempInt2 = Rand(0, 1);
												RotateEntity(tempInt, 0.0f, float(tempInt2) * 180.0f + 90.0f, 0.0f);

												e->room->grid->angles[ix + iy * gridsz] = tempInt2 * 2 + 1;
											} else if (e->room->grid->grid[ix + (iy + 1) * gridsz] > 0 && e->room->grid->grid[ix + (iy - 1) * gridsz] > 0) { // vertical
												tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz] - 1]);

												AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 368.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);

												tempInt2 = Rand(0, 1);
												RotateEntity(tempInt, 0.0f, float(tempInt2) * 180.0f, 0.0f);
												e->room->grid->angles[ix + iy * gridsz] = tempInt2 * 2;
											} else {
												tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz]]);

												AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 412.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);

												ia = e->room->grid->grid[ix + (iy + 1) * gridsz];
												ib = e->room->grid->grid[ix + (iy - 1) * gridsz];
												ic = e->room->grid->grid[ix + 1 + iy * gridsz];
												id = e->room->grid->grid[ix - 1 + iy * gridsz];

												if (ia > 0 && ic > 0) {
													RotateEntity(tempInt, 0.0f, 0.0f, 0.0f);
													e->room->grid->angles[ix + iy * gridsz] = 0;
												} else if (ia > 0 && id > 0) {
													RotateEntity(tempInt, 0.0f, 90.0f, 0.0f);
													e->room->grid->angles[ix + iy * gridsz] = 1;
												} else if (ib > 0 && ic > 0) {
													RotateEntity(tempInt, 0.0f, 270.0f, 0.0f);
													e->room->grid->angles[ix + iy * gridsz] = 3;
												} else {
													RotateEntity(tempInt, 0.0f, 180.0f, 0.0f);
													e->room->grid->angles[ix + iy * gridsz] = 2;
												}
											}

											if (ix == firstX && iy == firstY) {
												e->room->grid->grid[ix + iy * gridsz] = 5;
											}

											break;
										}
										case 3: {
											tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz]]);

											ia = e->room->grid->grid[ix + (iy + 1) * gridsz];
											ib = e->room->grid->grid[ix + (iy - 1) * gridsz];
											ic = e->room->grid->grid[ix + 1 + iy * gridsz];
											id = e->room->grid->grid[ix - 1 + iy * gridsz];
											if (ia > 0 && ic > 0 && id > 0) {
												RotateEntity(tempInt, 0.0f, 90.0f, 0.0f);
												e->room->grid->angles[ix + iy * gridsz] = 1;
											} else if (ib > 0 && ic > 0 && id > 0) {
												RotateEntity(tempInt, 0.0f, 270.0f, 0.0f);
												e->room->grid->angles[ix + iy * gridsz] = 3;
											} else if (ic > 0 && ia > 0 && ib > 0) {
												RotateEntity(tempInt, 0.0f, 0.0f, 0.0f);
												e->room->grid->angles[ix + iy * gridsz] = 0;
											} else {
												RotateEntity(tempInt, 0.0f, 180.0f, 0.0f);
												e->room->grid->angles[ix + iy * gridsz] = 2;
											}
											break;
										}
										case 4: {
											tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz]]);

											tempInt2 = Rand(0, 3);
											RotateEntity(tempInt, 0.0f, float(tempInt2) * 90.0f, 0.0f);

											e->room->grid->angles[ix + iy * gridsz] = tempInt2;
											break;
										}
									}

									ScaleEntity(tempInt, RoomScale, RoomScale, RoomScale, 1);
									PositionEntity(tempInt, e->room->x + float(ix) * 2.0f, 8.0f, e->room->z + float(iy) * 2.0f, 1);

									switch (e->room->grid->grid[ix + iy * gridsz]) {
										case 1: { // ,5,6
											AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 368.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);
											break;
										}
										case 3:
										case 4: {
											AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 412.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);
											break;
										}
										case 7: {
											AddLight(nullptr, e->room->x + float(ix) * 2.0f - Sin(EntityYaw(tempInt, 1)) * 504.0f * RoomScale + Cos(EntityYaw(tempInt, 1)) * 16.0f * RoomScale, 8.0f + 396.0f * RoomScale, e->room->z + float(iy) * 2.0f + Cos(EntityYaw(tempInt, 1)) * 504.0f * RoomScale + Sin(EntityYaw(tempInt, 1)) * 16.0f * RoomScale, 2, 500.0f * RoomScale, 255, 200, 200);
											it = CreateItem("SCP-500-01", "scp500", e->room->x + float(ix) * 2.0f + Cos(EntityYaw(tempInt, 1)) * -208.0f * RoomScale - Sin(EntityYaw(tempInt, 1)) * 1226.0f * RoomScale, 8.0f + 80.0f * RoomScale, e->room->z + float(iy) * 2.0f + Sin(EntityYaw(tempInt, 1)) * -208.0f * RoomScale + Cos(EntityYaw(tempInt, 1)) * 1226.0f * RoomScale);
											EntityType(it->collider, HIT_ITEM);

											it = CreateItem("Night Vision Goggles", "nvgoggles", e->room->x + float(ix) * 2.0f - Sin(EntityYaw(tempInt, 1)) * 504.0f * RoomScale + Cos(EntityYaw(tempInt, 1)) * 16.0f * RoomScale, 8.0f + 80.0f * RoomScale, e->room->z + float(iy) * 2.0f + Cos(EntityYaw(tempInt, 1)) * 504.0f * RoomScale + Sin(EntityYaw(tempInt, 1)) * 16.0f * RoomScale);
											EntityType(it->collider, HIT_ITEM);
											break;
										}
									}

									if (e->room->grid->grid[ix + iy * gridsz] == 6 || e->room->grid->grid[ix + iy * gridsz] == 5) {
										dr = CreateDoor(e->room->zone, e->room->x + float(ix) * 2.0f + Cos(EntityYaw(tempInt, 1)) * 240.0f * RoomScale, 8.0f, e->room->z + float(iy) * 2.0f + Sin(EntityYaw(tempInt, 1)) * 240.0f * RoomScale, EntityYaw(tempInt, 1) + 90.0f, nullptr, 0, 3, 0, "");
										PositionEntity(dr->buttons[0], EntityX(dr->buttons[0], 1) + Cos(EntityYaw(tempInt, 1)) * 0.05f, EntityY(dr->buttons[0], 1) + 0.0f, EntityZ(dr->buttons[0], 1) + Sin(EntityYaw(tempInt, 1)) * 0.05f, 1);

										AddLight(nullptr, e->room->x + float(ix) * 2.0f + Cos(EntityYaw(tempInt, 1)) * 555.0f * RoomScale, 8.0f + 469.0f * RoomScale, e->room->z + float(iy) * 2.0f + Sin(EntityYaw(tempInt, 1)) * 555.0f * RoomScale, 2, 600.0f * RoomScale, 255, 255, 255);

										tempInt2 = CreatePivot();
										RotateEntity(tempInt2, 0.0f, EntityYaw(tempInt, 1) + 180.0f, 0.0f, 1);
										PositionEntity(tempInt2, e->room->x + float(ix) * 2.0f + Cos(EntityYaw(tempInt, 1)) * 552.0f * RoomScale, 8.0f + 240.0f * RoomScale, e->room->z + float(iy) * 2.0f + Sin(EntityYaw(tempInt, 1)) * 552.0f * RoomScale);
										if (e->room->grid->grid[ix + iy * gridsz] == 6) {
											if (e->room->RoomDoors[1] == nullptr) {
												dr->open = !e->room->RoomDoors[0]->open;
												e->room->RoomDoors[1] = dr;
											} else {
												RemoveDoor(dr);
											}
											if (e->room->Objects[3] == 0) {
												e->room->Objects[3] = tempInt2;
												PositionEntity(e->room->Objects[1], e->room->x + float(ix) * 2.0f, 8.0f, e->room->z + float(iy) * 2.0f, 1);
											} else {
												FreeEntity(tempInt2);
											}
										} else {
											if (e->room->RoomDoors[3] == nullptr) {
												dr->open = !e->room->RoomDoors[2]->open;
												e->room->RoomDoors[3] = dr;
											} else {
												RemoveDoor(dr);
											}
											if (e->room->Objects[5] == 0) {
												e->room->Objects[5] = tempInt2;
												PositionEntity(e->room->Objects[0], e->room->x + float(ix) * 2.0f, 8.0f, e->room->z + float(iy) * 2.0f, 1);
											} else {
												FreeEntity(tempInt2);
											}
										}
									}

									e->room->grid->Entities[ix + iy * gridsz] = tempInt;

									wayp = CreateWaypoint(e->room->x + float(ix) * 2.0f, 8.2f, e->room->z + float(iy) * 2.0f, nullptr, e->room);

									e->room->grid->waypoints[ix + iy * gridsz] = wayp;

									if (iy < gridsz - 1) {
										if (e->room->grid->waypoints[ix + (iy + 1) * gridsz] != nullptr) {
											dist = EntityDistance(e->room->grid->waypoints[ix + iy * gridsz]->obj, e->room->grid->waypoints[ix + (iy + 1) * gridsz]->obj);
											for (i = 0; i <= 3; i++) {
												if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + (iy + 1) * gridsz]) {
													break;
												} else if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == nullptr) {
													e->room->grid->waypoints[ix + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + (iy + 1) * gridsz];
													e->room->grid->waypoints[ix + iy * gridsz]->dist[i] = dist;
													break;
												}
											}
											for (i = 0; i <= 3; i++) {
												if (e->room->grid->waypoints[ix + (iy + 1) * gridsz]->connected[i] == e->room->grid->waypoints[ix + iy * gridsz]) {
													break;
												} else if (e->room->grid->waypoints[ix + (iy + 1) * gridsz]->connected[i] == nullptr) {
													e->room->grid->waypoints[ix + (iy + 1) * gridsz]->connected[i] = e->room->grid->waypoints[ix + iy * gridsz];
													e->room->grid->waypoints[ix + (iy + 1) * gridsz]->dist[i] = dist;
													break;
												}
											}
										}
									}
									if (iy > 0) {
										if (e->room->grid->waypoints[ix + (iy - 1) * gridsz] != nullptr) {
											dist = EntityDistance(e->room->grid->waypoints[ix + iy * gridsz]->obj, e->room->grid->waypoints[ix + (iy - 1) * gridsz]->obj);
											for (i = 0; i <= 3; i++) {
												if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + (iy - 1) * gridsz]) {
													break;
												} else if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == nullptr) {
													e->room->grid->waypoints[ix + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + (iy - 1) * gridsz];
													e->room->grid->waypoints[ix + iy * gridsz]->dist[i] = dist;
													break;
												}
											}
											for (i = 0; i <= 3; i++) {
												if (e->room->grid->waypoints[ix + (iy - 1) * gridsz]->connected[i] == e->room->grid->waypoints[ix + iy * gridsz]) {
													break;
												} else if (e->room->grid->waypoints[ix + (iy - 1) * gridsz]->connected[i] == nullptr) {
													e->room->grid->waypoints[ix + (iy - 1) * gridsz]->connected[i] = e->room->grid->waypoints[ix + iy * gridsz];
													e->room->grid->waypoints[ix + (iy - 1) * gridsz]->dist[i] = dist;
													break;
												}
											}
										}
									}
									if (ix > 0) {
										if (e->room->grid->waypoints[ix - 1 + iy * gridsz] != nullptr) {
											dist = EntityDistance(e->room->grid->waypoints[ix + iy * gridsz]->obj, e->room->grid->waypoints[ix - 1 + iy * gridsz]->obj);
											for (i = 0; i <= 3; i++) {
												if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix - 1 + iy * gridsz]) {
													break;
												} else if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == nullptr) {
													e->room->grid->waypoints[ix + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix - 1 + iy * gridsz];
													e->room->grid->waypoints[ix + iy * gridsz]->dist[i] = dist;
													break;
												}
											}
											for (i = 0; i <= 3; i++) {
												if (e->room->grid->waypoints[ix - 1 + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + iy * gridsz]) {
													break;
												} else if (e->room->grid->waypoints[ix - 1 + iy * gridsz]->connected[i] == nullptr) {
													e->room->grid->waypoints[ix - 1 + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + iy * gridsz];
													e->room->grid->waypoints[ix - 1 + iy * gridsz]->dist[i] = dist;
													break;
												}
											}
										}
									}
									if (ix < gridsz - 1) {
										if (e->room->grid->waypoints[ix + 1 + iy * gridsz] != nullptr) {
											dist = EntityDistance(e->room->grid->waypoints[ix + iy * gridsz]->obj, e->room->grid->waypoints[ix + 1 + iy * gridsz]->obj);
											for (i = 0; i <= 3; i++) {
												if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + 1 + iy * gridsz]) {
													break;
												} else if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == nullptr) {
													e->room->grid->waypoints[ix + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + 1 + iy * gridsz];
													e->room->grid->waypoints[ix + iy * gridsz]->dist[i] = dist;
													break;
												}
											}
											for (i = 0; i <= 3; i++) {
												if (e->room->grid->waypoints[ix + 1 + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + iy * gridsz]) {
													break;
												} else if (e->room->grid->waypoints[ix + 1 + iy * gridsz]->connected[i] == nullptr) {
													e->room->grid->waypoints[ix + 1 + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + iy * gridsz];
													e->room->grid->waypoints[ix + 1 + iy * gridsz]->dist[i] = dist;
													break;
												}
											}
										}
									}
								}
							}
						}

						for (i = 0; i <= 6; i++) {
							e->room->grid->Meshes[i] = Meshes[i];
							// FreeEntity Meshes[i]
						}

						PositionEntity(e->room->Objects[0], e->room->x + float(firstX) * 2.0f, 8.0f, e->room->z + float(firstY) * 2.0f, 1);
						PositionEntity(e->room->Objects[1], e->room->x + float(lastX) * 2.0f, 8.0f, e->room->z + float(lastY) * 2.0f, 1);

					} else if (e->room->grid->Meshes[0] == 0) {
						// place the tunnels
						for (i = 0; i <= 6; i++) {
							//		Select True
							//			Case i=2
							//				tempStr="2c"
							//			Case i>2
							//				tempStr=Str(i)
							//			Default
							//				tempStr=Str(i+1)
							//		End Select
							Meshes[i] = CopyEntity(OBJTunnel(i));
							DebugLog(bbStr(i));
							HideEntity(Meshes[i]);
						}
						//	Meshes[5]=CopyEntity(OBJTunnel(5))
						//	HideEntity Meshes[5]
						//	Meshes[6]=CopyEntity(OBJTunnel(6))
						//	HideEntity Meshes[6]

						//	For i=0 To 4
						//		Select True
						//			Case i=2
						//				tempStr="2c"
						//			Case i>2
						//				tempStr=Str(i)
						//			Default
						//				tempStr=Str(i+1)
						//		End Select
						//		Meshes[i]=LoadRMesh("GFX\map\mt"+tempStr+".rmesh",Null)
						//		DebugLog i
						//		HideEntity Meshes[i]
						//	Next
						//
						//	Meshes[5]=LoadRMesh("GFX\map\mt_elevator.rmesh",Null)
						//	HideEntity Meshes[5]
						//	Meshes[6]=LoadRMesh("GFX\map\mt_generator.rmesh",Null)
						//	HideEntity Meshes[6]

						FreeTextureCache();

						tempInt = 0;

						for (iy = 0; iy <= gridsz - 1; iy++) {
							for (ix = 0; ix <= gridsz - 1; ix++) {
								if (e->room->grid->grid[ix + iy * gridsz] > 0) {
									switch (e->room->grid->grid[ix + iy * gridsz]) {
										case 1:
										case 7: {
											tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz] - 1]);
											break;
										}
										case 2: {
											if (e->room->grid->grid[ix + 1 + iy * gridsz] > 0 && e->room->grid->grid[ix - 1 + iy * gridsz] > 0) { // horizontal
												tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz] - 1]);
												AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 368.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);
											} else if (e->room->grid->grid[ix + (iy + 1) * gridsz] > 0 && e->room->grid->grid[ix + (iy - 1) * gridsz] > 0) { // vertical
												tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz] - 1]);
												AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 368.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);
											} else {
												tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz]]);
												AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 412.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);
											}
											break;
										}
										case 3:
										case 4: {
											tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz]]);
											break;
										}
										case 5:
										case 6: {
											tempInt = CopyEntity(Meshes[5]);
											break;
										}
									}

									ScaleEntity(tempInt, RoomScale, RoomScale, RoomScale, 1);

									RotateEntity(tempInt, 0.0f, float(e->room->grid->angles[ix + iy * gridsz]) * 90.0f, 0.0f);
									PositionEntity(tempInt, e->room->x + float(ix) * 2.0f, 8.0f, e->room->z + float(iy) * 2.0f, 1);

									switch (e->room->grid->grid[ix + iy * gridsz]) {
										case 1:
										case 5:
										case 6: {
											AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 368.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);
											break;
										}
										case 3:
										case 4: {
											AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 412.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);
											break;
										}
										case 7: {
											AddLight(nullptr, e->room->x + float(ix) * 2.0f - Sin(EntityYaw(tempInt, 1)) * 504.0f * RoomScale + Cos(EntityYaw(tempInt, 1)) * 16.0f * RoomScale, 8.0f + 396.0f * RoomScale, e->room->z + float(iy) * 2.0f + Cos(EntityYaw(tempInt, 1)) * 504.0f * RoomScale + Sin(EntityYaw(tempInt, 1)) * 16.0f * RoomScale, 2, 500.0f * RoomScale, 255, 200, 200);
											break;
										}
									}

									if (e->room->grid->grid[ix + iy * gridsz] == 6 || e->room->grid->grid[ix + iy * gridsz] == 5) {
										dr = CreateDoor(e->room->zone, e->room->x + float(ix) * 2.0f + Cos(EntityYaw(tempInt, 1)) * 240.0f * RoomScale, 8.0f, e->room->z + float(iy) * 2.0f + Sin(EntityYaw(tempInt, 1)) * 240.0f * RoomScale, EntityYaw(tempInt, 1) + 90.0f, nullptr, 0, 3, 0, "");

										AddLight(nullptr, e->room->x + float(ix) * 2.0f + Cos(EntityYaw(tempInt, 1)) * 555.0f * RoomScale, 8.0f + 469.0f * RoomScale, e->room->z + float(iy) * 2.0f + Sin(EntityYaw(tempInt, 1)) * 555.0f * RoomScale, 2, 600.0f * RoomScale, 255, 255, 255);

										PositionEntity(dr->buttons[0], EntityX(dr->buttons[0], 1) + Cos(EntityYaw(tempInt, 1)) * 0.05f, EntityY(dr->buttons[0], 1) + 0.0f, EntityZ(dr->buttons[0], 1) + Sin(EntityYaw(tempInt, 1)) * 0.05f, 1);
										tempInt2 = CreatePivot();
										RotateEntity(tempInt2, 0.0f, EntityYaw(tempInt, 1) + 180.0f, 0.0f, 1);
										PositionEntity(tempInt2, e->room->x + float(ix) * 2.0f + Cos(EntityYaw(tempInt, 1)) * 552.0f * RoomScale, 8.0f + 240.0f * RoomScale, e->room->z + float(iy) * 2.0f + Sin(EntityYaw(tempInt, 1)) * 552.0f * RoomScale);
										if (e->room->grid->grid[ix + iy * gridsz] == 6) {
											if (e->room->RoomDoors[1] == nullptr) {
												dr->open = !e->room->RoomDoors[0]->open;
												e->room->RoomDoors[1] = dr;
											} else {
												RemoveDoor(dr);
											}
											if (e->room->Objects[3] == 0) {
												e->room->Objects[3] = tempInt2;
												PositionEntity(e->room->Objects[1], e->room->x + float(ix) * 2.0f, 8.0f, e->room->z + float(iy) * 2.0f, 1);
											} else {
												FreeEntity(tempInt2);
											}
										} else {
											if (e->room->RoomDoors[3] == nullptr) {
												dr->open = !e->room->RoomDoors[2]->open;
												e->room->RoomDoors[3] = dr;
											} else {
												RemoveDoor(dr);
											}
											if (e->room->Objects[5] == 0) {
												e->room->Objects[5] = tempInt2;
												PositionEntity(e->room->Objects[0], e->room->x + float(ix) * 2.0f, 8.0f, e->room->z + float(iy) * 2.0f, 1);
											} else {
												FreeEntity(tempInt2);
											}
										}
									}

									e->room->grid->Entities[ix + iy * gridsz] = tempInt;

									wayp = CreateWaypoint(e->room->x + float(ix) * 2.0f, 8.2f, e->room->z + float(iy) * 2.0f, nullptr, e->room);

									e->room->grid->waypoints[ix + iy * gridsz] = wayp;

									if (iy < gridsz - 1) {
										if (e->room->grid->waypoints[ix + (iy + 1) * gridsz] != nullptr) {
											dist = EntityDistance(e->room->grid->waypoints[ix + iy * gridsz]->obj, e->room->grid->waypoints[ix + (iy + 1) * gridsz]->obj);
											for (i = 0; i <= 3; i++) {
												if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + (iy + 1) * gridsz]) {
													break;
												} else if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == nullptr) {
													e->room->grid->waypoints[ix + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + (iy + 1) * gridsz];
													e->room->grid->waypoints[ix + iy * gridsz]->dist[i] = dist;
													break;
												}
											}
											for (i = 0; i <= 3; i++) {
												if (e->room->grid->waypoints[ix + (iy + 1) * gridsz]->connected[i] == e->room->grid->waypoints[ix + iy * gridsz]) {
													break;
												} else if (e->room->grid->waypoints[ix + (iy + 1) * gridsz]->connected[i] == nullptr) {
													e->room->grid->waypoints[ix + (iy + 1) * gridsz]->connected[i] = e->room->grid->waypoints[ix + iy * gridsz];
													e->room->grid->waypoints[ix + (iy + 1) * gridsz]->dist[i] = dist;
													break;
												}
											}
										}
									}
									if (iy > 0) {
										if (e->room->grid->waypoints[ix + (iy - 1) * gridsz] != nullptr) {
											dist = EntityDistance(e->room->grid->waypoints[ix + iy * gridsz]->obj, e->room->grid->waypoints[ix + (iy - 1) * gridsz]->obj);
											for (i = 0; i <= 3; i++) {
												if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + (iy - 1) * gridsz]) {
													break;
												} else if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == nullptr) {
													e->room->grid->waypoints[ix + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + (iy - 1) * gridsz];
													e->room->grid->waypoints[ix + iy * gridsz]->dist[i] = dist;
													break;
												}
											}
											for (i = 0; i <= 3; i++) {
												if (e->room->grid->waypoints[ix + (iy - 1) * gridsz]->connected[i] == e->room->grid->waypoints[ix + iy * gridsz]) {
													break;
												} else if (e->room->grid->waypoints[ix + (iy - 1) * gridsz]->connected[i] == nullptr) {
													e->room->grid->waypoints[ix + (iy - 1) * gridsz]->connected[i] = e->room->grid->waypoints[ix + iy * gridsz];
													e->room->grid->waypoints[ix + (iy - 1) * gridsz]->dist[i] = dist;
													break;
												}
											}
										}
									}
									if (ix > 0) {
										if (e->room->grid->waypoints[ix - 1 + iy * gridsz] != nullptr) {
											dist = EntityDistance(e->room->grid->waypoints[ix + iy * gridsz]->obj, e->room->grid->waypoints[ix - 1 + iy * gridsz]->obj);
											for (i = 0; i <= 3; i++) {
												if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix - 1 + iy * gridsz]) {
													break;
												} else if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == nullptr) {
													e->room->grid->waypoints[ix + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix - 1 + iy * gridsz];
													e->room->grid->waypoints[ix + iy * gridsz]->dist[i] = dist;
													break;
												}
											}
											for (i = 0; i <= 3; i++) {
												if (e->room->grid->waypoints[ix - 1 + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + iy * gridsz]) {
													break;
												} else if (e->room->grid->waypoints[ix - 1 + iy * gridsz]->connected[i] == nullptr) {
													e->room->grid->waypoints[ix - 1 + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + iy * gridsz];
													e->room->grid->waypoints[ix - 1 + iy * gridsz]->dist[i] = dist;
													break;
												}
											}
										}
									}
									if (ix < gridsz - 1) {
										if (e->room->grid->waypoints[ix + 1 + iy * gridsz] != nullptr) {
											dist = EntityDistance(e->room->grid->waypoints[ix + iy * gridsz]->obj, e->room->grid->waypoints[ix + 1 + iy * gridsz]->obj);
											for (i = 0; i <= 3; i++) {
												if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + 1 + iy * gridsz]) {
													break;
												} else if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == nullptr) {
													e->room->grid->waypoints[ix + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + 1 + iy * gridsz];
													e->room->grid->waypoints[ix + iy * gridsz]->dist[i] = dist;
													break;
												}
											}
											for (i = 0; i <= 3; i++) {
												if (e->room->grid->waypoints[ix + 1 + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + iy * gridsz]) {
													break;
												} else if (e->room->grid->waypoints[ix + 1 + iy * gridsz]->connected[i] == nullptr) {
													e->room->grid->waypoints[ix + 1 + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + iy * gridsz];
													e->room->grid->waypoints[ix + 1 + iy * gridsz]->dist[i] = dist;
													break;
												}
											}
										}
									}
								}
							}
						}

						for (i = 0; i <= 6; i++) {
							e->room->grid->Meshes[i] = Meshes[i];
						}

						SeedRnd(oldSeed);

						for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
							if ((EntityY(it->collider, 1) >= 8.0f) & (EntityY(it->collider, 1) <= 12.0f)) {
								DebugLog(it->name + " is within Y limits");
								if ((EntityX(it->collider, 1) >= e->room->x - 6.0f) & (EntityX(it->collider, 1) <= e->room->x + 2.0f * float(gridsz) + 6.0f)) {
									DebugLog("and within X limits");
								}
								if ((EntityZ(it->collider, 1) >= e->room->z - 6.0f) & (EntityZ(it->collider, 1) <= e->room->z + 2.0f * float(gridsz) + 6.0f)) {
									DebugLog("and within Z limits");
								}
							}

							if ((EntityY(it->collider, 1) >= 8.0f) & (EntityY(it->collider, 1) <= 12.0f) & int(EntityX(it->collider, 1) >= e->room->x - 6.0f) & int(EntityX(it->collider, 1) <= e->room->x + 2.0f * float(gridsz) + 6.0f) & int(EntityZ(it->collider, 1) >= e->room->z - 6.0f) & int(EntityZ(it->collider, 1) <= e->room->z + 2.0f * float(gridsz) + 6.0f)) {
								DebugLog(it->name);
								TranslateEntity(it->collider, 0.0f, 0.3f, 0.0f, 1);
								ResetEntity(it->collider);
							}
						}
					}
					// [End Block]

					if (EntityY(Collider, 1) > 4.0f) {
						for (iy = 0; iy <= gridsz - 1; iy++) {
							for (ix = 0; ix <= gridsz - 1; ix++) {
								if (e->room->grid->Entities[ix + iy * gridsz] != 0) {
									ShowEntity(e->room->grid->Entities[ix + iy * gridsz]);
								}
							}
						}

						for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
							if (r != e->room) {
								HideEntity(r->obj);
							}
						}
						EntityAlpha(GetChild(e->room->obj, 2), 0.0f);

						ShouldPlay = 7;

						if (bbEq(e->EventState, 0.0f)) {
							if (EntityDistance(Collider, e->room->Objects[0]) < EntityDistance(Collider, e->room->Objects[1])) {
								temp = 0;
							} else {
								temp = 1;
							}
							e->EventState = 2.0f;

							if (!Contained106) {
								de = CreateDecal(0, EntityX(e->room->Objects[temp], 1), EntityY(e->room->Objects[temp], 1) + 0.05f, EntityZ(e->room->Objects[temp], 1), 90.0f, float(Rand(360)), 0.0f);
								de->Size = 0.05f;
								de->SizeChange = 0.001f;
								EntityAlpha(de->obj, 0.8f);
								UpdateDecals();

								DebugLog("updateevents collider: " + bbStr(EntityY(Collider, 1)));
								PositionEntity(Curr106->Collider, EntityX(e->room->Objects[temp], 1), EntityY(Collider, 1) - 3.0f, EntityZ(e->room->Objects[temp], 1));
								SetAnimTime(Curr106->obj, 110.0f);
								Curr106->State = -0.1f;
								Curr106->PrevY = EntityY(Collider);
							}

							for (i = 0; i <= 1; i++) {
								bbRef<WayPoints> spawnPoint = nullptr;
								for (x = float(i) * (float(gridsz * gridsz) / 5.0f); x <= float(gridsz * gridsz - 1); x += 1.0f) {
									DebugLog("spawn 966 X: " + bbStr(x));
									if (Rand(2) == 1 && e->room->grid->waypoints[bbInt(x)] != nullptr) {
										spawnPoint = e->room->grid->waypoints[bbInt(x)];
										x = float(gridsz * gridsz);
									}
								}
								if (spawnPoint != nullptr) {
									e->room->NPC[i] = CreateNPC(NPCtype966, EntityX(spawnPoint->obj, 1), EntityY(spawnPoint->obj, 1), EntityZ(spawnPoint->obj, 1));
								}
							}
						}
					} else {
						for (iy = 0; iy <= gridsz - 1; iy++) {
							for (ix = 0; ix <= gridsz - 1; ix++) {
								if (e->room->grid->Entities[ix + iy * gridsz] != 0) {
									HideEntity(e->room->grid->Entities[ix + iy * gridsz]);
								}
							}
						}
					} // entityy(collider) >4

					e->EventState2 = UpdateElevators(e->EventState2, e->room->RoomDoors[0], e->room->RoomDoors[1], e->room->Objects[2], e->room->Objects[3], e, 0);
					e->EventState3 = UpdateElevators(e->EventState3, e->room->RoomDoors[2], e->room->RoomDoors[3], e->room->Objects[4], e->room->Objects[5], e, 0);
				} else {
					if (e->room->grid != nullptr) {
						if (e->room->grid->Meshes[0] != 0) {
							for (iy = 0; iy <= gridsz - 1; iy++) {
								for (ix = 0; ix <= gridsz - 1; ix++) {
									if (e->room->grid->Entities[ix + iy * gridsz] != 0) {
										HideEntity(e->room->grid->Entities[ix + iy * gridsz]);
									}
								}
							}
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2pipes106") {
				// [Block]
				if (!Contained106) {
					if (bbEq(e->EventState, 0.0f)) {
						if (PlayerRoom == e->room) e->EventState = 1.0f;
					} else {
						e->EventState += FPSfactor * 0.7f;
						// 0-50 = walk to the middle
						// 50-200 = look around
						// 200-250 = leave
						if (e->EventState < 50.0f) {
							Curr106->Idle = 1.0f;
							PositionEntity(Curr106->Collider, EntityX(e->room->Objects[0], 1), EntityY(Collider) - 0.15f, EntityZ(e->room->Objects[0], 1));
							PointEntity(Curr106->Collider, e->room->Objects[1]);
							MoveEntity(Curr106->Collider, 0.0f, 0.0f, EntityDistance(e->room->Objects[0], e->room->Objects[1]) * 0.5f * (e->EventState / 50.0f));
							AnimateNPC(Curr106, 284.0f, 333.0f, 0.02f * 35.0f);
						} else if (e->EventState < 200.0f) {
							Curr106->Idle = 1.0f;
							AnimateNPC(Curr106, 334.0f, 494.0f, 0.2f);

							PositionEntity(Curr106->Collider, (EntityX(e->room->Objects[0], 1) + EntityX(e->room->Objects[1], 1)) / 2.0f, EntityY(Collider) - 0.15f, (EntityZ(e->room->Objects[0], 1) + EntityZ(e->room->Objects[1], 1)) / 2.0f);
							// MoveEntity(Curr106\Collider, 0, 0, EntityDistance(e\room\Objects[0], e\room\Objects[1])*0.5)
							RotateEntity(Curr106->Collider, 0.0f, CurveValue(e->EventState, EntityYaw(Curr106->Collider), 30.0f), 0.0f, 1);
							if (EntityDistance(Curr106->Collider, Collider) < 4.0f) {
								pvt = CreatePivot();
								PositionEntity(pvt, EntityX(Curr106->Collider), EntityY(Curr106->Collider), EntityZ(Curr106->Collider));
								PointEntity(pvt, Collider);
								if (WrapAngle(EntityYaw(pvt) - EntityYaw(Curr106->Collider)) < 80.0f) {
									Curr106->State = -11.0f;
									Curr106->Idle = 0.0f;
									PlaySound_Strict(HorrorSFX(10));
									e->EventState = 260.0f;
								}
								FreeEntity(pvt);
							}
						} else if (e->EventState < 250.0f) {
							Curr106->Idle = 1.0f;
							PositionEntity(Curr106->Collider, EntityX(e->room->Objects[0], 1), EntityY(Collider) - 0.15f, EntityZ(e->room->Objects[0], 1));
							PointEntity(Curr106->Collider, e->room->Objects[1]);
							// 200-250     (- 150)      50-100
							MoveEntity(Curr106->Collider, 0.0f, 0.0f, EntityDistance(e->room->Objects[0], e->room->Objects[1]) * ((e->EventState - 150.0f) / 100.0f));
							AnimateNPC(Curr106, 284.0f, 333.0f, 0.02f * 35.0f);
						}
						ResetEntity(Curr106->Collider);

						PositionEntity(Curr106->obj, EntityX(Curr106->Collider), EntityY(Curr106->Collider) - 0.15f, EntityZ(Curr106->Collider));
						RotateEntity(Curr106->obj, 0.0f, EntityYaw(Curr106->Collider), 0.0f);

						// PositionEntity(Curr106\Collider, EntityX(Curr106\Collider), EntityY(Collider) - 0.20, EntityZ(Curr106\Collider))

						if (e->EventState / 250.0f > 0.3f && (e->EventState - FPSfactor * 0.7f) / 250.0f <= 0.3f) {
							e->SoundCHN = PlaySound_Strict(HorrorSFX(6));
							BlurTimer = 800.0f;
							d = CreateDecal(0, EntityX(e->room->Objects[2], 1), EntityY(e->room->Objects[2], 1), EntityZ(e->room->Objects[2], 1), 0.0f, float(e->room->angle - 90), Rnd(360.0f)); // 90, Rnd(360), 0
							d->Timer = 90000.0f;
							d->Alpha = 0.01f;
							d->AlphaChange = 0.005f;
							d->Size = 0.1f;
							d->SizeChange = 0.003f;
						}

						if (e->EventState / 250.0f > 0.65f && (e->EventState - FPSfactor * 0.7f) / 250.0f <= 0.65f) {
							d = CreateDecal(0, EntityX(e->room->Objects[3], 1), EntityY(e->room->Objects[3], 1), EntityZ(e->room->Objects[3], 1), 0.0f, float(e->room->angle + 90), Rnd(360.0f));
							d->Timer = 90000.0f;
							d->Alpha = 0.01f;
							d->AlphaChange = 0.005f;
							d->Size = 0.1f;
							d->SizeChange = 0.003f;
						}

						if (e->EventState > 250.0f) {
							Curr106->Idle = 0.0f;
							RemoveEvent(e);
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2pit106") {
				// [Block]
				if (!Contained106 && Curr106->State > 0.0f) {
					if (bbEq(e->EventState, 0.0f)) {
						if (PlayerRoom == e->room) e->EventState = 1.0f;
					} else {
						e->EventState += 1.0f;
						PositionEntity(Curr106->Collider, EntityX(e->room->Objects[7], 1), EntityY(e->room->Objects[7], 1), EntityZ(e->room->Objects[7], 1));
						ResetEntity(Curr106->Collider);

						PointEntity(Curr106->Collider, Camera);
						TurnEntity(Curr106->Collider, 0.0f, Sin(float(MilliSecs2() / 20)) * 6.0f, 0.0f, 1);
						MoveEntity(Curr106->Collider, 0.0f, 0.0f, Sin(float(MilliSecs2() / 15)) * 0.06f);
						PositionEntity(Curr106->obj, EntityX(Curr106->Collider), EntityY(Curr106->Collider) - 0.15f, EntityZ(Curr106->Collider));

						RotateEntity(Curr106->obj, 0.0f, EntityYaw(Curr106->Collider), 0.0f);
						Curr106->Idle = 1.0f;
						AnimateNPC(Curr106, 334.0f, 494.0f, 0.3f);
						if (e->EventState > 800.0f) {
							if (BlinkTimer < -5.0f) {
								Curr106->Idle = 0.0f;
								RemoveEvent(e);
							}
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2pit") {
				// [Block]
				if (bbEq(Curr173->Idle, 0.0f)) {
					if (e->room->dist < 8.0f && e->room->dist > 0.0f) {
						if (!EntityVisible(Curr173->Collider, Camera) & !EntityVisible(e->room->Objects[6], Camera)) {
							PositionEntity(Curr173->Collider, EntityX(e->room->Objects[6], 1), 0.5f, EntityZ(e->room->Objects[6], 1));
							ResetEntity(Curr173->Collider);
							RemoveEvent(e);
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room3pitduck") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (e->room->Objects[2] == 0) {
						e->room->Objects[2] = LoadMesh_Strict("GFX\\npcs\\duck_low_res.b3d");
						ScaleEntity(e->room->Objects[2], 0.07f, 0.07f, 0.07f);
						tex = LoadTexture_Strict("GFX\\npcs\\duck1.png");
						EntityTexture(e->room->Objects[2], tex);
						FreeTexture(tex);
						PositionEntity(e->room->Objects[2], EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1));
						PointEntity(e->room->Objects[2], e->room->obj);
						RotateEntity(e->room->Objects[2], 0.0f, EntityYaw(e->room->Objects[2], 1), 0.0f, 1);

						LoadEventSound(e, "SFX\\SCP\\Joke\\Saxophone.ogg");
					} else {
						if (EntityInView(e->room->Objects[2], Camera) == 0) {
							e->EventState += FPSfactor;
							if (Rand(200) == 1 && e->EventState > 300.0f) {
								e->EventState = 0.0f;
								e->SoundCHN = PlaySound2(e->Sound, Camera, e->room->Objects[2], 6.0f);
							}
						} else {
							if (e->SoundCHN != 0) {
								if (ChannelPlaying(e->SoundCHN)) StopChannel(e->SoundCHN);
							}
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room3pit1048") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (e->room->Objects[2] == 0) {
						e->room->Objects[2] = LoadAnimMesh_Strict("GFX\\npcs\\scp-1048pp.b3d");
						ScaleEntity(e->room->Objects[2], 0.05f, 0.05f, 0.05f);
						SetAnimTime(e->room->Objects[2], 414.0f);

						std::string imgPath = "GFX\\items\\1048\\1048_" + bbStr(Rand(1, 20)) + ".jpg";

						for (itt = bbFirst<ItemTemplates>(); itt != nullptr; itt = bbAfter(itt)) {
							if (itt->name == "Drawing") {
								if (itt->img != 0) FreeImage(itt->img);
								itt->img = LoadImage_Strict(imgPath);
								MaskImage(itt->img, 255, 0, 255);
								itt->imgpath = imgPath;

								break;
							}
						}

						tex = LoadTexture_Strict(imgPath);
						int brush = LoadBrush_Strict(imgPath, 1);

						for (i = 1; i <= CountSurfaces(e->room->Objects[2]); i++) {
							sf = GetSurface(e->room->Objects[2], i);
							b = GetSurfaceBrush(sf);
							t = GetBrushTexture(b, 0);
							texname = StripPath(TextureName(t));
							DebugLog("texname: " + texname);
							if (Lower(texname) == "1048_1.jpg") {
								PaintSurface(sf, brush);
							}
							// MAV???
							// If texname<>"" Then FreeTexture t
							FreeBrush(b);
						}

						FreeTexture(tex);
						FreeBrush(brush);

						PositionEntity(e->room->Objects[2], EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1));

						// e\Sound = LoadSound_Strict("SFX\SCP\Joke\Saxophone.ogg")
					} else {
						PointEntity(e->room->Objects[2], Collider);
						RotateEntity(e->room->Objects[2], -90.0f, EntityYaw(e->room->Objects[2], 1), 0.0f, 1);

						if (bbEq(e->EventState, 0.0f)) {
							if (EntityDistance(Collider, e->room->Objects[2]) < 3.0f) {
								if (EntityInView(e->room->Objects[2], Camera)) {
									e->EventState = 1.0f;
									GiveAchievement(Achv1048);
								}
							}
						} else if (bbEq(e->EventState, 1.0f)) {
							Animate2(e->room->Objects[2], AnimTime(e->room->Objects[2]), 1, 205, 0.5f, 0);
							if (bbEq(AnimTime(e->room->Objects[2]), 205.0f)) e->EventState = 2.0f;
						} else if (bbEq(e->EventState, 2.0f)) {
							Animate2(e->room->Objects[2], AnimTime(e->room->Objects[2]), 205, 353, 1.0f);
							if (EntityDistance(Collider, e->room->Objects[2]) < 1.5f) {
								DrawHandIcon = 1;

								if (MouseHit1) {
									if (ItemAmount >= MaxItemAmount) {
										Msg = "You cannot carry any more items.";
										MsgTimer = 350.0f;
									} else {
										SelectedItem = CreateItem("Drawing", "paper", 0.0f, 0.0f, 0.0f);
										EntityType(SelectedItem->collider, HIT_ITEM);

										PickItem(SelectedItem);

										FreeEntity(e->room->Objects[2]);
										e->room->Objects[2] = 0;

										e->EventState = 3.0f;
										RemoveEvent(e);
									}
								}
							}
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2poffices2") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (bbEq(e->EventState, 0.0f)) {
						if (e->room->RoomDoors[0]->open == 1) {
							if (bbEq(e->room->RoomDoors[0]->openstate, 180.0f)) {
								e->EventState = 1.0f;
								PlaySound_Strict(HorrorSFX(5));
							}
						} else {
							if (int(EntityDistance(Collider, e->room->RoomDoors[0]->obj) < 1.5f) & RemoteDoorOn) {
								e->room->RoomDoors[0]->open = 1;
							}
						}
					} else {
						if (EntityDistance(e->room->Objects[0], Collider) < 2.0f) {
							HeartBeatVolume = CurveValue(0.5f, HeartBeatVolume, 5.0f);
							HeartBeatRate = CurveValue(120.0f, HeartBeatRate, 150.0f);
							e->SoundCHN = LoopSound2(OldManSFX(4), e->SoundCHN, Camera, e->room->obj, 5.0f, 0.3f);
							Curr106->State -= FPSfactor * 3.0f;
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2servers") {
				// [Block]
				if (bbEq(e->EventState, 0.0f)) {
					if (PlayerRoom == e->room) {
						// close the doors when the player enters the room
						UseDoor(e->room->RoomDoors[0], 0);
						e->room->RoomDoors[0]->locked = 1;
						UseDoor(e->room->RoomDoors[1], 0);
						e->room->RoomDoors[1]->locked = 1;

						if (Curr096 == nullptr) {
							Curr096 = CreateNPC(NPCtype096, EntityX(e->room->Objects[6], 1), EntityY(e->room->Objects[6], 1) + 0.1f, EntityZ(e->room->Objects[6], 1));
						} else {
							PositionEntity(Curr096->Collider, EntityX(e->room->Objects[6], 1), EntityY(e->room->Objects[6], 1) + 0.1f, EntityZ(e->room->Objects[6], 1), 1);
						}

						RotateEntity(Curr096->Collider, 0.0f, float(e->room->angle + 270), 0.0f, 1);
						ResetEntity(Curr096->Collider);
						Curr096->State = 6.0f;
						Curr096->State2 = 700.0f;

						LoadEventSound(e, "SFX\\Character\\Guard\\096ServerRoom1.ogg");
						e->SoundCHN = PlaySound_Strict(e->Sound);

						e->room->NPC[0] = CreateNPC(NPCtypeGuard, EntityX(e->room->Objects[7], 1), EntityY(e->room->Objects[7], 1), EntityZ(e->room->Objects[7], 1));

						GiveAchievement(Achv096);

						e->EventState = 1.0f;
					}
				} else if (e->EventState < 3150.0f) {
					if (Rand(200) < 5 && PlayerRoom == e->room) {
						LightBlink = Rnd(1.0f, 2.0f);
						if (Rand(5) == 1) {
							float tmp5 = Rnd(0.1f, 0.3f);
							PlaySound2(IntroSFX(Rand(10, 12)), Camera, e->room->obj, 8.0f, tmp5);
						}
					}

					e->EventState = Min(e->EventState + FPSfactor, 3010.0f);

					if (e->room->NPC[0] != nullptr) {
						// [Block]
						//						If e\EventState < 70*13 Then
						//
						//							If e\EventState > 70*8 Then
						//								Curr096\State=Min(Max(2,Curr096\State),3)
						//								Curr096\State2=70*10
						//							Else
						//								Curr096\State = 5
						//								PointEntity Curr096\Collider, e\room\Objects[9]
						//								RotateEntity Curr096\Collider, 0, EntityYaw(Curr096\Collider,True),0,True
						//								If EntityDistance(Curr096\Collider, e\room\Objects[8])<2.4 Then
						//									Curr096\State2 = 0
						//								Else
						//									Curr096\State2 = 1001
						//								EndIf
						//							EndIf
						//
						//							e\room\NPC[0]\State=13
						//							;SetAnimTime e\room\NPC[0]\obj, 115
						//							PointEntity e\room\NPC[0]\Collider, Curr096\Collider
						//						ElseIf e\EventState-FPSfactor =< 70*15 Then ;walk to the doorway
						//							If e\EventState > 70*15 Then
						//								e\room\NPC[0]\State=14
						//								;e\room\NPC[0]\PathStatus = FindPath(e\room\NPC[0], EntityX(e\room\Objects[8],True),0.5,EntityZ(e\room\Objects[8],True))
						//								e\room\NPC[0]\PathStatus = FindPath(e\room\NPC[0], EntityX(Curr096\Collider,True),0.4,EntityZ(Curr096\Collider,True))
						//								e\room\NPC[0]\PathTimer=300
						//							EndIf
						//						ElseIf e\EventState<70*20 Then
						//							If e\room\NPC[0]\PathStatus=0 Then
						//								e\room\RoomDoors[2]\open = False
						//
						//								e\room\NPC[0]\State=13
						//								;SetAnimTime e\room\NPC[0]\obj, 115
						//								PointEntity e\room\NPC[0]\obj, Curr096\Collider
						//								RotateEntity (e\room\NPC[0]\Collider, 0, CurveAngle(EntityYaw(e\room\NPC[0]\obj),EntityYaw(e\room\NPC[0]\Collider),30),0)
						//
						//							EndIf
						//						Else ;start walking away
						//
						//							If Curr096\State = 4 Then ;shoot at 096 when it starts attacking
						//								Curr096\LastSeen=1
						//
						//								e\room\NPC[0]\State = 2
						//								PointEntity e\room\NPC[0]\obj, Curr096\Collider
						//								RotateEntity (e\room\NPC[0]\Collider, 0, CurveAngle(EntityYaw(e\room\NPC[0]\obj),EntityYaw(e\room\NPC[0]\Collider),30),0)
						//								If PlayerRoom = e\room Then LightBlink = (e\room\NPC[0]\Reload)+Rnd(0.5,2.0)
						//								Curr096\Target = e\room\NPC[0]
						//							Else
						//								If e\EventState>70*22 Then Curr096\State = 4
						//								If e\room\NPC[0]\State=13 Then
						//									e\room\NPC[0]\State=14
						//									e\room\NPC[0]\PathStatus = FindPath(e\room\NPC[0], EntityX(e\room\obj,True),0.4,EntityZ(e\room\obj,True))
						//									e\room\NPC[0]\PathTimer=300
						//									e\room\NPC[0]\Speed = e\room\NPC[0]\Speed*1.8 ;Making the guard walking a bit faster
						//								EndIf
						//							EndIf
						//						EndIf
						//
						//						Curr096\Target = e\room\NPC[0]
						//						If AnimTime(Curr096\obj)>25 And AnimTime(Curr096\obj)<150 Then
						//							FreeSound_Strict e\Sound : e\Sound = 0
						//							e\Sound=LoadSound_Strict("SFX\Character\Guard\096ServerRoom2.ogg")
						//							e\SoundCHN=PlaySound_Strict(e\Sound)
						//
						//							Curr096\CurrSpeed = 0
						//
						//							For i = 0 To 6
						//								If e\room\angle = 0 Or e\room\angle = 180 Then
						//									de.Decals = CreateDecal(Rand(2,3), e\room\x-Rnd(197,199)*Cos(e\room\angle)*RoomScale, 1.0, e\room\z+(140.0*(i-3))*RoomScale,0,e\room\angle+90,Rnd(360))
						//									de\size = Rnd(0.8,0.85) : de\sizechange = 0.001
						//									de.Decals = CreateDecal(Rand(2,3), e\room\x-Rnd(197,199)*Cos(e\room\angle)*RoomScale, 1.0, e\room\z+(140.0*(i-3))*RoomScale,0,e\room\angle-90,Rnd(360))
						//									de\size = Rnd(0.8,0.85) : de\sizechange = 0.001
						//								Else
						//									de.Decals = CreateDecal(Rand(2,3), e\room\x+(140.0*(i-3))*RoomScale, 1.0, e\room\z-Rnd(197,199)*Sin(e\room\angle)*RoomScale-Rnd(0.001,0.003),0,e\room\angle+90,Rnd(360))
						//									de\size = Rnd(0.8,0.85) : de\sizechange = 0.001
						//									de.Decals = CreateDecal(Rand(2,3), e\room\x+(140.0*(i-3))*RoomScale, 1.0, e\room\z-Rnd(197,199)*Sin(e\room\angle)*RoomScale-Rnd(0.001,0.003),0,e\room\angle-90,Rnd(360))
						//									de\size = Rnd(0.8,0.85) : de\sizechange = 0.001
						//								EndIf
						//								de.Decals = CreateDecal(Rand(2,3), EntityX(e\room\NPC[0]\Collider)+Rnd(-2,2),Rnd(0.001,0.003),EntityZ(e\room\NPC[0]\Collider)+Rnd(-2,2),90,Rnd(360),0)
						//
						//							Next
						//							de\Size = Rnd(0.5,0.7)
						//							ScaleSprite(de\obj, de\Size,de\Size)
						//
						//							Curr096\State=5
						//
						//							RemoveNPC(e\room\NPC[0])
						//							e\room\NPC[0]=Null
						//
						//						EndIf
						// [End Block]

						Curr096->Target = e->room->NPC[0];

						if (e->EventState < 560.0f) {
							AnimateNPC(Curr096, 472.0f, 520.0f, 0.25f);
							PointEntity(e->room->NPC[0]->Collider, Curr096->Collider);
						} else if (e->EventState >= 560.0f && e->EventState < 700.0f) {
							// Checking at which side the player is
							if (EntityDistance(Collider, e->room->RoomDoors[0]->frameobj) < EntityDistance(Collider, e->room->RoomDoors[1]->frameobj)) {
								AnimateNPC(Curr096, 521.0f, 555.0f, 0.25f, 0);
								if (Curr096->Frame >= 554.5f) {
									e->EventState = 700.0f;
									Curr096->Frame = 677.0f;
									SetNPCFrame(Curr096, Curr096->Frame);
									Curr096->State = 1.0f;
									TurnEntity(Curr096->Collider, 0.0f, 180.0f, 0.0f);
									MoveEntity(Curr096->Collider, 0.0f, 0.0f, 0.3f);
								}
							} else {
								AnimateNPC(Curr096, 556.0f, 590.0f, 0.25f, 0);
								if (Curr096->Frame >= 589.5f) {
									e->EventState = 700.0f;
									Curr096->Frame = 677.0f;
									SetNPCFrame(Curr096, Curr096->Frame);
									Curr096->State = 1.0f;
									TurnEntity(Curr096->Collider, 0.0f, 180.0f, 0.0f);
									MoveEntity(Curr096->Collider, 0.0f, 0.0f, 0.3f);
								}
							}
							PointEntity(e->room->NPC[0]->Collider, Curr096->Collider);
						} else if (e->EventState >= 700.0f && e->EventState < 1400.0f) {
							Curr096->State = Min(Max(1.0f, Curr096->State), 3.0f);
							Curr096->State2 = Max(Curr096->State2, 840.0f);
							if (e->EventState - FPSfactor <= 1050.0f) { // walk to the doorway
								if (e->EventState > 1050.0f) {
									e->room->NPC[0]->State = 14.0f;
									e->room->NPC[0]->PathStatus = FindPath(e->room->NPC[0], EntityX(Curr096->Collider, 1), 0.4f, EntityZ(Curr096->Collider, 1));
									e->room->NPC[0]->PathTimer = 300.0f;
								} else {
									PointEntity(e->room->NPC[0]->Collider, Curr096->Collider);
								}
							}
							// If e\room\NPC[0]\PathStatus=0 Then
							if (EntityVisible(e->room->NPC[0]->Collider, Curr096->Collider)) {
								e->room->RoomDoors[2]->open = 0;
								e->room->NPC[0]->State = 13.0f;
								PointEntity(e->room->NPC[0]->obj, Curr096->Collider);
								RotateEntity(e->room->NPC[0]->Collider, 0.0f, CurveAngle(EntityYaw(e->room->NPC[0]->obj), EntityYaw(e->room->NPC[0]->Collider), 30.0f), 0.0f);
							}
						} else {
							if (bbEq(Curr096->State, 4.0f)) { // shoot at 096 when it starts attacking
								Curr096->LastSeen = 1;
								e->room->NPC[0]->State = 2.0f;
								PointEntity(e->room->NPC[0]->obj, Curr096->Collider);
								RotateEntity(e->room->NPC[0]->Collider, 0.0f, CurveAngle(EntityYaw(e->room->NPC[0]->obj), EntityYaw(e->room->NPC[0]->Collider), 30.0f), 0.0f);
								if (PlayerRoom == e->room) LightBlink = e->room->NPC[0]->Reload + Rnd(0.5f, 2.0f);
								Curr096->Target = e->room->NPC[0];
							} else {
								if (e->EventState > 1540.0f) Curr096->State = 4.0f;
								if (bbEq(e->room->NPC[0]->State, 13.0f)) {
									e->room->NPC[0]->State = 14.0f;
									e->room->NPC[0]->PathStatus = FindPath(e->room->NPC[0], EntityX(e->room->obj, 1), 0.4f, EntityZ(e->room->obj, 1));
									e->room->NPC[0]->PathTimer = 300.0f;
									e->room->NPC[0]->Speed *= 1.8f; // Making the guard walking a bit faster
								}
							}
						}

						if ((AnimTime(Curr096->obj) > 25.0f) & (AnimTime(Curr096->obj) < 150.0f)) {
							FreeSound_Strict(e->Sound);
							e->Sound = 0;
							e->Sound = LoadSound_Strict("SFX\\Character\\Guard\\096ServerRoom2.ogg");
							e->SoundCHN = PlaySound_Strict(e->Sound);

							Curr096->CurrSpeed = 0.0f;

							for (i = 0; i <= 6; i++) {
								if (e->room->angle == 0 || e->room->angle == 180) {
									float tmp6 = Rnd(360.0f);
									float tmp7 = Rnd(197.0f, 199.0f);
									de = CreateDecal(Rand(2, 3), e->room->x - tmp7 * Cos(float(e->room->angle)) * RoomScale, 1.0f, e->room->z + 140.0f * float(i - 3) * RoomScale, 0.0f, float(e->room->angle + 90), tmp6);
									de->Size = Rnd(0.8f, 0.85f);
									de->SizeChange = 0.001f;
									float tmp8 = Rnd(360.0f);
									float tmp9 = Rnd(197.0f, 199.0f);
									de = CreateDecal(Rand(2, 3), e->room->x - tmp9 * Cos(float(e->room->angle)) * RoomScale, 1.0f, e->room->z + 140.0f * float(i - 3) * RoomScale, 0.0f, float(e->room->angle - 90), tmp8);
									de->Size = Rnd(0.8f, 0.85f);
									de->SizeChange = 0.001f;
								} else {
									float tmp10 = Rnd(197.0f, 199.0f);
									float tmp11 = Rnd(0.001f, 0.003f);
									float tmp12 = Rnd(360.0f);
									de = CreateDecal(Rand(2, 3), e->room->x + 140.0f * float(i - 3) * RoomScale, 1.0f, e->room->z - tmp10 * Sin(float(e->room->angle)) * RoomScale - tmp11, 0.0f, float(e->room->angle + 90), tmp12);
									de->Size = Rnd(0.8f, 0.85f);
									de->SizeChange = 0.001f;
									float tmp13 = Rnd(197.0f, 199.0f);
									float tmp14 = Rnd(0.001f, 0.003f);
									float tmp15 = Rnd(360.0f);
									de = CreateDecal(Rand(2, 3), e->room->x + 140.0f * float(i - 3) * RoomScale, 1.0f, e->room->z - tmp13 * Sin(float(e->room->angle)) * RoomScale - tmp14, 0.0f, float(e->room->angle - 90), tmp15);
									de->Size = Rnd(0.8f, 0.85f);
									de->SizeChange = 0.001f;
								}
								float tmp16 = Rnd(-2.0f, 2.0f);
								float tmp17 = Rnd(-2.0f, 2.0f);
								float tmp18 = Rnd(360.0f);
								float tmp19 = Rnd(0.001f, 0.003f);
								de = CreateDecal(Rand(2, 3), EntityX(e->room->NPC[0]->Collider) + tmp16, tmp19, EntityZ(e->room->NPC[0]->Collider) + tmp17, 90.0f, tmp18, 0.0f);
							}
							de->Size = Rnd(0.5f, 0.7f);
							ScaleSprite(de->obj, de->Size, de->Size);

							Curr096->State = 5.0f;
							StopStream_Strict(Curr096->SoundChn);
							Curr096->SoundChn = 0;

							RemoveNPC(e->room->NPC[0]);
							e->room->NPC[0] = nullptr;
						}
					} else {
						if (e->EventState >= 2800.0f && e->EventState - FPSfactor < 2800.0f) { // open them again to let the player in
							e->room->RoomDoors[0]->locked = 0;
							e->room->RoomDoors[1]->locked = 0;
							UseDoor(e->room->RoomDoors[0], 0);
							UseDoor(e->room->RoomDoors[1], 0);
							FreeSound_Strict(e->Sound);
							e->Sound = 0;
							e->room->RoomDoors[0]->locked = 1;
							e->room->RoomDoors[1]->locked = 1;
						}

						if (PlayerRoom == e->room) {
							if (e->SoundCHN != 0) {
								if (ChannelPlaying(e->SoundCHN)) {
									LightBlink = Rnd(0.5f, 6.0f);
									if (Rand(50) == 1) {
										float tmp20 = Rnd(0.1f, 0.3f);
										PlaySound2(IntroSFX(Rand(10, 12)), Camera, e->room->obj, 8.0f, tmp20);
									}
								}
							}

							if (e->room->angle == 0 || e->room->angle == 180) { // lock the player inside
								if (bbAbs(EntityX(Collider) - EntityX(e->room->obj, 1)) > 1.3f) {
									e->EventState = 3500.0f;
									e->Sound = 0;
								}
							} else {
								if (bbAbs(EntityZ(Collider) - EntityZ(e->room->obj, 1)) > 1.3f) {
									e->EventState = 3500.0f;
									e->Sound = 0;
								}
							}
						}
					}

				} else if (PlayerRoom == e->room) {
					temp = UpdateLever(e->room->Objects[1]); // power switch
					x = float(UpdateLever(e->room->Objects[3])); // fuel pump
					z = float(UpdateLever(e->room->Objects[5])); // generator

					// fuel pump on
					if (bbInt(x)) {
						e->EventState2 = Min(1.0f, e->EventState2 + FPSfactor / 350.0f);

						// generator on
						if (bbInt(z)) {
							if (e->Sound2 == 0) LoadEventSound(e, "SFX\\General\\GeneratorOn.ogg", 1);
							e->EventState3 = Min(1.0f, e->EventState3 + FPSfactor / 450.0f);
						} else {
							e->EventState3 = Max(0.0f, e->EventState3 - FPSfactor / 450.0f);
						}
					} else {
						e->EventState2 = Max(0.0f, e->EventState2 - FPSfactor / 350.0f);
						e->EventState3 = Max(0.0f, e->EventState3 - FPSfactor / 450.0f);
					}

					if (e->EventState2 > 0.0f) e->SoundCHN = LoopSound2(RoomAmbience[8], e->SoundCHN, Camera, e->room->Objects[3], 5.0f, e->EventState2 * 0.8f);
					if (e->EventState3 > 0.0f) e->SoundCHN2 = LoopSound2(e->Sound2, e->SoundCHN2, Camera, e->room->Objects[5], 6.0f, e->EventState3);

					if (int(temp == 0) & bbInt(x) & bbInt(z)) {
						e->room->RoomDoors[0]->locked = 0;
						e->room->RoomDoors[1]->locked = 0;
					} else {
						if (Rand(200) < 5) LightBlink = Rnd(0.5f, 1.0f);

						if (e->room->RoomDoors[0]->open) {
							e->room->RoomDoors[0]->locked = 0;
							UseDoor(e->room->RoomDoors[0], 0);
						}
						if (e->room->RoomDoors[1]->open) {
							e->room->RoomDoors[1]->locked = 0;
							UseDoor(e->room->RoomDoors[1], 0);
						}
						e->room->RoomDoors[0]->locked = 1;
						e->room->RoomDoors[1]->locked = 1;
					}
				}

				// [End Block]
				break;
			}
			if (e->EventName == "room2storage") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (e->EventState2 <= 0.0f) {
						e->room->RoomDoors[1]->locked = 0;
						e->room->RoomDoors[4]->locked = 0;

						if ((EntityDistance(Collider, Curr173->obj) < 8.0f) | (EntityDistance(Collider, Curr106->obj) < 8.0f)) {
							e->room->RoomDoors[1]->locked = 1;
							e->room->RoomDoors[4]->locked = 1;
						} else {
							for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
								if (n->NPCtype == NPCtypeMTF) {
									if (!n->IsDead && EntityDistance(Collider, n->Collider) < 8.0f) {
										e->room->RoomDoors[1]->locked = 1;
										e->room->RoomDoors[4]->locked = 1;
										break;
									}
								}
							}
						}
						e->EventState2 = 350.0f;
					} else {
						e->EventState2 -= FPSfactor;
					}

					LightVolume = TempLightVolume * 0.5f;

					TFormPoint(EntityX(Collider), EntityY(Collider), EntityZ(Collider), 0, e->room->obj);

					temp = 0;
					if (TFormedX() > 730.0f) {
						GiveAchievement(Achv970);

						UpdateWorld();
						TFormPoint(EntityX(Collider), EntityY(Collider), EntityZ(Collider), 0, e->room->obj);

						// 1->3, 2->4
						// 3->0, 4->0
						for (i = 1; i <= 2; i++) {
							e->room->RoomDoors[i]->open = e->room->RoomDoors[i + 2]->open;
							e->room->RoomDoors[i]->openstate = e->room->RoomDoors[i + 2]->openstate;
							PositionEntity(e->room->RoomDoors[i]->obj, EntityX(e->room->RoomDoors[i + 2]->obj), EntityY(e->room->RoomDoors[i + 2]->obj), EntityZ(e->room->RoomDoors[i + 2]->obj));
							PositionEntity(e->room->RoomDoors[i]->obj2, EntityX(e->room->RoomDoors[i + 2]->obj2), EntityY(e->room->RoomDoors[i + 2]->obj2), EntityZ(e->room->RoomDoors[i + 2]->obj2));

							e->room->RoomDoors[i + 2]->open = 0;
							e->room->RoomDoors[i + 2]->openstate = 0.0f;
							PositionEntity(e->room->RoomDoors[i + 2]->obj, EntityX(e->room->RoomDoors[0]->obj), EntityY(e->room->RoomDoors[0]->obj), EntityZ(e->room->RoomDoors[0]->obj));
							PositionEntity(e->room->RoomDoors[i + 2]->obj2, EntityX(e->room->RoomDoors[0]->obj2), EntityY(e->room->RoomDoors[0]->obj2), EntityZ(e->room->RoomDoors[0]->obj2));
						}

						TFormPoint(TFormedX() - 1024.0f, TFormedY(), TFormedZ(), e->room->obj, 0);
						HideEntity(Collider);
						PositionEntity(Collider, TFormedX(), EntityY(Collider), TFormedZ(), 1);
						ShowEntity(Collider);
						DebugLog("tformedx()>720");
						temp = 1;

					} else if (TFormedX() < -730.0f) {
						GiveAchievement(Achv970);

						UpdateWorld();
						TFormPoint(EntityX(Collider), EntityY(Collider), EntityZ(Collider), 0, e->room->obj);

						// 3->1, 4->2
						// 1->0, 2->0
						for (i = 1; i <= 2; i++) {
							e->room->RoomDoors[i + 2]->open = e->room->RoomDoors[i]->open;
							e->room->RoomDoors[i + 2]->openstate = e->room->RoomDoors[i]->openstate;
							PositionEntity(e->room->RoomDoors[i + 2]->obj, EntityX(e->room->RoomDoors[i]->obj), EntityY(e->room->RoomDoors[i]->obj), EntityZ(e->room->RoomDoors[i]->obj));
							PositionEntity(e->room->RoomDoors[i + 2]->obj2, EntityX(e->room->RoomDoors[i]->obj2), EntityY(e->room->RoomDoors[i]->obj2), EntityZ(e->room->RoomDoors[i]->obj2));

							e->room->RoomDoors[i]->open = 0;
							e->room->RoomDoors[i]->openstate = 0.0f;
							PositionEntity(e->room->RoomDoors[i]->obj, EntityX(e->room->RoomDoors[0]->obj), EntityY(e->room->RoomDoors[0]->obj), EntityZ(e->room->RoomDoors[0]->obj));
							PositionEntity(e->room->RoomDoors[i]->obj2, EntityX(e->room->RoomDoors[0]->obj2), EntityY(e->room->RoomDoors[0]->obj2), EntityZ(e->room->RoomDoors[0]->obj2));
						}

						TFormPoint(TFormedX() + 1024.0f, TFormedY(), TFormedZ(), e->room->obj, 0);
						HideEntity(Collider);
						PositionEntity(Collider, TFormedX(), EntityY(Collider), TFormedZ(), 1);
						ShowEntity(Collider);

						DebugLog("tformedx()<720");

						temp = 1;
					}

					if (temp == 1) {
						e->EventState += 1.0f; // Rand(1,2)

						for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
							if (EntityDistance(it->collider, Collider) < 5.0f) {
								TFormPoint(EntityX(it->collider), EntityY(it->collider), EntityZ(it->collider), 0, e->room->obj);
								x = TFormedX();
								y = TFormedY();
								z = TFormedZ();
								if (TFormedX() > 264.0f) {
									TFormPoint(x - 1024.0f, y, z, e->room->obj, 0);
									PositionEntity(it->collider, TFormedX(), TFormedY(), TFormedZ());
									ResetEntity(it->collider);
								} else if (TFormedX() < -264.0f) {
									TFormPoint(x + 1024.0f, y, z, e->room->obj, 0);
									PositionEntity(it->collider, TFormedX(), TFormedY(), TFormedZ());
									ResetEntity(it->collider);
								}
							}
						}

						if (bbEq(e->EventState, 2.0f)) {
							i = Rand(0, MaxItemAmount - 1);
							if (Inventory(i) != nullptr) RemoveItem(Inventory(i));
							UnwearMissingItems();
						} else if (bbEq(e->EventState, 5.0f)) {
							Injuries += 0.3f;
						} else if (bbEq(e->EventState, 10.0f)) {
							de = CreateDecal(3, EntityX(e->room->obj) + Cos(float(e->room->angle - 90)) * 760.0f * RoomScale, 0.0005f, EntityZ(e->room->obj) + Sin(float(e->room->angle - 90)) * 760.0f * RoomScale, 90.0f, Rnd(360.0f), 0.0f);
						} else if (bbEq(e->EventState, 14.0f)) {
							for (i = 0; i <= MaxItemAmount - 1; i++) {
								if (Inventory(i) != nullptr) {
									if (Inventory(i)->itemtemplate->tempname == "paper") {
										RemoveItem(Inventory(i));
										for (itt = bbFirst<ItemTemplates>(); itt != nullptr; itt = bbAfter(itt)) {
											if ((itt->tempname == "paper") & (Rand(6) == 1)) {
												Inventory(i) = CreateItem(itt->name, itt->tempname, 1.0f, 1.0f, 1.0f);
												HideEntity(Inventory(i)->collider);
												Inventory(i)->Picked = 1;
												break;
											}
										}
										break;
									}
								}
							}
						} else if (bbEq(e->EventState, 18.0f)) {
							TFormPoint(-344.0f, 176.0f, 272.0f, e->room->obj, 0);
							it = CreateItem("Strange Note", "paper", TFormedX(), TFormedY(), TFormedZ());
							EntityType(it->collider, HIT_ITEM);
						} else if (bbEq(e->EventState, 25.0f)) {
							e->room->NPC[0] = CreateNPC(NPCtypeD, EntityX(e->room->obj) + Cos(float(e->room->angle - 90)) * 760.0f * RoomScale, 0.35f, EntityZ(e->room->obj) + Sin(float(e->room->angle - 90)) * 760.0f * RoomScale);
							RotateEntity(e->room->NPC[0]->Collider, 0.0f, float(e->room->angle - 200), 0.0f, 1);
							tex = LoadTexture("GFX\\NPCs\\corpse.jpg");
							e->room->NPC[0]->texture = "GFX\\NPCs\\corpse.jpg";
							EntityTexture(e->room->NPC[0]->obj, tex);
							FreeTexture(tex);
							SetAnimTime(e->room->NPC[0]->obj, 80.0f);
							e->room->NPC[0]->State = 10.0f;
						} else if (bbEq(e->EventState, 30.0f)) {
							i = Rand(0, MaxItemAmount - 1);
							if (Inventory(i) != nullptr) RemoveItem(Inventory(i));
							UnwearMissingItems();
							Inventory(i) = CreateItem("Strange Note", "paper", 1.0f, 1.0f, 1.0f);
							HideEntity(Inventory(i)->collider);
							Inventory(i)->Picked = 1;
						} else if (bbEq(e->EventState, 35.0f)) {
							for (i = 0; i <= 3; i++) {
								float tmp21 = Rnd(-2.0f, 2.0f);
								float tmp22 = Rnd(-2.0f, 2.0f);
								de = CreateDecal(17, e->room->x + tmp21, 700.0f * RoomScale, e->room->z + tmp22, 270.0f, float(Rand(360)), 0.0f);
								de->Size = 0.05f;
								de->SizeChange = 0.0005f;
								EntityAlpha(de->obj, 0.8f);
								UpdateDecals();
							}
						} else if (bbEq(e->EventState, 40.0f)) {
							PlaySound_Strict(LoadTempSound("SFX\\radio\\franklin4.ogg"));
						} else if (bbEq(e->EventState, 50.0f)) {
							e->room->NPC[1] = CreateNPC(NPCtypeGuard, EntityX(e->room->obj) + Cos(float(e->room->angle + 90)) * 600.0f * RoomScale, 0.35f, EntityZ(e->room->obj) + Sin(float(e->room->angle + 90)) * 600.0f * RoomScale);
							e->room->NPC[1]->State = 7.0f;
						} else if (bbEq(e->EventState, 52.0f)) {
							if (e->room->NPC[1] != nullptr) {
								RemoveNPC(e->room->NPC[1]);
								e->room->NPC[1] = nullptr;
							}
						} else if (bbEq(e->EventState, 60.0f)) {
							if (!HalloweenTex) {
								int tex970 = LoadTexture_Strict("GFX\\npcs\\173h.pt", 1);
								EntityTexture(Curr173->obj, tex970, 0, 0);
								FreeTexture(tex970);
							}
						}

						if (Rand(10) == 1) {
							temp = Rand(0, 2);
							PlaySound_Strict(AmbientSFX(temp, Rand(0, AmbientSFXAmount(temp) - 1)));
						}
					} else {
						if (e->room->NPC[0] != nullptr) {
							if (EntityDistance(Collider, e->room->NPC[0]->Collider) < 3.0f) {
								if (EntityInView(e->room->NPC[0]->obj, Camera)) {
									CurrCameraZoom = (Sin(float(MilliSecs2()) / 20.0f) + 1.0f) * 15.0f;
									HeartBeatVolume = Max(CurveValue(0.3f, HeartBeatVolume, 2.0f), HeartBeatVolume);
									HeartBeatRate = Max(HeartBeatRate, 120.0f);
								}
							}
						}

						if (e->room->NPC[1] != nullptr) {
							PointEntity(e->room->NPC[1]->obj, Collider);
							RotateEntity(e->room->NPC[1]->Collider, 0.0f, CurveAngle(EntityYaw(e->room->NPC[1]->obj), EntityYaw(e->room->NPC[1]->Collider), 35.0f), 0.0f);
						}

						// If Abs(TFormedX())<264 Then
						for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
							if ((it->Dropped == 1) & (bbAbs(TFormedX()) < 264.0f) || it->Dropped == -1) {
								DebugLog("dropping/picking: " + bbStr(it->Dropped) + " - " + bbStr(EntityX(it->collider)) + ", " + bbStr(EntityY(it->collider)) + ", " + bbStr(EntityZ(it->collider)));

								TFormPoint(EntityX(it->collider), EntityY(it->collider), EntityZ(it->collider), 0, e->room->obj);
								x = TFormedX();
								y = TFormedY();
								z = TFormedZ();

								if (it->Dropped == 1) {
									for (i = -1; i <= 1; i += 2) {
										TFormPoint(x + float(1024 * i), y, z, e->room->obj, 0);
										it2 = CreateItem(it->name, it->itemtemplate->tempname, TFormedX(), EntityY(it->collider), TFormedZ());
										RotateEntity(it2->collider, EntityPitch(it->collider), EntityYaw(it->collider), 0.0f);
										EntityType(it2->collider, HIT_ITEM);
									}
								} else {
									for (it2 = bbFirst<Items>(); it2 != nullptr; it2 = bbAfter(it2)) {
										if (it2 != it && it2->dist < 15.0f) {
											TFormPoint(EntityX(it2->collider), EntityY(it2->collider), EntityZ(it2->collider), 0, e->room->obj);
											DebugLog(bbStr(TFormedZ()) + " - " + bbStr(z));

											if (bbEq(TFormedZ(), z)) {
												RemoveItem(it2);
												DebugLog("item removed");
											}
										}
									}
								}

								break;
							}
						}
						// EndIf
					}
				}

				if (e->EventState > 26.0f) {
					if (bbAbs(EntityX(Collider) - e->room->x) < 8.0f) {
						if (bbAbs(EntityZ(Collider) - e->room->z) < 8.0f) {
							if (e->Sound == 0) {
								e->Sound = LoadSound_Strict("SFX\\SCP\\970\\Corpse.ogg");
							}
							e->SoundCHN = LoopSound2(e->Sound, e->SoundCHN, Camera, e->room->NPC[0]->obj); //
							if (e->EventState < 30.0f) {
								LightVolume = TempLightVolume * 0.4f;
							} else if (e->EventState > 60.0f) {
								AnimateNPC(e->room->NPC[0], 80.0f, 61.0f, -0.02f, 0);

								e->room->NPC[0]->DropSpeed = 0.0f;
								y = CurveValue(1.5f + Sin(float(MilliSecs2()) / 20.0f) * 0.1f, EntityY(e->room->NPC[0]->Collider), 50.0f);

								PositionEntity(e->room->NPC[0]->Collider, EntityX(e->room->NPC[0]->Collider), y, EntityZ(e->room->NPC[0]->Collider));
								TurnEntity(e->room->NPC[0]->Collider, 0.0f, 0.1f * FPSfactor, 0.0f);
							}
						}
					}
				}

				// [End Block]
				break;
			}
			if (e->EventName == "room2test1074") {
				// [Block]

				if (PlayerRoom == e->room) {
					if (e->Sound == 0) e->Sound = LoadSound_Strict("SFX\\music\\420J.ogg"); // tell me if you can find a better alternative to this

					GiveAchievement(Achv1074);
					if (Wearing714 == 1 || WearingNightVision > 0) {
						Playable = 1;
						e->EventState = 0.0f;
						e->EventState2 = 0.0f;
						if (EntityInView(e->room->Objects[0], Camera) & EntityVisible(e->room->Objects[0], Camera)) GiveAchievement(Achv1074);
					}

					// check if 714 is being used, and choose the right texture---------------
					if (e->EventState3 < 1.0f && (Wearing714 == 1 || WearingNightVision > 0)) {
						ForceAngle = 0.0f;
						e->EventState3 = 1.0f;
						if (EntityInView(e->room->Objects[0], Camera) & EntityVisible(e->room->Objects[0], Camera)) {
							BlinkTimer = -2.0f;
							BlurTimer = 500.0f;
						}
						if (e->SoundCHN != 0) {
							StopChannel(e->SoundCHN);
							e->SoundCHN = 0;
						}
						aa = GetSurfaceBrush(e->room->NonFreeAble[0]);
						BrushTexture(aa, e->room->Textures[0], 0, 1);
						PaintSurface(e->room->NonFreeAble[0], aa);
						FreeBrush(aa);
						HeartBeatVolume = 0.0f;
					}
					if (e->EventState3 > 0.0f && !(Wearing714 == 1 || WearingNightVision > 0)) {
						e->EventState3 = 0.0f;
						if (EntityInView(e->room->Objects[0], Camera) & EntityVisible(e->room->Objects[0], Camera)) {
							BlinkTimer = -2.0f;
							BlurTimer = 500.0f;
						}
						aa = GetSurfaceBrush(e->room->NonFreeAble[0]);
						BrushTexture(aa, e->room->Textures[1], 0, 1);
						PaintSurface(e->room->NonFreeAble[0], aa);
						FreeBrush(aa);
					}

					// end with that------------

					bb = point_direction(EntityX(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1), EntityX(Collider, 1), EntityZ(Collider, 1));
					cc = point_direction(EntityX(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1), EntityX(e->room->Objects[1], 1), EntityZ(e->room->Objects[1], 1));

					if (EntityInView(e->room->Objects[0], Camera) & EntityVisible(e->room->Objects[0], Camera) & int(BlinkTimer > 0.0f) & int(!(Wearing714 == 1)) & int(!(WearingNightVision > 0)) & int(bbAbs(angleDist(bb, cc)) < 95.0f)) {
						if (bbEq(e->EventState, 0.0f)) e->EventState = 1.0f;
						//
					}
					if (e->EventState > 0.0f) {
						HeartBeatRate = 150.0f;
						HeartBeatVolume = 0.5f;
						if (bbEq(e->EventState, 1.0f)) {
							e->SoundCHN = PlaySound_Strict(e->Sound);
							ChannelVolume(e->SoundCHN, 1.0f);
						}
						// Player saw 1074: walk towards r\Objects[1]
						tempF = point_direction(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1));
						tempF2 = EntityYaw(Collider);
						tempF3 = angleDist(tempF + 90.0f + Sin(WrapAngle(e->EventState / 10.0f)), tempF2);
						TurnEntity(Collider, 0.0f, tempF3 / 8.0f, 0.0f, 1);
						if (e->EventState < 100.0f || e->EventState > 105.0f) {
							e->EventState += Min(FPSfactor, 1.99f);
						} else {
							e->EventState2 = Min(e->EventState2 + 0.01f * Min(FPSfactor, 1.99f), 0.5f); // If e\EventState2<0.5 Then
							ForceMove = e->EventState2;
							Crouch = 0;
							if (point_distance(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(e->room->Objects[1], 1), EntityZ(e->room->Objects[1], 1)) <= RoomScale * 800.0f) {
								ForceAngle = point_direction(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(e->room->Objects[1], 1), EntityZ(e->room->Objects[1], 1)) - tempF2 + 90.0f;
							} else {
								ForceAngle = point_direction(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1)) - tempF2 + 90.0f;
							}
							if (point_distance(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(e->room->Objects[1], 1), EntityZ(e->room->Objects[1], 1)) < RoomScale * 8.0f) {
								e->EventState = 106.0f;
								Playable = 0;
								ForceMove = 0.0f;
								ForceAngle = 0.0f;
								e->EventState2 = 0.0f;
							}
						}

						if (!EntityVisible(e->room->Objects[0], Camera)) {
							Playable = 1;
							e->EventState = 0.0f;
							e->EventState2 = 0.0f;
						}

						if (float sel = Floor(e->EventState); bbEq(sel, 250.0f)) {
							Msg = "Hey there!";
							MsgTimer = 350.0f;
						} else if (bbEq(sel, 500.0f)) {
							Msg = "If you're seeing this, post a bug report.";
							MsgTimer = 350.0f;
						} else if (bbEq(sel, 700.0f)) {
							Msg = "Seriously, this SCP should not spawn."; // shouldn't --> should not why juan why --Mark
							MsgTimer = 350.0f;
						} else if (bbEq(sel, 800.0f)) {
							BlinkTimer = -2.0f;
							BlurTimer = 800.0f;
						} else if (bbEq(sel, 1200.0f)) {
							Msg = "This event sucks.";
							MsgTimer = 350.0f;
						} else if (bbEq(sel, 1400.0f)) {
							Msg = "Thanks a lot, Juan.";
							MsgTimer = 350.0f;
						} else if (bbEq(sel, 1500.0f)) {
							DeathMSG = "God DAMMIT, Juan. What were you thinking?";
							Kill();
						}
						if (e->EventState >= 2500.0f) {
							// BlinkTimer = -20 : LightBlink = 1.0
							ChannelVolume(e->SoundCHN, Max(0.0f, 2600.0f - e->EventState) / 100.0f);
						}
						if (PlayerRoom != e->room) {
							// e\EventState = 2300.0
							if (PlayerRoom->RoomTemplate->Name == "pocketdimension") DeathMSG = "Subject D-9341 was captured and killed by SCP-106. Body was disposed of via incineration.";
							Kill();
							Playable = 1;
						}
						if (KillTimer < 0.0f) {
							e->EventState = 2300.0f;
							ForceAngle = 0.0f;
							ForceMove = 0.0f;
							if (e->SoundCHN != 0) {
								StopChannel(e->SoundCHN);
								e->SoundCHN = 0;
							}
							Playable = 1;
							// FreeTexture r\Objects[2]
							// FreeTexture r\Objects[3]
							// FreeEntity r\Objects[0]
							// FreeEntity r\Objects[1]
							// FreeSound_Strict e\Sound
							// e\Sound = 0
						}
						user_camera_pitch -= (user_camera_pitch - 10.0f) / 8.0f;
					} else {
						if (e->SoundCHN != 0) {
							StopChannel(e->SoundCHN);
							e->SoundCHN = 0;
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room3door") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (EntityDistance(e->room->obj, Collider) < 2.5f) {
						for (do_ = bbFirst<Doors>(); do_ != nullptr; do_ = bbAfter(do_)) {
							if (bbAbs(EntityX(do_->obj, 1) - EntityX(Collider)) < 2.0f) {
								if (bbAbs(EntityZ(do_->obj, 1) - EntityZ(Collider)) < 2.0f) {
									if (!EntityInView(do_->obj, Camera)) {
										if (do_->open) {
											DebugLog("%@@= \\ {2E6C2=FD gi`h]c");
											do_->open = 0;
											do_->openstate = 0.0f;
											BlurTimer = 100.0f;
											CameraShake = 3.0f;
										}
									}
									break;
								}
							}
						}
						RemoveEvent(e);
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room3servers") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (bbEq(e->EventState3, 0.0f) && bbEq(Curr173->Idle, 0.0f)) {
						if (BlinkTimer < -10.0f) {
							temp = Rand(0, 2);
							PositionEntity(Curr173->Collider, EntityX(e->room->Objects[temp], 1), EntityY(e->room->Objects[temp], 1), EntityZ(e->room->Objects[temp], 1));
							ResetEntity(Curr173->Collider);
							e->EventState3 = 1.0f;
						}
					}

					if (e->room->Objects[3] > 0) {
						if (BlinkTimer < -8.0f && BlinkTimer > -12.0f) {
							PointEntity(e->room->Objects[3], Camera);
							RotateEntity(e->room->Objects[3], 0.0f, EntityYaw(e->room->Objects[3], 1), 0.0f, 1);
						}
						if (bbEq(e->EventState2, 0.0f)) {
							e->EventState = CurveValue(0.0f, e->EventState, 15.0f);
							if (Rand(800) == 1) e->EventState2 = 1.0f;
						} else {
							e->EventState += FPSfactor * 0.5f;
							if (e->EventState > 360.0f) e->EventState = 0.0f;

							if (Rand(1200) == 1) e->EventState2 = 0.0f;
						}

						PositionEntity(e->room->Objects[3], EntityX(e->room->Objects[3], 1), -608.0f * RoomScale + 0.05f + Sin(e->EventState + 270.0f) * 0.05f, EntityZ(e->room->Objects[3], 1), 1);
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room3storage") {
				// [Block]
				if (PlayerRoom == e->room) {
					e->EventState2 = UpdateElevators(e->EventState2, e->room->RoomDoors[0], e->room->RoomDoors[1], e->room->Objects[0], e->room->Objects[1], e);

					e->EventState3 = UpdateElevators(e->EventState3, e->room->RoomDoors[2], e->room->RoomDoors[3], e->room->Objects[2], e->room->Objects[3], e);

					if (EntityY(Collider) < -4600.0f * RoomScale) {
						GiveAchievement(Achv939);

						ShouldPlay = 7;

						if (e->room->NPC[0] == nullptr || e->room->NPC[1] == nullptr || e->room->NPC[2] == nullptr) {
							if (QuickLoadPercent == -1) {
								QuickLoadPercent = 0;
								QuickLoad_CurrEvent = e;
							}
						} else {
							if (bbEq(e->EventState, 0.0f)) {
								// Instance 1
								PositionEntity(e->room->NPC[0]->Collider, EntityX(e->room->Objects[4], 1), EntityY(e->room->Objects[4], 1) + 0.2f, EntityZ(e->room->Objects[4], 1));
								ResetEntity(e->room->NPC[0]->Collider);
								e->room->NPC[0]->State = 2.0f;
								e->room->NPC[0]->State2 = 5.0f;
								e->room->NPC[0]->PrevState = 7;
								// Instance 2
								PositionEntity(e->room->NPC[1]->Collider, EntityX(e->room->Objects[9], 1), EntityY(e->room->Objects[9], 1) + 0.2f, EntityZ(e->room->Objects[9], 1));
								ResetEntity(e->room->NPC[1]->Collider);
								e->room->NPC[1]->State = 2.0f;
								e->room->NPC[1]->State2 = 10.0f;
								e->room->NPC[1]->PrevState = 12;
								// Instance 3
								PositionEntity(e->room->NPC[2]->Collider, EntityX(e->room->Objects[13], 1), EntityY(e->room->Objects[13], 1) + 0.2f, EntityZ(e->room->Objects[13], 1));
								ResetEntity(e->room->NPC[2]->Collider);
								e->room->NPC[2]->State = 2.0f;
								e->room->NPC[2]->State2 = 14.0f;
								e->room->NPC[2]->PrevState = 16;
								// Other
								e->EventState = 1.0f;
							}

							if (e->room->RoomDoors[4]->open == 0) {
								if (UpdateLever(e->room->Levers[0])) {
									e->room->RoomDoors[4]->open = 1;
									if (e->Sound2 != 0) {
										FreeSound_Strict(e->Sound2);
										e->Sound2 = 0;
									}
									e->Sound2 = LoadSound_Strict("SFX\\Door\\Door2Open1_dist.ogg");
									e->SoundCHN2 = PlaySound2(e->Sound2, Camera, e->room->RoomDoors[4]->obj, 400.0f);
								}
								if (UpdateLever(e->room->Levers[1])) {
									e->room->RoomDoors[4]->open = 1;
									if (e->Sound2 != 0) {
										FreeSound_Strict(e->Sound2);
										e->Sound2 = 0;
									}
									e->Sound2 = LoadSound_Strict("SFX\\Door\\Door2Open1_dist.ogg");
									e->SoundCHN2 = PlaySound2(e->Sound2, Camera, e->room->RoomDoors[4]->obj, 400.0f);
								}
							}

							UpdateLever(e->room->Levers[0], e->room->RoomDoors[4]->open);
							UpdateLever(e->room->Levers[1], e->room->RoomDoors[4]->open);

							e->room->NPC[0]->IgnorePlayer = 0;
							e->room->NPC[2]->IgnorePlayer = 0;

							CurrTrigger = CheckTriggers();

							if (CurrTrigger == "939-1_fix") {
								e->room->NPC[0]->IgnorePlayer = 1;
							} else if (CurrTrigger == "939-3_fix") {
								e->room->NPC[2]->IgnorePlayer = 1;
							}

							if (ChannelPlaying(e->SoundCHN2)) {
								UpdateSoundOrigin(e->SoundCHN2, Camera, e->room->RoomDoors[4]->obj, 400.0f);
							}

							PlayerFallingPickDistance = 0.0f;

							if (EntityY(Collider) < -6400.0f * RoomScale && KillTimer >= 0.0f && FallTimer >= 0.0f) {
								DeathMSG = "";
								PlaySound_Strict(LoadTempSound("SFX\\Room\\PocketDimension\\Impact.ogg"));
								KillTimer = -1.0f;
							}
						}
					} else {
						e->EventState = 0.0f;
						if (e->room->NPC[0] != nullptr) e->room->NPC[0]->State = 66.0f;
						if (e->room->NPC[1] != nullptr) e->room->NPC[1]->State = 66.0f;
						if (e->room->NPC[2] != nullptr) e->room->NPC[2]->State = 66.0f;
					}
				} else {
					if (e->room->NPC[0] != nullptr) e->room->NPC[0]->State = 66.0f;
					if (e->room->NPC[1] != nullptr) e->room->NPC[1]->State = 66.0f;
					if (e->room->NPC[2] != nullptr) e->room->NPC[2]->State = 66.0f;
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room3tunnel") {
				// [Block]
				if (bbEq(e->EventState, 0.0f)) {
					e->room->NPC[0] = CreateNPC(NPCtypeGuard, EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1) + 0.5f, EntityZ(e->room->Objects[0], 1));
					PointEntity(e->room->NPC[0]->Collider, e->room->obj);
					RotateEntity(e->room->NPC[0]->Collider, 0.0f, EntityYaw(e->room->NPC[0]->Collider) + Rnd(-20.0f, 20.0f), 0.0f, 1);
					SetNPCFrame(e->room->NPC[0], 288.0f);
					e->room->NPC[0]->State = 8.0f;

					e->EventState = 1.0f;
					RemoveEvent(e);
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room4") {
				// [Block]
				if (e->EventState < double(MilliSecs2())) {
					if (PlayerRoom != e->room) {
						if (Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->obj), EntityZ(e->room->obj)) < 16.0f) {
							for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
								if (n->NPCtype == NPCtype049) {
									if (bbEq(n->State, 2.0f) & (EntityDistance(Collider, n->Collider) > 16.0f)) {
										TFormVector(368.0f, 528.0f, 176.0f, e->room->obj, 0);
										PositionEntity(n->Collider, EntityX(e->room->obj) + TFormedX(), TFormedY(), EntityZ(e->room->obj) + TFormedZ());
										DebugLog(bbStr(TFormedX()) + ", " + bbStr(TFormedY()) + ", " + bbStr(TFormedZ()));
										ResetEntity(n->Collider);
										n->PathStatus = 0;
										n->State = 4.0f;
										n->State2 = 0.0f;
										n->State3 = 0.0f;
										RemoveEvent(e);
									}
									break;
								}
							}
						}
					}
					if (e != nullptr) e->EventState = float(MilliSecs2() + 5000);
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room012") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (bbEq(e->EventState, 0.0f)) {
						if (int(EntityDistance(Collider, e->room->RoomDoors[0]->obj) < 2.5f) & RemoteDoorOn) {
							GiveAchievement(Achv012);
							PlaySound_Strict(HorrorSFX(7));
							PlaySound2(LeverSFX, Camera, e->room->RoomDoors[0]->obj);
							e->EventState = 1.0f;
							e->room->RoomDoors[0]->locked = 0;
							UseDoor(e->room->RoomDoors[0], 0);
							e->room->RoomDoors[0]->locked = 1;
						}
					} else {
						if (e->Sound == 0) LoadEventSound(e, "SFX\\Music\\012Golgotha.ogg");
						e->SoundCHN = LoopSound2(e->Sound, e->SoundCHN, Camera, e->room->Objects[3], 5.0f);

						if (e->Sound2 == 0) LoadEventSound(e, "SFX\\Music\\012.ogg", 1);

						if (e->EventState < 90.0f) e->EventState = CurveValue(90.0f, e->EventState, 500.0f);
						PositionEntity(e->room->Objects[2], EntityX(e->room->Objects[2], 1), (-130.0f - 448.0f * Sin(e->EventState)) * RoomScale, EntityZ(e->room->Objects[2], 1), 1);

						if (e->EventState2 > 0.0f && e->EventState2 < 200.0f) {
							e->EventState2 += FPSfactor;
							RotateEntity(e->room->Objects[1], CurveValue(85.0f, EntityPitch(e->room->Objects[1]), 5.0f), EntityYaw(e->room->Objects[1]), 0.0f);
						} else {
							e->EventState2 += FPSfactor;
							if (e->EventState2 < 250.0f) {
								ShowEntity(e->room->Objects[3]);
							} else {
								HideEntity(e->room->Objects[3]);
								if (e->EventState2 > 300.0f) e->EventState2 = 200.0f;
							}
						}

						if (Wearing714 == 0 && WearingGasMask < 3 && WearingHazmat < 3) {
							// temp = False
							if (EntityVisible(e->room->Objects[2], Camera)) {
								// 012 not visible, walk to the door

								// DebugLog "WHERE IS IT?!"
								e->SoundCHN2 = LoopSound2(e->Sound2, e->SoundCHN2, Camera, e->room->Objects[3], 10.0f, e->EventState3 / (86.0f * 70.0f));

								pvt = CreatePivot();
								PositionEntity(pvt, EntityX(Camera), EntityY(e->room->Objects[2], 1) - 0.05f, EntityZ(Camera));
								PointEntity(pvt, e->room->Objects[2]);
								RotateEntity(Collider, EntityPitch(Collider), CurveAngle(EntityYaw(pvt), EntityYaw(Collider), 80.0f - e->EventState3 / 200.0f), 0.0f);

								TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
								user_camera_pitch = CurveAngle(EntityPitch(pvt) + 25.0f, user_camera_pitch + 90.0f, 80.0f - e->EventState3 / 200.0f);
								user_camera_pitch -= 90.0f;

								dist = Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->Objects[2], 1), EntityZ(e->room->Objects[2], 1));

								HeartBeatRate = 150.0f;
								HeartBeatVolume = Max(3.0f - dist, 0.0f) / 3.0f;
								BlurVolume = Max((2.0f - dist) * (e->EventState3 / 800.0f) * Sin(float(MilliSecs2()) / 20.0f + 1.0f), BlurVolume);
								CurrCameraZoom = Max(CurrCameraZoom, (Sin(float(MilliSecs2()) / 20.0f) + 1.0f) * 8.0f * Max(3.0f - dist, 0.0f));

								if (BreathCHN != 0) {
									if (ChannelPlaying(BreathCHN)) StopChannel(BreathCHN);
								}

								if (dist < 0.6f) {
									e->EventState3 = Min(e->EventState3 + FPSfactor, 6020.0f);
									if (e->EventState3 > 70.0f && e->EventState3 - FPSfactor <= 70.0f) {
										PlaySound_Strict(LoadTempSound("SFX\\SCP\\012\\Speech1.ogg"));
									} else if (e->EventState3 > 910.0f && e->EventState3 - FPSfactor <= 910.0f) {
										Msg = "You start pushing your nails into your wrist, drawing blood.";
										MsgTimer = 490.0f;
										Injuries += 0.5f;
										PlaySound_Strict(LoadTempSound("SFX\\SCP\\012\\Speech2.ogg"));
									} else if (e->EventState3 > 2170.0f && e->EventState3 - FPSfactor <= 2170.0f) {
										tex = LoadTexture_Strict("GFX\\map\\scp-012_1.jpg");
										EntityTexture(e->room->Objects[4], tex, 0, 1);
										FreeTexture(tex);

										Msg = "You tear open your left wrist and start writing on the composition with your blood.";
										MsgTimer = 490.0f;
										Injuries = Max(Injuries, 1.5f);
										PlaySound_Strict(LoadTempSound("SFX\\SCP\\012\\Speech" + bbStr(Rand(3, 4)) + ".ogg"));
									} else if (e->EventState3 > 3430.0f && e->EventState3 - FPSfactor <= 3430.0f) {
										Msg = "You push your fingers deeper into the wound.";
										MsgTimer = 560.0f;
										Injuries += 0.3f;
										PlaySound_Strict(LoadTempSound("SFX\\SCP\\012\\Speech5.ogg"));
									} else if (e->EventState3 > 4410.0f && e->EventState3 - FPSfactor <= 4410.0f) {
										tex = LoadTexture_Strict("GFX\\map\\scp-012_2.jpg");
										EntityTexture(e->room->Objects[4], tex, 0, 1);
										FreeTexture(tex);

										Injuries += 0.5f;
										PlaySound_Strict(LoadTempSound("SFX\\SCP\\012\\Speech6.ogg"));
									} else if (e->EventState3 > 5180.0f && e->EventState3 - FPSfactor <= 5180.0f) {
										tex = LoadTexture_Strict("GFX\\map\\scp-012_3.jpg");
										EntityTexture(e->room->Objects[4], tex, 0, 1);
										FreeTexture(tex);

										Msg = "You rip the wound wide open. Grabbing scoops of blood pouring out.";
										MsgTimer = 490.0f;
										Injuries += 0.8f;
										PlaySound_Strict(LoadTempSound("SFX\\SCP\\012\\Speech7.ogg"));
										Crouch = 1;

										de = CreateDecal(17, EntityX(Collider), -768.0f * RoomScale + 0.01f, EntityZ(Collider), 90.0f, Rnd(360.0f), 0.0f);
										de->Size = 0.1f;
										de->MaxSize = 0.45f;
										de->SizeChange = 0.0002f;
										UpdateDecals();
									} else if (e->EventState3 > 5950.0f && e->EventState3 - FPSfactor <= 5950.0f) {
										DeathMSG = "Subject D-9341 found in a pool of blood next to SCP-012. Subject seems to have ripped open his wrists and written three extra ";
										DeathMSG += "lines to the composition before dying of blood loss.";
										Kill();
									}

									RotateEntity(Collider, EntityPitch(Collider), CurveAngle(EntityYaw(Collider) + Sin(e->EventState3 * (e->EventState3 / 2000.0f)) * (e->EventState3 / 300.0f), EntityYaw(Collider), 80.0f), 0.0f);

								} else {
									angle = WrapAngle(EntityYaw(pvt) - EntityYaw(Collider));
									if (angle < 40.0f) {
										ForceMove = (40.0f - angle) * 0.02f;
									} else if (angle > 310.0f) {
										ForceMove = (40.0f - bbAbs(360.0f - angle)) * 0.02f;
									}
								}

								FreeEntity(pvt);
							} else {
								//	If EntityY(Collider)=-768.0*RoomScale Then
								if ((Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->RoomDoors[0]->frameobj), EntityZ(e->room->RoomDoors[0]->frameobj)) < 4.5f) & (EntityY(Collider) < -2.5f)) {
									pvt = CreatePivot();
									PositionEntity(pvt, EntityX(Camera), EntityY(Collider), EntityZ(Camera));
									PointEntity(pvt, e->room->RoomDoors[0]->frameobj);
									// TurnEntity(pvt, 90, 0, 0)
									user_camera_pitch = CurveAngle(90.0f, user_camera_pitch + 90.0f, 100.0f);
									user_camera_pitch -= 90.0f;
									RotateEntity(Collider, EntityPitch(Collider), CurveAngle(EntityYaw(pvt), EntityYaw(Collider), 150.0f), 0.0f);

									angle = WrapAngle(EntityYaw(pvt) - EntityYaw(Collider));
									if (angle < 40.0f) {
										ForceMove = (40.0f - angle) * 0.008f;
									} else if (angle > 310.0f) {
										ForceMove = (40.0f - bbAbs(360.0f - angle)) * 0.008f;
									}
									FreeEntity(pvt);
								}
								DebugLog(bbStr(Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->RoomDoors[0]->frameobj), EntityZ(e->room->RoomDoors[0]->frameobj))));
								DebugLog(bbStr(EntityY(Collider)));
							}
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room035") {
				// [Block]
				if (PlayerRoom == e->room) {
					// eventstate2 = has 035 told the code to the storage room (true/false)
					// eventstate3 = has the player opened the gas valves (0=no, 0<x<35*70 yes, x>35*70 the host has died)

					if (bbEq(e->EventState, 0.0f)) {
						if (EntityDistance(Collider, e->room->Objects[3]) < 2.0f) {
							n = CreateNPC(NPCtypeD, EntityX(e->room->Objects[4], 1), 0.5f, EntityZ(e->room->Objects[4], 1));

							n->texture = "GFX\\NPCs\\035victim.jpg";
							n->Model = "GFX\\NPCs\\035.b3d";
							HideEntity(n->obj);

							SetAnimTime(n->obj, 501.0f);
							n->Frame = 501.0f;

							n->State = 6.0f;

							e->EventState = 1.0f;
						}

					} else if (e->EventState > 0.0f) {
						if (e->room->NPC[0] == nullptr) {
							for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
								if (n->texture == "GFX\\NPCs\\035victim.jpg") {
									e->room->NPC[0] = n;

									temp = bbInt(e->room->NPC[0]->Frame);

									FreeEntity(e->room->NPC[0]->obj);
									e->room->NPC[0]->obj = LoadAnimMesh_Strict("GFX\\NPCs\\035.b3d");
									x = 0.5f / MeshWidth(e->room->NPC[0]->obj);
									e->room->NPC[0]->ModelScaleX = x;
									e->room->NPC[0]->ModelScaleY = x;
									e->room->NPC[0]->ModelScaleZ = x;
									ScaleEntity(e->room->NPC[0]->obj, x, x, x);
									SetAnimTime(e->room->NPC[0]->obj, float(temp));
									ShowEntity(e->room->NPC[0]->obj);

									RotateEntity(n->Collider, 0.0f, float(e->room->angle + 270), 0.0f, 1);

									break;
								}
							}
						}

						if (e->room->NPC[0]->SoundChn != 0) {
							if (ChannelPlaying(e->room->NPC[0]->SoundChn)) {
								e->room->NPC[0]->SoundChn = LoopSound2(e->room->NPC[0]->Sound, e->room->NPC[0]->SoundChn, Camera, e->room->obj, 6.0f);
							}
						}

						if (bbEq(e->EventState, 1.0f)) {
							if (EntityDistance(Collider, e->room->Objects[3]) < 1.2f) {
								if (EntityInView(e->room->NPC[0]->obj, Camera)) {
									GiveAchievement(Achv035);
									PlaySound_Strict(LoadTempSound("SFX\\SCP\\035\\GetUp.ogg"));
									e->EventState = 1.5f;
								}
							}
						} else {
							if (e->room->RoomDoors[3]->open) e->EventState2 = Max(e->EventState2, 1.0f);

							// the door is closed
							if (UpdateLever(e->room->Levers[0], bbEq(e->EventState2, 20.0f)) == 0) {
								// the gas valves are open
								temp = UpdateLever(e->room->Levers[1], 0);
								if (temp || (e->EventState3 > 1750.0f && e->EventState3 < 3500.0f)) {
									if (temp) {
										PositionEntity(e->room->Objects[5], EntityX(e->room->Objects[5], 1), 424.0f * RoomScale, EntityZ(e->room->Objects[5], 1), 1);
										PositionEntity(e->room->Objects[6], EntityX(e->room->Objects[6], 1), 424.0f * RoomScale, EntityZ(e->room->Objects[6], 1), 1);
									} else {
										PositionEntity(e->room->Objects[5], EntityX(e->room->Objects[5], 1), 10.0f, EntityZ(e->room->Objects[5], 1), 1);
										PositionEntity(e->room->Objects[6], EntityX(e->room->Objects[6], 1), 10.0f, EntityZ(e->room->Objects[6], 1), 1);
									}

									if (e->EventState3 > -2100.0f) {
										e->EventState3 = bbAbs(e->EventState3) + FPSfactor;
										if (e->EventState3 > 1.0f && e->EventState3 - FPSfactor <= 1.0f) {
											e->room->NPC[0]->State = 0.0f;
											if (e->room->NPC[0]->Sound != 0) {
												FreeSound_Strict(e->room->NPC[0]->Sound);
												e->room->NPC[0]->Sound = 0;
											}
											e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Gased1.ogg");
											e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
										} else if (e->EventState3 > 1050.0f && e->EventState3 < 1750.0f) {
											if (e->EventState3 - FPSfactor <= 1050.0f) {
												if (e->room->NPC[0]->Sound != 0) {
													FreeSound_Strict(e->room->NPC[0]->Sound);
													e->room->NPC[0]->Sound = 0;
												}
												e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Gased2.ogg");
												e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
												SetNPCFrame(e->room->NPC[0], 553.0f);
											}
											e->room->NPC[0]->State = 6.0f;

											AnimateNPC(e->room->NPC[0], 553.0f, 529.0f, -0.12f, 0);
										} else if (e->EventState3 > 1750.0f && e->EventState3 < 2450.0f) {
											e->room->NPC[0]->State = 6.0f;
											AnimateNPC(e->room->NPC[0], 529.0f, 524.0f, -0.08f, 0);
										} else if (e->EventState3 > 2450.0f) {
											if (bbEq(e->room->NPC[0]->State, 6.0f)) {
												Sanity = -150.0f * Sin(AnimTime(e->room->NPC[0]->obj) - 524.0f) * 9.0f;
												AnimateNPC(e->room->NPC[0], 524.0f, 553.0f, 0.08f, 0);
												if (bbEq(e->room->NPC[0]->Frame, 553.0f)) e->room->NPC[0]->State = 0.0f;
											}

											if (e->EventState3 - FPSfactor <= 2450.0f) {
												if (e->room->NPC[0]->Sound != 0) {
													FreeSound_Strict(e->room->NPC[0]->Sound);
													e->room->NPC[0]->Sound = 0;
												}
												e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\GasedKilled1.ogg");
												e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
												PlaySound_Strict(LoadTempSound("SFX\\SCP\\035\\KilledGetUp.ogg"));
												e->EventState = 4200.0f;
											}
										}
									}
								} else { // gas valves closed

									if (bbEq(e->room->NPC[0]->State, 6.0f)) {
										if (e->room->NPC[0]->Frame >= 501.0f && e->room->NPC[0]->Frame <= 523.0f) {
											e->room->NPC[0]->Frame = Animate2(e->room->NPC[0]->obj, AnimTime(e->room->NPC[0]->obj), 501, 523, 0.08f, 0);
											if (bbEq(e->room->NPC[0]->Frame, 523.0f)) e->room->NPC[0]->State = 0.0f;
										}

										if (e->room->NPC[0]->Frame >= 524.0f && e->room->NPC[0]->Frame <= 553.0f) {
											e->room->NPC[0]->Frame = Animate2(e->room->NPC[0]->obj, AnimTime(e->room->NPC[0]->obj), 524, 553, 0.08f, 0);
											if (bbEq(e->room->NPC[0]->Frame, 553.0f)) e->room->NPC[0]->State = 0.0f;
										}
									}

									PositionEntity(e->room->Objects[5], EntityX(e->room->Objects[5], 1), 10.0f, EntityZ(e->room->Objects[5], 1), 1);
									PositionEntity(e->room->Objects[6], EntityX(e->room->Objects[6], 1), 10.0f, EntityZ(e->room->Objects[6], 1), 1);

									if (bbEq(e->room->NPC[0]->State, 0.0f)) {
										PointEntity(e->room->NPC[0]->obj, Collider);
										RotateEntity(e->room->NPC[0]->Collider, 0.0f, CurveAngle(EntityYaw(e->room->NPC[0]->obj), EntityYaw(e->room->NPC[0]->Collider), 15.0f), 0.0f);

										if (Rand(500) == 1) {
											if (EntityDistance(e->room->NPC[0]->Collider, e->room->Objects[4]) > 2.0f) {
												e->room->NPC[0]->State2 = 1.0f;
											} else {
												e->room->NPC[0]->State2 = 0.0f;
											}
											e->room->NPC[0]->State = 1.0f;
										}
									} else if (bbEq(e->room->NPC[0]->State, 1.0f)) {
										if (bbEq(e->room->NPC[0]->State2, 1.0f)) {
											PointEntity(e->room->NPC[0]->obj, e->room->Objects[4]);
											if (EntityDistance(e->room->NPC[0]->Collider, e->room->Objects[4]) < 0.2f) e->room->NPC[0]->State = 0.0f;
										} else {
											RotateEntity(e->room->NPC[0]->obj, 0.0f, float(e->room->angle - 180), 0.0f, 1);
											if (EntityDistance(e->room->NPC[0]->Collider, e->room->Objects[4]) > 2.0f) e->room->NPC[0]->State = 0.0f;
										}

										RotateEntity(e->room->NPC[0]->Collider, 0.0f, CurveAngle(EntityYaw(e->room->NPC[0]->obj), EntityYaw(e->room->NPC[0]->Collider), 15.0f), 0.0f);
									}

									if (e->EventState3 > 0.0f) {
										e->EventState3 = -e->EventState3;
										if (e->EventState3 < -2450.0f) { // the host is dead
											if (e->room->NPC[0]->Sound != 0) {
												FreeSound_Strict(e->room->NPC[0]->Sound);
												e->room->NPC[0]->Sound = 0;
											}
											e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\GasedKilled2.ogg");
											e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
											e->EventState = 4200.0f;
										} else {
											if (e->room->NPC[0]->Sound != 0) {
												FreeSound_Strict(e->room->NPC[0]->Sound);
												e->room->NPC[0]->Sound = 0;
											}
											if (e->EventState3 < -1400.0f) {
												e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\GasedStop2.ogg");
											} else {
												e->EventState3 = -1470.0f;
												e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\GasedStop1.ogg");
											}

											e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
											e->EventState = 4270.0f;
										}
									} else {
										e->EventState += FPSfactor;
										if (e->EventState > 280.0f && e->EventState - FPSfactor <= 280.0f) {
											if (e->room->NPC[0]->Sound != 0) {
												FreeSound_Strict(e->room->NPC[0]->Sound);
												e->room->NPC[0]->Sound = 0;
											}
											e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Help1.ogg");
											e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
											e->EventState = 700.0f;
										} else if (e->EventState > 1400.0f && e->EventState - FPSfactor <= 1400.0f) {
											if (e->room->NPC[0]->Sound != 0) {
												FreeSound_Strict(e->room->NPC[0]->Sound);
												e->room->NPC[0]->Sound = 0;
											}
											e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Help2.ogg");
											e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
										} else if (e->EventState > 2800.0f && e->EventState - FPSfactor <= 2800.0f) {
											if (e->room->NPC[0]->Sound != 0) {
												FreeSound_Strict(e->room->NPC[0]->Sound);
												e->room->NPC[0]->Sound = 0;
											}
											e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Idle1.ogg");
											e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
										} else if (e->EventState > 3500.0f && e->EventState - FPSfactor <= 3500.0f) {
											if (e->room->NPC[0]->Sound != 0) {
												FreeSound_Strict(e->room->NPC[0]->Sound);
												e->room->NPC[0]->Sound = 0;
											}
											e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Idle2.ogg");
											e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
										} else if (e->EventState > 5600.0f && e->EventState - FPSfactor <= 5600.0f) {
											if (bbInt(e->EventState2)) { // skip the closet part if player has already opened it
												e->EventState = 9100.0f;
											} else {
												if (e->EventState3 < -2100.0f) { // the host is dead
													if (e->room->NPC[0]->Sound != 0) {
														FreeSound_Strict(e->room->NPC[0]->Sound);
														e->room->NPC[0]->Sound = 0;
													}
													e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\GasedCloset.ogg");
													e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
												} else if (bbEq(e->EventState3, 0.0f)) { // the gas valves haven't been opened
													if (e->room->NPC[0]->Sound != 0) {
														FreeSound_Strict(e->room->NPC[0]->Sound);
														e->room->NPC[0]->Sound = 0;
													}
													e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Closet1.ogg");
													e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
												} else { // gas valves have been opened but 035 isn't dead
													if (e->room->NPC[0]->Sound != 0) {
														FreeSound_Strict(e->room->NPC[0]->Sound);
														e->room->NPC[0]->Sound = 0;
													}
													e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\GasedCloset.ogg");
													e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
												}
											}
										} else if (e->EventState > 5600.0f) {
											if (bbInt(e->EventState2)) e->EventState = Max(e->EventState, 7000.0f);
											if (e->EventState > 7700.0f && e->EventState - FPSfactor <= 7700.0f) {
												if (bbInt(e->EventState2)) {
													if (e->room->NPC[0]->Sound != 0) {
														FreeSound_Strict(e->room->NPC[0]->Sound);
														e->room->NPC[0]->Sound = 0;
													}
													e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Closet2.ogg");
													e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
													e->EventState = 9100.0f;
												} else {
													if (e->room->NPC[0]->Sound != 0) {
														FreeSound_Strict(e->room->NPC[0]->Sound);
														e->room->NPC[0]->Sound = 0;
													}
													e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Idle3.ogg");
													e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
												}
											} else if (e->EventState > 8750.0f && e->EventState - FPSfactor <= 8750.0f) {
												if (bbInt(e->EventState2)) {
													if (e->room->NPC[0]->Sound != 0) {
														FreeSound_Strict(e->room->NPC[0]->Sound);
														e->room->NPC[0]->Sound = 0;
													}
													e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Closet2.ogg");
													e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
												} else {
													if (e->room->NPC[0]->Sound != 0) {
														FreeSound_Strict(e->room->NPC[0]->Sound);
														e->room->NPC[0]->Sound = 0;
													}
													e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Idle4.ogg");
													e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
												}
											} else if (e->EventState > 10500.0f && e->EventState - FPSfactor <= 10500.0f) {
												if (e->room->NPC[0]->Sound != 0) {
													FreeSound_Strict(e->room->NPC[0]->Sound);
													e->room->NPC[0]->Sound = 0;
												}
												e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Idle5.ogg");
												e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
											} else if (e->EventState > 14000.0f && e->EventState - FPSfactor <= 14000.0f) {
												if (e->room->NPC[0]->Sound != 0) {
													FreeSound_Strict(e->room->NPC[0]->Sound);
													e->room->NPC[0]->Sound = 0;
												}
												e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Idle6.ogg");
												e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
											}
										}
									}
								}

							} else { // the player has opened the door
								if (e->EventState2 < 10.0f) {
									e->room->RoomDoors[2]->open = 0;
									e->room->RoomDoors[2]->locked = 1;

									if (e->room->RoomDoors[1]->open == 0) {
										e->room->RoomDoors[0]->locked = 0;
										e->room->RoomDoors[1]->locked = 0;
										UseDoor(e->room->RoomDoors[1]);
										e->room->RoomDoors[0]->locked = 1;
										e->room->RoomDoors[1]->locked = 1;
									}

									if (bbEq(e->EventState3, 0.0f)) {
										if (e->room->NPC[0]->Sound != 0) {
											FreeSound_Strict(e->room->NPC[0]->Sound);
											e->room->NPC[0]->Sound = 0;
										}
										e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Escape.ogg");
										e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
									} else if (bbAbs(e->EventState3) > 2450.0f) {
										if (e->room->NPC[0]->Sound != 0) {
											FreeSound_Strict(e->room->NPC[0]->Sound);
											e->room->NPC[0]->Sound = 0;
										}
										e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\KilledEscape.ogg");
										e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
									} else {
										if (e->room->NPC[0]->Sound != 0) {
											FreeSound_Strict(e->room->NPC[0]->Sound);
											e->room->NPC[0]->Sound = 0;
										}
										e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\GasedEscape.ogg");
										e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
									}
									e->EventState2 = 20.0f;
								}

								if (bbEq(e->EventState2, 20.0f)) {
									dist = EntityDistance(e->room->RoomDoors[0]->frameobj, e->room->NPC[0]->Collider);

									e->room->NPC[0]->State = 1.0f;
									if (dist > 2.5f) {
										PointEntity(e->room->NPC[0]->obj, e->room->RoomDoors[1]->frameobj);
										RotateEntity(e->room->NPC[0]->Collider, 0.0f, CurveAngle(EntityYaw(e->room->NPC[0]->obj), EntityYaw(e->room->NPC[0]->Collider), 15.0f), 0.0f);
									} else if (dist > 0.7f) {
										if (ChannelPlaying(e->room->NPC[0]->SoundChn)) {
											e->room->NPC[0]->State = 0.0f;
											PointEntity(e->room->NPC[0]->obj, Collider);
											RotateEntity(e->room->NPC[0]->Collider, 0.0f, CurveAngle(EntityYaw(e->room->NPC[0]->obj), EntityYaw(e->room->NPC[0]->Collider), 15.0f), 0.0f);
										} else {
											PointEntity(e->room->NPC[0]->obj, e->room->RoomDoors[0]->frameobj);
											RotateEntity(e->room->NPC[0]->Collider, 0.0f, CurveAngle(EntityYaw(e->room->NPC[0]->obj), EntityYaw(e->room->NPC[0]->Collider), 15.0f), 0.0f);
										}
									} else {
										RemoveNPC(e->room->NPC[0]);
										e->room->NPC[0] = nullptr;
										e->EventState = -1.0f;
										e->EventState2 = 0.0f;
										e->EventState3 = 0.0f;
										e->room->RoomDoors[0]->locked = 0;
										e->room->RoomDoors[1]->locked = 0;
										e->room->RoomDoors[2]->locked = 0;
										UseDoor(e->room->RoomDoors[1], 0);
										for (do_ = bbFirst<Doors>(); do_ != nullptr; do_ = bbAfter(do_)) {
											if (do_->dir == 2) {
												if (bbAbs(EntityX(e->room->obj) - EntityX(do_->frameobj, 1)) < 4.5f) {
													if (bbAbs(EntityZ(e->room->obj) - EntityZ(do_->frameobj, 1)) < 4.5f) {
														UseDoor(do_, 0);
														break;
													}
												}
											}
										}
									}
								}
							}

						} // eventstate > 1

					} else { // eventstate < 0 (SCP-035 has left)

						if (UpdateLever(e->room->Levers[1], 0)) {
							PositionEntity(e->room->Objects[5], EntityX(e->room->Objects[5], 1), 424.0f * RoomScale, EntityZ(e->room->Objects[5], 1), 1);
							PositionEntity(e->room->Objects[6], EntityX(e->room->Objects[6], 1), 424.0f * RoomScale, EntityZ(e->room->Objects[6], 1), 1);
						} else {
							PositionEntity(e->room->Objects[5], EntityX(e->room->Objects[5], 1), 10.0f, EntityZ(e->room->Objects[5], 1), 1);
							PositionEntity(e->room->Objects[6], EntityX(e->room->Objects[6], 1), 10.0f, EntityZ(e->room->Objects[6], 1), 1);
						}

						// If UpdateLever(e\room\Levers[0]) Then
						//	If e\room\RoomDoors[0]\open = True Then UseDoor(e\room\RoomDoors[1])
						// Else
						//	If e\room\RoomDoors[0]\open = False Then UseDoor(e\room\RoomDoors[1])
						// EndIf

						temp = 0;

						// player is inside the containment chamber
						if (EntityX(Collider) > Min(EntityX(e->room->Objects[7], 1), EntityX(e->room->Objects[8], 1))) {
							if (EntityX(Collider) < Max(EntityX(e->room->Objects[7], 1), EntityX(e->room->Objects[8], 1))) {
								if (EntityZ(Collider) > Min(EntityZ(e->room->Objects[7], 1), EntityZ(e->room->Objects[8], 1))) {
									if (EntityZ(Collider) < Max(EntityZ(e->room->Objects[7], 1), EntityZ(e->room->Objects[8], 1))) {
										ShouldPlay = 0;

										if (e->room->NPC[0] == nullptr) {
											if (e->room->NPC[0] == nullptr) e->room->NPC[0] = CreateNPC(NPCtypeTentacle, 0.0f, 0.0f, 0.0f);
										}

										PositionEntity(e->room->NPC[0]->Collider, EntityX(e->room->Objects[4], 1), 0.0f, EntityZ(e->room->Objects[4], 1));

										if (e->room->NPC[0]->State > 0.0f) {
											if (e->room->NPC[1] == nullptr) {
												if (e->room->NPC[1] == nullptr) e->room->NPC[1] = CreateNPC(NPCtypeTentacle, 0.0f, 0.0f, 0.0f);
											}
										}

										Stamina = CurveValue(Min(60.0f, Stamina), Stamina, 20.0f);

										temp = 1;

										if (e->Sound == 0) LoadEventSound(e, "SFX\\Room\\035Chamber\\Whispers1.ogg");
										if (e->Sound2 == 0) LoadEventSound(e, "SFX\\Room\\035Chamber\\Whispers2.ogg", 1);

										e->EventState2 = Min(e->EventState2 + FPSfactor / 6000.0f, 1.0f);
										e->EventState3 = CurveValue(e->EventState2, e->EventState3, 50.0f);

										if (!Wearing714 && WearingHazmat < 3 && WearingGasMask < 3) {
											Sanity -= FPSfactor * 1.1f;
											BlurTimer = Sin(float(MilliSecs2() / 10)) * bbAbs(Sanity);
										}

										if (!WearingHazmat) {
											Injuries += FPSfactor / 5000.0f;
										} else {
											Injuries += FPSfactor / 10000.0f;
										}

										if (KillTimer < 0.0f && Bloodloss >= 100.0f) {
											DeathMSG = "Class D Subject D-9341 found dead inside SCP-035's containment chamber. ";
											DeathMSG += "The subject exhibits heavy hemorrhaging of blood vessels around the eyes and inside the mouth and nose. ";
											DeathMSG += "Sent for autopsy.";
										}
									}
								}
							}
						}

						if (e->room->NPC[1] != nullptr) {
							PositionEntity(e->room->NPC[1]->Collider, EntityX(e->room->obj, 1), 0.0f, EntityZ(e->room->obj, 1));
							angle = WrapAngle(EntityYaw(e->room->NPC[1]->Collider) - float(e->room->angle));

							if (angle > 90.0f) {
								if (angle < 225.0f) {
									RotateEntity(e->room->NPC[1]->Collider, 0.0f, float(e->room->angle - 89 - 180), 0.0f);
								} else {
									RotateEntity(e->room->NPC[1]->Collider, 0.0f, float(e->room->angle - 1), 0.0f);
								}
							}
						}

						if (temp == 0) {
							e->EventState2 = Max(e->EventState2 - FPSfactor / 2000.0f, 0.0f);
							e->EventState3 = Max(e->EventState3 - FPSfactor / 100.0f, 0.0f);
						}

						if (e->EventState3 > 0.0f && !Wearing714 && WearingHazmat < 3 && WearingGasMask < 3) {
							e->SoundCHN = LoopSound2(e->Sound, e->SoundCHN, Camera, e->room->obj, 10.0f, e->EventState3);
							e->SoundCHN2 = LoopSound2(e->Sound2, e->SoundCHN2, Camera, e->room->obj, 10.0f, (e->EventState3 - 0.5f) * 2.0f);
						}
					}

				} else {
					if (bbEq(e->EventState, 0.0f)) {
						if (e->Sound == 0) {
							if (EntityDistance(Collider, e->room->obj) < 20.0f) {
								LoadEventSound(e, "SFX\\Room\\035Chamber\\InProximity.ogg");
								PlaySound_Strict(e->Sound);
							}
						}
					} else if (e->EventState < 0.0f) {
						for (i = 0; i <= 1; i++) {
							if (e->room->NPC[i] != nullptr) {
								RemoveNPC(e->room->NPC[i]);
								e->room->NPC[i] = nullptr;
							}
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room049") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (EntityY(Collider) > -2848.0f * RoomScale) {
						e->EventState2 = UpdateElevators(e->EventState2, e->room->RoomDoors[0], e->room->RoomDoors[1], e->room->Objects[0], e->room->Objects[1], e);
						e->EventState3 = UpdateElevators(e->EventState3, e->room->RoomDoors[2], e->room->RoomDoors[3], e->room->Objects[2], e->room->Objects[3], e);
					} else {
						ShouldPlay = 25;

						if (bbEq(e->EventState, 0.0f)) {
							if (e->EventStr == "" && QuickLoadPercent == -1) {
								QuickLoadPercent = 0;
								QuickLoad_CurrEvent = e;
								e->EventStr = "load0";
							}
							PlaySound_Strict(LoadTempSound("SFX\\Room\\Blackout.ogg"));
							if (EntityDistance(e->room->Objects[11], Collider) < EntityDistance(e->room->Objects[12], Collider)) {
								it = CreateItem("Research Sector-02 Scheme", "paper", EntityX(e->room->Objects[11], 1), EntityY(e->room->Objects[11], 1), EntityZ(e->room->Objects[11], 1));
								EntityType(it->collider, HIT_ITEM);
							} else {
								it = CreateItem("Research Sector-02 Scheme", "paper", EntityX(e->room->Objects[12], 1), EntityY(e->room->Objects[12], 1), EntityZ(e->room->Objects[12], 1));
								EntityType(it->collider, HIT_ITEM);
							}
						} else if (e->EventState > 0.0f) {
							if (EntityPitch(e->room->Objects[9], 1) > 0.0f) {
								prevGenLever = 1;
							} else {
								prevGenLever = 0;
							}
							temp = !UpdateLever(e->room->Objects[7]); // power feed
							x = float(UpdateLever(e->room->Objects[9])); // generator

							e->room->RoomDoors[1]->locked = 1;
							e->room->RoomDoors[3]->locked = 1;
							e->room->RoomDoors[1]->IsElevatorDoor = 0;
							e->room->RoomDoors[3]->IsElevatorDoor = 0;

							if (bbNe(double(prevGenLever), x)) {
								if (bbEq(x, 0.0f)) {
									PlaySound_Strict(LightSFX);
								} else {
									PlaySound_Strict(TeslaPowerUpSFX);
								}
							}

							if (e->EventState >= 70.0f) {
								if (bbInt(x)) {
									ShouldPlay = 8;
									e->EventState = Max(e->EventState, 12600.0f);
									SecondaryLightOn = CurveValue(1.0f, SecondaryLightOn, 10.0f);
									if (e->Sound2 == 0) LoadEventSound(e, "SFX\\Ambient\\Room ambience\\fuelpump.ogg", 1);
									e->SoundCHN2 = LoopSound2(e->Sound2, e->SoundCHN2, Camera, e->room->Objects[10], 6.0f);
									for (i = 4; i <= 6; i++) {
										e->room->RoomDoors[i]->locked = 0;
									}
								} else {
									SecondaryLightOn = CurveValue(0.0f, SecondaryLightOn, 10.0f);
									if (ChannelPlaying(e->SoundCHN2)) {
										StopChannel(e->SoundCHN2);
									}
									for (i = 4; i <= 6; i++) {
										e->room->RoomDoors[i]->locked = 1;
									}
								}
							} else {
								e->EventState = Min(e->EventState + FPSfactor, 70.0f);
							}

							if (temp & bbInt(x)) {
								e->room->RoomDoors[1]->locked = 0;
								e->room->RoomDoors[3]->locked = 0;
								e->EventState2 = UpdateElevators(e->EventState2, e->room->RoomDoors[0], e->room->RoomDoors[1], e->room->Objects[0], e->room->Objects[1], e);
								e->EventState3 = UpdateElevators(e->EventState3, e->room->RoomDoors[2], e->room->RoomDoors[3], e->room->Objects[2], e->room->Objects[3], e);

								if (e->room->NPC[0]->Idle > 0.0f) {
									i = 0;
									if (EntityDistance(Collider, e->room->RoomDoors[1]->frameobj) < 3.0f) {
										i = 1;
									} else if (EntityDistance(Collider, e->room->RoomDoors[3]->frameobj) < 3.0f) {
										i = 3;
									}
									if (i > 0) {
										PositionEntity(e->room->NPC[0]->Collider, EntityX(e->room->Objects[i], 1), EntityY(e->room->Objects[i], 1), EntityZ(e->room->Objects[i], 1));
										ResetEntity(e->room->NPC[0]->Collider);
										PlaySound2(ElevatorBeepSFX, Camera, e->room->Objects[i], 4.0f);
										e->room->RoomDoors[i]->locked = 0;
										UseDoor(e->room->RoomDoors[i], 0, 1);
										e->room->RoomDoors[i - 1]->open = 0;
										e->room->RoomDoors[i]->open = 1;
										e->room->NPC[0]->PathStatus = FindPath(e->room->NPC[0], EntityX(Collider), EntityY(Collider), EntityZ(Collider));
										if (e->room->NPC[0]->Sound2 != 0) FreeSound_Strict(e->room->NPC[0]->Sound2);
										e->room->NPC[0]->Sound2 = LoadSound_Strict("SFX\\SCP\\049\\DetectedInChamber.ogg");
										e->room->NPC[0]->SoundChn2 = LoopSound2(e->room->NPC[0]->Sound2, e->room->NPC[0]->SoundChn2, Camera, e->room->NPC[0]->obj);
										e->room->NPC[0]->Idle = 0.0f;
										e->room->NPC[0]->HideFromNVG = 0;
										e->room->NPC[0]->PrevState = 2;
										e->room->NPC[0]->State = 2.0f;
									}
								}
							}

							if (e->EventState < 13300.0f) {
								if (e->EventState >= 12600.0f) {
									e->room->RoomDoors[1]->open = 0;
									e->room->RoomDoors[3]->open = 0;
									e->room->RoomDoors[0]->open = 1;
									e->room->RoomDoors[2]->open = 1;

									e->EventState = 13300.0f;
								}
							} else if (e->EventState < 16800.0f) {
								for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) { // awake the zombies
									if (n->NPCtype == NPCtypeZombie && bbEq(n->State, 0.0f)) {
										n->State = 1.0f;
										SetNPCFrame(n, 155.0f);
									}
								}
								e->EventState = 16870.0f;
							}
						}
					}
				} else {
					e->EventState2 = UpdateElevators(e->EventState2, e->room->RoomDoors[0], e->room->RoomDoors[1], e->room->Objects[0], e->room->Objects[1], e);
					e->EventState3 = UpdateElevators(e->EventState3, e->room->RoomDoors[2], e->room->RoomDoors[3], e->room->Objects[2], e->room->Objects[3], e);
				}

				if (e->EventState < 0.0f) {
					if (e->EventState > -280.0f) {
						Infect = 0.0f;
						if (FallTimer >= 0.0f) {
							FallTimer = Min(-1.0f, FallTimer);
							PositionEntity(Head, EntityX(Camera, 1), EntityY(Camera, 1), EntityZ(Camera, 1), 1);
							ResetEntity(Head);
							RotateEntity(Head, 0.0f, EntityYaw(Camera) + float(Rand(-45, 45)), 0.0f);
						} else if (FallTimer < -230.0f) {
							FallTimer = -231.0f;
							BlinkTimer = 0.0f;
							e->EventState -= FPSfactor;

							if (e->EventState <= -280.0f) {
								UpdateDoorsTimer = 0.0f;
								UpdateDoors();
								UpdateRooms();
								ShowEntity(Collider);
								DropSpeed = 0.0f;
								BlinkTimer = -10.0f;
								FallTimer = 0.0f;
								PositionEntity(Collider, EntityX(e->room->obj, 1), EntityY(e->room->Objects[5], 1) + 0.2f, EntityZ(e->room->obj, 1));
								ResetEntity(Collider);

								PositionEntity(e->room->NPC[0]->Collider, EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1), 1);
								ResetEntity(e->room->NPC[0]->Collider);

								for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
									if (n->NPCtype == NPCtypeZombie) {
										PositionEntity(n->Collider, EntityX(e->room->Objects[4], 1), EntityY(e->room->Objects[4], 1), EntityZ(e->room->Objects[4], 1), 1);
										ResetEntity(n->Collider);
										n->State = 4.0f;
										DebugLog("moving zombie");
									}
								}

								n = CreateNPC(NPCtypeMTF, EntityX(e->room->Objects[5], 1), EntityY(e->room->Objects[5], 1) + 0.2f, EntityZ(e->room->Objects[5], 1));
								n->State = 6.0f;
								n->Reload = 420.0f;
								PointEntity(n->Collider, Collider);
								e->room->NPC[1] = n;

								n = CreateNPC(NPCtypeMTF, EntityX(e->room->Objects[5], 1), EntityY(e->room->Objects[5], 1) + 0.2f, EntityZ(e->room->Objects[5], 1));
								n->State = 6.0f;
								n->Reload = 420.0f + Rnd(15.0f, 30.0f);
								RotateEntity(n->Collider, 0.0f, EntityYaw(e->room->NPC[1]->Collider), 0.0f);
								MoveEntity(n->Collider, 0.5f, 0.0f, 0.0f);
								PointEntity(n->Collider, Collider);

								n = CreateNPC(NPCtypeMTF, EntityX(e->room->Objects[5], 1), EntityY(e->room->Objects[5], 1) + 0.2f, EntityZ(e->room->Objects[5], 1));
								n->State = 6.0f;
								n->Reload = 420.0f + Rnd(15.0f, 30.0f);
								RotateEntity(n->Collider, 0.0f, EntityYaw(e->room->NPC[1]->Collider), 0.0f);
								n->State2 = EntityYaw(n->Collider);
								MoveEntity(n->Collider, -0.65f, 0.0f, 0.0f);

								MoveEntity(e->room->NPC[1]->Collider, 0.0f, 0.0f, 0.1f);
								PointEntity(Collider, e->room->NPC[1]->Collider);

								PlaySound_Strict(LoadTempSound("SFX\\Character\\MTF\\049\\Player0492_1.ogg"));

								LoadEventSound(e, "SFX\\SCP\\049\\0492Breath.ogg");

								IsZombie = 1;
							}
						}
					} else {
						BlurTimer = 800.0f;
						ForceMove = 0.5f;
						Injuries = Max(2.0f, Injuries);
						Bloodloss = 0.0f;
						Infect = 0.0f;

						// Msg = ""

						//						If e\room\NPC[2]\State = 7
						//							If e\room\NPC[2]\State3 < 70*1.75
						//								e\room\NPC[2]\State3 = e\room\NPC[2]\State3 + FPSfactor
						//							Else
						//								e\room\NPC[2]\State = 6
						//								e\room\NPC[2]\Reload = e\room\NPC[1]\Reload+Rnd(5,10)
						//							EndIf
						//						ElseIf e\room\NPC[2]\State = 6 And e\room\NPC[2]\Reload > 70*4
						//							If e\room\NPC[2]\State3 > -(70*4)
						//								e\room\NPC[2]\State3 = e\room\NPC[2]\State3 - FPSfactor
						//							Else
						//								e\room\NPC[2]\State3 = 0.0
						//								e\room\NPC[2]\Reload = 45
						//								e\room\NPC[2]\State = 7
						//							EndIf
						//						EndIf

						pvt = CreatePivot();
						PositionEntity(pvt, EntityX(e->room->NPC[1]->Collider), EntityY(e->room->NPC[1]->Collider) + 0.2f, EntityZ(e->room->NPC[1]->Collider));

						PointEntity(Collider, e->room->NPC[1]->Collider);
						PointEntity(Camera, pvt, EntityRoll(Camera));

						FreeEntity(pvt);

						if (KillTimer < 0.0f) {
							PlaySound_Strict(LoadTempSound("SFX\\Character\\MTF\\049\\Player0492_2.ogg"));
							RemoveEvent(e);
						} else {
							if (e->SoundCHN == 0) {
								e->SoundCHN = PlaySound_Strict(e->Sound);
							} else {
								if (!ChannelPlaying(e->SoundCHN)) e->SoundCHN = PlaySound_Strict(e->Sound);
							}
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room079") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (bbEq(e->EventState, 0.0f)) {
						e->room->NPC[0] = CreateNPC(NPCtypeGuard, EntityX(e->room->Objects[2], 1), EntityY(e->room->Objects[2], 1) + 0.5f, EntityZ(e->room->Objects[2], 1));
						PointEntity(e->room->NPC[0]->Collider, e->room->obj);
						RotateEntity(e->room->NPC[0]->Collider, 0.0f, EntityYaw(e->room->NPC[0]->Collider), 0.0f, 1);
						// SetAnimTime e\room\NPC[0]\obj, 906
						SetNPCFrame(e->room->NPC[0], 288.0f);
						e->room->NPC[0]->State = 8.0f;

						e->EventState = 1.0f;
					}

					ShouldPlay = 4;
					if (RemoteDoorOn) {
						if (e->room->RoomDoors[0]->open) {
							if ((e->room->RoomDoors[0]->openstate > 50.0f) | (EntityDistance(Collider, e->room->RoomDoors[0]->frameobj) < 0.5f)) {
								e->room->RoomDoors[0]->openstate = Min(e->room->RoomDoors[0]->openstate, 50.0f);
								e->room->RoomDoors[0]->open = 0;
								PlaySound_Strict(LoadTempSound("SFX\\Door\\DoorError.ogg"));
							}
						}
					} else if (e->EventState < 10000.0f) {
						if (bbEq(e->EventState, 1.0f)) {
							e->EventState = 2.0f;
						} else if (bbEq(e->EventState, 2.0f)) {
							if (EntityDistance(e->room->Objects[0], Collider) < 3.0f) {
								GiveAchievement(Achv079);
								e->EventState = 3.0f;
								e->EventState2 = 1.0f;
								// e\Sound = LoadSound_Strict("SFX\SCP\079\Speech.ogg")
								// LoadEventSound(e,"SFX\SCP\079\Speech.ogg")
								// e\SoundCHN = PlaySound_Strict (e\Sound)
								e->SoundCHN = StreamSound_Strict("SFX\\SCP\\079\\Speech.ogg", SFXVolume, 0);
								e->SoundCHN_isStream = 1;
							}
							// ElseIf e\EventState = 3
						} else if (e->EventState < 2000.0f) { // 3500
							// If ChannelPlaying(e\SoundCHN) Then
							if (IsStreamPlaying_Strict(e->SoundCHN)) {
								if (Rand(3) == 1) {
									EntityTexture(e->room->Objects[1], OldAiPics(0));
									ShowEntity(e->room->Objects[1]);
								} else if (Rand(10) == 1) {
									HideEntity(e->room->Objects[1]);
								}
							} else {
								// If e\Sound <> 0 Then FreeSound_Strict e\Sound : e\Sound = 0
								if (e->SoundCHN != 0) {
									StopStream_Strict(e->SoundCHN);
									e->SoundCHN = 0;
								}
								EntityTexture(e->room->Objects[1], OldAiPics(1));
								ShowEntity(e->room->Objects[1]);
								e->EventState += FPSfactor;
							}
						} else {
							if (EntityDistance(e->room->Objects[0], Collider) < 2.5f) {
								e->EventState = 10001.0f;
								// e\Sound = LoadSound_Strict("SFX\SCP\079\Refuse.ogg")
								// LoadEventSound(e,"SFX\SCP\079\Refuse.ogg")
								// e\SoundCHN = PlaySound_Strict (e\Sound)
								if (e->SoundCHN != 0) {
									StopStream_Strict(e->SoundCHN);
									e->SoundCHN = 0;
								}
								e->SoundCHN = StreamSound_Strict("SFX\\SCP\\079\\Refuse.ogg", SFXVolume, 0);
								// EntityTexture(e\room\Objects[1], OldAiPics(1))
								// ShowEntity (e\room\Objects[1])
							}
						}
					} else {
						if (e->SoundCHN != 0) {
							if (!IsStreamPlaying_Strict(e->SoundCHN)) {
								e->SoundCHN = 0;
								EntityTexture(e->room->Objects[1], OldAiPics(1));
								ShowEntity(e->room->Objects[1]);
							} else {
								if (Rand(3) == 1) {
									EntityTexture(e->room->Objects[1], OldAiPics(0));
									ShowEntity(e->room->Objects[1]);
								} else if (Rand(10) == 1) {
									HideEntity(e->room->Objects[1]);
								}
							}
						}
					}
				}

				if (bbEq(e->EventState2, 1.0f)) {
					if (RemoteDoorOn) {
						// LoadEventSound(e,"SFX\SCP\079\GateB.ogg")
						// e\SoundCHN = PlaySound_Strict (e\Sound)
						if (e->SoundCHN != 0) {
							StopStream_Strict(e->SoundCHN);
							e->SoundCHN = 0;
						}
						e->SoundCHN = StreamSound_Strict("SFX\\SCP\\079\\GateB.ogg", SFXVolume, 0);
						e->SoundCHN_isStream = 1;
						e->EventState2 = 2.0f;

						for (e2 = bbFirst<Events>(); e2 != nullptr; e2 = bbAfter(e2)) {
							if (e2->EventName == "exit1" || e2->EventName == "gateaentrance") {
								e2->EventState3 = 1.0f;
							}
						}
					}
				}

				// [End Block]
				break;
			}
			if (e->EventName == "room106") {
				// [Block]

				// eventstate2 = are the magnets on

				if (SoundTransmission) {
					if (bbEq(e->EventState, 1.0f)) {
						e->EventState3 = Min(e->EventState3 + FPSfactor, 4000.0f);
					}
					if (ChannelPlaying(e->SoundCHN) == 0) e->SoundCHN = PlaySound_Strict(RadioStatic);
				}

				if (e->room->NPC[0] == nullptr) { // add the lure subject
					TFormPoint(1088.0f, 1096.0f, 1728.0f, e->room->obj, 0);
					e->room->NPC[0] = CreateNPC(NPCtypeD, TFormedX(), TFormedY(), TFormedZ());
					TurnEntity(e->room->NPC[0]->Collider, 0.0f, float(e->room->angle + 90), 0.0f, 1);
					e->room->NPC[0]->HideFromNVG = 1;
				}

				if (PlayerRoom == e->room && e->room->NPC[0] != nullptr) {
					// ShowEntity e\room\NPC[0]\obj

					ShouldPlay = 66;

					e->room->NPC[0]->State = 6.0f;
					if (bbEq(e->room->NPC[0]->Idle, 0.0f)) {
						AnimateNPC(e->room->NPC[0], 17.0f, 19.0f, 0.01f, 0);
						if (bbEq(e->room->NPC[0]->Frame, 19.0f)) e->room->NPC[0]->Idle = 1.0f;
					} else {
						AnimateNPC(e->room->NPC[0], 19.0f, 17.0f, -0.01f, 0);
						if (bbEq(e->room->NPC[0]->Frame, 17.0f)) e->room->NPC[0]->Idle = 0.0f;
					}

					PositionEntity(e->room->NPC[0]->Collider, EntityX(e->room->Objects[5], 1), EntityY(e->room->Objects[5], 1) + 0.1f, EntityZ(e->room->Objects[5], 1), 1);
					RotateEntity(e->room->NPC[0]->Collider, EntityPitch(e->room->Objects[5], 1), EntityYaw(e->room->Objects[5], 1), 0.0f, 1);
					ResetEntity(e->room->NPC[0]->Collider);

					temp = bbInt(e->EventState2);

					int leverstate = UpdateLever(e->room->Objects[1], (EntityY(e->room->Objects[6], 1) < -990.0f * RoomScale) & (EntityY(e->room->Objects[6], 1) > -1275.0f * RoomScale));
					if (GrabbedEntity == e->room->Objects[1] && DrawHandIcon == 1) e->EventState2 = float(leverstate);

					if (bbNe(e->EventState2, double(temp))) {
						if (bbEq(e->EventState2, 0.0f)) {
							PlaySound_Strict(MagnetDownSFX);
						} else {
							PlaySound_Strict(MagnetUpSFX);
						}
					}

					if (e->EventState3 > 3200.0f || e->EventState3 < 2500.0f || bbNe(e->EventState, 1.0f)) {
						SoundTransmission = UpdateLever(e->room->Objects[3]);
					}
					if (!SoundTransmission) {
						if (e->SoundCHN2 != 0) {
							if (ChannelPlaying(e->SoundCHN2)) StopChannel(e->SoundCHN2);
						}
						if (e->SoundCHN != 0) {
							if (ChannelPlaying(e->SoundCHN)) StopChannel(e->SoundCHN);
						}
					}

					if (bbEq(e->EventState, 0.0f)) {
						if (SoundTransmission & int(Rand(100) == 1)) {
							if (e->SoundCHN2 == 0) {
								LoadEventSound(e, "SFX\\Character\\LureSubject\\Idle" + bbStr(Rand(1, 6)) + ".ogg", 1);
								e->SoundCHN2 = PlaySound_Strict(e->Sound2);
							}
							if (ChannelPlaying(e->SoundCHN2) == 0) {
								LoadEventSound(e, "SFX\\Character\\LureSubject\\Idle" + bbStr(Rand(1, 6)) + ".ogg", 1);
								e->SoundCHN2 = PlaySound_Strict(e->Sound2);
							}
						}

						if (SoundTransmission) {
							UpdateButton(e->room->Objects[4]);
							if (int(ClosestButton == e->room->Objects[4]) & MouseHit1) {
								e->EventState = 1.0f; // start the femur breaker
								if (SoundTransmission == 1) { // only play sounds if transmission is on
									if (e->SoundCHN2 != 0) {
										if (ChannelPlaying(e->SoundCHN2)) StopChannel(e->SoundCHN2);
									}
									FemurBreakerSFX = LoadSound_Strict("SFX\\Room\\106Chamber\\FemurBreaker.ogg");
									e->SoundCHN2 = PlaySound_Strict(FemurBreakerSFX);
								}
							}
						}
					} else if (bbEq(e->EventState, 1.0f)) { // bone broken
						if (SoundTransmission & int(e->EventState3 < 2000.0f)) {
							if (e->SoundCHN2 == 0) {
								LoadEventSound(e, "SFX\\Character\\LureSubject\\Sniffling.ogg", 1);
								e->SoundCHN2 = PlaySound_Strict(e->Sound2);
							}
							if (ChannelPlaying(e->SoundCHN2) == 0) {
								LoadEventSound(e, "SFX\\Character\\LureSubject\\Sniffling.ogg", 1);
								e->SoundCHN2 = PlaySound_Strict(e->Sound2);
							}
						}

						if (e->EventState3 >= 2500.0f) {
							if (bbEq(e->EventState2, 1.0f) && e->EventState3 - FPSfactor < 2500.0f) {
								PositionEntity(Curr106->Collider, EntityX(e->room->Objects[6], 1), EntityY(e->room->Objects[6], 1), EntityZ(e->room->Objects[6], 1));
								Contained106 = 0;
								ShowEntity(Curr106->obj);
								Curr106->Idle = 0.0f;
								Curr106->State = -11.0f;
								e->EventState = 2.0f;
								goto bb_exit1;
							}

							ShouldPlay = 10;

							PositionEntity(Curr106->Collider, EntityX(e->room->Objects[5], 1), (700.0f + 108.0f * (Min(e->EventState3 - 2500.0f, 800.0f) / 320.0f)) * RoomScale, EntityZ(e->room->Objects[5], 1));
							HideEntity(Curr106->obj2);

							// PointEntity(Curr106\Collider, Camera)
							RotateEntity(Curr106->Collider, 0.0f, EntityYaw(e->room->Objects[5], 1) + 180.0f, 0.0f, 1);
							Curr106->State = -11.0f;
							AnimateNPC(Curr106, 206.0f, 250.0f, 0.1f);
							Curr106->Idle = 1.0f;

							if (e->EventState3 - FPSfactor < 2500.0f) {
								d = CreateDecal(0, EntityX(e->room->Objects[5], 1), 936.0f * RoomScale, EntityZ(e->room->Objects[5], 1), 90.0f, 0.0f, Rnd(360.0f));
								d->Timer = 90000.0f;
								d->Alpha = 0.01f;
								d->AlphaChange = 0.005f;
								d->Size = 0.1f;
								d->SizeChange = 0.003f;

								if (e->SoundCHN2 != 0) {
									if (ChannelPlaying(e->SoundCHN2)) StopChannel(e->SoundCHN2);
								}
								LoadEventSound(e, "SFX\\Character\\LureSubject\\106Bait.ogg", 1);
								e->SoundCHN2 = PlaySound_Strict(e->Sound2);
							} else if (e->EventState3 - FPSfactor < 2900.0f && e->EventState3 >= 2900.0f) {
								if (FemurBreakerSFX != 0) {
									FreeSound_Strict(FemurBreakerSFX);
									FemurBreakerSFX = 0;
								}

								d = CreateDecal(0, EntityX(e->room->Objects[7], 1), EntityY(e->room->Objects[7], 1), EntityZ(e->room->Objects[7], 1), 0.0f, 0.0f, 0.0f);
								RotateEntity(d->obj, EntityPitch(e->room->Objects[7], 1) + float(Rand(10, 20)), EntityYaw(e->room->Objects[7], 1) + 30.0f, EntityRoll(d->obj));
								MoveEntity(d->obj, 0.0f, 0.05f, 0.2f); // 0.15
								RotateEntity(d->obj, EntityPitch(e->room->Objects[7], 1), EntityYaw(e->room->Objects[7], 1), EntityRoll(d->obj));

								EntityParent(d->obj, e->room->Objects[7]);
								// TurnEntity (d\obj, 0, 180, 0)

								d->Timer = 90000.0f;
								d->Alpha = 0.01f;
								d->AlphaChange = 0.005f;
								d->Size = 0.05f;
								d->SizeChange = 0.002f;
							} else if (e->EventState3 > 3200.0f) {
								// PositionEntity e\room\Objects[8], 0, 1000.0, 0, True
								// PositionEntity e\room\Objects[7], 0, 1000.0, 0, True

								if (bbEq(e->EventState2, 1.0f)) { // magnets off -> 106 caught
									Contained106 = 1;
								} else { // magnets off -> 106 comes out and attacks
									PositionEntity(Curr106->Collider, EntityX(e->room->Objects[6], 1), EntityY(e->room->Objects[6], 1), EntityZ(e->room->Objects[6], 1));

									Contained106 = 0;
									ShowEntity(Curr106->obj);
									Curr106->Idle = 0.0f;
									Curr106->State = -11.0f;

									e->EventState = 2.0f;
									goto bb_exit1;
								}
							}
						}
					}

					if (bbInt(e->EventState2)) {
						PositionEntity(e->room->Objects[6], EntityX(e->room->Objects[6], 1), CurveValue(-980.0f * RoomScale + Sin(float(MilliSecs2()) * 0.04f) * 0.07f, EntityY(e->room->Objects[6], 1), 200.0f), EntityZ(e->room->Objects[6], 1), 1);
						RotateEntity(e->room->Objects[6], Sin(float(MilliSecs2()) * 0.03f), EntityYaw(e->room->Objects[6], 1), -Sin(float(MilliSecs2()) * 0.025f), 1);
					} else {
						PositionEntity(e->room->Objects[6], EntityX(e->room->Objects[6], 1), CurveValue(-1280.0f * RoomScale, EntityY(e->room->Objects[6], 1), 200.0f), EntityZ(e->room->Objects[6], 1), 1);
						RotateEntity(e->room->Objects[6], 0.0f, EntityYaw(e->room->Objects[6], 1), 0.0f, 1);
					}
				} else {
					if (PlayerRoom->RoomTemplate->Name == "pocketdimension" || PlayerRoom->RoomTemplate->Name == "dimension1499") {
						if (e->SoundCHN2 != 0) {
							if (ChannelPlaying(e->SoundCHN2)) StopChannel(e->SoundCHN2);
						}
						if (e->SoundCHN != 0) {
							if (ChannelPlaying(e->SoundCHN)) StopChannel(e->SoundCHN);
						}
					} else if (PlayerRoom->RoomTemplate->Name == "room860") {
						for (e2 = bbFirst<Events>(); e2 != nullptr; e2 = bbAfter(e2)) {
							if (e2->EventName == "room860") {
								if (bbEq(e2->EventState, 1.0f)) {
									if (e->SoundCHN2 != 0) {
										if (ChannelPlaying(e->SoundCHN2)) StopChannel(e->SoundCHN2);
									}
									if (e->SoundCHN != 0) {
										if (ChannelPlaying(e->SoundCHN)) StopChannel(e->SoundCHN);
									}
								}
								break;
							}
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room205") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (bbEq(e->EventState, 0.0f) || e->room->Objects[0] == 0) {
						if (e->EventStr == "" && QuickLoadPercent == -1) {
							QuickLoadPercent = 0;
							QuickLoad_CurrEvent = e;
							e->EventStr = "load0";
						}

						if (e->room->Objects[3] != 0) {
							HideEntity(e->room->Objects[3]);
							HideEntity(e->room->Objects[4]);
							HideEntity(e->room->Objects[5]);
							HideEntity(e->room->Objects[6]);
						}

						if (e->room->RoomDoors[1]->open == 1) {
							e->EventState = 1.0f;
							GiveAchievement(Achv205);
						}
					} else {
						ShouldPlay = 16;
						if (e->EventState < 65.0f) {
							if (Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1)) < 2.0f) {
								PlaySound_Strict(LoadTempSound("SFX\\SCP\\205\\Enter.ogg"));

								e->EventState = Max(e->EventState, 65.0f);

								ShowEntity(e->room->Objects[3]);
								ShowEntity(e->room->Objects[4]);
								ShowEntity(e->room->Objects[5]);
								HideEntity(e->room->Objects[6]);

								SetAnimTime(e->room->Objects[3], 492.0f);
								SetAnimTime(e->room->Objects[4], 434.0f);
								SetAnimTime(e->room->Objects[5], 434.0f);

								e->room->RoomDoors[0]->open = 0;
							}

							if (e->EventState > 7.0f) {
								if (Rand(0, 300) == 1) {
									e->room->RoomDoors[0]->open = !e->room->RoomDoors[0]->open;
								}
							}

							e->EventState2 += FPSfactor;
						}

						if (bbEq(e->EventState, 1.0f)) {
							ShowEntity(e->room->Objects[1]);
							HideEntity(e->room->Objects[5]);
							HideEntity(e->room->Objects[4]);
							HideEntity(e->room->Objects[3]);
							// sitting
							ShowEntity(e->room->Objects[6]);
							Animate2(e->room->Objects[6], AnimTime(e->room->Objects[6]), 526, 530, 0.2f);
							if (e->EventState2 > 1400.0f) e->EventState += 1.0f;
						} else if (bbEq(e->EventState, 3.0f)) {
							ShowEntity(e->room->Objects[1]);
							HideEntity(e->room->Objects[5]);
							HideEntity(e->room->Objects[4]);
							HideEntity(e->room->Objects[3]);
							// laying down
							ShowEntity(e->room->Objects[6]);
							Animate2(e->room->Objects[6], AnimTime(e->room->Objects[6]), 377, 525, 0.2f);
							if (e->EventState2 > 2100.0f) e->EventState += 1.0f;
						} else if (bbEq(e->EventState, 5.0f)) {
							ShowEntity(e->room->Objects[1]);
							HideEntity(e->room->Objects[5]);
							HideEntity(e->room->Objects[4]);
							HideEntity(e->room->Objects[3]);
							// standing
							ShowEntity(e->room->Objects[6]);
							Animate2(e->room->Objects[6], AnimTime(e->room->Objects[6]), 228, 376, 0.2f);
							if (e->EventState2 > 2800.0f) {
								e->EventState += 1.0f;
								PlaySound2(LoadTempSound("SFX\\SCP\\205\\Horror.ogg"), Camera, e->room->Objects[6], 10.0f, 0.3f);
							}
						} else if (bbEq(e->EventState, 7.0f)) {
							ShowEntity(e->room->Objects[1]);
							ShowEntity(e->room->Objects[6]);
							HideEntity(e->room->Objects[4]);
							HideEntity(e->room->Objects[3]);
							// first demon appears
							ShowEntity(e->room->Objects[5]);
							// le sexy demon pose
							Animate2(e->room->Objects[5], AnimTime(e->room->Objects[5]), 500, 648, 0.2f);
							// TurnEntity(e\room\Objects[6], 0.0, DeltaYaw(e\room\Objects[6], e\room\Objects[5])*0.01, 0.0, True)
							if (e->EventState2 > 4200.0f) {
								e->EventState += 1.0f;
								PlaySound2(LoadTempSound("SFX\\SCP\\205\\Horror.ogg"), Camera, e->room->Objects[6], 10.0f, 0.5f);
							}
						} else if (bbEq(e->EventState, 9.0f)) {
							ShowEntity(e->room->Objects[1]);
							ShowEntity(e->room->Objects[6]);
							ShowEntity(e->room->Objects[5]);
							HideEntity(e->room->Objects[3]);
							// second demon appears
							ShowEntity(e->room->Objects[4]);
							// idle
							Animate2(e->room->Objects[4], AnimTime(e->room->Objects[4]), 2, 200, 0.2f);
							Animate2(e->room->Objects[5], AnimTime(e->room->Objects[5]), 4, 125, 0.2f);

							// TurnEntity(e\room\Objects[6], 0.0, DeltaYaw(e\room\Objects[6], e\room\Objects[4])*0.01, 0.0, True)

							if (e->EventState2 > 5600.0f) {
								e->EventState += 1.0f;
								PlaySound_Strict(LoadTempSound("SFX\\SCP\\205\\Horror.ogg"));
							}
						} else if (bbEq(e->EventState, 11.0f)) {
							ShowEntity(e->room->Objects[1]);
							ShowEntity(e->room->Objects[6]);
							ShowEntity(e->room->Objects[5]);
							ShowEntity(e->room->Objects[4]);
							// third demon
							ShowEntity(e->room->Objects[3]);
							// idle
							Animate2(e->room->Objects[3], AnimTime(e->room->Objects[3]), 2, 226, 0.2f);
							Animate2(e->room->Objects[4], AnimTime(e->room->Objects[4]), 2, 200, 0.2f);
							Animate2(e->room->Objects[5], AnimTime(e->room->Objects[5]), 4, 125, 0.2f);

							// TurnEntity(e\room\Objects[6], 0.0, DeltaYaw(e\room\Objects[5], e\room\Objects[4])*0.01, 0.0, True)

							if (e->EventState2 > 5950.0f) e->EventState += 1.0f;
						} else if (bbEq(e->EventState, 13.0f)) {
							ShowEntity(e->room->Objects[1]);
							ShowEntity(e->room->Objects[6]);
							ShowEntity(e->room->Objects[5]);
							ShowEntity(e->room->Objects[4]);
							ShowEntity(e->room->Objects[3]);
							if (bbNe(AnimTime(e->room->Objects[6]), 227.0f)) SetAnimTime(e->room->Objects[6], 227.0f);

							Animate2(e->room->Objects[3], AnimTime(e->room->Objects[3]), 2, 491, 0.05f);
							Animate2(e->room->Objects[4], AnimTime(e->room->Objects[4]), 197, 433, 0.05f);
							Animate2(e->room->Objects[5], AnimTime(e->room->Objects[5]), 2, 433, 0.05f);
						} else if (bbEq(e->EventState, 66.0f)) {
							ShowEntity(e->room->Objects[1]);
							Animate2(e->room->Objects[3], AnimTime(e->room->Objects[3]), 492, 534, 0.1f, 0);
							Animate2(e->room->Objects[4], AnimTime(e->room->Objects[4]), 434, 466, 0.1f, 0);
							Animate2(e->room->Objects[5], AnimTime(e->room->Objects[5]), 434, 494, 0.1f, 0);

							if (AnimTime(e->room->Objects[3]) > 515.0f) {
								// MoveEntity(e\room\Objects[3], 0,-FPSfactor*0.001,0)
								// MoveEntity(e\room\Objects[4], 0,-FPSfactor*0.001,0)
								// MoveEntity(e\room\Objects[5], 0,-FPSfactor*0.001,0)
								if (AnimTime(e->room->Objects[3]) > 533.0f) {
									e->EventState = 67.0f;
									e->EventState2 = 0.0f;
									e->EventState3 = 0.0f;
									HideEntity(e->room->Objects[1]);
								}
							}
						} else if (bbEq(e->EventState, 67.0f)) {
							if (Rand(150) == 1) {
								DeathMSG = "The SCP-205 cycle seems to have resumed its normal course after the anomalies observed during ";
								DeathMSG += "[REDACTED]. The body of subject D-9341 was discovered inside the chamber. ";
								DeathMSG += "The subject exhibits signs of blunt force trauma typical for personnel who have ";
								DeathMSG += "entered the chamber when the lights are off.";

								Injuries += Rnd(0.4f, 0.8f);
								PlaySound_Strict(DamageSFX(Rand(2, 3)));
								CameraShake = 0.5f;

								e->EventState2 = Rnd(-0.1f, 0.1f);
								e->EventState3 = Rnd(-0.1f, 0.1f);

								if (Injuries > 5.0f) Kill();
							}

							TranslateEntity(Collider, e->EventState2, 0.0f, e->EventState3);
							e->EventState2 = CurveValue(e->EventState2, 0.0f, 10.0f);
							e->EventState3 = CurveValue(e->EventState3, 0.0f, 10.0f);
						} else {
							if (Rand(3) == 1) {
								HideEntity(e->room->Objects[1]);
							} else {
								ShowEntity(e->room->Objects[1]);
							}

							e->EventState3 += FPSfactor;
							if (e->EventState3 > 50.0f) {
								ShowEntity(e->room->Objects[1]);
								e->EventState += 1.0f;
								e->EventState3 = 0.0f;
							}
						}
					}
				} else if (e->room->Objects[3] != 0) {
					HideEntity(e->room->Objects[3]);
					HideEntity(e->room->Objects[4]);
					HideEntity(e->room->Objects[5]);
					HideEntity(e->room->Objects[6]);
				} else {
					e->EventState = 0.0f;
					e->EventStr = "";
				}
				// [End block]
				break;
			}
			if (e->EventName == "room860") {
				// [Block]

				// e\EventState = is the player in the forest
				// e\EventState2 = which side of the door did the player enter from
				// e\EventState3 = monster spawn timer

				bbRef<Forest> fr = e->room->fr;

				if (PlayerRoom == e->room && fr != nullptr) {
					// Local dp.DrawPortal

					if (bbEq(e->EventState, 1.0f)) { // the player is in the forest
						CurrStepSFX = 2;

						Curr106->Idle = 1.0f;

						// ShowEntity fr\DetailEntities[0]
						// ShowEntity fr\DetailEntities[1]

						UpdateForest(fr, Collider);

						if (e->EventStr == "" && QuickLoadPercent == -1) {
							QuickLoadPercent = 0;
							QuickLoad_CurrEvent = e;
							e->EventStr = "load0";
						}

						if (e->room->NPC[0] != nullptr) {
							if ((bbEq(e->room->NPC[0]->State2, 1.0f) && e->room->NPC[0]->State > 1.0f) || e->room->NPC[0]->State > 2.0f) { // the monster is chasing the player
								ShouldPlay = 12;
							} else {
								ShouldPlay = 9;
							}
						}

						// the player fell
						if (!NoClip) {
							if (EntityY(Collider) <= 28.5f) {
								Kill();
								BlinkTimer = -2.0f;
							} else if (EntityY(Collider) > EntityY(fr->Forest_Pivot, 1) + 0.5f) {
								MoveEntity(Collider, 0.0f, (EntityY(fr->Forest_Pivot, 1) + 0.5f - EntityY(Collider)) * FPSfactor, 0.0f);
							}
						}

						if (e->room->NPC[0] != nullptr) {
							if (bbEq(e->room->NPC[0]->State, 0.0f) | (EntityDistance(Collider, e->room->NPC[0]->Collider) > 20.0f)) {
								e->EventState3 += (1.0f + CurrSpeed) * FPSfactor;
								if (std::fmod(e->EventState3, 500.0f) < 10.0f && std::fmod(e->EventState3 - FPSfactor, 500.0f) > 490.0f) {
									// If e\EventState3 > 3500 And Rnd(10000)<e\EventState3 Then
									if ((e->EventState3 > double(3000 - 500 * SelectedDifficulty->aggressiveNPCs)) & (Rnd(float(10000 + 500 * SelectedDifficulty->aggressiveNPCs)) < e->EventState3)) {
										e->room->NPC[0]->State = 2.0f;
										PositionEntity(e->room->NPC[0]->Collider, 0.0f, -110.0f, 0.0f);
										// e\EventState3=e\EventState3-Rnd(2000,3000)
										e->EventState3 -= Rnd(1000.0f, float(2000 - 500 * SelectedDifficulty->aggressiveNPCs));
										DebugLog("attack");
									} else {
										e->room->NPC[0]->State = 1.0f;
										PositionEntity(e->room->NPC[0]->Collider, 0.0f, -110.0f, 0.0f);
										DebugLog("spawn");
									}
								}
							}
						}

						// If KeyHit(25) Then
						//	e\room\NPC[0]\State=2
						//	PositionEntity e\room\NPC[0]\Collider, 0,-110,0
						//	e\EventState3=e\EventState3-Rnd(2000,3000)
						// EndIf

						for (i = 0; i <= 1; i++) {
							if (EntityDistance(fr->Door[i], Collider) < 0.5f) {
								if (EntityInView(fr->Door[i], Camera)) {
									DrawHandIcon = 1;
									if (MouseHit1) {
										if (bbEq(double(i), e->EventState2)) {
											BlinkTimer = -10.0f;

											PlaySound_Strict(LoadTempSound("SFX\\Door\\WoodenDoorOpen.ogg"));

											RotateEntity(e->room->Objects[3], 0.0f, 0.0f, 0.0f);
											RotateEntity(e->room->Objects[4], 0.0f, 180.0f, 0.0f);
											// SetAnimTime e\room\Objects[3], 0.0
											// SetAnimTime e\room\Objects[4], 0.0

											// dp.DrawPortal=e\room\dp;Object.DrawPortal(e\room\Objects[0])
											PositionEntity(Collider, EntityX(e->room->Objects[2], 1), 0.5f, EntityZ(e->room->Objects[2], 1));

											RotateEntity(Collider, 0.0f, EntityYaw(e->room->obj, 1) + e->EventState2 * 180.0f, 0.0f);
											MoveEntity(Collider, 0.0f, 0.0f, 1.5f);

											ResetEntity(Collider);

											UpdateDoorsTimer = 0.0f;
											UpdateDoors();

											SecondaryLightOn = PrevSecondaryLightOn;
											// SecondaryLightOn = 0.0

											e->EventState = 0.0f;
											e->EventState3 = 0.0f;
										} else {
											PlaySound_Strict(LoadTempSound("SFX\\Door\\WoodenDoorBudge.ogg"));
											Msg = "The door will not budge.";
											MsgTimer = 350.0f;
										}
									}
								}
							}
						}

						if (e->room->NPC[0] != nullptr) {
							x = Max(1.0f - e->room->NPC[0]->State3 / 300.0f, 0.1f);
						} else {
							x = 2.0f;
						}

						if (!DebugHUD) {
							CameraClsColor(Camera, 98.0f * x, 133.0f * x, 162.0f * x);
							CameraRange(Camera, RoomScale, 8.5f);
							CameraFogRange(Camera, 0.5f, 8.0f);
							CameraFogColor(Camera, 98.0f * x, 133.0f * x, 162.0f * x);
						}

					} else {
						if (!Contained106) Curr106->Idle = 0.0f;

						// dp.DrawPortal=e\room\dp;Object.DrawPortal(e\room\Objects[0])

						// HideEntity fr\DetailEntities[0]
						// HideEntity fr\DetailEntities[1]

						if (bbEq(EntityYaw(e->room->Objects[3]), 0.0f)) {
							HideEntity(fr->Forest_Pivot);
							if (bbAbs(Distance(EntityX(e->room->Objects[3], 1), EntityZ(e->room->Objects[3], 1), EntityX(Collider, 1), EntityZ(Collider, 1))) < 1.0f) {
								DrawHandIcon = 1;

								if (SelectedItem == nullptr) {
									if (MouseHit1) {
										PlaySound_Strict(LoadTempSound("SFX\\Door\\WoodenDoorBudge.ogg"));
										Msg = "The door will not budge.";
										MsgTimer = 350.0f;
									}
								} else if (SelectedItem->itemtemplate->tempname == "scp860") {
									if (MouseHit1) {
										PlaySound_Strict(LoadTempSound("SFX\\Door\\WoodenDoorOpen.ogg"));
										ShowEntity(fr->Forest_Pivot);
										SelectedItem = nullptr;

										BlinkTimer = -10.0f;

										e->EventState = 1.0f;

										// reset monster spawn timer
										e->EventState3 = 0.0f;

										if (e->room->NPC[0] != nullptr) {
											// reset monster to the (hidden) idle state
											e->room->NPC[0]->State = 0.0f;
										}

										PrevSecondaryLightOn = SecondaryLightOn;
										SecondaryLightOn = 1.0f;

										pvt = CreatePivot();
										PositionEntity(pvt, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
										PointEntity(pvt, e->room->obj);
										ang = WrapAngle(EntityYaw(pvt) - EntityYaw(e->room->obj, 1));
										if (ang > 90.0f && ang < 270.0f) {
											PositionEntity(Collider, EntityX(fr->Door[0], 1), EntityY(fr->Door[0], 1) + EntityY(Collider, 1) + 0.5f, EntityZ(fr->Door[0], 1), 1);
											RotateEntity(Collider, 0.0f, EntityYaw(fr->Door[0], 1) - 180.0f, 0.0f, 1);
											MoveEntity(Collider, -0.5f, 0.0f, 0.5f);
											e->EventState2 = 1.0f;
										} else {
											PositionEntity(Collider, EntityX(fr->Door[1], 1), EntityY(fr->Door[1], 1) + EntityY(Collider, 1) + 0.5f, EntityZ(fr->Door[1], 1), 1);
											RotateEntity(Collider, 0.0f, EntityYaw(fr->Door[1], 1) - 180.0f, 0.0f, 1);
											MoveEntity(Collider, -0.5f, 0.0f, 0.5f);
											e->EventState2 = 0.0f;
										}
										FreeEntity(pvt);

										ResetEntity(Collider);
									}
								}
							}
						}
					}

				} else {
					if (fr == nullptr) {
						RemoveEvent(e);
					} else {
						if (fr->Forest_Pivot != 0) HideEntity(fr->Forest_Pivot);
					}
				}

				// [End Block]

				break;
			}
			if (e->EventName == "room966") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (bbEq(e->EventState, 0.0f)) {
						// a dirty workaround to hide the pause when loading 966 model
						if (QuickLoadPercent == -1) {
							// LightBlink = 5.0
							e->EventState = 1.0f;
							// PlaySound_Strict LightSFX
							QuickLoadPercent = 0;
							QuickLoad_CurrEvent = e;
						}
					} else if (bbEq(e->EventState, 2.0f)) {
						e->EventState = 2.0f;
						RemoveEvent(e);
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room1123") {
				// [Block]
				if (PlayerRoom == e->room) {
					// the event is started when the player picks up SCP-1123 (in Items.bb/UpdateItems())
					if (e->EventState > 0.0f && e->EventState < 7.0f) {
						CanSave = 0;
					}
					if (bbEq(e->EventState, 1.0f)) {
						// If e\SoundCHN = 0 Then
						//	e\SoundCHN =
						// Else
						//	If Not ChannelPlaying(e\SoundCHN) Then e\SoundCHN = PlaySound_Strict(moddedambience)
						// End If

						// Saving Injuries and Bloodloss, so that the player won't be healed automatically
						PrevInjuries = Injuries;
						PrevBloodloss = Bloodloss;
						PrevSecondaryLightOn = SecondaryLightOn;
						SecondaryLightOn = 1.0f;

						e->room->NPC[0] = CreateNPC(NPCtypeD, EntityX(e->room->Objects[6], 1), EntityY(e->room->Objects[6], 1), EntityZ(e->room->Objects[6], 1));
						// e\room\NPC[1] = CreateNPC(NPCtypeD, EntityX(e\room\Objects[7],True),EntityY(e\room\Objects[7],True),EntityZ(e\room\Objects[7],True))

						nazi = LoadAnimMesh_Strict("GFX\\npcs\\naziofficer.b3d");
						scale = 0.5f / MeshWidth(nazi);

						FreeEntity(e->room->NPC[0]->obj);
						e->room->NPC[0]->obj = CopyEntity(nazi);
						ScaleEntity(e->room->NPC[0]->obj, scale, scale, scale);

						// FreeEntity e\room\NPC[1]\obj
						// e\room\NPC[1]\obj = CopyEntity(nazi)
						// ScaleEntity e\room\NPC[1]\obj, scale, scale, scale

						FreeEntity(nazi);
						PositionEntity(Collider, EntityX(e->room->Objects[4], 1), EntityY(e->room->Objects[4], 1), EntityZ(e->room->Objects[4], 1), 1);
						ResetEntity(Collider);
						// PlaySound_Strict(HorrorSFX(9))
						CameraShake = 1.0f;
						BlurTimer = 1200.0f;
						Injuries = 1.0f;
						e->EventState = 2.0f;

					} else if (bbEq(e->EventState, 2.0f)) {
						e->EventState2 += FPSfactor;

						PointEntity(e->room->NPC[0]->Collider, Collider);
						BlurTimer = Max(BlurTimer, 100.0f);

						if (e->EventState2 > 200.0f && e->EventState2 - FPSfactor <= 200.0f) {
							e->Sound = LoadSound_Strict("SFX\\Music\\1123.ogg"); //
							e->SoundCHN = PlaySound_Strict(e->Sound);
						}

						if (e->EventState2 > 1000.0f) {
							if (e->Sound2 == 0) {
								e->Sound2 = LoadSound_Strict("SFX\\Door\\1123DoorOpen.ogg");
								e->SoundCHN2 = PlaySound_Strict(e->Sound2);
							}
							RotateEntity(e->room->Objects[11], 0.0f, CurveAngle(10.0f, EntityYaw(e->room->Objects[11], 0), 40.0f), 0.0f, 0);
							if (e->EventState2 >= 1040.0f && e->EventState2 - FPSfactor < 1040.0f) {
								PlaySound2(LoadTempSound("SFX\\SCP\\1123\\Officer1.ogg"), Camera, e->room->NPC[0]->obj);
							} else if (e->EventState2 >= 1400.0f && e->EventState2 - FPSfactor < 1400.0f) {
								PlaySound2(LoadTempSound("SFX\\SCP\\1123\\Officer2.ogg"), Camera, e->room->NPC[0]->obj);
							}
							e->room->NPC[0]->State = 3.0f;
							AnimateNPC(e->room->NPC[0], 3.0f, 26.0f, 0.2f, 1);
							// Animate2(e\room\Objects[4], AnimTime(e\room\Objects[4]), 0, 8, 0.1, False)
							if (EntityDistance(Collider, e->room->Objects[4]) > 392.0f * RoomScale) {
								BlinkTimer = -10.0f;
								BlurTimer = 500.0f;
								PositionEntity(Collider, EntityX(e->room->Objects[5], 1), EntityY(e->room->Objects[5], 1), EntityZ(e->room->Objects[5], 1), 1);
								RotateEntity(Collider, 0.0f, EntityYaw(e->room->obj, 1) + 180.0f, 0.0f);
								ResetEntity(Collider);
								e->EventState = 3.0f;
							}
						}
					} else if (bbEq(e->EventState, 3.0f)) {
						if (e->room->RoomDoors[0]->openstate > 160.0f) {
							if (e->Sound == 0) e->Sound = LoadSound_Strict("SFX\\Music\\1123.ogg");
							e->SoundCHN = PlaySound_Strict(e->Sound);

							PositionEntity(e->room->NPC[0]->Collider, EntityX(e->room->Objects[7], 1), EntityY(e->room->Objects[7], 1), EntityZ(e->room->Objects[7], 1));
							ResetEntity(e->room->NPC[0]->Collider);

							e->EventState = 4.0f;
						}
					} else if (bbEq(e->EventState, 4.0f)) {
						// PointEntity e\room\NPC[1]\Collider, Collider

						TFormPoint(EntityX(Collider), EntityY(Collider), EntityZ(Collider), 0, e->room->obj);

						if ((TFormedX() < 256.0f) & (TFormedZ() > -480.0f)) {
							e->room->RoomDoors[0]->open = 0;
						}

						if (bbEq(EntityYaw(e->room->Objects[13], 0), 0.0f)) {
							DebugLog("aaaaaaaa");
							if (EntityDistance(Collider, e->room->Objects[12]) < 1.0f) {
								DrawHandIcon = 1;
								if (MouseHit1) {
									RotateEntity(e->room->Objects[13], 0.0f, 1.0f, 0.0f, 0);
									RotateEntity(e->room->Objects[11], 0.0f, 90.0f, 0.0f, 0);
									PlaySound_Strict(LoadTempSound("SFX\\SCP\\1123\\Horror.ogg"));
								}
							}
						} else {
							DebugLog("bbbbbbb");
							RotateEntity(e->room->Objects[13], 0.0f, CurveAngle(90.0f, EntityYaw(e->room->Objects[13], 0), 40.0f), 0.0f);
							if (EntityYaw(e->room->Objects[13], 0) > 30.0f) {
								e->room->NPC[0]->State = 3.0f;
								PointEntity(e->room->NPC[0]->Collider, Collider);
								AnimateNPC(e->room->NPC[0], 27.0f, 54.0f, 0.5f, 0);
								if (e->room->NPC[0]->Frame >= 54.0f) {
									e->EventState = 5.0f;
									e->EventState2 = 0.0f;
									PositionEntity(Collider, EntityX(e->room->obj, 1), 0.3f, EntityZ(e->room->obj, 1), 1);
									ResetEntity(Collider);
									BlinkTimer = -10.0f;
									BlurTimer = 500.0f;
									Injuries = 1.5f;
									Bloodloss = 70.0f;
									// PlaySound_Strict(LoadTempSound("SFX\Door\WoodenDoorClose.ogg"))
								}
							}
						}

						// RemoveNPC(e\room\NPC[0])
						// RemoveNPC(e\room\NPC[1])
						// RemoveEvent(e)
					} else if (bbEq(e->EventState, 5.0f)) {
						e->EventState2 += FPSfactor;
						if (e->EventState2 > 500.0f) {
							RotateEntity(e->room->Objects[9], 0.0f, 90.0f, 0.0f, 0);
							RotateEntity(e->room->Objects[13], 0.0f, 0.0f, 0.0f, 0);

							x = (EntityX(e->room->Objects[8], 1) + EntityX(e->room->Objects[12], 1)) / 2.0f;
							y = EntityY(e->room->Objects[5], 1);
							z = (EntityZ(e->room->Objects[8], 1) + EntityZ(e->room->Objects[12], 1)) / 2.0f;
							PositionEntity(Collider, x, y, z, 1);
							ResetEntity(Collider);

							x = (EntityX(Collider, 1) + EntityX(e->room->Objects[12], 1)) / 2.0f;
							z = (EntityZ(Collider, 1) + EntityZ(e->room->Objects[12], 1)) / 2.0f;

							PositionEntity(e->room->NPC[0]->Collider, x, y + 0.2f, z);
							ResetEntity(e->room->NPC[0]->Collider);

							Injuries = 1.5f;
							Bloodloss = 70.0f;

							BlinkTimer = -10.0f;

							de = CreateDecal(3, EntityX(Collider), 512.0f * RoomScale + 0.0005f, EntityZ(Collider), 90.0f, Rnd(360.0f), 0.0f);
							de->Size = 0.5f;
							ScaleSprite(de->obj, de->Size, de->Size);

							e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\1123\\Officer3.ogg");

							e->EventState = 6.0f;
						}
					} else if (bbEq(e->EventState, 6.0f)) {
						PointEntity(e->room->NPC[0]->Collider, Collider);
						AnimateNPC(e->room->NPC[0], 75.0f, 128.0f, 0.04f, 1);
						if (e->room->NPC[0]->Sound != 0) {
							if (e->room->NPC[0]->SoundChn != 0) {
								if (!ChannelPlaying(e->room->NPC[0]->SoundChn)) {
									PlaySound_Strict(LoadTempSound("SFX\\SCP\\1123\\Gunshot.ogg"));
									e->EventState = 7.0f;
									FreeSound_Strict(e->room->NPC[0]->Sound);
									e->room->NPC[0]->Sound = 0;
								}
							}

							if (e->room->NPC[0]->Sound != 0) e->room->NPC[0]->SoundChn = LoopSound2(e->room->NPC[0]->Sound, e->room->NPC[0]->SoundChn, Camera, e->room->NPC[0]->Collider, 7.0f);
						}
					} else if (bbEq(e->EventState, 7.0f)) {
						PositionEntity(Collider, EntityX(e->room->obj, 1), 0.3f, EntityZ(e->room->obj, 1), 1);
						ResetEntity(Collider);
						ShowEntity(Light);
						LightFlash = 6.0f;
						BlurTimer = 500.0f;
						Injuries = PrevInjuries;
						Bloodloss = PrevBloodloss;
						SecondaryLightOn = PrevSecondaryLightOn;
						RotateEntity(e->room->Objects[9], 0.0f, 0.0f, 0.0f, 0);

						PrevInjuries = 0.0f;
						PrevBloodloss = 0.0f;
						PrevSecondaryLightOn = 0.0f;
						Crouch = 0;
						CanSave = 1;
						for (i = 0; i <= MaxItemAmount - 1; i++) {
							if (Inventory(i) != nullptr) {
								if (Inventory(i)->itemtemplate->name == "Leaflet") {
									RemoveItem(Inventory(i));
									break;
								}
							}
						}

						GiveAchievement(Achv1123);

						RemoveNPC(e->room->NPC[0]);
						RemoveEvent(e);
					}
				}
				// [End Block]

				break;
			}
			if (e->EventName == "testroom") {
				// [Block]
				if (e != nullptr) {
					if (PlayerRoom == e->room) {
						if (bbEq(e->EventState, 0.0f)) {
							e->room->Objects[7] = LoadAnimMesh_Strict("GFX\\npcs\\scp-1048.b3d");
							ScaleEntity(e->room->Objects[7], 0.05f, 0.05f, 0.05f);

							TFormPoint(EntityX(Collider), EntityY(Collider), EntityZ(Collider), 0, e->room->obj);
							if (bbEq(TFormedZ(), 0.0f)) {
								temp = -1;
							} else {
								temp = bbInt(-bbSgn(TFormedZ()));
							}
							TFormPoint(-720.0f, 0.0f, float(816 * temp), e->room->obj, 0);
							PositionEntity(e->room->Objects[7], TFormedX(), 0.0f, TFormedZ());

							RotateEntity(e->room->Objects[7], -90.0f, float(e->room->angle - 90), 0.0f);
							SetAnimTime(e->room->Objects[7], 297.0f);
							e->EventState = 1.0f;
						}
						if (EntityDistance(Collider, e->room->Objects[6]) < 2.5f && e->EventState > 0.0f) {
							PlaySound_Strict(LoadTempSound("SFX\\SCP\\079\\TestroomWarning.ogg"));
							for (i = 0; i <= 5; i++) {
								em = CreateEmitter(EntityX(e->room->Objects[i], 1), EntityY(e->room->Objects[i], 1), EntityZ(e->room->Objects[i], 1), 0);
								TurnEntity(em->Obj, 90.0f, 0.0f, 0.0f, 1);
								// entityParent(em\obj, e\room\obj)
								em->RandAngle = 5.0f;
								em->Speed = 0.042f;
								em->SizeChange = 0.0025f;
							}
							// Delete e
							e->EventState *= -1.0f;
						}
						if (e->room->Objects[7] != 0) {
							Animate2(e->room->Objects[7], AnimTime(e->room->Objects[7]), 284, 295, 0.3f);
							MoveEntity(e->room->Objects[7], 0.0f, -0.008f * FPSfactor, 0.0f);
							TFormPoint(EntityX(e->room->Objects[7]), EntityY(e->room->Objects[7]), EntityZ(e->room->Objects[7]), 0, e->room->obj);

							if (bbAbs(TFormedX()) > 725.0f) {
								FreeEntity(e->room->Objects[7]);
								e->room->Objects[7] = 0;
								e->EventState *= 2.0f;
							}
						}
						if (bbEq(e->EventState, -2.0f)) RemoveEvent(e);
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "tunnel2smoke") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (e->room->dist < 3.5f) {
						PlaySound2(BurstSFX, Camera, e->room->obj);
						for (i = 0; i <= 1; i++) {
							em = CreateEmitter(EntityX(e->room->Objects[i], 1), EntityY(e->room->Objects[i], 1), EntityZ(e->room->Objects[i], 1), 0);
							TurnEntity(em->Obj, 90.0f, 0.0f, 0.0f, 1);
							EntityParent(em->Obj, e->room->obj);
							em->Size = 0.05f;
							em->RandAngle = 10.0f;
							em->Speed = 0.06f;
							em->SizeChange = 0.007f;
							// EntityParent(em\Obj, e\room\obj)

							for (z = 0.0f; z <= Ceil(3.3333f * float(ParticleAmount + 1)); z += 1.0f) {
								p = CreateParticle(EntityX(em->Obj, 1), 448.0f * RoomScale, EntityZ(em->Obj, 1), Rand(em->MinImage, em->MaxImage), em->Size, em->Gravity, em->LifeTime);
								p->speed = em->Speed;
								float tmp23 = Rnd(360.0f);
								RotateEntity(p->pvt, Rnd(360.0f), tmp23, 0.0f, 1);
								p->size = 0.05f;
								p->SizeChange = 0.008f;
							}
						}
						RemoveEvent(e);
					}
				}

				// [End Block]
				break;
			}
			if (e->EventName == "tunnel2") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (Curr173->Idle > 1.0f) {
						RemoveEvent(e);
						goto bb_exit1;
					} else {
						if (bbEq(e->EventState, 0.0f)) {
							if (Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->obj), EntityZ(e->room->obj)) < 3.5f) {
								PlaySound_Strict(LightSFX);

								LightBlink = Rnd(0.0f, 1.0f) * (e->EventState / 200.0f);
								e->EventState = 1.0f;
							}
						}
					}
				}

				if (e->EventState > 0.0f && e->EventState < 200.0f) {
					BlinkTimer = -10.0f;
					if (e->EventState > 30.0f) {
						LightBlink = 1.0f;
						if (e->EventState - FPSfactor <= 30.0f) {
							PlaySound_Strict(LoadTempSound("SFX\\ambient\\general\\ambient3.ogg"));
						}
					}
					if (e->EventState - FPSfactor <= 100.0f && e->EventState > 100.0f) {
						PlaySound_Strict(LoadTempSound("SFX\\ambient\\general\\ambient6.ogg"));
						PositionEntity(Curr173->Collider, EntityX(e->room->obj), 0.6f, EntityZ(e->room->obj));
						ResetEntity(Curr173->Collider);
						Curr173->Idle = 1.0f;
					}
					LightBlink = 1.0f;
					e->EventState += FPSfactor;
				} else if (bbNe(e->EventState, 0.0f)) {
					BlinkTimer = BLINKFREQ;

					Curr173->Idle = 0.0f;
					RemoveEvent(e);
				}
				// [End Block]
				break;
			}
			if (e->EventName == "tunnel106") {
				// [Block]
				if (bbEq(e->EventState, 0.0f)) {
					if (e->room->dist < 5.0f && e->room->dist > 0.0f) {
						if (Curr106->State >= 0.0f) {
							e->EventState = 1.0f;
						} else {
							if ((Curr106->State <= -10.0f) & (EntityDistance(Curr106->Collider, Collider) > 5.0f) & int(!EntityInView(Curr106->obj, Camera))) {
								e->EventState = 1.0f;
								e->EventState2 = 1.0f;
							}
						}
					} else if (Contained106) {
						RemoveEvent(e);
					}
				} else if (bbEq(e->EventState, 1.0f)) {
					if ((e->room->dist < 3.0f) | (Rand(7000) == 1)) {
						e->EventState = 2.0f;
						d = CreateDecal(0, EntityX(e->room->obj), 445.0f * RoomScale, EntityZ(e->room->obj), -90.0f, float(Rand(360)), 0.0f);
						d->Size = Rnd(0.5f, 0.7f);
						EntityAlpha(d->obj, 0.7f);
						d->ID = 1;
						ScaleSprite(d->obj, d->Size, d->Size);
						EntityAlpha(d->obj, Rnd(0.7f, 0.85f));

						PlaySound_Strict(HorrorSFX(10));
					} else if (e->room->dist > 8.0f) {
						if (Rand(5) == 1) {
							Curr106->Idle = 0.0f;
							RemoveEvent(e);
						} else {
							Curr106->Idle = 0.0f;
							Curr106->State = -10000.0f;
							RemoveEvent(e);
						}
					}
				} else {
					if (bbEq(e->EventState2, 1.0f)) {
						ShouldPlay = 10;
					}
					e->EventState += FPSfactor;
					if (e->EventState <= 180.0f) {
						PositionEntity(Curr106->Collider, EntityX(e->room->obj, 1), EntityY(Collider) + 1.0f - Min(Sin(e->EventState) * 1.5f, 1.1f), EntityZ(e->room->obj, 1), 1);
						PointEntity(Curr106->Collider, Camera);
						AnimateNPC(Curr106, 55.0f, 104.0f, 0.1f);
						Curr106->Idle = 1.0f;
						Curr106->State = 1.0f;
						ResetEntity(Curr106->Collider);
						Curr106->DropSpeed = 0.0f;
						PositionEntity(Curr106->obj, EntityX(Curr106->Collider), EntityY(Curr106->Collider) - 0.15f, EntityZ(Curr106->Collider));
						RotateEntity(Curr106->obj, 0.0f, EntityYaw(Curr106->Collider), 0.0f);
						ShowEntity(Curr106->obj);
					} else if (e->EventState > 180.0f && e->EventState < 300.0f) {
						Curr106->Idle = 0.0f;
						Curr106->State = -10.0f;
						PositionEntity(Curr106->Collider, EntityX(e->room->obj, 1), -3.0f, EntityZ(e->room->obj, 1), 1);
						Curr106->PathTimer = 700.0f;
						Curr106->PathStatus = 0;
						Curr106->PathLocation = 0;
						de = CreateDecal(0, EntityX(e->room->obj, 1), 0.01f, EntityZ(e->room->obj, 1), 90.0f, float(Rand(360)), 0.0f);
						de->Size = 0.05f;
						de->SizeChange = 0.01f;
						EntityAlpha(de->obj, 0.8f);
						UpdateDecals();
						e->EventState = 300.0f;
					} else if (e->EventState < 800.0f) {
						if (EntityY(Curr106->Collider) >= EntityY(Collider) - 0.05f) {
							RemoveEvent(e);
						} else {
							TranslateEntity(Curr106->Collider, 0.0f, (EntityY(Collider, 1) - 0.11f - EntityY(Curr106->Collider)) / 50.0f, 0.0f);
							if (EntityY(Curr106->Collider) < -0.1f) {
								Curr106->CurrSpeed = 0.0f;
							}
						}
					} else {
						RemoveEvent(e);
					}
				}
				// [End Block]

				break;
			}
			if (e->EventName == "testroom173") {
				// [Block]
				if (PlayerRoom == e->room) {
					if (bbEq(Curr173->Idle, 0.0f)) {
						if (bbEq(e->EventState, 0.0f)) {
							if (e->room->RoomDoors[0]->open == 1) {
								PositionEntity(Curr173->Collider, EntityX(e->room->Objects[0], 1), 0.5f, EntityZ(e->room->Objects[0], 1));
								ResetEntity(Curr173->Collider);
								e->EventState = 1.0f;
							}
						} else {
							if (e->room->Objects[2] == 0) {
								int Glasstex = LoadTexture_Strict("GFX\\map\\glass.png", 1 + 2);
								e->room->Objects[2] = CreateSprite();
								EntityTexture(e->room->Objects[2], Glasstex);
								SpriteViewMode(e->room->Objects[2], 2);
								ScaleSprite(e->room->Objects[2], 182.0f * RoomScale * 0.5f, 192.0f * RoomScale * 0.5f);
								pvt = CreatePivot(e->room->obj);
								// PositionEntity pvt%,-595.0,224.0,-208.0,False
								PositionEntity(pvt, -632.0f, 224.0f, -208.0f, 0);
								PositionEntity(e->room->Objects[2], EntityX(pvt, 1), EntityY(pvt, 1), EntityZ(pvt, 1));
								FreeEntity(pvt);
								RotateEntity(e->room->Objects[2], 0.0f, float(e->room->angle), 0.0f);
								TurnEntity(e->room->Objects[2], 0.0f, 180.0f, 0.0f);
								EntityParent(e->room->Objects[2], e->room->obj);
								FreeTexture(Glasstex);
							}

							ShowEntity(e->room->Objects[2]);
							// start a timer for 173 breaking through the window
							e->EventState += 1.0f;
							dist = EntityDistance(Collider, e->room->Objects[1]);
							if (dist < 1.0f) {
								// if close, increase the timer so that 173 is ready to attack
								e->EventState = Max(e->EventState, 840.0f);
							} else if (dist > 1.4f) {
								// if the player moves a bit further and blinks, 173 attacks
								if (e->EventState > 840.0f && BlinkTimer <= -10.0f) {
									if (EntityDistance(Curr173->Collider, e->room->Objects[0]) > 5.0f) {
										// if 173 is far away from the room (perhaps because the player
										// left and 173 moved to some other room?) -> disable the event
										RemoveEvent(e);
									} else {
										PlaySound2(LoadTempSound("SFX\\General\\GlassBreak.ogg"), Camera, Curr173->obj);
										FreeEntity(e->room->Objects[2]);
										e->room->Objects[2] = 0;
										PositionEntity(Curr173->Collider, EntityX(e->room->Objects[1], 1), 0.5f, EntityZ(e->room->Objects[1], 1));
										ResetEntity(Curr173->Collider);
										RemoveEvent(e);
									}
								}
							}
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "toiletguard") {
				// [Block]
				if (bbEq(e->EventState, 0.0f)) {
					if (e->room->dist < 8.0f && e->room->dist > 0.0f) e->EventState = 1.0f;
				} else if (bbEq(e->EventState, 1.0f)) {
					e->room->NPC[0] = CreateNPC(NPCtypeGuard, EntityX(e->room->Objects[1], 1), EntityY(e->room->Objects[1], 1) + 0.5f, EntityZ(e->room->Objects[1], 1));
					PointEntity(e->room->NPC[0]->Collider, e->room->obj);
					RotateEntity(e->room->NPC[0]->Collider, 0.0f, EntityYaw(e->room->NPC[0]->Collider) - 20.0f, 0.0f, 1);

					SetNPCFrame(e->room->NPC[0], 287.0f);
					e->room->NPC[0]->State = 8.0f;

					e->EventState = 2.0f;
				} else {
					if (e->Sound == 0) e->Sound = LoadSound_Strict("SFX\\Character\\Guard\\SuicideGuard1.ogg");
					if (e->room->dist < 15.0f && e->room->dist >= 4.0f) {
						e->SoundCHN = LoopSound2(e->Sound, e->SoundCHN, Camera, e->room->NPC[0]->Collider, 15.0f);

					} else if (e->room->dist < 4.0f && PlayerSoundVolume > 1.0f) {
						if (bbEq(e->EventState2, 0.0f)) {
							// Y=0.01
							de = CreateDecal(3, EntityX(e->room->Objects[2], 1), EntityY(e->room->Objects[2], 1), EntityZ(e->room->Objects[2], 1), 0.0f, float(e->room->angle + 270), 0.0f);
							de->Size = 0.3f;
							ScaleSprite(de->obj, de->Size, de->Size);

							// de.Decals = CreateDecal(17,  EntityX(e\room\Objects[2],True), 0.01, EntityZ(e\room\Objects[2],True),90,Rnd(360),0)
							// de\Size = 0.1 : de\maxsize = 0.45 : de\sizechange = 0.0002 : UpdateDecals()

							e->EventState2 = 1.0f;
						}
						if (e->SoundCHN2 == 0) {
							StopChannel(e->SoundCHN);
							FreeSound_Strict(e->Sound);
							e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\Character\\Guard\\SuicideGuard2.ogg");
							e->SoundCHN2 = PlaySound2(e->room->NPC[0]->Sound, Camera, e->room->NPC[0]->Collider, 15.0f);
						}
						UpdateSoundOrigin(e->SoundCHN2, Camera, e->room->NPC[0]->Collider, 15.0f);
						if (!ChannelPlaying(e->SoundCHN2)) RemoveEvent(e);
					}
				}
				// [End Block]

				break;
			}
			if (e->EventName == "008") {
				// [Block]
				if (PlayerRoom == e->room) {
					GiveAchievement(Achv008 == 1);
					// container open
					if (bbEq(e->EventState, 0.0f)) {
						if ((Curr173->Idle < 2.0f) & (EntityDistance(Curr173->Collider, Collider) > HideDistance)) { // Just making sure that 173 is far away enough to spawn him to this room
							PositionEntity(Curr173->Collider, EntityX(e->room->Objects[3], 1), 0.5f, EntityZ(e->room->Objects[3], 1), 1);
							ResetEntity(Curr173->Collider);
						}
						e->EventState = 1.0f;
					} else if (bbEq(e->EventState, 1.0f)) {
						e->SoundCHN = LoopSound2(AlarmSFX(0), e->SoundCHN, Camera, e->room->Objects[0], 5.0f);

						if (MilliSecs2() % 1000 < 500) {
							ShowEntity(e->room->Objects[5]);
						} else {
							HideEntity(e->room->Objects[5]);
						}

						dist = EntityDistance(Collider, e->room->Objects[0]);
						if (dist < 2.0f) {
							e->room->RoomDoors[0]->locked = 1;
							e->room->RoomDoors[1]->locked = 1;

							if (bbEq(e->EventState2, 0.0f)) {
								ShowEntity(e->room->Objects[2]);
								if (EntityDistance(Curr173->Collider, e->room->Objects[4]) < 3.0f) {
									if ((BlinkTimer < -10.0f) | !EntityInView(Curr173->obj, Camera) && bbEq(Curr173->Idle, 0.0f)) {
										PositionEntity(Curr173->Collider, EntityX(e->room->Objects[4], 1), 0.5f, EntityZ(e->room->Objects[4], 1), 1);
										ResetEntity(Curr173->Collider);

										HideEntity(e->room->Objects[2]);

										if (!WearingHazmat) {
											Injuries += 0.1f;
											if (bbEq(Infect, 0.0f)) Infect = 1.0f;
											Msg = "The window shattered and a piece of glass cut your arm.";
											MsgTimer = 560.0f;
										}

										PlaySound2(LoadTempSound("SFX\\General\\GlassBreak.ogg"), Camera, e->room->Objects[0]);

										e->EventState2 = 1.0f;
									}
								}
							}

							if (dist < 1.0f) {
								if (EntityInView(e->room->Objects[0], Camera)) {
									DrawHandIcon = 1;

									if (MouseDown1) {
										DrawArrowIcon(2) = 1;
										RotateEntity(e->room->Levers[0], Max(Min(EntityPitch(e->room->Levers[0]) + Max(Min(-mouse_y_speed_1, 10.0f), -10.0f), 89.0f), 35.0f), EntityYaw(e->room->Levers[0]), 0.0f);
									}
								}
							}

							if (!WearingHazmat && Bloodloss > 0.0f) {
								if (bbEq(Infect, 0.0f)) {
									Infect = 1.0f;
									DebugLog("Infected player");
								}
							}
						}

						if (EntityPitch(e->room->Levers[0], 1) < 40.0f) {
							e->EventState = 2.0f;
							PlaySound_Strict(LeverSFX);
						} else {
							p = CreateParticle(EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1), 6, 0.02f, -0.12f);
							RotateEntity(p->pvt, -90.0f, 0.0f, 0.0f, 1);
							float tmp24 = Rnd(-26.0f, 26.0f);
							float tmp25 = Rnd(360.0f);
							TurnEntity(p->pvt, Rnd(-26.0f, 26.0f), tmp24, tmp25);

							p->SizeChange = 0.012f;
							p->Achange = -0.015f;
						}
					} else {
						HideEntity(e->room->Objects[5]);
						e->room->RoomDoors[0]->locked = 0;
						e->room->RoomDoors[1]->locked = 0;
						e->room->RoomDoors[2]->locked = 0;

						RotateEntity(e->room->Levers[0], CurveAngle(1.0f, EntityPitch(e->room->Levers[0], 1), 15.0f), EntityYaw(e->room->Levers[0], 1), 0.0f, 1);

						if (EntityPitch(e->room->Levers[0], 1) <= 1.0f) {
							RemoveEvent(e);
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "106victim") {
				// [Block]
				if (!Contained106) {
					if (PlayerRoom == e->room) {
						if (bbEq(e->EventState, 0.0f)) {
							de = CreateDecal(0, EntityX(e->room->obj), 799.0f * RoomScale, EntityZ(e->room->obj), -90.0f, float(Rand(360)), 0.0f);
							de->Size = 0.05f;
							de->SizeChange = 0.0015f;
							EntityAlpha(de->obj, 0.8f);
							UpdateDecals();
							PlaySound2(DecaySFX(3), Camera, de->obj, 15.0f);
							e->EventState = 1.0f;
						}
					}

					if (e->EventState > 0.0f) {
						if (e->room->NPC[0] == nullptr) {
							e->EventState += FPSfactor;
						}
						if (e->EventState > 200.0f) {
							if (e->room->NPC[0] == nullptr) {
								e->room->NPC[0] = CreateNPC(NPCtypeD, EntityX(e->room->obj), 900.0f * RoomScale, EntityZ(e->room->obj));
								RotateEntity(e->room->NPC[0]->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
								ChangeNPCTextureID(e->room->NPC[0], 5);
								e->room->NPC[0]->State = 6.0f;

								PlaySound_Strict(HorrorSFX(0));
								PlaySound2(DecaySFX(2), Camera, e->room->NPC[0]->Collider, 15.0f);
							}

							e->room->NPC[0]->FallingPickDistance = 0.0f;
							EntityType(e->room->NPC[0]->Collider, HIT_PLAYER);
							if (EntityY(e->room->NPC[0]->Collider) > 0.35f) {
								AnimateNPC(e->room->NPC[0], 1.0f, 10.0f, 0.12f, 0);
								dist = EntityDistance(Collider, e->room->NPC[0]->Collider);
								if (dist < 0.8f) { // get the player out of the way
									fdir = point_direction(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(e->room->NPC[0]->Collider, 1), EntityZ(e->room->NPC[0]->Collider, 1));
									TranslateEntity(Collider, Cos(-fdir + 90.0f) * (dist - 0.8f) * (dist - 0.8f), 0.0f, Sin(-fdir + 90.0f) * (dist - 0.8f) * (dist - 0.8f));
								}

								if (EntityY(e->room->NPC[0]->Collider) > 0.6f) EntityType(e->room->NPC[0]->Collider, 0);
							} else {
								e->EventState += FPSfactor;
								AnimateNPC(e->room->NPC[0], 11.0f, 19.0f, 0.25f, 0);
								if (e->Sound == 0) {
									// e\Sound = LoadSound("SFX\General\BodyFall.ogg")
									LoadEventSound(e, "SFX\\General\\BodyFall.ogg");
									PlaySound_Strict(e->Sound);

									de = CreateDecal(0, EntityX(e->room->obj), 0.001f, EntityZ(e->room->obj), 90.0f, float(Rand(360)), 0.0f);
									de->Size = 0.4f;
									EntityAlpha(de->obj, 0.8f);
									UpdateDecals();
								}

								if (e->EventState > 400.0f) {
									if (e->Sound != 0) {
										FreeSound_Strict(e->Sound);
										e->Sound = 0;
									}
									RemoveEvent(e);
								}
							}
						}
					}
				}

				// [End Block]
				break;
			}
			if (e->EventName == "106sinkhole") {
				// [Block]
				if (bbEq(e->EventState, 0.0f)) {
					float tmp26 = Rnd(-0.5f, 0.5f);
					float tmp27 = Rnd(-0.5f, 0.5f);
					de = CreateDecal(0, EntityX(e->room->obj) + tmp26, 0.01f, EntityZ(e->room->obj) + tmp27, 90.0f, float(Rand(360)), 0.0f);
					de->Size = 2.5f; //
					ScaleSprite(de->obj, de->Size, de->Size);

					e->EventState = 1.0f;
				} else if (PlayerRoom == e->room) {
					if (e->Sound == 0) {
						e->Sound = LoadSound_Strict("SFX\\Room\\Sinkhole.ogg");
					} else {
						e->SoundCHN = LoopSound2(e->Sound, e->SoundCHN, Camera, e->room->obj, 4.5f, 1.5f);
					}
					dist = Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->obj), EntityZ(e->room->obj));
					if (dist < 2.0f) {
						CurrStepSFX = 1;
						CurrSpeed = CurveValue(0.0f, CurrSpeed, Max(dist * 50.0f, 1.0f));
						CrouchState = (2.0f - dist) / 2.0f;

						if (dist < 0.5f) {
							if (bbEq(e->EventState2, 0.0f)) {
								PlaySound_Strict(LoadTempSound("SFX\\Room\\SinkholeFall.ogg"));
							}

							CurrSpeed = CurveValue(0.0f, CurrSpeed, Max(dist * 50.0f, 1.0f));

							x = CurveValue(EntityX(e->room->obj), EntityX(Collider), 10.0f);
							y = CurveValue(EntityY(e->room->obj) - e->EventState2, EntityY(Collider), 25.0f);
							z = CurveValue(EntityZ(e->room->obj), EntityZ(Collider), 10.0f);
							PositionEntity(Collider, x, y, z, 1);

							DropSpeed = 0.0f;

							ResetEntity(Collider);

							e->EventState2 = Min(e->EventState2 + FPSfactor / 200.0f, 2.0f);

							LightBlink = Min(e->EventState2 * 5.0f, 10.0f);
							BlurTimer = e->EventState2 * 500.0f;

							if (bbEq(e->EventState2, 2.0f)) MoveToPocketDimension();
						}
					}
				} else {
					e->EventState2 = 0.0f;
				}

				// [End Block]

				break;
			}
			if (e->EventName == "682roar") {
				// [Block]
				if (bbEq(e->EventState, 0.0f)) {
					if (PlayerRoom == e->room) e->EventState = float(70 * Rand(300, 1000));
				} else if (PlayerRoom->RoomTemplate->Name != "pocketdimension" && PlayerRoom->RoomTemplate->Name != "room860" && PlayerRoom->RoomTemplate->Name != "room1123" && PlayerRoom->RoomTemplate->Name != "dimension1499") {
					e->EventState -= FPSfactor;

					if (e->EventState < 1190.0f) {
						if (e->EventState + FPSfactor >= 1190.0f) { // e\Sound = LoadSound_Strict("SFX\SCP\682\Roar.ogg")
							LoadEventSound(e, "SFX\\SCP\\682\\Roar.ogg");
							e->SoundCHN = PlaySound_Strict(e->Sound);
						}
						if (e->EventState > 980.0f) CameraShake = 0.5f;
						if (e->EventState < 1190.0f - 7.5f * 70.0f && e->EventState > 420.0f) CameraShake = 2.0f;
						if (e->EventState < 70.0f) {
							if (e->Sound != 0) FreeSound_Strict(e->Sound);
							RemoveEvent(e);
						}
					}
				}
				// [End Block]

				break;
			}
			if (e->EventName == "914") {
				// [Block]
				if (PlayerRoom == e->room) {
					// GiveAchievement(Achv914)

					if (e->room->RoomDoors[2]->open) {
						GiveAchievement(Achv914);
						e->EventState2 = 1.0f;
					}

					if (bbEq(e->EventState2, 1.0f)) {
						ShouldPlay = 22;
					}

					EntityPick(Camera, 1.0f);
					if (PickedEntity() == e->room->Objects[0]) {
						DrawHandIcon = 1;
						if (MouseHit1) GrabbedEntity = e->room->Objects[0];
					} else if (PickedEntity() == e->room->Objects[1]) {
						DrawHandIcon = 1;
						if (MouseHit1) GrabbedEntity = e->room->Objects[1];
					}

					if (MouseDown1 || MouseHit1) {
						if (GrabbedEntity != 0) { // avain
							if (GrabbedEntity == e->room->Objects[0]) {
								if (bbEq(e->EventState, 0.0f)) {
									DrawHandIcon = 1;
									TurnEntity(GrabbedEntity, 0.0f, 0.0f, -mouse_x_speed_1 * 2.5f);

									angle = WrapAngle(EntityRoll(e->room->Objects[0]));
									if (angle > 181.0f) DrawArrowIcon(3) = 1;
									DrawArrowIcon(1) = 1;

									if (angle < 90.0f) {
										RotateEntity(GrabbedEntity, 0.0f, 0.0f, 361.0f);
									} else if (angle < 180.0f) {
										RotateEntity(GrabbedEntity, 0.0f, 0.0f, 180.0f);
									}

									if (angle < 181.0f && angle > 90.0f) {
										for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
											if (it->collider != 0 && it->Picked == 0) {
												if (bbAbs(EntityX(it->collider) - (e->room->x - 712.0f * RoomScale)) < 200.0f) {
													if (bbAbs(EntityY(it->collider) - (e->room->y + 648.0f * RoomScale)) < 104.0f) {
														e->EventState = 1.0f;
														e->SoundCHN = PlaySound2(MachineSFX, Camera, e->room->Objects[1]);
														e->room->RoomDoors[1]->SoundCHN = PlaySound2(LoadTempSound("SFX\\SCP\\914\\DoorClose.ogg"), Camera, e->room->RoomDoors[1]->obj);
														break;
													}
												}
											}
										}
									}
								}
							} else if (GrabbedEntity == e->room->Objects[1]) {
								if (bbEq(e->EventState, 0.0f)) {
									DrawHandIcon = 1;
									TurnEntity(GrabbedEntity, 0.0f, 0.0f, -mouse_x_speed_1 * 2.5f);

									angle = WrapAngle(EntityRoll(e->room->Objects[1]));
									DrawArrowIcon(3) = 1;
									DrawArrowIcon(1) = 1;

									if (angle > 90.0f) {
										if (angle < 180.0f) {
											RotateEntity(GrabbedEntity, 0.0f, 0.0f, 90.0f);
										} else if (angle < 270.0f) {
											RotateEntity(GrabbedEntity, 0.0f, 0.0f, 270.0f);
										}
									}
								}
							}
						}
					} else {
						GrabbedEntity = 0;
					}

					std::string setting = "";

					if (GrabbedEntity != e->room->Objects[1]) {
						angle = WrapAngle(EntityRoll(e->room->Objects[1]));
						if (angle < 22.5f) {
							angle = 0.0f;
							setting = "1:1";
						} else if (angle < 67.5f) {
							angle = 40.0f;
							setting = "coarse";
						} else if (angle < 180.0f) {
							angle = 90.0f;
							setting = "rough";
						} else if (angle > 337.5f) {
							angle = -1.0f;
							setting = "1:1";
						} else if (angle > 292.5f) {
							angle = -40.0f;
							setting = "fine";
						} else {
							angle = -90.0f;
							setting = "very fine";
						}
						RotateEntity(e->room->Objects[1], 0.0f, 0.0f, CurveValue(angle, EntityRoll(e->room->Objects[1]), 20.0f));
					}

					for (i = 0; i <= 1; i++) {
						if (GrabbedEntity == e->room->Objects[i]) {
							if (!EntityInView(e->room->Objects[i], Camera)) {
								GrabbedEntity = 0;
							} else if (EntityDistance(e->room->Objects[i], Camera) > 1.0f) {
								GrabbedEntity = 0;
							}
						}
					}

					if (e->EventState > 0.0f) {
						e->EventState += FPSfactor;

						e->room->RoomDoors[1]->open = 0;
						if (e->EventState > 140.0f) {
							if (e->room->RoomDoors[0]->open == 1) {
								e->room->RoomDoors[0]->SoundCHN = PlaySound2(LoadTempSound("SFX\\SCP\\914\\DoorClose.ogg"), Camera, e->room->RoomDoors[0]->obj);
							}

							e->room->RoomDoors[0]->open = 0;
						}

						if (Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->Objects[2], 1), EntityZ(e->room->Objects[2], 1)) < 170.0f * RoomScale) {
							if (setting == "rough" || setting == "coarse") {
								if (e->EventState > 70.0f * 2.6f && e->EventState - FPSfactor2 < 70.0f * 2.6f) PlaySound_Strict(Death914SFX);
							}

							if (e->EventState > 210.0f) {
								if (setting == "rough") {
									KillTimer = Min(-1.0f, KillTimer);
									BlinkTimer = -10.0f;
									if (e->SoundCHN != 0) StopChannel(e->SoundCHN);
									DeathMSG = Chr(34) + "A heavily mutilated corpse found inside the output booth of SCP-914. DNA testing identified the corpse as Class D Subject D-9341. ";
									DeathMSG = DeathMSG + "The subject had obviously been " + Chr(34) + "refined" + Chr(34) + " by SCP-914 on the " + Chr(34) + "Rough" + Chr(34) + " setting, but we are still confused as to how he ";
									DeathMSG = DeathMSG + "ended up inside the intake booth and who or what wound the key." + Chr(34);
								} else if (setting == "coarse") {
									BlinkTimer = -10.0f;
									if (e->EventState - FPSfactor2 < 210.0f) PlaySound_Strict(Use914SFX);
								} else if (setting == "1:1") {
									BlinkTimer = -10.0f;
									if (e->EventState - FPSfactor2 < 210.0f) PlaySound_Strict(Use914SFX);
								} else if (setting == "fine" || setting == "very fine") {
									BlinkTimer = -10.0f;
									if (e->EventState - FPSfactor2 < 210.0f) PlaySound_Strict(Use914SFX);
								}
							}
						}

						if (e->EventState > 420.0f) {
							RotateEntity(e->room->Objects[0], EntityPitch(e->room->Objects[0]), EntityYaw(e->room->Objects[0]), CurveAngle(0.0f, EntityRoll(e->room->Objects[0]), 10.0f));
						} else {
							RotateEntity(e->room->Objects[0], EntityPitch(e->room->Objects[0]), EntityYaw(e->room->Objects[0]), 180.0f);
						}

						if (e->EventState > 840.0f) {
							for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
								if (it->collider != 0 && it->Picked == 0) {
									if (Distance(EntityX(it->collider), EntityZ(it->collider), EntityX(e->room->Objects[2], 1), EntityZ(e->room->Objects[2], 1)) < 180.0f * RoomScale) {
										Use914(it, setting, EntityX(e->room->Objects[3], 1), EntityY(e->room->Objects[3], 1), EntityZ(e->room->Objects[3], 1));
									}
								}
							}

							if (Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->Objects[2], 1), EntityZ(e->room->Objects[2], 1)) < 160.0f * RoomScale) {
								if (setting == "coarse") {
									Injuries = 4.0f;
									Msg = "You notice countless small incisions all around your body. They are bleeding heavily.";
									MsgTimer = 560.0f;
								} else if (setting == "1:1") {
									InvertMouse = !InvertMouse;
								} else if (setting == "fine" || setting == "very fine") {
									SuperMan = 1;
								}
								BlurTimer = 1000.0f;
								PositionEntity(Collider, EntityX(e->room->Objects[3], 1), EntityY(e->room->Objects[3], 1) + 1.0f, EntityZ(e->room->Objects[3], 1));
								ResetEntity(Collider);
								DropSpeed = 0.0f;
							}

							e->room->RoomDoors[0]->open = 1;
							e->room->RoomDoors[1]->open = 1;
							RotateEntity(e->room->Objects[0], 0.0f, 0.0f, 0.0f);
							e->EventState = 0.0f;

							int opensfx914 = LoadTempSound("SFX\\SCP\\914\\DoorOpen.ogg");
							e->room->RoomDoors[0]->SoundCHN = PlaySound2(opensfx914, Camera, e->room->RoomDoors[0]->obj);
							e->room->RoomDoors[1]->SoundCHN = PlaySound2(opensfx914, Camera, e->room->RoomDoors[1]->obj);
						}
					}
				}
				UpdateSoundOrigin(e->SoundCHN, Camera, e->room->Objects[1]);
				// [End Block]
				break;
			}
			if (e->EventName == "1048a") {
				// [Block]

				if (e->room->Objects[0] == 0) {
					if (PlayerRoom != e->room && BlinkTimer < -10.0f) {
						dist = Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->obj), EntityZ(e->room->obj));
						if (dist < 16.0f) {
							for (e2 = bbFirst<Events>(); e2 != nullptr; e2 = bbAfter(e2)) {
								if (e2->EventName == e->EventName) {
									if (e2->room != e->room) {
										if (e2->room->Objects[0] != 0) {
											e->room->Objects[0] = CopyEntity(e2->room->Objects[0]);
											break;
										}
									}
								}
							}
							if (e->room->Objects[0] == 0) {
								e->room->Objects[0] = LoadAnimMesh_Strict("GFX\\npcs\\scp-1048a.b3d");
							}
							ScaleEntity(e->room->Objects[0], 0.05f, 0.05f, 0.05f);
							SetAnimTime(e->room->Objects[0], 2.0f);
							PositionEntity(e->room->Objects[0], EntityX(e->room->obj), 0.0f, EntityZ(e->room->obj));

							RotateEntity(e->room->Objects[0], -90.0f, Rnd(0.0f, 360.0f), 0.0f);

							e->Sound = LoadSound_Strict("SFX\\SCP\\1048A\\Shriek.ogg");
							e->Sound2 = LoadSound_Strict("SFX\\SCP\\1048A\\Growth.ogg");

							e->EventState = 1.0f;
						}
					}
				} else {
					e->EventState3 = 1.0f;
					if (bbEq(e->EventState, 1.0f)) {
						Animate2(e->room->Objects[0], AnimTime(e->room->Objects[0]), 2, 395, 1.0f);

						if (EntityDistance(Collider, e->room->Objects[0]) < 2.5f) e->EventState = 2.0f;
					} else if (bbEq(e->EventState, 2.0f)) {
						float prevFrame = AnimTime(e->room->Objects[0]);
						Animate2(e->room->Objects[0], prevFrame, 2, 647, 1.0f, 0);

						if ((prevFrame <= 400.0f) & (AnimTime(e->room->Objects[0]) > 400.0f)) {
							e->SoundCHN = PlaySound_Strict(e->Sound);
						}

						float volume = Max(1.0f - bbAbs(prevFrame - 600.0f) / 100.0f, 0.0f);

						BlurTimer = volume * 1000.0f;
						CameraShake = volume * 10.0f;

						PointEntity(e->room->Objects[0], Collider);
						RotateEntity(e->room->Objects[0], -90.0f, EntityYaw(e->room->Objects[0]), 0.0f);

						if (prevFrame > 646.0f) {
							if (PlayerRoom == e->room) {
								e->EventState = 3.0f;
								PlaySound_Strict(e->Sound2);

								Msg = "Something is growing all around your body.";
								MsgTimer = 70.0f * 3.0f;
							} else {
								e->EventState3 = 2100.0f;
							}
						}
					} else if (bbEq(e->EventState, 3.0f)) {
						e->EventState2 += FPSfactor;

						BlurTimer = e->EventState2 * 2.0f;

						if (e->EventState2 > 250.0f && e->EventState2 - FPSfactor <= 250.0f) {
							switch (Rand(3)) {
								case 1: {
									Msg = "Ears are growing all over your body.";
									break;
								}
								case 2: {
									Msg = "Ear-like organs are growing all over your body.";
									break;
								}
								case 3: {
									Msg = "Ears are growing all over your body. They are crawling on your skin.";
									break;
								}
							}

							MsgTimer = 70.0f * 3.0f;
						} else if (e->EventState2 > 600.0f && e->EventState2 - FPSfactor <= 600.0f) {
							switch (Rand(4)) {
								case 1: {
									Msg = "It is becoming difficult to breathe.";
									break;
								}
								case 2: {
									Msg = "You have excellent hearing now. Also, you are dying.";
									break;
								}
								case 3: {
									Msg = "The ears are growing inside your body.";
									break;
								}
								case 4: {
									Msg = Chr(34) + "Can't... Breathe..." + Chr(34);
									break;
								}
							}

							MsgTimer = 70.0f * 5.0f;
						}

						if (e->EventState2 > 1050.0f) {
							DeathMSG = "A dead body covered in ears was found in [REDACTED]. Subject was presumably attacked by an instance of SCP-1048-A and suffocated to death by the ears. ";
							DeathMSG += "Body was sent for autopsy.";
							Kill();
							e->EventState = 4.0f;
							RemoveEvent(e);
						}
					}

					if (e != nullptr) {
						if (PlayerRoom != e->room) {
							if (e->EventState3 > 0.0f) {
								e->EventState3 += FPSfactor;

								if (e->EventState3 > 1750.0f) {
									FreeEntity(e->room->Objects[0]);
									e->room->Objects[0] = 0;
									RemoveEvent(e);
								}
							}
						}
					}
				}

				// [End Block]
				// New Events in SCP:CB version 1.3 - ENDSHN
				break;
			}
			if (e->EventName == "room4tunnels") {
				// [Block]
				if (e->room->dist < 10.0f && e->room->dist > 0.0f) {
					e->room->NPC[0] = CreateNPC(NPCtypeD, EntityX(e->room->obj, 1) + 1.0f, 0.5f, EntityZ(e->room->obj, 1) + 1.0f);
					e->room->NPC[0]->texture = "GFX\\npcs\\body1.jpg";
					tex = LoadTexture_Strict(e->room->NPC[0]->texture);
					EntityTexture(e->room->NPC[0]->obj, tex);
					FreeTexture(tex);
					// EntityTexture e\room\NPC[0]\obj,NTF_BodyTextures(0)

					RotateEntity(e->room->NPC[0]->Collider, 0.0f, EntityYaw(e->room->obj) - float(Rand(20, 60)), 0.0f, 1);

					SetNPCFrame(e->room->NPC[0], 19.0f);
					e->room->NPC[0]->State = 8.0f;

					// Delete e
					RemoveEvent(e);
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2gw_b") {
				// [Block]
				if (e->room->dist < 8.0f) {
					if (bbEq(e->EventState, 0.0f)) {
						e->room->NPC[0] = CreateNPC(NPCtypeGuard, EntityX(e->room->Objects[2], 1), EntityY(e->room->Objects[2], 1) + 0.5f, EntityZ(e->room->Objects[2], 1));
						PointEntity(e->room->NPC[0]->Collider, e->room->obj);
						RotateEntity(e->room->NPC[0]->Collider, 0.0f, EntityYaw(e->room->NPC[0]->Collider), 0.0f, 1);
						SetNPCFrame(e->room->NPC[0], 288.0f);
						e->room->NPC[0]->State = 8.0f;

						e->EventState = 1.0f;
					}

					// WIP
					p = CreateParticle(EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1), 6, 0.2f, 0.0f, 10);
					p->speed = 0.01f;
					RotateEntity(p->pvt, -60.0f, float(e->room->angle - 90), 0.0f);

					p->Achange = -0.02f;

					e->SoundCHN = LoopSound2(AlarmSFX(3), e->SoundCHN, Camera, e->room->Objects[3], 5.0f);
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2scps2") {
				// [Block]
				// If PlayerRoom = e\room
				if (e->room->dist < 15.0f) {
					if (Contained106) e->EventState = 2.0f;
					if (Curr106->State < 0.0f) e->EventState = 2.0f;

					if (e->EventState < 2.0f) {
						if (bbEq(e->EventState, 0.0f)) {
							LoadEventSound(e, "SFX\\Character\\Scientist\\EmilyScream.ogg");
							e->SoundCHN = PlaySound2(e->Sound, Camera, e->room->Objects[0], 100.0f, 1.0f);
							de = CreateDecal(0, EntityX(e->room->Objects[0], 1), e->room->y + 2.0f * RoomScale, EntityZ(e->room->Objects[0], 1), 90.0f, float(Rand(360)), 0.0f);
							de->Size = 0.5f;
							EntityAlpha(de->obj, 0.8f);
							EntityFX(de->obj, 1);
							e->EventState = 1.0f;
						} else if (bbEq(e->EventState, 1.0f)) {
							if (!ChannelPlaying(e->SoundCHN)) {
								e->EventState = 2.0f;
								e->room->RoomDoors[0]->locked = 0;
							} else {
								UpdateSoundOrigin(e->SoundCHN, Camera, e->room->Objects[0], 100.0f, 1.0f);
							}
						}
					} else {
						DebugLog("Removed 'room2scps2' event");
						e->room->RoomDoors[0]->locked = 0;
						de = CreateDecal(0, EntityX(e->room->Objects[0], 1), e->room->y + 2.0f * RoomScale, EntityZ(e->room->Objects[0], 1), 90.0f, float(Rand(360)), 0.0f);
						de->Size = 0.5f;
						EntityAlpha(de->obj, 0.8f);
						EntityFX(de->obj, 1);
						RemoveEvent(e);
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room1162") {
				// [Block]
				// e\EventState = A variable to determine the "nostalgia" items
				// - 0.0 = No nostalgia item
				// - 1.0 = Lost key
				// - 2.0 = Disciplinary Hearing DH-S-4137-17092
				// - 3.0 = Coin
				// - 4.0 = Movie Ticket
				// - 5.0 = Old Badge
				// e\EventState2 = Defining which slot from the Inventory should be picked
				// e\EventState3 = A check for if a item should be removed
				// - 0.0 = no item "trade" will happen
				// - 1.0 = item "trade" will happen
				// - 2.0 = the player doesn't has any items in the Inventory, giving him heavily Injuries and giving him a random item
				// - 3.0 = player got a memorial item (to explain a bit D-9341's background)
				// - 3.1 = player got a memorial item + injuries (because he didn't had any item in his inventory before)
				if (PlayerRoom == e->room) {
					GrabbedEntity = 0;

					e->EventState = 0.0f;

					int Pick1162 = 1;
					int pp = CreatePivot(e->room->obj);
					PositionEntity(pp, 976.0f, 128.0f, -640.0f, 0);

					for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
						if (!it->Picked) {
							if (EntityDistance(it->collider, e->room->Objects[0]) < 0.75f) {
								Pick1162 = 0;
							}
						}
					}

					if (int(EntityDistance(e->room->Objects[0], Collider) < 0.75f) & Pick1162) {
						DrawHandIcon = 1;
						if (MouseHit1) GrabbedEntity = e->room->Objects[0];
					}

					if (GrabbedEntity != 0) {
						e->EventState2 = float(Rand(0, MaxItemAmount - 1));
						if (Inventory(bbInt(e->EventState2)) != nullptr) {
							// randomly picked item slot has an item in it, using this slot
							e->EventState3 = 1.0f;
							DebugLog("pick1");
						} else {
							// randomly picked item slot is empty, getting the first available slot
							for (i = 0; i <= MaxItemAmount - 1; i++) {
								int isSlotEmpty = Inventory(bbInt(std::fmod(float(i) + e->EventState2, float(MaxItemAmount)))) == nullptr;

								if (!isSlotEmpty) {
									// successful
									e->EventState2 = std::fmod(float(i) + e->EventState2, float(MaxItemAmount));
								}

								if (Rand(8) == 1) {
									if (isSlotEmpty) {
										e->EventState3 = 3.1f;
									} else {
										e->EventState3 = 3.0f;
									}

									e->EventState = float(Rand(1, 5));

									// Checking if the selected nostalgia item already exists or not
									std::string itemName = "";
									if (bbEq(e->EventState, 1.0f)) {
										itemName = "Lost Key";
									} else if (bbEq(e->EventState, 2.0f)) {
										itemName = "Disciplinary Hearing DH-S-4137-17092";
									} else if (bbEq(e->EventState, 3.0f)) {
										itemName = "Coin";
									} else if (bbEq(e->EventState, 4.0f)) {
										itemName = "Movie Ticket";
									} else if (bbEq(e->EventState, 5.0f)) {
										itemName = "Old Badge";
									}

									int itemExists = 0;
									for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
										if (it->name == itemName) {
											itemExists = 1;
											break;
										}
									}

									if (itemExists) { // nostalgia item already given: the normal outcome for this slot
										e->EventState = 0.0f;
										e->EventState3 = isSlotEmpty ? 2.0f : 1.0f;
									}

									if (!isSlotEmpty) break;
								} else {
									if (isSlotEmpty) {
										e->EventState3 = 2.0f;
									} else {
										e->EventState3 = 1.0f;
										break;
									}
								}
							}
						}
					}

					// trade successful
					if (bbEq(e->EventState3, 1.0f)) {
						int shouldCreateItem = 0;

						for (itt = bbFirst<ItemTemplates>(); itt != nullptr; itt = bbAfter(itt)) {
							if (IsItemGoodFor1162(itt)) {
								if (std::string sel2 = Inventory(bbInt(e->EventState2))->itemtemplate->tempname; sel2 == "key") {
									if ((itt->tempname == "key1" || itt->tempname == "key2") & (Rand(2) == 1)) {
										shouldCreateItem = 1;
										DebugLog("lostkey");
									}
								} else if (sel2 == "paper" || sel2 == "oldpaper") {
									if ((itt->tempname == "paper") & (Rand(12) == 1)) {
										shouldCreateItem = 1;
										DebugLog("paper");
									}
								} else if (sel2 == "gasmask" || sel2 == "gasmask3" || sel2 == "supergasmask" || sel2 == "hazmatsuit" || sel2 == "hazmatsuit2" || sel2 == "hazmatsuit3") {
									if ((itt->tempname == "gasmask" || itt->tempname == "gasmask3" || itt->tempname == "supergasmask" || itt->tempname == "hazmatsuit" || itt->tempname == "hazmatsuit2" || itt->tempname == "hazmatsuit3") & (Rand(2) == 1)) {
										shouldCreateItem = 1;
										DebugLog("gasmask hazmat");
									}
								} else if (sel2 == "key1" || sel2 == "key2" || sel2 == "key3") {
									if ((itt->tempname == "key1" || itt->tempname == "key2" || itt->tempname == "key3" || itt->tempname == "misc") & (Rand(6) == 1)) {
										shouldCreateItem = 1;
										DebugLog("key");
									}
								} else if (sel2 == "vest" || sel2 == "finevest") {
									if ((itt->tempname == "vest" || itt->tempname == "finevest") & (Rand(1) == 1)) {
										shouldCreateItem = 1;
										DebugLog("vest");
									}
								} else {
									if ((itt->tempname == "misc") & (Rand(6) == 1)) {
										shouldCreateItem = 1;
										DebugLog("default");
									}
								}
							}

							if (shouldCreateItem) {
								RemoveItem(Inventory(bbInt(e->EventState2)));
								UnwearMissingItems();
								it = CreateItem(itt->name, itt->tempname, EntityX(pp, 1), EntityY(pp, 1), EntityZ(pp, 1));
								EntityType(it->collider, HIT_ITEM);
								PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\Exchange" + bbStr(Rand(0, 4)) + ".ogg"));
								e->EventState3 = 0.0f;

								GiveAchievement(Achv1162);
								MouseHit1 = 0;
								break;
							}
						}
						// trade not sucessful (player got in return to injuries a new item)
					} else if (bbEq(e->EventState3, 2.0f)) {
						Injuries += 5.0f;
						pvt = CreatePivot();
						PositionEntity(pvt, EntityX(Collider), EntityY(Collider) - 0.05f, EntityZ(Collider));
						TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
						EntityPick(pvt, 0.3f);
						de = CreateDecal(3, PickedX(), PickedY() + 0.005f, PickedZ(), 90.0f, float(Rand(360)), 0.0f);
						de->Size = 0.75f;
						ScaleSprite(de->obj, de->Size, de->Size);
						FreeEntity(pvt);
						for (itt = bbFirst<ItemTemplates>(); itt != nullptr; itt = bbAfter(itt)) {
							int tmp28 = Rand(6);
							if (IsItemGoodFor1162(itt) & int(tmp28 == 1)) {
								it = CreateItem(itt->name, itt->tempname, EntityX(pp, 1), EntityY(pp, 1), EntityZ(pp, 1));
								EntityType(it->collider, HIT_ITEM);
								GiveAchievement(Achv1162);
								MouseHit1 = 0;
								e->EventState3 = 0.0f;
								if (Injuries > 15.0f) {
									DeathMSG = "A dead Class D subject was discovered within the containment chamber of SCP-1162.";
									DeathMSG += " An autopsy revealed that his right lung was missing, which suggests";
									DeathMSG += " interaction with SCP-1162.";
									PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\BodyHorrorExchange" + bbStr(Rand(1, 4)) + ".ogg"));
									LightFlash = 5.0f;
									Kill();
								} else {
									PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\BodyHorrorExchange" + bbStr(Rand(1, 4)) + ".ogg"));
									LightFlash = 5.0f;
									Msg = "You feel a sudden overwhelming pain in your chest.";
									MsgTimer = 350.0f;
								}
								break;
							}
						}
						// trade with nostalgia item
					} else if (e->EventState3 >= 3.0f) {
						if (e->EventState3 < 3.1f) {
							PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\Exchange" + bbStr(Rand(0, 4)) + ".ogg"));
							RemoveItem(Inventory(bbInt(e->EventState2)));
							UnwearMissingItems();
						} else {
							Injuries += 5.0f;
							pvt = CreatePivot();
							PositionEntity(pvt, EntityX(Collider), EntityY(Collider) - 0.05f, EntityZ(Collider));
							TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
							EntityPick(pvt, 0.3f);
							de = CreateDecal(3, PickedX(), PickedY() + 0.005f, PickedZ(), 90.0f, float(Rand(360)), 0.0f);
							de->Size = 0.75f;
							ScaleSprite(de->obj, de->Size, de->Size);
							FreeEntity(pvt);
							if (Injuries > 15.0f) {
								DeathMSG = "A dead Class D subject was discovered within the containment chamber of SCP-1162.";
								DeathMSG += " An autopsy revealed that his right lung was missing, which suggests";
								DeathMSG += " interaction with SCP-1162.";
								PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\BodyHorrorExchange" + bbStr(Rand(1, 4)) + ".ogg"));
								LightFlash = 5.0f;
								Kill();
							} else {
								PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\BodyHorrorExchange" + bbStr(Rand(1, 4)) + ".ogg"));
								LightFlash = 5.0f;
								Msg = "You notice something moving in your pockets and a sudden pain in your chest.";
								MsgTimer = 350.0f;
							}
							e->EventState2 = 0.0f;
						}
						if (bbEq(e->EventState, 1.0f)) {
							it = CreateItem("Lost Key", "key", EntityX(pp, 1), EntityY(pp, 1), EntityZ(pp, 1));
						} else if (bbEq(e->EventState, 2.0f)) {
							it = CreateItem("Disciplinary Hearing DH-S-4137-17092", "oldpaper", EntityX(pp, 1), EntityY(pp, 1), EntityZ(pp, 1));
						} else if (bbEq(e->EventState, 3.0f)) {
							it = CreateItem("Coin", "coin", EntityX(pp, 1), EntityY(pp, 1), EntityZ(pp, 1));
						} else if (bbEq(e->EventState, 4.0f)) {
							it = CreateItem("Movie Ticket", "ticket", EntityX(pp, 1), EntityY(pp, 1), EntityZ(pp, 1));
						} else if (bbEq(e->EventState, 5.0f)) {
							it = CreateItem("Old Badge", "badge", EntityX(pp, 1), EntityY(pp, 1), EntityZ(pp, 1));
						}
						EntityType(it->collider, HIT_ITEM);
						GiveAchievement(Achv1162);
						MouseHit1 = 0;
						e->EventState3 = 0.0f;
					}
					FreeEntity(pp);
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room_gw") {
				// [Block]
				// e\EventState: Determines if the airlock is in operation or not
				// e\EventState2: The timer for the airlocks
				// e\EventState3: Checks if the player had left the airlock or not

				e->room->RoomDoors[0]->locked = 1;
				e->room->RoomDoors[1]->locked = 1;

				int brokendoor = 0;
				if (e->room->Objects[1] != 0) brokendoor = 1;

				if (PlayerRoom == e->room) {
					if (bbEq(e->EventState, 0.0f)) {
						if (EntityDistance(e->room->Objects[0], Collider) < 1.4f && bbEq(e->EventState3, 0.0f)) {
							e->EventState = 1.0f;
							if (brokendoor) {
								if (e->Sound2 != 0) {
									FreeSound_Strict(e->Sound2);
									e->Sound2 = 0;
								}
								e->Sound2 = LoadSound_Strict("SFX\\Door\\DoorSparks.ogg");
								e->SoundCHN2 = PlaySound2(e->Sound2, Camera, e->room->Objects[1], 5.0f);
							}
							StopChannel(e->SoundCHN);
							e->SoundCHN = 0;
							if (e->Sound != 0) {
								FreeSound_Strict(e->Sound);
								e->Sound = 0;
							}
							e->Sound = LoadSound_Strict("SFX\\Door\\Airlock.ogg");
							e->room->RoomDoors[0]->locked = 0;
							e->room->RoomDoors[1]->locked = 0;
							UseDoor(e->room->RoomDoors[0]);
							UseDoor(e->room->RoomDoors[1]);
							PlaySound_Strict(AlarmSFX(4));
						} else if (EntityDistance(e->room->Objects[0], Collider) > 2.4f) {
							e->EventState3 = 0.0f;
						}
					} else {
						if (e->EventState2 < 490.0f) {
							e->EventState2 += FPSfactor;
							e->room->RoomDoors[0]->open = 0;
							e->room->RoomDoors[1]->open = 0;
							if (e->EventState2 < 70.0f) {
								if (brokendoor) {
									pvt = CreatePivot();
									int d_ent = e->room->Objects[1];
									PositionEntity(pvt, EntityX(d_ent, 1), EntityY(d_ent, 1) + Rnd(0.0f, 0.05f), EntityZ(d_ent, 1));
									RotateEntity(pvt, 0.0f, EntityYaw(d_ent, 1) + 90.0f, 0.0f);
									MoveEntity(pvt, 0.0f, 0.0f, 0.2f);

									if (ParticleAmount > 0) {
										for (i = 0; i <= 1 + 2 * (ParticleAmount - 1); i++) {
											p = CreateParticle(EntityX(pvt), EntityY(pvt), EntityZ(pvt), 7, 0.002f, 0.0f, 25);
											p->speed = Rnd(0.01f, 0.05f);
											// RotateEntity(p\pvt, Rnd(-20, 20), Rnd(360), 0)
											float tmp29 = Rnd(-10.0f, 10.0f);
											RotateEntity(p->pvt, Rnd(-45.0f, 0.0f), EntityYaw(pvt) + tmp29, 0.0f);

											p->size = 0.0075f;
											ScaleSprite(p->obj, p->size, p->size);

											// EntityOrder p\obj,-1

											p->Achange = -0.05f;
										}
									}

									FreeEntity(pvt);
								}

							} else if (e->EventState2 > 210.0f && e->EventState2 < 70.0f * 5.5f) {
								pvt = CreatePivot(e->room->obj);
								for (i = 0; i <= 1; i++) {
									if (e->room->RoomTemplate->Name == "room3gw") {
										if (i == 0) {
											PositionEntity(pvt, -288.0f, 416.0f, 320.0f, 0);
										} else {
											PositionEntity(pvt, 192.0f, 416.0f, 320.0f, 0);
										}
									} else {
										if (i == 0) {
											PositionEntity(pvt, 312.0f, 416.0f, -128.0f, 0);
										} else {
											PositionEntity(pvt, 312.0f, 416.0f, 224.0f, 0);
										}
									}

									p = CreateParticle(EntityX(pvt, 1), EntityY(pvt, 1), EntityZ(pvt, 1), 6, 0.8f, 0.0f, 50);
									p->speed = 0.025f;
									RotateEntity(p->pvt, 90.0f, 0.0f, 0.0f);

									p->Achange = -0.02f;
								}

								FreeEntity(pvt);
								if (e->SoundCHN == 0) e->SoundCHN = PlaySound2(e->Sound, Camera, e->room->Objects[0], 5.0f);
							}
						} else {
							e->EventState = 0.0f;
							e->EventState2 = 0.0f;
							e->EventState3 = 1.0f;
							if (e->room->RoomDoors[0]->open == 0) {
								e->room->RoomDoors[0]->locked = 0;
								e->room->RoomDoors[1]->locked = 0;
								UseDoor(e->room->RoomDoors[0]);
								UseDoor(e->room->RoomDoors[1]);
							}
						}
					}

					if (brokendoor) {
						if (ChannelPlaying(e->SoundCHN2)) {
							UpdateSoundOrigin(e->SoundCHN2, Camera, e->room->Objects[1], 5.0f);
						}
					}
					if (ChannelPlaying(e->SoundCHN)) {
						UpdateSoundOrigin(e->SoundCHN, Camera, e->room->Objects[0], 5.0f);
					}
				} else {
					e->EventState3 = 0.0f;
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2sl") {
				// [Block]
				// e\EventState: Determines if the player already entered the room or not (0 = No, 1 = Yes)
				// e\EventState2: Variable used for the SCP-049 event
				// e\EventState3: Checks if Lever is activated or not

				// Camera-Spawning Code + SCP-049-Spawning (will now be loaded in the QuickLoadEvents function)
				// [Block]
				if (PlayerRoom == e->room) {
					if (e->EventStr == "" && QuickLoadPercent == -1) {
						QuickLoadPercent = 0;
						QuickLoad_CurrEvent = e;
						e->EventStr = "0";
					}
				}
				// [End Block]

				// SCP-049
				// [Block]
				if (bbEq(e->EventState, 1.0f)) {
					if (e->EventState2 < 0.0f) {
						if (bbEq(e->EventState2, -350.0f)) {
							for (sc = bbFirst<SecurityCams>(); sc != nullptr; sc = bbAfter(sc)) {
								if (sc->room == e->room) {
									if (EntityDistance(sc->ScrObj, Camera) < 5.0f) {
										if (EntityVisible(sc->ScrObj, Camera)) {
											e->EventState2 = Min(e->EventState2 + FPSfactor, 0.0f);
											break;
										}
									}
								}
							}
						} else {
							e->EventState2 = Min(e->EventState2 + FPSfactor, 0.0f);
						}
					} else if (bbEq(e->EventState2, 0.0f)) {
						if (e->room->NPC[0] != nullptr) {
							// PositionEntity e\room\NPC[0]\Collider,EntityX(e\room\NPC[0]\Collider),EntityY(e\room\Objects[7],True),EntityZ(e\room\NPC[0]\Collider)
							float AdjDist1 = 0.0f;
							float AdjDist2 = 0.0f;
							int Adj1 = -1;
							int Adj2 = -1;
							for (i = 0; i <= 3; i++) {
								if (e->room->AdjDoor[i] != nullptr) {
									if (Adj1 == -1) {
										AdjDist1 = EntityDistance(e->room->Objects[7], e->room->AdjDoor[i]->frameobj);
										Adj1 = i;
									} else {
										AdjDist2 = EntityDistance(e->room->Objects[7], e->room->AdjDoor[i]->frameobj);
										Adj2 = i;
									}
								}
							}
							if (AdjDist1 > AdjDist2) {
								PositionEntity(e->room->NPC[0]->Collider, EntityX(e->room->AdjDoor[Adj1]->frameobj), EntityY(e->room->Objects[7], 1), EntityZ(e->room->AdjDoor[Adj1]->frameobj));
							} else {
								PositionEntity(e->room->NPC[0]->Collider, EntityX(e->room->AdjDoor[Adj2]->frameobj), EntityY(e->room->Objects[7], 1), EntityZ(e->room->AdjDoor[Adj2]->frameobj));
							}
							PointEntity(e->room->NPC[0]->Collider, e->room->obj);
							MoveEntity(e->room->NPC[0]->Collider, 0.0f, 0.0f, -1.0f);
							ResetEntity(e->room->NPC[0]->Collider);
							e->room->NPC[0]->HideFromNVG = 0;
							e->room->NPC[0]->PathX = EntityX(e->room->NPC[0]->Collider);
							e->room->NPC[0]->PathZ = EntityZ(e->room->NPC[0]->Collider);
							e->room->NPC[0]->State = 5.0f;
							DebugLog("aaaaaaaaa");
							e->EventState2 = 1.0f;
						}
					} else if (bbEq(e->EventState2, 1.0f)) {
						if (e->room->NPC[0]->PathStatus != 1) {
							e->room->NPC[0]->PathStatus = FindPath(e->room->NPC[0], EntityX(e->room->Objects[15], 1), EntityY(e->room->Objects[15], 1), EntityZ(e->room->Objects[15], 1));
						} else {
							DebugLog("bbbbbbbbb");
							e->EventState2 = 2.0f;
						}
					} else if (bbEq(e->EventState2, 2.0f)) {
						if (e->room->NPC[0]->PathStatus != 1) {
							e->room->NPC[0]->State3 = 1.0f;
							e->EventState2 = 3.0f;
							e->room->NPC[0]->PathTimer = 0.0f;
							DebugLog("ccccccccc");
						} else {
							if (EntityDistance(e->room->NPC[0]->Collider, e->room->RoomDoors[0]->frameobj) < 5.0f) {
								e->room->RoomDoors[0]->locked = 1;
								e->room->RoomDoors[1]->locked = 1;
								if (bbEq(e->room->NPC[0]->Reload, 0.0f)) {
									PlaySound_Strict(LoadTempSound("SFX\\Door\\DoorOpen079.ogg"));
									DebugLog("079 - OPEN DOORS IN ROOM2SL");
									e->room->NPC[0]->Reload = 1.0f;
								}
								if (!e->room->RoomDoors[0]->open) {
									e->room->RoomDoors[0]->open = 1;
									sound = Rand(0, 2);
									PlaySound2(OpenDoorSFX(0, sound), Camera, e->room->RoomDoors[0]->obj);
								}
								if (!e->room->RoomDoors[1]->open) {
									e->room->RoomDoors[1]->open = 1;
									sound = Rand(0, 2);
									PlaySound2(OpenDoorSFX(0, sound), Camera, e->room->RoomDoors[1]->obj);
								}
							}
							if (bbEq(e->room->NPC[0]->Reload, 1.0f)) {
								e->room->NPC[0]->DropSpeed = 0.0f;
							}
						}

						if (bbNe(e->room->NPC[0]->State, 5.0f)) {
							e->EventState2 = 7.0f;
							DebugLog("fffffffff");
						}
					} else if (bbEq(e->EventState2, 3.0f)) {
						if (bbNe(e->room->NPC[0]->State, 5.0f)) {
							e->EventState2 = 7.0f;
							DebugLog("fffffffff");
						}

						if (MeNPCSeesPlayer(e->room->NPC[0], 1) == 2) {
							e->EventState2 = 4.0f;
							DebugLog("ddddddddd");
						}

						if (e->room->NPC[0]->PathStatus != 1) {
							// If e\room\NPC[0]\PathTimer# < 70*3
							if (bbEq(e->room->NPC[0]->PathTimer, 0.0f)) {
								// e\room\NPC[0]\PathTimer# = e\room\NPC[0]\PathTimer# + FPSfactor
								if (e->room->NPC[0]->PrevState == 1) {
									if (e->room->NPC[0]->SoundChn2 == 0) {
										e->room->NPC[0]->Sound2 = LoadSound_Strict("SFX\\SCP\\049\\Room2SL1.ogg");
										e->room->NPC[0]->SoundChn2 = PlaySound2(e->room->NPC[0]->Sound2, Camera, e->room->NPC[0]->Collider);
									} else {
										if (!ChannelPlaying(e->room->NPC[0]->SoundChn2)) {
											e->room->NPC[0]->PathTimer = 1.0f;
											e->room->NPC[0]->SoundChn2 = 0;
										}
									}
								} else if (e->room->NPC[0]->PrevState == 2) {
									if (bbEq(e->room->NPC[0]->State3, 3.0f)) {
										if (e->room->NPC[0]->SoundChn2 == 0) {
											e->room->NPC[0]->Sound2 = LoadSound_Strict("SFX\\SCP\\049\\Room2SL2.ogg");
											e->room->NPC[0]->SoundChn2 = PlaySound2(e->room->NPC[0]->Sound2, Camera, e->room->NPC[0]->Collider);
										} else {
											if (!ChannelPlaying(e->room->NPC[0]->SoundChn2)) {
												e->room->NPC[0]->PathTimer = 1.0f;
												e->room->NPC[0]->SoundChn2 = 0;
											}
										}
									} else {
										if (e->room->NPC[0]->Frame >= 1118.0f) {
											e->room->NPC[0]->PathTimer = 1.0f;
										}
									}
								}
							} else {
								if (float sel3 = e->room->NPC[0]->State3; bbEq(sel3, 1.0f)) {
									e->room->NPC[0]->PathStatus = FindPath(e->room->NPC[0], EntityX(e->room->Objects[16], 1), EntityY(e->room->Objects[16], 1), EntityZ(e->room->Objects[16], 1));
									e->room->NPC[0]->PrevState = 1;
									DebugLog("Path1");
								} else if (bbEq(sel3, 2.0f)) {
									e->room->NPC[0]->PathStatus = FindPath(e->room->NPC[0], EntityX(e->room->Objects[15], 1), EntityY(e->room->Objects[15], 1), EntityZ(e->room->Objects[15], 1));
									e->room->NPC[0]->PrevState = 2;
									DebugLog("Path2");
								} else if (bbEq(sel3, 3.0f)) {
									e->room->NPC[0]->PathStatus = FindPath(e->room->NPC[0], EntityX(e->room->Objects[17], 1), EntityY(e->room->Objects[17], 1), EntityZ(e->room->Objects[17], 1));
									e->room->NPC[0]->PrevState = 2;
									DebugLog("Path3");
								} else if (bbEq(sel3, 4.0f)) {
									e->room->NPC[0]->PathStatus = FindPath(e->room->NPC[0], e->room->NPC[0]->PathX, 0.1f, e->room->NPC[0]->PathZ);
									e->room->NPC[0]->PrevState = 2;
									DebugLog("Path4");
								} else if (bbEq(sel3, 5.0f)) {
									e->EventState2 = 5.0f;
								}
								e->room->NPC[0]->PathTimer = 0.0f;
								e->room->NPC[0]->State3 += 1.0f;
							}
						}
					} else if (bbEq(e->EventState2, 4.0f)) {
						if (bbNe(e->room->NPC[0]->State, 5.0f)) {
							e->EventState2 = 7.0f;
							e->room->NPC[0]->State3 = 6.0f;
							DebugLog("fffffffff");
						}
					} else if (bbEq(e->EventState2, 5.0f)) {
						// RemoveNPC(e\room\NPC[0])
						DebugLog("ddddddddd");
						e->room->NPC[0]->State = 2.0f;
						for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
							if (r != PlayerRoom) {
								if ((EntityDistance(r->obj, e->room->NPC[0]->Collider) < HideDistance * 2.0f) & (EntityDistance(r->obj, e->room->NPC[0]->Collider) > HideDistance)) {
									e->room->NPC[0]->PathStatus = FindPath(e->room->NPC[0], EntityX(r->obj), EntityY(r->obj), EntityZ(r->obj));
									e->room->NPC[0]->PathTimer = 0.0f;
									if (e->room->NPC[0]->PathStatus == 1) e->EventState2 = 6.0f;
									break;
								}
							}
						}
					} else if (bbEq(e->EventState2, 6.0f)) {
						if (MeNPCSeesPlayer(e->room->NPC[0], 1) || e->room->NPC[0]->State2 > 0.0f || e->room->NPC[0]->LastSeen > 0) {
							DebugLog("fffffffff");
							e->EventState2 = 7.0f;
						} else {
							// Still playing the Music for SCP-049 (in the real, SCP-049's State will be set to 2, causing it to stop playing the chasing track)
							if (PlayerRoom == e->room) {
								ShouldPlay = 20;
							}
							if (e->room->NPC[0]->PathStatus != 1) {
								e->room->NPC[0]->Idle = 4200.0f; // (Making SCP-049 idle for one minute (twice as fast for aggressive NPCs = True))
								PositionEntity(e->room->NPC[0]->Collider, 0.0f, 500.0f, 0.0f);
								ResetEntity(e->room->NPC[0]->Collider);
								DebugLog("eeeeeeeee");
								e->EventState2 = 7.0f;
							}
						}
						// ElseIf e\EventState2 = 7
						//	e\room\RoomDoors[0]\locked = False
						//	e\room\RoomDoors[1]\locked = False
						//	e\EventState2 = 8
					}

					if (e->room->NPC[0] != nullptr) {
						if (e->EventState2 < 7.0f) {
							if (e->EventState2 > 2.0f) {
								if (bbAbs(EntityY(e->room->RoomDoors[0]->frameobj) - EntityY(e->room->NPC[0]->Collider)) > 1.0f) {
									if (bbAbs(EntityY(e->room->RoomDoors[0]->frameobj) - EntityY(Collider)) < 1.0f) {
										if (e->room->RoomDoors[0]->open) {
											e->room->RoomDoors[0]->open = 0;
											e->room->RoomDoors[0]->fastopen = 1;
											PlaySound_Strict(LoadTempSound("SFX\\Door\\DoorClose079.ogg"));
											DebugLog("079 - CLOSE DOOR AT HALLWAY IN ROOM2SL");
										}
									}
								} else {
									if (e->room->RoomDoors[0]->open == 0) {
										e->room->RoomDoors[0]->fastopen = 0;
										e->room->RoomDoors[0]->open = 1;
										sound = Rand(0, 2);
										PlaySound2(OpenDoorSFX(0, sound), Camera, e->room->RoomDoors[0]->obj);
										PlaySound_Strict(LoadTempSound("SFX\\Door\\DoorOpen079.ogg"));
										DebugLog("079 - OPEN DOOR AT HALLWAY IN ROOM2SL");
									}
								}
							}

							// If e\EventState2 > 0 Then CanSave% = False
						} else {
							if (e->room->RoomDoors[0]->open == 0) {
								e->room->RoomDoors[0]->fastopen = 0;
								e->room->RoomDoors[0]->open = 1;
								sound = Rand(0, 2);
								PlaySound2(OpenDoorSFX(0, sound), Camera, e->room->RoomDoors[0]->obj);
								PlaySound_Strict(LoadTempSound("SFX\\Door\\DoorOpen079.ogg"));
								DebugLog("079 - OPEN DOOR AT HALLWAY IN ROOM2SL");
							}
						}
					}
				}
				// [End Block]

				// Other code
				// [Block]
				if (PlayerRoom == e->room) {
					// Lever for checkpoint locking (might have a function in the future for the case if the checkpoint needs to be locked again)
					e->EventState3 = float(UpdateLever(e->room->Levers[0]));
					if (bbEq(e->EventState3, 1.0f)) {
						UpdateCheckpointMonitors(0);
						if (MonitorTimer < 50.0f) {
							EntityTexture(e->room->Objects[20], e->room->Textures[0], 1);
						} else {
							EntityTexture(e->room->Objects[20], e->room->Textures[0], 2);
						}
					} else {
						TurnCheckpointMonitorsOff(0);
						EntityTexture(e->room->Objects[20], e->room->Textures[0], 0);
					}

					// Checking if the monitors and such should be rendered or not
					if (bbAbs(EntityY(e->room->RoomDoors[0]->frameobj) - EntityY(Collider)) > 1.0f) {
						for (i = 0; i <= 14; i++) {
							if (e->room->Objects[i] != 0 && i != 7) {
								ShowEntity(e->room->Objects[i]);
							}
						}
						for (sc = bbFirst<SecurityCams>(); sc != nullptr; sc = bbAfter(sc)) {
							if (sc->room == e->room) {
								if (sc->ScrObj != 0) {
									ShowEntity(sc->ScrObj);
								}
								if (sc->ScrOverlay != 0) {
									ShowEntity(sc->ScrOverlay);
								}
								break;
							}
						}
						for (i = 0; i <= 3; i++) {
							if (PlayerRoom->Adjacent[i] != nullptr) {
								EntityAlpha(GetChild(PlayerRoom->Adjacent[i]->obj, 2), 0.0f);
							}
						}
					} else {
						for (i = 0; i <= 14; i++) {
							if (e->room->Objects[i] != 0 && i != 7) {
								HideEntity(e->room->Objects[i]);
							}
						}
						for (sc = bbFirst<SecurityCams>(); sc != nullptr; sc = bbAfter(sc)) {
							if (sc->room == e->room) {
								if (sc->ScrObj != 0) {
									HideEntity(sc->ScrObj);
								}
								if (sc->ScrOverlay != 0) {
									HideEntity(sc->ScrOverlay);
								}
								break;
							}
						}
					}
				}

				for (e2 = bbFirst<Events>(); e2 != nullptr; e2 = bbAfter(e2)) {
					if (e2->EventName == "008") {
						if (bbEq(e2->EventState, 2.0f)) {
							EntityTexture(e->room->Objects[21], e->room->Textures[0], 3);
						} else {
							EntityTexture(e->room->Objects[21], e->room->Textures[1], 6);
						}
					}
				}
				// [End Block]

				// [End Block]
				break;
			}
			if (e->EventName == "096spawn") {
				// [Block]
				if (e->room->dist < HideDistance) {
					// Checking some statements in order to determine if SCP-096 can spawn in this room
					// [Block]
					if (bbNe(e->EventState, 2.0f)) {
						if (Curr096 != nullptr) {
							if (EntityDistance(Curr096->Collider, Collider) < 40.0f) {
								e->EventState = 2.0f;
								DebugLog("Failed to spawn SCP-096 in room " + e->room->RoomTemplate->Name);
								DebugLog("- SCP-096 too close to player");
							}

							for (e2 = bbFirst<Events>(); e2 != nullptr; e2 = bbAfter(e2)) {
								if (e2->EventName == "room2servers") {
									if (e2->EventState > 0.0f && e2->room->NPC[0] != nullptr) {
										e->EventState = 2.0f;
										DebugLog("Failed to spawn SCP-096 in room " + e->room->RoomTemplate->Name);
										DebugLog("- room2servers event still in progress");
										break;
									}
								}
							}

							for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
								if (r->RoomTemplate->Name == "checkpoint1") {
									if (r->dist < 10.0f) {
										e->EventState = 2.0f;
										DebugLog("Failed to spawn SCP-096 in room " + e->room->RoomTemplate->Name);
										DebugLog("- too close to checkpoint1");
										break;
									}
								}
							}

							if (bbNe(Curr096->State, 5.0f)) {
								e->EventState = 2.0f;
								DebugLog("Failed to spawn SCP-096 in room " + e->room->RoomTemplate->Name);
								DebugLog("- SCP-096 enraged");
							}

							if (EntityDistance(Curr096->Collider, e->room->obj) > EntityDistance(Curr096->Collider, Collider)) {
								e->EventState = 2.0f;
								DebugLog("Failed to spawn SCP-096 in room " + e->room->RoomTemplate->Name);
								DebugLog("- Room is too far away");
							}
						}
						for (e2 = bbFirst<Events>(); e2 != nullptr; e2 = bbAfter(e2)) {
							if (e2->EventName == "room2servers") {
								if (bbEq(e2->EventState, 0.0f)) { // And (Abs(e2\room\dist-e\room\dist)<HideDistance)
									e->EventState = 2.0f;
									DebugLog("Failed to spawn SCP-096 in room " + e->room->RoomTemplate->Name);
									DebugLog("- room2servers event not activated + room is too close to room2servers");
									break;
								}
							}
						}
						if (PlayerRoom == e->room) e->EventState = 2.0f;
					}

					// [End Block]

					if (bbEq(e->EventState, 0.0f)) {
						if (e->room->RoomTemplate->Name == "room4pit" || e->room->RoomTemplate->Name == "room3pit" || e->room->RoomTemplate->Name == "room3z2" || e->room->RoomTemplate->Name == "room4tunnels" || e->room->RoomTemplate->Name == "room3tunnel") {
							if (e->room->RoomTemplate->Name == "room4pit" || e->room->RoomTemplate->Name == "room4tunnels") {
								place = Rand(0, 3);
							} else {
								place = Rand(0, 2);
							}

							if (place == 0) {
								xspawn = -608.0f;
								zspawn = 0.0f;
							} else if (place == 1) {
								xspawn = 0.0f;
								zspawn = -608.0f;
							} else if (place == 2) {
								xspawn = 608.0f;
								zspawn = 0.0f;
							} else {
								xspawn = 0.0f;
								zspawn = 608.0f;
							}
						} else {
							xspawn = Rnd(-100.0f, 100.0f);
							zspawn = Rnd(-100.0f, 100.0f);
						}
						pvt = CreatePivot(e->room->obj);
						PositionEntity(pvt, xspawn, 0.0f, zspawn);
						if (Curr096 == nullptr) {
							Curr096 = CreateNPC(NPCtype096, EntityX(pvt, 1), e->room->y + 0.5f, EntityZ(pvt, 1));
							DebugLog(bbStr(EntityY(Curr096->Collider)));
						} else {
							PositionEntity(Curr096->Collider, EntityX(pvt, 1), e->room->y + 0.5f, EntityZ(pvt, 1));
							ResetEntity(Curr096->Collider);
						}
						PointEntity(Curr096->Collider, Collider);
						RotateEntity(Curr096->Collider, 0.0f, EntityYaw(Curr096->Collider) + 180.0f, 0.0f);
						FreeEntity(pvt);
						Curr096->State = 5.0f;

						DebugLog("SCP-096 successfully placed in " + Chr(34) + e->room->RoomTemplate->Name + Chr(34));
						e->EventState = 1.0f;
					} else if (bbEq(e->EventState, 1.0f)) {
						PointEntity(Curr096->Collider, Collider);
						RotateEntity(Curr096->Collider, 0.0f, EntityYaw(Curr096->Collider) + 180.0f, 0.0f);

						if (EntityDistance(Curr096->Collider, Collider) < HideDistance * 0.5f) {
							if (EntityVisible(Curr096->Collider, Camera)) {
								PointEntity(Curr096->Collider, Collider);
								RotateEntity(Curr096->Collider, 0.0f, EntityYaw(Curr096->Collider) + Rnd(170.0f, 190.0f), 0.0f);
								e->EventState = 2.0f;
							}
						}
					} else if (bbEq(e->EventState, 3.0f)) {
						e->EventState = 2.0f;
					}
				} else {
					if (bbEq(e->EventState, 2.0f)) {
						if (Rand(-1, 1 + 2 * SelectedDifficulty->aggressiveNPCs) > 0) {
							e->EventState = 0.0f;
						} else {
							e->EventState = 3.0f;
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "medibay") {
				// [Block]
				// e\EventState: Determines if the player has entered the room or not
				//	- 0 : Not entered
				//	- 1 : Has entered
				// e\EventState2: A timer for the zombie wake up

				// Hiding/Showing the props in this room
				if (PlayerRoom != e->room) {
					HideEntity(e->room->Objects[0]);
				} else {
					ShowEntity(e->room->Objects[0]);
					// Setup
					if (bbEq(e->EventState, 0.0f)) {
						e->room->NPC[0] = CreateNPC(NPCtype008, EntityX(e->room->Objects[3], 1), 0.5f, EntityZ(e->room->Objects[3], 1));
						RotateEntity(e->room->NPC[0]->Collider, 0.0f, float(e->room->angle - 90), 0.0f);
						e->EventState = 1.0f;
					}

					if (EntityDistance(e->room->NPC[0]->Collider, Collider) < 1.2f) {
						if (bbEq(e->EventState2, 0.0f)) {
							LightBlink = 12.0f;
							PlaySound_Strict(LightSFX);
							e->EventState2 = FPSfactor;
						}
					}
				}

				if (e->EventState2 > 0.0f && e->EventState2 < 280.0f) {
					e->EventState2 += FPSfactor;
				} else if (e->EventState2 >= 280.0f) {
					if (bbEq(e->room->NPC[0]->State, 0.0f)) {
						e->room->NPC[0]->State = 2.0f;
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "dimension1499") {
				// [Block]
				if (PlayerRoom != e->room) {
					if (e->room->Objects[0] != 0) {
						for (i = 1; i <= 15; i++) {
							HideEntity(e->room->Objects[i]);
						}
					}
					if (EntityY(Collider) > EntityY(e->room->obj) - 0.5f) {
						PlayerRoom = e->room;
					}
				}
				if (bbEq(e->EventState, 2.0f)) {
					if (e->SoundCHN != 0) {
						StopStream_Strict(e->SoundCHN);
						StopChannel(e->SoundCHN2);
						e->SoundCHN = 0;
						e->SoundCHN2 = 0;
					}
					HideEntity(NTF_1499Sky);
					HideChunks();
					for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
						if (n->NPCtype == NPCtype1499) {
							RemoveNPC(n);
							// n\Idle = True
						}
					}
					for (du = bbFirst<Dummy1499>(); du != nullptr; du = bbAfter(du)) {
						FreeEntity(du->obj);
						bbDelete(du);
					}
					if (e->EventState3 < 2100.0f) {
						e->EventState3 = 0.0f;
					}
					e->EventState = 1.0f;
					if (e->Sound2 != 0) {
						FreeSound_Strict(e->Sound2);
						e->Sound2 = 0;
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2offices035") {
				// [Block]
				int is035released = 0;

				for (e2 = bbFirst<Events>(); e2 != nullptr; e2 = bbAfter(e2)) {
					if (e2 != e && e2->EventName == "room035") {
						if (e2->EventState < 0.0f) {
							is035released = 1;
							break;
						}
					}
				}

				if (is035released) {
					if (e->room->dist < 8.0f) {
						if (e->room->NPC[0] == nullptr) {
							e->room->NPC[0] = CreateNPC(NPCtypeD, e->room->x, 0.5f, e->room->z);
							RotateEntity(e->room->NPC[0]->Collider, 0.0f, float(e->room->angle + 180), 0.0f);
							MoveEntity(e->room->NPC[0]->Collider, 0.0f, 0.0f, -0.5f);
							e->room->NPC[0]->State = 3.0f;
							e->room->NPC[0]->texture = "GFX\\npcs\\035victim.jpg";
							ChangeNPCTextureID(e->room->NPC[0], 7);
							SetNPCFrame(e->room->NPC[0], 19.0f);
						}
						if (e->room->NPC[1] == nullptr) {
							if (EntityDistance(e->room->NPC[0]->Collider, Collider) < 2.5f) {
								e->room->NPC[1] = CreateNPC(NPCtypeTentacle, EntityX(e->room->NPC[0]->Collider), 0.0f, EntityZ(e->room->NPC[0]->Collider));
								RotateEntity(e->room->NPC[1]->Collider, 0.0f, float(e->room->angle), 0.0f);
								MoveEntity(e->room->NPC[1]->Collider, 0.0f, 0.0f, 0.6f);
							}
						}
					} else {
						if (e->room->dist > HideDistance) {
							if (e->room->NPC[1] != nullptr) {
								RemoveNPC(e->room->NPC[1]);
								e->room->NPC[1] = nullptr;
							}
						}
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room1archive") {
				// [Block]
				if (bbEq(e->EventState, 0.0f)) {
					e->EventState = float(Rand(1, 3));
				} else {
					e->room->RoomDoors[0]->KeyCard = bbInt(e->EventState);
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room2shaft") {
				// [Block]
				if (bbEq(e->EventState, 0.0f)) {
					e->room->NPC[0] = CreateNPC(NPCtypeGuard, EntityX(e->room->Objects[1], 1), EntityY(e->room->Objects[1], 1) + 0.5f, EntityZ(e->room->Objects[1], 1));
					RotateEntity(e->room->NPC[0]->Collider, 0.0f, float(e->room->angle + 180), 0.0f, 1);

					SetNPCFrame(e->room->NPC[0], 286.0f);
					e->room->NPC[0]->State = 8.0f;

					e->EventState = 1.0f;
				}

				if (PlayerRoom == e->room) {
					UpdateButton(e->room->Objects[2]);
					if (int(ClosestButton == e->room->Objects[2]) & MouseHit1) {
						Msg = "The elevator appears to be broken.";
						PlaySound2(ButtonSFX2, Camera, e->room->Objects[2]);
						MsgTimer = 350.0f;
						MouseHit1 = 0;
					}
				}
				// [End Block]
				break;
			}
			if (e->EventName == "room1lifts") {
				// [Block]
				if (PlayerRoom == e->room) {
					for (i = 0; i <= 1; i++) {
						UpdateButton(e->room->Objects[i]);
						if (int(ClosestButton == e->room->Objects[i]) & MouseHit1) {
							Msg = "The elevator appears to be broken.";
							PlaySound2(ButtonSFX2, Camera, e->room->Objects[i]);
							MsgTimer = 350.0f;
							MouseHit1 = 0;
						}
					}
				}
				// [End Block]
				break;
			}
		} while (0);

		if (e != nullptr) {
			CatchErrors(Chr(34) + e->EventName + Chr(34) + " event");
		} else {
			CatchErrors("Deleted event");
		}
	}
bb_exit1:;

	// This here is necessary because the 294 drinks with explosion effect didn't worked anymore - ENDSHN
	if (ExplosionTimer > 0.0f) {
		ExplosionTimer += FPSfactor;

		if (ExplosionTimer < 140.0f) {
			if (ExplosionTimer - FPSfactor < 5.0f) {
				ExplosionSFX = LoadSound_Strict("SFX\\Ending\\GateB\\Nuke1.ogg");
				PlaySound_Strict(ExplosionSFX);
				CameraShake = 10.0f;
				ExplosionTimer = 5.0f;
			}

			CameraShake = CurveValue(ExplosionTimer / 60.0f, CameraShake, 50.0f);
		} else {
			CameraShake = Min(ExplosionTimer / 20.0f, 20.0f);
			if (ExplosionTimer - FPSfactor < 140.0f) {
				BlinkTimer = 1.0f;
				ExplosionSFX = LoadSound_Strict("SFX\\Ending\\GateB\\Nuke2.ogg");
				PlaySound_Strict(ExplosionSFX);
				for (i = 0; i <= 10 + 10 * (ParticleAmount + 1); i++) {
					float tmp30 = Rnd(-0.5f, 0.5f);
					float tmp31 = Rnd(0.2f, 0.6f);
					float tmp32 = Rnd(0.2f, 1.5f);
					p = CreateParticle(EntityX(Collider) + Rnd(-0.5f, 0.5f), EntityY(Collider) - tmp32, EntityZ(Collider) + tmp30, 0, tmp31, 0.0f, 350);
					RotateEntity(p->pvt, -90.0f, 0.0f, 0.0f, 1);
					p->speed = Rnd(0.05f, 0.07f);
				}
			}
			LightFlash = Min((ExplosionTimer - 140.0f) / 10.0f, 5.0f);

			if (ExplosionTimer > 160.0f) KillTimer = Min(KillTimer, -0.1f);
			if (ExplosionTimer > 500.0f) ExplosionTimer = 0.0f;

			// a dirty workaround to prevent the collider from falling down into the facility once the nuke goes off,
			// causing the UpdateEvent function to be called again and crashing the game
			PositionEntity(Collider, EntityX(Collider), 200.0f, EntityZ(Collider));
		}
	}
}

void UpdateDimension1499() {
	int tex = 0;
	bbRef<Events> e;
	bbRef<NPCs> n, n2;
	bbRef<Rooms> r;
	bbRef<Items> it;
	int i = 0, j = 0;
	bbRef<Dummy1499> du, du2;
	int temp = 0;
	float scale = 0.0f;
	int x = 0, y = 0;

	for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
		if (e->EventName == "dimension1499") {
			// [Block]
			// e\EventState: If player entered dimension (will be resetted after the player leaves it)
			// 0: The player never entered SCP-1499
			// 1: The player had already entered the dimension at least once
			// 2: The player is in dimension
			// e\EventState2: Used to count the amount of times the player has entered the 1499 dimension (for a little spawning event)
			// e\EventState3: Variable used for the 1499 church event
			if (PlayerRoom == e->room) {
				if (e->EventState < 2.0f) {
					// 1499 random generator
					// [Block]
					if (bbEq(e->EventState, 0.0f)) {
						if (e->EventStr == "" && QuickLoadPercent == -1) {
							QuickLoadPercent = 0;
							QuickLoad_CurrEvent = e;
							e->EventStr = "load0";
						}
					} else {
						e->EventState = 2.0f;
					}
					// [End Block]
					// For n.NPCs = Each NPCs
					//	If n\NPCtype = NPCtype1499
					//		n\Idle = False
					//		n\State = 0
					//		;If Rand(2)=1 Then n\State2 = 500*3
					//		n\Angle = Rnd(360)
					//		PositionEntity n\Collider,EntityX(n\Collider)+Rnd(-60.0,60.0),EntityY(n\Collider)+0.05,EntityZ(n\Collider)+Rnd(-60.0,60.0)
					//		ResetEntity n\Collider
					//	EndIf
					// Next
					int value = Rand(2, 3);
					if (bbEq(e->EventState2, double(value)) || bbEq(e->EventState2, 4.0f)) {
						for (i = -1; i <= 1; i++) {
							for (j = -1; j <= 1; j++) {
								if (i != 0 && j != 0) {
									n = CreateNPC(NPCtype1499, EntityX(Collider) + 0.75f * float(i), EntityY(Collider) + 0.05f, EntityZ(Collider) + 0.75f * float(j));
									PointEntity(n->Collider, Collider);
									RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider), 0.0f);
									n->State = 2.0f;
								} else if (i != 0 || j != 0) {
									n = CreateNPC(NPCtype1499, EntityX(Collider) + float(i), EntityY(Collider) + 0.05f, EntityZ(Collider) + float(j));
									PointEntity(n->Collider, Collider);
									RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider), 0.0f);
									n->State = 2.0f;
								}
							}
						}
						e->EventState2 = 5.0f;
					}
					if (e->EventState3 < 2100.0f) {
						// Guards at the entrance to church
						n = CreateNPC(NPCtype1499, e->room->x + 4055.0f * RoomScale, e->room->y + 240.0f * RoomScale, e->room->z + 1884.0f * RoomScale);
						n->PrevState = 3;
						n->Angle = 270.0f;
						RotateEntity(n->Collider, 0.0f, n->Angle, 0.0f);
						n2 = CreateNPC(NPCtype1499, e->room->x + 4055.0f * RoomScale, e->room->y + 240.0f * RoomScale, e->room->z + 2876.0f * RoomScale);
						n2->PrevState = 3;
						n2->Angle = 270.0f;
						RotateEntity(n2->Collider, 0.0f, n2->Angle, 0.0f);
						n->Target = n2;
						n2->Target = n;
						e->room->NPC[2] = n;
						e->room->NPC[3] = n2;
						// More guards
						n = CreateNPC(NPCtype1499, e->room->x - 1877.0f * RoomScale, e->room->y + 192.0f * RoomScale, e->room->z + 1071.0f * RoomScale);
						n->PrevState = 3;
						n->Angle = 270.0f;
						RotateEntity(n->Collider, 0.0f, n->Angle, 0.0f);
						n2 = CreateNPC(NPCtype1499, e->room->x - 1877.0f * RoomScale, e->room->y + 192.0f * RoomScale, e->room->z + 3503.0f * RoomScale);
						n2->PrevState = 3;
						n2->Angle = 270.0f;
						RotateEntity(n2->Collider, 0.0f, n2->Angle, 0.0f);
						n->Target = n2;
						n2->Target = n;
						e->room->NPC[4] = n;
						e->room->NPC[5] = n2;
						// Guard at stairs
						n = CreateNPC(NPCtype1499, e->room->x - 2761.0f * RoomScale, e->room->y + 240.0f * RoomScale, e->room->z + 3204.0f * RoomScale);
						n->PrevState = 1;
						n->Angle = 180.0f;
						RotateEntity(n->Collider, 0.0f, n->Angle, 0.0f);
						n->Speed = 0.0f;
						// King
						n = CreateNPC(NPCtype1499, e->room->x - 1917.0f * RoomScale, e->room->y + 1904.0f * RoomScale, e->room->z + 2308.0f * RoomScale);
						n->PrevState = 2;
						n->Angle = 270.0f;
						RotateEntity(n->Collider, 0.0f, n->Angle, 0.0f);
						tex = LoadTexture_Strict("GFX\\npcs\\1499_King.jpg");
						EntityTexture(n->obj, tex);
						FreeTexture(tex);
						e->room->NPC[0] = n;
						// Guard next to king
						n = CreateNPC(NPCtype1499, e->room->x - 1917.0f * RoomScale, e->room->y + 1904.0f * RoomScale, e->room->z + 2052.0f * RoomScale);
						n->PrevState = 1;
						n->Angle = 270.0f;
						RotateEntity(n->Collider, 0.0f, n->Angle, 0.0f);
						e->room->NPC[1] = n;
						// 1499-1 instances praying in church
						// Zone 1
						for (x = 0; x <= 7; x++) {
							for (y = 0; y <= 2; y++) {
								du = bbNew<Dummy1499>();
								for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
									if (n->NPCtype == NPCtype1499 && n->PrevState != 2) {
										du->obj = CopyEntity(n->obj);
										break;
									}
								}
								scale = GetINIFloat("DATA\\NPCs.ini", "SCP-1499-1", "scale") / 4.0f * Rnd(0.8f, 1.0f);
								ScaleEntity(du->obj, scale, scale, scale);
								EntityFX(du->obj, 1);
								du->anim = Rand(0, 1);
								// 2560=x		768=z
								// 1687.0
								float tmp = Rnd(-0.5f, 0.5f);
								PositionEntity(du->obj, Max(Min(e->room->x + (1887.0f - 2560.0f / 7.0f * float(x)) * RoomScale + tmp, e->room->x + 1887.0f * RoomScale), e->room->x - 873.0f * RoomScale), e->room->y, Max(Min(e->room->z + (1796.0f - 384.0f * float(y)) * RoomScale + Rnd(-0.5f, 0.5f), e->room->z + 1796.0f * RoomScale), e->room->z + 1028.0f * RoomScale));
								RotateEntity(du->obj, 0.0f, 270.0f, 0.0f);
								EntityAutoFade(du->obj, 25.0f, 39.0f);
							}
						}
						// Zone 2
						for (x = 0; x <= 6; x++) {
							for (y = 0; y <= 2; y++) {
								du = bbNew<Dummy1499>();
								for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
									if (n->NPCtype == NPCtype1499 && n->PrevState != 2) {
										du->obj = CopyEntity(n->obj);
										break;
									}
								}
								scale = GetINIFloat("DATA\\NPCs.ini", "SCP-1499-1", "scale") / 4.0f * Rnd(0.8f, 1.0f);
								ScaleEntity(du->obj, scale, scale, scale);
								EntityFX(du->obj, 1);
								du->anim = Rand(0, 1);
								// 2048=x		768=z
								// 1175.0
								float tmp2 = Rnd(-0.5f, 0.5f);
								PositionEntity(du->obj, Max(Min(e->room->x + (1375.0f - 2048.0f / 6.0f * float(x)) * RoomScale + tmp2, e->room->x + 1375.0f * RoomScale), e->room->x - 873.0f * RoomScale), e->room->y, Max(Min(e->room->z + (3588.0f - 384.0f * float(y)) * RoomScale + Rnd(-0.5f, 0.5f), e->room->z + 3588.0f * RoomScale), e->room->z + 2820.0f * RoomScale));
								RotateEntity(du->obj, 0.0f, 270.0f, 0.0f);
								EntityAutoFade(du->obj, 25.0f, 39.0f);
							}
						}
						// 4055, 240, 2084
						// 4055, 240, 3076
						// -2761, 240, 3204 for stairs guard
						// -1449, 240, 1092
						// -1449, 240, 3524
						// -1917, 1904, 2052 - guard
						// -1917, 1904, 2308 - king

						// 1687, 240, 1028
						// 1687, 240, 1796
						// -873, 240, 1796
						// -873, 240, 1028
						// that's the First zone
						// 1175, 240, 2820
						// 1175, 240, 3588
						// -873, 240, 3588
						// -873, 240, 2820
						// that's For second zone
					} else {
						HideEntity(e->room->Levers[1]);
					}

					for (i = 0; i <= 14; i++) {
						float tmp3 = Rnd(-20.0f, 20.0f);
						n = CreateNPC(NPCtype1499, EntityX(Collider) + tmp3, EntityY(Collider) + 0.1f, EntityZ(Collider) + Rnd(-20.0f, 20.0f));
						if (Rand(2) == 1) n->State2 = 1500.0f;
						n->Angle = Rnd(360.0f);
						n->State2 = 0.0f;
						if (EntityDistance(n->Collider, Collider) < 10.0f) {
							n->State = 2.0f;
						}
					}
				}

				// PositionEntity e\room\Objects[0],0,800,0
				if (!DebugHUD) {
					CameraFogRange(Camera, 40.0f, 80.0f);
					CameraFogColor(Camera, 96.0f, 97.0f, 104.0f);
					CameraClsColor(Camera, 96.0f, 97.0f, 104.0f);
					CameraRange(Camera, 0.05f, 90.0f);
				} else {
					CameraFogRange(Camera, 120.0f, 120.0f);
					CameraFogColor(Camera, 96.0f, 97.0f, 104.0f);
					CameraClsColor(Camera, 96.0f, 97.0f, 104.0f);
					CameraRange(Camera, 0.05f, 120.0f);
				}

				for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
					HideEntity(r->obj);
				}
				ShowEntity(e->room->obj);
				if (QuickLoadPercent == 100 || QuickLoadPercent == -1) {
					UpdateChunks(e->room, 15);
					ShowEntity(NTF_1499Sky);
					Update1499Sky();
					ShouldPlay = 18;
					if (EntityY(Collider) < 800.0f) {
						PositionEntity(Collider, EntityX(Collider), 800.5f, EntityZ(Collider), 1);
						ResetEntity(Collider);
					}
					// A hacky fix to make items not fall that are in dimension1499
					for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
						if (EntityY(it->collider) > 750.0f) {
							if (EntityY(it->collider) < 800.0f) {
								PositionEntity(it->collider, EntityX(it->collider), 800.5f, EntityZ(it->collider));
								ResetEntity(it->collider);
							}
						}
					}
					for (du = bbFirst<Dummy1499>(); du != nullptr; du = bbAfter(du)) {
						if (e->EventState3 < 2100.0f) {
							if (du->anim == 0) {
								// 321-361
								if (AnimTime(du->obj) <= 360.5f) {
									Animate2(du->obj, AnimTime(du->obj), 321, 361, 0.2f, 0);
									// 362-402
								} else if ((AnimTime(du->obj) > 361.5f) & (AnimTime(du->obj) <= 401.5f)) {
									Animate2(du->obj, AnimTime(du->obj), 362, 402, 0.2f, 0);
								} else {
									temp = Rand(0, 1);
									if (temp == 0) {
										SetAnimTime(du->obj, 321.0f);
									} else {
										SetAnimTime(du->obj, 362.0f);
									}
								}
							} else {
								// 413-453
								if (AnimTime(du->obj) <= 452.5f) {
									Animate2(du->obj, AnimTime(du->obj), 413, 453, 0.2f, 0);
									// 454-498
								} else if ((AnimTime(du->obj) > 453.5f) & (AnimTime(du->obj) <= 497.5f)) {
									Animate2(du->obj, AnimTime(du->obj), 454, 498, 0.2f, 0);
								} else {
									temp = Rand(0, 1);
									if (temp == 0) {
										SetAnimTime(du->obj, 413.0f);
									} else {
										SetAnimTime(du->obj, 454.0f);
									}
								}
							}
						} else {
							if (du->anim == 0) {
								if ((AnimTime(du->obj) <= 411.5f) & (AnimTime(du->obj) > 320.5f)) {
									Animate2(du->obj, AnimTime(du->obj), 403, 412, 0.2f, 0);
								} else {
									Animate2(du->obj, AnimTime(du->obj), 296, 320, 0.2f, 1);
								}
							} else {
								if ((AnimTime(du->obj) <= 507.5f) & (AnimTime(du->obj) > 320.5f)) {
									Animate2(du->obj, AnimTime(du->obj), 499, 508, 0.2f, 0);
								} else {
									Animate2(du->obj, AnimTime(du->obj), 296, 320, 0.2f, 1);
								}
							}
							int pvt = CreatePivot();
							PositionEntity(pvt, EntityX(du->obj), EntityY(du->obj), EntityZ(du->obj), 1);
							PointEntity(pvt, Collider);
							RotateEntity(du->obj, 0.0f, CurveAngle(EntityYaw(pvt), EntityYaw(du->obj) - 180.0f, 10.0f) + 180.0f, 0.0f);
							FreeEntity(pvt);
						}
					}
					// -56,0,2287
					// X distance: 2160
					// Z distance: 1408

					// Player is inside the church
					if (e->EventState3 < 700.0f) {
						if (bbAbs(EntityX(Collider) - (e->room->x - 56.0f * RoomScale)) < 2160.0f * RoomScale) {
							if (bbAbs(EntityZ(Collider) - (e->room->z + 2287.0f * RoomScale)) < 1408.0f * RoomScale) {
								e->EventState3 += FPSfactor;
								// CurrMusicVolume = 1.0
							}
						}
					} else if (e->EventState3 >= 700.0f && e->EventState3 < 1400.0f) {
						for (i = 0; i <= 1; i++) {
							e->room->NPC[i]->Reload = 1.0f;
						}
						e->EventState3 = 1400.0f;
					} else if (bbEq(e->EventState3, 1400.0f)) {
						if (e->room->NPC[0]->Frame > 854.5f) {
							for (i = 2; i <= 5; i++) {
								if (i == 2) {
									if (e->room->NPC[i]->Sound != 0) {
										FreeSound_Strict(e->room->NPC[i]->Sound);
										e->room->NPC[i]->Sound = 0;
									}
									e->room->NPC[i]->Sound = LoadSound_Strict("SFX\\SCP\\1499\\Triggered.ogg");
									e->room->NPC[i]->SoundChn = PlaySound2(e->room->NPC[i]->Sound, Camera, e->room->NPC[i]->Collider, 50.0f);
								}
								e->room->NPC[i]->State = 1.0f;
								e->room->NPC[i]->Frame = 203.0f;
							}
							e->EventState3 = 2100.0f;
						}
					}

					// If Abs(EntityX(Collider)-(e\room\x-56.0*RoomScale))<2160.0*RoomScale Then
					//	If Abs(EntityZ(Collider)-(e\room\z+2287.0*RoomScale))<1408.0*RoomScale Then
					//		ShouldPlay = 66
					//	EndIf
					// EndIf

					if (e->room->NPC[0] != nullptr) {
						ShowEntity(e->room->Levers[1]);
						if (e->EventState3 < 2100.0f) {
							ShouldPlay = 66;
							if (NowPlaying == 66) {
								if (e->SoundCHN == 0) {
									e->Sound2 = LoadSound_Strict("SFX\\Music\\HaveMercyOnMe(Choir).ogg");
									e->SoundCHN = StreamSound_Strict("SFX\\Music\\HaveMercyOnMe(NoChoir).ogg", MusicVolume);
									e->SoundCHN_isStream = 1;
								}
								// If e\SoundCHN2<>0 Then
								//	UpdateStreamSoundOrigin(e\SoundCHN2,Camera,e\room\Levers[0])
								// EndIf
							}
							if (e->Sound2 != 0) {
								e->SoundCHN2 = LoopSound2(e->Sound2, e->SoundCHN2, Camera, e->room->Levers[0], 10.0f, MusicVolume);
							}
						} else {
							ShouldPlay = 19;
							if (e->SoundCHN != 0) {
								StopStream_Strict(e->SoundCHN);
								StopChannel(e->SoundCHN2);
								e->SoundCHN = 0;
								e->SoundCHN2 = 0;
							}
							if (e->Sound2 != 0) {
								FreeSound_Strict(e->Sound2);
								e->Sound2 = 0;
							}
						}
					}

					if (EntityDistance(Collider, e->room->obj) > 40.0f) {
						for (du = bbFirst<Dummy1499>(); du != nullptr; du = bbAfter(du)) {
							HideEntity(du->obj);
						}
					} else {
						for (du = bbFirst<Dummy1499>(); du != nullptr; du = bbAfter(du)) {
							ShowEntity(du->obj);
						}
					}
				} else {
					DropSpeed = 0.0f;
				}
				CurrStepSFX = 3;
				PlayerFallingPickDistance = 0.0f;
			} else {
				if (bbEq(e->EventState, 2.0f)) {
					if (e->SoundCHN != 0) {
						StopStream_Strict(e->SoundCHN);
						StopChannel(e->SoundCHN2);
						e->SoundCHN = 0;
						e->SoundCHN2 = 0;
					}
					HideEntity(NTF_1499Sky);
					HideChunks();
					for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
						if (n->NPCtype == NPCtype1499) {
							RemoveNPC(n);
							// n\Idle = True
						}
					}
					for (du = bbFirst<Dummy1499>(); du != nullptr; du = bbAfter(du)) {
						FreeEntity(du->obj);
						bbDelete(du);
					}
					if (e->EventState3 < 2100.0f) {
						e->EventState3 = 0.0f;
					}
					e->EventState = 1.0f;
					if (e->Sound2 != 0) {
						FreeSound_Strict(e->Sound2);
						e->Sound2 = 0;
					}
				}
			}
			// [End Block]
		}
	}
}

void UpdateEndings() {
	int temp = 0, ent = 0, obj = 0;
	bbRef<Events> e2;
	bbRef<NPCs> n2;
	float angle = 0.0f, xtemp = 0.0f, ztemp = 0.0f, dist = 0.0f;
	bbRef<Emitters> em;
	bbRef<Decals> de;
	bbRef<Events> e;
	bbRef<NPCs> n;
	bbRef<Rooms> r;
	int i = 0, pvt = 0;
	bbRef<Particles> p;

	for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
		if (e->EventName == "exit1") {
			// [Block]
			if (PlayerRoom == e->room) {
				if (EntityY(Collider) > 1040.0f * RoomScale) {
					// For r.Rooms = Each Rooms
					//	HideEntity r\obj
					// Next
					ShowEntity(e->room->obj);

					// Curr106\State = 20000
					// Curr106\Idle = True

					if (bbEq(e->EventState, 0.0f)) {
						DrawLoading(0, 1);

						for (i = 0; i <= MaxRoomLights - 1; i++) {
							if (e->room->LightSprites[i] != 0) {
								EntityFX(e->room->LightSprites[i], 1 + 8);
							}
						}

						for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
							RemoveNPC(n);
						}
						Curr173 = nullptr;
						Curr106 = nullptr;
						Curr096 = nullptr;
						Curr5131 = nullptr;

						CameraFogMode(Camera, 0);
						SecondaryLightOn = 1.0f;

						// Music(5) = LoadSound_Strict("SFX\Music\GateB1.ogg")
						DrawLoading(60, 1);
						// Music(6) = LoadSound_Strict("SFX\Music\GateB2.ogg")
						DrawLoading(90, 1);

						e->room->NPC[0] = CreateNPC(NPCtypeApache, e->room->x, 100.0f, e->room->z);
						e->room->NPC[0]->State = 1.0f;

						e->room->NPC[1] = CreateNPC(NPCtypeGuard, EntityX(e->room->Objects[4], 1), EntityY(e->room->Objects[4], 1) + 0.2f, EntityZ(e->room->Objects[4], 1));
						e->room->NPC[1]->State = 0.0f;
						e->room->NPC[1]->State2 = 10.0f;

						pvt = CreatePivot();
						PositionEntity(pvt, EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1));

						e->room->Objects[0] = LoadMesh_Strict("GFX\\map\\exit1terrain.b3d", e->room->obj);
						ScaleEntity(e->room->Objects[0], RoomScale, RoomScale, RoomScale, 1);
						RotateEntity(e->room->Objects[0], 0.0f, float(e->room->angle), 0.0f, 1);
						PositionEntity(e->room->Objects[0], EntityX(pvt), EntityY(pvt), EntityZ(pvt), 1);

						FreeEntity(pvt);

						Delay(100);

						Sky = sky_CreateSky("GFX\\map\\sky\\sky");
						RotateEntity(Sky, 0.0f, float(e->room->angle - 90), 0.0f);

						e->EventState = 1.0f;

						for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
							if (n->NPCtype == NPCtypeMTF) {
								RemoveNPC(n);
							}
						}

						DrawLoading(100, 1);
					} else {
						UpdateSky();

						if (e->EventState < 2.0f && SelectedEnding == "") {
							if (bbEq(e->room->NPC[0]->State, 2.0f)) {
								ShouldPlay = 6;
							} else {
								e->EventState2 = std::fmod(e->EventState2 + FPSfactor, 3600.0f);
								PositionEntity(e->room->NPC[0]->Collider, EntityX(e->room->obj, 1) + Cos(e->EventState2 / 10.0f) * 6000.0f * RoomScale, 14000.0f * RoomScale, EntityZ(e->room->obj, 1) + Sin(e->EventState2 / 10.0f) * 6000.0f * RoomScale);
								RotateEntity(e->room->NPC[0]->Collider, 7.0f, e->EventState2 / 10.0f, 20.0f);
								ShouldPlay = 5;
							}

							if (EntityDistance(Collider, e->room->Objects[10]) < 320.0f * RoomScale) {
								e->EventState = 2.0f;
								e->room->RoomDoors[2]->open = 0;
								e->room->RoomDoors[2]->locked = 6;
								e->room->RoomDoors[3]->open = 0;
								e->room->RoomDoors[3]->locked = 6;

								e->room->NPC[2] = CreateNPC(NPCtypeApache, EntityX(e->room->Objects[9], 1), EntityY(e->room->Objects[9], 1) + 0.5f, EntityZ(e->room->Objects[9], 1));
								e->room->NPC[2]->State = 3.0f;

								e->room->NPC[3] = CreateNPC(NPCtypeApache, EntityX(e->room->Objects[7], 1), EntityY(e->room->Objects[7], 1) - 2.0f, EntityZ(e->room->Objects[7], 1));
								e->room->NPC[3]->State = 3.0f;

								e->room->NPC[0]->State = 3.0f;

								// e\SoundCHN = PlaySound_Strict (LoadTempSound("SFX\Ending\GateB\682Battle.ogg"))
								PlayAnnouncement("SFX\\Ending\\GateB\\682Battle.ogg");
							}
						} else {
							ShouldPlay = 6;
							e->EventState += FPSfactor;

							if (e->EventState < 40.0f * 70.0f) {
								e->room->NPC[0]->EnemyX = EntityX(e->room->Objects[11], 1) + Sin(float(MilliSecs2()) / 25.0f) * 3.0f;
								e->room->NPC[0]->EnemyY = EntityY(e->room->Objects[11], 1) + Cos(float(MilliSecs()) / 85.0f) + 9.0f;
								e->room->NPC[0]->EnemyZ = EntityZ(e->room->Objects[11], 1) + Cos(float(MilliSecs()) / 25.0f) * 3.0f;

								e->room->NPC[2]->EnemyX = EntityX(e->room->Objects[11], 1) + Sin(float(MilliSecs2()) / 23.0f) * 3.0f;
								e->room->NPC[2]->EnemyY = EntityY(e->room->Objects[11], 1) + Cos(float(MilliSecs()) / 83.0f) + 5.0f;
								e->room->NPC[2]->EnemyZ = EntityZ(e->room->Objects[11], 1) + Cos(float(MilliSecs()) / 23.0f) * 3.0f;

								if (bbEq(e->room->NPC[3]->State, 3.0f)) {
									e->room->NPC[3]->EnemyX = EntityX(e->room->Objects[11], 1) + Sin(float(MilliSecs2()) / 20.0f) * 3.0f;
									e->room->NPC[3]->EnemyY = EntityY(e->room->Objects[11], 1) + Cos(float(MilliSecs()) / 80.0f) + 3.5f;
									e->room->NPC[3]->EnemyZ = EntityZ(e->room->Objects[11], 1) + Cos(float(MilliSecs()) / 20.0f) * 3.0f;
								}
							}
						}

						if (e->EventState > 0.6f * 70.0f && e->EventState < 42.2f * 70.0f) {
							if (e->EventState < 0.7f * 70.0f) {
								CameraShake = 0.5f;
							} else if (e->EventState > 3.2f * 70.0f && e->EventState < 3.3f * 70.0f) {
								CameraShake = 0.5f;
							} else if (e->EventState > 6.1f * 70.0f && e->EventState < 6.2f * 70.0f) {
								CameraShake = 0.5f;
							} else if (e->EventState > 10.8f * 70.0f && e->EventState < 10.9f * 70.0f) {
								CameraShake = 0.5f;
							} else if (e->EventState > 12.1f * 70.0f && e->EventState < 12.3f * 70.0f) {
								CameraShake = 1.0f;
							} else if (e->EventState > 13.3f * 70.0f && e->EventState < 13.5f * 70.0f) {
								CameraShake = 1.5f;
							} else if (e->EventState > 16.5f * 70.0f && e->EventState < 18.5f * 70.0f) {
								CameraShake = 3.0f;
							} else if (e->EventState > 21.5f * 70.0f && e->EventState < 24.0f * 70.0f) {
								CameraShake = 2.0f;
							} else if (e->EventState > 25.5f * 70.0f && e->EventState < 27.0f * 70.0f) {
								CameraShake = 2.0f;
							} else if (e->EventState > 31.0f * 70.0f && e->EventState < 31.5f * 70.0f) {
								CameraShake = 0.5f;
							} else if (e->EventState > 35.0f * 70.0f && e->EventState < 36.5f * 70.0f) {
								CameraShake = 1.5f;
								if (e->EventState - FPSfactor <= 35.0f * 70.0f) {
									e->SoundCHN = StreamSound_Strict("SFX\\Ending\\GateB\\DetonatingAlphaWarheads.ogg", SFXVolume, 0);
									e->SoundCHN_isStream = 1;
								}
							} else if (e->EventState > 39.5f * 70.0f && e->EventState < 39.8f * 70.0f) {
								CameraShake = 1.0f;
							} else if (e->EventState > 42.0f * 70.0f) {
								CameraShake = 0.5f;

								// helicopters leave
								e->room->NPC[0]->EnemyX = EntityX(e->room->Objects[19], 1) + 4.0f;
								e->room->NPC[0]->EnemyY = EntityY(e->room->Objects[19], 1) + 4.0f;
								e->room->NPC[0]->EnemyZ = EntityZ(e->room->Objects[19], 1) + 4.0f;

								e->room->NPC[2]->EnemyX = EntityX(e->room->Objects[19], 1);
								e->room->NPC[2]->EnemyY = EntityY(e->room->Objects[19], 1);
								e->room->NPC[2]->EnemyZ = EntityZ(e->room->Objects[19], 1);
							}
						}

						if (e->EventState >= 45.0f * 70.0f) {
							if (e->EventState < 75.0f * 70.0f) {
								if (e->SoundCHN2 == 0) {
									e->SoundCHN2 = StreamSound_Strict("SFX\\Ending\\GateB\\Siren.ogg", SFXVolume, Mode);
									e->SoundCHN2_isStream = 1;
								}
							} else {
								if (SelectedEnding == "") {
									ShouldPlay = 66;

									StopStream_Strict(e->SoundCHN);
									StopStream_Strict(e->SoundCHN2);

									temp = 1;
									for (e2 = bbFirst<Events>(); e2 != nullptr; e2 = bbAfter(e2)) {
										if (e2->EventName == "room2nuke") {
											temp = bbInt(e2->EventState);
											break;
										}
									}

									if (temp == 1) { // remote detonation on -> explode
										ExplosionTimer = Max(ExplosionTimer, 0.1f);
										SelectedEnding = "B2";
									} else {
										// LoadEventSound(e,"SFX\Ending\GateB\AlphaWarheadsFail.ogg")
										// e\SoundCHN = PlaySound_Strict(e\Sound)
										PlayAnnouncement("SFX\\Ending\\GateB\\AlphaWarheadsFail.ogg");

										for (i = 0; i <= 1; i++) {
											n = CreateNPC(NPCtypeMTF, EntityX(e->room->Objects[18], 1) + float(i) * 0.4f, EntityY(e->room->Objects[18], 1) + 0.29f, EntityZ(e->room->Objects[18], 1) + float(i) * 0.4f);
										}

										n = CreateNPC(NPCtypeMTF, EntityX(e->room->RoomDoors[2]->obj, 1), EntityY(e->room->RoomDoors[2]->obj, 1) + 0.29f, (EntityZ(e->room->RoomDoors[2]->obj, 1) + EntityZ(e->room->RoomDoors[3]->obj, 1)) / 2.0f);

										for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
											if (n->NPCtype == NPCtypeMTF) {
												n->LastSeen = bbInt(70.0f * Rnd(30.0f, 35.0f));
												n->State = 3.0f;
												n->State2 = 10.0f;
												n->EnemyX = EntityX(Collider);
												n->EnemyY = EntityY(Collider);
												n->EnemyZ = EntityZ(Collider);
											}
										}

										DebugLog("MTF Units spawned!");

										e->EventState = 85.0f * 70.0f;

										SelectedEnding = "B3";
										e->EventState3 = 0.0f; // was the "079 unlocked Gate B" flag; from here on the MTF detection timer
									}

									// EndIf
								} else {
									if (SelectedEnding == "B3") {
										e->room->NPC[0]->EnemyX = EntityX(e->room->Objects[11], 1) + Sin(float(MilliSecs2()) / 25.0f) * 3.0f;
										e->room->NPC[0]->EnemyY = EntityY(e->room->Objects[11], 1) + Cos(float(MilliSecs()) / 85.0f) + 9.0f;
										e->room->NPC[0]->EnemyZ = EntityZ(e->room->Objects[11], 1) + Cos(float(MilliSecs()) / 25.0f) * 3.0f;

										e->room->NPC[2]->EnemyX = EntityX(e->room->Objects[11], 1) + Sin(float(MilliSecs2()) / 23.0f) * 3.0f;
										e->room->NPC[2]->EnemyY = EntityY(e->room->Objects[11], 1) + Cos(float(MilliSecs()) / 83.0f) + 5.0f;
										e->room->NPC[2]->EnemyZ = EntityZ(e->room->Objects[11], 1) + Cos(float(MilliSecs()) / 23.0f) * 3.0f;

										e->room->RoomDoors[5]->open = 1;

										// Update the MTF Units everytime they cannot detect the player
										if (bbEq(e->EventState3, 0.0f)) {
											for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
												if (n->NPCtype == NPCtypeMTF) {
													if (bbEq(n->State, 5.0f)) {
														n->State = 3.0f;
														n->PathStatus = FindPath(n, EntityX(Collider), EntityY(Collider), EntityZ(Collider));
														n->PathTimer = float(70 * Rand(15, 20));
														n->LastSeen = 70 * 300;
													}
													if (EntityDistance(n->Collider, Collider) < 3.0f) {
														n->State = 5.0f;
														n->PathStatus = 0;
														n->PathTimer = 0.0f;
														n->CurrSpeed = 0.0f;
													}
												}
											}
										}

										for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
											if (n->NPCtype == NPCtypeMTF) {
												if (bbEq(n->State, 5.0f) & (EntityDistance(n->Collider, Collider) < 3.0f)) {
													if (bbEq(e->EventState3, 0.0f)) {
														PlaySound_Strict(LoadTempSound("SFX\\Ending\\GateB\\PlayerDetect.ogg"));
														e->EventState3 += FPSfactor;
														for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
															if (n2->NPCtype == n->NPCtype) {
																n2->State = 5.0f;
																n2->PathStatus = 0;
																n2->PathTimer = 0.0f;
																n2->CurrSpeed = 0.0f;
															}
														}
														break;
													}
												}
											}
										}

										if (e->EventState3 > 0.0f && e->EventState3 <= 500.0f) {
											e->EventState3 += FPSfactor;
											UnableToMove = 1;
											for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
												if (n->NPCtype == NPCtypeMTF) {
													n->EnemyX = EntityX(Collider);
													n->EnemyY = EntityY(Collider);
													n->EnemyZ = EntityZ(Collider);
													n->BoneToManipulate = "spine";
													n->ManipulateBone = 1;
													n->ManipulationType = 1;
													n->Gravity = 0;
													n->GravityMult = 0.0f;
												}
											}
										} else if (e->EventState3 > 500.0f) {
											ent = LoadSprite("GFX\\blooddrop1.png", 1 + 2);
											EntityFX(ent, 1 + 2 + 8);
											ScaleSprite(ent, 1.5f, 1.5f);
											ShouldPlay = 0;
											CurrSpeed = 0.0f;
											PlaySound_Strict(LoadTempSound("SFX\\Ending\\GateB\\Gunshot.ogg"));
											GodMode = 0;
											NoClip = 0;
											KillTimer = -0.1f;
											DeathMSG = "";
											Kill();
											BlinkTimer = -10.0f;

											for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
												if (n->NPCtype == NPCtypeMTF) {
													RemoveNPC(n);
												}
											}
											RemoveEvent(e);
											break;
										}
									}
								}
							}
						}

						if (e->EventState > 26.5f * 70.0f) {
							if (e->room->Objects[12] == 0) {
								e->room->Objects[12] = LoadMesh_Strict("GFX\\NPCs\\682arm.b3d");
								ScaleEntity(e->room->Objects[12], 0.15f, 0.15f, 0.15f);
								temp = bbInt((Min((EntityDistance(e->room->NPC[3]->Collider, Collider) / RoomScale - 3000.0f) / 4.0f, 1000.0f) + 12192.0f) * RoomScale);
								PositionEntity(e->room->Objects[12], EntityX(e->room->NPC[3]->Collider), 12192.0f * RoomScale, EntityZ(e->room->NPC[3]->Collider));
								RotateEntity(e->room->Objects[12], 0.0f, float(e->room->angle) + Rnd(-10.0f, 10.0f), 0.0f, 1);
								TurnEntity(e->room->Objects[12], 0.0f, 0.0f, 180.0f);
							} else {
								if (WrapAngle(EntityRoll(e->room->Objects[12])) < 340.0f) {
									angle = WrapAngle(EntityRoll(e->room->Objects[12]));
									TurnEntity(e->room->Objects[12], 0.0f, 0.0f, (5.0f + bbAbs(Sin(angle)) * 2.0f) * FPSfactor);
									if ((angle < 270.0f) & (WrapAngle(EntityRoll(e->room->Objects[12])) >= 270.0f)) {
										PlaySound_Strict(LoadTempSound("SFX\\Character\\Apache\\Crash1.ogg"));
										e->room->NPC[3]->State = 4.0f;
										e->room->NPC[3]->State2 = 1.0f;
										e->room->NPC[3]->EnemyX = EntityX(e->room->Objects[7], 1);
										e->room->NPC[3]->EnemyY = EntityY(e->room->Objects[7], 1) - 2.5f;
										e->room->NPC[3]->EnemyZ = EntityZ(e->room->Objects[7], 1);

										em = CreateEmitter(EntityX(e->room->NPC[3]->Collider), EntityY(e->room->NPC[3]->Collider), EntityZ(e->room->NPC[3]->Collider), 0);
										em->Room = PlayerRoom;
										em->RandAngle = 45.0f;
										em->Gravity = -0.18f;
										em->LifeTime = 400;
										em->SizeChange = Rnd(0.005f, 0.007f);
										em->Achange = -0.004f;
										TurnEntity(em->Obj, float(-80 + 20 * i), 0.0f, 0.0f);
										EntityParent(em->Obj, e->room->NPC[3]->Collider);

										if (ParticleAmount > 0) {
											for (i = 0; i <= 3 + 4 * (ParticleAmount - 1); i++) {
												p = CreateParticle(EntityX(e->room->NPC[3]->Collider), EntityY(e->room->NPC[3]->Collider), EntityZ(e->room->NPC[3]->Collider), 0, Rnd(0.5f, 1.0f), -0.1f, 200);
												p->speed = 0.01f;
												p->SizeChange = 0.01f;
												p->A = 1.0f;
												p->Achange = -0.005f;
												float tmp = Rnd(360.0f);
												RotateEntity(p->pvt, Rnd(360.0f), tmp, 0.0f);
												MoveEntity(p->pvt, 0.0f, 0.0f, 0.3f);
											}

											for (i = 0; i <= 6 + 6 * (ParticleAmount - 1); i++) {
												p = CreateParticle(EntityX(e->room->NPC[3]->Collider), EntityY(e->room->NPC[3]->Collider), EntityZ(e->room->NPC[3]->Collider), 0, 0.02f, 0.003f, 200);
												p->speed = 0.04f;
												p->A = 1.0f;
												p->Achange = -0.005f;
												float tmp2 = Rnd(360.0f);
												RotateEntity(p->pvt, Rnd(360.0f), tmp2, 0.0f);
											}
										}
									}
								} else {
									HideEntity(e->room->Objects[12]);
								}
							}
						}

						// 0.5
						// 2.1
						// 3.3
						// 6.5 - 8.5
						// 11.5-14
						// 15.5-17
						// 21
						// 25-26.5
						// 29.5
						// 32
					}

					// dist = Max(Min(EntityDistance(Collider, e\room\objects[3])/10000.0,1.0),0.0)
					// EntityAlpha Fog, 1.0-dist
					HideEntity(Fog);
					CameraFogRange(Camera, 5.0f, 45.0f);

					angle = Max(Sin(EntityYaw(Collider)), 0.0f);
					// 250,230,200
					CameraFogColor(Camera, 200.0f + angle * 50.0f, 200.0f + angle * 30.0f, 200.0f);
					CameraClsColor(Camera, 200.0f + angle * 50.0f, 200.0f + angle * 30.0f, 200.0f);
					CameraRange(Camera, 0.05f, 60.0f);

					AmbientLight(140.0f, 140.0f, 140.0f);

					if (ParticleAmount > 0) {
						if (Rand(3) == 1) {
							float tmp3 = Rnd(0.9f, 2.0f);
							float tmp4 = Rnd(-2.0f, 2.0f);
							p = CreateParticle(EntityX(Camera) + Rnd(-2.0f, 2.0f), EntityY(Camera) + tmp3, EntityZ(Camera) + tmp4, 2, 0.006f, 0.0f, 300);
							p->speed = Rnd(0.002f, 0.003f);
							float tmp5 = Rnd(-15.0f, 15.0f);
							RotateEntity(p->pvt, Rnd(-20.0f, 20.0f), float(e->room->angle - 90) + tmp5, 0.0f, 0);

							p->SizeChange = -1e-05f;
						}
					}

					// Helicopter spots or player is within range. --> Start shooting.
					if (bbNe(e->room->NPC[1]->State, 1.0f)) {
						if (int(EntityDistance(e->room->NPC[1]->Collider, Collider) < 15.0f) | EntityVisible(e->room->NPC[0]->Collider, Collider)) {
							e->room->NPC[1]->State = 1.0f;
							e->room->NPC[1]->State3 = 1.0f;
						}
					}

					// Below roof or inside catwalk. --> Stop shooting.
					if ((EntityDistance(e->room->NPC[1]->Collider, Collider) < 8.9f) | (EntityDistance(e->room->Objects[5], Collider) < 16.9f)) {
						e->room->NPC[1]->State3 = 0.0f;
					} else {
						e->room->NPC[1]->State3 = 1.0f;
					}
				}
			}
			// [End Block]
		} else if (e->EventName == "gatea") {
			// [Block]
			if (PlayerRoom == e->room) {
				for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
					HideEntity(r->obj);
				}
				ShowEntity(e->room->obj);

				if (bbEq(e->EventState, 0.0f)) {
					DrawLoading(0);
					e->room->Objects[0] = LoadMesh_Strict("GFX\\MAP\\gateatunnel.b3d");
					PositionEntity(e->room->Objects[0], EntityX(e->room->obj, 1), EntityY(e->room->obj, 1), EntityZ(e->room->obj, 1));
					ScaleEntity(e->room->Objects[0], RoomScale, RoomScale, RoomScale);
					EntityType(e->room->Objects[0], HIT_MAP);
					EntityPickMode(e->room->Objects[0], 3);
					EntityParent(e->room->Objects[0], e->room->obj);

					DrawLoading(30);

					for (i = 0; i <= e->room->MaxLights; i++) {
						if (e->room->LightSprites[i] != 0) {
							EntityFX(e->room->LightSprites[i], 1 + 8);
						}
					}

					for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
						if (n != Curr106 && n != Curr173) {
							RemoveNPC(n);
						}
					}
					Curr173->Idle = 1.0f;
					Curr096 = nullptr;
					Curr5131 = nullptr;

					CameraFogMode(Camera, 0);
					SecondaryLightOn = 1.0f;

					HideDistance = 35.0f;

					for (i = 2; i <= 4; i++) {
						e->room->NPC[i] = CreateNPC(NPCtypeApache, e->room->x, e->room->y + 11.0f, e->room->z);
						e->room->NPC[i]->State = float(!Contained106);
					}

					CreateConsoleMsg("WARNING! Teleporting away from this area may cause bugs or crashing.");

					Sky = sky_CreateSky("GFX\\map\\sky\\sky");
					RotateEntity(Sky, 0.0f, float(e->room->angle), 0.0f);

					DrawLoading(60);

					for (i = 0; i <= 1; i++) {
						e->room->NPC[i] = CreateNPC(NPCtypeGuard, EntityX(e->room->Objects[i + 5], 1), EntityY(e->room->Objects[i + 5], 1), EntityZ(e->room->Objects[i + 5], 1));
						e->room->NPC[i]->State = 0.0f;
						PointEntity(e->room->NPC[i]->Collider, e->room->Objects[3]);
					}

					for (i = 7; i <= 8; i++) {
						e->room->NPC[i] = CreateNPC(NPCtypeMTF, EntityX(e->room->Objects[i], 1) + 0.8f, EntityY(e->room->Objects[i], 1), EntityZ(e->room->Objects[i], 1) + 0.8f);
						e->room->NPC[i]->State = 5.0f;
						e->room->NPC[i]->PrevState = 1;
						PointEntity(e->room->NPC[i]->Collider, e->room->Objects[3]);
					}

					for (i = 5; i <= 6; i++) {
						e->room->NPC[i] = CreateNPC(NPCtypeMTF, EntityX(e->room->Objects[i + 2], 1), EntityY(e->room->Objects[i + 2], 1), EntityZ(e->room->Objects[i + 2], 1));
						e->room->NPC[i]->State = 5.0f;
						e->room->NPC[i]->PrevState = 1;
						PointEntity(e->room->NPC[i]->Collider, e->room->Objects[3]);
					}

					if (Contained106) {
						e->room->RoomDoors[2]->locked = 1;

						PositionEntity(e->room->NPC[5]->Collider, EntityX(e->room->Objects[15], 1) + float(i - 6) * 0.2f, EntityY(e->room->Objects[15], 1), EntityZ(e->room->Objects[15], 1) + float(i - 6) * 0.2f, 1);
						ResetEntity(e->room->NPC[5]->Collider);
					}

					xtemp = EntityX(e->room->Objects[9], 1);
					ztemp = EntityZ(e->room->Objects[9], 1);
					FreeEntity(e->room->Objects[9]);

					e->room->Objects[9] = LoadMesh_Strict("GFX\\map\\lightgunbase.b3d");
					ScaleEntity(e->room->Objects[9], RoomScale, RoomScale, RoomScale);
					EntityFX(e->room->Objects[9], 0);
					PositionEntity(e->room->Objects[9], xtemp, e->room->y + 992.0f * RoomScale, ztemp);
					e->room->Objects[10] = LoadMesh_Strict("GFX\\map\\lightgun.b3d");
					EntityFX(e->room->Objects[10], 0);
					ScaleEntity(e->room->Objects[10], RoomScale, RoomScale, RoomScale);
					PositionEntity(e->room->Objects[10], xtemp, e->room->y + (992.0f + 288.0f) * RoomScale, ztemp - 176.0f * RoomScale, 1);
					EntityParent(e->room->Objects[10], e->room->Objects[9]);
					RotateEntity(e->room->Objects[9], 0.0f, 48.0f, 0.0f);
					RotateEntity(e->room->Objects[10], 40.0f, 0.0f, 0.0f);

					for (temp = 0; temp <= 20; temp++) {
						for (i = 0; i <= 1; i++) {
							TranslateEntity(e->room->NPC[i]->Collider, 0.0f, -0.04f, 0.0f);
						}
						for (i = 5; i <= 8; i++) {
							TranslateEntity(e->room->NPC[i]->Collider, 0.0f, -0.04f, 0.0f);
						}
					}

					ResetEntity(Collider);
					e->EventState = 1.0f;

					RotateEntity(Collider, 0.0f, EntityYaw(Collider) + float(e->room->angle + 180), 0.0f);

					if (!Contained106) PlaySound_Strict(LoadTempSound("SFX\\Ending\\GateA\\106Escape.ogg"));

					DrawLoading(100);
				} else {
					ShouldPlay = 17;

					e->EventState += FPSfactor;
					HideEntity(Fog);
					CameraFogRange(Camera, 5.0f, 30.0f);

					angle = Max(Sin(EntityYaw(Collider) + 90.0f), 0.0f);
					// 240,220,200
					CameraFogColor(Camera, 200.0f + angle * 40.0f, 200.0f + angle * 20.0f, 200.0f);
					CameraClsColor(Camera, 200.0f + angle * 40.0f, 200.0f + angle * 20.0f, 200.0f);
					CameraRange(Camera, 0.05f, 30.0f);

					AmbientLight(140.0f, 140.0f, 140.0f);

					for (i = 2; i <= 4; i++) {
						if (e->room->NPC[i] != nullptr) {
							if (e->room->NPC[i]->State < 2.0f) {
								PositionEntity(e->room->NPC[i]->Collider, EntityX(e->room->Objects[3], 1) + Cos(e->EventState / 10.0f + float(120 * i)) * 6000.0f * RoomScale, e->room->y + 11.0f, EntityZ(e->room->Objects[3], 1) + Sin(e->EventState / 10.0f + float(120 * i)) * 6000.0f * RoomScale);
								RotateEntity(e->room->NPC[i]->Collider, 7.0f, e->EventState / 10.0f + float(120 * i), 20.0f);
							}
						}
					}

					UpdateSky();

					if (e->EventState >= 350.0f) {
						if (Contained106 == 0) {
							if (e->EventState - FPSfactor < 350.0f) {
								Curr106->State = -0.1f;
								// Curr106\Idle = True
								SetNPCFrame(Curr106, 110.0f);
								PositionEntity(Curr106->Collider, EntityX(e->room->Objects[3], 1), EntityY(Collider) - 50.0f, EntityZ(e->room->Objects[3], 1), 1);
								PositionEntity(Curr106->obj, EntityX(e->room->Objects[3], 1), EntityY(Collider) - 50.0f, EntityZ(e->room->Objects[3], 1), 1);
								de = CreateDecal(0, EntityX(e->room->Objects[3], 1), EntityY(e->room->Objects[3], 1) + 0.01f, EntityZ(e->room->Objects[3], 1), 90.0f, float(Rand(360)), 0.0f);
								de->Size = 0.05f;
								de->SizeChange = 0.001f;
								EntityAlpha(de->obj, 0.8f);
								UpdateDecals();
								PlaySound_Strict(HorrorSFX(5));
								PlaySound_Strict(DecaySFX(0));
							} else if (Curr106->State < 0.0f) {
								HideEntity(Curr106->obj2);
								Curr106->PathTimer = 7000.0f;

								if (bbEq(Curr106->State3, 0.0f)) {
									if (Curr106->PathStatus != 1) {
										PositionEntity(Curr106->Collider, EntityX(e->room->Objects[3], 1), EntityY(Curr106->Collider), EntityZ(e->room->Objects[3], 1), 1);
										if (Curr106->State <= -10.0f) {
											dist = EntityY(Curr106->Collider);
											PositionEntity(Curr106->Collider, EntityX(Curr106->Collider), EntityY(e->room->Objects[3], 1), EntityZ(Curr106->Collider), 1);
											// Curr106\PathStatus = FindPath(Curr106, EntityX(e\room\Objects[4],True),EntityY(e\room\Objects[4],True),EntityZ(e\room\Objects[4],True))
											Curr106->PathStatus = FindPath(Curr106, EntityX(e->room->NPC[5]->Collider, 1), EntityY(e->room->NPC[5]->Collider, 1), EntityZ(e->room->NPC[5]->Collider, 1));
											Curr106->PathTimer = 14000.0f;
											PositionEntity(Curr106->Collider, EntityX(Curr106->Collider), dist, EntityZ(Curr106->Collider), 1);
											ResetEntity(Curr106->Collider);
											Curr106->PathLocation = 1;
											// Curr106\Idle = False
											// Else
											// PositionEntity (Curr106\Collider, EntityX(e\room\Objects[3],True),EntityY(e\room\Objects[3],True),EntityZ(e\room\Objects[3],True),True)
											// Curr106\Idle = True
											// Animate2(Curr106\obj, AnimTime(Curr106\obj), 110, 259, 0.15, False)
											// If AnimTime(Curr106\obj)=>259 Then Curr106\Idle = False
										}
									} else {
										Curr106->PathTimer = 14000.0f;
										for (i = 2; i <= 4; i++) { // helicopters start attacking 106
											e->room->NPC[i]->State = 3.0f;
											e->room->NPC[i]->EnemyX = EntityX(Curr106->obj, 1);
											e->room->NPC[i]->EnemyY = EntityY(Curr106->obj, 1) + 5.0f;
											e->room->NPC[i]->EnemyZ = EntityZ(Curr106->obj, 1);
										}

										for (i = 5; i <= 8; i++) {
											e->room->NPC[i]->State = 5.0f;
											e->room->NPC[i]->EnemyX = EntityX(Curr106->obj, 1);
											e->room->NPC[i]->EnemyY = EntityY(Curr106->obj, 1) + 0.4f;
											e->room->NPC[i]->EnemyZ = EntityZ(Curr106->obj, 1);
										}

										pvt = CreatePivot();
										PositionEntity(pvt, EntityX(e->room->Objects[10], 1), EntityY(e->room->Objects[10], 1), EntityZ(e->room->Objects[10], 1));
										PointEntity(pvt, Curr106->Collider);
										RotateEntity(e->room->Objects[9], 0.0f, CurveAngle(EntityYaw(pvt), EntityYaw(e->room->Objects[9], 1), 150.0f), 0.0f, 1);
										RotateEntity(e->room->Objects[10], CurveAngle(EntityPitch(pvt), EntityPitch(e->room->Objects[10], 1), 200.0f), EntityYaw(e->room->Objects[9], 1), 0.0f, 1);

										FreeEntity(pvt);

										if (FPSfactor > 0.0f) { // decals under 106
											if (std::fmod(e->EventState - FPSfactor, 100.0f) <= 50.0f && std::fmod(e->EventState, 100.0f) > 50.0f) {
												de = CreateDecal(0, EntityX(Curr106->Collider, 1), EntityY(e->room->Objects[3], 1) + 0.01f, EntityZ(Curr106->Collider, 1), 90.0f, float(Rand(360)), 0.0f);
												de->Size = 0.2f;
												de->SizeChange = 0.004f;
												de->Timer = 90000.0f;
												EntityAlpha(de->obj, 0.8f);
												UpdateDecals();
											}
										}
									}
								}

								dist = Distance(EntityX(Curr106->Collider), EntityZ(Curr106->Collider), EntityX(e->room->Objects[4], 1), EntityZ(e->room->Objects[4], 1));

								Curr106->CurrSpeed = CurveValue(0.0f, Curr106->CurrSpeed, Max(5.0f * dist, 2.0f));
								if (dist < 15.0f) {
									if (e->SoundCHN2 == 0) {
										e->SoundCHN2 = PlaySound_Strict(LoadTempSound("SFX\\Ending\\GateA\\Franklin.ogg"));
									}

									if (dist < 0.4f) {
										Curr106->PathStatus = 0;
										Curr106->PathTimer = 14000.0f;
										if (bbEq(Curr106->State3, 0.0f)) {
											SetNPCFrame(Curr106, 259.0f);
											if (e->Sound != 0) {
												FreeSound_Strict(e->Sound);
												e->Sound = 0;
											}
											LoadEventSound(e, "SFX\\Ending\\GateA\\106Retreat.ogg");
											e->SoundCHN = PlaySound2(e->Sound, Camera, Curr106->Collider, 35.0f);
										}

										if (FPSfactor > 0.0f) { // 106:n alle ilmestyy decaleita
											if (std::fmod(e->EventState - FPSfactor, 160.0f) <= 50.0f && std::fmod(e->EventState, 160.0f) > 50.0f) {
												de = CreateDecal(0, EntityX(Curr106->Collider, 1), EntityY(e->room->Objects[3], 1) + 0.01f, EntityZ(Curr106->Collider, 1), 90.0f, float(Rand(360)), 0.0f);
												de->Size = 0.05f;
												de->SizeChange = 0.004f;
												de->Timer = 90000.0f;
												EntityAlpha(de->obj, 0.8f);
												UpdateDecals();
											}
										}

										AnimateNPC(Curr106, 259.0f, 110.0f, -0.1f, 0);

										Curr106->State3 += FPSfactor;
										PositionEntity(Curr106->Collider, EntityX(Curr106->Collider, 1), CurveValue(EntityY(e->room->Objects[3], 1) - Curr106->State3 / 4500.0f, EntityY(Curr106->Collider, 1), 100.0f), EntityZ(Curr106->Collider, 1));
										if (Curr106->State3 > 700.0f) {
											Curr106->State = 100000.0f;
											e->EventState2 = 0.0f;
											for (i = 5; i <= 8; i++) {
												e->room->NPC[i]->State = 1.0f;
											}
											for (i = 2; i <= 4; i++) { // helicopters attack the player
												e->room->NPC[i]->State = 2.0f;
											}
											HideEntity(Curr106->obj);
										}
									} else {
										if (dist < 8.5f) {
											if (bbEq(e->EventState2, 0.0f)) { // ChannelPlaying(e\SoundCHN2) = 0 Then
												e->SoundCHN2 = PlaySound_Strict(LoadTempSound("SFX\\Ending\\GateA\\HIDTurret.ogg"));
												e->EventState2 = 1.0f;
											} else if (e->EventState2 > 0.0f) {
												e->EventState2 += FPSfactor;
												if (e->EventState2 >= 7.5f * 70.0f) {
													if (e->EventState2 - FPSfactor < 7.5f * 70.0f) {
														p = CreateParticle(EntityX(Curr106->obj, 1), EntityY(Curr106->obj, 1) + 0.4f, EntityZ(Curr106->obj, 1), 4, 7.0f, 0.0f, 469);
														p->speed = 0.0f;
														p->A = 1.0f;
														EntityParent(p->pvt, Curr106->Collider, 1);

														p = CreateParticle(EntityX(e->room->Objects[10], 1), EntityY(e->room->Objects[10], 1), EntityZ(e->room->Objects[10], 1), 4, 2.0f, 0.0f, 469);
														RotateEntity(p->pvt, EntityPitch(e->room->Objects[10], 1), EntityYaw(e->room->Objects[10], 1), 0.0f, 1);
														MoveEntity(p->pvt, 0.0f, 92.0f * RoomScale, 512.0f * RoomScale);
														p->speed = 0.0f;
														p->A = 1.0f;
														EntityParent(p->pvt, e->room->Objects[10], 1);
													} else if (e->EventState2 < 14.3f * 70.0f) {
														CameraShake = 0.5f;
														LightFlash = 0.3f + float(EntityInView(e->room->Objects[10], Camera)) * 0.5f;
													}
												}
											}

											if (ParticleAmount > 0) {
												for (i = 0; i <= Rand(2, 2 + 6 * (ParticleAmount - 1)) - bbInt(dist); i++) {
													p = CreateParticle(EntityX(Curr106->obj, 1), EntityY(Curr106->obj, 1) + Rnd(0.4f, 0.9f), EntityZ(Curr106->obj), 0, 0.006f, -0.002f, 40);
													p->speed = 0.005f;
													p->A = 0.8f;
													p->Achange = -0.01f;
													float tmp6 = Rnd(360.0f);
													RotateEntity(p->pvt, -Rnd(70.0f, 110.0f), tmp6, 0.0f);
												}
											}
										}
									}
								}
							}

							if (bbEq(e->EventState3, 0.0f)) {
								if (bbAbs(EntityY(Collider) - EntityY(e->room->Objects[11], 1)) < 1.0f) {
									if (Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->Objects[11], 1), EntityZ(e->room->Objects[11], 1)) < 12.0f) {
										Curr106->State = 100000.0f;
										HideEntity(Curr106->obj);

										// MTF spawns at the tunnel entrance
										for (i = 5; i <= 8; i++) {
											e->room->NPC[i]->State = 3.0f;
											PositionEntity(e->room->NPC[i]->Collider, EntityX(e->room->Objects[15], 1) + float(i - 6) * 0.3f, EntityY(e->room->Objects[15], 1), EntityZ(e->room->Objects[15], 1) + float(i - 6) * 0.3f, 1);
											ResetEntity(e->room->NPC[i]->Collider);

											e->room->NPC[i]->PathStatus = FindPath(e->room->NPC[i], EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
											e->room->NPC[i]->PathTimer = 140.0f;
											e->room->NPC[i]->LastSeen = 70 * 100;
										}
										e->room->NPC[5]->Sound = LoadSound_Strict("SFX\\Character\\MTF\\ThereHeIs1.ogg");
										PlaySound2(e->room->NPC[5]->Sound, Camera, e->room->NPC[5]->Collider, 25.0f);

										e->room->RoomDoors[2]->open = 1;

										for (i = 2; i <= 4; i++) {
											RemoveNPC(e->room->NPC[i]);
											e->room->NPC[i] = nullptr;
										}

										e->EventState3 = 1.0f;
									}
								}
							} else if (bbEq(e->EventState3, 1.0f)) {
								for (i = 5; i <= 8; i++) {
									if (EntityDistance(e->room->NPC[i]->Collider, Collider) > 4.0f) {
										e->room->NPC[i]->State = 3.0f;
									} else {
										e->room->NPC[i]->State = 1.0f;
									}
								}

								if (bbAbs(EntityY(Collider) - EntityY(e->room->Objects[11], 1)) < 1.0f) {
									if (Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->Objects[11], 1), EntityZ(e->room->Objects[11], 1)) < 7.0f) {
										e->room->Objects[12] = LoadMesh_Strict("GFX\\npcs\\s2.b3d");
										EntityColor(e->room->Objects[12], 0.0f, 0.0f, 0.0f);
										ScaleMesh(e->room->Objects[12], 0.32f / 21.3f, 0.32f / 21.3f, 0.32f / 21.3f);
										PositionEntity(e->room->Objects[12], EntityX(e->room->Objects[11], 1), EntityY(e->room->Objects[11], 1), EntityZ(e->room->Objects[11], 1));

										e->room->Objects[17] = CopyEntity(e->room->Objects[12]);
										PositionEntity(e->room->Objects[17], EntityX(e->room->obj, 1) - 3968.0f * RoomScale, EntityY(e->room->Objects[11], 1), EntityZ(e->room->obj, 1) - 1920.0f * RoomScale);

										obj = CopyEntity(e->room->Objects[12]);
										PositionEntity(obj, EntityX(e->room->obj, 1) - 4160.0f * RoomScale, EntityY(e->room->Objects[11], 1), EntityZ(e->room->obj, 1) - 1920.0f * RoomScale);
										EntityParent(obj, e->room->Objects[17]);

										obj = CopyEntity(e->room->Objects[12]);
										PositionEntity(obj, EntityX(e->room->obj, 1) - 4064.0f * RoomScale, EntityY(e->room->Objects[11], 1), EntityZ(e->room->obj, 1) - 2112.0f * RoomScale);
										EntityParent(obj, e->room->Objects[17]);

										e->SoundCHN = PlaySound2(LoadTempSound("SFX\\Ending\\GateA\\Bell1.ogg"), Camera, e->room->Objects[12]);

										p = CreateParticle(EntityX(e->room->Objects[11], 1), EntityY(Camera, 1), EntityZ(e->room->Objects[11], 1), 4, 8.0f, 0.0f, 50);
										p->speed = 0.15f;
										p->A = 0.5f;
										p = CreateParticle(EntityX(e->room->Objects[11], 1), EntityY(Camera, 1), EntityZ(e->room->Objects[11], 1), 4, 8.0f, 0.0f, 50);
										p->speed = 0.25f;
										p->A = 0.5f;
										PointEntity(p->pvt, Collider);

										CameraShake = 1.0f;
										LightFlash = 1.0f;

										e->EventState3 = 2.0f;
									}
								}
							} else {
								e->EventState3 += FPSfactor;
								PointEntity(e->room->Objects[12], Collider);
								RotateEntity(e->room->Objects[12], 0.0f, EntityYaw(e->room->Objects[12]), 0.0f);

								Stamina = -5.0f;

								BlurTimer = Sin(e->EventState3 * 0.7f) * 1000.0f;

								if (bbEq(KillTimer, 0.0f)) {
									CameraZoom(Camera, 1.0f + Sin(e->EventState3 * 0.8f) * 0.2f);

									dist = EntityDistance(Collider, e->room->Objects[11]);
									if (dist < 6.5f) {
										PositionEntity(Collider, CurveValue(EntityX(e->room->Objects[11], 1), EntityX(Collider), dist * 80.0f), EntityY(Collider), CurveValue(EntityZ(e->room->Objects[0], 1), EntityZ(Collider), dist * 80.0f));
									}
								}

								// tunneli menee umpeen
								if (e->EventState3 > 50.0f && e->EventState3 < 230.0f) {
									CameraShake = Sin(e->EventState3 - 50.0f) * 3.0f;
									TurnEntity(e->room->Objects[13], 0.0f, Sin(e->EventState3 - 50.0f) * -0.85f * FPSfactor, 0.0f, 1);
									TurnEntity(e->room->Objects[14], 0.0f, Sin(e->EventState3 - 50.0f) * 0.85f * FPSfactor, 0.0f, 1);

									for (i = 5; i <= 8; i++) {
										PositionEntity(e->room->NPC[i]->Collider, CurveValue(EntityX(e->room->RoomDoors[2]->frameobj, 1), EntityX(e->room->NPC[i]->Collider, 1), 50.0f), EntityY(e->room->NPC[i]->Collider, 1), CurveValue(EntityZ(e->room->RoomDoors[2]->frameobj, 1), EntityZ(e->room->NPC[i]->Collider, 1), 50.0f), 1);
										ResetEntity(e->room->NPC[i]->Collider);
									}
								}

								if (e->EventState3 >= 230.0f) {
									if (e->EventState3 - FPSfactor < 230.0f) {
										e->SoundCHN = PlaySound_Strict(LoadTempSound("SFX\\Ending\\GateA\\CI.ogg"));
									}

									if (ChannelPlaying(e->SoundCHN) == 0 && SelectedEnding == "") {
										PlaySound_Strict(LoadTempSound("SFX\\Ending\\GateA\\Bell2.ogg"));

										p = CreateParticle(EntityX(e->room->Objects[11], 1), EntityY(Camera, 1), EntityZ(e->room->Objects[11], 1), 4, 8.0f, 0.0f, 50);
										p->speed = 0.15f;
										p->A = 0.5f;
										p = CreateParticle(EntityX(e->room->Objects[11], 1), EntityY(Camera, 1), EntityZ(e->room->Objects[11], 1), 4, 8.0f, 0.0f, 50);
										p->speed = 0.25f;
										p->A = 0.5f;

										SelectedEnding = "A1";
										GodMode = 0;
										NoClip = 0;
										KillTimer = -0.1f;
										DeathMSG = "";
										Kill();
									}

									if (SelectedEnding != "") {
										CameraShake = CurveValue(2.0f, CameraShake, 10.0f);
										LightFlash = CurveValue(2.0f, LightFlash, 8.0f); // Min(Abs(KillTimer)/100.0,1.0)
									}
								}
							}

						} else { // contained106 = true

							if (bbEq(e->EventState2, 0.0f)) {
								// PositionEntity (e\room\NPC[5]\Collider, EntityX(e\room\obj,True)-3408*RoomScale, EntityY(e\room\obj,True)-796*RoomScale, EntityZ(e\room\obj,True)+4976, True)
								// ResetEntity e\room\NPC[5]\Collider
								e->EventState2 = 1.0f;

								for (i = 5; i <= 8; i++) {
									e->room->NPC[i]->State = 3.0f;

									e->room->NPC[i]->PathStatus = FindPath(e->room->NPC[i], EntityX(e->room->obj) - 1.0f + 2.0f * float(i % 2), EntityY(Collider) + 0.2f, EntityZ(e->room->obj) - 2.0f * float(i % 2));
									e->room->NPC[i]->PathTimer = float(70 * Rand(15, 20));
									e->room->NPC[i]->LastSeen = 70 * 300;
								}
							} else {
								for (i = 5; i <= 8; i++) {
									if (bbEq(e->room->NPC[i]->State, 5.0f)) {
										e->room->NPC[i]->EnemyX = EntityX(Collider);
										e->room->NPC[i]->EnemyY = EntityY(Collider);
										e->room->NPC[i]->EnemyZ = EntityZ(Collider);
									} else {
										if (EntityDistance(e->room->NPC[i]->Collider, Collider) < 6.0f) {
											e->room->NPC[i]->State = 5.0f;
											e->room->NPC[i]->CurrSpeed = 0.0f;
										}
									}
								}

								if (e->EventState2 <= 1.0f) {
									for (i = 5; i <= 8; i++) {
										if (bbEq(e->room->NPC[i]->State, 5.0f)) {
											for (temp = 5; temp <= 8; temp++) {
												e->room->NPC[temp]->State = 5.0f;
												e->room->NPC[temp]->EnemyX = EntityX(Collider);
												e->room->NPC[temp]->EnemyY = EntityY(Collider);
												e->room->NPC[temp]->EnemyZ = EntityZ(Collider);
												e->room->NPC[temp]->PathTimer = float(70 * Rand(7, 10));
												e->room->NPC[temp]->Reload = 2000.0f;
												UnableToMove = 1;
											}

											if (bbEq(e->EventState2, 1.0f)) {
												e->SoundCHN = PlaySound_Strict(LoadTempSound("SFX\\Ending\\GateA\\STOPRIGHTTHERE.ogg"));
												e->EventState2 = 2.0f;
											}
										} else {
											e->room->NPC[i]->LastSeen = 70 * 300;
											e->room->NPC[i]->Reload = 2000.0f;
											e->room->NPC[i]->State3 = 10150.0f;
										}
									}
								} else {
									ShouldPlay = 0;
									CurrSpeed = 0.0f;
									if (ChannelPlaying(e->SoundCHN) == 0) {
										PlaySound_Strict(IntroSFX(9));
										SelectedEnding = "A2";
										GodMode = 0;
										NoClip = 0;
										KillTimer = -0.1f;
										DeathMSG = "";
										Kill();
										BlinkTimer = -10.0f;
										RemoveEvent(e);
										break;
									}
								}
							}
						}
					}
				}
			} else {
				HideEntity(e->room->obj);
			}
			// [End Block]
		}
	}

	if (ExplosionTimer > 0.0f) {
		ExplosionTimer += FPSfactor;

		if (ExplosionTimer < 140.0f) {
			if (ExplosionTimer - FPSfactor < 5.0f) {
				ExplosionSFX = LoadSound_Strict("SFX\\Ending\\GateB\\Nuke1.ogg");
				PlaySound_Strict(ExplosionSFX);
				CameraShake = 10.0f;
				ExplosionTimer = 5.0f;
			}

			CameraShake = CurveValue(ExplosionTimer / 60.0f, CameraShake, 50.0f);
		} else {
			CameraShake = Min(ExplosionTimer / 20.0f, 20.0f);
			if (ExplosionTimer - FPSfactor < 140.0f) {
				BlinkTimer = 1.0f;
				ExplosionSFX = LoadSound_Strict("SFX\\Ending\\GateB\\Nuke2.ogg");
				PlaySound_Strict(ExplosionSFX);
				for (i = 0; i <= 10 + 10 * (ParticleAmount + 1); i++) {
					float tmp7 = Rnd(-0.5f, 0.5f);
					float tmp8 = Rnd(0.2f, 0.6f);
					float tmp9 = Rnd(0.2f, 1.5f);
					p = CreateParticle(EntityX(Collider) + Rnd(-0.5f, 0.5f), EntityY(Collider) - tmp9, EntityZ(Collider) + tmp7, 0, tmp8, 0.0f, 350);
					RotateEntity(p->pvt, -90.0f, 0.0f, 0.0f, 1);
					p->speed = Rnd(0.05f, 0.07f);
				}
			}
			LightFlash = Min((ExplosionTimer - 140.0f) / 10.0f, 5.0f);

			if (ExplosionTimer > 160.0f) KillTimer = Min(KillTimer, -0.1f);
			if (ExplosionTimer > 500.0f) ExplosionTimer = 0.0f;

			// a dirty workaround to prevent the collider from falling down into the facility once the nuke goes off,
			// causing the UpdateEvent function to be called again and crashing the game
			PositionEntity(Collider, EntityX(Collider), 200.0f, EntityZ(Collider));
		}
	}
}

// ~IDEal Editor Parameters:
// ~F#1#14#29#13B#343#535#545#5B1#630#68D#6B4#6C2#6CC#6D9#8CA#8EB#93F#976#983#9BD
// ~F#9CE#9EE#9F7#A01#A10#B0B#B2D#DE2#E29#E3F#E4B#E68#EB9#ED2#FA1#10A3#1123#113C#115B#11C6
// ~F#11D3#11EC#1284#1439#152D#1581#1633#16D4#1796#17A9#187A#18A7#18C4#18EB#191B#1941#1969#19BB#19F8#1A29
// ~F#1A3C#1AFD#1B6A#1B7D#1B8B#1BCF#1BF0#1CDE#1D53#1E50#1ED1#1F1F#1F24#1F73#1F79#213E
// ~B#10D3#1DD1
// ~C#Blitz3D
