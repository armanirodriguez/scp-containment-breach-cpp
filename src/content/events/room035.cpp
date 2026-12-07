#include "game.h"
#include "content/register_base.h"

// The update handler of the event room035, SCP-035's containment chamber (docs/ARCHITECTURE.md 7.5), in a file of
// its own because it is over about 300 lines. extract.py moves it here from the event chain in
// event/update_events.cpp with the job tools/refactor/jobs/M24/room035.json. The handler is the body of its branch,
// token for token.

static EventFlow updateRoom035(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Door> &do_ = s.do_;
	float &dist = s.dist;
	int &i = s.i;
	int &temp = s.temp;
	bbRef<Npc> &n = s.n;
	float &x = s.x;
	float &angle = s.angle;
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
				for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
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
						GiveAchievement(Achv::Scp035);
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
									e->room->NPC[0]->Sound = {};
								}
								e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Gased1.ogg");
								e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
							} else if (e->EventState3 > 1050.0f && e->EventState3 < 1750.0f) {
								if (e->EventState3 - FPSfactor <= 1050.0f) {
									if (e->room->NPC[0]->Sound != 0) {
										FreeSound_Strict(e->room->NPC[0]->Sound);
										e->room->NPC[0]->Sound = {};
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
										e->room->NPC[0]->Sound = {};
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
									e->room->NPC[0]->Sound = {};
								}
								e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\GasedKilled2.ogg");
								e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
								e->EventState = 4200.0f;
							} else {
								if (e->room->NPC[0]->Sound != 0) {
									FreeSound_Strict(e->room->NPC[0]->Sound);
									e->room->NPC[0]->Sound = {};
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
									e->room->NPC[0]->Sound = {};
								}
								e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Help1.ogg");
								e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
								e->EventState = 700.0f;
							} else if (e->EventState > 1400.0f && e->EventState - FPSfactor <= 1400.0f) {
								if (e->room->NPC[0]->Sound != 0) {
									FreeSound_Strict(e->room->NPC[0]->Sound);
									e->room->NPC[0]->Sound = {};
								}
								e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Help2.ogg");
								e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
							} else if (e->EventState > 2800.0f && e->EventState - FPSfactor <= 2800.0f) {
								if (e->room->NPC[0]->Sound != 0) {
									FreeSound_Strict(e->room->NPC[0]->Sound);
									e->room->NPC[0]->Sound = {};
								}
								e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Idle1.ogg");
								e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
							} else if (e->EventState > 3500.0f && e->EventState - FPSfactor <= 3500.0f) {
								if (e->room->NPC[0]->Sound != 0) {
									FreeSound_Strict(e->room->NPC[0]->Sound);
									e->room->NPC[0]->Sound = {};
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
											e->room->NPC[0]->Sound = {};
										}
										e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\GasedCloset.ogg");
										e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
									} else if (bbEq(e->EventState3, 0.0f)) { // the gas valves haven't been opened
										if (e->room->NPC[0]->Sound != 0) {
											FreeSound_Strict(e->room->NPC[0]->Sound);
											e->room->NPC[0]->Sound = {};
										}
										e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Closet1.ogg");
										e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
									} else { // gas valves have been opened but 035 isn't dead
										if (e->room->NPC[0]->Sound != 0) {
											FreeSound_Strict(e->room->NPC[0]->Sound);
											e->room->NPC[0]->Sound = {};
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
											e->room->NPC[0]->Sound = {};
										}
										e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Closet2.ogg");
										e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
										e->EventState = 9100.0f;
									} else {
										if (e->room->NPC[0]->Sound != 0) {
											FreeSound_Strict(e->room->NPC[0]->Sound);
											e->room->NPC[0]->Sound = {};
										}
										e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Idle3.ogg");
										e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
									}
								} else if (e->EventState > 8750.0f && e->EventState - FPSfactor <= 8750.0f) {
									if (bbInt(e->EventState2)) {
										if (e->room->NPC[0]->Sound != 0) {
											FreeSound_Strict(e->room->NPC[0]->Sound);
											e->room->NPC[0]->Sound = {};
										}
										e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Closet2.ogg");
										e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
									} else {
										if (e->room->NPC[0]->Sound != 0) {
											FreeSound_Strict(e->room->NPC[0]->Sound);
											e->room->NPC[0]->Sound = {};
										}
										e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Idle4.ogg");
										e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
									}
								} else if (e->EventState > 10500.0f && e->EventState - FPSfactor <= 10500.0f) {
									if (e->room->NPC[0]->Sound != 0) {
										FreeSound_Strict(e->room->NPC[0]->Sound);
										e->room->NPC[0]->Sound = {};
									}
									e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Idle5.ogg");
									e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
								} else if (e->EventState > 14000.0f && e->EventState - FPSfactor <= 14000.0f) {
									if (e->room->NPC[0]->Sound != 0) {
										FreeSound_Strict(e->room->NPC[0]->Sound);
										e->room->NPC[0]->Sound = {};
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
								e->room->NPC[0]->Sound = {};
							}
							e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\Escape.ogg");
							e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
						} else if (bbAbs(e->EventState3) > 2450.0f) {
							if (e->room->NPC[0]->Sound != 0) {
								FreeSound_Strict(e->room->NPC[0]->Sound);
								e->room->NPC[0]->Sound = {};
							}
							e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\035\\KilledEscape.ogg");
							e->room->NPC[0]->SoundChn = PlaySound_Strict(e->room->NPC[0]->Sound);
						} else {
							if (e->room->NPC[0]->Sound != 0) {
								FreeSound_Strict(e->room->NPC[0]->Sound);
								e->room->NPC[0]->Sound = {};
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
							for (do_ = bbFirst<Door>(); do_ != nullptr; do_ = bbAfter(do_)) {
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
	return EventFlow::Next;
}

static void registerUpdates(core::Registry<EventType> &reg) {
	content::add(reg, "room035", {.update = updateRoom035});
}

void content::registerEventsRoom035(Registries &reg) {
	registerUpdates(reg.events);
}
