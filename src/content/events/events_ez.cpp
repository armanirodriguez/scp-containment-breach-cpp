#include "game.h"
#include "content/register_base.h"

// The update handlers of the events under about 300 lines whose rooms rooms.ini lists in the Entrance Zone
// (docs/ARCHITECTURE.md 7.5). extract.py moves them here from the event chain in event/update_events.cpp with the
// jobs in tools/refactor/jobs/M21 and M22. Each handler is the body of its branch, token for token.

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

		if (int(e->room->Objects[3]) > 0) { // the handle compared as a number, as in the original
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
			e->SoundCHN = {};
			e->SoundCHN2 = {};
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
			e->Sound2 = {};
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

static EventFlow updateRoom2tesla(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &i = s.i;
	int &temp = s.temp;
	bbRef<Particle> &p = s.p;
	bbRef<Npc> &n = s.n;
	bbRef<Event> &e2 = s.e2;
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
				for (e2 = bbFirst<Event>(); e2 != nullptr; e2 = bbAfter(e2)) {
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
							GiveAchievement(Achv::Tesla);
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

	if (PlayerRoom->roomTemplate->Name != "pocketdimension" && PlayerRoom->roomTemplate->Name != "room860") {
		if (bbEq(e->EventState2, 0.0f)) {
			if (e->EventState3 <= 0.0f) {
				temp = 0;
				for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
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

	return EventFlow::Next;
}

static EventFlow updateRoom079(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Event> &e2 = s.e2;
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
					GiveAchievement(Achv::Scp079);
					e->EventState = 3.0f;
					e->EventState2 = 1.0f;
					// e\Sound = LoadSound_Strict("SFX\SCP\079\Speech.ogg")
					// LoadEventSound(e,"SFX\SCP\079\Speech.ogg")
					// e\SoundCHN = PlaySound_Strict (e\Sound)
					e->SoundCHN = eng::Channel(StreamSound_Strict("SFX\\SCP\\079\\Speech.ogg", SFXVolume, 0)); // a stream handle in a channel field, as in the original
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
						e->SoundCHN = {};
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
						e->SoundCHN = {};
					}
					e->SoundCHN = eng::Channel(StreamSound_Strict("SFX\\SCP\\079\\Refuse.ogg", SFXVolume, 0)); // a stream handle in a channel field, as in the original
					// EntityTexture(e\room\Objects[1], OldAiPics(1))
					// ShowEntity (e\room\Objects[1])
				}
			}
		} else {
			if (e->SoundCHN != 0) {
				if (!IsStreamPlaying_Strict(e->SoundCHN)) {
					e->SoundCHN = {};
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
				e->SoundCHN = {};
			}
			e->SoundCHN = eng::Channel(StreamSound_Strict("SFX\\SCP\\079\\GateB.ogg", SFXVolume, 0)); // a stream handle in a channel field, as in the original
			e->SoundCHN_isStream = 1;
			e->EventState2 = 2.0f;

			for (e2 = bbFirst<Event>(); e2 != nullptr; e2 = bbAfter(e2)) {
				if (e2->EventName == "exit1" || e2->EventName == "gateaentrance") {
					e2->EventState3 = 1.0f;
				}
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
	content::add(reg, "room2tesla", {.update = updateRoom2tesla});
	content::add(reg, "room079", {.update = updateRoom079});
}

void content::registerEventsEz(Registries &reg) {
	registerUpdates(reg.events);
}
