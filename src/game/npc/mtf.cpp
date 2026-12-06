#include "game.h"

void TeleportMTFGroup(bbRef<NPCs> n) {
	bbRef<NPCs> n2;

	if (n->MTFLeader != nullptr) return;

	TeleportCloser(n);

	for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
		if (n2->NPCtype == NPCtypeMTF) {
			if (n2->MTFLeader != nullptr) {
				PositionEntity(n2->Collider, EntityX(n2->MTFLeader->Collider), EntityY(n2->MTFLeader->Collider) + 0.1f, EntityZ(n2->MTFLeader->Collider));
			}
		}
	}

	DebugLog("Teleported MTF Group (dist:" + bbStr(EntityDistance(n->Collider, Collider)) + ")");
}

void UpdateMTFUnit(bbRef<NPCs> n) {
	int pvt = 0, sound = 0, playerDist = 0, prev = 0;
	float SoundVol173 = 0.0f;
	bbRef<WayPoints> wp;

	if (n->NPCtype != NPCtypeMTF) {
		std::string realType = "";
		switch (n->NPCtype) {
			case NPCtype173: {
				realType = "173";
				break;
			}
			case NPCtypeOldMan: {
				realType = "106";
				break;
			}
			case NPCtypeGuard: {
				realType = "guard";
				break;
			}
			case NPCtypeD: {
				realType = "d";
				break;
			}
			case NPCtype372: {
				realType = "372";
				break;
			}
			case NPCtypeApache: {
				realType = "apache";
				break;
			}
			case NPCtype096: {
				realType = "096";
				break;
			}
			case NPCtype049: {
				realType = "049";
				break;
			}
			case NPCtypeZombie: {
				realType = "zombie";
				break;
			}
			case NPCtype5131: {
				realType = "513-1";
				break;
			}
			case NPCtypeTentacle: {
				realType = "tentacle";
				break;
			}
			case NPCtype860: {
				realType = "860";
				break;
			}
			case NPCtype939: {
				realType = "939";
				break;
			}
			case NPCtype066: {
				realType = "066";
				break;
			}
			case NPCtypePdPlane: {
				realType = "PDPlane";
				break;
			}
			case NPCtype966: {
				realType = "966";
				break;
			}
			case NPCtype1048a: {
				realType = "1048-A";
				break;
			}
			case NPCtype1499: {
				realType = "1499-1";
				break;
			}
		}
		RuntimeError("Called UpdateMTFUnit on " + realType);
	}

	float x = 0.0f, y = 0.0f, z = 0.0f;
	bbRef<Rooms> r;
	float prevDist = 0.0f, newDist = 0.0f;
	bbRef<NPCs> n2;

	bbRef<Particles> p;
	int target = 0;
	float dist = 0.0f, dist2 = 0.0f;

	if (n->IsDead) {
		n->BlinkTimer = -1.0f;
		SetNPCFrame(n, 532.0f);
		if (ChannelPlaying(n->SoundChn2)) {
			StopChannel(n->SoundChn2);
		}
		return;
	}

	n->MaxGravity = 0.03f;

	n->BlinkTimer -= FPSfactor;
	if (n->BlinkTimer <= -5.0f) {
		// only play the "blinking" sound clip if searching/containing 173
		if (bbEq(n->State, 2.0f)) {
			// facing 173 within 6 units (OtherNPCSeesMeNPC would reject n itself: it is blinking right now)
			if (EntityDistance(n->Collider, Curr173->Collider) < 6.0f && bbAbs(DeltaYaw(n->Collider, Curr173->Collider)) < 60.0f) {
				PlayMTFSound(LoadTempSound("SFX\\Character\\MTF\\173\\BLINKING.ogg"), n);
			}
		}
		n->BlinkTimer = 70.0f * Rnd(10.0f, 15.0f);
	}

	n->Reload -= FPSfactor;

	float prevFrame = n->Frame;

	n->BoneToManipulate = "";
	// n\BoneToManipulate2 = ""
	n->ManipulateBone = 0;
	n->ManipulationType = 0;
	n->NPCNameInSection = "MTF";

	if (bbInt(n->State) != 1) n->PrevState = 0;

	n->SoundChn2 = LoopSound2(MTFSFX(6), n->SoundChn2, Camera, n->Collider);

	if (n->Idle > 0.0f) {
		FinishWalking(n, 488.0f, 522.0f, 0.015f * 26.0f);
		n->Idle -= FPSfactor;
		if (n->Idle <= 0.0f) n->Idle = 0.0f;
	} else {
		switch (bbInt(n->State)) { // what is this MTF doing
			case 0: { // wandering around
				n->Speed = 0.015f;
				if (n->PathTimer <= 0.0f) { // update path
					if (n->MTFLeader != nullptr) { // i'll follow the leader
						n->PathStatus = FindPath(n, EntityX(n->MTFLeader->Collider, 1), EntityY(n->MTFLeader->Collider, 1) + 0.1f, EntityZ(n->MTFLeader->Collider, 1)); // whatever you say boss
					} else { // i am the leader
						if (bbNe(Curr173->Idle, 2.0f)) {
							if (bbEq(Curr173->Idle, 3.0f)) { // 173 recontained: close its chamber once nobody is near it
								for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
									if (r->RoomTemplate->Name == "start") {
										float cx = EntityX(r->obj, 1) + 4736.0f * RoomScale, cz = EntityZ(r->obj, 1) + 1692.0f * RoomScale;
										// the door has no buttons: never shut the player in
										if (r->RoomDoors[1]->open == 1 && Distance(cx, cz, EntityX(n->Collider), EntityZ(n->Collider)) > 4.0f && Distance(cx, cz, EntityX(Collider), EntityZ(Collider)) > 4.0f) {
											UseDoor(r->RoomDoors[1], 0);
										}
										break;
									}
								}
							}
							for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
								if (((bbAbs(r->x - EntityX(n->Collider, 1)) > 12.0f) | (bbAbs(r->z - EntityZ(n->Collider, 1)) > 12.0f)) & int(Rand(1, bbInt(Max(float(4 - bbInt(bbAbs(r->z - EntityZ(n->Collider, 1) / 8.0f))), 2.0f))) == 1)) {
									x = r->x;
									y = 0.1f;
									z = r->z;
									DebugLog(r->RoomTemplate->Name);
									break;
								}
							}
						} else {
							int tmp = 0;
							if (EntityDistance(n->Collider, Curr173->Collider) > 4.0f) {
								if (!EntityVisible(n->Collider, Curr173->Collider)) {
									tmp = 1;
								}
							}

							if (!tmp) {
								for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
									if (r->RoomTemplate->Name == "start") {
										int foundChamber = 0;
										pvt = CreatePivot();
										PositionEntity(pvt, EntityX(r->obj, 1) + 4736.0f * RoomScale, 0.5f, EntityZ(r->obj, 1) + 1692.0f * RoomScale);

										if (Distance(EntityX(pvt), EntityZ(pvt), EntityX(n->Collider), EntityZ(n->Collider)) < 3.5f) {
											foundChamber = 1;
											DebugLog(bbStr(Distance(EntityX(pvt), EntityZ(pvt), EntityX(n->Collider), EntityZ(n->Collider))));
										}

										FreeEntity(pvt);

										if (Distance(EntityX(n->Collider), EntityZ(n->Collider), EntityX(r->obj, 1) + 4736.0f * RoomScale, EntityZ(r->obj, 1) + 1692.0f * RoomScale) > 1.6f && !foundChamber) {
											x = EntityX(r->obj, 1) + 4736.0f * RoomScale;
											y = 0.1f;
											z = EntityZ(r->obj, 1) + 1692.0f * RoomScale;
											DebugLog("Move to 173's chamber");
											break;
										} else if (int(Distance(EntityX(n->Collider), EntityZ(n->Collider), EntityX(r->obj, 1) + 4736.0f * RoomScale, EntityZ(r->obj, 1) + 1692.0f * RoomScale) > 1.6f) & foundChamber) {
											n->PathX = EntityX(r->obj, 1) + 4736.0f * RoomScale;
											n->PathZ = EntityZ(r->obj, 1) + 1692.0f * RoomScale;
											DebugLog("Move inside 173's chamber");
											break;
										} else {
											Curr173->Idle = 3.0f;
											Curr173->Target = nullptr;
											Curr173->IsDead = 1;
											if (n->Sound != 0) {
												FreeSound_Strict(n->Sound);
												n->Sound = 0;
											}
											n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\173\\Cont" + bbStr(Rand(1, 4)) + ".ogg");
											PlayMTFSound(n->Sound, n);
											PlayAnnouncement("SFX\\Character\\MTF\\Announc173Contain.ogg");
											DebugLog("173 contained");
											break;
										}
									}
								}
							} else {
								x = EntityX(Curr173->Collider);
								y = 0.1f;
								z = EntityZ(Curr173->Collider);
								DebugLog("Going back to 173's cage");
							}
						}
						if (bbEq(n->PathX, 0.0f)) n->PathStatus = FindPath(n, x, y, z); // we're going to this room for no particular reason
					}
					if (n->PathStatus == 1) {
						while (n->Path[n->PathLocation] == nullptr) {
							if (n->PathLocation > 19) break;
							n->PathLocation++;
						}
						if (n->PathLocation < 19) {
							if (n->Path[n->PathLocation] != nullptr && n->Path[n->PathLocation + 1] != nullptr) {
								if (n->Path[n->PathLocation]->door == nullptr) {
									if (bbAbs(DeltaYaw(n->Collider, n->Path[n->PathLocation]->obj)) > bbAbs(DeltaYaw(n->Collider, n->Path[n->PathLocation + 1]->obj))) {
										n->PathLocation++;
									}
								}
							}
						}
					}
					n->PathTimer = 70.0f * Rnd(6.0f, 10.0f); // search again after 6-10 seconds
				} else if (n->PathTimer <= 70.0f * 2.5f && n->MTFLeader == nullptr) {
					n->PathTimer -= FPSfactor;
					n->CurrSpeed = 0.0f;
					if (Rand(1, 35) == 1) {
						RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
					}
					FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
					n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
					RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
				} else {
					if (n->PathStatus == 2) {
						n->PathTimer -= FPSfactor * 2.0f; // timer goes down fast
						n->CurrSpeed = 0.0f;
						if (Rand(1, 35) == 1) {
							RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
						}
						FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
						n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
						RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
					} else if (n->PathStatus == 1) {
						if (n->Path[n->PathLocation] == nullptr) {
							if (n->PathLocation > 19) {
								n->PathLocation = 0;
								n->PathStatus = 0;
							} else {
								n->PathLocation++;
							}
						} else {
							prevDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

							PointEntity(n->Collider, n->Path[n->PathLocation]->obj);
							RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);

							n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);

							RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

							n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
							// MoveEntity n\Collider, 0, 0, n\CurrSpeed * FPSfactor

							TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
							AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);

							newDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

							if (newDist < 1.0f && n->Path[n->PathLocation]->door != nullptr) {
								// open the door and make it automatically close after 5 seconds
								if (!n->Path[n->PathLocation]->door->open) {
									sound = 0;
									if (n->Path[n->PathLocation]->door->dir == 1) {
										sound = 0;
									} else {
										sound = Rand(0, 2);
									}
									PlaySound2(OpenDoorSFX(n->Path[n->PathLocation]->door->dir, sound), Camera, n->Path[n->PathLocation]->door->obj);
									PlayMTFSound(MTFSFX(5), n);
								}
								n->Path[n->PathLocation]->door->open = 1;
								if (n->Path[n->PathLocation]->door->MTFClose) {
									n->Path[n->PathLocation]->door->timerstate = 70.0f * 5.0f;
								}
							}

							if (newDist < 0.2f || (prevDist < newDist && prevDist < 1.0f)) {
								n->PathLocation++;
							}
						}
						n->PathTimer -= FPSfactor; // timer goes down slow
					} else if (bbNe(n->PathX, 0.0f)) {
						pvt = CreatePivot();
						PositionEntity(pvt, n->PathX, 0.5f, n->PathZ);

						PointEntity(n->Collider, pvt);
						RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
						n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
						RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

						n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
						TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
						AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);

						if (Distance(EntityX(n->Collider), EntityZ(n->Collider), n->PathX, n->PathZ) < 0.2f) {
							n->PathX = 0.0f;
							n->PathZ = 0.0f;
							n->PathTimer = 70.0f * Rnd(6.0f, 10.0f);
						}

						FreeEntity(pvt);
					} else {
						n->PathTimer -= FPSfactor * 2.0f; // timer goes down fast
						if (n->MTFLeader == nullptr) {
							if (Rand(1, 35) == 1) {
								RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
							}
							FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
							n->CurrSpeed = 0.0f;
						} else if (EntityDistance(n->Collider, n->MTFLeader->Collider) > 1.0f) {
							PointEntity(n->Collider, n->MTFLeader->Collider);
							RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);

							n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
							TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
							AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);
						} else {
							if (Rand(1, 35) == 1) {
								RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
							}
							FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
							n->CurrSpeed = 0.0f;
						}
						n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
						RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
					}
				}

				int temp = MeNPCSeesPlayer(n);

				if (NoTarget) temp = 0;

				if (temp > 0) {
					if (n->LastSeen > 0 && n->LastSeen < 70 * 15) {
						if (temp < 2) {
							if (n->Sound != 0) {
								FreeSound_Strict(n->Sound);
								n->Sound = 0;
							}
							n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\ThereHeIs" + bbStr(Rand(1, 6)) + ".ogg");
							PlayMTFSound(n->Sound, n);
						}
					} else {
						if (temp == 1) {
							if (n->Sound != 0) {
								FreeSound_Strict(n->Sound);
								n->Sound = 0;
							}
							n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\Stop" + bbStr(Rand(1, 6)) + ".ogg");
							PlayMTFSound(n->Sound, n);
						} else if (temp == 2) {
							// If n\Sound <> 0 Then FreeSound_Strict n\Sound : n\Sound = 0
							// n\Sound = MTFSFX(Rand(0,3))
							// PlayMTFSound(n\Sound, n)
							PlayMTFSound(MTFSFX(Rand(0, 3)), n);
						}
					}

					n->LastSeen = bbInt(70.0f * Rnd(30.0f, 40.0f));
					n->LastDist = 1.0f;

					n->State = 1.0f;
					n->EnemyX = EntityX(Collider, 1);
					n->EnemyY = EntityY(Collider, 1);
					n->EnemyZ = EntityZ(Collider, 1);
					n->State2 = 70.0f * (15.0f * float(temp)); // give up after 15 seconds (30 seconds if detected by loud noise, over camera: 45)
					DebugLog("player spotted :" + bbStr(n->State2));
					n->PathTimer = 0.0f;
					n->PathStatus = 0;
					n->Reload = float(200 - 100 * SelectedDifficulty->aggressiveNPCs);

					// If EntityDistance(n\Collider,Collider)>HideDistance*0.7
					//	TeleportMTFGroup(n)
					// EndIf
				}

				// B3D doesn't do short-circuit evaluation, so this retarded nesting is an optimization
				if (Curr173->Idle < 2.0f) {
					SoundVol173 = Max(Min(Distance(EntityX(Curr173->Collider), EntityZ(Curr173->Collider), Curr173->PrevX, Curr173->PrevZ) * 2.5f, 1.0f), 0.0f);
					if (OtherNPCSeesMeNPC(Curr173, n) | ((SoundVol173 > 0.0f) & (EntityDistance(n->Collider, Curr173->Collider) < 6.0f))) {
						if (EntityVisible(n->Collider, Curr173->Collider) || SoundVol173 > 0.0f) {
							n->State = 2.0f;
							n->EnemyX = EntityX(Curr173->Collider, 1);
							n->EnemyY = EntityY(Curr173->Collider, 1);
							n->EnemyZ = EntityZ(Curr173->Collider, 1);
							n->State2 = 70.0f * 15.0f; // give up after 15 seconds
							n->State3 = 0.0f;
							n->PathTimer = 0.0f;
							n->PathStatus = 0;
							DebugLog("173 spotted :" + bbStr(n->State2));
							if (n->Sound != 0) {
								FreeSound_Strict(n->Sound);
								n->Sound = 0;
							}
							n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\173\\Spotted" + bbStr(Rand(1, 2)) + ".ogg");
							PlayMTFSound(n->Sound, n);
						}
					}
				}

				if (Curr106->State <= 0.0f) {
					if (OtherNPCSeesMeNPC(Curr106, n) | int(EntityDistance(n->Collider, Curr106->Collider) < 3.0f)) {
						if (EntityVisible(n->Collider, Curr106->Collider)) {
							n->State = 4.0f;
							n->EnemyX = EntityX(Curr106->Collider, 1);
							n->EnemyY = EntityY(Curr106->Collider, 1);
							n->EnemyZ = EntityZ(Curr106->Collider, 1);
							n->State2 = 70.0f * 15.0f;
							n->State3 = 0.0f;
							n->PathTimer = 0.0f;
							n->PathStatus = 0;
							n->Target = Curr106;
							DebugLog("106 spotted :" + bbStr(n->State2));
							// If n\MTFLeader=Null
							if (n->Sound != 0) {
								FreeSound_Strict(n->Sound);
								n->Sound = 0;
							}
							n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\106\\Spotted" + bbStr(Rand(1, 3)) + ".ogg");
							PlayMTFSound(n->Sound, n);
							// EndIf
						}
					}
				}

				if (Curr096 != nullptr) {
					if (OtherNPCSeesMeNPC(Curr096, n)) {
						if (EntityVisible(n->Collider, Curr096->Collider)) {
							n->State = 8.0f;
							n->EnemyX = EntityX(Curr096->Collider, 1);
							n->EnemyY = EntityY(Curr096->Collider, 1);
							n->EnemyZ = EntityZ(Curr096->Collider, 1);
							n->State2 = 70.0f * 15.0f;
							n->State3 = 0.0f;
							n->PathTimer = 0.0f;
							n->PathStatus = 0;
							DebugLog("096 spotted :" + bbStr(n->State2));
							// If n\MTFLeader=Null
							if (n->Sound != 0) {
								FreeSound_Strict(n->Sound);
								n->Sound = 0;
							}
							n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\096\\Spotted" + bbStr(Rand(1, 2)) + ".ogg");
							PlayMTFSound(n->Sound, n);
							// EndIf
						}
					}
				}

				for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
					if (n2->NPCtype == NPCtype049) {
						if (OtherNPCSeesMeNPC(n2, n)) {
							if (EntityVisible(n->Collider, n2->Collider)) {
								n->State = 4.0f;
								n->EnemyX = EntityX(n2->Collider, 1);
								n->EnemyY = EntityY(n2->Collider, 1);
								n->EnemyZ = EntityZ(n2->Collider, 1);
								n->State2 = 70.0f * 15.0f;
								n->State3 = 0.0f;
								n->PathTimer = 0.0f;
								n->PathStatus = 0;
								n->Target = n2;
								DebugLog("049 spotted :" + bbStr(n->State2));
								if (n->Sound != 0) {
									FreeSound_Strict(n->Sound);
									n->Sound = 0;
								}
								n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\049\\Spotted" + bbStr(Rand(1, 5)) + ".ogg");
								PlayMTFSound(n->Sound, n);
								break;
							}
						}
					} else if (n2->NPCtype == NPCtypeZombie && n2->IsDead == 0) {
						if (OtherNPCSeesMeNPC(n2, n)) {
							if (EntityVisible(n->Collider, n2->Collider)) {
								n->State = 9.0f;
								n->EnemyX = EntityX(n2->Collider, 1);
								n->EnemyY = EntityY(n2->Collider, 1);
								n->EnemyZ = EntityZ(n2->Collider, 1);
								n->State2 = 70.0f * 15.0f;
								n->State3 = 0.0f;
								n->PathTimer = 0.0f;
								n->PathStatus = 0;
								n->Target = n2;
								n->Reload = 350.0f;
								DebugLog("049-2 spotted :" + bbStr(n->State2));
								if (n->Sound != 0) {
									FreeSound_Strict(n->Sound);
									n->Sound = 0;
								}
								n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\049\\Player0492_1.ogg");
								PlayMTFSound(n->Sound, n);
								break;
							}
						}
					} else if (n2->NPCtype == NPCtype008 && n2->IsDead == 0) {
						if (OtherNPCSeesMeNPC(n2, n)) {
							if (EntityVisible(n->Collider, n2->Collider)) {
								n->State = 9.0f;
								n->EnemyX = EntityX(n2->Collider, 1);
								n->EnemyY = EntityY(n2->Collider, 1);
								n->EnemyZ = EntityZ(n2->Collider, 1);
								n->State2 = 70.0f * 15.0f;
								n->State3 = 0.0f;
								n->PathTimer = 0.0f;
								n->PathStatus = 0;
								n->Target = n2;
								n->Reload = 350.0f;
								DebugLog("008 spotted :" + bbStr(n->State2));
								// If n\Sound <> 0 Then FreeSound_Strict n\Sound : n\Sound = 0
								// n\Sound = LoadSound_Strict("SFX\Character\MTF\049\Player0492_1.ogg")
								// PlayMTFSound(n\Sound, n)
								break;
							}
						}
					}
				}
				break;
			}
			case 1: { // searching for player
				n->Speed = 0.015f;
				n->State2 -= FPSfactor;
				if (MeNPCSeesPlayer(n) == 1) {
					// if close enough, start shooting at the player
					if (double(playerDist) < 4.0f) {
						float angle = VectorYaw(EntityX(Collider) - EntityX(n->Collider), 0.0f, EntityZ(Collider) - EntityZ(n->Collider));

						RotateEntity(n->Collider, 0.0f, CurveAngle(angle, EntityYaw(n->Collider), 10.0f), 0.0f, 1);
						n->Angle = EntityYaw(n->Collider);

						if (n->Reload <= 0.0f && bbEq(KillTimer, 0.0f)) {
							if (EntityVisible(n->Collider, Camera)) {
								angle = WrapAngle(angle - EntityYaw(n->Collider));
								if (angle < 5.0f || angle > 355.0f) {
									prev = bbInt(KillTimer);

									PlaySound2(GunshotSFX, Camera, n->Collider, 15.0f);

									pvt = CreatePivot();

									RotateEntity(pvt, EntityPitch(n->Collider), EntityYaw(n->Collider), 0.0f, 1);
									PositionEntity(pvt, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));
									MoveEntity(pvt, 0.8f * 0.079f, 10.75f * 0.079f, 6.9f * 0.079f);

									Shoot(EntityX(pvt), EntityY(pvt), EntityZ(pvt), 5.0f / float(playerDist), 0);
									n->Reload = 7.0f;

									FreeEntity(pvt);

									DeathMSG = "Subject D-9341. Died of blood loss after being shot by Nine-Tailed Fox.";

									// player killed -> "target terminated"
									if (prev >= 0 && KillTimer < 0.0f) {
										DeathMSG = "Subject D-9341. Terminated by Nine-Tailed Fox.";
										PlayMTFSound(LoadTempSound("SFX\\Character\\MTF\\Targetterminated" + bbStr(Rand(1, 4)) + ".ogg"), n);
									}
								}
							}
						}

						for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
							if (n2->NPCtype == NPCtypeMTF && n2 != n) {
								if (bbEq(n2->State, 0.0f)) {
									if (EntityDistance(n->Collider, n2->Collider) < 6.0f) {
										n->PrevState = 1;
										n2->LastSeen = bbInt(70.0f * Rnd(30.0f, 40.0f));
										n2->LastDist = 1.0f;

										n2->State = 1.0f;
										n2->EnemyX = EntityX(Collider, 1);
										n2->EnemyY = EntityY(Collider, 1);
										n2->EnemyZ = EntityZ(Collider, 1);
										n2->State2 = n->State2;
										n2->PathTimer = 0.0f;
										n2->PathStatus = 0;
										n2->Reload = float(200 - 100 * SelectedDifficulty->aggressiveNPCs);
										n2->PrevState = 0;
									}
								}
							}
						}

						if (n->PrevState == 1) {
							SetNPCFrame(n, 423.0f);
							n->PrevState = 2;
						} else if (n->PrevState == 2) {
							if (n->Frame > 200.0f) {
								n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 20.0f);
								AnimateNPC(n, 423.0f, 463.0f, 0.4f, 0);
								if (n->Frame > 462.9f) n->Frame = 78.0f;
							} else {
								AnimateNPC(n, 78.0f, 193.0f, 0.2f, 0);
								n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 20.0f);
							}
						} else {
							if (n->Frame > 958.0f) {
								AnimateNPC(n, 1374.0f, 1383.0f, 0.3f, 0);
								n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 20.0f);
								if (n->Frame > 1382.9f) n->Frame = 78.0f;
							} else {
								AnimateNPC(n, 78.0f, 193.0f, 0.2f, 0);
								n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 20.0f);
							}
						}
					} else {
						PositionEntity(n->obj, n->EnemyX, n->EnemyY, n->EnemyZ, 1);
						PointEntity(n->Collider, n->obj);
						RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
						n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
						RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

						n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
						TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
						AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);
					}
				} else {
					// The countdown runs in the float SeenTimer and LastSeen (saved, and set elsewhere) is its rounded value:
					// bbInt(LastSeen - FPSfactor) stood still when FPSfactor < 0.5, above 140 FPS.
					if (bbInt(n->SeenTimer) != n->LastSeen) n->SeenTimer = float(n->LastSeen);
					n->SeenTimer -= FPSfactor;
					n->LastSeen = bbInt(n->SeenTimer);

					// n\Reload = 200-(100*SelectedDifficulty\aggressiveNPCs)
					if (n->Reload <= 7.0f) {
						n->Reload = 7.0f;
					}

					if (n->PathTimer <= 0.0f) { // update path
						n->PathStatus = FindPath(n, n->EnemyX, n->EnemyY + 0.1f, n->EnemyZ);
						n->PathTimer = 70.0f * Rnd(6.0f, 10.0f); // search again after 6 seconds
					} else if (n->PathTimer <= 70.0f * 2.5f) {
						n->PathTimer -= FPSfactor;
						n->CurrSpeed = 0.0f;
						if (Rand(1, 35) == 1) {
							RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
						}
						FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
						n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
						RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
					} else {
						if (n->PathStatus == 2) {
							n->PathTimer -= FPSfactor * 2.0f; // timer goes down fast
							n->CurrSpeed = 0.0f;
							if (Rand(1, 35) == 1) {
								RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
							}
							FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
							n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
							RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
						} else if (n->PathStatus == 1) {
							if (n->Path[n->PathLocation] == nullptr) {
								if (n->PathLocation > 19) {
									n->PathLocation = 0;
									n->PathStatus = 0;
								} else {
									n->PathLocation++;
								}
							} else {
								prevDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

								PointEntity(n->Collider, n->Path[n->PathLocation]->obj);
								RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
								n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
								RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

								n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);

								TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
								AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);

								newDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

								if (newDist < 1.0f && n->Path[n->PathLocation]->door != nullptr) {
									// open the door and make it automatically close after 5 seconds
									if (!n->Path[n->PathLocation]->door->open) {
										sound = 0;
										if (n->Path[n->PathLocation]->door->dir == 1) {
											sound = 0;
										} else {
											sound = Rand(0, 2);
										}
										PlaySound2(OpenDoorSFX(n->Path[n->PathLocation]->door->dir, sound), Camera, n->Path[n->PathLocation]->door->obj);
										PlayMTFSound(MTFSFX(5), n);
									}
									n->Path[n->PathLocation]->door->open = 1;
									if (n->Path[n->PathLocation]->door->MTFClose) {
										n->Path[n->PathLocation]->door->timerstate = 70.0f * 5.0f;
									}
								}

								if (newDist < 0.2f || (prevDist < newDist && prevDist < 1.0f)) {
									n->PathLocation++;
								}
							}
							n->PathTimer -= FPSfactor; // timer goes down slow
						} else {
							PositionEntity(n->obj, n->EnemyX, n->EnemyY, n->EnemyZ, 1);
							if ((Distance(EntityX(n->Collider, 1), EntityZ(n->Collider, 1), n->EnemyX, n->EnemyZ) < 0.2f) | !EntityVisible(n->obj, n->Collider)) {
								if (Rand(1, 35) == 1) {
									RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
								}
								FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
								if (Rand(1, 35) == 1) {
									for (wp = bbFirst<WayPoints>(); wp != nullptr; wp = bbAfter(wp)) {
										if (Rand(1, 3) == 1) {
											if (EntityDistance(wp->obj, n->Collider) < 6.0f) {
												n->EnemyX = EntityX(wp->obj, 1);
												n->EnemyY = EntityY(wp->obj, 1);
												n->EnemyZ = EntityZ(wp->obj, 1);
												n->PathTimer = 0.0f;
												break;
											}
										}
									}
								}
								n->PathTimer -= FPSfactor; // timer goes down slow
							} else {
								PointEntity(n->Collider, n->obj);
								RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
								n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
								RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

								n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
								TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
								AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);
							}
						}
					}

					if (n->MTFLeader == nullptr && n->SeenTimer < 70 * 30 && n->SeenTimer + FPSfactor >= 2100.0f) {
						if (Rand(2) == 1) {
							PlayMTFSound(LoadTempSound("SFX\\Character\\MTF\\Searching" + bbStr(Rand(1, 6)) + ".ogg"), n);
						}
					}

					// If EntityDistance(n\Collider,Collider)>HideDistance*0.7
					//	TeleportMTFGroup(n)
					// EndIf
				}

				if (n->State2 <= 0.0f && n->State2 + FPSfactor > 0.0f) {
					if (n->MTFLeader == nullptr) {
						DebugLog("targetlost: " + bbStr(n->State2));
						PlayMTFSound(LoadTempSound("SFX\\Character\\MTF\\Targetlost" + bbStr(Rand(1, 3)) + ".ogg"), n);
						if (bbEq(MTF_CameraCheckTimer, 0.0f)) {
							if (Rand(15 - 7 * SelectedDifficulty->aggressiveNPCs) == 1) { // Maybe change this to another chance - ENDSHN
								PlayAnnouncement("SFX\\Character\\MTF\\AnnouncCameraCheck.ogg");
								MTF_CameraCheckTimer = FPSfactor;
							}
						}
					}
					n->State = 0.0f;
				}

				// B3D doesn't do short-circuit evaluation, so this retarded nesting is an optimization
				if (Curr173->Idle < 2.0f) {
					SoundVol173 = Max(Min(Distance(EntityX(Curr173->Collider), EntityZ(Curr173->Collider), Curr173->PrevX, Curr173->PrevZ) * 2.5f, 1.0f), 0.0f);
					if (OtherNPCSeesMeNPC(Curr173, n) | ((SoundVol173 > 0.0f) & (EntityDistance(n->Collider, Curr173->Collider) < 6.0f))) {
						if (EntityVisible(n->Collider, Curr173->Collider) || SoundVol173 > 0.0f) {
							n->State = 2.0f;
							n->EnemyX = EntityX(Curr173->Collider, 1);
							n->EnemyY = EntityY(Curr173->Collider, 1);
							n->EnemyZ = EntityZ(Curr173->Collider, 1);
							n->State2 = 70.0f * 15.0f; // give up after 15 seconds
							DebugLog("173 spotted :" + bbStr(n->State2));
							if (n->Sound != 0) {
								FreeSound_Strict(n->Sound);
								n->Sound = 0;
							}
							n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\173\\Spotted3.ogg");
							PlayMTFSound(n->Sound, n);
							n->State3 = 0.0f;
							n->PathTimer = 0.0f;
							n->PathStatus = 0;
						}
					}
				}

				if (Curr106->State <= 0.0f) {
					if (OtherNPCSeesMeNPC(Curr106, n) | int(EntityDistance(n->Collider, Curr106->Collider) < 3.0f)) {
						if (EntityVisible(n->Collider, Curr106->Collider)) {
							n->State = 4.0f;
							n->EnemyX = EntityX(Curr106->Collider, 1);
							n->EnemyY = EntityY(Curr106->Collider, 1);
							n->EnemyZ = EntityZ(Curr106->Collider, 1);
							n->State2 = 70.0f * 15.0f;
							n->State3 = 0.0f;
							n->PathTimer = 0.0f;
							n->PathStatus = 0;
							n->Target = Curr106;
							DebugLog("106 spotted :" + bbStr(n->State2));
							if (n->MTFLeader == nullptr) {
								if (n->Sound != 0) {
									FreeSound_Strict(n->Sound);
									n->Sound = 0;
								}
								n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\106\\Spotted4.ogg");
								PlayMTFSound(n->Sound, n);
							}
						}
					}
				}

				if (Curr096 != nullptr) {
					if (OtherNPCSeesMeNPC(Curr096, n)) {
						if (EntityVisible(n->Collider, Curr096->Collider)) {
							n->State = 8.0f;
							n->EnemyX = EntityX(Curr096->Collider, 1);
							n->EnemyY = EntityY(Curr096->Collider, 1);
							n->EnemyZ = EntityZ(Curr096->Collider, 1);
							n->State2 = 70.0f * 15.0f;
							n->State3 = 0.0f;
							n->PathTimer = 0.0f;
							n->PathStatus = 0;
							DebugLog("096 spotted :" + bbStr(n->State2));
							if (n->MTFLeader == nullptr) {
								if (n->Sound != 0) {
									FreeSound_Strict(n->Sound);
									n->Sound = 0;
								}
								n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\096\\Spotted" + bbStr(Rand(1, 2)) + ".ogg");
								PlayMTFSound(n->Sound, n);
							}
						}
					}
				}

				for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
					if (n2->NPCtype == NPCtype049) {
						if (OtherNPCSeesMeNPC(n2, n)) {
							if (EntityVisible(n->Collider, n2->Collider)) {
								n->State = 4.0f;
								n->EnemyX = EntityX(n2->Collider, 1);
								n->EnemyY = EntityY(n2->Collider, 1);
								n->EnemyZ = EntityZ(n2->Collider, 1);
								n->State2 = 70.0f * 15.0f;
								n->State3 = 0.0f;
								n->PathTimer = 0.0f;
								n->PathStatus = 0;
								n->Target = n2;
								DebugLog("049 spotted :" + bbStr(n->State2));
								if (n->Sound != 0) {
									FreeSound_Strict(n->Sound);
									n->Sound = 0;
								}
								n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\049\\Spotted" + bbStr(Rand(1, 5)) + ".ogg");
								PlayMTFSound(n->Sound, n);
								break;
							}
						}
					} else if (n2->NPCtype == NPCtypeZombie && n2->IsDead == 0) {
						if (OtherNPCSeesMeNPC(n2, n)) {
							if (EntityVisible(n->Collider, n2->Collider)) {
								n->State = 9.0f;
								n->EnemyX = EntityX(n2->Collider, 1);
								n->EnemyY = EntityY(n2->Collider, 1);
								n->EnemyZ = EntityZ(n2->Collider, 1);
								n->State2 = 70.0f * 15.0f;
								n->State3 = 0.0f;
								n->PathTimer = 0.0f;
								n->PathStatus = 0;
								n->Target = n2;
								n->Reload = 350.0f;
								DebugLog("049-2 spotted :" + bbStr(n->State2));
								// If n\MTFLeader=Null
								if (n->Sound != 0) {
									FreeSound_Strict(n->Sound);
									n->Sound = 0;
								}
								n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\049\\Player0492_1.ogg");
								PlayMTFSound(n->Sound, n);
								// EndIf
								break;
							}
						}
					}
				}

				// DebugLog Distance(EntityX(n\Collider,True),EntityZ(n\Collider,True),n\EnemyX,n\EnemyZ)

				break;
			}
			case 2: { // searching for/looking at 173
				if (bbEq(Curr173->Idle, 2.0f)) {
					n->State = 0.0f;
				} else {
					for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
						if (n2 != n) {
							if (n2->NPCtype == NPCtypeMTF) {
								n2->State = 2.0f;
							}
						}
					}

					float curr173Dist = Distance(EntityX(n->Collider, 1), EntityZ(n->Collider, 1), EntityX(Curr173->Collider, 1), EntityZ(Curr173->Collider, 1));

					if (curr173Dist < 5.0f) {
						if (bbNe(Curr173->Idle, 2.0f)) Curr173->Idle = 1.0f;
						n->State2 = 70.0f * 15.0f;
						n->PathTimer = 0.0f;
						float tempDist = 1.0f;
						if (n->MTFLeader != nullptr) tempDist = 2.0f;
						if (curr173Dist < tempDist) {
							if (n->MTFLeader == nullptr) {
								n->State3 += FPSfactor;
								DebugLog("CONTAINING 173: " + bbStr(n->State3));
								// If n\State3>=70.0*10.0 Then
								if (n->State3 >= 70.0f * 15.0f) {
									Curr173->Idle = 2.0f;
									if (n->MTFLeader == nullptr) Curr173->Target = n;
									if (n->Sound != 0) {
										FreeSound_Strict(n->Sound);
										n->Sound = 0;
									}
									n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\173\\Box" + bbStr(Rand(1, 3)) + ".ogg");
									PlayMTFSound(n->Sound, n);
								}
							}
							PositionEntity(n->obj, EntityX(Curr173->Collider, 1), EntityY(Curr173->Collider, 1), EntityZ(Curr173->Collider, 1), 1);
							PointEntity(n->Collider, n->obj);
							RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
							n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
							FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
							RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
						} else {
							PositionEntity(n->obj, EntityX(Curr173->Collider, 1), EntityY(Curr173->Collider, 1), EntityZ(Curr173->Collider, 1), 1);
							PointEntity(n->Collider, n->obj);
							RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
							n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
							RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

							n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
							TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
							AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);
						}
					} else {
						if (bbNe(Curr173->Idle, 2.0f)) Curr173->Idle = 0.0f;
						if (n->PathTimer <= 0.0f) { // update path
							n->PathStatus = FindPath(n, EntityX(Curr173->Collider, 1), EntityY(Curr173->Collider, 1) + 0.1f, EntityZ(Curr173->Collider, 1));
							n->PathTimer = 70.0f * Rnd(6.0f, 10.0f); // search again after 6 seconds
						} else if (n->PathTimer <= 70.0f * 2.5f) {
							n->PathTimer -= FPSfactor;
							n->CurrSpeed = 0.0f;
							if (Rand(1, 35) == 1) {
								RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
							}
							FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
							n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
							RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
						} else {
							if (n->PathStatus == 2) {
								n->PathTimer -= FPSfactor * 2.0f; // timer goes down fast
								n->CurrSpeed = 0.0f;
								if (Rand(1, 35) == 1) {
									RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
								}
								FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
								n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
								RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
							} else if (n->PathStatus == 1) {
								if (n->Path[n->PathLocation] == nullptr) {
									if (n->PathLocation > 19) {
										n->PathLocation = 0;
										n->PathStatus = 0;
									} else {
										n->PathLocation++;
									}
								} else {
									prevDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

									PointEntity(n->Collider, n->Path[n->PathLocation]->obj);
									RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
									n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
									RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

									n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);

									TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
									AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);

									newDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

									if (newDist < 1.0f && n->Path[n->PathLocation]->door != nullptr) {
										// open the door and make it automatically close after 5 seconds
										if (!n->Path[n->PathLocation]->door->open) {
											sound = 0;
											if (n->Path[n->PathLocation]->door->dir == 1) {
												sound = 0;
											} else {
												sound = Rand(0, 2);
											}
											PlaySound2(OpenDoorSFX(n->Path[n->PathLocation]->door->dir, sound), Camera, n->Path[n->PathLocation]->door->obj);
											PlayMTFSound(MTFSFX(5), n);
										}
										n->Path[n->PathLocation]->door->open = 1;
										if (n->Path[n->PathLocation]->door->MTFClose) {
											n->Path[n->PathLocation]->door->timerstate = 70.0f * 5.0f;
										}
									}

									if (newDist < 0.2f || (prevDist < newDist && prevDist < 1.0f)) {
										n->PathLocation++;
									}
								}
								n->PathTimer -= FPSfactor; // timer goes down slow
							} else {
								n->PathTimer -= FPSfactor * 2.0f; // timer goes down fast
								n->CurrSpeed = 0.0f;
								if (Rand(1, 35) == 1) {
									RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
								}
								FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
								n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
								RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
							}
						}
					}
				}
				break;
			}
			case 3: { // following a path

				n->Angle = CurveValue(0.0f, n->Angle, 40.0f);

				if (n->PathStatus == 2) {
					n->State = 5.0f;
					n->CurrSpeed = 0.0f;
				} else if (n->PathStatus == 1) {
					if (n->Path[n->PathLocation] == nullptr) {
						if (n->PathLocation > 19) {
							n->PathLocation = 0;
							n->PathStatus = 0;
							if (n->LastSeen > 0) n->State = 5.0f;
						} else {
							n->PathLocation++;
						}
					} else {
						if (n->Path[n->PathLocation]->door != nullptr) {
							if (n->Path[n->PathLocation]->door->open == 0) {
								n->Path[n->PathLocation]->door->open = 1;
								n->Path[n->PathLocation]->door->timerstate = 8.0f * 70.0f;
								PlayMTFSound(MTFSFX(5), n);
							}
						}

						if (dist < HideDistance * 0.7f) {
							dist2 = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

							// If Rand(5)=1 Then
							//	For n2.NPCs = Each NPCs
							//		If n2\NPCtype = n\NPCtype And n2<>n Then
							//			If EntityDistance(n\Collider, n2\Collider)<2 Then
							//				n\Idle = 150
							//			EndIf
							//		EndIf
							//	Next
							// EndIf

							PointEntity(n->obj, n->Path[n->PathLocation]->obj);

							RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 10.0f), 0.0f);
							if (bbEq(n->Idle, 0.0f)) {
								n->CurrSpeed = CurveValue(n->Speed * Max(Min(dist2, 1.0f), 0.1f), n->CurrSpeed, 20.0f);
								MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

								// If dist2 < (0.25+((n\Path[Min(n\PathLocation+1,19)]=Null)*0.3 * (n\ID Mod 3))) Then
								if (EntityDistance(n->Collider, n->Path[n->PathLocation]->obj) < 0.5f) {
									n->PathLocation++;
								}
							}
						} else {
							if (Rand(20) == 1) {
								PositionEntity(n->Collider, EntityX(n->Path[n->PathLocation]->obj, 1), EntityY(n->Path[n->PathLocation]->obj, 1) + 0.25f, EntityZ(n->Path[n->PathLocation]->obj, 1), 1);
								n->PathLocation++;
								ResetEntity(n->Collider);
							}
						}
					}
				} else {
					n->CurrSpeed = 0.0f;
					n->State = 5.0f;
				}

				if (bbEq(n->Idle, 0.0f) && n->PathStatus == 1) {
					if (dist < HideDistance) {
						if (n->Frame > 959.0f) {
							AnimateNPC(n, 1376.0f, 1383.0f, 0.2f, 0);
							if (n->Frame > 1382.9f) n->Frame = 488.0f;
						} else {
							AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 30.0f);
						}
					}
				} else {
					if (dist < HideDistance) {
						if (n->LastSeen > 0) {
							AnimateNPC(n, 78.0f, 312.0f, 0.2f, 1);
						} else {
							if (n->Frame < 962.0f) {
								if (n->Frame > 487.0f) n->Frame = 463.0f;
								AnimateNPC(n, 463.0f, 487.0f, 0.3f, 0);
								if (n->Frame > 486.9f) n->Frame = 962.0f;
							} else {
								AnimateNPC(n, 962.0f, 1259.0f, 0.3f);
							}
						}
					}

					n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 20.0f);
				}

				n->Angle = EntityYaw(n->Collider);
				break;
			}
			case 4: { // SCP-106/049 detected
				n->Speed = 0.03f;
				n->State2 -= FPSfactor;
				if (n->State2 > 0.0f) {
					if (OtherNPCSeesMeNPC(n->Target, n)) {
						n->State2 = 1050.0f;
					}

					if (EntityDistance(n->Target->Collider, n->Collider) > HideDistance) {
						if (n->State2 > 70.0f) {
							n->State2 = 70.0f;
						}
					}

					if (EntityDistance(n->Target->Collider, n->Collider) < 3.0f && n->State3 >= 0.0f) {
						n->State3 = 350.0f;
					}

					if (n->State3 > 0.0f) {
						n->PathStatus = 0;
						n->PathLocation = 0;
						n->Speed = 0.02f;
						PointEntity(n->Collider, n->Target->Collider);
						RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
						n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
						RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
						n->CurrSpeed = CurveValue(-n->Speed, n->CurrSpeed, 20.0f);
						TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
						AnimateNPC(n, 522.0f, 488.0f, n->CurrSpeed * 26.0f);

						n->PathTimer = 1.0f;

						n->State3 = Max(n->State3 - FPSfactor, 0.0f);

						HideEntity(n->Collider);
						TurnEntity(n->Collider, 0.0f, 180.0f, 0.0f);
						EntityPick(n->Collider, 1.0f);
						if (PickedEntity() != 0) {
							n->State3 = -140.0f;
						}
						ShowEntity(n->Collider);
						TurnEntity(n->Collider, 0.0f, 180.0f, 0.0f);
					} else if (n->State3 < 0.0f) {
						n->State3 = Min(n->State3 + FPSfactor, 0.0f);
					}

					if (n->PathTimer <= 0.0f) {
						if (n->MTFLeader != nullptr) {
							n->PathStatus = FindPath(n, EntityX(n->MTFLeader->Collider, 1), EntityY(n->MTFLeader->Collider, 1) + 0.1f, EntityZ(n->MTFLeader->Collider, 1));
						} else {
							for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
								if (((bbAbs(r->x - EntityX(n->Collider, 1)) > 12.0f) | (bbAbs(r->z - EntityZ(n->Collider, 1)) > 12.0f)) & int(Rand(1, bbInt(Max(float(4 - bbInt(bbAbs(r->z - EntityZ(n->Collider, 1) / 8.0f))), 2.0f))) == 1)) {
									if (EntityDistance(r->obj, n->Target->Collider) > 6.0f) {
										x = r->x;
										y = 0.1f;
										z = r->z;
										DebugLog(r->RoomTemplate->Name);
										break;
									}
								}
							}
							n->PathStatus = FindPath(n, x, y, z);
						}
						if (n->PathStatus == 1) {
							while (n->Path[n->PathLocation] == nullptr) {
								if (n->PathLocation > 19) break;
								n->PathLocation++;
							}
							if (n->PathLocation < 19) {
								if (n->Path[n->PathLocation] != nullptr && n->Path[n->PathLocation + 1] != nullptr) {
									if (n->Path[n->PathLocation]->door == nullptr) {
										if (bbAbs(DeltaYaw(n->Collider, n->Path[n->PathLocation]->obj)) > bbAbs(DeltaYaw(n->Collider, n->Path[n->PathLocation + 1]->obj))) {
											n->PathLocation++;
										}
									}
								}
							}
						}
						n->PathTimer = 700.0f;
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
								prevDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

								PointEntity(n->Collider, n->Path[n->PathLocation]->obj);
								RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
								n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
								RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

								n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
								TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
								AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f); // Placeholder (until running animation has been implemented)

								newDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

								if (newDist < 2.0f && n->Path[n->PathLocation]->door != nullptr) {
									if (!n->Path[n->PathLocation]->door->open) {
										sound = 0;
										if (n->Path[n->PathLocation]->door->dir == 1) {
											sound = 0;
										} else {
											sound = Rand(0, 2);
										}
										PlaySound2(OpenDoorSFX(n->Path[n->PathLocation]->door->dir, sound), Camera, n->Path[n->PathLocation]->door->obj);
										PlayMTFSound(MTFSFX(5), n);
									}
									n->Path[n->PathLocation]->door->open = 1;
									if (n->Path[n->PathLocation]->door->MTFClose) {
										n->Path[n->PathLocation]->door->timerstate = 70.0f * 5.0f;
									}
								}

								if (newDist < 0.2f || (prevDist < newDist && prevDist < 1.0f)) {
									n->PathLocation++;
								}
							}
							n->PathTimer -= FPSfactor;
						} else {
							n->PathTimer = 0.0f;
						}
					}
				} else {
					n->State = 0.0f;
				}
				break;
			}
			case 5: { // looking at some other target than the player
				target = CreatePivot();
				PositionEntity(target, n->EnemyX, n->EnemyY, n->EnemyZ, 1);

				if (dist < HideDistance) {
					AnimateNPC(n, 346.0f, 351.0f, 0.2f, 0);
				}

				if ((bbAbs(EntityX(target) - EntityX(n->Collider)) < 55.0f) & (bbAbs(EntityZ(target) - EntityZ(n->Collider)) < 55.0f) & int(bbAbs(EntityY(target) - EntityY(n->Collider)) < 20.0f)) {
					PointEntity(n->obj, target);
					RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 30.0f), 0.0f, 1);

					if (bbEq(n->PathTimer, 0.0f)) {
						n->PathStatus = EntityVisible(n->Collider, target);
						n->PathTimer = float(Rand(100, 200));
					} else {
						n->PathTimer = Min(n->PathTimer - FPSfactor, 0.0f);
					}

					if (n->PathStatus == 1 && n->Reload <= 0.0f) {
						dist = Distance(EntityX(target), EntityZ(target), EntityX(n->Collider), EntityZ(n->Collider));

						// If dist<20.0 Then
						//	pvt = CreatePivot()
						//
						//	PositionEntity pvt, EntityX(n\obj),EntityY(n\obj), EntityZ(n\obj)
						//	RotateEntity pvt, EntityPitch(n\Collider), EntityYaw(n\Collider),0
						//	MoveEntity (pvt,0.8*0.079, 10.75*0.079, 6.9*0.079)
						//
						//	If WrapAngle(EntityYaw(pvt)-EntityYaw(n\Collider))<5 Then
						//		PlaySound2(GunshotSFX, Camera, n\Collider, 20)
						//		p.Particles = CreateParticle(EntityX(n\obj, True), EntityY(n\obj, True), EntityZ(n\obj, True), 1, 0.2, 0.0, 5)
						//		PositionEntity(p\pvt, EntityX(pvt), EntityY(pvt), EntityZ(pvt))
						//
						//		n\Reload = 7
						//	EndIf
						//
						//	FreeEntity pvt
						// EndIf
					}
				}

				FreeEntity(target);

				n->Angle = EntityYaw(n->Collider);
				break;
			}
			case 6: { // seeing the player as a 049-2 instance

				PointEntity(n->obj, Collider);
				RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);
				n->Angle = EntityYaw(n->Collider);

				AnimateNPC(n, 346.0f, 351.0f, 0.2f, 0);

				if (n->Reload <= 0.0f && bbEq(KillTimer, 0.0f)) {
					if (EntityVisible(n->Collider, Collider)) {
						// angle# = WrapAngle(angle - EntityYaw(n\Collider))
						// If angle < 5 Or angle > 355 Then
						if (bbAbs(DeltaYaw(n->Collider, Collider)) < 50.0f) {
							// prev% = KillTimer

							PlaySound2(GunshotSFX, Camera, n->Collider, 15.0f);

							pvt = CreatePivot();

							RotateEntity(pvt, EntityPitch(n->Collider), EntityYaw(n->Collider), 0.0f, 1);
							PositionEntity(pvt, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));
							MoveEntity(pvt, 0.8f * 0.079f, 10.75f * 0.079f, 6.9f * 0.079f);

							Shoot(EntityX(pvt), EntityY(pvt), EntityZ(pvt), 0.9f, 0);
							n->Reload = 7.0f;

							FreeEntity(pvt);

							// If prev => 0 And KillTimer < 0 Then
							// DeathMSG="Subject D-9341. Terminated by Nine-Tailed Fox."
							// If n\MTFLeader = Null Then PlayMTFSound(LoadTempSound("SFX\Character\MTF\049\Player0492_2.ogg"),n)
							// EndIf
						}
					}
				}

				break;
			}
			case 7: { // just shooting
				AnimateNPC(n, 346.0f, 351.0f, 0.2f, 0);

				RotateEntity(n->Collider, 0.0f, CurveAngle(n->State2, EntityYaw(n->Collider), 20.0f), 0.0f);
				n->Angle = EntityYaw(n->Collider);

				if (n->Reload <= 0.0f) {
					LightVolume = TempLightVolume * 1.2f;
					PlaySound2(GunshotSFX, Camera, n->Collider, 20.0f);

					pvt = CreatePivot();

					RotateEntity(pvt, EntityPitch(n->Collider), EntityYaw(n->Collider), 0.0f, 1);
					PositionEntity(pvt, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));
					MoveEntity(pvt, 0.8f * 0.079f, 10.75f * 0.079f, 6.9f * 0.079f);

					p = CreateParticle(EntityX(pvt), EntityY(pvt), EntityZ(pvt), 1, Rnd(0.08f, 0.1f), 0.0f, 5);
					TurnEntity(p->obj, 0.0f, 0.0f, Rnd(360.0f));
					p->Achange = -0.15f;

					FreeEntity(pvt);
					n->Reload = 7.0f;
				}
				break;
			}
			case 8: { // SCP-096 spotted
				n->Speed = 0.015f;
				n->BoneToManipulate = "head";
				n->ManipulateBone = 1;
				n->ManipulationType = 2;
				if (n->PathTimer <= 0.0f) { // update path
					if (n->MTFLeader != nullptr) { // i'll follow the leader
						n->PathStatus = FindPath(n, EntityX(n->MTFLeader->Collider, 1), EntityY(n->MTFLeader->Collider, 1) + 0.1f, EntityZ(n->MTFLeader->Collider, 1)); // whatever you say boss
					} else { // i am the leader
						for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
							if (((bbAbs(r->x - EntityX(n->Collider, 1)) > 12.0f) | (bbAbs(r->z - EntityZ(n->Collider, 1)) > 12.0f)) & int(Rand(1, bbInt(Max(float(4 - bbInt(bbAbs(r->z - EntityZ(n->Collider, 1) / 8.0f))), 2.0f))) == 1)) {
								x = r->x;
								y = 0.1f;
								z = r->z;
								DebugLog(r->RoomTemplate->Name);
								break;
							}
						}
						n->PathStatus = FindPath(n, x, y, z); // we're going to this room for no particular reason
					}
					if (n->PathStatus == 1) {
						while (n->Path[n->PathLocation] == nullptr) {
							if (n->PathLocation > 19) break;
							n->PathLocation++;
						}
						if (n->PathLocation < 19) {
							if (n->Path[n->PathLocation] != nullptr && n->Path[n->PathLocation + 1] != nullptr) {
								if (n->Path[n->PathLocation]->door == nullptr) {
									if (bbAbs(DeltaYaw(n->Collider, n->Path[n->PathLocation]->obj)) > bbAbs(DeltaYaw(n->Collider, n->Path[n->PathLocation + 1]->obj))) {
										n->PathLocation++;
									}
								}
							}
						}
					}
					n->PathTimer = 70.0f * Rnd(6.0f, 10.0f); // search again after 6-10 seconds
				} else if (n->PathTimer <= 70.0f * 2.5f && n->MTFLeader == nullptr) {
					n->PathTimer -= FPSfactor;
					n->CurrSpeed = 0.0f;
					// If Rand(1,35)=1 Then
					//	RotateEntity n\Collider,0.0,Rnd(360.0),0.0,True
					// EndIf
					FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
					n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
					RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
				} else {
					if (n->PathStatus == 2) {
						n->PathTimer -= FPSfactor * 2.0f; // timer goes down fast
						n->CurrSpeed = 0.0f;
						// If Rand(1,35)=1 Then
						//	RotateEntity n\Collider,0.0,Rnd(360.0),0.0,True
						// EndIf
						FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
						n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
						RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
					} else if (n->PathStatus == 1) {
						if (n->Path[n->PathLocation] == nullptr) {
							if (n->PathLocation > 19) {
								n->PathLocation = 0;
								n->PathStatus = 0;
							} else {
								n->PathLocation++;
							}
						} else {
							prevDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

							PointEntity(n->Collider, n->Path[n->PathLocation]->obj);
							RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
							n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
							RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

							n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
							// MoveEntity n\Collider, 0, 0, n\CurrSpeed * FPSfactor
							TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
							AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);

							newDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

							if (newDist < 1.0f && n->Path[n->PathLocation]->door != nullptr) {
								// open the door and make it automatically close after 5 seconds
								if (!n->Path[n->PathLocation]->door->open) {
									sound = 0;
									if (n->Path[n->PathLocation]->door->dir == 1) {
										sound = 0;
									} else {
										sound = Rand(0, 2);
									}
									PlaySound2(OpenDoorSFX(n->Path[n->PathLocation]->door->dir, sound), Camera, n->Path[n->PathLocation]->door->obj);
									PlayMTFSound(MTFSFX(5), n);
								}
								n->Path[n->PathLocation]->door->open = 1;
								if (n->Path[n->PathLocation]->door->MTFClose) {
									n->Path[n->PathLocation]->door->timerstate = 70.0f * 5.0f;
								}
							}

							if (newDist < 0.2f || (prevDist < newDist && prevDist < 1.0f)) {
								n->PathLocation++;
							}
						}
						n->PathTimer -= FPSfactor; // timer goes down slow
					} else {
						n->PathTimer -= FPSfactor * 2.0f; // timer goes down fast
						if (n->MTFLeader == nullptr) {
							// If Rand(1,35)=1 Then
							//	RotateEntity n\Collider,0.0,Rnd(360.0),0.0,True
							// EndIf
							FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
							n->CurrSpeed = 0.0f;
						} else if (EntityDistance(n->Collider, n->MTFLeader->Collider) > 1.0f) {
							PointEntity(n->Collider, n->MTFLeader->Collider);
							RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);

							n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
							TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
							AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);
						} else {
							// If Rand(1,35)=1 Then
							//	RotateEntity n\Collider,0.0,Rnd(360.0),0.0,True
							// EndIf
							FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
							n->CurrSpeed = 0.0f;
						}
						n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
						RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
					}
				}

				if (!EntityVisible(n->Collider, Curr096->Collider) | (EntityDistance(n->Collider, Curr096->Collider) > 6.0f)) {
					n->State = 0.0f;
				}
				break;
			}
			case 9: { // SCP-049-2/008 spotted
				if (EntityVisible(n->Collider, n->Target->Collider)) {
					PointEntity(n->obj, n->Target->Collider);
					RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);
					n->Angle = EntityYaw(n->Collider);

					if (EntityDistance(n->Target->Collider, n->Collider) < 1.3f) {
						n->State3 = 140.0f;
					}

					if (n->State3 > 0.0f) {
						n->PathStatus = 0;
						n->PathLocation = 0;
						n->Speed = 0.02f;
						n->CurrSpeed = CurveValue(-n->Speed, n->CurrSpeed, 20.0f);
						TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
						AnimateNPC(n, 522.0f, 488.0f, n->CurrSpeed * 26.0f);

						n->PathTimer = 1.0f;

						n->State3 = Max(n->State3 - FPSfactor, 0.0f);
					} else {
						n->State3 = 0.0f;
						AnimateNPC(n, 346.0f, 351.0f, 0.2f, 0);
					}
					if (n->Reload <= 0.0f && n->Target->IsDead == 0) {
						// angle# = WrapAngle(angle - EntityYaw(n\Collider))
						// If angle < 5 Or angle > 355 Then
						if (bbAbs(DeltaYaw(n->Collider, n->Target->Collider)) < 50.0f) {
							// prev% = KillTimer

							PlaySound2(GunshotSFX, Camera, n->Collider, 15.0f);

							pvt = CreatePivot();

							RotateEntity(pvt, EntityPitch(n->Collider), EntityYaw(n->Collider), 0.0f, 1);
							PositionEntity(pvt, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));
							MoveEntity(pvt, 0.8f * 0.079f, 10.75f * 0.079f, 6.9f * 0.079f);

							p = CreateParticle(EntityX(pvt), EntityY(pvt), EntityZ(pvt), 1, Rnd(0.08f, 0.1f), 0.0f, 5);
							TurnEntity(p->obj, 0.0f, 0.0f, Rnd(360.0f));
							p->Achange = -0.15f;
							if (n->Target->HP > 0) {
								n->Target->HP = bbInt(Max(float(n->Target->HP - Rand(5, 10)), 0.0f));
							} else {
								if (!n->Target->IsDead) {
									if (n->Sound != 0) {
										FreeSound_Strict(n->Sound);
										n->Sound = 0;
									}
									if (n->Target->NPCtype == NPCtypeZombie) {
										n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\049\\Player0492_2.ogg");
										PlayMTFSound(n->Sound, n);
									} else {
										// Still needs to be added! (for 008)
									}
								}
								SetNPCFrame(n->Target, 133.0f);
								n->Target->IsDead = 1;
								n->Target = nullptr;
								n->State = 0.0f;
								return;
							}
							n->Reload = 7.0f;

							FreeEntity(pvt);
						}
					}
					n->PathStatus = 0;
				} else {
					if (n->PathTimer <= 0.0f) {
						n->PathStatus = FindPath(n, EntityX(n->Target->Collider), EntityY(n->Target->Collider), EntityZ(n->Target->Collider));
						if (n->PathStatus == 1) {
							while (n->Path[n->PathLocation] == nullptr) {
								if (n->PathLocation > 19) break;
								n->PathLocation++;
							}
							if (n->PathLocation < 19) {
								if (n->Path[n->PathLocation] != nullptr && n->Path[n->PathLocation + 1] != nullptr) {
									if (n->Path[n->PathLocation]->door == nullptr) {
										if (bbAbs(DeltaYaw(n->Collider, n->Path[n->PathLocation]->obj)) > bbAbs(DeltaYaw(n->Collider, n->Path[n->PathLocation + 1]->obj))) {
											n->PathLocation++;
										}
									}
								}
							}
						}
						n->PathTimer = 700.0f;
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
								prevDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

								PointEntity(n->Collider, n->Path[n->PathLocation]->obj);
								RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
								n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
								RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

								n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
								TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
								AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);

								newDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

								if (newDist < 1.0f && n->Path[n->PathLocation]->door != nullptr) {
									if (!n->Path[n->PathLocation]->door->open) {
										sound = 0;
										if (n->Path[n->PathLocation]->door->dir == 1) {
											sound = 0;
										} else {
											sound = Rand(0, 2);
										}
										PlaySound2(OpenDoorSFX(n->Path[n->PathLocation]->door->dir, sound), Camera, n->Path[n->PathLocation]->door->obj);
										PlayMTFSound(MTFSFX(5), n);
									}
									n->Path[n->PathLocation]->door->open = 1;
									if (n->Path[n->PathLocation]->door->MTFClose) {
										n->Path[n->PathLocation]->door->timerstate = 70.0f * 5.0f;
									}
								}

								if (newDist < 0.2f || (prevDist < newDist && prevDist < 1.0f)) {
									n->PathLocation++;
								}
							}
							n->PathTimer -= FPSfactor;
						} else {
							n->PathTimer = 0.0f;
						}
					}
				}

				if (n->Target->IsDead == 1) {
					n->Target = nullptr;
					n->State = 0.0f;
				}

				break;
			}
		}

		if (n->CurrSpeed > 0.01f) {
			if (prevFrame > 500.0f && n->Frame < 495.0f) {
				float tmp_ = Rnd(0.5f, 0.7f);
				PlaySound2(StepSFX(2, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp_);
			} else if (prevFrame < 505.0f && n->Frame >= 505.0f) {
				float tmp2 = Rnd(0.5f, 0.7f);
				PlaySound2(StepSFX(2, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp2);
			}
		}

		if (NoTarget & int(bbEq(n->State, 1.0f))) n->State = 0.0f;

		if (bbNe(n->State, 3.0f) && bbNe(n->State, 5.0f) && bbNe(n->State, 6.0f) && bbNe(n->State, 7.0f)) {
			if (n->MTFLeader != nullptr) {
				if (EntityDistance(n->Collider, n->MTFLeader->Collider) < 0.7f) {
					PointEntity(n->Collider, n->MTFLeader->Collider);
					RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
					n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);

					TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) - 45.0f) * 0.01f * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) - 45.0f) * 0.01f * FPSfactor, 1);
				}
			} else {
				for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
					if (n2 != n && n2->IsDead == 0) {
						if (bbAbs(DeltaYaw(n->Collider, n2->Collider)) < 80.0f) {
							if (EntityDistance(n->Collider, n2->Collider) < 0.7f) {
								TranslateEntity(n2->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * 0.01f * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * 0.01f * FPSfactor, 1);
							}
						}
					}
				}
			}
		}

		// teleport back to the facility if fell through the floor
		if (bbNe(n->State, 6.0f) && bbNe(n->State, 7.0f)) {
			if (EntityY(n->Collider) < -10.0f) {
				TeleportCloser(n);
			}
		}

		RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

		PositionEntity(n->obj, EntityX(n->Collider, 1), EntityY(n->Collider, 1) - 0.15f, EntityZ(n->Collider, 1), 1);
	}
}

void PlayMTFSound(int sound, bbRef<NPCs> n) {
	if (n != nullptr) {
		n->SoundChn = PlaySound2(sound, Camera, n->Collider, 8.0f);
	}

	if (SelectedItem != nullptr) {
		if (bbEq(SelectedItem->state2, 3.0f) && SelectedItem->state > 0.0f) {
			if (SelectedItem->itemtemplate->tempname == "radio" || SelectedItem->itemtemplate->tempname == "fineradio" || SelectedItem->itemtemplate->tempname == "18vradio") {
				if ((sound != MTFSFX(5)) | !ChannelPlaying(RadioCHN(3))) {
					if (RadioCHN(3) != 0) StopChannel(RadioCHN(3));
					RadioCHN(3) = PlaySound_Strict(sound);
				}
			}
		}
	}
}

int UpdateMTF() {
	if (PlayerRoom->RoomTemplate->Name == "gateaentrance") return 0;

	bbRef<Rooms> r;
	bbRef<NPCs> n;
	float dist = 0.0f;
	int i = 0;

	// mtf ei viela spawnannut, spawnataan jos pelaaja menee tarpeeksi lahelle gate b:ta
	if (bbEq(MTFtimer, 0.0f)) {
		if (Rand(30) == 1 && PlayerRoom->RoomTemplate->Name != "dimension1499") {
			bbRef<Rooms> entrance = nullptr;
			for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
				if (Lower(r->RoomTemplate->Name) == "gateaentrance") {
					entrance = r;
					break;
				}
			}

			if (entrance != nullptr) {
				if (bbAbs(EntityZ(entrance->obj) - EntityZ(Collider)) < 30.0f) {
					// If PlayerRoom\RoomTemplate\Name<>"room860" And PlayerRoom\RoomTemplate\Name<>"pocketdimension" Then
					if (PlayerInReachableRoom()) {
						// PlaySound_Strict LoadTempSound("SFX\Character\MTF\Announc.ogg")
						PlayAnnouncement("SFX\\Character\\MTF\\Announc.ogg");
					}

					MTFtimer = FPSfactor;
					bbRef<NPCs> leader;
					for (i = 0; i <= 2; i++) {
						n = CreateNPC(NPCtypeMTF, EntityX(entrance->obj) + 0.3f * float(i - 1), 1.0f, EntityZ(entrance->obj) + 8.0f);

						if (i == 0) {
							leader = n;
						} else {
							n->MTFLeader = leader;
						}

						n->PrevX = float(i);
					}
				}
			}
		}
	} else {
		if (MTFtimer <= 8400.0f) { // 70*120
			MTFtimer += FPSfactor;
		} else if (MTFtimer > 8400.0f && MTFtimer < 10000.0f) {
			if (PlayerInReachableRoom()) {
				PlayAnnouncement("SFX\\Character\\MTF\\AnnouncAfter1.ogg");
			}
			MTFtimer = 10000.0f;
		} else if (MTFtimer >= 10000.0f && MTFtimer <= 18400.0f) { // 70*120
			MTFtimer += FPSfactor;
		} else if (MTFtimer > 18400.0f && MTFtimer < 20000.0f) {
			if (PlayerInReachableRoom()) {
				PlayAnnouncement("SFX\\Character\\MTF\\AnnouncAfter2.ogg");
			}
			MTFtimer = 20000.0f;
		} else if (MTFtimer >= 20000.0f && MTFtimer <= 24200.0f) { // 70*120
			MTFtimer += FPSfactor;
		} else if (MTFtimer > 24200.0f && MTFtimer < 25000.0f) {
			if (PlayerInReachableRoom()) {
				// If the player has an SCP in their inventory play special voice line.
				for (i = 0; i <= MaxItemAmount - 1; i++) {
					if (Inventory(i) != nullptr) {
						if ((Left(Inventory(i)->itemtemplate->name, 4) == "SCP-") & (Left(Inventory(i)->itemtemplate->name, 7) != "SCP-035") & int(Left(Inventory(i)->itemtemplate->name, 7) != "SCP-093")) {
							PlayAnnouncement("SFX\\Character\\MTF\\ThreatAnnouncPossession.ogg");
							MTFtimer = 25000.0f;
							return 0;
							break;
						}
					}
				}

				PlayAnnouncement("SFX\\Character\\MTF\\ThreatAnnounc" + bbStr(Rand(1, 3)) + ".ogg");
			}
			MTFtimer = 25000.0f;

		} else if (MTFtimer >= 25000.0f && MTFtimer <= 29200.0f) { // 70*120
			MTFtimer += FPSfactor;
		} else if (MTFtimer > 29200.0f && MTFtimer < 30000.0f) {
			if (PlayerInReachableRoom()) {
				PlayAnnouncement("SFX\\Character\\MTF\\ThreatAnnouncFinal.ogg");
			}
			MTFtimer = 30000.0f;
		}
	}

	return 0;
}
