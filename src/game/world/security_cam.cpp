#include "game.h"

// -------------------------------------------------------------------------------------------------------

bbArray<int> GorePics;
bbRef<SecurityCams> SelectedMonitor;
bbRef<SecurityCams> CoffinCam;

bbVec<int, 3> ScreenTexs;

int CurrRoom2slRenderCam;
int Room2slCam;

bbRef<SecurityCams> CreateSecurityCam(float x, float y, float z, bbRef<Rooms> r, int screen) {
	bbRef<SecurityCams> sc = bbNew<SecurityCams>();

	sc->obj = CopyEntity(CamBaseOBJ);
	ScaleEntity(sc->obj, 0.0015f, 0.0015f, 0.0015f);
	sc->CameraObj = CopyEntity(CamOBJ);
	ScaleEntity(sc->CameraObj, 0.01f, 0.01f, 0.01f);

	sc->room = r;

	sc->Screen = screen;
	if (screen) {
		sc->AllowSaving = 1;

		sc->RenderInterval = 12.0f;

		float scale = RoomScale * 4.5f * 0.4f;

		sc->ScrObj = CreateSprite();
		EntityFX(sc->ScrObj, 17);
		SpriteViewMode(sc->ScrObj, 2);
		sc->ScrTexture = 0;
		EntityTexture(sc->ScrObj, ScreenTexs[sc->ScrTexture]);
		ScaleSprite(sc->ScrObj, MeshWidth(Monitor) * scale * 0.95f * 0.5f, MeshHeight(Monitor) * scale * 0.95f * 0.5f);

		sc->ScrOverlay = CreateSprite(sc->ScrObj);
		//	scaleSprite(sc\scrOverlay , 0.5, 0.4)
		ScaleSprite(sc->ScrOverlay, MeshWidth(Monitor) * scale * 0.95f * 0.5f, MeshHeight(Monitor) * scale * 0.95f * 0.5f);
		MoveEntity(sc->ScrOverlay, 0.0f, 0.0f, -0.0005f);
		EntityTexture(sc->ScrOverlay, MonitorTexture);
		SpriteViewMode(sc->ScrOverlay, 2);
		EntityBlend(sc->ScrOverlay, 3);

		sc->MonitorObj = CopyEntity(Monitor, sc->ScrObj);

		ScaleEntity(sc->MonitorObj, scale, scale, scale);

		sc->Cam = CreateCamera();
		CameraViewport(sc->Cam, 0, 0, 512, 512);
		CameraRange(sc->Cam, 0.05f, 8.0f); // 6.0
		CameraZoom(sc->Cam, 0.8f);
		HideEntity(sc->Cam);
	}

	PositionEntity(sc->obj, x, y, z);

	if (r != nullptr) EntityParent(sc->obj, r->obj);

	return sc;
}

void UpdateSecurityCams() {
	CatchErrors("Uncaught (UpdateSecurityCams)");
	bbRef<SecurityCams> sc;

	// coffineffect = 0, not affected by 895
	// coffineffect = 1, constantly affected by 895
	// coffineffect = 2, 079 can broadcast 895 feed on this screen
	// coffineffect = 3, 079 broadcasting 895 feed

	for (sc = bbFirst<SecurityCams>(); sc != nullptr; sc = bbAfter(sc)) {
		int close = 0;
		if (sc->room == nullptr) {
			HideEntity(sc->Cam);
		} else {
			if (sc->room->dist < 6.0f || PlayerRoom == sc->room) {
				close = 1;
			} else if (sc->Cam != 0) {
				HideEntity(sc->Cam);
			}

			if (sc->room != nullptr) {
				if (sc->room->RoomTemplate->Name == "room2sl") sc->CoffinEffect = 0;
			}

			if (close || sc == CoffinCam) {
				if (sc->FollowPlayer) {
					if (sc != CoffinCam) {
						if (EntityVisible(sc->CameraObj, Camera)) {
							if (MTF_CameraCheckTimer > 0.0f) {
								MTF_CameraCheckDetected = 1;
							}
						}
					}
					PointEntity(sc->CameraObj, Camera);
					float temp = EntityPitch(sc->CameraObj);
					RotateEntity(sc->obj, 0.0f, CurveAngle(EntityYaw(sc->CameraObj), EntityYaw(sc->obj), 75.0f), 0.0f);

					if (temp < 40.0f) temp = 40.0f;
					if (temp > 70.0f) temp = 70.0f;
					RotateEntity(sc->CameraObj, CurveAngle(temp, EntityPitch(sc->CameraObj), 75.0f), EntityYaw(sc->obj), 0.0f);

					PositionEntity(sc->CameraObj, EntityX(sc->obj, 1), EntityY(sc->obj, 1) - 0.083f, EntityZ(sc->obj, 1));
					RotateEntity(sc->CameraObj, EntityPitch(sc->CameraObj), EntityYaw(sc->obj), 0.0f);
				} else {
					if (sc->turn > 0.0f) {
						if (sc->dir == 0) {
							sc->CurrAngle += 0.2f * FPSfactor;
							if (sc->CurrAngle > sc->turn * 1.3f) sc->dir = 1;
						} else {
							sc->CurrAngle -= 0.2f * FPSfactor;
							if (sc->CurrAngle < -sc->turn * 1.3f) sc->dir = 0;
						}
					}
					RotateEntity(sc->obj, 0.0f, float(sc->room->angle) + sc->angle + Max(Min(sc->CurrAngle, sc->turn), -sc->turn), 0.0f);

					PositionEntity(sc->CameraObj, EntityX(sc->obj, 1), EntityY(sc->obj, 1) - 0.083f, EntityZ(sc->obj, 1));
					RotateEntity(sc->CameraObj, EntityPitch(sc->CameraObj), EntityYaw(sc->obj), 0.0f);

					if (sc->Cam != 0) {
						PositionEntity(sc->Cam, EntityX(sc->CameraObj, 1), EntityY(sc->CameraObj, 1), EntityZ(sc->CameraObj, 1));
						RotateEntity(sc->Cam, EntityPitch(sc->CameraObj), EntityYaw(sc->CameraObj), 0.0f);
						MoveEntity(sc->Cam, 0.0f, 0.0f, 0.1f);
					}

					if (sc != CoffinCam) {
						if (bbAbs(DeltaYaw(sc->CameraObj, Camera)) < 60.0f) {
							if (EntityVisible(sc->CameraObj, Camera)) {
								if (MTF_CameraCheckTimer > 0.0f) {
									MTF_CameraCheckDetected = 1;
								}
							}
						}
					}
				}
			}

			if (close == 1) {
				if (sc->Screen) {
					sc->State += FPSfactor;

					if (int(BlinkTimer > -5.0f) & EntityInView(sc->ScrObj, Camera)) {
						if (EntityVisible(Camera, sc->ScrObj)) {
							if ((sc->CoffinEffect == 1 || sc->CoffinEffect == 3) && !Wearing714 && WearingHazmat < 3 && WearingGasMask < 3) {
								if (BlinkTimer > -5.0f) {
									Sanity -= FPSfactor;
									DebugLog(bbStr(Sanity));
									RestoreSanity = 0;
								}
							}
						}
					}

					if (Sanity < -1000.0f) {
						DeathMSG = Chr(34) + "What we know is that he died of cardiac arrest. My guess is that it was caused by SCP-895, although it has never been observed affecting video equipment from this far before. ";
						DeathMSG = DeathMSG + "Further testing is needed to determine whether SCP-895's " + Chr(34) + "Red Zone" + Chr(34) + " is increasing." + Chr(34);

						if (VomitTimer < -10.0f) {
							Kill();
						}
					}

					if (VomitTimer < 0.0f && Sanity < -800.0f) {
						RestoreSanity = 0;
						Sanity = -1010.0f;
					}

					if (int(BlinkTimer > -5.0f) & EntityInView(sc->ScrObj, Camera) & EntityVisible(Camera, sc->ScrObj)) {
						sc->InSight = 1;
					} else {
						sc->InSight = 0;
					}

					if (sc->State >= sc->RenderInterval) {
						// sc\InSight = False
						if (int(BlinkTimer > -5.0f) & EntityInView(sc->ScrObj, Camera)) {
							if (EntityVisible(Camera, sc->ScrObj)) {
								// sc\InSight = True
								if ((CoffinCam == nullptr) | (Rand(5) == 5) || sc->CoffinEffect != 3) {
									HideEntity(Camera);
									ShowEntity(sc->Cam);
									Cls();

									UpdateRoomLights(sc->Cam);

									SetBuffer(BackBuffer());
									RenderWorld();
									CopyRect(0, 0, 512, 512, 0, 0, BackBuffer(), TextureBuffer(ScreenTexs[sc->ScrTexture]));

									HideEntity(sc->Cam);
									ShowEntity(Camera);
								} else {
									HideEntity(Camera);
									ShowEntity(CoffinCam->room->obj);
									EntityAlpha(GetChild(CoffinCam->room->obj, 2), 1.0f);
									ShowEntity(CoffinCam->Cam);
									Cls();

									UpdateRoomLights(CoffinCam->Cam);

									SetBuffer(BackBuffer());
									RenderWorld();
									CopyRect(0, 0, 512, 512, 0, 0, BackBuffer(), TextureBuffer(ScreenTexs[sc->ScrTexture]));

									HideEntity(CoffinCam->room->obj);
									HideEntity(CoffinCam->Cam);
									ShowEntity(Camera);
								}
							}
						}
						sc->State = 0.0f;
					}

					if ((sc->CoffinEffect == 1 || sc->CoffinEffect == 3) && !Wearing714 && WearingHazmat < 3 && WearingGasMask < 3) {
						if (sc->InSight) {
							int pvt = CreatePivot();
							PositionEntity(pvt, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
							PointEntity(pvt, sc->ScrObj);

							RotateEntity(Collider, EntityPitch(Collider), CurveAngle(EntityYaw(pvt), EntityYaw(Collider), Min(Max(15000.0f / -Sanity, 20.0f), 200.0f)), 0.0f);

							TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
							user_camera_pitch = CurveAngle(EntityPitch(pvt), user_camera_pitch + 90.0f, Min(Max(15000.0f / -Sanity, 20.0f), 200.0f));
							user_camera_pitch -= 90.0f;

							FreeEntity(pvt);
							if ((sc->CoffinEffect == 1 || sc->CoffinEffect == 3) && !Wearing714) {
								if (Sanity < -800.0f) {
									if (Rand(3) == 1) EntityTexture(sc->ScrOverlay, MonitorTexture);
									if (Rand(6) < 5) {
										EntityTexture(sc->ScrOverlay, GorePics(Rand(0, 5)));
										if (sc->PlayerState == 1) PlaySound_Strict(HorrorSFX(1));
										sc->PlayerState = 2;
										if (sc->soundCHN == 0) {
											sc->soundCHN = PlaySound_Strict(HorrorSFX(4));
										} else {
											if (!ChannelPlaying(sc->soundCHN)) sc->soundCHN = PlaySound_Strict(HorrorSFX(4));
										}
										if ((sc->CoffinEffect == 3) & (Rand(200) == 1)) {
											sc->CoffinEffect = 2;
											sc->PlayerState = Rand(10000, 20000);
										}
									}
									BlurTimer = 1000.0f;
									if (bbEq(VomitTimer, 0.0f)) {
										VomitTimer = 1.0f;
									}
								} else if (Sanity < -500.0f) {
									if (Rand(7) == 1) EntityTexture(sc->ScrOverlay, MonitorTexture);
									if (Rand(50) == 1) {
										EntityTexture(sc->ScrOverlay, GorePics(Rand(0, 5)));
										if (sc->PlayerState == 0) PlaySound_Strict(HorrorSFX(0));
										sc->PlayerState = bbInt(Max(float(sc->PlayerState), 1.0f));
										if ((sc->CoffinEffect == 3) & (Rand(100) == 1)) {
											sc->CoffinEffect = 2;
											sc->PlayerState = Rand(10000, 20000);
										}
									}
								} else {
									EntityTexture(sc->ScrOverlay, MonitorTexture);
								}
							}
						}
					} else {
						if (sc->InSight) {
							if (Wearing714 || WearingHazmat == 3 || WearingGasMask == 3) {
								EntityTexture(sc->ScrOverlay, MonitorTexture);
							}
						}
					}

					if (sc->InSight & int(sc->CoffinEffect == 0) || sc->CoffinEffect == 2) {
						if (sc->PlayerState == 0) {
							sc->PlayerState = Rand(60000, 65000);
						}

						if (Rand(500) == 1) {
							EntityTexture(sc->ScrOverlay, OldAiPics(0));
						}

						if (MilliSecs2() % sc->PlayerState >= Rand(600)) {
							EntityTexture(sc->ScrOverlay, MonitorTexture);
						} else {
							if (sc->soundCHN == 0) {
								sc->soundCHN = PlaySound_Strict(LoadTempSound("SFX\\SCP\\079\\Broadcast" + bbStr(Rand(1, 3)) + ".ogg"));
								if (sc->CoffinEffect == 2) {
									sc->CoffinEffect = 3;
									sc->PlayerState = 0;
								}
							} else if (!ChannelPlaying(sc->soundCHN)) {
								sc->soundCHN = PlaySound_Strict(LoadTempSound("SFX\\SCP\\079\\Broadcast" + bbStr(Rand(1, 3)) + ".ogg"));
								if (sc->CoffinEffect == 2) {
									sc->CoffinEffect = 3;
									sc->PlayerState = 0;
								}
							}
							EntityTexture(sc->ScrOverlay, OldAiPics(0));
						}
					}

				} // if screen=true

				if (!sc->InSight) sc->soundCHN = LoopSound2(CameraSFX, sc->soundCHN, Camera, sc->CameraObj, 4.0f);
			} else {
				// If SelectedMonitor=sc Then SelectedMonitor=Null
			}

			if (sc != nullptr) {
				if (sc->room != nullptr) {
					CatchErrors("UpdateSecurityCameras (" + sc->room->RoomTemplate->Name + ")");
				} else {
					CatchErrors("UpdateSecurityCameras (screen has no room)");
				}
			} else {
				CatchErrors("UpdateSecurityCameras (screen doesn't exist anymore)");
			}
		}
	}

	Cls();
}

void UpdateMonitorSaving() {
	bbRef<SecurityCams> sc;
	int close = 0;

	if (SelectedDifficulty->saveType != SAVEONSCREENS) return;

	for (sc = bbFirst<SecurityCams>(); sc != nullptr; sc = bbAfter(sc)) {
		if (sc->AllowSaving & sc->Screen) {
			close = 0;
			if (sc->room->dist < 6.0f || PlayerRoom == sc->room) {
				close = 1;
			}

			if (close & int(GrabbedEntity == 0) & int(ClosestButton == 0)) {
				if (EntityInView(sc->ScrObj, Camera) & int(EntityDistance(sc->ScrObj, Camera) < 1.0f)) {
					if (EntityVisible(sc->ScrObj, Camera)) {
						DrawHandIcon = 1;
						if (MouseHit1) SelectedMonitor = sc;
					} else {
						if (SelectedMonitor == sc) SelectedMonitor = nullptr;
					}
				} else {
					if (SelectedMonitor == sc) SelectedMonitor = nullptr;
				}

				if (SelectedMonitor == sc) {
					if (sc->InSight) {
						int pvt = CreatePivot();
						PositionEntity(pvt, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
						PointEntity(pvt, sc->ScrObj);
						RotateEntity(Collider, EntityPitch(Collider), CurveAngle(EntityYaw(pvt), EntityYaw(Collider), Min(Max(15000.0f / -Sanity, 20.0f), 200.0f)), 0.0f);
						TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
						user_camera_pitch = CurveAngle(EntityPitch(pvt), user_camera_pitch + 90.0f, Min(Max(15000.0f / -Sanity, 20.0f), 200.0f));
						user_camera_pitch -= 90.0f;
						FreeEntity(pvt);
					}
				}
			} else {
				if (SelectedMonitor == sc) SelectedMonitor = nullptr;
			}
		}
	}
}

int ValidRoom2slCamRoom(bbRef<Rooms> r) {
	if (r == nullptr) {
		return 0;
	}

	std::string RN = r->RoomTemplate->Name;

	if (RN == "room2closets") return 1;
	if (RN == "room1archive") return 1;
	if (RN == "room3z3") return 1;
	if (RN == "room1lifts") return 1;
	if (RN == "checkpoint1") return 1;
	if (RN == "room2nuke") return 1;
	if (RN == "008") return 1;
	if (RN == "room1162") return 1;
	if (RN == "room966") return 1;
	if (RN == "room2ccont") return 1;

	return 0;
}

void FindAndDeleteFakeMonitor(bbRef<Rooms> r, float x, float y, float z, int Amount) {
	int i = 0;

	for (i = 0; i <= Amount; i++) {
		if (r->Objects[i] != 0) {
			if (bbEq(EntityX(r->Objects[i], 1), x)) {
				if (bbEq(EntityY(r->Objects[i], 1), y)) {
					if (bbEq(EntityZ(r->Objects[i], 1), z)) {
						FreeEntity(r->Objects[i]);
						r->Objects[i] = 0;
						DebugLog("Deleted Fake Monitor: " + bbStr(i));
						break;
					}
				}
			}
		}
	}
}
