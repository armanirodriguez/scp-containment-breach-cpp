#include "game.h"
#include "content/register_base.h"

// The update handlers of the events under about 300 lines whose rooms rooms.ini lists in the Light Containment Zone
// (docs/ARCHITECTURE.md 7.5). extract.py moves them here from the event chain in event/update_events.cpp with the
// jobs in tools/refactor/jobs/M21 and M22. Each handler is the body of its branch, token for token.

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
					e->room->Objects[2] = eng::CreateSprite();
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
							e->room->Objects[2] = {};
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
							e->Sound = {};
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

static EventFlow updateCheckpoint(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Event> &e2 = s.e2;
	float &angle = s.angle;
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
				GiveAchievement(Achv::Scp1048);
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
					e->room->Objects[1] = {};
					e->EventState3 = 5.0f;
				}
			}
		}
	}

	if (e->room->roomTemplate->Name == "checkpoint2") {
		for (e2 = bbFirst<Event>(); e2 != nullptr; e2 = bbAfter(e2)) {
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
		for (e2 = bbFirst<Event>(); e2 != nullptr; e2 = bbAfter(e2)) {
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
	return EventFlow::Next;
}

static EventFlow updateRoom2storage(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &tex = s.tex;
	bbRef<Decal> &de = s.de;
	bbRef<ItemTemplate> &itt = s.itt;
	int &i = s.i;
	int &temp = s.temp;
	bbRef<Npc> &n = s.n;
	bbRef<Item> &it = s.it;
	bbRef<Item> &it2 = s.it2;
	float &x = s.x;
	float &y = s.y;
	float &z = s.z;
	if (PlayerRoom == e->room) {
		if (e->EventState2 <= 0.0f) {
			e->room->RoomDoors[1]->locked = 0;
			e->room->RoomDoors[4]->locked = 0;

			if ((EntityDistance(Collider, Curr173->obj) < 8.0f) | (EntityDistance(Collider, Curr106->obj) < 8.0f)) {
				e->room->RoomDoors[1]->locked = 1;
				e->room->RoomDoors[4]->locked = 1;
			} else {
				for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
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
			GiveAchievement(Achv::Scp970);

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
			GiveAchievement(Achv::Scp970);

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

			for (it = bbFirst<Item>(); it != nullptr; it = bbAfter(it)) {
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
							for (itt = bbFirst<ItemTemplate>(); itt != nullptr; itt = bbAfter(itt)) {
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
			for (it = bbFirst<Item>(); it != nullptr; it = bbAfter(it)) {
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
						for (it2 = bbFirst<Item>(); it2 != nullptr; it2 = bbAfter(it2)) {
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

	return EventFlow::Next;
}

static EventFlow updateRoom2test1074(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &aa = s.aa;
	float &tempF = s.tempF;
	float &tempF2 = s.tempF2;
	float &tempF3 = s.tempF3;
	float &bb = s.bb;
	float &cc = s.cc;

	if (PlayerRoom == e->room) {
		if (e->Sound == 0) e->Sound = LoadSound_Strict("SFX\\music\\420J.ogg"); // tell me if you can find a better alternative to this

		if (Wearing714 == 1 || WearingNightVision > 0) {
			Playable = 1;
			e->EventState = 0.0f;
			e->EventState2 = 0.0f;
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
				e->SoundCHN = {};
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
				if (PlayerRoom->roomTemplate->Name == "pocketdimension") DeathMSG = "Subject D-9341 was captured and killed by SCP-106. Body was disposed of via incineration.";
				Kill();
				Playable = 1;
			}
			if (KillTimer < 0.0f) {
				e->EventState = 2300.0f;
				ForceAngle = 0.0f;
				ForceMove = 0.0f;
				if (e->SoundCHN != 0) {
					StopChannel(e->SoundCHN);
					e->SoundCHN = {};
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
				e->SoundCHN = {};
			}
		}
	}
	return EventFlow::Next;
}

static EventFlow updateRoom3storage(bbRef<Event> &e, Game &g, EventScratch &s) {
	std::string &CurrTrigger = s.CurrTrigger;
	if (PlayerRoom == e->room) {
		e->EventState2 = UpdateElevators(e->EventState2, e->room->RoomDoors[0], e->room->RoomDoors[1], e->room->Objects[0], e->room->Objects[1], e);

		e->EventState3 = UpdateElevators(e->EventState3, e->room->RoomDoors[2], e->room->RoomDoors[3], e->room->Objects[2], e->room->Objects[3], e);

		if (EntityY(Collider) < -4600.0f * RoomScale) {
			GiveAchievement(Achv::Scp939);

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
							e->Sound2 = {};
						}
						e->Sound2 = LoadSound_Strict("SFX\\Door\\Door2Open1_dist.ogg");
						e->SoundCHN2 = PlaySound2(e->Sound2, Camera, e->room->RoomDoors[4]->obj, 400.0f);
					}
					if (UpdateLever(e->room->Levers[1])) {
						e->room->RoomDoors[4]->open = 1;
						if (e->Sound2 != 0) {
							FreeSound_Strict(e->Sound2);
							e->Sound2 = {};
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
	return EventFlow::Next;
}

static EventFlow updateRoom012(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &tex = s.tex;
	bbRef<Decal> &de = s.de;
	float &dist = s.dist;
	int &pvt = s.pvt;
	float &angle = s.angle;
	if (PlayerRoom == e->room) {
		if (bbEq(e->EventState, 0.0f)) {
			if (int(EntityDistance(Collider, e->room->RoomDoors[0]->obj) < 2.5f) & RemoteDoorOn) {
				GiveAchievement(Achv::Scp012);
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
	return EventFlow::Next;
}

static EventFlow updateRoom205(bbRef<Event> &e, Game &g, EventScratch &s) {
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
				GiveAchievement(Achv::Scp205);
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
	return EventFlow::Next;
}

static EventFlow updateRoom860(bbRef<Event> &e, Game &g, EventScratch &s) {
	float &ang = s.ang;
	int &i = s.i;
	int &pvt = s.pvt;
	float &x = s.x;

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
				if (EntityDistance(fr->door[i], Collider) < 0.5f) {
					if (EntityInView(fr->door[i], Camera)) {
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
								PositionEntity(Collider, EntityX(fr->door[0], 1), EntityY(fr->door[0], 1) + EntityY(Collider, 1) + 0.5f, EntityZ(fr->door[0], 1), 1);
								RotateEntity(Collider, 0.0f, EntityYaw(fr->door[0], 1) - 180.0f, 0.0f, 1);
								MoveEntity(Collider, -0.5f, 0.0f, 0.5f);
								e->EventState2 = 1.0f;
							} else {
								PositionEntity(Collider, EntityX(fr->door[1], 1), EntityY(fr->door[1], 1) + EntityY(Collider, 1) + 0.5f, EntityZ(fr->door[1], 1), 1);
								RotateEntity(Collider, 0.0f, EntityYaw(fr->door[1], 1) - 180.0f, 0.0f, 1);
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


	return EventFlow::Next;
}

static EventFlow updateRoom1123(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &nazi = s.nazi;
	bbRef<Decal> &de = s.de;
	float &scale = s.scale;
	int &i = s.i;
	float &x = s.x;
	float &y = s.y;
	float &z = s.z;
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
			e->room->NPC[0]->obj = eng::CopyEntity(eng::Entity(nazi));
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
						e->room->NPC[0]->Sound = {};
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

			GiveAchievement(Achv::Scp1123);

			RemoveNPC(e->room->NPC[0]);
			RemoveEvent(e);
		}
	}

	return EventFlow::Next;
}

static EventFlow update914(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &i = s.i;
	bbRef<Item> &it = s.it;
	float &angle = s.angle;
	if (PlayerRoom == e->room) {
		// GiveAchievement(Achv914)

		if (e->room->RoomDoors[2]->open) {
			GiveAchievement(Achv::Scp914);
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
							for (it = bbFirst<Item>(); it != nullptr; it = bbAfter(it)) {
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
				for (it = bbFirst<Item>(); it != nullptr; it = bbAfter(it)) {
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
	return EventFlow::Next;
}

static EventFlow update1048a(bbRef<Event> &e, Game &g, EventScratch &s) {
	float &dist = s.dist;
	bbRef<Event> &e2 = s.e2;

	if (e->room->Objects[0] == 0) {
		if (PlayerRoom != e->room && BlinkTimer < -10.0f) {
			dist = Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->obj), EntityZ(e->room->obj));
			if (dist < 16.0f) {
				for (e2 = bbFirst<Event>(); e2 != nullptr; e2 = bbAfter(e2)) {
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
						e->room->Objects[0] = {};
						RemoveEvent(e);
					}
				}
			}
		}
	}

	// New Events in SCP:CB version 1.3 - ENDSHN
	return EventFlow::Next;
}

static EventFlow updateRoom1162(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Decal> &de = s.de;
	bbRef<ItemTemplate> &itt = s.itt;
	int &i = s.i;
	int &pvt = s.pvt;
	bbRef<Item> &it = s.it;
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

		for (it = bbFirst<Item>(); it != nullptr; it = bbAfter(it)) {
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
						for (it = bbFirst<Item>(); it != nullptr; it = bbAfter(it)) {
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

			for (itt = bbFirst<ItemTemplate>(); itt != nullptr; itt = bbAfter(itt)) {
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

					GiveAchievement(Achv::Scp1162);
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
			for (itt = bbFirst<ItemTemplate>(); itt != nullptr; itt = bbAfter(itt)) {
				int tmp28 = Rand(6);
				if (IsItemGoodFor1162(itt) & int(tmp28 == 1)) {
					it = CreateItem(itt->name, itt->tempname, EntityX(pp, 1), EntityY(pp, 1), EntityZ(pp, 1));
					EntityType(it->collider, HIT_ITEM);
					GiveAchievement(Achv::Scp1162);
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
			GiveAchievement(Achv::Scp1162);
			MouseHit1 = 0;
			e->EventState3 = 0.0f;
		}
		FreeEntity(pp);
	}
	return EventFlow::Next;
}

static EventFlow updateRoomGw(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &i = s.i;
	int &pvt = s.pvt;
	bbRef<Particle> &p = s.p;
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
						e->Sound2 = {};
					}
					e->Sound2 = LoadSound_Strict("SFX\\Door\\DoorSparks.ogg");
					e->SoundCHN2 = PlaySound2(e->Sound2, Camera, e->room->Objects[1], 5.0f);
				}
				StopChannel(e->SoundCHN);
				e->SoundCHN = {};
				if (e->Sound != 0) {
					FreeSound_Strict(e->Sound);
					e->Sound = {};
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
						if (e->room->roomTemplate->Name == "room3gw") {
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
	content::add(reg, "checkpoint", {.update = updateCheckpoint});
	content::add(reg, "room2storage", {.update = updateRoom2storage});
	content::add(reg, "room2test1074", {.update = updateRoom2test1074});
	content::add(reg, "room3storage", {.update = updateRoom3storage});
	content::add(reg, "room012", {.update = updateRoom012});
	content::add(reg, "room205", {.update = updateRoom205});
	content::add(reg, "room860", {.update = updateRoom860});
	content::add(reg, "room1123", {.update = updateRoom1123});
	content::add(reg, "914", {.update = update914});
	content::add(reg, "1048a", {.update = update1048a});
	content::add(reg, "room1162", {.update = updateRoom1162});
	content::add(reg, "room_gw", {.update = updateRoomGw});
}

void content::registerEventsLcz(Registries &reg) {
	registerUpdates(reg.events);
}
