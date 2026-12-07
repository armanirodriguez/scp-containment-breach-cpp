#include "game.h"
#include "content/register_base.h"

// The update handler of the event pocketdimension, SCP-106's pocket dimension (docs/ARCHITECTURE.md 7.5), in a file
// of its own because it is over about 300 lines. extract.py moves it here from the event chain in
// event/update_events.cpp with the job tools/refactor/jobs/M24/pocketdimension.json. The handler is the body of its
// branch, token for token.

static EventFlow updatePocketdimension(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Decal> &de = s.de;
	float &dist = s.dist;
	int &i = s.i;
	int &temp = s.temp;
	int &pvt = s.pvt;
	bbRef<Particle> &p = s.p;
	bbRef<Room> &r = s.r;
	bbRef<Event> &e2 = s.e2;
	float &x = s.x;
	float &y = s.y;
	float &z = s.z;
	float &angle = s.angle;

	// eventstate: a timer for scaling the tunnels in the starting room
	// eventstate2:
	// 0 if the player is in the starting room
	// 1 if in the room with the throne, moving pillars, plane etc
	// 12-15 if player is in the room with the tall pillars
	// (goes down from 15 to 12 And 106 teleports from pillar to another, pillars being room\objects[12 to 15])
	// eventstate3:
	// 1 when appearing in the tunnel that looks like the tunnels in hcz
	// 2 after opening the door in the tunnel
	// otherwise 0

	if (PlayerRoom == e->room) {
		ShowEntity(e->room->obj);

		PlayerFallingPickDistance = 0.0f;

		Injuries += FPSfactor * 5e-05f;
		PrevSecondaryLightOn = SecondaryLightOn;
		SecondaryLightOn = 1.0f;

		if ((EntityY(Collider) < 2000.0f * RoomScale) | (EntityY(Collider) > 2608.0f * RoomScale)) CurrStepSFX = 1;

		if (e->Sound == 0) LoadEventSound(e, "SFX\\Room\\PocketDimension\\Rumble.ogg");
		if (e->Sound2 == 0) e->Sound2 = LoadEventSound(e, "SFX\\Room\\PocketDimension\\PrisonVoices.ogg", 1);

		if (bbEq(e->EventState, 0.0f)) {
			CameraFogColor(Camera, 0.0f, 0.0f, 0.0f);
			CameraClsColor(Camera, 0.0f, 0.0f, 0.0f);
			e->EventState = 0.1f;
		}

		if ((EntityY(Collider) < 2000.0f * RoomScale || bbEq(e->EventState3, 0.0f)) | (EntityY(Collider) > 2608.0f * RoomScale)) {
			ShouldPlay = 3;
		} else {
			ShouldPlay = 0;
		}

		ScaleEntity(e->room->obj, RoomScale, RoomScale * (1.0f + Sin(e->EventState / 14.0f) * 0.2f), RoomScale);
		for (i = 0; i <= 7; i++) {
			ScaleEntity(e->room->Objects[i], RoomScale * (1.0f + bbAbs(Sin(e->EventState / 21.0f + float(i) * 45.0f) * 0.1f)), RoomScale * (1.0f + Sin(e->EventState / 14.0f + float(i) * 20.0f) * 0.1f), RoomScale, 1);
		}
		ScaleEntity(e->room->Objects[9], RoomScale * (1.5f + bbAbs(Sin(e->EventState / 21.0f + float(i) * 45.0f) * 0.1f)), RoomScale * (1.0f + Sin(e->EventState / 14.0f + float(i) * 20.0f) * 0.1f), RoomScale, 1);

		e->EventState += FPSfactor;

		if (bbEq(e->EventState2, 0.0f)) {
			e->room->RoomDoors[0]->open = 0;
			e->room->RoomDoors[1]->open = 0;

			if (Curr106->State > 0.0f) { // 106 circles around the starting room
				angle = std::fmod(e->EventState / 10.0f, 360.0f);
				PositionEntity(Curr106->Collider, EntityX(e->room->obj), 0.2f + 0.35f + Sin(e->EventState / 14.0f + float(i) * 20.0f) * 0.4f, EntityX(e->room->obj));
				RotateEntity(Curr106->Collider, 0.0f, angle, 0.0f);
				MoveEntity(Curr106->Collider, 0.0f, 0.0f, 6.0f - Sin(e->EventState / 10.0f));
				AnimateNPC(Curr106, 55.0f, 104.0f, 0.5f);
				RotateEntity(Curr106->Collider, 0.0f, angle + 90.0f, 0.0f);
				Curr106->Idle = 1.0f;
				ShowEntity(Curr106->obj);
				ShowEntity(Curr106->Collider);
				ResetEntity(Curr106->Collider);
				Curr106->GravityMult = 0.0f;
				Curr106->DropSpeed = 0.0f;
				PositionEntity(Curr106->obj, EntityX(Curr106->Collider), EntityY(Curr106->Collider) - 0.15f, EntityZ(Curr106->Collider));
				RotateEntity(Curr106->obj, 0.0f, EntityYaw(Curr106->Collider), 0.0f);

				if (e->EventState > 4550.0f) {
					if (Rand(800) == 1) {
						PlaySound_Strict(HorrorSFX(8));
						Curr106->State = -0.1f;
						Curr106->Idle = 0.0f;
						e->EventState = 601.0f;
					}
				}
			}
		}

		if (EntityDistance(Collider, Curr106->Collider) < 0.3f) { // 106 attacks if close enough to player
			Curr106->Idle = 0.0f;
			Curr106->State = -10.0f;
		}

		if (bbEq(e->EventState2, 1.0f)) { // in the second room

			PositionEntity(e->room->Objects[9], EntityX(e->room->Objects[8], 1) + 3384.0f * RoomScale, 0.0f, EntityZ(e->room->Objects[8], 1));

			TranslateEntity(e->room->Objects[9], Cos(e->EventState * 0.8f) * 5.0f, 0.0f, Sin(e->EventState * 1.6f) * 4.0f, 1);
			RotateEntity(e->room->Objects[9], 0.0f, e->EventState * 2.0f, 0.0f);

			PositionEntity(e->room->Objects[10], EntityX(e->room->Objects[8], 1), 0.0f, EntityZ(e->room->Objects[8], 1) + 3384.0f * RoomScale);

			TranslateEntity(e->room->Objects[10], Sin(e->EventState * 1.6f) * 4.0f, 0.0f, Cos(e->EventState * 0.8f) * 5.0f, 1);
			RotateEntity(e->room->Objects[10], 0.0f, e->EventState * 2.0f, 0.0f);

			if (bbEq(e->EventState3, 1.0f) || bbEq(e->EventState3, 2.0f)) { // the "trick room"
				if (bbEq(e->EventState3, 1.0f) && (e->room->RoomDoors[0]->openstate > 150.0f || e->room->RoomDoors[1]->openstate > 150.0f)) {
					PlaySound_Strict(LoadTempSound("SFX\\Horror\\Horror16.ogg"));
					BlurTimer = 800.0f;
					e->EventState3 = 2.0f;
				}

				if (EntityY(Collider) < 5.0f) e->EventState3 = 0.0f;
			} else {
				// the trenches
				if (EntityY(Collider) > 6.0f) {
					ShouldPlay = 15;

					CameraFogColor(Camera, 38.0f, 55.0f, 47.0f);
					CameraClsColor(Camera, 38.0f, 55.0f, 47.0f);

					if (EntityX(e->room->Objects[20], 1) < EntityX(e->room->Objects[8], 1) - 4000.0f * RoomScale) {
						e->SoundCHN2 = PlaySound_Strict(e->Sound2);

						PositionEntity(e->room->Objects[20], EntityX(Collider, 1) + 4000.0f * RoomScale, 12.0f, EntityZ(Collider, 1));
					}

					MoveEntity(Collider, 0.0f, Min(12.0f - EntityY(Collider), 0.0f) * FPSfactor, 0.0f);

					x = -FPSfactor * RoomScale * 4.0f;
					y = 17.0f - bbAbs(EntityX(Collider) - EntityX(e->room->Objects[20])) * 0.5f - EntityY(e->room->Objects[20]);
					z = EntityZ(Collider, 1) - EntityZ(e->room->Objects[20]);
					TranslateEntity(e->room->Objects[20], x, y, z, 1);
					RotateEntity(e->room->Objects[20], -90.0f - (EntityX(Collider) - EntityX(e->room->Objects[20])) * 1.5f, -90.0f, 0.0f, 1);

					// check if the plane can see the player
					int safe = 0;
					for (i = 0; i <= 2; i++) {
						switch (i) {
							case 0: {
								x = -1452.0f * RoomScale;
								z = -37.0f * RoomScale;
								break;
							}
							case 1: {
								x = -121.0f * RoomScale;
								z = 188.0f * RoomScale;
								break;
							}
							case 2: {
								x = 1223.0f * RoomScale;
								z = -196.0f * RoomScale;
								break;
							}
						}

						x += EntityX(e->room->Objects[8], 1);
						z += EntityZ(e->room->Objects[8], 1);

						if (Distance(EntityX(Collider), EntityZ(Collider), x, z) < 200.0f * RoomScale) {
							safe = 1;
							break;
						}
					}

					dist = EntityDistance(Collider, e->room->Objects[20]);

					if (int(e->SoundCHN2 != 0) & ChannelPlaying(e->SoundCHN2)) {
						e->SoundCHN2 = LoopSound2(e->Sound2, e->SoundCHN2, Camera, Camera, 10.0f, 0.3f + float(!safe) * 0.6f);
					}

					if (safe) {
						EntityTexture(e->room->Objects[20], e->room->Objects[18]);
					} else if (dist < 8.0f) {
						e->SoundCHN = LoopSound2(e->Sound, e->SoundCHN, Camera, e->room->Objects[20], 8.0f);
						EntityTexture(e->room->Objects[20], e->room->Objects[19]);
						Injuries += (8.0f - dist) * FPSfactor * 0.0003f;

						if (dist < 7.0f) {
							pvt = CreatePivot();
							PositionEntity(pvt, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
							PointEntity(pvt, e->room->Objects[20]);
							TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
							user_camera_pitch = CurveAngle(EntityPitch(pvt), user_camera_pitch + 90.0f, 10.0f);
							user_camera_pitch -= 90.0f;
							RotateEntity(Collider, EntityPitch(Collider), CurveAngle(EntityYaw(pvt), EntityYaw(Collider), 10.0f), 0.0f);
							FreeEntity(pvt);
						}
					}

					CameraShake = Max(4.0f + float(!safe) * 4.0f - dist, 0.0f);

					// check if player is at the sinkhole (the exit from the trench room)
					if (EntityY(Collider) < 8.5f) {
						LoadEventSound(e, "SFX\\Room\\PocketDimension\\Rumble.ogg");
						LoadEventSound(e, "SFX\\Room\\PocketDimension\\PrisonVoices.ogg", 1);

						// move to the "exit room"
						BlurTimer = 1500.0f;
						e->EventState2 = 1.0f;
						BlinkTimer = -10.0f;

						PositionEntity(Collider, EntityX(e->room->Objects[8], 1) - 400.0f * RoomScale, -304.0f * RoomScale, EntityZ(e->room->Objects[8], 1));
						ResetEntity(Collider);

						CameraFogColor(Camera, 0.0f, 0.0f, 0.0f);
						CameraClsColor(Camera, 0.0f, 0.0f, 0.0f);
					}

				} else {
					e->EventState3 = 0.0f;

					for (i = 9; i <= 10; i++) {
						dist = Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->Objects[i], 1), EntityZ(e->room->Objects[i], 1));
						if (dist < 6.0f) {
							if (dist < 100.0f * RoomScale) {
								pvt = CreatePivot();
								PositionEntity(pvt, EntityX(e->room->Objects[i], 1), EntityY(Collider), EntityZ(e->room->Objects[i], 1));

								PointEntity(pvt, Collider);
								RotateEntity(pvt, 0.0f, float(bbInt(EntityYaw(pvt) / 90.0f) * 90), 0.0f, 1);
								MoveEntity(pvt, 0.0f, 0.0f, 100.0f * RoomScale);
								PositionEntity(Collider, EntityX(pvt), EntityY(Collider), EntityZ(pvt));

								FreeEntity(pvt);

								if (bbEq(KillTimer, 0.0f)) {
									DeathMSG = "In addition to the decomposed appearance typical of SCP-106's victims, the body exhibits injuries that have not been observed before: ";
									DeathMSG += "massive skull fracture, three broken ribs, fractured shoulder and multiple heavy lacerations.";

									PlaySound_Strict(LoadTempSound("SFX\\Room\\PocketDimension\\Impact.ogg"));
									KillTimer = -1.0f;
								}
							}
							if (bbFloat(e->EventStr) < 1000.0f) {
								e->SoundCHN = LoopSound2(e->Sound, e->SoundCHN, Camera, e->room->Objects[i], 6.0f);
							}
						}
					}

					pvt = CreatePivot();
					PositionEntity(pvt, EntityX(e->room->Objects[8], 1) - 1536.0f * RoomScale, 500.0f * RoomScale, EntityZ(e->room->Objects[8], 1) + 608.0f * RoomScale);
					if (EntityDistance(pvt, Collider) < 5.0f) {
						e->SoundCHN2 = LoopSound2(e->Sound2, e->SoundCHN2, Camera, pvt, 3.0f);
					}
					FreeEntity(pvt);

					// 106's eyes
					ShowEntity(e->room->Objects[17]);
					PositionEntity(e->room->Objects[17], EntityX(e->room->Objects[8], 1), 1376.0f * RoomScale, EntityZ(e->room->Objects[8], 1) - 2848.0f * RoomScale);
					PointEntity(e->room->Objects[17], Collider);
					TurnEntity(e->room->Objects[17], 0.0f, 180.0f, 0.0f);

					temp = bbInt(EntityDistance(Collider, e->room->Objects[17]));
					if (double(temp) < 2000.0f * RoomScale) {
						Injuries += FPSfactor / 4000.0f;
						e->EventStr = bbStr(bbFloat(e->EventStr) + FPSfactor / 1000.0f);

						// If Injuries > 1.0 Then
						if (bbFloat(e->EventStr) > 1.0f && bbFloat(e->EventStr) < 1000.0f) {
							PlaySound_Strict(LoadTempSound("SFX\\Room\\PocketDimension\\Kneel.ogg"));
							LoadEventSound(e, "SFX\\Room\\PocketDimension\\Screech.ogg");
							e->EventStr = "1000.0";
							DebugLog("Loaded screech sound");
						}

						Sanity = Max(Sanity - FPSfactor / float(temp) / 8.0f, -1000.0f);

						// e\SoundCHN = LoopSound2(OldManSFX(4), e\SoundCHN, Camera, e\room\Objects[17], 5.0, 0.6)

						CurrCameraZoom = Max(CurrCameraZoom, (Sin(float(MilliSecs2()) / 20.0f) + 1.0f) * 15.0f * Max((6.0f - float(temp)) / 6.0f, 0.0f));

						pvt = CreatePivot();
						PositionEntity(pvt, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
						PointEntity(pvt, e->room->Objects[17]);
						TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
						user_camera_pitch = CurveAngle(EntityPitch(pvt), user_camera_pitch + 90.0f, Min(Max(15000.0f / -Sanity, 15.0f), 500.0f));
						user_camera_pitch -= 90.0f;
						RotateEntity(Collider, EntityPitch(Collider), CurveAngle(EntityYaw(pvt), EntityYaw(Collider), Min(Max(15000.0f / -Sanity, 15.0f), 500.0f)), 0.0f);
						FreeEntity(pvt);

						// teleport the player to the trenches
						if (Crouch) {
							BlinkTimer = -10.0f;
							PositionEntity(Collider, EntityX(e->room->Objects[8], 1) - 1344.0f * RoomScale, 2944.0f * RoomScale, EntityZ(e->room->Objects[8], 1) - 1184.0f * RoomScale);
							ResetEntity(Collider);
							Crouch = 0;

							LoadEventSound(e, "SFX\\Room\\PocketDimension\\Explosion.ogg");
							LoadEventSound(e, "SFX\\Room\\PocketDimension\\TrenchPlane.ogg", 1);
							PositionEntity(e->room->Objects[20], EntityX(e->room->Objects[8], 1) - 1000.0f, 0.0f, 0.0f, 1);

							e->EventStr = "0.0";
						}
					} else if (EntityY(Collider) < -180.0f * RoomScale) { // the "exit room"
						temp = bbInt(Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->Objects[8], 1) + 1024.0f * RoomScale, EntityZ(e->room->Objects[8], 1)));
						if (double(temp) < 640.0f * RoomScale) {
							BlurTimer = (640.0f * RoomScale - float(temp)) * 3000.0f;

							e->SoundCHN2 = LoopSound2(DecaySFX(Rand(1, 3)), e->SoundCHN2, Camera, Collider, 2.0f, (640.0f * RoomScale - float(temp)) * bbAbs(CurrSpeed) * 100.0f);
							CurrSpeed = CurveValue(0.0f, CurrSpeed, float(temp * 10));

							if (double(temp) < 130.0f * RoomScale) {
								for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
									if (r->roomTemplate->Name == "room2shaft") {
										GiveAchievement(Achv::Pd);
										e->EventState = 0.0f;
										e->EventState2 = 0.0f;

										SecondaryLightOn = PrevSecondaryLightOn;
										PrevSecondaryLightOn = 0.0f;

										BlinkTimer = -10.0f;
										LightBlink = 5.0f;

										BlurTimer = 1500.0f;

										PlayerRoom = r;

										PlaySound_Strict(LoadTempSound("SFX\\Room\\PocketDimension\\Exit.ogg"));

										TeleportEntity(Collider, EntityX(r->Objects[0], 1), 0.4f, EntityZ(r->Objects[0], 1), 0.3f, 1);

										UpdateRooms();
										UpdateDoors();
										Curr106->State = 10000.0f;
										Curr106->Idle = 0.0f;

										de = CreateDecal(0, EntityX(r->Objects[0], 1), EntityY(r->Objects[0], 1), EntityZ(r->Objects[0], 1), 270.0f, float(Rand(360)), 0.0f);
										TeleportEntity(de->obj, EntityX(r->Objects[0], 1), EntityY(r->Objects[0], 1) + 0.6f, EntityZ(r->Objects[0], 1), 0.0f, 1, 4.0f, 1);

										for (e2 = bbFirst<Event>(); e2 != nullptr; e2 = bbAfter(e2)) {
											if (e2->EventName == "room2sl") {
												e2->EventState3 = 0.0f;
												UpdateLever(e2->room->Levers[0]);
												RotateEntity(e2->room->Levers[0], 0.0f, EntityYaw(e2->room->Levers[0]), 0.0f);
												TurnCheckpointMonitorsOff(0);
												break;
											}
										}
										break;
									}
								}
							}
						}
					}
				}
			}

			if (EntityY(Collider) < -1600.0f * RoomScale) {
				if (EntityDistance(Collider, e->room->Objects[8]) > 4750.0f * RoomScale) {
					CameraFogColor(Camera, 0.0f, 0.0f, 0.0f);
					CameraClsColor(Camera, 0.0f, 0.0f, 0.0f);

					DropSpeed = 0.0f;
					BlurTimer = 500.0f;
					BlurTimer = 1500.0f;
					PositionEntity(Collider, EntityX(e->room->obj, 1), 0.4f, EntityX(e->room->obj, 1));
					for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
						if (r->roomTemplate->Name == "room106") {
							e->EventState = 0.0f;
							e->EventState2 = 0.0f;

							TeleportEntity(Collider, EntityX(r->Objects[10], 1), 0.4f, EntityZ(r->Objects[10], 1), 0.3f, 1);

							GiveAchievement(Achv::Pd);
							SecondaryLightOn = PrevSecondaryLightOn;
							PrevSecondaryLightOn = 0.0f;

							Curr106->State = 10000.0f;
							Curr106->Idle = 0.0f;

							for (e2 = bbFirst<Event>(); e2 != nullptr; e2 = bbAfter(e2)) {
								if (e2->EventName == "room2sl") {
									e2->EventState3 = 0.0f;
									UpdateLever(e2->room->Levers[0]);
									RotateEntity(e2->room->Levers[0], 0.0f, EntityYaw(e2->room->Levers[0]), 0.0f);
									TurnCheckpointMonitorsOff(0);
									break;
								}
							}
							break;
						}
					}
					ResetEntity(Collider);

					e->EventState2 = 0.0f;
					UpdateDoorsTimer = 0.0f;
					UpdateDoors();
					UpdateRooms();
				} else { // the player is not at the exit, must've fallen down

					if (KillTimer >= 0.0f) {
						PlaySound_Strict(HorrorSFX(8));
						DeathMSG = "In addition to the decomposed appearance typical of the victims of SCP-106, the subject seems to have suffered multiple heavy fractures to both of his legs.";
					}
					KillTimer = Min(-1.0f, KillTimer);
					BlurTimer = 3000.0f;
				}
			}

			UpdateDoorsTimer = 0.0f;
			UpdateDoors();
			UpdateRooms();

		} else if (bbEq(e->EventState2, 0.0f)) {
			dist = EntityDistance(Collider, e->room->obj);

			if (dist > 1700.0f * RoomScale) {
				BlinkTimer = -10.0f;

				switch (Rand(25)) {
					case 1:
					case 2:
					case 3:
					case 4: {
						PlaySound_Strict(OldManSFX(3));

						pvt = CreatePivot();
						PositionEntity(pvt, EntityX(Collider), EntityY(Collider), EntityZ(Collider));

						PointEntity(pvt, e->room->obj);
						MoveEntity(pvt, 0.0f, 0.0f, dist * 1.9f);
						PositionEntity(Collider, EntityX(pvt), EntityY(Collider), EntityZ(pvt));
						ResetEntity(Collider);

						MoveEntity(pvt, 0.0f, 0.0f, 0.8f);
						PositionEntity(e->room->Objects[10], EntityX(pvt), 0.0f, EntityZ(pvt));
						RotateEntity(e->room->Objects[10], 0.0f, EntityYaw(pvt), 0.0f, 1);

						FreeEntity(pvt);
						break;
					}
					case 5:
					case 6:
					case 7:
					case 8:
					case 9:
					case 10: {
						e->EventState2 = 1.0f;
						BlinkTimer = -10.0f;
						PlaySound_Strict(OldManSFX(3));

						PositionEntity(Collider, EntityX(e->room->Objects[8], 1), 0.5f, EntityZ(e->room->Objects[8], 1));
						ResetEntity(Collider);
						break;
					}
					case 11:
					case 12: { // middle of the large starting room
						BlurTimer = 500.0f;
						PositionEntity(Collider, EntityX(e->room->obj), 0.5f, EntityZ(e->room->obj));
						break;
					}
					case 13:
					case 14:
					case 15: { // "exit room"
						BlurTimer = 1500.0f;
						e->EventState2 = 1.0f;
						BlinkTimer = -10.0f;

						PositionEntity(Collider, EntityX(e->room->Objects[8], 1) - 400.0f * RoomScale, -304.0f * RoomScale, EntityZ(e->room->Objects[8], 1));
						ResetEntity(Collider);
						break;
					}
					case 16:
					case 17:
					case 18:
					case 19: {
						BlurTimer = 1500.0f;
						for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
							if (r->roomTemplate->Name == "tunnel") {
								GiveAchievement(Achv::Pd);
								e->EventState = 0.0f;
								e->EventState2 = 0.0f;

								SecondaryLightOn = PrevSecondaryLightOn;
								PrevSecondaryLightOn = 0.0f;
								TeleportEntity(Collider, EntityX(r->obj, 1), 0.4f, EntityZ(r->obj, 1), 0.3f, 1);
								Curr106->State = 250.0f;
								Curr106->Idle = 0.0f;

								for (e2 = bbFirst<Event>(); e2 != nullptr; e2 = bbAfter(e2)) {
									if (e2->EventName == "room2sl") {
										e2->EventState3 = 0.0f;
										UpdateLever(e2->room->Levers[0]);
										RotateEntity(e2->room->Levers[0], 0.0f, EntityYaw(e2->room->Levers[0]), 0.0f);
										TurnCheckpointMonitorsOff(0);
										break;
									}
								}
								break;
							}
						}
						break;
					}
					case 20:
					case 21:
					case 22: { // the tower room
						BlinkTimer = -10.0f;
						PositionEntity(Collider, EntityX(e->room->Objects[12], 1), 0.6f, EntityZ(e->room->Objects[12], 1));
						ResetEntity(Collider);
						e->EventState2 = 15.0f;
						break;
					}
					case 23:
					case 24:
					case 25: {
						BlurTimer = 1500.0f;
						e->EventState2 = 1.0f;
						e->EventState3 = 1.0f;
						BlinkTimer = -10.0f;

						PlaySound_Strict(OldManSFX(3));

						PositionEntity(Collider, EntityX(e->room->Objects[8], 1), 2288.0f * RoomScale, EntityZ(e->room->Objects[8], 1));
						ResetEntity(Collider);
						break;
					}
				}

				UpdateDoorsTimer = 0.0f;
				UpdateDoors();
				UpdateRooms();
			}
		} else { // pillar room
			CameraFogColor(Camera, 38.0f * 0.5f, 55.0f * 0.5f, 47.0f * 0.5f);
			CameraClsColor(Camera, 38.0f * 0.5f, 55.0f * 0.5f, 47.0f * 0.5f);

			if (ParticleAmount > 0) {
				if (Rand(800) == 1) {
					angle = EntityYaw(Camera, 1) + Rnd(150.0f, 210.0f);
					p = CreateParticle(EntityX(Collider) + Cos(angle) * 7.5f, 0.0f, EntityZ(Collider) + Sin(angle) * 7.5f, 3, 4.0f, 0.0f, 2500);
					EntityBlend(p->obj, 2);
					// EntityFX(p\obj, 1)
					p->speed = 0.01f;
					p->SizeChange = 0.0f;
					PointEntity(p->pvt, Camera);
					TurnEntity(p->pvt, 0.0f, 145.0f, 0.0f, 1);
					TurnEntity(p->pvt, float(Rand(10, 20)), 0.0f, 0.0f, 1);
				}
			}

			if (e->EventState2 > 12.0f) {
				Curr106->Idle = 1.0f;
				PositionEntity(Curr106->Collider, EntityX(e->room->Objects[bbInt(e->EventState2)], 1), 0.27f, EntityZ(e->room->Objects[bbInt(e->EventState2)], 1));

				PointEntity(Curr106->Collider, Camera);
				TurnEntity(Curr106->Collider, 0.0f, Sin(float(MilliSecs2() / 20)) * 6.0f, 0.0f, 1);
				MoveEntity(Curr106->Collider, 0.0f, 0.0f, Sin(float(MilliSecs2() / 15)) * 0.06f);

				ShowEntity(Curr106->obj);
				ShowEntity(Curr106->Collider);
				ResetEntity(Curr106->Collider);
				Curr106->GravityMult = 0.0f;
				Curr106->DropSpeed = 0.0f;
				PositionEntity(Curr106->obj, EntityX(Curr106->Collider), EntityY(Curr106->Collider) - 0.15f, EntityZ(Curr106->Collider));
				RotateEntity(Curr106->obj, 0.0f, EntityYaw(Curr106->Collider), 0.0f);

				if (Rand(750) == 1 && e->EventState2 > 12.0f) {
					BlinkTimer = -10.0f;
					e->EventState2 -= 1.0f;
					PlaySound_Strict(HorrorSFX(8));
				}

				if (bbEq(e->EventState2, 12.0f)) {
					CameraShake = 1.0f;
					PositionEntity(Curr106->Collider, EntityX(e->room->Objects[bbInt(e->EventState2)], 1), -1.0f, EntityZ(e->room->Objects[bbInt(e->EventState2)], 1));
					Curr106->State = -10.0f;
					ResetEntity(Curr106->Collider);
				}

			} else {
				Curr106->State = -10.0f;
				Curr106->Idle = 0.0f;
			}

			if (EntityY(Collider) < -1600.0f * RoomScale) {
				// player is at the exit
				if (Distance(EntityX(e->room->Objects[16], 1), EntityZ(e->room->Objects[16], 1), EntityX(Collider), EntityZ(Collider)) < 144.0f * RoomScale) {
					CameraFogColor(Camera, 0.0f, 0.0f, 0.0f);
					CameraClsColor(Camera, 0.0f, 0.0f, 0.0f);

					DropSpeed = 0.0f;
					BlurTimer = 500.0f;
					PositionEntity(Collider, EntityX(e->room->obj), 0.5f, EntityZ(e->room->obj));
					ResetEntity(Collider);
					e->EventState2 = 0.0f;
					UpdateDoorsTimer = 0.0f;
					UpdateDoors();
					UpdateRooms();
				} else { // somewhere else -> must've fallen down
					if (KillTimer >= 0.0f) PlaySound_Strict(HorrorSFX(8));
					KillTimer = Min(-1.0f, KillTimer);
					BlurTimer = 3000.0f;
				}
			}
		}

	} else {
		HideEntity(e->room->obj);
		// CameraClsColor Camera, 0,0,0
		e->EventState = 0.0f;
		e->EventState2 = 0.0f;
		e->EventState3 = 0.0f;
		e->EventStr = "0.0";
	}
	return EventFlow::Next;
}

static void registerUpdates(core::Registry<EventType> &reg) {
	content::add(reg, "pocketdimension", {.update = updatePocketdimension});
}

void content::registerEventsPocketdimension(Registries &reg) {
	registerUpdates(reg.events);
}
