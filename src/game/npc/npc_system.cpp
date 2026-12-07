// Machine-translated from NPCs.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

bbRef<Npc> CreateNPC(int NPCtype, float x, float y, float z) {
	Game &g = game();
	NpcCreateScratch s;
	bbRef<Room> &r = s.r;
	int &tex = s.tex;
	int &BLEND_ADD = s.BLEND_ADD;
	bbRef<Npc> n = bbNew<Npc>();
	bbRef<Npc> &n2 = s.n2;
	float &temp = s.temp;
	int &i = s.i;
	int diff1 = 0, bump1 = 0, spec1 = 0;
	int sf = 0, b = 0, t1 = 0;

	n->NPCtype = NPCtype;
	n->GravityMult = 1.0f;
	n->MaxGravity = 0.2f;
	n->CollRadius = 0.2f;
	n->FallingPickDistance = 10.0f;
	if (core::coverage::on()) core::coverage::hit("npc_create", bbStr(NPCtype));
	if (const NpcType *type = findNpcType(g.reg.npcTypes, NpcKind(NPCtype)); type != nullptr && type->create) {
		type->create(n, g, s);
	}

	PositionEntity(n->Collider, x, y, z, 1);
	PositionEntity(n->obj, x, y, z, 1);

	ResetEntity(n->Collider);

	n->ID = 0;
	n->ID = FindFreeNPCID();

	DebugLog("Created NPC " + n->NVName + " (ID: " + bbStr(n->ID) + ")");

	NPCSpeedChange(n);

	return n;
}

void RemoveNPC(bbRef<Npc> n) {
	if (n == nullptr) return;

	if (n->obj2 != 0) {
		FreeEntity(n->obj2);
		n->obj2 = 0;
	}
	if (n->obj3 != 0) {
		FreeEntity(n->obj3);
		n->obj3 = 0;
	}
	if (n->obj4 != 0) {
		FreeEntity(n->obj4);
		n->obj4 = 0;
	}

	if (!n->SoundChn_IsStream) {
		if (int(n->SoundChn != 0) & ChannelPlaying(n->SoundChn)) {
			StopChannel(n->SoundChn);
		}
	} else {
		if (n->SoundChn != 0) {
			StopStream_Strict(n->SoundChn);
		}
	}

	if (!n->SoundChn2_IsStream) {
		if (int(n->SoundChn2 != 0) & ChannelPlaying(n->SoundChn2)) {
			StopChannel(n->SoundChn2);
		}
	} else {
		if (n->SoundChn2 != 0) {
			StopStream_Strict(n->SoundChn2);
		}
	}

	if (n->Sound != 0) FreeSound_Strict(n->Sound);
	if (n->Sound2 != 0) FreeSound_Strict(n->Sound2);

	FreeEntity(n->obj);
	n->obj = 0;
	FreeEntity(n->Collider);
	n->Collider = 0;

	bbDelete(n);
}

void UpdateNPCs() {
	Game &g = game();
	NpcScratch s;
	int &temp = s.temp;
	int &pvt = s.pvt;
	int &pick = s.pick;
	int &j = s.j;
	int &instaKillPlayer = s.instaKillPlayer;
	int &x2 = s.x2;
	int &z2 = s.z2;
	float &SoundVol = s.SoundVol;
	float &closestdist = s.closestdist;
	float &currdist = s.currdist;
	float MaxX = 0.0f, MinX = 0.0f, MaxZ = 0.0f, MinZ = 0.0f;
	bbRef<WayPoint> &w = s.w;
	bbRef<WayPoint> &wayPointCloseToPlayer = s.wayPointCloseToPlayer;
	bbRef<WayPoint> &wp = s.wp;
	bbRef<Event> &e = s.e;
	bbRef<Room> &closestRoom = s.closestRoom;
	bbRef<Particle> &p = s.p;
	CatchErrors("Uncaught (UpdateNPCs)");
	bbRef<Npc> n;
	bbRef<Npc> &n2 = s.n2;
	bbRef<Door> &d = s.d;
	bbRef<Decal> &de = s.de;
	bbRef<Room> &r = s.r;
	bbRef<ElevatorObj> eo, eo2;
	int &i = s.i;
	float &dist = s.dist;
	float &dist2 = s.dist2;
	float &angle = s.angle;
	float &x = s.x;
	float y = 0.0f;
	float &z = s.z;
	float &prevFrame = s.prevFrame;
	int &PlayerSeeAble = s.PlayerSeeAble;
	std::string &RN = s.RN;

	int &target = s.target;

	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
		// A variable to determine if the NPC is in the facility or not
		n->InFacility = CheckForNPCInFacility(n);

		if (core::coverage::on() && core::get(n)) core::coverage::hit("npc", bbStr(n->NPCtype));
		switch (n->NPCtype) {
			default: {
				if (const NpcType *type = findNpcType(g.reg.npcTypes, NpcKind(n->NPCtype)); type != nullptr && type->update) {
					type->update(n, g, s);
				}
				break;
			}
			case NPCtypeMTF: { // ------------------------------------------------------------------------------------------------------------------
				UpdateMTFUnit(n);

				break;
			}
			case NPCtypeD:
			case NPCtypeClerk: { // ------------------------------------------------------------------------------------------------------------------
				RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider), EntityRoll(n->Collider), 1);

				prevFrame = AnimTime(n->obj);

				if (bbEq(n->State, 0.0f)) { // idle
					n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 5.0f);
					Animate2(n->obj, AnimTime(n->obj), 210, 235, 0.1f);
				} else if (bbEq(n->State, 1.0f)) { // walking
					if (bbEq(n->State2, 1.0f)) {
						n->CurrSpeed = CurveValue(n->Speed * 0.7f, n->CurrSpeed, 20.0f);
					} else {
						n->CurrSpeed = CurveValue(0.015f, n->CurrSpeed, 5.0f);
					}
					Animate2(n->obj, AnimTime(n->obj), 236, 260, n->CurrSpeed * 18.0f);
				} else if (bbEq(n->State, 2.0f)) { // running
					n->CurrSpeed = CurveValue(0.03f, n->CurrSpeed, 5.0f);
					Animate2(n->obj, AnimTime(n->obj), 301, 319, n->CurrSpeed * 18.0f);
				}

				if (bbNe(n->State2, 2.0f)) {
					if (bbEq(n->State, 1.0f)) {
						if (n->CurrSpeed > 0.01f) {
							if ((prevFrame < 244.0f) & (AnimTime(n->obj) >= 244.0f)) {
								int tmp18 = Rand(0, 2);
								PlaySound2(StepSFX(GetStepSound(n->Collider), 0, tmp18), Camera, n->Collider, 8.0f, Rnd(0.3f, 0.5f));
							} else if ((prevFrame < 256.0f) & (AnimTime(n->obj) >= 256.0f)) {
								int tmp19 = Rand(0, 2);
								PlaySound2(StepSFX(GetStepSound(n->Collider), 0, tmp19), Camera, n->Collider, 8.0f, Rnd(0.3f, 0.5f));
							}
						}
					} else if (bbEq(n->State, 2.0f)) {
						if (n->CurrSpeed > 0.01f) {
							if ((prevFrame < 309.0f) & (AnimTime(n->obj) >= 309.0f)) {
								int tmp20 = Rand(0, 2);
								PlaySound2(StepSFX(GetStepSound(n->Collider), 1, tmp20), Camera, n->Collider, 8.0f, Rnd(0.3f, 0.5f));
							} else if ((prevFrame <= 319.0f) & (AnimTime(n->obj) <= 301.0f)) {
								int tmp21 = Rand(0, 2);
								PlaySound2(StepSFX(GetStepSound(n->Collider), 1, tmp21), Camera, n->Collider, 8.0f, Rnd(0.3f, 0.5f));
							}
						}
					}
				}

				if (bbEq(n->Frame, 19.0f) || bbEq(n->Frame, 60.0f)) {
					n->IsDead = 1;
				}
				if (bbEq(AnimTime(n->obj), 19.0f) | bbEq(AnimTime(n->obj), 60.0f)) {
					n->IsDead = 1;
				}

				MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

				PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.32f, EntityZ(n->Collider));

				RotateEntity(n->obj, EntityPitch(n->Collider), EntityYaw(n->Collider) - 180.0f, 0.0f);
				break;
			}
			case NPCtype5131: {
				// If KeyHit(48) Then n\Idle = True : n\State2 = 0

				if (PlayerRoom->roomTemplate->Name != "pocketdimension") {
					if (bbInt(n->Idle)) {
						HideEntity(n->obj);
						HideEntity(n->obj2);
						if (Rand(200) == 1) {
							for (w = bbFirst<WayPoint>(); w != nullptr; w = bbAfter(w)) {
								if (w->room != PlayerRoom) {
									x = bbAbs(EntityX(Collider) - EntityX(w->obj, 1));
									if (x > 3.0f && x < 9.0f) {
										z = bbAbs(EntityZ(Collider) - EntityZ(w->obj, 1));
										if (z > 3.0f && z < 9.0f) {
											PositionEntity(n->Collider, EntityX(w->obj, 1), EntityY(w->obj, 1), EntityZ(w->obj, 1));
											PositionEntity(n->obj, EntityX(w->obj, 1), EntityY(w->obj, 1), EntityZ(w->obj, 1));
											ResetEntity(n->Collider);
											ShowEntity(n->obj);
											ShowEntity(n->obj2);

											n->LastSeen = 0;

											n->Path[0] = w;

											n->Idle = 0.0f;
											n->State2 = float(Rand(15, 20) * 70);
											n->State = Max(float(Rand(-1, 2)), 0.0f);
											n->PrevState = Rand(0, 1);
											break;
										}
									}
								}
							}
						}
					} else {
						dist = EntityDistance(Collider, n->Collider);

						// use the prev-values to do a "twitching" effect
						n->PrevX = CurveValue(0.0f, n->PrevX, 10.0f);
						n->PrevZ = CurveValue(0.0f, n->PrevZ, 10.0f);

						if (Rand(100) == 1) {
							if (Rand(5) == 1) {
								n->PrevX = (EntityX(Collider) - EntityX(n->Collider)) * 0.9f;
								n->PrevZ = (EntityZ(Collider) - EntityZ(n->Collider)) * 0.9f;
							} else {
								n->PrevX = Rnd(0.1f, 0.5f);
								n->PrevZ = Rnd(0.1f, 0.5f);
							}
						}

						temp = bbInt(Rnd(-1.0f, 1.0f));
						PositionEntity(n->obj2, EntityX(n->Collider) + n->PrevX * float(temp), EntityY(n->Collider) - 0.2f + Sin(float(((MilliSecs2() >> 3) - 45) % 360)) * 0.05f, EntityZ(n->Collider) + n->PrevZ * float(temp));
						RotateEntity(n->obj2, 0.0f, EntityYaw(n->obj), 0.0f);
						if (bbNe(Floor(AnimTime(n->obj2)), Floor(n->Frame))) SetAnimTime(n->obj2, n->Frame);

						if (bbEq(n->State, 0.0f)) {
							if (n->PrevState == 0) {
								AnimateNPC(n, 2.0f, 74.0f, 0.2f);
							} else {
								AnimateNPC(n, 75.0f, 124.0f, 0.2f);
							}
							// AnimateNPC(n, 229, 299, 0.2)

							if (n->LastSeen) {
								PointEntity(n->obj2, Collider);
								RotateEntity(n->obj, 0.0f, CurveAngle(EntityYaw(n->obj2), EntityYaw(n->obj), 40.0f), 0.0f);
								if (dist < 4.0f) n->State = float(Rand(1, 2));
							} else {
								if ((dist < 6.0f) & (Rand(5) == 1)) {
									if (EntityInView(n->Collider, Camera)) {
										if (EntityVisible(Collider, n->Collider)) {
											n->LastSeen = 1;
											PlaySound_Strict(LoadTempSound("SFX\\SCP\\513\\Bell" + bbStr(Rand(2, 3)) + ".ogg"));
										}
									}
								}
							}

						} else {
							if (n->Path[0] == nullptr) {
								// move towards a waypoint that is:
								// 1. max 8 units away from 513-1
								// 2. further away from the player than 513-1's current position
								for (w = bbFirst<WayPoint>(); w != nullptr; w = bbAfter(w)) {
									x = bbAbs(EntityX(n->Collider, 1) - EntityX(w->obj, 1));
									if (x < 8.0f && x > 1.0f) {
										z = bbAbs(EntityZ(n->Collider, 1) - EntityZ(w->obj, 1));
										if (z < 8.0f && z > 1.0f) {
											if (EntityDistance(Collider, w->obj) > dist) {
												n->Path[0] = w;
												break;
											}
										}
									}
								}

								// no suitable path found -> 513-1 simply disappears
								if (n->Path[0] == nullptr) {
									n->Idle = 1.0f;
									n->State2 = 0.0f;
								}
							} else {
								if (EntityDistance(n->Collider, n->Path[0]->obj) > 1.0f) {
									PointEntity(n->obj, n->Path[0]->obj);
									RotateEntity(n->Collider, CurveAngle(EntityPitch(n->obj), EntityPitch(n->Collider), 15.0f), CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 15.0f), 0.0f, 1);
									n->CurrSpeed = CurveValue(0.05f * Max((7.0f - dist) / 7.0f, 0.0f), n->CurrSpeed, 15.0f);
									MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);
									if (Rand(200) == 1) MoveEntity(n->Collider, 0.0f, 0.0f, 0.5f);
									RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider), 0.0f, 1);
								} else {
									bool found = false;
									for (i = 0; i <= 4; i++) {
										if (n->Path[0]->connected[i] != nullptr) {
											if (EntityDistance(Collider, n->Path[0]->connected[i]->obj) > dist) {
												if (n->LastSeen == 0) {
													if (EntityInView(n->Collider, Camera)) {
														if (EntityVisible(Collider, n->Collider)) {
															n->LastSeen = 1;
															PlaySound_Strict(LoadTempSound("SFX\\SCP\\513\\Bell" + bbStr(Rand(2, 3)) + ".ogg"));
														}
													}
												}

												n->Path[0] = n->Path[0]->connected[i];
												found = true;
												break;
											}
										}
									}

									if (!found) n->State2 = 0.0f; // dead end -> 513-1 disappears (Path[0] is never Null here)
								}
							}
						}

						PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.2f + Sin(float((MilliSecs2() >> 3) % 360)) * 0.1f, EntityZ(n->Collider));

						if (bbEq(n->State, 1.0f)) {
							if (n->PrevState == 0) {
								AnimateNPC(n, 125.0f, 194.0f, n->CurrSpeed * 20.0f);
							} else {
								AnimateNPC(n, 195.0f, 264.0f, n->CurrSpeed * 20.0f);
							}
							// AnimateNPC(n, 458, 527, n\CurrSpeed*20)
							RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider), 0.0f);
						} else if (bbEq(n->State, 2.0f)) {
							if (n->PrevState == 0) {
								AnimateNPC(n, 2.0f, 74.0f, 0.2f);
							} else {
								AnimateNPC(n, 75.0f, 124.0f, 0.2f);
							}
							// AnimateNPC(n, 229, 299, 0.2)
							RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider), 0.0f);
						}

						if (n->State2 > 0.0f) {
							if (dist < 4.0f) n->State2 -= FPSfactor * 4.0f;
							n->State2 -= FPSfactor;
						} else {
							n->Path[0] = nullptr;
							n->Idle = 1.0f;
							n->State2 = 0.0f;
						}
					}
				}

				n->DropSpeed = 0.0f;
				ResetEntity(n->Collider);
				break;
			}
			case NPCtype372: { // ------------------------------------------------------------------------------------------------------------------
				RN = PlayerRoom->roomTemplate->Name;
				if (RN != "pocketdimension" && RN != "dimension1499") {
					if (bbInt(n->Idle)) {
						HideEntity(n->obj);
						if (Rand(50) == 1 && (BlinkTimer < -5.0f && BlinkTimer > -15.0f)) {
							ShowEntity(n->obj);
							angle = EntityYaw(Collider) + Rnd(-90.0f, 90.0f);

							dist = Rnd(1.5f, 2.0f);
							PositionEntity(n->Collider, EntityX(Collider) - Sin(angle) * dist, EntityY(Collider) + 0.2f, EntityZ(Collider) + Cos(angle) * dist); // forward is (-Sin(yaw), Cos(yaw))
							n->Idle = 0.0f;
							n->State = float(Rand(20, 60));

							if (Rand(300) == 1) {
								float tmp22 = Rnd(0.0f, 0.2f);
								PlaySound2(RustleSFX(Rand(0, 2)), Camera, n->obj, 8.0f, tmp22);
							}
						}
					} else {
						float tmp23 = Rnd(-0.005f, 0.005f);
						PositionEntity(n->obj, EntityX(n->Collider) + Rnd(-0.005f, 0.005f), EntityY(n->Collider) + 0.3f + 0.1f * Sin(float(MilliSecs2() >> 1)), EntityZ(n->Collider) + tmp23);
						RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider), float(MilliSecs2() / 5 % 360));

						AnimateNPC(n, 32.0f, 113.0f, 0.4f);
						// Animate2(n\obj, AnimTime(n\obj), 32, 113, 0.4)

						if (EntityInView(n->obj, Camera)) {
							GiveAchievement(Achv::Scp372);

							if (Rand(30) == 1) {
								if (!ChannelPlaying(n->SoundChn)) {
									if (EntityVisible(Camera, n->obj)) {
										n->SoundChn = PlaySound2(RustleSFX(Rand(0, 2)), Camera, n->obj, 8.0f, 0.3f);
									}
								}
							}

							temp = CreatePivot();
							PositionEntity(temp, EntityX(Collider), EntityY(Collider), EntityZ(Collider));
							PointEntity(temp, n->Collider);

							angle = WrapAngle(EntityYaw(Collider) - EntityYaw(temp));
							if (angle < 180.0f) {
								RotateEntity(n->Collider, 0.0f, EntityYaw(Collider) - 80.0f, 0.0f);
							} else {
								RotateEntity(n->Collider, 0.0f, EntityYaw(Collider) + 80.0f, 0.0f);
							}
							FreeEntity(temp);

							MoveEntity(n->Collider, 0.0f, 0.0f, 0.03f * FPSfactor);

							n->State -= FPSfactor;
						}
						n->State -= FPSfactor / 80.0f;
						if (n->State <= 0.0f) n->Idle = 1.0f;
					}
				}

				n->DropSpeed = 0.0f;
				ResetEntity(n->Collider);
				break;
			}
			case NPCtypeApache: { // ------------------------------------------------------------------------------------------------------------------
				dist = EntityDistance(Collider, n->Collider);
				if (dist < 60.0f) {
					if (PlayerRoom->roomTemplate->Name == "exit1") {
						dist2 = Max(Min(EntityDistance(n->Collider, PlayerRoom->Objects[3]) / (8000.0f * RoomScale), 1.0f), 0.0f);
					} else {
						dist2 = 1.0f;
					}

					n->SoundChn = LoopSound2(ApacheSFX, n->SoundChn, Camera, n->Collider, 25.0f, dist2);
				}

				n->DropSpeed = 0.0f;

				if (bbEq(n->State, 0.0f) || bbEq(n->State, 1.0f)) {
					TurnEntity(n->obj2, 0.0f, 20.0f * FPSfactor, 0.0f);
					TurnEntity(n->obj3, 20.0f * FPSfactor, 0.0f, 0.0f);

					if (bbEq(n->State, 1.0f) && !NoTarget) {
						if (bbAbs(EntityX(Collider) - EntityX(n->Collider)) < 30.0f) {
							if (bbAbs(EntityZ(Collider) - EntityZ(n->Collider)) < 30.0f) {
								if (bbAbs(EntityY(Collider) - EntityY(n->Collider)) < 20.0f) {
									if (Rand(20) == 1) {
										if (EntityVisible(Collider, n->Collider)) {
											n->State = 2.0f;
											PlaySound2(AlarmSFX(2), Camera, n->Collider, 50.0f, 1.0f);
										}
									}
								}
							}
						}
					}
				} else if (bbEq(n->State, 2.0f) || bbEq(n->State, 3.0f)) { // player located -> attack

					if (bbEq(n->State, 2.0f)) {
						target = Collider;
					} else if (bbEq(n->State, 3.0f)) {
						target = CreatePivot();
						PositionEntity(target, n->EnemyX, n->EnemyY, n->EnemyZ, 1);
					}

					if (NoTarget & int(bbEq(n->State, 2.0f))) n->State = 1.0f;

					TurnEntity(n->obj2, 0.0f, 20.0f * FPSfactor, 0.0f);
					TurnEntity(n->obj3, 20.0f * FPSfactor, 0.0f, 0.0f);

					if (bbAbs(EntityX(target) - EntityX(n->Collider)) < 55.0f) {
						if (bbAbs(EntityZ(target) - EntityZ(n->Collider)) < 55.0f) {
							if (bbAbs(EntityY(target) - EntityY(n->Collider)) < 20.0f) {
								PointEntity(n->obj, target);
								RotateEntity(n->Collider, CurveAngle(Min(WrapAngle(EntityPitch(n->obj)), 40.0f), EntityPitch(n->Collider), 40.0f), CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 90.0f), EntityRoll(n->Collider), 1);
								PositionEntity(n->Collider, EntityX(n->Collider), CurveValue(EntityY(target) + 8.0f, EntityY(n->Collider), 70.0f), EntityZ(n->Collider));

								dist = Distance(EntityX(target), EntityZ(target), EntityX(n->Collider), EntityZ(n->Collider));

								n->CurrSpeed = CurveValue(Min(dist - 6.5f, 6.5f) * 0.008f, n->CurrSpeed, 50.0f);

								// If Distance(EntityX(Collider),EntityZ(Collider),EntityX(n\collider),EntityZ(n\collider)) > 6.5 Then
								//	n\currspeed = CurveValue(0.08,n\currspeed,50.0)
								// Else
								//	n\currspeed = CurveValue(0.0,n\currspeed,30.0)
								// EndIf
								MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

								if (bbEq(n->PathTimer, 0.0f)) {
									n->PathStatus = EntityVisible(n->Collider, target);
									n->PathTimer = float(Rand(100, 200));
								} else {
									n->PathTimer = Min(n->PathTimer - FPSfactor, 0.0f);
								}

								if (n->PathStatus == 1) { // player visible
									RotateEntity(n->Collider, EntityPitch(n->Collider), EntityYaw(n->Collider), CurveAngle(0.0f, EntityRoll(n->Collider), 40.0f), 1);

									if (n->Reload <= 0.0f) {
										if (dist < 20.0f) {
											pvt = CreatePivot();

											PositionEntity(pvt, EntityX(n->Collider), EntityY(n->Collider), EntityZ(n->Collider));
											RotateEntity(pvt, EntityPitch(n->Collider), EntityYaw(n->Collider), EntityRoll(n->Collider));
											MoveEntity(pvt, 0.0f, 8.87f * (0.21f / 9.0f), 8.87f * (1.7f / 9.0f)); // 2.3
											PointEntity(pvt, target);

											if (WrapAngle(EntityYaw(pvt) - EntityYaw(n->Collider)) < 10.0f) { // BUG?: one-sided: fires only when the target is 0-10 degrees to one side (a +-10 cone would also need > 350). Kept: fixing it makes the Apache at the gates much deadlier.
												PlaySound2(Gunshot2SFX, Camera, n->Collider, 20.0f);

												if (PlayerRoom->roomTemplate->Name == "exit1") {
													DeathMSG = Chr(34) + "CH-2 to control. Shot down a runaway Class D at Gate B." + Chr(34);
												} else {
													DeathMSG = Chr(34) + "CH-2 to control. Shot down a runaway Class D at Gate A." + Chr(34);
												}

												Shoot(EntityX(pvt), EntityY(pvt), EntityZ(pvt), 10.0f / dist * (1.0f / dist) * float(bbEq(n->State, 2.0f)), bbEq(n->State, 2.0f));

												n->Reload = 5.0f;
											}

											FreeEntity(pvt);
										}
									}
								} else {
									RotateEntity(n->Collider, EntityPitch(n->Collider), EntityYaw(n->Collider), CurveAngle(-20.0f, EntityRoll(n->Collider), 40.0f), 1);
								}
								MoveEntity(n->Collider, -EntityRoll(n->Collider) * 0.002f, 0.0f, 0.0f);

								n->Reload -= FPSfactor;
							}
						}
					}

					if (bbEq(n->State, 3.0f)) FreeEntity(target);
				} else if (bbEq(n->State, 4.0f)) { // crash
					if (n->State2 < 300.0f) {
						TurnEntity(n->obj2, 0.0f, 20.0f * FPSfactor, 0.0f);
						TurnEntity(n->obj3, 20.0f * FPSfactor, 0.0f, 0.0f);

						TurnEntity(n->Collider, 0.0f, -FPSfactor * 7.0f, 0.0f); // Sin(MilliSecs2()/40)*FPSfactor
						n->State2 += FPSfactor * 0.3f;

						target = CreatePivot();
						PositionEntity(target, n->EnemyX, n->EnemyY, n->EnemyZ, 1);

						PointEntity(n->obj, target);
						MoveEntity(n->obj, 0.0f, 0.0f, FPSfactor * 0.001f * n->State2);
						PositionEntity(n->Collider, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));

						if (EntityDistance(n->obj, target) < 0.3f) {
							// If TempSound2 <> 0 Then FreeSound_Strict TempSound2 : TempSound2 = 0
							// TempSound2 = LoadSound_Strict("SFX\Character\Apache\Crash"+Rand(1,2)+".ogg")
							CameraShake = Max(CameraShake, 3.0f);
							// PlaySound_Strict TempSound2
							PlaySound_Strict(LoadTempSound("SFX\\Character\\Apache\\Crash" + bbStr(Rand(1, 2)) + ".ogg"));
							n->State = 5.0f;
						}

						FreeEntity(target);
					}
				}

				PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider), EntityZ(n->Collider));
				RotateEntity(n->obj, EntityPitch(n->Collider), EntityYaw(n->Collider), EntityRoll(n->Collider), 1);
				break;
			}
			case NPCtypeTentacle: {
				dist = EntityDistance(n->Collider, Collider);

				if (dist < HideDistance) {
					if (bbEq(n->State, 0.0f)) { // spawn

						if (n->Frame > 283.0f) {
							HeartBeatVolume = Max(CurveValue(1.0f, HeartBeatVolume, 50.0f), HeartBeatVolume);
							HeartBeatRate = Max(CurveValue(130.0f, HeartBeatRate, 100.0f), HeartBeatRate);

							PointEntity(n->obj, Collider);
							RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 25.0f), 0.0f);

							AnimateNPC(n, 283.0f, 389.0f, 0.3f, 0);
							// Animate2(n\obj, AnimTime(n\obj), 283, 389, 0.3, False)

							if (n->Frame > 388.0f) {
								n->State = 1.0f;
								FreeSound_Strict(n->Sound2);
								n->Sound2 = 0;
							}
						} else {
							if (dist < 2.5f) {
								SetNPCFrame(n, 284.0f);
								n->Sound2 = LoadSound_Strict("SFX\\Room\\035Chamber\\TentacleSpawn.ogg");
								PlaySound_Strict(n->Sound2);
							}
						}
						// spawn 283,389
						// attack 2, 32
						// idle 33, 174
					} else if (bbEq(n->State, 1.0f)) { // idle
						if (n->Sound2 == 0) {
							FreeSound_Strict(n->Sound2);
							n->Sound2 = 0;
							n->Sound2 = LoadSound_Strict("SFX\\Room\\035Chamber\\TentacleIdle.ogg");
						}
						n->SoundChn2 = LoopSound2(n->Sound2, n->SoundChn2, Camera, n->Collider);

						if (dist < 1.8f) {
							if (bbAbs(DeltaYaw(n->Collider, Collider)) < 20.0f) {
								n->State = 2.0f;
								if (n->Sound != 0) {
									FreeSound_Strict(n->Sound);
									n->Sound = 0;
								}
								// If n\Sound2<>0 Then FreeSound_Strict n\Sound2 : n\Sound2 = 0
							}
						}

						PointEntity(n->obj, Collider);
						RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 25.0f), 0.0f);

						AnimateNPC(n, 33.0f, 174.0f, 0.3f, 1);
						// Animate2(n\obj, AnimTime(n\obj), 33, 174, 0.3, True)
					} else if (bbEq(n->State, 2.0f)) {
						// finish the idle animation before playing the attack animation
						if (n->Frame > 33.0f && n->Frame < 174.0f) {
							AnimateNPC(n, 33.0f, 174.0f, 2.0f, 0);
							// Animate2(n\obj, AnimTime(n\obj), 33, 174, 2.0, False)
						} else {
							PointEntity(n->obj, Collider);
							RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 10.0f), 0.0f);

							if (n->Frame > 33.0f) {
								// SetAnimTime(n\obj,2)
								if (n->Sound2 != 0) {
									FreeSound_Strict(n->Sound2);
									n->Sound2 = 0;
								}
								n->Frame = 2.0f;
								n->Sound = LoadSound_Strict("SFX\\Room\\035Chamber\\TentacleAttack" + bbStr(Rand(1, 2)) + ".ogg");
								PlaySound_Strict(n->Sound);
							}
							AnimateNPC(n, 2.0f, 32.0f, 0.3f, 0);
							// Animate2(n\obj, AnimTime(n\obj), 2, 32, 0.3, False)

							if (n->Frame >= 5.0f && n->Frame < 6.0f) {
								if (dist < 1.8f) {
									if (bbAbs(DeltaYaw(n->Collider, Collider)) < 20.0f) {
										if (WearingHazmat) {
											Injuries += Rnd(0.5f);
											PlaySound_Strict(LoadTempSound("SFX\\General\\BodyFall.ogg"));
										} else {
											BlurTimer = 100.0f;
											Injuries += Rnd(1.0f, 1.5f);
											PlaySound_Strict(DamageSFX(Rand(2, 3)));

											if (Injuries > 3.0f) {
												if (PlayerRoom->roomTemplate->Name == "room2offices") {
													DeathMSG = Chr(34) + "One large and highly active tentacle-like appendage seems ";
													DeathMSG += "to have grown outside the dead body of a scientist within office area [REDACTED]. Its level of aggression is ";
													DeathMSG += "unlike anything we've seen before - it looks like it has ";
													DeathMSG = DeathMSG + "beaten some unfortunate Class D to death at some point during the breach." + Chr(34);
												} else {
													DeathMSG = Chr(34) + "We will need more than the regular cleaning team to take care of this. ";
													DeathMSG += "Two large and highly active tentacle-like appendages seem ";
													DeathMSG += "to have formed inside the chamber. Their level of aggression is ";
													DeathMSG += "unlike anything we've seen before - it looks like they have ";
													DeathMSG = DeathMSG + "beaten some unfortunate Class D to death at some point during the breach." + Chr(34);
												}
												Kill();
											}
										}
									}
								}

								n->Frame = 6.0f;
								// SetAnimTime(n\obj, 6)
							} else if (bbEq(n->Frame, 32.0f)) {
								n->State = 1.0f;
								n->Frame = 173.0f;
								// SetAnimTime(n\obj, 173)
							}
						}
					}
				}

				PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider), EntityZ(n->Collider));
				RotateEntity(n->obj, EntityPitch(n->Collider) - 90.0f, EntityYaw(n->Collider) - 180.0f, EntityRoll(n->Collider), 1);

				n->DropSpeed = 0.0f;

				ResetEntity(n->Collider);
				break;
			}
			case NPCtype860: {
				if (PlayerRoom->roomTemplate->Name == "room860") {
					bbRef<Forest> fr = PlayerRoom->fr; // Object.Forest(e\room\Objects[1])

					dist = EntityDistance(Collider, n->Collider);

					if (ForestNPC != 0) {
						if (bbEq(ForestNPCData[2], 1.0f)) {
							ShowEntity(ForestNPC);
							if (bbNe(n->State, 1.0f)) {
								if ((BlinkTimer < -8.0f && BlinkTimer > -12.0f) | !EntityInView(ForestNPC, Camera)) {
									ForestNPCData[2] = 0.0f;
									HideEntity(ForestNPC);
								}
							}
						} else {
							HideEntity(ForestNPC);
						}
					}

					if (bbEq(n->State, 0.0f)) { // idle (hidden)

						HideEntity(n->Collider);
						HideEntity(n->obj);
						HideEntity(n->obj2);

						n->State2 = 0.0f;
						PositionEntity(n->Collider, 0.0f, -100.0f, 0.0f);
					} else if (bbEq(n->State, 1.0f)) { // appears briefly behind the trees
						n->DropSpeed = 0.0f;

						if (EntityY(n->Collider) <= -100.0f) {
							// transform the position of the player to the local coordinates of the forest
							TFormPoint(EntityX(Collider), EntityY(Collider), EntityZ(Collider), 0, fr->Forest_Pivot);

							// calculate the indices of the forest cell the player is in
							x = Floor((TFormedX() + 6.0f) / 12.0f);
							z = Floor((TFormedZ() + 6.0f) / 12.0f);

							// step through nearby cells
							for (x2 = bbInt(Max(x - 1.0f, 1.0f)); x2 <= bbInt(Min(x + 1.0f, float(gridsize))); x2 += 2) {
								for (z2 = bbInt(Max(z - 1.0f, 1.0f)); z2 <= bbInt(Min(z + 1.0f, float(gridsize))); z2 += 2) {
									// choose an empty cell (not on the path)
									if (fr->grid[z2 * gridsize + x2] == 0) {
										// spawn the monster between the empty cell and the cell the player is in
										TFormPoint((float(x2) + x) / 2.0f * 12.0f, 0.0f, (float(z2) + z) / 2.0f * 12.0f, fr->Forest_Pivot, 0);
										// placed before the test, so that it checks the candidate spot, not the parked collider
										PositionEntity(n->Collider, TFormedX(), EntityY(fr->Forest_Pivot, 1) + 2.3f, TFormedZ());

										// in view -> nope, keep searching for a more suitable cell
										if (EntityInView(n->Collider, Camera)) {
											PositionEntity(n->Collider, 0.0f, -110.0f, 0.0f);
											DebugLog("spawned monster in view -> hide");
										} else { // not in view -> all good
											DebugLog("spawned monster successfully");

											x2 = gridsize;
											break;
										}
									}
								}
							}

							if (EntityY(n->Collider) > -100.0f) {
								PlaySound2(Step2SFX(Rand(3, 5)), Camera, n->Collider, 15.0f, 0.5f);

								if (bbNe(ForestNPCData[2], 1.0f)) ForestNPCData[2] = 0.0f;

								switch (Rand(3)) {
									case 1: {
										PointEntity(n->Collider, Collider);
										n->Frame = 2.0f;
										// SetAnimTime(n\obj, 2)
										break;
									}
									case 2: {
										PointEntity(n->Collider, Collider);
										n->Frame = 201.0f;
										// SetAnimTime(n\obj, 201)
										break;
									}
									case 3: {
										PointEntity(n->Collider, Collider);
										TurnEntity(n->Collider, 0.0f, 90.0f, 0.0f);
										n->Frame = 299.0f;
										// SetAnimTime(n\obj, 299)
										break;
									}
								}

								n->State2 = 0.0f;
							}
						} else {
							ShowEntity(n->obj);
							ShowEntity(n->Collider);

							PositionEntity(n->Collider, EntityX(n->Collider), EntityY(fr->Forest_Pivot, 1) + 2.3f, EntityZ(n->Collider));

							// [TODO]
							if (ForestNPC != 0) {
								if (bbEq(ForestNPCData[2], 0.0f)) {
									int docchance = 0;
									int docamount = 0;
									for (i = 0; i <= MaxItemAmount - 1; i++) {
										if (Inventory(i) != nullptr) {
											std::string docname = Inventory(i)->itemtemplate->name;
											if (docname == "Log #1" || docname == "Log #2" || docname == "Log #3") {
												// 860,850,830,800
												docamount++;
												docchance += 10 * docamount;
											}
										}
									}

									if (Rand(1, 860 - docchance) == 1) {
										ShowEntity(ForestNPC);
										ForestNPCData[2] = 1.0f;
										if (Rand(2) == 1) {
											ForestNPCData[0] = 0.0f;
										} else {
											ForestNPCData[0] = 2.0f;
										}
										ForestNPCData[1] = 0.0f;
										PositionEntity(ForestNPC, EntityX(n->Collider), EntityY(n->Collider) + 0.5f, EntityZ(n->Collider));
										RotateEntity(ForestNPC, 0.0f, EntityYaw(n->Collider), 0.0f);
										MoveEntity(ForestNPC, 0.75f, 0.0f, 0.0f);
										RotateEntity(ForestNPC, 0.0f, 0.0f, 0.0f);
										EntityTexture(ForestNPC, ForestNPCTex, bbInt(ForestNPCData[0]));
									} else {
										ForestNPCData[2] = 2.0f;
									}
								} else if (bbEq(ForestNPCData[2], 1.0f)) {
									if (bbEq(ForestNPCData[1], 0.0f)) {
										if (Rand(200) == 1) {
											ForestNPCData[1] = FPSfactor;
											EntityTexture(ForestNPC, ForestNPCTex, bbInt(ForestNPCData[0] + 1.0f));
										}
									} else if (ForestNPCData[1] > 0.0f && ForestNPCData[1] < 5.0f) {
										ForestNPCData[1] = Min(ForestNPCData[1] + FPSfactor, 5.0f);
									} else {
										ForestNPCData[1] = 0.0f;
										EntityTexture(ForestNPC, ForestNPCTex, bbInt(ForestNPCData[0]));
									}
								}
							}

							if (bbEq(n->State2, 0.0f)) { // don't start moving until the player is looking
								if (EntityInView(n->Collider, Camera)) {
									n->State2 = 1.0f;
									if (Rand(8) == 1) {
										PlaySound2(LoadTempSound("SFX\\SCP\\860\\Cancer" + bbStr(Rand(0, 2)) + ".ogg"), Camera, n->Collider, 20.0f);
									}
								}
							} else {
								if (n->Frame <= 199.0f) {
									AnimateNPC(n, 2.0f, 199.0f, 0.5f, 0);
									if (bbEq(n->Frame, 199.0f)) {
										n->Frame = 298.0f;
										PlaySound2(Step2SFX(Rand(3, 5)), Camera, n->Collider, 15.0f);
									}
								} else if (n->Frame <= 297.0f) {
									PointEntity(n->Collider, Collider);

									AnimateNPC(n, 200.0f, 297.0f, 0.5f, 0);
									if (bbEq(n->Frame, 297.0f)) {
										n->Frame = 298.0f;
										PlaySound2(Step2SFX(Rand(3, 5)), Camera, n->Collider, 15.0f);
									}
								} else {
									angle = CurveAngle(point_direction(EntityX(n->Collider), EntityZ(n->Collider), EntityX(Collider), EntityZ(Collider)), EntityYaw(n->Collider) + 90.0f, 20.0f);

									RotateEntity(n->Collider, 0.0f, angle - 90.0f, 0.0f, 1);

									AnimateNPC(n, 298.0f, 316.0f, n->CurrSpeed * 10.0f);

									// Animate2(n\obj, AnimTime(n\obj), 298, 316, n\CurrSpeed*10)

									n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 10.0f);
									MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

									if (dist > 15.0f) {
										PositionEntity(n->Collider, 0.0f, -110.0f, 0.0f);
										n->State = 0.0f;
										n->State2 = 0.0f;
									}
								}
							}
						}

						ResetEntity(n->Collider);
					} else if (bbEq(n->State, 2.0f)) { // appears on the path and starts to walk towards the player
						ShowEntity(n->obj);
						ShowEntity(n->Collider);

						prevFrame = n->Frame;

						if (EntityY(n->Collider) <= -100.0f) {
							// transform the position of the player to the local coordinates of the forest
							TFormPoint(EntityX(Collider), EntityY(Collider), EntityZ(Collider), 0, fr->Forest_Pivot);

							// calculate the indices of the forest cell the player is in
							x = Floor((TFormedX() + 6.0f) / 12.0f);
							z = Floor((TFormedZ() + 6.0f) / 12.0f);

							for (x2 = bbInt(Max(x - 1.0f, 1.0f)); x2 <= bbInt(Min(x + 1.0f, float(gridsize))); x2++) {
								for (z2 = bbInt(Max(z - 1.0f, 1.0f)); z2 <= bbInt(Min(z + 1.0f, float(gridsize))); z2++) {
									// find a nearby cell that's on the path and NOT the cell the player is in
									if (fr->grid[z2 * gridsize + x2] > 0 && (bbNe(double(x2), x) || bbNe(double(z2), z)) && (bbEq(double(x2), x) || bbEq(double(z2), z))) {
										// transform the position of the cell back to world coordinates
										TFormPoint(float(x2) * 12.0f, 0.0f, float(z2) * 12.0f, fr->Forest_Pivot, 0);

										PositionEntity(n->Collider, TFormedX(), EntityY(fr->Forest_Pivot, 1) + 1.0f, TFormedZ());

										DebugLog(bbStr(TFormedX()) + ", " + bbStr(TFormedZ()));

										if (EntityInView(n->Collider, Camera)) {
											BlinkTimer = -10.0f;
										} else {
											x2 = gridsize;
											break;
										}
									}
								}
							}
						} else {
							int tmp24 = Find860Angle(n, fr);
							angle = CurveAngle(float(tmp24), EntityYaw(n->Collider) + 90.0f, 80.0f);

							RotateEntity(n->Collider, 0.0f, angle - 90.0f, 0.0f, 1);

							n->CurrSpeed = CurveValue(n->Speed * 0.3f, n->CurrSpeed, 50.0f);
							MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

							AnimateNPC(n, 494.0f, 569.0f, n->CurrSpeed * 25.0f);

							if (bbEq(n->State2, 0.0f)) {
								if (dist < 8.0f) {
									if (EntityInView(n->Collider, Camera)) {
										PlaySound_Strict(LoadTempSound("SFX\\SCP\\860\\Chase" + bbStr(Rand(1, 2)) + ".ogg"));

										PlaySound2(LoadTempSound("SFX\\SCP\\860\\Cancer" + bbStr(Rand(0, 2)) + ".ogg"), Camera, n->Collider);
										n->State2 = 1.0f;
									}
								}
							}

							if (CurrSpeed > 0.03f) { // the player is running
								n->State3 += FPSfactor;
								if (Rnd(5000.0f) < n->State3) {
									temp = 1;
									if (n->SoundChn != 0) {
										if (ChannelPlaying(n->SoundChn)) temp = 0;
									}
									if (temp) {
										n->SoundChn = PlaySound2(LoadTempSound("SFX\\SCP\\860\\Cancer" + bbStr(Rand(0, 2)) + ".ogg"), Camera, n->Collider);
									}
								}
							} else {
								n->State3 = Max(n->State3 - FPSfactor, 0.0f);
							}

							if ((dist < 4.5f) | (n->State3 > Rnd(200.0f, 250.0f))) {
								n->SoundChn = PlaySound2(LoadTempSound("SFX\\SCP\\860\\Cancer" + bbStr(Rand(3, 5)) + ".ogg"), Camera, n->Collider);
								n->State = 3.0f;
							}

							if (dist > 20.0f) {
								n->State = 0.0f;
								n->State2 = 0.0f;
								PositionEntity(n->Collider, 0.0f, -110.0f, 0.0f);
							}
						}

						// 535, 568
						if ((prevFrame < 533.0f && n->Frame >= 533.0f) || n->Frame < prevFrame) { // or the walk loop wrapped to 494
							PlaySound2(Step2SFX(Rand(3, 5)), Camera, n->Collider, 15.0f, 0.6f);
						}

					} else if (bbEq(n->State, 3.0f)) { // runs towards the player and attacks
						ShowEntity(n->obj);
						ShowEntity(n->Collider);

						prevFrame = n->Frame;

						int tmp25 = Find860Angle(n, fr);
						angle = CurveAngle(float(tmp25), EntityYaw(n->Collider) + 90.0f, 40.0f);

						RotateEntity(n->Collider, 0.0f, angle - 90.0f, 0.0f, 1);

						if (n->Sound == 0) n->Sound = LoadSound_Strict("SFX\\General\\Slash1.ogg");
						if (n->Sound2 == 0) n->Sound2 = LoadSound_Strict("SFX\\General\\Slash2.ogg");

						// if close enough to attack OR already attacking, play the attack anim
						if (dist < 1.1f || (n->Frame > 451.0f && n->Frame < 493.0f) || KillTimer < 0.0f) {
							DeathMSG = "";

							n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 5.0f);

							AnimateNPC(n, 451.0f, 493.0f, 0.5f, 0);

							// Animate2(n\obj, AnimTime(n\obj), 451,493, 0.5, False)
							if (prevFrame < 461.0f && n->Frame >= 461.0f) {
								if (KillTimer >= 0.0f) {
									Kill();
									KillAnim = 0;
								}
								PlaySound_Strict(n->Sound);
							}
							if (prevFrame < 476.0f && n->Frame >= 476.0f) PlaySound_Strict(n->Sound2);
							if (prevFrame < 486.0f && n->Frame >= 486.0f) PlaySound_Strict(n->Sound2);
						} else {
							n->CurrSpeed = CurveValue(n->Speed * 0.8f, n->CurrSpeed, 10.0f);

							AnimateNPC(n, 298.0f, 316.0f, n->CurrSpeed * 10.0f);
							// Animate2(n\obj, AnimTime(n\obj), 298, 316, n\CurrSpeed*10)

							if (prevFrame < 307.0f && n->Frame >= 307.0f) {
								PlaySound2(Step2SFX(Rand(3, 5)), Camera, n->Collider, 10.0f);
							}
						}

						MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);
					}

					if (bbNe(n->State, 0.0f)) {
						RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider), 0.0f, 1);

						PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.1f, EntityZ(n->Collider));
						RotateEntity(n->obj, EntityPitch(n->Collider) - 90.0f, EntityYaw(n->Collider), EntityRoll(n->Collider), 1);

						if (dist > 8.0f) {
							ShowEntity(n->obj2);
							EntityAlpha(n->obj2, Min(dist - 8.0f, 1.0f));

							PositionEntity(n->obj2, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));
							RotateEntity(n->obj2, 0.0f, EntityYaw(n->Collider) - 180.0f, 0.0f);
							MoveEntity(n->obj2, 0.0f, 30.0f * 0.025f, -33.0f * 0.025f);

							// render distance is set to 8.5 inside the forest,
							// so we need to cheat a bit to make the eyes visible if they're further than that
							pvt = CreatePivot();
							PositionEntity(pvt, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
							PointEntity(pvt, n->obj2);
							MoveEntity(pvt, 0.0f, 0.0f, 8.0f);
							PositionEntity(n->obj2, EntityX(pvt), EntityY(pvt), EntityZ(pvt));
							FreeEntity(pvt);
						} else {
							HideEntity(n->obj2);
						}
					}
				}
				break;
			}
			case NPCtype939: {

				if (PlayerRoom->roomTemplate->Name != "room3storage") {
					n->State = 66.0f;
				}

				// state is set to 66 in the room3storage-event if player isn't inside the room
				if (n->State < 66.0f) {
					if (bbEq(n->State, 0.0f)) {
						AnimateNPC(n, 290.0f, 405.0f, 0.1f);

						// Animate2(n\obj,AnimTime(n\obj),290,405,0.1)
					} else if (bbEq(n->State, 1.0f)) {
						if (n->Frame >= 644.0f && n->Frame < 683.0f) { // finish the walking animation
							// n\CurrSpeed = CurveValue(n\Speed*0.2, n\CurrSpeed, 10.0)
							n->CurrSpeed = CurveValue(n->Speed * 0.05f, n->CurrSpeed, 10.0f);
							AnimateNPC(n, 644.0f, 683.0f, 28.0f * n->CurrSpeed * 4.0f, 0);
							if (n->Frame >= 682.0f) n->Frame = 175.0f;

							// Animate2(n\obj,AnimTime(n\obj),644,683,28*n\CurrSpeed,False)
							// If AnimTime(n\obj)=683 Then SetAnimTime(n\obj,175)
						} else {
							n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 5.0f);
							AnimateNPC(n, 175.0f, 297.0f, 0.22f, 0);
							if (n->Frame >= 296.0f) n->State = 2.0f;

							// Animate2(n\obj,AnimTime(n\obj),175,297,0.22,False)
							// If AnimTime(n\obj)=297 Then n\State = 2
						}

						n->LastSeen = 0;
						n->SeenTimer = 0.0f;

						MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

					} else if (bbEq(n->State, 2.0f)) {
						n->State2 = Max(n->State2, float(n->PrevState - 3));

						dist = EntityDistance(n->Collider, PlayerRoom->Objects[bbInt(n->State2)]);

						n->CurrSpeed = CurveValue(n->Speed * 0.3f * Min(dist, 1.0f), n->CurrSpeed, 10.0f);
						MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

						prevFrame = n->Frame;
						AnimateNPC(n, 644.0f, 683.0f, 28.0f * n->CurrSpeed); // walk

						// prevFrame = AnimTime(n\obj)
						// Animate2(n\obj,AnimTime(n\obj),644,683,28*n\CurrSpeed) ;walk

						if ((prevFrame < 664.0f && n->Frame >= 664.0f) || (prevFrame > 673.0f && n->Frame < 654.0f)) {
							PlaySound2(StepSFX(4, 0, Rand(0, 3)), Camera, n->Collider, 12.0f);
							if (Rand(10) == 1) {
								temp = 0;
								if (n->SoundChn == 0) {
									temp = 1;
								} else if (!ChannelPlaying(n->SoundChn)) {
									temp = 1;
								}
								if (temp) {
									if (n->Sound != 0) {
										FreeSound_Strict(n->Sound);
										n->Sound = 0;
									}
									n->Sound = LoadSound_Strict("SFX\\SCP\\939\\" + bbStr(n->ID % 3) + "Lure" + bbStr(Rand(1, 10)) + ".ogg");
									n->SoundChn = PlaySound2(n->Sound, Camera, n->Collider);
								}
							}
						}

						PointEntity(n->obj, PlayerRoom->Objects[bbInt(n->State2)]);
						RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);

						if (dist < 0.4f) {
							n->State2 += 1.0f;
							if (n->State2 > double(n->PrevState)) n->State2 = float(n->PrevState - 3);
							n->State = 1.0f;
						}

					} else if (bbEq(n->State, 3.0f)) {
						// The 70-tick countdown runs in the float SeenTimer: the int LastSeen (kept for saves) stalled
						// when FPSfactor < 0.5, above 140 FPS.
						const bool seenNow = EntityVisible(Collider, n->Collider) != 0;
						if (seenNow) {
							if (n->Sound2 == 0) n->Sound2 = LoadSound_Strict("SFX\\General\\Slash1.ogg");

							n->EnemyX = EntityX(Collider);
							n->EnemyZ = EntityZ(Collider);
							n->LastSeen = 10 * 7;
							n->SeenTimer = 70.0f;
						}

						if (n->SeenTimer > 0.0f && !NoTarget) {
							prevFrame = n->Frame;

							if (n->Frame >= 18.0f && n->Frame < 68.0f) {
								n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 5.0f);
								AnimateNPC(n, 18.0f, 68.0f, 0.5f, 1);
								// Animate2(n\obj,AnimTime(n\obj),18,68,0.5,True)

								// hasn't hit
								temp = 0;

								if (prevFrame < 24.0f && n->Frame >= 24.0f) {
									temp = 1;
								} else if (prevFrame < 57.0f && n->Frame >= 57.0f) {
									temp = 1;
								}

								if (temp) {
									if (Distance(n->EnemyX, n->EnemyZ, EntityX(n->Collider), EntityZ(n->Collider)) < 1.5f) {
										PlaySound_Strict(n->Sound2);
										Injuries = Injuries + Rnd(1.5f, 2.5f) - float(WearingVest) * 0.5f;
										BlurTimer = 500.0f;
									} else {
										n->Frame = 449.0f;
										// SetAnimTime(n\obj, 449)
									}
								}

								if (Injuries > 4.0f) {
									DeathMSG = Chr(34) + "All four (4) escaped SCP-939 specimens have been captured and recontained successfully. ";
									DeathMSG = DeathMSG + "Three (3) of them made quite a mess at Storage Area 6. A cleaning team has been dispatched." + Chr(34);
									Kill();
									if (!GodMode) n->State = 5.0f;
								}
							} else {
								if (seenNow) {
									n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);

									AnimateNPC(n, 449.0f, 464.0f, 6.0f * n->CurrSpeed); // run
									// Animate2(n\obj,AnimTime(n\obj),449,464,6*n\CurrSpeed) ;run

									if ((prevFrame < 452.0f && n->Frame >= 452.0f) || (prevFrame < 459.0f && n->Frame >= 459.0f)) {
										PlaySound2(StepSFX(1, 1, Rand(0, 7)), Camera, n->Collider, 12.0f);
									}

									if (Distance(n->EnemyX, n->EnemyZ, EntityX(n->Collider), EntityZ(n->Collider)) < 1.1f) { // player is visible
										n->Frame = 18.0f;
										// SetAnimTime(n\obj, 18.0)
									}
								} else {
									n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 5.0f);
									AnimateNPC(n, 175.0f, 297.0f, 5.0f * n->CurrSpeed, 1);
									// Animate2(n\obj,AnimTime(n\obj),175,297,5*n\CurrSpeed,True)
								}
							}

							angle = VectorYaw(n->EnemyX - EntityX(n->Collider), 0.0f, n->EnemyZ - EntityZ(n->Collider));
							RotateEntity(n->Collider, 0.0f, CurveAngle(angle, EntityYaw(n->Collider), 15.0f), 0.0f);

							MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

							n->SeenTimer -= FPSfactor;
							n->LastSeen = bbInt(n->SeenTimer);
						} else {
							n->State = 2.0f;
						}

						// Animate2(n\obj,AnimTime(n\obj),406,437,0.1) ;leap
					} else if (bbEq(n->State, 5.0f)) {
						if (n->Frame < 68.0f) {
							AnimateNPC(n, 18.0f, 68.0f, 0.5f, 0); // finish the attack animation

							// Animate2(n\obj,AnimTime(n\obj),18,68,0.5,False) ;finish the attack animation
						} else {
							AnimateNPC(n, 464.0f, 473.0f, 0.5f, 0); // attack to idle

							// Animate2(n\obj,AnimTime(n\obj),464,473,0.5,False) ;attack to idle
						}
					}

					if (n->State < 3.0f && !NoTarget && !n->IgnorePlayer) {
						dist = EntityDistance(n->Collider, Collider);

						if (dist < 4.0f) dist -= float(EntityVisible(Collider, n->Collider));
						if (PlayerSoundVolume * 1.2f > dist || dist < 1.5f) {
							if (bbEq(n->State3, 0.0f)) {
								if (n->Sound != 0) {
									FreeSound_Strict(n->Sound);
									n->Sound = 0;
								}
								n->Sound = LoadSound_Strict("SFX\\SCP\\939\\" + bbStr(n->ID % 3) + "Attack" + bbStr(Rand(1, 3)) + ".ogg");
								n->SoundChn = PlaySound2(n->Sound, Camera, n->Collider);

								PlaySound_Strict(LoadTempSound("SFX\\SCP\\939\\attack.ogg"));
								n->State3 = 1.0f;
							}

							n->State = 3.0f;
						} else if (PlayerSoundVolume * 1.6f > dist) {
							if (bbNe(n->State, 1.0f) && n->Reload <= 0.0f) {
								if (n->Sound != 0) {
									FreeSound_Strict(n->Sound);
									n->Sound = 0;
								}
								n->Sound = LoadSound_Strict("SFX\\SCP\\939\\" + bbStr(n->ID % 3) + "Alert" + bbStr(Rand(1, 3)) + ".ogg");
								n->SoundChn = PlaySound2(n->Sound, Camera, n->Collider);

								n->Frame = 175.0f;
								n->Reload = 210.0f;
								// SetAnimTime(n\obj, 175)
							}

							n->State = 1.0f;
						}

						n->Reload -= FPSfactor;
					}

					RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider), 0.0f, 1);

					PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.28f, EntityZ(n->Collider));
					RotateEntity(n->obj, EntityPitch(n->Collider) - 90.0f, EntityYaw(n->Collider), EntityRoll(n->Collider), 1);
				}
				break;
			}
			case NPCtype066: {
				dist = Distance(EntityX(Collider), EntityZ(Collider), EntityX(n->Collider), EntityZ(n->Collider));

				if (bbEq(n->State, 0.0f)) {
					// idle: moves around randomly from waypoint to another if the player is far enough
					// starts staring at the player when the player is close enough

					if (dist > 20.0f) {
						AnimateNPC(n, 451.0f, 612.0f, 0.2f, 1);
						// Animate2(n\obj, AnimTime(n\obj), 451, 612, 0.2, True)

						if (n->State2 < double(MilliSecs2())) {
							for (w = bbFirst<WayPoint>(); w != nullptr; w = bbAfter(w)) {
								if (w->door == nullptr) {
									if (bbAbs(EntityX(w->obj, 1) - EntityX(n->Collider)) < 4.0f) {
										if (bbAbs(EntityZ(w->obj, 1) - EntityZ(n->Collider)) < 4.0f) {
											PositionEntity(n->Collider, EntityX(w->obj, 1), EntityY(w->obj, 1) + 0.3f, EntityZ(w->obj, 1));
											ResetEntity(n->Collider);
											break;
										}
									}
								}
							}
							n->State2 = float(MilliSecs2() + 5000);
						}
					} else if (dist < 8.0f) {
						n->LastDist = Rnd(1.0f, 2.5f);
						n->State = 1.0f;
						n->State2 = 0.0f; // State 0 keeps a MilliSecs2 deadline here; States 2 and 3 count ticks in it
					}
				} else if (bbEq(n->State, 1.0f)) { // staring at the player

					if (n->Frame < 451.0f) {
						angle = WrapAngle(CurveAngle(DeltaYaw(n->Collider, Collider) - 180.0f, (AnimTime(n->obj) - 2.0f) / 1.2445f, 15.0f));
						// 0->360 = 2->450
						SetNPCFrame(n, angle * 1.2445f + 2.0f);

						// SetAnimTime(n\obj, angle*1.2445+2.0)
					} else {
						AnimateNPC(n, 636.0f, 646.0f, 0.4f, 0);
						if (bbEq(n->Frame, 646.0f)) SetNPCFrame(n, 2.0f);
						// Animate2(n\obj, AnimTime(n\obj), 636, 646, 0.4, False)
						// If AnimTime(n\obj)=646 Then SetAnimTime (n\obj, 2)
					}
					dist = Distance(EntityX(Collider), EntityZ(Collider), EntityX(n->Collider), EntityZ(n->Collider));

					if (Rand(700) == 1) PlaySound2(LoadTempSound("SFX\\SCP\\066\\Eric" + bbStr(Rand(1, 3)) + ".ogg"), Camera, n->Collider, 8.0f);

					if (dist < 1.0f + n->LastDist) n->State = float(Rand(2, 3));
				} else if (bbEq(n->State, 2.0f)) { // roll towards the player and make a sound, and then escape
					if (n->Frame < 647.0f) {
						angle = CurveAngle(0.0f, (AnimTime(n->obj) - 2.0f) / 1.2445f, 5.0f);

						if (angle < 5.0f || angle > 355.0f) {
							SetNPCFrame(n, 647.0f);
						} else {
							SetNPCFrame(n, angle * 1.2445f + 2.0f);
						}
						// SetAnimTime(n\obj, angle*1.2445+2.0)
						// If angle < 5 Or angle > 355 Then SetAnimTime(n\obj, 647)
					} else {
						if (bbEq(n->Frame, 683.0f)) {
							if (bbEq(n->State2, 0.0f)) {
								if (Rand(2) == 1) {
									PlaySound2(LoadTempSound("SFX\\SCP\\066\\Eric" + bbStr(Rand(1, 3)) + ".ogg"), Camera, n->Collider, 8.0f);
								} else {
									PlaySound2(LoadTempSound("SFX\\SCP\\066\\Notes" + bbStr(Rand(1, 6)) + ".ogg"), Camera, n->Collider, 8.0f);
								}

								switch (Rand(1, 6)) {
									case 1: {
										if (n->Sound2 == 0) n->Sound2 = LoadSound_Strict("SFX\\SCP\\066\\Beethoven.ogg");
										n->SoundChn2 = PlaySound2(n->Sound2, Camera, n->Collider);
										DeafTimer = float(70 * (45 + 15 * SelectedDifficulty->aggressiveNPCs));
										DeafPlayer = 1;
										CameraShake = 10.0f;
										break;
									}
									case 2: {
										n->State3 = float(Rand(700, 1400));
										break;
									}
									case 3: {
										for (d = bbFirst<Door>(); d != nullptr; d = bbAfter(d)) {
											if (d->locked == 0 && d->KeyCard == 0 && d->Code == "") {
												if (bbAbs(EntityX(d->frameobj) - EntityX(n->Collider)) < 16.0f) {
													if (bbAbs(EntityZ(d->frameobj) - EntityZ(n->Collider)) < 16.0f) {
														UseDoor(d, 0);
													}
												}
											}
										}
										break;
									}
									case 4: {
										if (PlayerRoom->roomTemplate->DisableDecals == 0) {
											CameraShake = 5.0f;
											de = CreateDecal(1, EntityX(n->Collider), 0.01f, EntityZ(n->Collider), 90.0f, float(Rand(360)), 0.0f);
											de->Size = 0.3f;
											UpdateDecals();
											PlaySound_Strict(LoadTempSound("SFX\\General\\BodyFall.ogg"));
											if (Distance(EntityX(Collider), EntityZ(Collider), EntityX(n->Collider), EntityZ(n->Collider)) < 0.8f) {
												Injuries += Rnd(0.3f, 0.5f);
											}
										}
										break;
									}
								}
							}

							n->State2 += FPSfactor;
							if (n->State2 > 70.0f) {
								n->State = 3.0f;
								n->State2 = 0.0f;
							}
						} else {
							n->CurrSpeed = CurveValue(n->Speed * 1.5f, n->CurrSpeed, 10.0f);
							PointEntity(n->obj, Collider);
							// angle = CurveAngle(EntityYaw(n\obj), EntityYaw(n\Collider), 10);1.0/Max(n\CurrSpeed,0.0001))
							RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj) - 180.0f, EntityYaw(n->Collider), 10.0f), 0.0f);

							AnimateNPC(n, 647.0f, 683.0f, n->CurrSpeed * 25.0f, 0);
							// Animate2(n\obj, AnimTime(n\obj), 647, 683, n\CurrSpeed*25, False)

							MoveEntity(n->Collider, 0.0f, 0.0f, -n->CurrSpeed * FPSfactor);
						}
					}
				} else if (bbEq(n->State, 3.0f)) {
					PointEntity(n->obj, Collider);
					angle = CurveAngle(EntityYaw(n->obj) + n->Angle - 180.0f, EntityYaw(n->Collider), 10.0f); // 1.0/Max(n\CurrSpeed,0.0001))
					RotateEntity(n->Collider, 0.0f, angle, 0.0f);

					n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 10.0f);
					MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

					// Animate2(n\obj, AnimTime(n\obj), 684, 647, -n\CurrSpeed*25)

					if (Rand(100) == 1) n->Angle = Rnd(-20.0f, 20.0f);

					n->State2 += FPSfactor;
					if (n->State2 > 250.0f) {
						AnimateNPC(n, 684.0f, 647.0f, -n->CurrSpeed * 25.0f, 0);
						// Animate2(n\obj, AnimTime(n\obj), 684, 647, -n\CurrSpeed*25, False)
						if (bbEq(n->Frame, 647.0f)) {
							n->State = 0.0f;
							n->State2 = 0.0f;
						}
					} else {
						AnimateNPC(n, 684.0f, 647.0f, -n->CurrSpeed * 25.0f);

						// Animate2(n\obj, AnimTime(n\obj), 684, 647, -n\CurrSpeed*25)
					}
				}

				if (n->State > 1.0f) {
					if (n->Sound == 0) n->Sound = LoadSound_Strict("SFX\\SCP\\066\\Rolling.ogg");
					if (n->SoundChn != 0) {
						if (ChannelPlaying(n->SoundChn)) {
							n->SoundChn = LoopSound2(n->Sound, n->SoundChn, Camera, n->Collider, 20.0f);
						}
					} else {
						n->SoundChn = PlaySound2(n->Sound, Camera, n->Collider, 20.0f);
					}
				} else if (n->SoundChn != 0 && !ChannelPlaying(n->SoundChn)) {
					n->SoundChn = 0; // the rolling sound has ended: let the next roll play it again
				}

				// If n\SoundChn2<>0 Then
				//	If ChannelPlaying(n\SoundChn2) Then
				//		n\SoundChn2 = LoopSound2(n\Sound2, n\SoundChn2, Camera, n\Collider, 20)
				//		BlurTimer = Max((5.0-dist)*300,0)
				//	EndIf
				// EndIf

				if (n->State3 > 0.0f) {
					n->State3 -= FPSfactor;
					LightVolume = TempLightVolume - TempLightVolume * Min(Max(n->State3 / 500.0f, 0.01f), 0.6f);
					HeartBeatRate = Max(HeartBeatRate, 130.0f);
					HeartBeatVolume = Max(HeartBeatVolume, Min(n->State3 / 1000.0f, 1.0f));
				}

				if (ChannelPlaying(n->SoundChn2)) {
					UpdateSoundOrigin2(n->SoundChn2, Camera, n->Collider, 20.0f);
					BlurTimer = Max((5.0f - dist) * 300.0f, 0.0f);
				}

				PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.2f, EntityZ(n->Collider));

				RotateEntity(n->obj, EntityPitch(n->Collider) - 90.0f, EntityYaw(n->Collider), 0.0f);
				break;
			}
			case NPCtype966: {
				dist = EntityDistance(n->Collider, Collider);

				if (dist < HideDistance) {
					// n\state = the "general" state (idle/wander/attack/echo etc)
					// n\state2 = timer for doing raycasts

					prevFrame = n->Frame;

					if (n->Sound > 0) {
						temp = 0;
						// the ambient sound gets louder when the npcs are attacking
						if (n->State > 0.0f) temp = 1;

						n->SoundChn = LoopSound2(n->Sound, n->SoundChn, Camera, Camera, 10.0f, float(temp));
					}

					temp = bbInt(Rnd(-1.0f, 1.0f));
					PositionEntity(n->obj, EntityX(n->Collider, 1), EntityY(n->Collider, 1) - 0.2f, EntityZ(n->Collider, 1));
					RotateEntity(n->obj, -90.0f, EntityYaw(n->Collider), 0.0f);

					if (WearingNightVision == 0) {
						HideEntity(n->obj);
						if (dist < 1.0f && n->Reload <= 0.0f && MsgTimer <= 0.0f) {
							switch (Rand(6)) {
								case 1: {
									Msg = "You feel something breathing right next to you.";
									break;
								}
								case 2: {
									Msg = Chr(34) + "It feels like something's in this room with me." + Chr(34);
									break;
								}
								case 3: {
									Msg = "You feel like something is here with you, but you do not see anything.";
									break;
								}
								case 4: {
									Msg = Chr(34) + "Is my mind playing tricks on me or is there someone else here?" + Chr(34);
									break;
								}
								case 5: {
									Msg = "You feel like something is following you.";
									break;
								}
								case 6: {
									Msg = "You can feel something near you, but you are unable to see it. Perhaps its time is now.";
									break;
								}
							}
							n->Reload = 1400.0f;
							MsgTimer = 560.0f;
						}
						n->Reload -= FPSfactor;

					} else {
						ShowEntity(n->obj);
					}

					if (n->State3 > 350.0f) {
						// n\State = 1
						if (n->State3 < 1000.0f) {
							for (n2 = bbFirst<Npc>(); n2 != nullptr; n2 = bbAfter(n2)) {
								if (n2->NPCtype == n->NPCtype) n2->State3 = 1000.0f;
							}
						}

						n->State = Max(n->State, 8.0f);
						n->State3 = 1000.0f;
					}

					if (Stamina < 10.0f) {
						n->State3 += FPSfactor;
					} else if (n->State3 < 900.0f) {
						n->State3 = Max(n->State3 - FPSfactor * 0.2f, 0.0f);
					}

					if (bbNe(n->State, 10.0f)) {
						n->LastSeen = 0;
					}

					if (bbEq(n->State, 0.0f)) { // idle, standing
						// If n\Frame>2300.0 Then
						if (n->Frame > 556.0f) {
							// AnimateNPC(n, 2391, 2416, 1.0, False)
							// If n\Frame>2415.0 Then SetNPCFrame(n, 201)
							AnimateNPC(n, 628.0f, 652.0f, 0.25f, 0);
							if (n->Frame > 651.0f) SetNPCFrame(n, 2.0f);
						} else {
							// AnimateNPC(n, 201, 1015, 1.0, False)
							AnimateNPC(n, 2.0f, 214.0f, 0.25f, 0);

							// echo/stare/walk around periodically
							// If n\Frame>1014.0 Then
							if (n->Frame > 213.0f) {
								if (Rand(3) == 1 && dist < 4.0f) {
									n->State = float(Rand(1, 4));
								} else {
									n->State = float(Rand(5, 6));
								}
							}

							// echo if player gets close
							if (dist < 2.0f) {
								n->State = float(Rand(1, 4));
							}
						}

						n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 10.0f);

						MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed);

					} else if (bbEq(n->State, 1.0f) || bbEq(n->State, 2.0f)) { // echo
						//							If n\State=1 Then
						//								AnimateNPC(n, 1015, 1180, 1.0, False)
						//								If n\Frame > 1179.0 Then n\State = 0
						//							Else
						//								AnimateNPC(n, 1180, 1379, 1.0, False)
						//								If n\Frame > 1378.0 Then n\State = 0
						//							EndIf
						AnimateNPC(n, 214.0f, 257.0f, 0.25f, 0);
						if (n->Frame > 256.0f) n->State = 0.0f;

						// If n\Frame>1029.0 And prevFrame<=1029.0 Or n\Frame>1203.0 And prevFrame<=1203.0 Then
						if (n->Frame > 228.0f && prevFrame <= 228.0f) {
							PlaySound2(LoadTempSound("SFX\\SCP\\966\\Echo" + bbStr(Rand(1, 3)) + ".ogg"), Camera, n->Collider);
						}

						angle = VectorYaw(EntityX(Collider) - EntityX(n->Collider), 0.0f, EntityZ(Collider) - EntityZ(n->Collider));
						RotateEntity(n->Collider, 0.0f, CurveAngle(angle, EntityYaw(n->Collider), 20.0f), 0.0f);

						if (n->State3 < 900.0f) {
							BlurTimer = (Sin(float(MilliSecs2() / 50)) + 1.0f) * 200.0f / dist;

							if (WearingNightVision > 0) GiveAchievement(Achv::Scp966);

							if (!Wearing714 && WearingGasMask < 3 && WearingHazmat < 3 && dist < 16.0f) {
								BlinkEffect = Max(BlinkEffect, 1.5f);
								BlinkEffectTimer = 1000.0f;

								const float prevStaminaEffect = StaminaEffect; // the message announces the onset of the drain
								StaminaEffect = 2.0f;
								StaminaEffectTimer = 1000.0f;

								if (MsgTimer <= 0.0f && prevStaminaEffect < 1.5f) {
									switch (Rand(4)) {
										case 1: {
											Msg = "You feel exhausted.";
											break;
										}
										case 2: {
											Msg = Chr(34) + "Could really go for a nap now..." + Chr(34);
											break;
										}
										case 3: {
											Msg = Chr(34) + "If I wasn't in this situation I would take a nap somewhere." + Chr(34);
											break;
										}
										case 4: {
											Msg = "You feel restless.";
											break;
										}
									}

									MsgTimer = 490.0f;
								}
							}
						}

					} else if (bbEq(n->State, 3.0f) || bbEq(n->State, 4.0f)) { // stare at player
						//							If n\State=3 Then
						//								AnimateNPC(n, 1379.0, 1692.0, 1.0, False)
						//
						//								If n\Frame>1691.0 Then n\State = 0
						//							Else
						//								AnimateNPC(n, 1692.0, 2156.0, 1.0, False)
						//
						//								If n\Frame>2155.0 Then n\State = 0
						//							EndIf
						if (bbEq(n->State, 3.0f)) {
							AnimateNPC(n, 257.0f, 332.0f, 0.25f, 0);
							if (n->Frame > 331.0f) n->State = 0.0f;
						} else {
							AnimateNPC(n, 332.0f, 457.0f, 0.25f, 0);
							if (n->Frame > 456.0f) n->State = 0.0f;
						}

						// If n\Frame>1393.0 And prevFrame<=1393.0 Or n\Frame>1589.0 And prevFrame<=1589.0 Or n\Frame>2000.0 And prevFrame<=2000.0 Then
						if (((((n->Frame > 271.0f && prevFrame <= 271.0f) || n->Frame > 354.0f || n->Frame > 314.0f) && prevFrame <= 314.0f) || n->Frame > 301.0f) && prevFrame <= 301.0f) {
							PlaySound2(LoadTempSound("SFX\\SCP\\966\\Idle" + bbStr(Rand(1, 3)) + ".ogg"), Camera, n->Collider);
						}

						angle = VectorYaw(EntityX(Collider) - EntityX(n->Collider), 0.0f, EntityZ(Collider) - EntityZ(n->Collider));
						RotateEntity(n->Collider, 0.0f, CurveAngle(angle, EntityYaw(n->Collider), 20.0f), 0.0f);
					} else if (bbEq(n->State, 5.0f) || bbEq(n->State, 6.0f) || bbEq(n->State, 8.0f)) { // walking or chasing
						// If n\Frame<2343.0 Then
						if (n->Frame < 580.0f && n->Frame > 214.0f) { // start walking
							// AnimateNPC(n, 2319, 2343, 0.5, False)
							AnimateNPC(n, 556.0f, 580.0f, 0.25f, 0);
						} else {
							// AnimateNPC(n, 2343, 2391, n\CurrSpeed*25.0)
							if (n->CurrSpeed >= 0.005f) {
								AnimateNPC(n, 580.0f, 628.0f, n->CurrSpeed * 25.0f);
							} else {
								AnimateNPC(n, 2.0f, 214.0f, 0.25f);
							}

							// chasing the player
							if (bbEq(n->State, 8.0f) && dist < 32.0f) {
								if (n->PathTimer <= 0.0f) {
									n->PathStatus = FindPath(n, EntityX(Collider, 1), EntityY(Collider, 1), EntityZ(Collider, 1));
									n->PathTimer = 400.0f;
									n->CurrSpeed = 0.0f;
								}
								n->PathTimer = Max(n->PathTimer - FPSfactor, 0.0f);

								if (!EntityVisible(n->Collider, Collider)) {
									if (n->PathStatus == 2) {
										n->CurrSpeed = 0.0f;
										// SetNPCFrame(n,201)
										SetNPCFrame(n, 2.0f);
									} else if (n->PathStatus == 1) {
										if (n->Path[n->PathLocation] == nullptr) {
											if (n->PathLocation > 19) {
												n->PathLocation = 0;
												n->PathStatus = 0;
											} else {
												n->PathLocation++;
											}
										} else {
											n->Angle = VectorYaw(EntityX(n->Path[n->PathLocation]->obj, 1) - EntityX(n->Collider), 0.0f, EntityZ(n->Path[n->PathLocation]->obj, 1) - EntityZ(n->Collider));
											// RotateEntity n\Collider,0.0,CurveAngle(angle,EntityYaw(n\Collider),10.0),0.0

											dist2 = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

											temp = 1;
											if (dist2 < 0.8f) {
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
												if (dist2 < 0.3f) n->PathLocation++;
											}

											if (temp == 0) {
												n->PathStatus = 0;
												n->PathLocation = 0;
												n->PathTimer = 400.0f;
											}
										}

										n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 10.0f);
									} else if (n->PathStatus == 0) {
										n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 10.0f);
									}
								} else {
									n->Angle = VectorYaw(EntityX(Collider) - EntityX(n->Collider), 0.0f, EntityZ(Collider) - EntityZ(n->Collider));
									n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 10.0f);

									if (dist < 1.0f) n->State = 10.0f;
								}
							} else {
								if (double(MilliSecs2()) > n->State2 && dist < 16.0f) {
									HideEntity(n->Collider);
									EntityPick(n->Collider, 1.5f);
									if (PickedEntity() != 0) {
										n->Angle = EntityYaw(n->Collider) + Rnd(80.0f, 110.0f);
									}
									ShowEntity(n->Collider);

									n->State2 = float(MilliSecs2() + 1000);

									if (Rand(5) == 1) n->State = 0.0f;
								}

								n->CurrSpeed = CurveValue(n->Speed * 0.5f, n->CurrSpeed, 20.0f);
							}

							if ((prevFrame < 604.0f && n->Frame >= 604.0f) || (prevFrame < 627.0f && n->Frame >= 627.0f)) {
								float tmp26 = Rnd(0.5f, 0.7f);
								PlaySound2(StepSFX(4, 0, Rand(0, 3)), Camera, n->Collider, 7.0f, tmp26);
							}

							RotateEntity(n->Collider, 0.0f, CurveAngle(n->Angle, EntityYaw(n->Collider), 10.0f), 0.0f);

							MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);
						}
					} else if (bbEq(n->State, 10.0f)) { // attack
						if (n->LastSeen == 0) {
							PlaySound2(LoadTempSound("SFX\\SCP\\966\\Echo" + bbStr(Rand(1, 3)) + ".ogg"), Camera, n->Collider);
							n->LastSeen = 1;
						}

						// If n\Frame>2300.0 Then
						if (n->Frame > 557.0f) {
							// AnimateNPC(n, 2391, 2416, 1.0, False
							AnimateNPC(n, 628.0f, 652.0f, 0.25f, 0);
							// If n\Frame>2415.0 Then
							if (n->Frame > 651.0f) {
								switch (Rand(3)) {
									case 1: {
										// SetNPCFrame(n, 2160)
										SetNPCFrame(n, 458.0f);
										break;
									}
									case 2: {
										// SetNPCFrame(n, 2192)
										SetNPCFrame(n, 488.0f);
										break;
									}
									case 3: {
										// SetNPCFrame(n, 2221)
										SetNPCFrame(n, 518.0f);
										break;
									}
								}
							}
						} else {
							//								If n\Frame <= 2191 Then
							//									AnimateNPC(n, 2160, 2191, 0.3, False)
							//									If n\Frame > 2190 Then n\State = 8
							//								ElseIf n\Frame <= 2220
							//									AnimateNPC(n, 2192, 2220, 0.3, False)
							//									If n\Frame > 2219 Then n\State = 8
							//								ElseIf n\Frame <= 2260
							//									AnimateNPC(n, 2221, 2260, 0.3, False)
							//									If n\Frame > 2259 Then n\State = 8
							//								EndIf

							if (n->Frame <= 487.0f) {
								AnimateNPC(n, 458.0f, 487.0f, 0.3f, 0);
								if (n->Frame > 486.0f) n->State = 8.0f;
							} else if (n->Frame <= 517.0f) {
								AnimateNPC(n, 488.0f, 517.0f, 0.3f, 0);
								if (n->Frame > 516.0f) n->State = 8.0f;
							} else if (n->Frame <= 557.0f) {
								AnimateNPC(n, 518.0f, 557.0f, 0.3f, 0);
								if (n->Frame > 556.0f) n->State = 8.0f;
							}
						}

						if (dist < 1.0f) {
							// If n\Frame>2173.0 And prevFrame<=2173.0 Or n\Frame>2203.0 And prevFrame<=2203.0 Or n\Frame>2227.0 And prevFrame<=2227.0 Then
							if (((((n->Frame > 470.0f && prevFrame <= 470.0f) || n->Frame > 500.0f) && prevFrame <= 500.0f) || n->Frame > 527.0f) && prevFrame <= 527.0f) {
								PlaySound2(LoadTempSound("SFX\\General\\Slash" + bbStr(Rand(1, 2)) + ".ogg"), Camera, n->Collider);
								Injuries += Rnd(0.5f, 1.0f);
							}
						}

						n->Angle = VectorYaw(EntityX(Collider) - EntityX(n->Collider), 0.0f, EntityZ(Collider) - EntityZ(n->Collider));
						RotateEntity(n->Collider, 0.0f, CurveAngle(n->Angle, EntityYaw(n->Collider), 30.0f), 0.0f);
					}
				} else {
					HideEntity(n->obj);
					if (Rand(600) == 1) {
						TeleportCloser(n);
					}
				}

				break;
			}
			case NPCtype1048a: {

				if (bbEq(n->State, 1.0f)) {
					n->PathStatus = FindPath(n, n->EnemyX, n->EnemyY + 0.1f, n->EnemyZ);
					// 649, 677
				}
				break;
			}
			case NPCtype1499: {
				// n\State: Current State of the NPC
				// n\State2: A second state variable (dependend on the current NPC's n\State)
				// n\State3: Determines if the NPC will always be aggressive against the player
				// n\PrevState: Determines the type/behaviour of the NPC
				//	0 = Normal / Citizen
				//	1 = Stair guard / Guard next to king
				//	2 = King
				//	3 = Front guard

				prevFrame = n->Frame;

				if (bbEq(n->Idle, 0.0f) & (EntityDistance(n->Collider, Collider) < HideDistance * 3.0f)) {
					if (n->PrevState == 0) {
						if (bbEq(n->State, 0.0f) || bbEq(n->State, 2.0f)) {
							for (n2 = bbFirst<Npc>(); n2 != nullptr; n2 = bbAfter(n2)) {
								if (n2->NPCtype == n->NPCtype && n2 != n) {
									if (bbNe(n2->State, 0.0f) && bbNe(n2->State, 2.0f)) {
										if (n2->PrevState == 0) {
											n->State = 1.0f;
											n->State2 = 0.0f;
											break;
										}
									}
								}
							}
						}
					}

					if (bbEq(n->State, 0.0f)) {
						if (n->PrevState == 0) {
							if (bbEq(n->CurrSpeed, 0.0f)) {
								if (bbEq(n->Reload, 0.0f)) {
									if (n->State2 < 500.0f * Rnd(1.0f, 3.0f)) {
										n->CurrSpeed = 0.0f;
										n->State2 += FPSfactor;
									} else {
										if (bbEq(n->CurrSpeed, 0.0f)) n->CurrSpeed += 0.0001f;
									}
								} else {
									if (n->State2 < 1500.0f) {
										n->CurrSpeed = 0.0f;
										n->State2 += FPSfactor;
									} else {
										if (n->Target != nullptr) {
											if (n->Target->Target != nullptr) {
												n->Target->Target = nullptr;
											}
											n->Target->Reload = 0.0f;
											n->Target->Angle += Rnd(-45.0f, 45.0f);
											n->Target = nullptr;
											n->Reload = 0.0f;
											n->Angle += Rnd(-45.0f, 45.0f);
										}
										if (bbEq(n->CurrSpeed, 0.0f)) n->CurrSpeed += 0.0001f;
									}
								}
							} else {
								if (n->Target != nullptr) {
									n->State2 = 0.0f;
								}

								if (n->State2 < 10000.0f * Rnd(1.0f, 3.0f)) {
									n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 10.0f);
									n->State2 += FPSfactor;
								} else {
									n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 50.0f);
								}

								RotateEntity(n->Collider, 0.0f, CurveAngle(n->Angle, EntityYaw(n->Collider), 10.0f), 0.0f);

								if (n->Target == nullptr) {
									if (Rand(200) == 1) n->Angle += Rnd(-45.0f, 45.0f);

									HideEntity(n->Collider);
									EntityPick(n->Collider, 1.5f);
									if (PickedEntity() != 0) {
										n->Angle = EntityYaw(n->Collider) + Rnd(80.0f, 110.0f);
									}
									ShowEntity(n->Collider);
								} else {
									n->Angle = EntityYaw(n->Collider) + DeltaYaw(n->Collider, n->Target->Collider);
									if (EntityDistance(n->Collider, n->Target->Collider) < 1.5f) {
										n->CurrSpeed = 0.0f;
										n->Target->CurrSpeed = 0.0f;
										n->Reload = 1.0f;
										n->Target->Reload = 1.0f;
										temp = Rand(0, 2);
										if (temp == 0) {
											SetNPCFrame(n, 296.0f);
										} else if (temp == 1) {
											SetNPCFrame(n, 856.0f);
										} else {
											SetNPCFrame(n, 905.0f);
										}
										temp = Rand(0, 2);
										if (temp == 0) {
											SetNPCFrame(n->Target, 296.0f);
										} else if (temp == 1) {
											SetNPCFrame(n->Target, 856.0f);
										} else {
											SetNPCFrame(n->Target, 905.0f);
										}
									}
								}
							}
						} else {
							RotateEntity(n->Collider, 0.0f, CurveAngle(n->Angle, EntityYaw(n->Collider), 10.0f), 0.0f);
						}

						if (bbEq(n->CurrSpeed, 0.0f)) {
							if (bbEq(n->Reload, 0.0f) && n->PrevState != 2) {
								AnimateNPC(n, 296.0f, 320.0f, 0.2f);
							} else if (bbEq(n->Reload, 0.0f) && n->PrevState == 2) {
								// 509-533
								// 534-601
								if (n->Frame <= 532.5f) {
									AnimateNPC(n, 509.0f, 533.0f, 0.2f, 0);
								} else if (n->Frame > 533.5f && n->Frame <= 600.5f) {
									AnimateNPC(n, 534.0f, 601.0f, 0.2f, 0);
								} else {
									temp = Rand(0, 1);
									if (temp == 0) {
										SetNPCFrame(n, 509.0f);
									} else {
										SetNPCFrame(n, 534.0f);
									}
								}
								// SetNPCFrame(n,855)
							} else {
								if (n->PrevState == 2) {
									AnimateNPC(n, 713.0f, 855.0f, 0.2f, 0);
									if (n->Frame > 833.5f) {
										PointEntity(n->obj, Collider);
										RotateEntity(n->Collider, 0.0f, CurveAngle(n->Angle, EntityYaw(n->Collider), 10.0f), 0.0f);
									}
								} else if (n->PrevState == 1) {
									AnimateNPC(n, 602.0f, 712.0f, 0.2f, 0);
									if (n->Frame > 711.5f) {
										n->Reload = 0.0f;
									}
								} else {
									if (n->Frame <= 319.5f) {
										AnimateNPC(n, 296.0f, 320.0f, 0.2f, 0);
										// 856-904
									} else if (n->Frame > 320.5f && n->Frame < 903.5f) {
										AnimateNPC(n, 856.0f, 904.0f, 0.2f, 0);
										// 905-953
									} else if (n->Frame > 904.5f && n->Frame < 952.5f) {
										AnimateNPC(n, 905.0f, 953.0f, 0.2f, 0);
									} else {
										temp = Rand(0, 2);
										if (temp == 0) {
											SetNPCFrame(n, 296.0f);
										} else if (temp == 1) {
											SetNPCFrame(n, 856.0f);
										} else {
											SetNPCFrame(n, 905.0f);
										}
									}
								}
							}
						} else {
							if (n->ID % 2 == 0) {
								AnimateNPC(n, 1.0f, 62.0f, n->CurrSpeed * 28.0f);
							} else {
								AnimateNPC(n, 100.0f, 167.0f, n->CurrSpeed * 28.0f);
							}
							if (n->PrevState == 0) {
								if (n->Target == nullptr) {
									if (Rand(1, 1200) == 1) {
										for (n2 = bbFirst<Npc>(); n2 != nullptr; n2 = bbAfter(n2)) {
											if (n2 != n) {
												if (n2->NPCtype == n->NPCtype) {
													if (n2->Target == nullptr) {
														if (n2->PrevState == 0) {
															if (EntityDistance(n->Collider, n2->Collider) < 20.0f) {
																n->Target = n2;
																n2->Target = n;
																n->Target->CurrSpeed += 0.0001f;
																break;
															}
														}
													}
												}
											}
										}
									}
								}
							}
						}

						// randomly play the "screaming animation" and revert back to state 0
						if (n->Target == nullptr && n->PrevState == 0) {
							if (Rand(5000) == 1) {
								n->State = 2.0f;
								n->State2 = 0.0f;

								if (!ChannelPlaying(n->SoundChn)) {
									dist = EntityDistance(n->Collider, Collider);
									if (dist < 20.0f) {
										if (n->Sound != 0) {
											FreeSound_Strict(n->Sound);
											n->Sound = 0;
										}
										n->Sound = LoadSound_Strict("SFX\\SCP\\1499\\Idle" + bbStr(Rand(1, 4)) + ".ogg");
										n->SoundChn = PlaySound2(n->Sound, Camera, n->Collider, 20.0f);
									}
								}
							}

							if (n->ID % 2 == 0 && !NoTarget) {
								dist = EntityDistance(n->Collider, Collider);
								if (dist < 10.0f) {
									if (EntityVisible(n->Collider, Collider)) {
										// play the "screaming animation"
										n->State = 2.0f;
										if (dist < 5.0f) {
											if (n->Sound != 0) {
												FreeSound_Strict(n->Sound);
												n->Sound = 0;
											}
											n->Sound = LoadSound_Strict("SFX\\SCP\\1499\\Triggered.ogg");
											n->SoundChn = PlaySound2(n->Sound, Camera, n->Collider, 20.0f);

											n->State2 = 1.0f; // if player is too close, switch to attack after screaming

											for (n2 = bbFirst<Npc>(); n2 != nullptr; n2 = bbAfter(n2)) {
												// If n2\NPCtype = n\NPCtype And n2 <> n And (n\ID Mod 2 = 0) Then
												if (n2->NPCtype == n->NPCtype && n2 != n) {
													if (n2->PrevState == 0) {
														n2->State = 1.0f;
														n2->State2 = 0.0f;
													}
												}
											}
										} else {
											n->State2 = 0.0f; // otherwise keep idling
										}

										n->Frame = 203.0f;
									}
								}
							}
						} else if (n->PrevState == 1) {
							dist = EntityDistance(n->Collider, Collider);
							if (!NoTarget) {
								if (dist < 4.0f) {
									if (EntityVisible(n->Collider, Collider)) {
										if (n->Sound != 0) {
											FreeSound_Strict(n->Sound);
											n->Sound = 0;
										}
										n->Sound = LoadSound_Strict("SFX\\SCP\\1499\\Triggered.ogg");
										n->SoundChn = PlaySound2(n->Sound, Camera, n->Collider, 20.0f);

										n->State = 1.0f;

										n->Frame = 203.0f;
									}
								}
							}
						}
					} else if (bbEq(n->State, 1.0f)) { // attacking the player
						if (NoTarget) n->State = 0.0f;

						if (PlayerRoom->roomTemplate->Name == "dimension1499" && n->PrevState == 0) {
							ShouldPlay = 19;
						}

						PointEntity(n->obj, Collider);
						RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);

						dist = EntityDistance(n->Collider, Collider);

						if (bbEq(n->State2, 0.0f)) {
							if (n->PrevState == 1) {
								n->CurrSpeed = CurveValue(n->Speed * 2.0f, n->CurrSpeed, 10.0f);
								if (n->Target != nullptr) {
									n->Target->State = 1.0f;
								}
							} else {
								n->CurrSpeed = CurveValue(n->Speed * 1.75f, n->CurrSpeed, 10.0f);
							}

							if (n->ID % 2 == 0) {
								AnimateNPC(n, 1.0f, 62.0f, n->CurrSpeed * 28.0f);
							} else {
								AnimateNPC(n, 100.0f, 167.0f, n->CurrSpeed * 28.0f);
							}
						}

						if (dist < 0.75f) {
							if (n->ID % 2 == 0 || bbEq(n->State3, 1.0f) || n->PrevState == 1 || n->PrevState == 3 || n->PrevState == 4) {
								n->State2 = float(Rand(1, 2));
								n->State = 3.0f;
								if (bbEq(n->State2, 1.0f)) {
									SetNPCFrame(n, 63.0f);
								} else {
									SetNPCFrame(n, 168.0f);
								}
							} else {
								n->State = 4.0f;
							}
						}
					} else if (bbEq(n->State, 2.0f)) { // play the "screaming animation" and switch to n\state2 after it's finished
						n->CurrSpeed = 0.0f;
						AnimateNPC(n, 203.0f, 295.0f, 0.1f, 0);

						if (n->Frame > 294.0f) {
							n->State = n->State2;
						}
					} else if (bbEq(n->State, 3.0f)) { // slashing at the player
						n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 5.0f);
						dist = EntityDistance(n->Collider, Collider);
						if (bbEq(n->State2, 1.0f)) {
							AnimateNPC(n, 63.0f, 100.0f, 0.6f, 0);
							if (prevFrame < 89.0f && n->Frame >= 89.0f) {
								if ((dist > 0.85f) | (bbAbs(DeltaYaw(n->Collider, Collider)) > 60.0f)) {
									// Miss
								} else {
									Injuries += Rnd(0.75f, 1.5f);
									PlaySound2(LoadTempSound("SFX\\General\\Slash" + bbStr(Rand(1, 2)) + ".ogg"), Camera, n->Collider);
									if (Injuries > 10.0f) {
										Kill();
										if (PlayerRoom->roomTemplate->Name == "dimension1499") {
											DeathMSG = "All personnel situated within Evacuation Shelter LC-2 during the breach have been administered ";
											DeathMSG += "Class-B amnestics due to Incident 1499-E. The Class D subject involved in the event ";
											DeathMSG += "died shortly after being shot by Agent [REDACTED].";
										} else {
											DeathMSG = "An unidentified male and a deceased Class D subject were discovered in [REDACTED] by the Nine-Tailed Fox. ";
											DeathMSG += "The man was described as highly agitated and seemed to only speak Russian. ";
											DeathMSG += "He's been taken into a temporary holding area at [REDACTED] while waiting for a translator to arrive.";
										}
									}
								}
							} else if (n->Frame >= 99.0f) {
								n->State2 = 0.0f;
								n->State = 1.0f;
							}
						} else {
							AnimateNPC(n, 168.0f, 202.0f, 0.6f, 0);
							if (prevFrame < 189.0f && n->Frame >= 189.0f) {
								if ((dist > 0.85f) | (bbAbs(DeltaYaw(n->Collider, Collider)) > 60.0f)) {
									// Miss
								} else {
									Injuries += Rnd(0.75f, 1.5f);
									PlaySound2(LoadTempSound("SFX\\General\\Slash" + bbStr(Rand(1, 2)) + ".ogg"), Camera, n->Collider);
									if (Injuries > 10.0f) {
										Kill();
										if (PlayerRoom->roomTemplate->Name == "dimension1499") {
											DeathMSG = "All personnel situated within Evacuation Shelter LC-2 during the breach have been administered ";
											DeathMSG += "Class-B amnestics due to Incident 1499-E. The Class D subject involved in the event ";
											DeathMSG += "died shortly after being shot by Agent [REDACTED].";
										} else {
											DeathMSG = "An unidentified male and a deceased Class D subject were discovered in [REDACTED] by the Nine-Tailed Fox. ";
											DeathMSG += "The man was described as highly agitated and seemed to only speak Russian. ";
											DeathMSG += "He's been taken into a temporary holding area at [REDACTED] while waiting for a translator to arrive.";
										}
									}
								}
							} else if (n->Frame >= 201.0f) {
								n->State2 = 0.0f;
								n->State = 1.0f;
							}
						}
					} else if (bbEq(n->State, 4.0f)) { // standing in front of the player
						dist = EntityDistance(n->Collider, Collider);
						n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 5.0f);
						AnimateNPC(n, 296.0f, 320.0f, 0.2f);

						PointEntity(n->obj, Collider);
						RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);

						if (dist > 0.85f) {
							n->State = 1.0f;
						}
					}

					if (int(n->SoundChn != 0) & ChannelPlaying(n->SoundChn)) {
						UpdateSoundOrigin(n->SoundChn, Camera, n->Collider, 20.0f);
					}

					MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

					RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider) - 180.0f, 0.0f);
					PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.2f, EntityZ(n->Collider));

					ShowEntity(n->obj);
				} else {
					HideEntity(n->obj);
				}

				break;
			}
			case NPCtype008: {
				// n\State: Main State
				// n\State2: A timer used for the player detection
				// n\State3: A timer for making the NPC idle (if the player escapes during that time)

				if (!n->IsDead) {
					if (bbEq(n->State, 0.0f)) {
						EntityType(n->Collider, HIT_DEAD);
					} else {
						EntityType(n->Collider, HIT_PLAYER);
					}

					prevFrame = n->Frame;

					n->BlinkTimer = 1.0f;

					if (bbEq(n->State, 0.0f)) { // Lying next to the wall
						SetNPCFrame(n, 11.0f);
					} else if (bbEq(n->State, 1.0f)) { // Standing up
						AnimateNPC(n, 11.0f, 32.0f, 0.1f, 0);
						if (n->Frame >= 29.0f) {
							n->State = 2.0f;
						}
					} else if (bbEq(n->State, 2.0f)) { // Being active
						PlayerSeeAble = MeNPCSeesPlayer(n);
						if (PlayerSeeAble == 1 || n->State2 > 0.0f) {
							if (PlayerSeeAble == 1) {
								n->State2 = 140.0f;
							} else {
								n->State2 = Max(n->State2 - FPSfactor, 0.0f);
							}
							PointEntity(n->obj, Collider);
							RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);

							AnimateNPC(n, 64.0f, 93.0f, n->CurrSpeed * 30.0f);
							n->CurrSpeed = CurveValue(n->Speed * 0.7f, n->CurrSpeed, 20.0f);
							MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

							if (EntityDistance(n->Collider, Collider) < 1.0f) {
								if (bbAbs(DeltaYaw(n->Collider, Collider)) <= 60.0f) {
									n->State = 3.0f;
								}
							}

							n->PathTimer = 0.0f;
							n->PathStatus = 0;
							n->PathLocation = 0;
							n->State3 = 0.0f;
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
									RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);

									AnimateNPC(n, 64.0f, 93.0f, n->CurrSpeed * 30.0f);
									n->CurrSpeed = CurveValue(n->Speed * 0.7f, n->CurrSpeed, 20.0f);
									MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

									// opens doors in front of him
									dist2 = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);
									if (dist2 < 0.6f) {
										temp = 1;
										if (n->Path[n->PathLocation]->door != nullptr) {
											if (!n->Path[n->PathLocation]->door->IsElevatorDoor) {
												if (n->Path[n->PathLocation]->door->locked || n->Path[n->PathLocation]->door->KeyCard > 0 || n->Path[n->PathLocation]->door->Code != "") {
													temp = 0;
												} else {
													if (n->Path[n->PathLocation]->door->open == 0) UseDoor(n->Path[n->PathLocation]->door, 0);
												}
											}
										}
										if (int(dist2 < 0.2f) & temp) {
											n->PathLocation++;
										} else if (dist2 < 0.5f && !temp) {
											n->PathStatus = 0;
											n->PathTimer = 0.0f;
										}
									}

									// If Rand(100)=3
									//	n\PathStatus = FindPath(n,EntityX(Collider),EntityY(Collider),EntityZ(Collider))
									// EndIf
								}
							} else {
								AnimateNPC(n, 323.0f, 344.0f, 0.2f, 1);
								n->CurrSpeed = 0.0f;
								if (n->PathTimer < 350.0f) {
									n->PathTimer += Rnd(1.0f, float(2 + 2 * SelectedDifficulty->aggressiveNPCs)) * FPSfactor;
								} else {
									n->PathStatus = FindPath(n, EntityX(Collider), EntityY(Collider), EntityZ(Collider));
									n->PathTimer = 0.0f;
								}
							}

							if (EntityDistance(n->Collider, Collider) > HideDistance) {
								if (n->State3 < double(70 * (15 + 10 * SelectedDifficulty->aggressiveNPCs))) {
									n->State3 += FPSfactor;
								} else {
									DebugLog("SCP-008-1 IDLE");
									n->Idle = 25200.0f; // 70*(6*60): idle for 6 minutes (3 on aggressive), counted down in State 4
									n->State = 4.0f;
								}
							}
						}

						if (n->CurrSpeed > 0.005f) {
							if ((prevFrame < 80.0f && n->Frame >= 80.0f) || (prevFrame > 92.0f && n->Frame < 65.0f)) {
								float tmp27 = Rnd(0.3f, 0.5f);
								PlaySound2(StepSFX(0, 0, Rand(0, 7)), Camera, n->Collider, 8.0f, tmp27);
							}
						}

						n->SoundChn = LoopSound2(n->Sound, n->SoundChn, Camera, n->Collider);
					} else if (bbEq(n->State, 3.0f)) { // Attacking
						AnimateNPC(n, 126.0f, 165.0f, 0.4f, 0);
						if (n->Frame >= 146.0f && prevFrame < 146.0f) {
							if (EntityDistance(n->Collider, Collider) < 1.1f) {
								if (bbAbs(DeltaYaw(n->Collider, Collider)) <= 60.0f) {
									PlaySound_Strict(DamageSFX(Rand(5, 8)));
									Injuries += Rnd(0.4f, 1.0f);
									Infect += float(1 + 1 * SelectedDifficulty->aggressiveNPCs);
									DeathMSG = "Subject D-9341. Cause of death: multiple lacerations and severe blunt force trauma caused by [DATA EXPUNGED], who was infected with SCP-008. Said subject was located by Nine-Tailed Fox and terminated.";
								}
							}
						} else if (n->Frame >= 164.0f) {
							if (EntityDistance(n->Collider, Collider) < 1.1f) {
								if (bbAbs(DeltaYaw(n->Collider, Collider)) <= 60.0f) {
									SetNPCFrame(n, 126.0f);
								} else {
									n->State = 2.0f;
								}
							} else {
								n->State = 2.0f;
							}
						}
					} else if (bbEq(n->State, 4.0f)) { // Idling
						HideEntity(n->obj);
						HideEntity(n->Collider);
						n->DropSpeed = 0.0f;
						PositionEntity(n->Collider, 0.0f, 500.0f, 0.0f);
						ResetEntity(n->Collider);
						if (n->Idle > 0.0f) {
							n->Idle = Max(n->Idle - float(1 + 1 * SelectedDifficulty->aggressiveNPCs) * FPSfactor, 0.0f);
						} else {
							if (PlayerInReachableRoom()) { // Player is in a room where SCP-008-1 can teleport to
								if (Rand(50 - 20 * SelectedDifficulty->aggressiveNPCs) == 1) {
									// The waypoint is measured from the player: the collider is parked at (0, 500, 0) in State 4. A failed
									// search stays idle and tries again.
									for (w = bbFirst<WayPoint>(); w != nullptr; w = bbAfter(w)) {
										if ((w->door == nullptr && w->room->dist < HideDistance) & (Rand(3) == 1)) {
											if (bbAbs(EntityY(w->obj, 1) - EntityY(Collider)) < 4.0f) { // on the player's floor
												x = bbAbs(EntityX(Collider) - EntityX(w->obj, 1));
												if (x < 12.0f && x > 4.0f) {
													z = bbAbs(EntityZ(Collider) - EntityZ(w->obj, 1));
													if (z < 12.0f && z > 4.0f) {
														if (w->room->dist > 4.0f) {
															DebugLog("MOVING 008-1 TO " + w->room->roomTemplate->Name);
															ShowEntity(n->Collider);
															ShowEntity(n->obj);
															PositionEntity(n->Collider, EntityX(w->obj, 1), EntityY(w->obj, 1) + 0.25f, EntityZ(w->obj, 1));
															ResetEntity(n->Collider);
															n->PathStatus = 0;
															n->PathTimer = 0.0f;
															n->PathLocation = 0;
															n->State = 2.0f;
															n->State3 = 0.0f;
															break;
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}
				} else {
					if (n->SoundChn != 0) {
						StopChannel(n->SoundChn);
						n->SoundChn = 0;
						FreeSound_Strict(n->Sound);
						n->Sound = 0;
					}
					AnimateNPC(n, 344.0f, 363.0f, 0.5f, 0);
				}

				RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider) - 180.0f, 0.0f);
				PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.2f, EntityZ(n->Collider));
				break;
			}
		}

		if (n->IsDead) {
			EntityType(n->Collider, HIT_DEAD);
		}

		int gravityDist = bbInt(Distance(EntityX(Collider), EntityZ(Collider), EntityX(n->Collider), EntityZ(n->Collider)));

		if (double(gravityDist) < HideDistance * 0.7f || n->NPCtype == NPCtype1499) {
			if (n->InFacility == InFacility) {
				TranslateEntity(n->Collider, 0.0f, n->DropSpeed, 0.0f);

				int CollidedFloor = 0;
				for (i = 1; i <= CountCollisions(n->Collider); i++) {
					if (CollisionY(n->Collider, i) < EntityY(n->Collider) - 0.01f) {
						CollidedFloor = 1;
						break;
					}
				}

				if (CollidedFloor == 1) {
					n->DropSpeed = 0.0f;
				} else {
					if (ShouldEntitiesFall) {
						//						If n\FallingPickDistance>0
						//							Local pick = LinePick(EntityX(n\Collider),EntityY(n\Collider),EntityZ(n\Collider),0,-n\FallingPickDistance,0)
						//							If pick
						//								n\DropSpeed# = Max(n\DropSpeed - 0.005*FPSfactor*n\GravityMult,-n\MaxGravity)
						//							Else
						//								n\DropSpeed# = 0
						//							EndIf
						//						Else
						//							n\DropSpeed# = Max(n\DropSpeed - 0.005*FPSfactor*n\GravityMult,-n\MaxGravity)
						//						EndIf
						int UpdateGravity = 0;
						if (n->InFacility == 1) {
							if (PlayerRoom->roomTemplate->Name != "173") {
								for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
									if (e->EventName == "room860") {
										if (bbEq(e->EventState, 1.0f)) {
											UpdateGravity = 1;
											break;
										}
									}
								}
							} else {
								UpdateGravity = 1;
							}
							if (!UpdateGravity) {
								for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
									if (bbNe(r->MaxX, 0.0f) || bbNe(r->MinX, 0.0f) || bbNe(r->MaxZ, 0.0f) || bbNe(r->MinZ, 0.0f)) {
										MaxX = r->MaxX;
										MinX = r->MinX;
										MaxZ = r->MaxZ;
										MinZ = r->MinZ;
									} else {
										MaxX = 4.0f;
										MinX = 0.0f;
										MaxZ = 4.0f;
										MinZ = 0.0f;
									}
									if (bbAbs(EntityX(n->Collider) - EntityX(r->obj)) <= bbAbs(MaxX - MinX)) {
										if (bbAbs(EntityZ(n->Collider) - EntityZ(r->obj)) <= bbAbs(MaxZ - MinZ)) {
											if (r == PlayerRoom) {
												UpdateGravity = 1;
												break;
											}
											if (IsRoomAdjacent(PlayerRoom, r)) {
												UpdateGravity = 1;
												break;
											}
											for (i = 0; i <= 3; i++) {
												if (IsRoomAdjacent(PlayerRoom->Adjacent[i], r)) {
													UpdateGravity = 1;
													break;
												}
											}
										}
									}
								}
							}
						} else {
							UpdateGravity = 1;
						}
						if (UpdateGravity) {
							n->DropSpeed = Max(n->DropSpeed - 0.005f * FPSfactor * n->GravityMult, -n->MaxGravity);
						} else {
							if (n->FallingPickDistance > 0.0f) {
								n->DropSpeed = 0.0f;
							} else {
								n->DropSpeed = Max(n->DropSpeed - 0.005f * FPSfactor * n->GravityMult, -n->MaxGravity);
							}
						}
					} else {
						n->DropSpeed = 0.0f;
					}
				}
			} else {
				n->DropSpeed = 0.0f;
			}
		} else {
			n->DropSpeed = 0.0f;
		}

		CatchErrors(Chr(34) + n->NVName + Chr(34) + " NPC");
	}

	if (MTF_CameraCheckTimer > 0.0f && MTF_CameraCheckTimer < 6300.0f) {
		MTF_CameraCheckTimer += FPSfactor;
	} else if (MTF_CameraCheckTimer >= 6300.0f) {
		MTF_CameraCheckTimer = 0.0f;
		if (!PlayerDetected) {
			if (MTF_CameraCheckDetected) {
				PlayAnnouncement("SFX\\Character\\MTF\\AnnouncCameraFound" + bbStr(Rand(1, 2)) + ".ogg");
				PlayerDetected = 1;
				MTF_CameraCheckTimer = 4200.0f;
			} else {
				PlayAnnouncement("SFX\\Character\\MTF\\AnnouncCameraNoFound.ogg");
			}
		}
		MTF_CameraCheckDetected = 0;
		if (bbEq(MTF_CameraCheckTimer, 0.0f)) {
			PlayerDetected = 0;
		}
	}
}

void AnimateNPC(bbRef<Npc> n, float start, float quit, float speed, int loop) {
	int temp = 0;
	float newTime = 0.0f;

	if (speed > 0.0f) {
		newTime = Max(Min(n->Frame + speed * FPSfactor, quit), start);

		if (loop & int(newTime >= quit)) {
			newTime = start;
		}
	} else {
		if (start < quit) {
			temp = bbInt(start);
			start = quit;
			quit = float(temp);
		}

		if (loop) {
			newTime = n->Frame + speed * FPSfactor;

			if (newTime < quit) {
				newTime = start;
			} else if (newTime > start) {
				newTime = quit;
			}
		} else {
			newTime = Max(Min(n->Frame + speed * FPSfactor, start), quit);
		}
	}
	SetNPCFrame(n, newTime);
}

void SetNPCFrame(bbRef<Npc> n, float frame) {
	if (bbAbs(n->Frame - frame) < 0.001f) return;

	SetAnimTime(n->obj, frame);

	n->Frame = frame;
}

float Animate2(int entity, float curr, int start, int quit, float speed, int loop) {
	int temp = 0;

	float newTime = 0.0f;

	if (speed > 0.0f) {
		newTime = Max(Min(curr + speed * FPSfactor, float(quit)), float(start));

		if (loop) {
			if (newTime >= double(quit)) {
				// SetAnimTime entity, start
				newTime = float(start);
			} else {
				// SetAnimTime entity, newTime
			}
		} else {
			// SetAnimTime entity, newTime
		}
	} else {
		if (start < quit) {
			temp = start;
			start = quit;
			quit = temp;
		}

		if (loop) {
			newTime = curr + speed * FPSfactor;

			if (newTime < double(quit)) newTime = float(start);
			if (newTime > double(start)) newTime = float(quit);

			// SetAnimTime entity, newTime
		} else {
			// SetAnimTime (entity, Max(Min(curr + speed * FPSfactor,start),quit))
			newTime = Max(Min(curr + speed * FPSfactor, float(start)), float(quit));
		}
	}

	SetAnimTime(entity, newTime);
	return newTime;
}

const NpcType *findNpcType(const core::Registry<NpcType> &types, NpcKind kind) {
	for (const NpcType &type : types)
		if (type.legacyId == int(kind)) return &type;
	return nullptr;
}

const NpcType *findNpcConsoleName(const core::Registry<NpcType> &types, std::string_view name) {
	for (const NpcType &type : types)
		for (const std::string &consoleName : type.consoleNames)
			if (consoleName == name) return &type;
	return nullptr;
}
