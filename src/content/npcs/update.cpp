#include "game.h"
#include "content/register_base.h"

// The update hooks of the NPC kinds (docs/ARCHITECTURE.md 7.4): the cases of the switch in UpdateNPCs
// (npc/npc_system.cpp), moved here by extract.py with the jobs in tools/refactor/jobs. Each hook is the body of its
// case, token for token; NpcScratch (content/npcs/npcs.h) holds the locals of UpdateNPCs that the cases share.

static void updateScp173(core::Ref<Npc> &n, Game &g, NpcScratch &s) {
	int &temp = s.temp;
	int &pvt = s.pvt;
	float &SoundVol = s.SoundVol;
	bbRef<WayPoint> &w = s.w;
	bbRef<Door> &d = s.d;
	int &i = s.i;
	float &dist = s.dist;
	float &x = s.x;
	float &z = s.z;

	if (bbNe(Curr173->Idle, 3.0f)) {
		dist = EntityDistance(n->Collider, Collider);

		n->State3 = 1.0f;

		if (n->Idle < 2.0f) {
			if (n->IdleTimer > 0.1f) {
				n->Idle = 1.0f;
				n->IdleTimer = Max(n->IdleTimer - FPSfactor, 0.1f);
			} else if (bbEq(n->IdleTimer, 0.1f)) {
				n->Idle = 0.0f;
				n->IdleTimer = 0.0f;
			}

			PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.32f, EntityZ(n->Collider));
			RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider) - 180.0f, 0.0f);

			if (bbEq(n->Idle, 0.0f)) {
				temp = 0;
				int move = 1;
				if (dist < 15.0f) {
					if (dist < 10.0f) {
						if (EntityVisible(n->Collider, Collider)) {
							temp = 1;
							n->EnemyX = EntityX(Collider, 1);
							n->EnemyY = EntityY(Collider, 1);
							n->EnemyZ = EntityZ(Collider, 1);
						}
					}

					SoundVol = Max(Min(Distance(EntityX(n->Collider), EntityZ(n->Collider), n->PrevX, n->PrevZ) * 2.5f, 1.0f), 0.0f);
					n->SoundChn = LoopSound2(StoneDragSFX, n->SoundChn, Camera, n->Collider, 10.0f, n->State);

					n->PrevX = EntityX(n->Collider);
					n->PrevZ = EntityZ(n->Collider);

					if ((BlinkTimer < -16.0f || BlinkTimer > -6.0f) && IsNVGBlinking == 0) {
						if (EntityInView(n->obj, Camera)) move = 0;
					}
				}

				if (NoTarget) move = 1;

				// player is looking at it -> doesn't move
				if (move == 0) {
					BlurVolume = Max(Max(Min((4.0f - dist) / 6.0f, 0.9f), 0.1f), BlurVolume);
					CurrCameraZoom = Max(CurrCameraZoom, (Sin(float(MilliSecs2()) / 20.0f) + 1.0f) * 15.0f * Max((3.5f - dist) / 3.5f, 0.0f));

					if ((dist < 3.5f) & (MilliSecs2() - n->LastSeen > 60000) & temp) {
						PlaySound_Strict(HorrorSFX(Rand(3, 4)));

						n->LastSeen = MilliSecs2();
					}

					if ((dist < 1.5f) & (Rand(700) == 1)) PlaySound2(Scp173SFX(Rand(0, 2)), Camera, n->obj);

					if (int(dist < 1.5f && n->LastDist > 2.0f) & temp) {
						CurrCameraZoom = 40.0f;
						HeartBeatRate = Max(HeartBeatRate, 140.0f);
						HeartBeatVolume = 0.5f;

						switch (Rand(5)) {
							case 1: {
								PlaySound_Strict(HorrorSFX(1));
								break;
							}
							case 2: {
								PlaySound_Strict(HorrorSFX(2));
								break;
							}
							case 3: {
								PlaySound_Strict(HorrorSFX(9));
								break;
							}
							case 4: {
								PlaySound_Strict(HorrorSFX(10));
								break;
							}
							case 5: {
								PlaySound_Strict(HorrorSFX(14));
								break;
							}
						}
					}

					n->LastDist = dist;

					n->State = Max(0.0f, n->State - FPSfactor / 20.0f);
				} else {
					// more than 6 room lengths away from the player -> teleport to a room closer to the player
					if (dist > 50.0f) {
						if (Rand(70) == 1) {
							if (PlayerRoom->roomTemplate->Name != "exit1" && PlayerRoom->roomTemplate->Name != "gatea" && PlayerRoom->roomTemplate->Name != "pocketdimension") {
								for (w = bbFirst<WayPoint>(); w != nullptr; w = bbAfter(w)) {
									if ((w->door == nullptr) & (Rand(5) == 1)) {
										x = bbAbs(EntityX(Collider) - EntityX(w->obj, 1));
										if (x < 25.0f && x > 15.0f) {
											z = bbAbs(EntityZ(Collider) - EntityZ(w->obj, 1));
											if (z < 25.0f && z > 15.0f) {
												DebugLog("MOVING 173 TO " + w->room->roomTemplate->Name);
												PositionEntity(n->Collider, EntityX(w->obj, 1), EntityY(w->obj, 1) + 0.25f, EntityZ(w->obj, 1));
												ResetEntity(n->Collider);
												break;
											}
										}
									}
								}
							}
						}
					} else if (dist > HideDistance * 0.8f) { // 3-6 rooms away from the player -> move randomly from waypoint to another
						if (Rand(70) == 1) TeleportCloser(n);
					} else { // less than 3 rooms away -> actively move towards the player
						n->State = CurveValue(SoundVol, n->State, 3.0f);

						// try to open doors
						if (Rand(20) == 1) {
							for (d = bbFirst<Door>(); d != nullptr; d = bbAfter(d)) {
								if (!d->locked && d->open == 0 && d->Code == "" && d->KeyCard == 0) {
									for (i = 0; i <= 1; i++) {
										if (d->buttons[i] != 0) {
											if (bbAbs(EntityX(n->Collider) - EntityX(d->buttons[i])) < 0.5f) {
												if (bbAbs(EntityZ(n->Collider) - EntityZ(d->buttons[i])) < 0.5f) {
													if (d->openstate >= 180.0f || d->openstate <= 0.0f) {
														pvt = CreatePivot();
														PositionEntity(pvt, EntityX(n->Collider), EntityY(n->Collider) + 0.5f, EntityZ(n->Collider));
														PointEntity(pvt, d->buttons[i]);
														MoveEntity(pvt, 0.0f, 0.0f, n->Speed * 0.6f);

														if (EntityPick(pvt, 0.5f) == d->buttons[i]) {
															PlaySound_Strict(LoadTempSound("SFX\\Door\\DoorOpen173.ogg"));
															UseDoor(d, 0);
														}

														FreeEntity(pvt);
													}
												}
											}
										}
									}
								}
							}
						}

						if (NoTarget) {
							temp = 0;
							n->EnemyX = 0.0f;
							n->EnemyY = 0.0f;
							n->EnemyZ = 0.0f;
						}

						// player is not looking and is visible from 173's position -> attack
						if (temp) {
							if (dist < 0.65f) {
								if (KillTimer >= 0.0f && !GodMode) {
									if (PlayerRoom->roomTemplate->Name == "lockroom" || PlayerRoom->roomTemplate->Name == "room2closets" || PlayerRoom->roomTemplate->Name == "coffin") {
										DeathMSG = "Subject D-9341. Cause of death: Fatal cervical fracture. The surveillance tapes confirm that the subject was killed by SCP-173.";
									} else if (PlayerRoom->roomTemplate->Name == "173") {
										DeathMSG = "Subject D-9341. Cause of death: Fatal cervical fracture. According to Security Chief Franklin who was present at SCP-173's containment ";
										DeathMSG += "chamber during the breach, the subject was killed by SCP-173 as soon as the disruptions in the electrical network started.";
									} else if (PlayerRoom->roomTemplate->Name == "room2doors") {
										DeathMSG = Chr(34) + "If I'm not mistaken, one of the main purposes of these rooms was to stop SCP-173 from moving further in the event of a containment breach. ";
										DeathMSG = DeathMSG + "So, who's brilliant idea was it to put A GODDAMN MAN-SIZED VENTILATION DUCT in there?" + Chr(34);
									} else {
										DeathMSG = "Subject D-9341. Cause of death: Fatal cervical fracture. Assumed to be attacked by SCP-173.";
									}

									if (!GodMode) n->Idle = 1.0f;
									PlaySound_Strict(NeckSnapSFX(Rand(0, 2)));
									if (Rand(2) == 1) {
										TurnEntity(Camera, 0.0f, float(Rand(80, 100)), 0.0f);
									} else {
										TurnEntity(Camera, 0.0f, float(Rand(-100, -80)), 0.0f);
									}
									Kill();
								}
							} else {
								PointEntity(n->Collider, Collider);
								RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider), EntityRoll(n->Collider));
								// MoveEntity(n\Collider, 0, 0, n\Speed * FPSfactor)
								TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider) + 90.0f) * n->Speed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider) + 90.0f) * n->Speed * FPSfactor);
							}

						} else { // player is not visible -> move to the location where he was last seen
							if (bbNe(n->EnemyX, 0.0f)) {
								if (Distance(EntityX(n->Collider), EntityZ(n->Collider), n->EnemyX, n->EnemyZ) > 0.5f) {
									AlignToVector(n->Collider, n->EnemyX - EntityX(n->Collider), 0.0f, n->EnemyZ - EntityZ(n->Collider), 3);
									MoveEntity(n->Collider, 0.0f, 0.0f, n->Speed * FPSfactor);
									if (Rand(500) == 1) {
										n->EnemyX = 0.0f;
										n->EnemyY = 0.0f;
										n->EnemyZ = 0.0f;
									}
								} else {
									n->EnemyX = 0.0f;
									n->EnemyY = 0.0f;
									n->EnemyZ = 0.0f;
								}
							} else {
								if (Rand(400) == 1) RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 10.0f);
								TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider) + 90.0f) * n->Speed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider) + 90.0f) * n->Speed * FPSfactor);
							}
						}

					} // less than 2 rooms away from the player
				}

			} // idle = false

			PositionEntity(n->Collider, EntityX(n->Collider), Min(EntityY(n->Collider), 0.35f), EntityZ(n->Collider));

		} else { // idle = 2

			if (n->Target != nullptr) {
				int tmp = 0;
				if (dist > HideDistance * 0.7f) {
					if (EntityVisible(n->obj, Collider) == 0) {
						tmp = 1;
					}
				}
				if (!tmp) {
					PointEntity(n->obj, n->Target->Collider);
					RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 10.0f), 0.0f, 1);
					dist = EntityDistance(n->Collider, n->Target->Collider);
					// MoveEntity n\Collider, 0, 0, 0.008*FPSfactor*Max(Min((dist*2-1.0)*0.5,1.0),-0.5)
					MoveEntity(n->Collider, 0.0f, 0.0f, 0.016f * FPSfactor * Max(Min((dist * 2.0f - 1.0f) * 0.5f, 1.0f), -0.5f));
					n->GravityMult = 1.0f;
				} else {
					PositionEntity(n->Collider, EntityX(n->Target->Collider), EntityY(n->Target->Collider) + 0.3f, EntityZ(n->Target->Collider));
					ResetEntity(n->Collider);
					n->DropSpeed = 0.0f;
					n->GravityMult = 0.0f;
					// PointEntity n\Collider, n\Target\Collider
					// RotateEntity n\Collider, 0, CurveAngle(EntityYaw(n\obj),EntityYaw(n\Collider),10.0), 0, True
					// dist = EntityDistance(n\Collider, n\Target\Collider)
					// MoveEntity n\Collider, 0, 0, dist-0.6
				}

				// For r.Rooms = Each Rooms
				//	If r\RoomTemplate\Name = "start" Then
				//		If Distance(EntityX(n\Collider),EntityZ(n\Collider),EntityX(r\obj,True)+1024*RoomScale,EntityZ(r\obj,True)+384*RoomScale)<1.6 Then
				//			n\Idle = 3
				//			n\Target = Null
				//		EndIf
				//		Exit
				//	EndIf
				// Next
			}

			PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) + 0.05f + Sin(float(MilliSecs2()) * 0.08f) * 0.02f, EntityZ(n->Collider));
			RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider) - 180.0f, 0.0f);

			ShowEntity(n->obj2);

			PositionEntity(n->obj2, EntityX(n->Collider), EntityY(n->Collider) - 0.05f + Sin(float(MilliSecs2()) * 0.08f) * 0.02f, EntityZ(n->Collider));
			RotateEntity(n->obj2, 0.0f, EntityYaw(n->Collider) - 180.0f, 0.0f);
		}
	}
}

static void updateScp106(core::Ref<Npc> &n, Game &g, NpcScratch &s) {
	int &pick = s.pick;
	bbRef<Event> &e = s.e;
	bbRef<Decal> &de = s.de;
	float &dist = s.dist;
	float &dist2 = s.dist2;
	float &prevFrame = s.prevFrame;
	// ------------------------------------------------------------------------------------------------------------------
	if (Contained106) {
		n->Idle = 1.0f;
		HideEntity(n->obj);
		HideEntity(n->obj2);
		PositionEntity(n->obj, 0.0f, 500.0f, 0.0f, 1);
	} else {
		dist = EntityDistance(n->Collider, Collider);

		int spawn106 = 1;
		// checking if 106 is allowed to spawn
		if (PlayerRoom->roomTemplate->Name == "dimension1499") spawn106 = 0;
		for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
			if (e->EventName == "room860") {
				if (bbEq(e->EventState, 1.0f)) {
					spawn106 = 0;
				}
				break;
			}
		}
		if ((PlayerRoom->roomTemplate->Name == "room049") & (EntityY(Collider) <= -2848.0f * RoomScale)) {
			spawn106 = 0;
		}
		// GateA event has been triggered - don't make 106 disapper!
		// The reason why this is a seperate For loop is because we need to make sure that room860 would not be able to overwrite the "spawn106%" variable
		for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
			if (e->EventName == "gatea") {
				if (bbNe(e->EventState, 0.0f)) {
					spawn106 = 1;
					if (PlayerRoom->roomTemplate->Name == "dimension1499") {
						n->Idle = 1.0f;
					} else {
						n->Idle = 0.0f;
					}
				}
				break;
			}
		}
		if (!spawn106 && n->State <= 0.0f) {
			n->State = float(Rand(22000, 27000));
			PositionEntity(n->Collider, 0.0f, 500.0f, 0.0f);
		}

		if (int(bbEq(n->Idle, 0.0f)) & spawn106) {
			if (n->State <= 0.0f) { // attacking
				if (EntityY(n->Collider) < EntityY(Collider) - 20.0f - 0.55f) {
					if (!PlayerRoom->roomTemplate->DisableDecals) {
						de = CreateDecal(0, EntityX(Collider), 0.01f, EntityZ(Collider), 90.0f, float(Rand(360)), 0.0f);
						de->Size = 0.05f;
						de->SizeChange = 0.001f;
						EntityAlpha(de->obj, 0.8f);
						UpdateDecals();
					}

					n->PrevY = EntityY(Collider);

					SetAnimTime(n->obj, 110.0f);

					if (PlayerRoom->roomTemplate->Name != "coffin") {
						PositionEntity(n->Collider, EntityX(Collider), EntityY(Collider) - 15.0f, EntityZ(Collider));
					}

					PlaySound_Strict(DecaySFX(0));
				}

				if (Rand(500) == 1) PlaySound2(OldManSFX(Rand(0, 2)), Camera, n->Collider);
				n->SoundChn = LoopSound2(OldManSFX(4), n->SoundChn, Camera, n->Collider, 8.0f, 0.8f);

				if (n->State > -10.0f) {
					ShouldPlay = 66;
					if (n->Frame < 259.0f) {
						PositionEntity(n->Collider, EntityX(n->Collider), n->PrevY - 0.15f, EntityZ(n->Collider));
						PointEntity(n->obj, Collider);
						RotateEntity(n->Collider, 0.0f, CurveValue(EntityYaw(n->obj), EntityYaw(n->Collider), 100.0f), 0.0f, 1);

						AnimateNPC(n, 110.0f, 259.0f, 0.15f, 0);
					} else {
						n->State = -10.0f;
					}
				} else {
					if (PlayerRoom->roomTemplate->Name != "gatea") ShouldPlay = 10;

					int Visible = 0;
					if (dist < 8.0f) {
						Visible = EntityVisible(n->Collider, Collider);
					}

					if (NoTarget) Visible = 0;

					if (Visible) {
						if (PlayerRoom->roomTemplate->Name != "gatea") n->PathTimer = 0.0f;
						if (EntityInView(n->Collider, Camera)) {
							GiveAchievement(Achv::Scp106);

							// Achievements(Achv106) = True

							BlurVolume = Max(Max(Min((4.0f - dist) / 6.0f, 0.9f), 0.1f), BlurVolume);
							CurrCameraZoom = Max(CurrCameraZoom, (Sin(float(MilliSecs2()) / 20.0f) + 1.0f) * 20.0f * Max((4.0f - dist) / 4.0f, 0.0f));

							if (MilliSecs2() - n->LastSeen > 60000) {
								CurrCameraZoom = 40.0f;
								PlaySound_Strict(HorrorSFX(6));
								n->LastSeen = MilliSecs2();
							}
						}
					} else {
						n->State -= FPSfactor;
					}

					if (dist > 0.8f) {
						if ((int(dist > 25.0f || PlayerRoom->roomTemplate->Name == "pocketdimension") | Visible | int(n->PathStatus != 1)) & int(PlayerRoom->roomTemplate->Name != "gatea")) {
							if (dist > 40.0f || PlayerRoom->roomTemplate->Name == "pocketdimension") {
								TranslateEntity(n->Collider, 0.0f, (EntityY(Collider) - 0.14f - EntityY(n->Collider)) / 50.0f, 0.0f);
							}

							n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 10.0f);

							PointEntity(n->obj, Collider);
							RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 10.0f), 0.0f);

							if (KillTimer >= 0.0f) {
								prevFrame = n->Frame;
								AnimateNPC(n, 284.0f, 333.0f, n->CurrSpeed * 43.0f);
								// Animate2(n\obj, AnimTime(n\obj), 284, 333, n\CurrSpeed*43)

								if (prevFrame <= 286.0f && n->Frame > 286.0f) {
									float tmp_ = Rnd(0.8f, 1.0f);
									PlaySound2(Step2SFX(Rand(0, 2)), Camera, n->Collider, 6.0f, tmp_);
								} else if (prevFrame <= 311.0f && n->Frame > 311.0f) {
									float tmp2 = Rnd(0.8f, 1.0f);
									PlaySound2(Step2SFX(Rand(0, 2)), Camera, n->Collider, 6.0f, tmp2);
								}
							} else {
								n->CurrSpeed = 0.0f;
							}

							n->PathTimer = Max(n->PathTimer - FPSfactor, 0.0f);
							if (n->PathTimer <= 0.0f) {
								n->PathStatus = FindPath(n, EntityX(Collider, 1), EntityY(Collider, 1), EntityZ(Collider, 1));
								n->PathTimer = 700.0f;
							}
						} else {
							if (n->PathTimer <= 0.0f) {
								n->PathStatus = FindPath(n, EntityX(Collider, 1), EntityY(Collider, 1), EntityZ(Collider, 1));
								n->PathTimer = 700.0f;
								n->CurrSpeed = 0.0f;
							} else {
								n->PathTimer = Max(n->PathTimer - FPSfactor, 0.0f);

								if (n->PathStatus == 2) {
									n->CurrSpeed = 0.0f;
								} else if (n->PathStatus == 1) {
									while (n->Path[n->PathLocation] == nullptr) {
										if (n->PathLocation > 19) {
											n->PathLocation = 0;
											n->PathStatus = 0;
											break;
										} else {
											n->PathLocation++;
										}
									}

									if (n->Path[n->PathLocation] != nullptr) {
										TranslateEntity(n->Collider, 0.0f, (EntityY(n->Path[n->PathLocation]->obj, 1) - 0.11f - EntityY(n->Collider)) / 50.0f, 0.0f);

										PointEntity(n->obj, n->Path[n->PathLocation]->obj);

										dist2 = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

										RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), Min(20.0f, dist2 * 10.0f)), 0.0f);
										n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 10.0f);

										prevFrame = AnimTime(n->obj);
										AnimateNPC(n, 284.0f, 333.0f, n->CurrSpeed * 43.0f);
										// Animate2(n\obj, AnimTime(n\obj), 284, 333, n\CurrSpeed*43)
										if (prevFrame <= 286.0f && n->Frame > 286.0f) {
											float tmp3 = Rnd(0.8f, 1.0f);
											PlaySound2(Step2SFX(Rand(0, 2)), Camera, n->Collider, 6.0f, tmp3);
										} else if (prevFrame <= 311.0f && n->Frame > 311.0f) {
											float tmp4 = Rnd(0.8f, 1.0f);
											PlaySound2(Step2SFX(Rand(0, 2)), Camera, n->Collider, 6.0f, tmp4);
										}

										if (dist2 < 0.2f) n->PathLocation++;
									}
								} else if (n->PathStatus == 0) {
									if (bbEq(n->State3, 0.0f)) AnimateNPC(n, 334.0f, 494.0f, 0.3f);
									// Animate2(n\obj, AnimTime(n\obj), 334, 494, 0.3)
									n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 10.0f);
								}
							}
						}

					} else if (PlayerRoom->roomTemplate->Name != "gatea" && !NoTarget) { // dist < 0.8

						if (dist > 0.5f) {
							n->CurrSpeed = CurveValue(n->Speed * 2.5f, n->CurrSpeed, 10.0f);
						} else {
							n->CurrSpeed = 0.0f;
						}
						AnimateNPC(n, 105.0f, 110.0f, 0.15f, 0);
						// Animate2(n\obj, AnimTime(n\obj), 105, 110, 0.15, False)
						// If Floor(AnimTime(n\obj)) = 43 Then SetAnimTime(n\obj, 43)

						if (KillTimer >= 0.0f && FallTimer >= 0.0f) {
							PointEntity(n->obj, Collider);
							RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 10.0f), 0.0f);

							if (bbEq(Ceil(n->Frame), 110.0f) && !GodMode) {
								PlaySound_Strict(DamageSFX(1));
								PlaySound_Strict(HorrorSFX(5));
								if (PlayerRoom->roomTemplate->Name == "pocketdimension") {
									DeathMSG = "Subject D-9341. Body partially decomposed by what is assumed to be SCP-106's " + Chr(34) + "corrosion" + Chr(34) + " effect. Body disposed of via incineration.";
									Kill();
								} else {
									PlaySound_Strict(OldManSFX(3));
									FallTimer = Min(-1.0f, FallTimer);
									PositionEntity(Head, EntityX(Camera, 1), EntityY(Camera, 1), EntityZ(Camera, 1), 1);
									ResetEntity(Head);
									RotateEntity(Head, 0.0f, EntityYaw(Camera) + float(Rand(-45, 45)), 0.0f);
								}
							}
						}
					}
				}

				MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

				if (n->State <= double(Rand(-3500, -3000))) {
					if (!EntityInView(n->obj, Camera) && dist > 5.0f) {
						n->State = float(Rand(22000, 27000));
						PositionEntity(n->Collider, 0.0f, 500.0f, 0.0f);
					}
				}

				if (FallTimer < -250.0f) {
					MoveToPocketDimension();
					n->State = 250.0f; // make 106 idle for a while
				}

				if (bbEq(n->Reload, 0.0f)) {
					if (dist > 10.0f && PlayerRoom->roomTemplate->Name != "pocketdimension" && PlayerRoom->roomTemplate->Name != "gatea" && n->State < -5.0f) { // timer idea by Juanjpro
						if (!EntityInView(n->obj, Camera)) {
							TurnEntity(Collider, 0.0f, 180.0f, 0.0f);
							pick = EntityPick(Collider, 5.0f);
							TurnEntity(Collider, 0.0f, 180.0f, 0.0f);
							if (pick != 0) {
								TeleportEntity(n->Collider, PickedX(), PickedY(), PickedZ(), n->CollRadius);
								PointEntity(n->Collider, Collider);
								RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider), 0.0f);
								MoveEntity(n->Collider, 0.0f, 0.0f, -2.0f);
								PlaySound2(OldManSFX(3), Camera, n->Collider);
								n->SoundChn2 = PlaySound2(OldManSFX(6 + Rand(0, 2)), Camera, n->Collider);
								n->PathTimer = 0.0f;
								n->Reload = 70.0f * 10.0f / float(SelectedDifficulty->otherFactors + 1);
								DebugLog("Teleported 106 (Distance: " + bbStr(EntityDistance(n->Collider, Collider)) + ")");
							}
						}
					}
				}
				n->Reload = Max(0.0f, n->Reload - FPSfactor);
				DebugLog("106 in... " + bbStr(n->Reload));

				UpdateSoundOrigin(n->SoundChn2, Camera, n->Collider);
			} else { // idling outside the map
				n->CurrSpeed = 0.0f;
				MoveEntity(n->Collider, 0.0f, (EntityY(Collider) - 30.0f - EntityY(n->Collider)) / 200.0f, 0.0f);
				n->DropSpeed = 0.0f;
				n->Frame = 110.0f;
				// SetAnimTime n\obj, 110.0

				if (!PlayerRoom->roomTemplate->DisableDecals) {
					if (PlayerRoom->roomTemplate->Name != "gatea") {
						if (SelectedDifficulty->aggressiveNPCs) {
							n->State -= FPSfactor * 2.0f;
						} else {
							n->State -= FPSfactor;
						}
					}
				}
			}

			ResetEntity(n->Collider);
			n->DropSpeed = 0.0f;
			PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.15f, EntityZ(n->Collider));

			RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider), 0.0f);

			PositionEntity(n->obj2, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));
			RotateEntity(n->obj2, 0.0f, EntityYaw(n->Collider) - 180.0f, 0.0f);
			MoveEntity(n->obj2, 0.0f, 8.6f * 0.11f, -1.5f * 0.11f);

			if (PlayerRoom->roomTemplate->Name == "pocketdimension" || PlayerRoom->roomTemplate->Name == "gatea") {
				HideEntity(n->obj2);
			} else {
				if (dist < CameraFogFar * LightVolume * 0.6f) {
					HideEntity(n->obj2);
				} else {
					ShowEntity(n->obj2);
					EntityAlpha(n->obj2, Min(dist - CameraFogFar * LightVolume * 0.6f, 1.0f));
				}
			}
		} else {
			HideEntity(n->obj2);
		}
	}
}

static void updateScp096(core::Ref<Npc> &n, Game &g, NpcScratch &s) {
	int &pvt = s.pvt;
	bbRef<Decal> &de = s.de;
	int &i = s.i;
	float &dist = s.dist;
	float &dist2 = s.dist2;
	float &angle = s.angle;
	dist = EntityDistance(Collider, n->Collider);

	if (bbEq(n->State, 0.0f)) {
		if (dist < 8.0f) {
			GiveAchievement(Achv::Scp096);
			// If n\Sound = 0 Then
			//	n\Sound = LoadSound_Strict("SFX\Music\096.ogg")
			// Else
			//	n\SoundChn = LoopSound2(n\Sound, n\SoundChn, Camera, n\Collider, 8.0, 1.0)
			// EndIf
			if (n->SoundChn == 0) {
				n->SoundChn = StreamSound_Strict("SFX\\Music\\096.ogg", 0.0f);
				n->SoundChn_IsStream = 1;
			} else {
				UpdateStreamSoundOrigin(n->SoundChn, Camera, n->Collider, 8.0f, 1.0f);
			}

			if (bbEq(n->State3, -1.0f)) {
				AnimateNPC(n, 936.0f, 1263.0f, 0.1f, 0);
				if (n->Frame >= 1262.9f) {
					n->State = 5.0f;
					n->State3 = 0.0f;
					n->Frame = 312.0f;
				}
			} else {
				AnimateNPC(n, 936.0f, 1263.0f, 0.1f);
				if (n->State3 < 420.0f) {
					n->State3 += FPSfactor;
				} else {
					if (Rand(1, 5) == 1) {
						n->State3 = -1.0f;
					} else {
						n->State3 = float(70 * Rand(0, 3));
					}
				}
			}
			// AnimateNPC(n, 1085,1412, 0.1) ;sitting

			angle = WrapAngle(DeltaYaw(n->Collider, Collider)); // -EntityYaw(n\Collider,True))

			if (!NoTarget) {
				if (angle < 90.0f || angle > 270.0f) {
					CameraProject(Camera, EntityX(n->Collider), EntityY(n->Collider) + 0.25f, EntityZ(n->Collider));

					if ((ProjectedX() > 0.0f) & (ProjectedX() < double(GraphicWidth))) {
						if ((ProjectedY() > 0.0f) & (ProjectedY() < double(GraphicHeight))) {
							if (EntityVisible(Collider, n->Collider)) {
								if (BlinkTimer < -16.0f || BlinkTimer > -6.0f) {
									PlaySound_Strict(LoadTempSound("SFX\\SCP\\096\\Triggered.ogg"));

									CurrCameraZoom = 10.0f;

									n->Frame = 194.0f;
									// n\Frame = 307
									StopStream_Strict(n->SoundChn);
									n->SoundChn = 0;
									n->Sound = 0;
									n->State = 1.0f;
									n->State3 = 0.0f;
								}
							}
						}
					}
				}
			}
		}
	} else if (bbEq(n->State, 4.0f)) {
		CurrCameraZoom = CurveValue(Max(CurrCameraZoom, (Sin(float(MilliSecs2()) / 20.0f) + 1.0f) * 10.0f), CurrCameraZoom, 8.0f);

		if (n->Target == nullptr) {
			// If n\Sound = 0 Then
			//	n\Sound = LoadSound_Strict("SFX\SCP\096\Scream.ogg")
			// Else
			//	n\SoundChn = LoopSound2(n\Sound, n\SoundChn, Camera, n\Collider, 7.5, 1.0)
			// EndIf
			if (n->SoundChn == 0) {
				n->SoundChn = StreamSound_Strict("SFX\\SCP\\096\\Scream.ogg", 0.0f);
				n->SoundChn_IsStream = 1;
			} else {
				UpdateStreamSoundOrigin(n->SoundChn, Camera, n->Collider, 7.5f, 1.0f);
			}

			// If n\Sound2 = 0 Then
			//	n\Sound2 = LoadSound_Strict("SFX\Music\096Chase.ogg")
			// Else
			//	If n\SoundChn2 = 0 Then
			//		n\SoundChn2 = PlaySound_Strict (n\Sound2)
			//	Else
			//		If (Not ChannelPlaying(n\SoundChn2)) Then n\SoundChn2 = PlaySound_Strict(n\Sound2)
			//		ChannelVolume(n\SoundChn2, Min(Max(8.0-dist,0.6),1.0)*SFXVolume#)
			//	EndIf
			// EndIf
			if (n->SoundChn2 == 0) {
				n->SoundChn2 = StreamSound_Strict("SFX\\Music\\096Chase.ogg", 0.0f);
				n->SoundChn2_IsStream = 2;
			} else {
				SetStreamVolume_Strict(n->SoundChn2, Min(Max(8.0f - dist, 0.6f), 1.0f) * SFXVolume);
			}
		}

		if (NoTarget & int(n->Target == nullptr)) n->State = 5.0f;

		if (KillTimer >= 0.0f) {
			if (double(MilliSecs2()) > n->State3) {
				n->LastSeen = 0;
				if (n->Target == nullptr) {
					if (EntityVisible(Collider, n->Collider)) n->LastSeen = 1;
				} else {
					if (EntityVisible(n->Target->Collider, n->Collider)) n->LastSeen = 1;
				}
				n->State3 = float(MilliSecs2() + 3000);
			}

			if (n->LastSeen == 1) {
				n->PathTimer = Max(210.0f, n->PathTimer);
				n->PathStatus = 0;

				if (n->Target != nullptr) dist = EntityDistance(n->Target->Collider, n->Collider);

				if (dist < 2.8f || n->Frame < 150.0f) {
					if (n->Frame > 193.0f) n->Frame = 2.0f; // go to the start of the jump animation

					AnimateNPC(n, 2.0f, 193.0f, 0.7f);

					if (dist > 1.0f) {
						n->CurrSpeed = CurveValue(n->Speed * 2.0f, n->CurrSpeed, 15.0f);
					} else {
						n->CurrSpeed = 0.0f;

						if (n->Target == nullptr) {
							if (!GodMode) {
								PlaySound_Strict(DamageSFX(4));

								pvt = CreatePivot();
								CameraShake = 30.0f;
								BlurTimer = 2000.0f;
								DeathMSG = "A large amount of blood found in [DATA REDACTED]. DNA indentified as Subject D-9341. Most likely [DATA REDACTED] by SCP-096.";
								Kill();
								KillAnim = 1;
								for (i = 0; i <= 6; i++) {
									float tmp5 = Rnd(-0.1f, 0.1f);
									PositionEntity(pvt, EntityX(Collider) + tmp5, EntityY(Collider) - 0.05f, EntityZ(Collider) + Rnd(-0.1f, 0.1f));
									TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
									EntityPick(pvt, 0.3f);

									int tmp6 = Rand(360);
									de = CreateDecal(Rand(15, 16), PickedX(), PickedY() + 0.005f, PickedZ(), 90.0f, float(tmp6), 0.0f);
									de->Size = Rnd(0.2f, 0.6f);
									EntityAlpha(de->obj, 1.0f);
									ScaleSprite(de->obj, de->Size, de->Size);
								}
								FreeEntity(pvt);
							}
						}
					}

					if (n->Target == nullptr) {
						PointEntity(n->Collider, Collider);
					} else {
						PointEntity(n->Collider, n->Target->Collider);
					}

				} else {
					if (n->Target == nullptr) {
						PointEntity(n->obj, Collider);
					} else {
						PointEntity(n->obj, n->Target->Collider);
					}

					RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 5.0f), 0.0f);

					// 1000
					if (n->Frame > 847.0f) n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);

					if (n->Frame < 906.0f) { // 1058
						AnimateNPC(n, 737.0f, 906.0f, n->Speed * 8.0f, 0);
						// AnimateNPC(n, 892,1058, n\Speed*8, False)
					} else {
						AnimateNPC(n, 907.0f, 935.0f, n->CurrSpeed * 8.0f);
						// AnimateNPC(n, 1059,1084, n\CurrSpeed*8)
					}
				}

				RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider), 0.0f, 1);
				MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

			} else {
				if (n->PathStatus == 1) {
					if (n->Path[n->PathLocation] == nullptr) {
						if (n->PathLocation > 19) {
							n->PathLocation = 0;
							n->PathStatus = 0;
						} else {
							n->PathLocation++;
						}
					} else {
						PointEntity(n->obj, n->Path[n->PathLocation]->obj);

						RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 5.0f), 0.0f);

						// 1000
						if (n->Frame > 847.0f) n->CurrSpeed = CurveValue(n->Speed * 1.5f, n->CurrSpeed, 15.0f);
						MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

						if (n->Frame < 906.0f) { // 1058
							AnimateNPC(n, 737.0f, 906.0f, n->Speed * 8.0f, 0);
							// AnimateNPC(n, 892,1058, n\Speed*8, False)
						} else {
							AnimateNPC(n, 907.0f, 935.0f, n->CurrSpeed * 8.0f);
							// AnimateNPC(n, 1059,1084, n\CurrSpeed*8)
						}

						dist2 = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);
						if (dist2 < 0.8f) { // 0.4
							if (n->Path[n->PathLocation]->door != nullptr) {
								if (n->Path[n->PathLocation]->door->open == 0) {
									n->Path[n->PathLocation]->door->open = 1;
									n->Path[n->PathLocation]->door->fastopen = 1;
									PlaySound2(OpenDoorFastSFX, Camera, n->Path[n->PathLocation]->door->obj);
								}
							}
							if (dist2 < 0.7f) n->PathLocation++; // 0.2
						}
					}

				} else {
					// AnimateNPC(n, 892,972, 0.2)
					AnimateNPC(n, 737.0f, 822.0f, 0.2f);

					n->PathTimer = Max(0.0f, n->PathTimer - FPSfactor);
					if (n->PathTimer <= 0.0f) {
						if (n->Target != nullptr) {
							n->PathStatus = FindPath(n, EntityX(n->Target->Collider), EntityY(n->Target->Collider) + 0.2f, EntityZ(n->Target->Collider));
						} else {
							n->PathStatus = FindPath(n, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
						}
						n->PathTimer = 350.0f;
					}
				}
			}

			if ((dist > 32.0f) | (EntityY(n->Collider) < -50.0f)) {
				if (Rand(50) == 1) TeleportCloser(n);
			}
		} else { // play the eating animation if killtimer < 0
			AnimateNPC(n, Min(27.0f, AnimTime(n->obj)), 193.0f, 0.5f);

			// Animate2(n\obj, AnimTime(n\obj), Min(27,AnimTime(n\obj)), 193, 0.5)
		}

	} else if (bbEq(n->State, 1.0f) || bbEq(n->State, 2.0f) || bbEq(n->State, 3.0f)) {
		// If n\Sound = 0 Then
		//	n\Sound = LoadSound_Strict("SFX\Music\096Angered.ogg")
		// Else
		//	n\SoundChn = LoopSound2(n\Sound, n\SoundChn, Camera, n\Collider, 10.0, 1.0)
		// EndIf
		if (n->SoundChn == 0) {
			n->SoundChn = StreamSound_Strict("SFX\\Music\\096Angered.ogg", 0.0f);
			n->SoundChn_IsStream = 1;
		} else {
			UpdateStreamSoundOrigin(n->SoundChn, Camera, n->Collider, 10.0f, 1.0f);
		}

		if (bbEq(n->State, 1.0f)) { // get up
			if (n->Frame < 312.0f) {
				AnimateNPC(n, 193.0f, 311.0f, 0.3f, 0);
				if (n->Frame > 310.9f) {
					n->State = 2.0f;
					n->Frame = 737.0f;
				}
			} else if (n->Frame >= 312.0f && n->Frame <= 422.0f) {
				AnimateNPC(n, 312.0f, 422.0f, 0.3f, 0);
				if (n->Frame > 421.9f) n->Frame = 677.0f;
			} else {
				AnimateNPC(n, 677.0f, 736.0f, 0.3f, 0);
				if (n->Frame > 735.9f) {
					n->State = 2.0f;
					n->Frame = 737.0f;
				}
			}
			// If n\Frame>1085 Then
			//	AnimateNPC(n, 1085, 1412, 0.3,False)
			//	If n\Frame> 1411.9 Then n\Frame = 307
			// Else
			//	AnimateNPC(n, 307, 424, 0.3, False)
			//	If n\Frame > 423.9 Then n\State = 2 : n\Frame = 892
			// EndIf
		} else if (bbEq(n->State, 2.0f)) {
			AnimateNPC(n, 737.0f, 822.0f, 0.3f, 0);
			if (n->Frame >= 822.0f) {
				n->State = 3.0f;
				n->State2 = 0.0f;
			}
			// AnimateNPC(n, 833, 972, 0.3, False)
			// If n\Frame=>972 Then n\State = 3 : n\State2=0
		} else if (bbEq(n->State, 3.0f)) {
			n->State2 += FPSfactor;
			if (n->State2 > 1260.0f) {
				AnimateNPC(n, 823.0f, 847.0f, n->Speed * 8.0f, 0);
				// AnimateNPC(n, 973, 1001, 0.5, False)
				if (n->Frame > 846.9f) { // 1000.9
					n->State = 4.0f;
					StopStream_Strict(n->SoundChn);
					n->SoundChn = 0;
				}
			} else {
				AnimateNPC(n, 737.0f, 822.0f, 0.3f);
				// AnimateNPC(n, 892,978, 0.3)
			}
		}
	} else if (bbEq(n->State, 5.0f)) {
		if (dist < 16.0f) {
			if (dist < 4.0f) {
				GiveAchievement(Achv::Scp096);
			}

			// If n\Sound = 0 Then
			//	n\Sound = LoadSound_Strict("SFX\Music\096.ogg")
			// Else
			//	n\SoundChn = LoopSound2(n\Sound, n\SoundChn, Camera, n\Collider, 14.0, 1.0)
			// EndIf
			if (n->SoundChn == 0) {
				n->SoundChn = StreamSound_Strict("SFX\\Music\\096.ogg", 0.0f);
				n->SoundChn_IsStream = 1;
			} else {
				UpdateStreamSoundOrigin(n->SoundChn, Camera, n->Collider, 14.0f, 1.0f);
			}

			if (n->Frame >= 422.0f) {
				n->State2 += FPSfactor;
				if (n->State2 > 1000.0f) { // walking around
					if (n->State2 > 1600.0f) n->State2 = float(Rand(0, 500)); // : n\Frame = 1457 ;1652

					// 1652
					if (n->Frame < 1382.0f) { // idle to walk
						n->CurrSpeed = CurveValue(n->Speed * 0.1f, n->CurrSpeed, 5.0f);
						AnimateNPC(n, 1369.0f, 1382.0f, n->CurrSpeed * 45.0f, 0);
						// AnimateNPC(n, 1638,1652, n\CurrSpeed*45,False)
					} else {
						n->CurrSpeed = CurveValue(n->Speed * 0.1f, n->CurrSpeed, 5.0f);
						AnimateNPC(n, 1383.0f, 1456.0f, n->CurrSpeed * 45.0f);
						// AnimateNPC(n, 1653,1724, n\CurrSpeed*45) ;walk
					}

					if (double(MilliSecs2()) > n->State3) {
						n->LastSeen = 0;
						if (EntityVisible(Collider, n->Collider)) {
							n->LastSeen = 1;
						} else {
							HideEntity(n->Collider);
							EntityPick(n->Collider, 1.5f);
							if (PickedEntity() != 0) {
								n->Angle = EntityYaw(n->Collider) + Rnd(80.0f, 110.0f);
							}
							ShowEntity(n->Collider);
						}
						n->State3 = float(MilliSecs2() + 3000);
					}

					if (n->LastSeen) {
						PointEntity(n->obj, Collider);
						RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 130.0f), 0.0f);
						if (dist < 1.5f) n->State2 = 0.0f;
					} else {
						RotateEntity(n->Collider, 0.0f, CurveAngle(n->Angle, EntityYaw(n->Collider), 50.0f), 0.0f);
					}
				} else {
					// 1638
					if (n->Frame > 472.0f) { // walk to idle
						n->CurrSpeed = CurveValue(n->Speed * 0.05f, n->CurrSpeed, 8.0f);
						AnimateNPC(n, 1383.0f, 1469.0f, n->CurrSpeed * 45.0f, 0);
						if (n->Frame >= 1468.9f) n->Frame = 423.0f;
						// AnimateNPC(n, 1652, 1638, -n\CurrSpeed*45,False)
					} else { // idle
						n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 4.0f);
						AnimateNPC(n, 423.0f, 471.0f, 0.2f);
						// AnimateNPC(n, 585, 633, 0.2) ;idle
					}
				}

				MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);
			} else {
				AnimateNPC(n, 312.0f, 422.0f, 0.3f, 0);
			}

			angle = WrapAngle(DeltaYaw(n->Collider, Camera)); // -EntityYaw(n\Collider))
			if (!NoTarget) {
				if (angle < 55.0f || angle > 305.0f) {
					CameraProject(Camera, EntityX(n->Collider), EntityY(Collider) + 5.8f * 0.2f - 0.25f, EntityZ(n->Collider));

					if ((ProjectedX() > 0.0f) & (ProjectedX() < double(GraphicWidth))) {
						if ((ProjectedY() > 0.0f) & (ProjectedY() < double(GraphicHeight))) {
							if (EntityVisible(Collider, n->Collider)) {
								if (BlinkTimer < -16.0f || BlinkTimer > -6.0f) {
									PlaySound_Strict(LoadTempSound("SFX\\SCP\\096\\Triggered.ogg"));

									CurrCameraZoom = 10.0f;

									if (n->Frame >= 422.0f) {
										n->Frame = 677.0f; // 833
									}
									StopStream_Strict(n->SoundChn);
									n->SoundChn = 0;
									n->Sound = 0;
									n->State = 1.0f; // State 1 plays the 677-736 reaction (after the stand-up) before crying
								}
							}
						}
					}
				}
			}
		}
	}

	// ResetEntity(n\Collider)
	PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.03f, EntityZ(n->Collider)); // -0.07

	RotateEntity(n->obj, EntityPitch(n->Collider), EntityYaw(n->Collider), 0.0f);
}

static void updateScp049(core::Ref<Npc> &n, Game &g, NpcScratch &s) {
	int &temp = s.temp;
	int &j = s.j;
	float &closestdist = s.closestdist;
	float &currdist = s.currdist;
	bbRef<Event> &e = s.e;
	bbRef<Room> &closestRoom = s.closestRoom;
	bbRef<Room> &r = s.r;
	int &i = s.i;
	float &dist = s.dist;
	float &dist2 = s.dist2;
	float &prevFrame = s.prevFrame;
	int &PlayerSeeAble = s.PlayerSeeAble;
	// n\state = the "main state" of the NPC
	// n\state2 = attacks the player when the value is above 0.0
	// n\state3 = timer for updating the path again

	prevFrame = n->Frame;

	dist = EntityDistance(Collider, n->Collider);

	n->BlinkTimer = 1.0f;

	if (n->Idle > 0.1f) {
		if (PlayerRoom->roomTemplate->Name != "room049") {
			n->Idle = Max(n->Idle - float(1 + SelectedDifficulty->aggressiveNPCs) * FPSfactor, 0.1f);
		}
		n->DropSpeed = 0.0f;
		if (ChannelPlaying(n->SoundChn)) StopChannel(n->SoundChn);
		if (ChannelPlaying(n->SoundChn2)) StopChannel(n->SoundChn2);
		PositionEntity(n->Collider, 0.0f, -500.0f, 0.0f);
		PositionEntity(n->obj, 0.0f, -500.0f, 0.0f);
	} else {
		if (bbEq(n->Idle, 0.1f)) {
			if (PlayerInReachableRoom()) {
				for (i = 0; i <= 3; i++) {
					if (PlayerRoom->Adjacent[i] != nullptr) {
						for (j = 0; j <= 3; j++) {
							if (PlayerRoom->Adjacent[i]->Adjacent[j] != nullptr && PlayerRoom->Adjacent[i]->Adjacent[j] != PlayerRoom) {
								TeleportEntity(n->Collider, PlayerRoom->Adjacent[i]->Adjacent[j]->x, 0.5f, PlayerRoom->Adjacent[i]->Adjacent[j]->z, n->CollRadius, 1);
								break;
							}
						}
						if (j <= 3) break; // placed two rooms away; otherwise try the next neighbour
					}
				}
				n->Idle = 0.0f;
				DebugLog("SCP-049 not idle");
			}
		}

		if (bbEq(n->State, 0.0f)) { // nothing (used for events)
		} else if (bbEq(n->State, 1.0f)) { // looking around before getting active
			if (n->Frame >= 538.0f) {
				AnimateNPC(n, 659.0f, 538.0f, -0.45f, 0);
				if (n->Frame > 537.9f) n->Frame = 37.0f;

				// Animate2(n\obj, AnimTime(n\obj), 659, 538, -0.45, False)
				// If AnimTime(n\obj)=538 Then SetAnimTime(n\obj, 37)
			} else {
				AnimateNPC(n, 37.0f, 269.0f, 0.7f, 0);
				if (n->Frame > 268.9f) n->State = 2.0f;

				// Animate2(n\obj, AnimTime(n\obj), 37, 269, 0.7, False)
				// If AnimTime(n\obj)=269 Then n\State = 2
			}
		} else if (bbEq(n->State, 2.0f)) { // being active
			if (int(dist < HideDistance * 2.0f && bbEq(n->Idle, 0.0f)) & PlayerInReachableRoom(1)) {
				n->SoundChn = LoopSound2(n->Sound, n->SoundChn, Camera, n->Collider);
				PlayerSeeAble = MeNPCSeesPlayer(n);
				if (PlayerSeeAble == 1 || n->State2 > 0.0f) { // Player is visible for 049's sight - attacking
					GiveAchievement(Achv::Scp049);

					// Playing a sound after detecting the player
					if ((n->PrevState <= 1) & (ChannelPlaying(n->SoundChn2) == 0)) {
						if (n->Sound2 != 0) FreeSound_Strict(n->Sound2);
						n->Sound2 = LoadSound_Strict("SFX\\SCP\\049\\Spotted" + bbStr(Rand(1, 7)) + ".ogg");
						n->SoundChn2 = LoopSound2(n->Sound2, n->SoundChn2, Camera, n->obj);
						n->PrevState = 2;
					}
					n->PathStatus = 0;
					n->PathTimer = 0.0f;
					n->PathLocation = 0;
					if (PlayerSeeAble == 1) n->State2 = 140.0f;

					PointEntity(n->obj, Collider);
					RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 10.0f), 0.0f);

					if (dist < 0.5f) {
						if (WearingHazmat > 0) {
							BlurTimer += FPSfactor * 2.5f;
							if (BlurTimer > 250.0f && BlurTimer - FPSfactor * 2.5f <= 250.0f && n->PrevState != 3) {
								if (n->SoundChn2 != 0) StopChannel(n->SoundChn2);
								n->SoundChn2 = PlaySound_Strict(LoadTempSound("SFX\\SCP\\049\\TakeOffHazmat.ogg"));
								n->PrevState = 3;
							} else if (BlurTimer >= 500.0f) {
								for (i = 0; i <= MaxItemAmount - 1; i++) {
									if (Inventory(i) != nullptr) {
										if (Instr(Inventory(i)->itemtemplate->tempname, "hazmatsuit") & int(WearingHazmat < 3)) {
											if (Inventory(i)->state2 < 3.0f) {
												Inventory(i)->state2 += 1.0f;
												BlurTimer = 260.0f;
												CameraShake = 2.0f;
											} else {
												RemoveItem(Inventory(i));
												WearingHazmat = 0;
											}
											break;
										}
									}
								}
							}
						} else if (Wearing714) {
							BlurTimer += FPSfactor * 2.5f;
							if (BlurTimer > 250.0f && BlurTimer - FPSfactor * 2.5f <= 250.0f && n->PrevState != 3) {
								if (n->SoundChn2 != 0) StopChannel(n->SoundChn2);
								n->SoundChn2 = PlaySound_Strict(LoadTempSound("SFX\\SCP\\049\\714Equipped.ogg"));
								n->PrevState = 3;
							} else if (BlurTimer >= 500.0f) {
								Wearing714 = 0;
							}
						} else {
							CurrCameraZoom = 20.0f;
							BlurTimer = 500.0f;

							if (!GodMode) {
								if (PlayerRoom->roomTemplate->Name == "room049") {
									DeathMSG = "Three (3) active instances of SCP-049-2 discovered in the tunnel outside SCP-049's containment chamber. Terminated by Nine-Tailed Fox.";
									for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
										if (e->EventName == "room049") {
											e->EventState = -1.0f;
											break;
										}
									}
								} else {
									DeathMSG = "An active instance of SCP-049-2 was discovered in [REDACTED]. Terminated by Nine-Tailed Fox.";
									Kill();
								}
								PlaySound_Strict(HorrorSFX(13));
								if (n->Sound2 != 0) FreeSound_Strict(n->Sound2);
								n->Sound2 = LoadSound_Strict("SFX\\SCP\\049\\Kidnap" + bbStr(Rand(1, 2)) + ".ogg");
								n->SoundChn2 = LoopSound2(n->Sound2, n->SoundChn2, Camera, n->obj);
								n->State = 3.0f;
							}
						}
					} else {
						n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
						MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

						if (n->PrevState == 3) n->PrevState = 2;

						if (dist < 3.0f) {
							AnimateNPC(n, Max(Min(AnimTime(n->obj), 428.0f), 387.0f), 463.0f, n->CurrSpeed * 38.0f);
						} else {
							if (n->Frame > 428.0f) {
								AnimateNPC(n, Min(AnimTime(n->obj), 463.0f), 498.0f, n->CurrSpeed * 38.0f, 0);
								if (n->Frame > 497.9f) n->Frame = 358.0f;
							} else {
								AnimateNPC(n, Max(Min(AnimTime(n->obj), 358.0f), 346.0f), 393.0f, n->CurrSpeed * 38.0f);
							}
						}
					}
				} else { // Finding a path to the player
					if (n->PathStatus == 1) { // Path to player found
						while (n->Path[n->PathLocation] == nullptr) {
							if (n->PathLocation > 19) {
								n->PathLocation = 0;
								n->PathStatus = 0;
								break;
							} else {
								n->PathLocation++;
							}
						}
						if (n->Path[n->PathLocation] != nullptr) {
							// closes doors behind him
							if (n->PathLocation > 0) {
								if (n->Path[n->PathLocation - 1] != nullptr) {
									if (n->Path[n->PathLocation - 1]->door != nullptr) {
										if (!n->Path[n->PathLocation - 1]->door->IsElevatorDoor) {
											if (EntityDistance(n->Path[n->PathLocation - 1]->obj, n->Collider) > 0.3f) {
												if (n->Path[n->PathLocation - 1]->door->MTFClose & n->Path[n->PathLocation - 1]->door->open & int(n->Path[n->PathLocation - 1]->door->buttons[0] != 0 || n->Path[n->PathLocation - 1]->door->buttons[1] != 0)) {
													UseDoor(n->Path[n->PathLocation - 1]->door, 0);
												}
											}
										}
									}
								}
							}

							n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
							PointEntity(n->obj, n->Path[n->PathLocation]->obj);
							RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 10.0f), 0.0f);
							MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

							// opens doors in front of him
							dist2 = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);
							if (dist2 < 0.6f) {
								temp = 1;
								if (n->Path[n->PathLocation]->door != nullptr) {
									if (!n->Path[n->PathLocation]->door->IsElevatorDoor) {
										if ((n->Path[n->PathLocation]->door->locked | int(n->Path[n->PathLocation]->door->KeyCard != 0) | int(n->Path[n->PathLocation]->door->Code != "")) & int(!n->Path[n->PathLocation]->door->open)) {
											temp = 0;
										} else {
											if (n->Path[n->PathLocation]->door->open == 0 && (n->Path[n->PathLocation]->door->buttons[0] != 0 || n->Path[n->PathLocation]->door->buttons[1] != 0)) {
												UseDoor(n->Path[n->PathLocation]->door, 0);
											}
										}
									}
								}
								if (int(dist2 < 0.2f) & temp) {
									n->PathLocation++;
								} else if (dist2 < 0.5f && !temp) {
									// Breaking up the path when the door in front of 049 cannot be operated by himself
									n->PathStatus = 0;
									n->PathTimer = 0.0f;
								}
							}

							AnimateNPC(n, Max(Min(AnimTime(n->obj), 358.0f), 346.0f), 393.0f, n->CurrSpeed * 38.0f);

							// Playing a sound if he hears the player
							if ((n->PrevState == 0) & (ChannelPlaying(n->SoundChn2) == 0)) {
								if (n->Sound2 != 0) FreeSound_Strict(n->Sound2);
								if (Rand(30) == 1) {
									n->Sound2 = LoadSound_Strict("SFX\\SCP\\049\\Searching7.ogg");
								} else {
									n->Sound2 = LoadSound_Strict("SFX\\SCP\\049\\Searching" + bbStr(Rand(1, 6)) + ".ogg");
								}
								n->SoundChn2 = LoopSound2(n->Sound2, n->SoundChn2, Camera, n->obj);
								n->PrevState = 1;
							}

							// Resetting the "PrevState" value randomly, to make 049 talking randomly
							if ((Rand(600) == 1) & (ChannelPlaying(n->SoundChn2) == 0)) n->PrevState = 0;

							if (n->PrevState > 1) n->PrevState = 1;
						}
					} else { // No Path to the player found - stands still and tries to find a path
						n->PathTimer += FPSfactor;
						if (n->PathTimer > double(70 * (5 - 2 * SelectedDifficulty->aggressiveNPCs))) {
							n->PathStatus = FindPath(n, EntityX(Collider), EntityY(Collider), EntityZ(Collider));
							n->PathTimer = 0.0f;
							n->State3 = 0.0f;

							// Attempt to find a room (the Playerroom or one of it's adjacent rooms) for 049 to go to but select the one closest to him
							if (n->PathStatus != 1) {
								closestdist = EntityDistance(PlayerRoom->obj, n->Collider);
								closestRoom = PlayerRoom;
								currdist = 0.0f;
								for (i = 0; i <= 3; i++) {
									if (PlayerRoom->Adjacent[i] != nullptr) {
										currdist = EntityDistance(PlayerRoom->Adjacent[i]->obj, n->Collider);
										if (currdist < closestdist) {
											closestdist = currdist;
											closestRoom = PlayerRoom->Adjacent[i];
										}
									}
								}
								n->PathStatus = FindPath(n, EntityX(closestRoom->obj), 0.5f, EntityZ(closestRoom->obj));
								DebugLog("Find path for 049 in another room (pathstatus: " + bbStr(n->PathStatus) + ")");
							}

							// Making 3 attempts at finding a path
							while (bbInt(n->State3) < 3) {
								// Breaking up the path if no "real" path has been found (only 1 waypoint and it is too close)
								if (n->PathStatus == 1) {
									if (n->Path[1] != nullptr) {
										if ((n->Path[2] == nullptr) & (EntityDistance(n->Path[1]->obj, n->Collider) < 0.4f)) {
											n->PathLocation = 0;
											n->PathStatus = 0;
											DebugLog("Breaking up path for 049 because no waypoint number 2 has been found and waypoint number 1 is too close.");
										}
									}
									if (n->Path[0] != nullptr && n->Path[1] == nullptr) {
										n->PathLocation = 0;
										n->PathStatus = 0;
										DebugLog("Breaking up path for 049 because no waypoint number 1 has been found.");
									}
								}

								// No path could still be found, just make 049 go to a room (further away than the very first attempt)
								if (n->PathStatus != 1) {
									closestdist = 100.0f; // Prevent the PlayerRoom to be considered the closest, so 049 wouldn't try to find a path there
									closestRoom = PlayerRoom;
									currdist = 0.0f;
									for (i = 0; i <= 3; i++) {
										if (PlayerRoom->Adjacent[i] != nullptr) {
											currdist = EntityDistance(PlayerRoom->Adjacent[i]->obj, n->Collider);
											if (currdist < closestdist) {
												closestdist = currdist;
												for (j = 0; j <= 3; j++) {
													if (PlayerRoom->Adjacent[i]->Adjacent[j] != nullptr) {
														if (PlayerRoom->Adjacent[i]->Adjacent[j] != PlayerRoom) {
															closestRoom = PlayerRoom->Adjacent[i]->Adjacent[j];
															break;
														}
													}
												}
											}
										}
									}
									n->PathStatus = FindPath(n, EntityX(closestRoom->obj), 0.5f, EntityZ(closestRoom->obj));
									DebugLog("Find path for 049 in another further away room (pathstatus: " + bbStr(n->PathStatus) + ")");
								}

								// Making 049 skip waypoints for doors he can't interact with, but only if the actual path is behind him
								if (n->PathStatus == 1) {
									if (n->Path[1] != nullptr) {
										if (n->Path[1]->door != nullptr) {
											if ((n->Path[1]->door->locked | int(n->Path[1]->door->KeyCard != 0) | int(n->Path[1]->door->Code != "")) & int(!n->Path[1]->door->open)) {
												for (;;) {
													if (n->PathLocation > 19) {
														n->PathLocation = 0;
														n->PathStatus = 0;
														break;
													} else {
														n->PathLocation++;
													}
													if (n->Path[n->PathLocation] != nullptr) {
														if (bbAbs(DeltaYaw(n->Collider, n->Path[n->PathLocation]->obj)) > 45.0f - bbAbs(DeltaYaw(n->Collider, n->Path[1]->obj))) {
															DebugLog("Skip until waypoint number " + bbStr(n->PathLocation));
															n->State3 = 3.0f;
															break;
														}
													}
												}
											} else {
												n->State3 = 3.0f;
											}
										} else {
											n->State3 = 3.0f;
										}
									}
								}
								n->State3 += 1.0f;
							}
						}
						AnimateNPC(n, 269.0f, 345.0f, 0.2f);
					}
				}

				if (n->CurrSpeed > 0.005f) {
					if ((prevFrame < 361.0f && n->Frame >= 361.0f) || (prevFrame < 377.0f && n->Frame >= 377.0f)) {
						float tmp7 = Rnd(0.8f, 1.0f);
						PlaySound2(StepSFX(3, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp7);
					} else if ((prevFrame < 431.0f && n->Frame >= 431.0f) || (prevFrame < 447.0f && n->Frame >= 447.0f)) {
						float tmp8 = Rnd(0.8f, 1.0f);
						PlaySound2(StepSFX(3, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp8);
					}
				}

				if (ChannelPlaying(n->SoundChn2)) {
					UpdateSoundOrigin(n->SoundChn2, Camera, n->obj);
				}
			} else if (bbEq(n->Idle, 0.0f)) {
				if (ChannelPlaying(n->SoundChn)) {
					StopChannel(n->SoundChn);
				}
				if (PlayerInReachableRoom(1) & int(InFacility == 1)) { // Player is in a room where SCP-049 can teleport to
					if (Rand(1, 3 - SelectedDifficulty->otherFactors) == 1) {
						TeleportCloser(n);
						DebugLog("SCP-049 teleported closer due to distance");
					} else {
						n->Idle = 4200.0f;
						DebugLog("SCP-049 is now idle");
					}
				}
			}
		} else if (bbEq(n->State, 3.0f)) { // The player was killed by SCP-049
			AnimateNPC(n, 537.0f, 660.0f, 0.7f, 0);

			// Animate2(n\obj, AnimTime(n\obj), 537, 660, 0.7, False)
			PositionEntity(n->Collider, CurveValue(EntityX(Collider), EntityX(n->Collider), 20.0f), EntityY(n->Collider), CurveValue(EntityZ(Collider), EntityZ(n->Collider), 20.0f));
			RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(Collider) - 180.0f, EntityYaw(n->Collider), 40.0f), 0.0f);
		} else if (bbEq(n->State, 4.0f)) { // Standing on catwalk in room4
			if (dist < 8.0f) {
				AnimateNPC(n, 18.0f, 19.0f, 0.05f);

				// Animate2(n\obj, AnimTime(n\obj), 18, 19, 0.05)
				PointEntity(n->obj, Collider);
				RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 45.0f), 0.0f);

				n->State3 = 1.0f;
			} else if (dist > HideDistance * 0.8f && n->State3 > 0.0f) {
				n->State = 2.0f;
				n->State3 = 0.0f;
				for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
					if (EntityDistance(r->obj, n->Collider) < 4.0f) {
						TeleportEntity(n->Collider, EntityX(r->obj), 0.1f, EntityZ(r->obj), n->CollRadius, 1);
						break;
					}
				}
			}
		} else if (bbEq(n->State, 5.0f)) { // used for "room2sl"
			n->SoundChn = LoopSound2(n->Sound, n->SoundChn, Camera, n->Collider);
			PlayerSeeAble = MeNPCSeesPlayer(n, 1);
			if (PlayerSeeAble == 1) {
				n->State = 2.0f;
				n->PathStatus = 0;
				n->PathLocation = 0;
				n->PathTimer = 0.0f;
				n->State3 = 0.0f;
				n->State2 = 140.0f;
				n->PrevState = 0;
				PlaySound_Strict(LoadTempSound("SFX\\Room\\Room2SL049Spawn.ogg"));
			} else if (PlayerSeeAble == 2 && n->State3 > 0.0f) {
				n->PathStatus = FindPath(n, EntityX(Collider), EntityY(Collider), EntityZ(Collider));
			} else {
				if (bbEq(n->State3, 6.0f)) {
					if (EntityDistance(n->Collider, Collider) > HideDistance) {
						n->State = 2.0f;
						n->PathStatus = 0;
						n->PathLocation = 0;
						n->PathTimer = 0.0f;
						n->State3 = 0.0f;
						n->PrevState = 0;
					} else {
						if (n->PathStatus != 1) n->PathStatus = FindPath(n, EntityX(Collider), EntityY(Collider), EntityZ(Collider));
					}
				}

				if (n->PathStatus == 1) {
					if (n->Path[n->PathLocation] == nullptr) {
						if (n->PathLocation > 19) {
							n->PathLocation = 0;
							n->PathStatus = 0;
						} else {
							n->PathLocation++;
						}
					} else {
						n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
						PointEntity(n->obj, n->Path[n->PathLocation]->obj);
						RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 10.0f), 0.0f);
						MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

						// closes doors behind him
						if (n->PathLocation > 0) {
							if (n->Path[n->PathLocation - 1] != nullptr) {
								if (n->Path[n->PathLocation - 1]->door != nullptr) {
									if (n->Path[n->PathLocation - 1]->door->KeyCard == 0) {
										if (EntityDistance(n->Path[n->PathLocation - 1]->obj, n->Collider) > 0.3f) {
											if (n->Path[n->PathLocation - 1]->door->open) UseDoor(n->Path[n->PathLocation - 1]->door, 0);
										}
									}
								}
							}
						}

						// opens doors in front of him
						dist2 = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);
						if (dist2 < 0.6f) {
							if (n->Path[n->PathLocation]->door != nullptr) {
								if (n->Path[n->PathLocation]->door->open == 0) UseDoor(n->Path[n->PathLocation]->door, 0);
							}
						}

						if (dist2 < 0.2f) {
							n->PathLocation++;
						}

						AnimateNPC(n, Max(Min(AnimTime(n->obj), 358.0f), 346.0f), 393.0f, n->CurrSpeed * 38.0f);
					}
				} else {
					switch (n->PrevState) {
						case 0: {
							AnimateNPC(n, 269.0f, 345.0f, 0.2f);
							break;
						}
						case 1: {
							AnimateNPC(n, 661.0f, 891.0f, 0.4f, 0);
							break;
						}
						case 2: {
							AnimateNPC(n, 892.0f, 1119.0f, 0.4f, 0);
							break;
						}
					}
				}
			}

			if (PlayerRoom->roomTemplate->Name == "room2sl") {
				ShouldPlay = 20;
			}

			if (n->CurrSpeed > 0.005f) {
				if ((prevFrame < 361.0f && n->Frame >= 361.0f) || (prevFrame < 377.0f && n->Frame >= 377.0f)) {
					float tmp9 = Rnd(0.8f, 1.0f);
					PlaySound2(StepSFX(3, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp9);
				} else if ((prevFrame < 431.0f && n->Frame >= 431.0f) || (prevFrame < 447.0f && n->Frame >= 447.0f)) {
					float tmp10 = Rnd(0.8f, 1.0f);
					PlaySound2(StepSFX(3, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp10);
				}
			}

			if (ChannelPlaying(n->SoundChn2)) {
				UpdateSoundOrigin(n->SoundChn2, Camera, n->obj);
			}
		}
	}

	PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.22f, EntityZ(n->Collider));

	RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider), 0.0f);

	n->LastSeen = bbInt(Max(float(n->LastSeen) - FPSfactor, 0.0f));

	n->State2 = Max(n->State2 - FPSfactor, 0.0f);
}

static void updateScp0492(core::Ref<Npc> &n, Game &g, NpcScratch &s) {
	float &dist = s.dist;
	float &prevFrame = s.prevFrame;

	if (bbAbs(EntityY(Collider) - EntityY(n->Collider)) < 4.0f) {
		prevFrame = n->Frame;

		if (!n->IsDead) {
			if (bbEq(n->State, 0.0f)) {
				AnimateNPC(n, 719.0f, 777.0f, 0.2f, 0);

				if (bbEq(n->Frame, 777.0f)) {
					if (Rand(700) == 1) {
						if (EntityDistance(Collider, n->Collider) < 5.0f) {
							n->Frame = 719.0f;
						}
					}
				}
			} else if (bbEq(n->State, 1.0f)) { // stands up
				if (n->Frame >= 682.0f) {
					AnimateNPC(n, 926.0f, 935.0f, 0.3f, 0);
					if (bbEq(n->Frame, 935.0f)) n->State = 2.0f;

					// Animate2(n\obj, AnimTime(n\obj), 926, 935, 0.3, False)
					// If AnimTime(n\obj)=935 Then n\State = 2
				} else {
					AnimateNPC(n, 155.0f, 682.0f, 1.5f, 0);
					// Animate2(n\obj, AnimTime(n\obj), 155, 682, 1.5, False)
				}
			} else if (bbEq(n->State, 2.0f)) { // following the player
				if (n->State3 < 0.0f) { // check if the player is visible every three seconds
					if (EntityDistance(Collider, n->Collider) < 5.0f) {
						if (EntityVisible(Collider, n->Collider)) n->State2 = 350.0f;
					}
					n->State3 = 210.0f;
				} else {
					n->State3 -= FPSfactor;
				}

				if (n->State2 > 0.0f && !NoTarget) { // player is visible -> attack
					n->SoundChn = LoopSound2(n->Sound, n->SoundChn, Camera, n->Collider, 6.0f, 0.6f);

					n->PathStatus = 0;

					dist = EntityDistance(Collider, n->Collider);

					PointEntity(n->obj, Collider);
					RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 30.0f), 0.0f);

					if (dist < 0.7f) {
						n->State = 3.0f;
						if (Rand(2) == 1) {
							n->Frame = 2.0f;
							// SetAnimTime n\obj, 2
						} else {
							n->Frame = 66.0f;
							// SetAnimTime n\obj, 66
						}
					} else {
						n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
						MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

						AnimateNPC(n, 936.0f, 1017.0f, n->CurrSpeed * 60.0f);

						// Animate2(n\obj, AnimTime(n\obj), 936, 1017, n\CurrSpeed*60)
					}

					n->State2 -= FPSfactor;
				} else {
					if (n->PathStatus == 1) { // path found
						if (n->Path[n->PathLocation] == nullptr) {
							if (n->PathLocation > 19) {
								n->PathLocation = 0;
								n->PathStatus = 0;
							} else {
								n->PathLocation++;
							}
						} else {
							PointEntity(n->obj, n->Path[n->PathLocation]->obj);

							RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 30.0f), 0.0f);
							n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
							MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

							AnimateNPC(n, 936.0f, 1017.0f, n->CurrSpeed * 60.0f);
							// Animate2(n\obj, AnimTime(n\obj), 936, 1017, n\CurrSpeed*60)

							if (EntityDistance(n->Collider, n->Path[n->PathLocation]->obj) < 0.2f) {
								n->PathLocation++;
							}
						}
					} else { // no path to the player, stands still
						n->CurrSpeed = 0.0f;
						AnimateNPC(n, 778.0f, 926.0f, 0.1f);
						// Animate2(n\obj, AnimTime(n\obj), 778, 926, 0.1)

						n->PathTimer -= FPSfactor;
						if (n->PathTimer <= 0.0f) {
							n->PathStatus = FindPath(n, EntityX(Collider), EntityY(Collider) + 0.1f, EntityZ(Collider));
							n->PathTimer += 350.0f;
						}
					}
				}

				// 65, 80, 93, 109, 123
				if (n->CurrSpeed > 0.005f) {
					if ((prevFrame < 977.0f && n->Frame >= 977.0f) || (prevFrame > 1010.0f && n->Frame < 940.0f)) {
						// PlaySound2(StepSFX(0,0,Rand(0,2)),Camera, n\Collider, 8.0, Rnd(0.3,0.5))
						float tmp11 = Rnd(0.3f, 0.5f);
						PlaySound2(StepSFX(2, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp11);
					}
				}
			} else if (bbEq(n->State, 3.0f)) {
				if (NoTarget) n->State = 2.0f;
				if (n->Frame < 66.0f) {
					AnimateNPC(n, 2.0f, 65.0f, 0.7f, 0);

					// Animate2(n\obj, AnimTime(n\obj), 2, 65, 0.7, False)
					if (prevFrame < 23.0f && n->Frame >= 23.0f) {
						if (EntityDistance(n->Collider, Collider) < 1.1f) {
							if (bbAbs(DeltaYaw(n->Collider, Collider)) <= 60.0f) {
								PlaySound_Strict(DamageSFX(Rand(5, 8)));
								Injuries += Rnd(0.4f, 1.0f);
								DeathMSG = "Subject D-9341. Cause of death: multiple lacerations and severe blunt force trauma caused by an instance of SCP-049-2.";
							}
						}
					} else if (bbEq(n->Frame, 65.0f)) {
						n->State = 2.0f;
					}
				} else {
					AnimateNPC(n, 66.0f, 132.0f, 0.7f, 0);
					// Animate2(n\obj, AnimTime(n\obj), 66, 132, 0.7, False)
					if (prevFrame < 90.0f && n->Frame >= 90.0f) {
						if (EntityDistance(n->Collider, Collider) < 1.1f) {
							if (bbAbs(DeltaYaw(n->Collider, Collider)) <= 60.0f) {
								PlaySound_Strict(DamageSFX(Rand(5, 8)));
								Injuries += Rnd(0.4f, 1.0f);
								DeathMSG = "Subject D-9341. Cause of death: multiple lacerations and severe blunt force trauma caused by an instance of SCP-049-2.";
							}
						}
					} else if (bbEq(n->Frame, 132.0f)) {
						n->State = 2.0f;
					}
				}
			}
		} else {
			AnimateNPC(n, 133.0f, 157.0f, 0.5f, 0);
		}

		PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.2f, EntityZ(n->Collider));

		RotateEntity(n->obj, -90.0f, EntityYaw(n->Collider), 0.0f);
	}
}

static void updateGuard(core::Ref<Npc> &n, Game &g, NpcScratch &s) {
	int &pvt = s.pvt;
	int &instaKillPlayer = s.instaKillPlayer;
	bbRef<WayPoint> &wayPointCloseToPlayer = s.wayPointCloseToPlayer;
	bbRef<WayPoint> &wp = s.wp;
	bbRef<Particle> &p = s.p;
	float &dist = s.dist;
	float &prevFrame = s.prevFrame;
	// ------------------------------------------------------------------------------------------------------------------
	prevFrame = n->Frame;

	n->BoneToManipulate = "";
	// n\BoneToManipulate2 = ""
	n->ManipulateBone = 0;
	n->ManipulationType = 0;
	n->NPCNameInSection = "Guard";

	if (bbEq(n->State, 1.0f)) { // aims and shoots at the player
		if (n->Frame < 39.0f || (n->Frame > 76.0f && n->Frame < 245.0f) || (n->Frame > 248.0f && n->Frame < 302.0f) || n->Frame > 344.0f) {
			AnimateNPC(n, 345.0f, 357.0f, 0.2f, 0);
			if (n->Frame >= 356.0f) SetNPCFrame(n, 302.0f);
		}
		// Animate2(n\obj, AnimTime(n\obj), 1539, 1553, 0.2, False)

		if (KillTimer >= 0.0f) {
			dist = EntityDistance(n->Collider, Collider);
			float ShootAccuracy = 0.4f + 0.5f * float(SelectedDifficulty->aggressiveNPCs);
			float DetectDistance = 11.0f;

			// If at Gate B increase his distance so that he can shoot the player from a distance after they are spotted.
			if (PlayerRoom->roomTemplate->Name == "exit1") {
				DetectDistance = 21.0f;
				ShootAccuracy = 0.0f;
				if (Rand(1, 8 - SelectedDifficulty->aggressiveNPCs * 4) < 2) ShootAccuracy = 0.03f;

				// increase accuracy if the player is going slow
				ShootAccuracy += 0.5f - CurrSpeed * 20.0f;
			}

			if (dist < DetectDistance) {
				pvt = CreatePivot();
				PositionEntity(pvt, EntityX(n->Collider), EntityY(n->Collider), EntityZ(n->Collider));
				PointEntity(pvt, Collider);
				RotateEntity(pvt, Min(EntityPitch(pvt), 20.0f), EntityYaw(pvt), 0.0f);

				RotateEntity(n->Collider, CurveAngle(EntityPitch(pvt), EntityPitch(n->Collider), 10.0f), CurveAngle(EntityYaw(pvt), EntityYaw(n->Collider), 10.0f), 0.0f, 1);

				PositionEntity(pvt, EntityX(n->Collider), EntityY(n->Collider) + 0.8f, EntityZ(n->Collider));
				PointEntity(pvt, Collider);
				RotateEntity(pvt, Min(EntityPitch(pvt), 40.0f), EntityYaw(n->Collider), 0.0f);

				if (bbEq(n->Reload, 0.0f)) { // And n\Frame>1550 Then
					DebugLog("entitypick");
					EntityPick(pvt, dist);
					if (PickedEntity() == Collider || bbEq(n->State3, 1.0f)) {
						instaKillPlayer = 0;

						if (PlayerRoom->roomTemplate->Name == "start") {
							DeathMSG = "Subject D-9341. Cause of death: Gunshot wound to the head. The surveillance tapes confirm that the subject was terminated by Agent Ulgrin shortly after the site lockdown was initiated.";
							instaKillPlayer = 1;
						} else if (PlayerRoom->roomTemplate->Name == "exit1") {
							DeathMSG = Chr(34) + "Agent G. to control. Eliminated a Class D escapee in Gate B's courtyard." + Chr(34);
						} else {
							DeathMSG = "";
						}

						PlaySound2(GunshotSFX, Camera, n->Collider, 35.0f);

						RotateEntity(pvt, EntityPitch(n->Collider), EntityYaw(n->Collider), 0.0f, 1);
						PositionEntity(pvt, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));
						MoveEntity(pvt, 0.8f * 0.079f, 10.75f * 0.079f, 6.9f * 0.079f);

						PointEntity(pvt, Collider);
						Shoot(EntityX(pvt), EntityY(pvt), EntityZ(pvt), ShootAccuracy, 0, instaKillPlayer);
						n->Reload = 7.0f;
					} else {
						n->CurrSpeed = n->Speed;
					}
				}

				if (n->Reload > 0.0f && n->Reload <= 7.0f) {
					AnimateNPC(n, 245.0f, 248.0f, 0.35f, 1);
				} else {
					if (n->Frame < 302.0f) {
						AnimateNPC(n, 302.0f, 344.0f, 0.35f, 1);
					}
				}

				FreeEntity(pvt);
			} else {
				AnimateNPC(n, 302.0f, 344.0f, 0.35f, 1);
			}

			n->ManipulateBone = 1;

			if (bbEq(n->State2, 10.0f)) { // Hacky way of applying spine pitch to specific guards.
				n->BoneToManipulate = "Chest";
				n->ManipulationType = 3;
			} else {
				n->BoneToManipulate = "Chest";
				n->ManipulationType = 0;
			}
		} else {
			n->State = 0.0f;
		}
	} else if (bbEq(n->State, 2.0f)) { // shoots
		AnimateNPC(n, 245.0f, 248.0f, 0.35f, 1);
		// DebugLog "shoot"
		// Animate2(n\obj, AnimTime(n\obj), 1539, 1553, 0.35, False)
		if (bbEq(n->Reload, 0.0f)) { // And n\Frame > 1545 Then
			PlaySound2(GunshotSFX, Camera, n->Collider, 20.0f);
			p = CreateParticle(EntityX(n->obj, 1), EntityY(n->obj, 1), EntityZ(n->obj, 1), 1, 0.2f, 0.0f, 5);
			PositionEntity(p->pvt, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));
			RotateEntity(p->pvt, EntityPitch(n->Collider), EntityYaw(n->Collider), 0.0f, 1);
			MoveEntity(p->pvt, 0.8f * 0.079f, 10.75f * 0.079f, 6.9f * 0.079f);
			n->Reload = 7.0f;
		}
	} else if (bbEq(n->State, 3.0f)) { // follows a path
		if (n->PathStatus == 2) {
			n->State = 0.0f;
			n->CurrSpeed = 0.0f;
		} else if (n->PathStatus == 1) {
			if (n->Path[n->PathLocation] == nullptr) {
				if (n->PathLocation > 19) {
					n->PathLocation = 0;
					n->PathStatus = 0;
				} else {
					n->PathLocation++;
				}
			} else {
				PointEntity(n->obj, n->Path[n->PathLocation]->obj);

				RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);

				AnimateNPC(n, 1.0f, 38.0f, n->CurrSpeed * 40.0f);
				// Animate2(n\obj, AnimTime(n\obj), 1614, 1641, n\CurrSpeed*30)
				n->CurrSpeed = CurveValue(n->Speed * 0.7f, n->CurrSpeed, 20.0f);

				MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

				if (EntityDistance(n->Collider, n->Path[n->PathLocation]->obj) < 0.2f) {
					n->PathLocation++;
				}
			}
		} else {
			n->CurrSpeed = 0.0f;
			n->State = 4.0f;
		}
	} else if (bbEq(n->State, 4.0f)) {
		AnimateNPC(n, 77.0f, 201.0f, 0.2f);
		// Animate2(n\obj, AnimTime(n\obj), 923, 1354, 0.2)

		if (Rand(400) == 1) n->Angle = Rnd(-180.0f, 180.0f);

		RotateEntity(n->Collider, 0.0f, CurveAngle(n->Angle + Sin(float(MilliSecs2() / 50)) * 2.0f, EntityYaw(n->Collider), 150.0f), 0.0f, 1);

		dist = EntityDistance(n->Collider, Collider);
		if (dist < 15.0f) {
			if (WrapAngle(EntityYaw(n->Collider) - DeltaYaw(n->Collider, Collider)) < 90.0f) {
				if (EntityVisible(pvt, Collider)) n->State = 1.0f;
			}
		}

	} else if (bbEq(n->State, 5.0f)) { // following a target

		RotateEntity(n->Collider, 0.0f, CurveAngle(VectorYaw(n->EnemyX - EntityX(n->Collider), 0.0f, n->EnemyZ - EntityZ(n->Collider)) + n->Angle, EntityYaw(n->Collider), 20.0f), 0.0f);

		dist = Distance(EntityX(n->Collider), EntityZ(n->Collider), n->EnemyX, n->EnemyZ);

		AnimateNPC(n, 1.0f, 38.0f, n->CurrSpeed * 40.0f);

		if (dist > 2.0f || dist < 1.0f) {
			n->CurrSpeed = CurveValue(n->Speed * bbSgn(dist - 1.5f) * 0.75f, n->CurrSpeed, 10.0f);
		} else {
			n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 10.0f);
		}

		MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);
	} else if (bbEq(n->State, 7.0f)) {
		AnimateNPC(n, 77.0f, 201.0f, 0.2f);
		// Animate2(n\obj, AnimTime(n\obj), 923, 1354, 0.2)
	} else if (bbEq(n->State, 8.0f)) {
	} else if (bbEq(n->State, 9.0f)) {
		AnimateNPC(n, 77.0f, 201.0f, 0.2f);
		n->BoneToManipulate = "head";
		n->ManipulateBone = 1;
		n->ManipulationType = 0;
		n->Angle = EntityYaw(n->Collider);
	} else if (bbEq(n->State, 10.0f)) {
		AnimateNPC(n, 1.0f, 38.0f, n->CurrSpeed * 40.0f);

		n->CurrSpeed = CurveValue(n->Speed * 0.7f, n->CurrSpeed, 20.0f);

		MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);
	} else if (bbEq(n->State, 11.0f)) {
		if (n->Frame < 39.0f || (n->Frame > 76.0f && n->Frame < 245.0f) || (n->Frame > 248.0f && n->Frame < 302.0f) || n->Frame > 344.0f) {
			AnimateNPC(n, 345.0f, 357.0f, 0.2f, 0);
			if (n->Frame >= 356.0f) SetNPCFrame(n, 302.0f);
		}

		if (KillTimer >= 0.0f) {
			dist = EntityDistance(n->Collider, Collider);

			int SearchPlayer = 0;
			if (dist < 11.0f) {
				if (EntityVisible(n->Collider, Collider)) {
					SearchPlayer = 1;
				}
			}

			if (SearchPlayer) {
				pvt = CreatePivot();
				PositionEntity(pvt, EntityX(n->Collider), EntityY(n->Collider), EntityZ(n->Collider));
				PointEntity(pvt, Collider);
				RotateEntity(pvt, Min(EntityPitch(pvt), 20.0f), EntityYaw(pvt), 0.0f);

				RotateEntity(n->Collider, CurveAngle(EntityPitch(pvt), EntityPitch(n->Collider), 10.0f), CurveAngle(EntityYaw(pvt), EntityYaw(n->Collider), 10.0f), 0.0f, 1);

				PositionEntity(pvt, EntityX(n->Collider), EntityY(n->Collider) + 0.8f, EntityZ(n->Collider));
				PointEntity(pvt, Collider);
				RotateEntity(pvt, Min(EntityPitch(pvt), 40.0f), EntityYaw(n->Collider), 0.0f);

				if (bbEq(n->Reload, 0.0f)) {
					DebugLog("entitypick");
					EntityPick(pvt, dist);
					if (PickedEntity() == Collider || bbEq(n->State3, 1.0f)) {
						instaKillPlayer = 0;

						DeathMSG = "";

						PlaySound2(GunshotSFX, Camera, n->Collider, 35.0f);

						RotateEntity(pvt, EntityPitch(n->Collider), EntityYaw(n->Collider), 0.0f, 1);
						PositionEntity(pvt, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));
						MoveEntity(pvt, 0.8f * 0.079f, 10.75f * 0.079f, 6.9f * 0.079f);

						PointEntity(pvt, Collider);
						Shoot(EntityX(pvt), EntityY(pvt), EntityZ(pvt), 1.0f, 0, instaKillPlayer);
						n->Reload = 7.0f;
					} else {
						n->CurrSpeed = n->Speed;
					}
				}

				if (n->Reload > 0.0f && n->Reload <= 7.0f) {
					AnimateNPC(n, 245.0f, 248.0f, 0.35f, 1);
				} else {
					if (n->Frame < 302.0f) {
						AnimateNPC(n, 302.0f, 344.0f, 0.35f, 1);
					}
				}

				FreeEntity(pvt);
			} else {
				if (n->PathStatus == 1) {
					if (n->Path[n->PathLocation] == nullptr) {
						if (n->PathLocation > 19) {
							n->PathLocation = 0;
							n->PathStatus = 0;
						} else {
							n->PathLocation++;
						}
					} else {
						AnimateNPC(n, 39.0f, 76.0f, n->CurrSpeed * 40.0f);
						n->CurrSpeed = CurveValue(n->Speed * 0.7f, n->CurrSpeed, 20.0f);
						MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

						PointEntity(n->obj, n->Path[n->PathLocation]->obj);

						RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);

						if (EntityDistance(n->Collider, n->Path[n->PathLocation]->obj) < 0.2f) {
							n->PathLocation++;
						}
					}
				} else {
					if (bbEq(n->PathTimer, 0.0f)) n->PathStatus = FindPath(n, EntityX(Collider), EntityY(Collider) + 0.5f, EntityZ(Collider));

					wayPointCloseToPlayer = nullptr;

					for (wp = bbFirst<WayPoint>(); wp != nullptr; wp = bbAfter(wp)) {
						if (EntityDistance(wp->obj, Collider) < 2.0f) {
							wayPointCloseToPlayer = wp;
							break;
						}
					}

					if (wayPointCloseToPlayer != nullptr) {
						n->PathTimer = 1.0f;
						if (EntityVisible(wayPointCloseToPlayer->obj, n->Collider)) {
							if (bbAbs(DeltaYaw(n->Collider, wayPointCloseToPlayer->obj)) > 0.0f) {
								PointEntity(n->obj, wayPointCloseToPlayer->obj);
								RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);
							}
						}
					} else {
						n->PathTimer = 0.0f;
					}

					if (bbEq(n->PathTimer, 1.0f)) {
						AnimateNPC(n, 39.0f, 76.0f, n->CurrSpeed * 40.0f);
						n->CurrSpeed = CurveValue(n->Speed * 0.7f, n->CurrSpeed, 20.0f);
						MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);
					}
				}

				if (prevFrame < 43.0f && n->Frame >= 43.0f) {
					float tmp12 = Rnd(0.5f, 0.7f);
					PlaySound2(StepSFX(2, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp12);
				} else if (prevFrame < 61.0f && n->Frame >= 61.0f) {
					float tmp13 = Rnd(0.5f, 0.7f);
					PlaySound2(StepSFX(2, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp13);
				}
			}

		} else {
			n->State = 0.0f;
		}
	} else if (bbEq(n->State, 12.0f)) {
		if (n->Frame < 39.0f || (n->Frame > 76.0f && n->Frame < 245.0f) || (n->Frame > 248.0f && n->Frame < 302.0f) || n->Frame > 344.0f) {
			AnimateNPC(n, 345.0f, 357.0f, 0.2f, 0);
			if (n->Frame >= 356.0f) SetNPCFrame(n, 302.0f);
		}
		if (n->Frame < 345.0f) {
			AnimateNPC(n, 302.0f, 344.0f, 0.35f, 1);
		}

		pvt = CreatePivot();
		PositionEntity(pvt, EntityX(n->Collider), EntityY(n->Collider), EntityZ(n->Collider));
		if (bbEq(n->State2, 1.0f)) {
			PointEntity(pvt, Collider);
		} else {
			RotateEntity(pvt, 0.0f, n->Angle, 0.0f);
		}
		RotateEntity(pvt, Min(EntityPitch(pvt), 20.0f), EntityYaw(pvt), 0.0f);

		RotateEntity(n->Collider, CurveAngle(EntityPitch(pvt), EntityPitch(n->Collider), 10.0f), CurveAngle(EntityYaw(pvt), EntityYaw(n->Collider), 10.0f), 0.0f, 1);

		PositionEntity(pvt, EntityX(n->Collider), EntityY(n->Collider) + 0.8f, EntityZ(n->Collider));
		if (bbEq(n->State2, 1.0f)) {
			PointEntity(pvt, Collider);
			n->ManipulateBone = 1;
			n->BoneToManipulate = "Chest";
			n->ManipulationType = 0;
		} else {
			RotateEntity(pvt, 0.0f, n->Angle, 0.0f);
		}
		RotateEntity(pvt, Min(EntityPitch(pvt), 40.0f), EntityYaw(n->Collider), 0.0f);

		FreeEntity(pvt);

		UpdateSoundOrigin(n->SoundChn, Camera, n->Collider, 20.0f);
	} else if (bbEq(n->State, 13.0f)) {
		AnimateNPC(n, 202.0f, 244.0f, 0.35f, 1);
	} else if (bbEq(n->State, 14.0f)) {
		if (n->PathStatus == 2) {
			n->State = 13.0f;
			n->CurrSpeed = 0.0f;
		} else if (n->PathStatus == 1) {
			if (n->Path[n->PathLocation] == nullptr) {
				if (n->PathLocation > 19) {
					n->PathLocation = 0;
					n->PathStatus = 0;
				} else {
					n->PathLocation++;
				}
			} else {
				PointEntity(n->obj, n->Path[n->PathLocation]->obj);

				RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);

				AnimateNPC(n, 39.0f, 76.0f, n->CurrSpeed * 40.0f);
				n->CurrSpeed = CurveValue(n->Speed * 0.7f, n->CurrSpeed, 20.0f);

				MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

				if (EntityDistance(n->Collider, n->Path[n->PathLocation]->obj) < 0.2f) {
					n->PathLocation++;
				}
			}
		} else {
			n->CurrSpeed = 0.0f;
			n->State = 13.0f;
		}

		if (prevFrame < 43.0f && n->Frame >= 43.0f) {
			float tmp14 = Rnd(0.5f, 0.7f);
			PlaySound2(StepSFX(2, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp14);
		} else if (prevFrame < 61.0f && n->Frame >= 61.0f) {
			float tmp15 = Rnd(0.5f, 0.7f);
			PlaySound2(StepSFX(2, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp15);
		}
	} else {
		if (Rand(400) == 1) n->PrevState = bbInt(Rnd(-30.0f, 30.0f));
		n->PathStatus = 0;
		AnimateNPC(n, 77.0f, 201.0f, 0.2f);

		RotateEntity(n->Collider, 0.0f, CurveAngle(n->Angle + float(n->PrevState) + Sin(float(MilliSecs2() / 50)) * 2.0f, EntityYaw(n->Collider), 50.0f), 0.0f, 1);
	}

	if (n->CurrSpeed > 0.01f) {
		if (prevFrame < 5.0f && n->Frame >= 5.0f) {
			float tmp16 = Rnd(0.5f, 0.7f);
			PlaySound2(StepSFX(2, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp16);
		} else if (prevFrame < 23.0f && n->Frame >= 23.0f) {
			float tmp17 = Rnd(0.5f, 0.7f);
			PlaySound2(StepSFX(2, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp17);
		}
	}

	if (n->Frame > 286.5f && n->Frame < 288.5f) {
		n->IsDead = 1;
	}

	n->Reload = Max(0.0f, n->Reload - FPSfactor);
	// RotateEntity(n\Collider, 0, EntityYaw(n\Collider), 0, True)
	PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.2f, EntityZ(n->Collider));

	// RotateEntity n\obj, EntityPitch(n\Collider)-90, EntityYaw(n\Collider), 0
	RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider) + 180.0f, 0.0f);
}

// The update hooks by NPCtype number, set in base before content::registerNpcs adds the types.
static void registerUpdate(BaseNpcTypes &base) {
	base[NPCtype173].update = updateScp173;
	base[NPCtypeOldMan].update = updateScp106;
	base[NPCtype096].update = updateScp096;
	base[NPCtype049].update = updateScp049;
	base[NPCtypeZombie].update = updateScp0492;
	base[NPCtypeGuard].update = updateGuard;
}

void content::registerNpcsUpdate(BaseNpcTypes &base) {
	registerUpdate(base);
}
