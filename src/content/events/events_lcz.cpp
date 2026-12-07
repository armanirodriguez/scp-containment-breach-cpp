#include "game.h"
#include "content/register_base.h"

// The update handlers of the small events whose rooms rooms.ini lists in the Light Containment Zone
// (docs/ARCHITECTURE.md 7.5). extract.py moves them here from the event chain in event/update_events.cpp with the
// jobs in tools/refactor/jobs/M21. Each handler is the body of its branch, token for token.

static EventFlow updateEndroom106(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Decal> &de = s.de;
	float &dist = s.dist;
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
	return EventFlow::Next;
}

static EventFlow updateLockroom173(bbRef<Event> &e, Game &g, EventScratch &s) {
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
	return EventFlow::Next;
}

static EventFlow updatePj(bbRef<Event> &e, Game &g, EventScratch &s) {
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
	return EventFlow::Next;
}

static EventFlow updateRoom2closets(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &i = s.i;
	bbRef<Item> &it = s.it;
	bbRef<Item> &it2 = s.it2;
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
	return EventFlow::Next;
}

static EventFlow updateRoom2doors173(bbRef<Event> &e, Game &g, EventScratch &s) {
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
	return EventFlow::Next;
}

static EventFlow updateRoom2elevator(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Decal> &de = s.de;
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
	return EventFlow::Next;
}

static EventFlow updateRoom2elevator2(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Decal> &de = s.de;
	if (e->room->dist < 8.0f && e->room->dist > 0.0f) {
		de = CreateDecal(3, EntityX(e->room->Objects[0], 1), 0.0005f, EntityZ(e->room->Objects[0], 1), 90.0f, Rnd(360.0f), 0.0f);

		e->room->NPC[0] = CreateNPC(NPCtypeD, EntityX(e->room->Objects[0], 1), 0.5f, EntityZ(e->room->Objects[0], 1));
		ChangeNPCTextureID(e->room->NPC[0], 0);

		RotateEntity(e->room->NPC[0]->Collider, 0.0f, EntityYaw(e->room->obj) - 80.0f, 0.0f, 1);

		SetNPCFrame(e->room->NPC[0], 19.0f);
		e->room->NPC[0]->State = 8.0f;

		RemoveEvent(e);
	}
	return EventFlow::Next;
}

static EventFlow updateRoom2fan(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &temp = s.temp;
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
	return EventFlow::Next;
}

static EventFlow updateRoom2trick(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &pvt = s.pvt;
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
	return EventFlow::Next;
}

static EventFlow updateRoom3door(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Door> &do_ = s.do_;
	if (PlayerRoom == e->room) {
		if (EntityDistance(e->room->obj, Collider) < 2.5f) {
			for (do_ = bbFirst<Door>(); do_ != nullptr; do_ = bbAfter(do_)) {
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
	return EventFlow::Next;
}

static EventFlow updateRoom4(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Npc> &n = s.n;
	if (e->EventState < double(MilliSecs2())) {
		if (PlayerRoom != e->room) {
			if (Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->obj), EntityZ(e->room->obj)) < 16.0f) {
				for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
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
	return EventFlow::Next;
}

static EventFlow updateTestroom173(bbRef<Event> &e, Game &g, EventScratch &s) {
	float &dist = s.dist;
	int &pvt = s.pvt;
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
	return EventFlow::Next;
}

static EventFlow update106victim(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Decal> &de = s.de;
	float &fdir = s.fdir;
	float &dist = s.dist;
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

	return EventFlow::Next;
}

static EventFlow update106sinkhole(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Decal> &de = s.de;
	float &dist = s.dist;
	float &x = s.x;
	float &y = s.y;
	float &z = s.z;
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


	return EventFlow::Next;
}

static EventFlow updateRoom2gwB(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Particle> &p = s.p;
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
	return EventFlow::Next;
}

static EventFlow updateRoom2scps2(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Decal> &de = s.de;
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
	return EventFlow::Next;
}

static EventFlow updateRoom1archive(bbRef<Event> &e, Game &g, EventScratch &s) {
	if (bbEq(e->EventState, 0.0f)) {
		e->EventState = float(Rand(1, 3));
	} else {
		e->room->RoomDoors[0]->KeyCard = bbInt(e->EventState);
	}
	return EventFlow::Next;
}

static void registerUpdates(core::Registry<EventType> &reg) {
	content::add(reg, "endroom106", {.update = updateEndroom106});
	content::add(reg, "lockroom173", {.update = updateLockroom173});
	content::add(reg, "pj", {.update = updatePj});
	content::add(reg, "room2closets", {.update = updateRoom2closets});
	content::add(reg, "room2doors173", {.update = updateRoom2doors173});
	content::add(reg, "room2elevator", {.update = updateRoom2elevator});
	content::add(reg, "room2elevator2", {.update = updateRoom2elevator2});
	content::add(reg, "room2fan", {.update = updateRoom2fan});
	content::add(reg, "room2trick", {.update = updateRoom2trick});
	content::add(reg, "room3door", {.update = updateRoom3door});
	content::add(reg, "room4", {.update = updateRoom4});
	content::add(reg, "testroom173", {.update = updateTestroom173});
	content::add(reg, "106victim", {.update = update106victim});
	content::add(reg, "106sinkhole", {.update = update106sinkhole});
	content::add(reg, "room2gw_b", {.update = updateRoom2gwB});
	content::add(reg, "room2scps2", {.update = updateRoom2scps2});
	content::add(reg, "room1archive", {.update = updateRoom1archive});
}

void content::registerEventsLcz(Registries &reg) {
	registerUpdates(reg.events);
}
