#include "game.h"
#include "content/register_base.h"

// The update handlers of the small events whose rooms rooms.ini lists in the Entrance Zone (docs/ARCHITECTURE.md
// 7.5). extract.py moves them here from the event chain in event/update_events.cpp with the jobs in
// tools/refactor/jobs/M21. Each handler is the body of its branch, token for token.

static EventFlow updateExit1(bbRef<Event> &e, Game &g, EventScratch &s) {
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
	return EventFlow::Next;
}

static EventFlow updateButtghost(bbRef<Event> &e, Game &g, EventScratch &s) {
	if (PlayerRoom == e->room) {
		if (EntityDistance(Collider, e->room->Objects[0]) < 1.8f) {
			if (bbEq(e->EventState, 0.0f)) {
				GiveAchievement(Achv::Scp789);
				e->SoundCHN = PlaySound2(ButtGhostSFX, Camera, e->room->Objects[0]);
				e->EventState = 1.0f;
			} else {
				if (!ChannelPlaying(e->SoundCHN)) {
					RemoveEvent(e);
				}
			}
		}
	}
	return EventFlow::Next;
}

static EventFlow updateGateaentrance(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Room> &r = s.r;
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
			bbRef<Room> gatea = nullptr;
			for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
				if (r->roomTemplate->Name == "gatea") {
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
	return EventFlow::Next;
}

static EventFlow updateLockroom096(bbRef<Event> &e, Game &g, EventScratch &s) {
	if (PlayerRoom == e->room) {
		if (Curr096 == nullptr) {
			Curr096 = CreateNPC(NPCtype096, EntityX(e->room->obj, 1), 0.3f, EntityZ(e->room->obj, 1));
			RotateEntity(Curr096->Collider, 0.0f, float(e->room->angle + 45), 0.0f, 1);
		}
		RemoveEvent(e);
	}
	return EventFlow::Next;
}

static EventFlow updateRoom2cafeteria(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &temp = s.temp;
	bbRef<Item> &it = s.it;
	if (PlayerRoom == e->room) {
		if (!Using294) {
			if (EntityDistance(e->room->Objects[0], Collider) < 1.5f) {
				GiveAchievement(Achv::Scp294);
				if (EntityInView(e->room->Objects[0], Camera)) {
					DrawHandIcon = 1;
					if (MouseHit1) {
						temp = 1;
						for (it = bbFirst<Item>(); it != nullptr; it = bbAfter(it)) {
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
	return EventFlow::Next;
}

static EventFlow updateRoom2ccont(bbRef<Event> &e, Game &g, EventScratch &s) {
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
	return EventFlow::Next;
}

static EventFlow updateRoom2offices2(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &temp = s.temp;
	if (PlayerRoom == e->room) {
		if (BlinkTimer < -8.0f && BlinkTimer > -12.0f) {
			temp = Rand(1, 4);
			PositionEntity(e->room->Objects[0], EntityX(e->room->Objects[temp], 1), EntityY(e->room->Objects[temp], 1), EntityZ(e->room->Objects[temp], 1), 1);
			RotateEntity(e->room->Objects[0], 0.0f, Rnd(360.0f), 0.0f);
		}
	}
	return EventFlow::Next;
}

static EventFlow updateRoom2offices3(bbRef<Event> &e, Game &g, EventScratch &s) {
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
	return EventFlow::Next;
}

static EventFlow updateRoom2poffices2(bbRef<Event> &e, Game &g, EventScratch &s) {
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
	return EventFlow::Next;
}

static EventFlow updateRoom3servers(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &temp = s.temp;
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
	return EventFlow::Next;
}

static EventFlow updateToiletguard(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Decal> &de = s.de;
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

	return EventFlow::Next;
}

static EventFlow updateMedibay(bbRef<Event> &e, Game &g, EventScratch &s) {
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
	return EventFlow::Next;
}

static EventFlow updateDimension1499(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Dummy1499> &du = s.du;
	int &i = s.i;
	bbRef<Npc> &n = s.n;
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
	return EventFlow::Next;
}

static EventFlow updateRoom2offices035(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Event> &e2 = s.e2;
	int is035released = 0;

	for (e2 = bbFirst<Event>(); e2 != nullptr; e2 = bbAfter(e2)) {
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
	return EventFlow::Next;
}

static EventFlow updateRoom1lifts(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &i = s.i;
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
	return EventFlow::Next;
}

static void registerUpdates(core::Registry<EventType> &reg) {
	content::add(reg, "exit1", {.update = updateExit1});
	content::add(reg, "buttghost", {.update = updateButtghost});
	content::add(reg, "gateaentrance", {.update = updateGateaentrance});
	content::add(reg, "lockroom096", {.update = updateLockroom096});
	content::add(reg, "room2cafeteria", {.update = updateRoom2cafeteria});
	content::add(reg, "room2ccont", {.update = updateRoom2ccont});
	content::add(reg, "room2offices2", {.update = updateRoom2offices2});
	content::add(reg, "room2offices3", {.update = updateRoom2offices3});
	content::add(reg, "room2poffices2", {.update = updateRoom2poffices2});
	content::add(reg, "room3servers", {.update = updateRoom3servers});
	content::add(reg, "toiletguard", {.update = updateToiletguard});
	content::add(reg, "medibay", {.update = updateMedibay});
	content::add(reg, "dimension1499", {.update = updateDimension1499});
	content::add(reg, "room2offices035", {.update = updateRoom2offices035});
	content::add(reg, "room1lifts", {.update = updateRoom1lifts});
}

void content::registerEventsEz(Registries &reg) {
	registerUpdates(reg.events);
}
