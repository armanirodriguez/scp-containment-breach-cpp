#include "game.h"
#include "content/register_base.h"

// The update handler of the event alarm, the alarm in the starting room (docs/ARCHITECTURE.md 7.5), in a file of
// its own because it is over about 300 lines. extract.py moves it here from the event chain in
// event/update_events.cpp with the job tools/refactor/jobs/M23/alarm.json. The handler is the body of its branch,
// token for token.

static EventFlow updateAlarm(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &i = s.i;
	std::string &CurrTrigger = s.CurrTrigger;
	float &x = s.x;
	float &y = s.y;
	float &z = s.z;
	// the alarm in the starting room

	if (e->room->RoomDoors[5] == nullptr) {
		for (i = 0; i <= 3; i++) {
			if (e->room->AdjDoor[i] != nullptr) {
				e->room->RoomDoors[5] = e->room->AdjDoor[i];
				e->room->RoomDoors[5]->open = 1;
				break;
			}
		}
	}
	if (bbEq(e->EventState, 0.0f)) {
		if (PlayerRoom == e->room) {
			e->room->RoomDoors[2]->open = 1;

			ShowEntity(Fog);
			AmbientLight(float(Brightness), float(Brightness), float(Brightness));
			CameraFogRange(Camera, CameraFogNear, CameraFogFar);
			CameraFogMode(Camera, 1);
			if (SelectedDifficulty->saveType == SAVEANYWHERE) {
				Msg = "Press " + KeyName(KEY_SAVE) + " to save.";
				MsgTimer = 280.0f;
				// SetSaveMSG("Press "+KeyName(KEY_SAVE)+" to save.")
			} else if (SelectedDifficulty->saveType == SAVEONSCREENS) {
				Msg = "Saving is only permitted on clickable monitors scattered throughout the facility.";
				MsgTimer = 560.0f;
				// SetSaveMSG("Saving is only permitted on clickable monitors scattered throughout the facility.")
			}

			Curr173->Idle = 0.0f;

			while (e->room->RoomDoors[1]->openstate < 180.0f) {
				e->room->RoomDoors[1]->openstate = Min(180.0f, e->room->RoomDoors[1]->openstate + 0.8f);
				MoveEntity(e->room->RoomDoors[1]->obj, Sin(e->room->RoomDoors[1]->openstate) / 180.0f, 0.0f, 0.0f);
				MoveEntity(e->room->RoomDoors[1]->obj2, -Sin(e->room->RoomDoors[1]->openstate) / 180.0f, 0.0f, 0.0f);
			}

			if (e->room->NPC[0] != nullptr) {
				SetNPCFrame(e->room->NPC[0], 74.0f);
				e->room->NPC[0]->State = 8.0f;
			}

			if (e->room->NPC[1] == nullptr) {
				e->room->NPC[1] = CreateNPC(NPCtypeD, 0.0f, 0.0f, 0.0f);
				ChangeNPCTextureID(e->room->NPC[1], 3);
				// tex = LoadTexture_Strict("GFX\npcs\scientist2.jpg")
				e->room->NPC[1]->texture = "GFX\\npcs\\scientist2.jpg";
				// EntityTexture e\room\NPC[1]\obj, tex
				// FreeTexture tex
				ChangeNPCTextureID(e->room->NPC[1], 3);
			}
			PositionEntity(e->room->NPC[1]->Collider, e->room->x, 0.5f, e->room->z - 1.0f, 1);
			ResetEntity(e->room->NPC[1]->Collider);
			SetNPCFrame(e->room->NPC[1], 210.0f);

			if (e->room->NPC[2] == nullptr) {
				e->room->NPC[2] = CreateNPC(NPCtypeGuard, 0.0f, 0.0f, 0.0f);
			}
			// x-240
			PositionEntity(e->room->NPC[2]->Collider, e->room->x, 0.5f, e->room->z + 528.0f * RoomScale, 1);
			ResetEntity(e->room->NPC[2]->Collider);
			e->room->NPC[2]->State = 7.0f;
			PointEntity(e->room->NPC[2]->Collider, e->room->NPC[1]->Collider);

			if (e->room->NPC[0] == nullptr) {
				e->room->NPC[3] = CreateNPC(NPCtypeGuard, EntityX(e->room->Objects[2], 1), EntityY(e->room->Objects[2], 1), EntityZ(e->room->Objects[2], 1));
				// e\room\NPC[3]\Angle = 180
				RotateEntity(e->room->NPC[3]->Collider, 0.0f, 90.0f, 0.0f);
				SetNPCFrame(e->room->NPC[3], 286.0f);
				e->room->NPC[3]->State = 8.0f;
				MoveEntity(e->room->NPC[3]->Collider, 1.0f, 0.0f, 0.0f);

				e->room->NPC[4] = CreateNPC(NPCtypeD, EntityX(e->room->Objects[3], 1), 0.5f, EntityZ(e->room->Objects[3], 1));
				// PointEntity(e\room\NPC[4]\Collider, e\room\Objects[7])
				SetNPCFrame(e->room->NPC[4], 19.0f);
				e->room->NPC[4]->State = 3.0f;
				RotateEntity(e->room->NPC[4]->Collider, 0.0f, 270.0f, 0.0f);
				MoveEntity(e->room->NPC[4]->Collider, 0.0f, 0.0f, 2.65f);

				e->room->NPC[5] = CreateNPC(NPCtypeD, EntityX(e->room->Objects[4], 1), 0.5f, EntityZ(e->room->Objects[4], 1));
				ChangeNPCTextureID(e->room->NPC[5], 6);
				// PointEntity(e\room\NPC[5]\Collider, e\room\Objects[7])
				SetNPCFrame(e->room->NPC[5], 19.0f);
				e->room->NPC[5]->State = 3.0f;
				RotateEntity(e->room->NPC[5]->Collider, 0.0f, 270.0f, 0.0f);
				// tex = LoadTexture_Strict("GFX\npcs\classd2.jpg")

				//	e\room\NPC[5]\texture = "GFX\npcs\classd2.jpg"
				// EntityTexture e\room\NPC[5]\obj, tex
				// FreeTexture tex

				MoveEntity(e->room->NPC[5]->Collider, 0.25f, 0.0f, 3.0f);
				RotateEntity(e->room->NPC[5]->Collider, 0.0f, 0.0f, 0.0f);

				x = EntityX(e->room->obj, 1) + 3712.0f * RoomScale;
				y = 384.0f * RoomScale;
				z = EntityZ(e->room->obj, 1) + 1312.0f * RoomScale;

				for (i = 3; i <= 5; i++) {
					PositionEntity(e->room->NPC[i]->Collider, x + (EntityX(e->room->NPC[i]->Collider) - EntityX(e->room->obj)), y + EntityY(e->room->NPC[i]->Collider) + 0.4f, z + (EntityZ(e->room->NPC[i]->Collider) - EntityZ(e->room->obj)));
					ResetEntity(e->room->NPC[i]->Collider);
				}
			}

			e->EventState = 1.0f;
		}
	} else {
		if (e->room->NPC[0] != nullptr) AnimateNPC(e->room->NPC[0], 249.0f, 286.0f, 0.4f, 0);

		CurrTrigger = CheckTriggers();

		if (CurrTrigger == "173scene_timer") {
			e->EventState += FPSfactor;
		} else if (CurrTrigger == "173scene_activated") {
			e->EventState = Max(e->EventState, 500.0f);
		}

		if (e->EventState < 850.0f) {
			PositionEntity(Curr173->Collider, e->room->x + 32.0f * RoomScale, 0.31f, e->room->z + 1072.0f * RoomScale, 1);
			HideEntity(Curr173->obj);
		}

		if (e->EventState >= 500.0f) {
			e->EventState += FPSfactor;

			if (bbEq(e->EventState2, 0.0f)) {
				// CanSave = False
				ShowEntity(Curr173->obj);
				if (int(e->EventState > 900.0f) & e->room->RoomDoors[5]->open) {
					if (e->EventState - FPSfactor <= 900.0f) {
						e->room->NPC[1]->Sound = LoadSound_Strict("SFX\\Room\\Intro\\WhatThe.ogg");
						e->room->NPC[1]->SoundChn = PlaySound2(e->room->NPC[1]->Sound, Camera, e->room->NPC[1]->Collider);
					}
					e->room->NPC[1]->State = 3.0f;
					e->room->NPC[1]->CurrSpeed = CurveValue(-0.008f, e->room->NPC[1]->CurrSpeed, 5.0f);
					AnimateNPC(e->room->NPC[1], 260.0f, 236.0f, e->room->NPC[1]->CurrSpeed * 18.0f);
					RotateEntity(e->room->NPC[1]->Collider, 0.0f, 0.0f, 0.0f);

					if (e->EventState > 900.0f + 2.5f * 70.0f) {
						if (bbNe(e->room->NPC[2]->State, 1.0f)) {
							e->room->NPC[2]->CurrSpeed = CurveValue(-0.012f, e->room->NPC[2]->CurrSpeed, 5.0f);
							AnimateNPC(e->room->NPC[2], 39.0f, 76.0f, e->room->NPC[2]->CurrSpeed * 40.0f);
							MoveEntity(e->room->NPC[2]->Collider, 0.0f, 0.0f, e->room->NPC[2]->CurrSpeed * FPSfactor);
							e->room->NPC[2]->State = 8.0f;

							// z-512
							if (EntityZ(e->room->NPC[2]->Collider) < e->room->z) {
								PointEntity(e->room->NPC[2]->obj, e->room->NPC[1]->Collider);
								RotateEntity(e->room->NPC[2]->Collider, 0.0f, CurveAngle(EntityYaw(e->room->NPC[2]->obj) - 180.0f, EntityYaw(e->room->NPC[2]->Collider), 15.0f), 0.0f);
							} else {
								RotateEntity(e->room->NPC[2]->Collider, 0.0f, 0.0f, 0.0f);
							}
						}
					}

					if (e->EventState < 1180.0f) {
						PositionEntity(Curr173->Collider, e->room->x + 32.0f * RoomScale, 0.31f, e->room->z + 1072.0f * RoomScale, 1);
						RotateEntity(Curr173->Collider, 0.0f, 190.0f, 0.0f);

						if (e->EventState > 970.0f && e->EventState < 900.0f + 2.5f * 70.0f) {
							AnimateNPC(e->room->NPC[2], 1539.0f, 1553.0f, 0.2f, 0);
							PointEntity(e->room->NPC[2]->obj, Curr173->Collider);
							RotateEntity(e->room->NPC[2]->Collider, 0.0f, CurveAngle(EntityYaw(e->room->NPC[2]->obj), EntityYaw(e->room->NPC[2]->Collider), 15.0f), 0.0f);
						}

					} else {
						if (e->EventState - FPSfactor < 1180.0f) {
							PlaySound_Strict(IntroSFX(11));
							LightBlink = 3.0f;
							PlaySound2(StoneDragSFX, Camera, Curr173->Collider);
							PointEntity(Curr173->Collider, e->room->NPC[2]->Collider);
							if (EntityY(Collider) < 320.0f * RoomScale) BlinkTimer = -10.0f;
						}

						PositionEntity(Curr173->Collider, e->room->x - 96.0f * RoomScale, 0.31f, e->room->z + 592.0f * RoomScale, 1);
						RotateEntity(Curr173->Collider, 0.0f, 190.0f, 0.0f);

						if (bbNe(e->room->NPC[2]->State, 1.0f) && KillTimer >= 0.0f) {
							if (EntityZ(e->room->NPC[2]->Collider) < e->room->z - 1150.0f * RoomScale) {
								e->room->RoomDoors[5]->open = 0;
								LightBlink = 3.0f;
								PlaySound_Strict(IntroSFX(11));
								BlinkTimer = -10.0f;
								PlaySound2(StoneDragSFX, Camera, Curr173->Collider);
								if ((EntityDistance(Curr173->Collider, Collider) < 2.5f) & (bbAbs(EntityY(Collider) - EntityY(Curr173->Collider)) < 1.0f)) {
									PositionEntity(Curr173->Collider, EntityX(Collider), EntityY(Collider), EntityZ(Collider));
								} else {
									PositionEntity(Curr173->Collider, 0.0f, 0.0f, 0.0f);
								}
								ResetEntity(Curr173->Collider);
								Msg = "Hold " + KeyName(KEY_SPRINT) + " to run.";
								MsgTimer = 560.0f;
							}
						}
					}

					// If Ulgrin can see the player then start shooting at them.
					if (int(CurrTrigger == "173scene_end") & EntityVisible(e->room->NPC[2]->Collider, Collider) & int(!NoTarget)) {
						e->room->NPC[2]->State = 1.0f;
						e->room->NPC[2]->State3 = 1.0f;
					} else if (bbEq(e->room->NPC[2]->State, 1.0f) & !EntityVisible(e->room->NPC[2]->Collider, Collider)) {
						e->room->NPC[2]->State = 0.0f;
						e->room->NPC[2]->State3 = 0.0f;
					}

					if (bbEq(e->room->NPC[2]->State, 1.0f)) e->room->RoomDoors[5]->open = 1;
				} else {
					CanSave = 1;
					if (bbNe(e->room->NPC[2]->State, 1.0f)) {
						if (EntityX(Collider) < e->room->x + 1384.0f * RoomScale) e->EventState = Max(e->EventState, 900.0f);

						if (bbEq(e->room->RoomDoors[5]->openstate, 0.0f)) {
							// HideEntity e\room\NPC[1]\obj
							// HideEntity e\room\NPC[1]\Collider
							//
							// HideEntity e\room\NPC[2]\obj
							// HideEntity e\room\NPC[2]\Collider

							if (e->room->NPC[1] != nullptr) RemoveNPC(e->room->NPC[1]);
							if (e->room->NPC[2] != nullptr) RemoveNPC(e->room->NPC[2]);

							e->EventState2 = 1.0f;
						}
					}
				}
			}

			//	If e\EventState > 900+3*70 And e\EventState < 900+4*70 Then
			//		CameraShake = 0.2
			//	ElseIf e\EventState > 900+32.3*70 And e\EventState < 900+34*70
			//		CameraShake = 0.4
			//	ElseIf e\EventState > 900+51*70 And e\EventState < 900+53.5*70
			//		CameraShake = 1.0
			//	ElseIf e\EventState > 900+57.5*70 And e\EventState < 900+58.5*70
			//		CameraShake = 0.4
			//	EndIf

			PositionEntity(e->room->Objects[0], EntityX(e->room->Objects[0], 1), -Max(e->EventState - 1300.0f, 0.0f) / 4500.0f, EntityZ(e->room->Objects[0], 1), 1);
			RotateEntity(e->room->Objects[0], -Max(e->EventState - 1320.0f, 0.0f) / 130.0f, 0.0f, -Max(e->EventState - 1300.0f, 0.0f) / 40.0f, 1);

			PositionEntity(e->room->Objects[1], EntityX(e->room->Objects[1], 1), -Max(e->EventState - 1800.0f, 0.0f) / 5000.0f, EntityZ(e->room->Objects[1], 1), 1);
			RotateEntity(e->room->Objects[1], -Max(e->EventState - 2040.0f, 0.0f) / 135.0f, 0.0f, -Max(e->EventState - 2040.0f, 0.0f) / 43.0f, 1);

			if (EntityDistance(e->room->Objects[0], Collider) < 2.5f) {
				if (Rand(300) == 2) PlaySound2(DecaySFX(Rand(1, 3)), Camera, e->room->Objects[0], 3.0f);
			}
		}

		if (e->EventState < 2000.0f) {
			if (e->SoundCHN == 0) {
				e->SoundCHN = PlaySound_Strict(AlarmSFX(0));
			} else {
				if (!ChannelPlaying(e->SoundCHN)) e->SoundCHN = PlaySound_Strict(AlarmSFX(0));
			}
		}

		if (e->EventState3 < 11.0f) {
			if (!ChannelPlaying(e->SoundCHN2)) {
				e->EventState3 += 1.0f;

				if (e->Sound2 != 0) {
					FreeSound_Strict(e->Sound2);
					e->Sound2 = {};
				}

				e->Sound2 = LoadSound_Strict("SFX\\Alarm\\Alarm2_" + bbStr(bbInt(e->EventState3)) + ".ogg");
				e->SoundCHN2 = PlaySound_Strict(e->Sound2);
			} else {
				if (bbInt(e->EventState3) == 8) CameraShake = 1.0f;
			}
		}

		if (std::fmod(e->EventState, 600.0f) > 300.0f && std::fmod(e->EventState + FPSfactor, 600.0f) < 300.0f) {
			i = bbInt(Floor((e->EventState - 5000.0f) / 600.0f) + 1.0f);

			if (i == 0) PlaySound_Strict(LoadTempSound("SFX\\Room\\Intro\\PA\\scripted\\scripted6.ogg"));

			if (i > 0 && i < 26) {
				if (!CommotionState(i)) { // Prevents the same commotion file from playing more then once.
					PlaySound_Strict(LoadTempSound("SFX\\Room\\Intro\\Commotion\\Commotion" + bbStr(i) + ".ogg"));
					CommotionState(i) = 1;
				}
			}

			if (i > 26) {
				if (e->room->NPC[0] != nullptr) RemoveNPC(e->room->NPC[0]);
				// If e\room\NPC[1] <> Null Then RemoveNPC(e\room\NPC[1])
				// If e\room\NPC[2] <> Null Then RemoveNPC(e\room\NPC[2])

				FreeEntity(e->room->Objects[0]);
				FreeEntity(e->room->Objects[1]);
				e->room->Objects[0] = {};
				e->room->Objects[1] = {};

				DebugLog("delete alarm");

				RemoveEvent(e);
			}
		}
	}
	return EventFlow::Next;
}

static void registerUpdates(core::Registry<EventType> &reg) {
	content::add(reg, "alarm", {.update = updateAlarm});
}

void content::registerEventsAlarm(Registries &reg) {
	registerUpdates(reg.events);
}
