#include "game.h"
#include "content/register_base.h"

// The update handler of the event room2sl, the surveillance room and SCP-049 (docs/ARCHITECTURE.md 7.5), in a file
// of its own because it is over about 300 lines. extract.py moves it here from the event chain in
// event/update_events.cpp with the job tools/refactor/jobs/M24/room2sl.json. The handler is the body of its branch,
// token for token.

static EventFlow updateRoom2sl(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &sound = s.sound;
	int &i = s.i;
	bbRef<Room> &r = s.r;
	bbRef<Event> &e2 = s.e2;
	bbRef<SecurityCam> &sc = s.sc;
	// e\EventState: Determines if the player already entered the room or not (0 = No, 1 = Yes)
	// e\EventState2: Variable used for the SCP-049 event
	// e\EventState3: Checks if Lever is activated or not

	// Camera-Spawning Code + SCP-049-Spawning (will now be loaded in the QuickLoadEvents function)
	if (PlayerRoom == e->room) {
		if (e->EventStr == "" && QuickLoadPercent == -1) {
			QuickLoadPercent = 0;
			QuickLoad_CurrEvent = e;
			e->EventStr = "0";
		}
	}

	// SCP-049
	if (bbEq(e->EventState, 1.0f)) {
		if (e->EventState2 < 0.0f) {
			if (bbEq(e->EventState2, -350.0f)) {
				for (sc = bbFirst<SecurityCam>(); sc != nullptr; sc = bbAfter(sc)) {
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
								e->room->NPC[0]->SoundChn2 = {};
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
									e->room->NPC[0]->SoundChn2 = {};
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
			for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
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

	// Other code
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
			for (sc = bbFirst<SecurityCam>(); sc != nullptr; sc = bbAfter(sc)) {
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
			for (sc = bbFirst<SecurityCam>(); sc != nullptr; sc = bbAfter(sc)) {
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

	for (e2 = bbFirst<Event>(); e2 != nullptr; e2 = bbAfter(e2)) {
		if (e2->EventName == "008") {
			if (bbEq(e2->EventState, 2.0f)) {
				EntityTexture(e->room->Objects[21], e->room->Textures[0], 3);
			} else {
				EntityTexture(e->room->Objects[21], e->room->Textures[1], 6);
			}
		}
	}

	return EventFlow::Next;
}

static void registerUpdates(core::Registry<EventType> &reg) {
	content::add(reg, "room2sl", {.update = updateRoom2sl});
}

void content::registerEventsRoom2sl(Registries &reg) {
	registerUpdates(reg.events);
}
