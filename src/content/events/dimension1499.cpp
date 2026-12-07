#include "game.h"

// UpdateDimension1499, the update code of the dimension of SCP-1499 (docs/ARCHITECTURE.md 7.5), which the main loop
// calls instead of UpdateEvents while the player is there. Moved here unchanged from event/update_events.cpp (M24).

void UpdateDimension1499() {
	int tex = 0;
	bbRef<Event> e;
	bbRef<Npc> n, n2;
	bbRef<Room> r;
	bbRef<Item> it;
	int i = 0, j = 0;
	bbRef<Dummy1499> du, du2;
	int temp = 0;
	float scale = 0.0f;
	int x = 0, y = 0;

	for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
		if (e->EventName == "dimension1499") {
			// e\EventState: If player entered dimension (will be resetted after the player leaves it)
			// 0: The player never entered SCP-1499
			// 1: The player had already entered the dimension at least once
			// 2: The player is in dimension
			// e\EventState2: Used to count the amount of times the player has entered the 1499 dimension (for a little spawning event)
			// e\EventState3: Variable used for the 1499 church event
			if (PlayerRoom == e->room) {
				if (e->EventState < 2.0f) {
					// 1499 random generator
					if (bbEq(e->EventState, 0.0f)) {
						if (e->EventStr == "" && QuickLoadPercent == -1) {
							QuickLoadPercent = 0;
							QuickLoad_CurrEvent = e;
							e->EventStr = "load0";
						}
					} else {
						e->EventState = 2.0f;
					}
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
								for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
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
								for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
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

				for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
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
					for (it = bbFirst<Item>(); it != nullptr; it = bbAfter(it)) {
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
					for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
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
		}
	}
}
