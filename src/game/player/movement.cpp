#include "game.h"

// --------------------------------------- player controls -------------------------------------------

void MovePlayer() {
	int tempchn = 0, pvt = 0;
	bbRef<Decals> de;
	CatchErrors("Uncaught (MovePlayer)");
	float Sprint = 1.0f, Speed = 0.018f;
	int i = 0;
	float angle = 0.0f;

	if (SuperMan) {
		Speed *= 3.0f;

		SuperManTimer += FPSfactor;

		CameraShake = Sin(SuperManTimer / 5.0f) * (SuperManTimer / 1500.0f);

		if (SuperManTimer > 3500.0f) {
			DeathMSG = "A Class D jumpsuit found in [DATA REDACTED]. Upon further examination, the jumpsuit was found to be filled with 12.5 kilograms of blue ash-like substance. ";
			DeathMSG += "Chemical analysis of the substance remains non-conclusive. Most likely related to SCP-914.";
			Kill();
			ShowEntity(Fog);
		} else {
			BlurTimer = 500.0f;
			HideEntity(Fog);
		}
	}

	if (DeathTimer > 0.0f) {
		DeathTimer -= FPSfactor;
		if (DeathTimer < 1.0f) DeathTimer = -1.0f;
	} else if (DeathTimer < 0.0f) {
		Kill();
	}

	if (CurrSpeed > 0.0f) {
		Stamina = Min(Stamina + 0.15f * FPSfactor / 1.25f, 100.0f);
	} else {
		Stamina = Min(Stamina + 0.15f * FPSfactor * 1.25f, 100.0f);
	}

	if (StaminaEffectTimer > 0.0f) {
		StaminaEffectTimer -= FPSfactor / 70.0f;
	} else {
		if (bbNe(StaminaEffect, 1.0f)) StaminaEffect = 1.0f;
	}

	float temp = 0.0f;

	if (PlayerRoom->RoomTemplate->Name != "pocketdimension") {
		if (KeyDown(KEY_SPRINT)) {
			if (Stamina < 5.0f) {
				temp = 0.0f;
				if (WearingGasMask > 0 || Wearing1499 > 0) temp = 1.0f;
				if (ChannelPlaying(BreathCHN) == 0) BreathCHN = PlaySound_Strict(BreathSFX(bbInt(temp), 0));
			} else if (Stamina < 50.0f) {
				if (BreathCHN == 0) {
					temp = 0.0f;
					if (WearingGasMask > 0 || Wearing1499 > 0) temp = 1.0f;
					BreathCHN = PlaySound_Strict(BreathSFX(bbInt(temp), Rand(1, 3)));
					ChannelVolume(BreathCHN, Min((70.0f - Stamina) / 70.0f, 1.0f) * SFXVolume);
				} else {
					if (ChannelPlaying(BreathCHN) == 0) {
						temp = 0.0f;
						if (WearingGasMask > 0 || Wearing1499 > 0) temp = 1.0f;
						BreathCHN = PlaySound_Strict(BreathSFX(bbInt(temp), Rand(1, 3)));
						ChannelVolume(BreathCHN, Min((70.0f - Stamina) / 70.0f, 1.0f) * SFXVolume);
					}
				}
			}
		}
	}

	for (i = 0; i <= MaxItemAmount - 1; i++) {
		if (Inventory(i) != nullptr) {
			if (Inventory(i)->itemtemplate->tempname == "finevest") Stamina = Min(Stamina, 60.0f);
		}
	}

	if (Wearing714) {
		Stamina = Min(Stamina, 10.0f);
		Sanity = Max(-850.0f, Sanity);
	}

	if (IsZombie) Crouch = 0;

	if (bbAbs(CrouchState - float(Crouch)) < 0.001f) {
		CrouchState = float(Crouch);
	} else {
		CrouchState = CurveValue(float(Crouch), CrouchState, 10.0f);
	}

	if (!NoClip) {
		if ((KeyDown(KEY_DOWN) | KeyDown(KEY_UP) | (KeyDown(KEY_RIGHT) | KeyDown(KEY_LEFT))) & Playable || ForceMove > 0.0f) {
			if (int(Crouch == 0) & KeyDown(KEY_SPRINT) & int(Stamina > 0.0f) & int(!IsZombie)) {
				Sprint = 2.5f;
				Stamina -= FPSfactor * 0.4f * StaminaEffect;
				if (Stamina <= 0.0f) Stamina = -20.0f;
			}

			if (PlayerRoom->RoomTemplate->Name == "pocketdimension") {
				if ((EntityY(Collider) < 2000.0f * RoomScale) | (EntityY(Collider) > 2608.0f * RoomScale)) {
					Stamina = 0.0f;
					Speed = 0.015f;
					Sprint = 1.0f;
				}
			}

			if (ForceMove > 0.0f) Speed *= ForceMove;

			if (SelectedItem != nullptr) {
				if (SelectedItem->itemtemplate->tempname == "firstaid" || SelectedItem->itemtemplate->tempname == "finefirstaid" || SelectedItem->itemtemplate->tempname == "firstaid2") {
					Sprint = 0.0f;
				}
			}

			temp = std::fmod(Shake, 360.0f);
			if (!UnableToMove) Shake = std::fmod(Shake + FPSfactor * Min(Sprint, 1.5f) * 7.0f, 720.0f);
			if (temp < 180.0f && std::fmod(Shake, 360.0f) >= 180.0f && KillTimer >= 0.0f) {
				if (CurrStepSFX == 0) {
					temp = float(GetStepSound(Collider));

					if (bbEq(Sprint, 1.0f)) {
						PlayerSoundVolume = Max(4.0f, PlayerSoundVolume);
						tempchn = PlaySound_Strict(StepSFX(bbInt(temp), 0, Rand(0, 7)));
						ChannelVolume(tempchn, (1.0f - float(Crouch) * 0.6f) * SFXVolume);
					} else {
						PlayerSoundVolume = Max(2.5f - float(Crouch) * 0.6f, PlayerSoundVolume);
						tempchn = PlaySound_Strict(StepSFX(bbInt(temp), 1, Rand(0, 7)));
						ChannelVolume(tempchn, (1.0f - float(Crouch) * 0.6f) * SFXVolume);
					}
				} else if (CurrStepSFX == 1) {
					tempchn = PlaySound_Strict(Step2SFX(Rand(0, 2)));
					ChannelVolume(tempchn, (1.0f - float(Crouch) * 0.4f) * SFXVolume);
				} else if (CurrStepSFX == 2) {
					tempchn = PlaySound_Strict(Step2SFX(Rand(3, 5)));
					ChannelVolume(tempchn, (1.0f - float(Crouch) * 0.4f) * SFXVolume);
				} else if (CurrStepSFX == 3) {
					if (bbEq(Sprint, 1.0f)) {
						PlayerSoundVolume = Max(4.0f, PlayerSoundVolume);
						tempchn = PlaySound_Strict(StepSFX(0, 0, Rand(0, 7)));
						ChannelVolume(tempchn, (1.0f - float(Crouch) * 0.6f) * SFXVolume);
					} else {
						PlayerSoundVolume = Max(2.5f - float(Crouch) * 0.6f, PlayerSoundVolume);
						tempchn = PlaySound_Strict(StepSFX(0, 1, Rand(0, 7)));
						ChannelVolume(tempchn, (1.0f - float(Crouch) * 0.6f) * SFXVolume);
					}
				}
			}
		}
	} else { // noclip on
		if (KeyDown(KEY_SPRINT)) {
			Sprint = 2.5f;
		} else if (KeyDown(KEY_CROUCH)) {
			Sprint = 0.5f;
		}
	}

	if (KeyHit(KEY_CROUCH) & Playable) Crouch = !Crouch;

	float temp2 = Speed * Sprint / (1.0f + CrouchState);

	if (NoClip) {
		Shake = 0.0f;
		CurrSpeed = 0.0f;
		CrouchState = 0.0f;
		Crouch = 0;

		RotateEntity(Collider, WrapAngle(EntityPitch(Camera)), WrapAngle(EntityYaw(Camera)), 0.0f);

		temp2 *= NoClipSpeed;

		if (KeyDown(KEY_DOWN)) MoveEntity(Collider, 0.0f, 0.0f, -temp2 * FPSfactor);
		if (KeyDown(KEY_UP)) MoveEntity(Collider, 0.0f, 0.0f, temp2 * FPSfactor);

		if (KeyDown(KEY_LEFT)) MoveEntity(Collider, -temp2 * FPSfactor, 0.0f, 0.0f);
		if (KeyDown(KEY_RIGHT)) MoveEntity(Collider, temp2 * FPSfactor, 0.0f, 0.0f);

		ResetEntity(Collider);
	} else {
		temp2 /= Max((Injuries + 3.0f) / 3.0f, 1.0f);
		if (Injuries > 0.5f) {
			temp2 *= Min(Sin(Shake / 2.0f) + 1.2f, 1.0f);
		}

		temp = 0.0f;
		if (!IsZombie) {
			if (KeyDown(KEY_DOWN) & Playable) {
				temp = 1.0f;
				angle = 180.0f;
				if (KeyDown(KEY_LEFT)) angle = 135.0f;
				if (KeyDown(KEY_RIGHT)) angle = -135.0f;
			} else if (KeyDown(KEY_UP) & Playable) { // Or ForceMove>0
				temp = 1.0f;
				angle = 0.0f;
				if (KeyDown(KEY_LEFT)) angle = 45.0f;
				if (KeyDown(KEY_RIGHT)) angle = -45.0f;
			} else if (ForceMove > 0.0f) {
				temp = 1.0f;
				angle = ForceAngle;
			} else if (Playable) {
				if (KeyDown(KEY_LEFT)) {
					angle = 90.0f;
					temp = 1.0f;
				}
				if (KeyDown(KEY_RIGHT)) {
					angle = -90.0f;
					temp = 1.0f;
				}
			}
		} else {
			temp = 1.0f;
			angle = ForceAngle;
		}

		angle = WrapAngle(EntityYaw(Collider, 1) + angle + 90.0f);

		if (bbInt(temp)) {
			CurrSpeed = CurveValue(temp2, CurrSpeed, 20.0f);
		} else {
			CurrSpeed = Max(CurveValue(0.0f, CurrSpeed - 0.1f, 1.0f), 0.0f);
		}

		if (!UnableToMove) TranslateEntity(Collider, Cos(angle) * CurrSpeed * FPSfactor, 0.0f, Sin(angle) * CurrSpeed * FPSfactor, 1);

		int CollidedFloor = 0;
		for (i = 1; i <= CountCollisions(Collider); i++) {
			if (CollisionY(Collider, i) < EntityY(Collider) - 0.25f) CollidedFloor = 1;
		}

		if (CollidedFloor == 1) {
			if (DropSpeed < -0.07f) {
				if (CurrStepSFX == 0) {
					PlaySound_Strict(StepSFX(GetStepSound(Collider), 0, Rand(0, 7)));
				} else if (CurrStepSFX == 1) {
					PlaySound_Strict(Step2SFX(Rand(0, 2)));
				} else if (CurrStepSFX == 2) {
					PlaySound_Strict(Step2SFX(Rand(3, 5)));
				} else if (CurrStepSFX == 3) {
					PlaySound_Strict(StepSFX(0, 0, Rand(0, 7)));
				}
				PlayerSoundVolume = Max(3.0f, PlayerSoundVolume);
			}
			DropSpeed = 0.0f;
		} else {
			// DropSpeed# = Min(Max(DropSpeed - 0.006 * FPSfactor, -2.0), 0.0)
			if (bbNe(PlayerFallingPickDistance, 0.0f)) {
				int pick = LinePick(EntityX(Collider), EntityY(Collider), EntityZ(Collider), 0.0f, -PlayerFallingPickDistance, 0.0f);
				if (pick) {
					DropSpeed = Min(Max(DropSpeed - 0.006f * FPSfactor, -2.0f), 0.0f);
				} else {
					DropSpeed = 0.0f;
				}
			} else {
				DropSpeed = Min(Max(DropSpeed - 0.006f * FPSfactor, -2.0f), 0.0f);
			}
		}
		PlayerFallingPickDistance = 10.0f;

		if (int(!UnableToMove) & ShouldEntitiesFall) TranslateEntity(Collider, 0.0f, DropSpeed * FPSfactor, 0.0f);
	}

	ForceMove = 0.0f;

	if (Injuries > 1.0f) {
		temp2 = Bloodloss;
		BlurTimer = Max(Max(Sin(float(MilliSecs2()) / 100.0f) * Bloodloss * 30.0f, Bloodloss * 2.0f * (2.0f - CrouchState)), BlurTimer);
		if (!(I_427->Using & int(I_427->Timer < 25200.0f))) {
			Bloodloss = Min(Bloodloss + Min(Injuries, 3.5f) / 300.0f * FPSfactor, 100.0f);
		}

		if (temp2 <= 60.0f && Bloodloss > 60.0f) {
			Msg = "You are feeling faint from the amount of blood you have lost.";
			MsgTimer = 280.0f;
		}
	}

	UpdateInfect();

	if (Bloodloss > 0.0f) {
		if (Rnd(200.0f) < Min(Injuries, 4.0f)) {
			pvt = CreatePivot();
			float tmp = Rnd(-0.05f, 0.05f);
			PositionEntity(pvt, EntityX(Collider) + tmp, EntityY(Collider) - 0.05f, EntityZ(Collider) + Rnd(-0.05f, 0.05f));
			TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
			EntityPick(pvt, 0.3f);
			int tmp2 = Rand(360);
			de = CreateDecal(Rand(15, 16), PickedX(), PickedY() + 0.005f, PickedZ(), 90.0f, float(tmp2), 0.0f);
			de->Size = Rnd(0.03f, 0.08f) * Min(Injuries, 3.0f);
			EntityAlpha(de->obj, 1.0f);
			ScaleSprite(de->obj, de->Size, de->Size);
			tempchn = PlaySound_Strict(DripSFX(Rand(0, 2)));
			ChannelVolume(tempchn, Rnd(0.0f, 0.8f) * SFXVolume);
			ChannelPitch(tempchn, Rand(20000, 30000));

			FreeEntity(pvt);
		}

		CurrCameraZoom = Max(CurrCameraZoom, (Sin(float(MilliSecs2()) / 20.0f) + 1.0f) * Bloodloss * 0.2f);

		if (Bloodloss > 60.0f) Crouch = 1;
		if (Bloodloss >= 100.0f) {
			Kill();
			HeartBeatVolume = 0.0f;
		} else if (Bloodloss > 80.0f) {
			HeartBeatRate = Max(150.0f - (Bloodloss - 80.0f) * 5.0f, HeartBeatRate);
			HeartBeatVolume = Max(HeartBeatVolume, 0.75f + (Bloodloss - 80.0f) * 0.0125f);
		} else if (Bloodloss > 35.0f) {
			HeartBeatRate = Max(70.0f + Bloodloss, HeartBeatRate);
			HeartBeatVolume = Max(HeartBeatVolume, (Bloodloss - 35.0f) / 60.0f);
		}
	}

	if (HealTimer > 0.0f) {
		DebugLog(bbStr(HealTimer));
		HealTimer -= FPSfactor / 70.0f;
		Bloodloss = Min(Bloodloss + 2.0f / 400.0f * FPSfactor, 100.0f);
		Injuries = Max(Injuries - FPSfactor / 70.0f / 30.0f, 0.0f);
	}

	if (Playable) {
		if (KeyHit(KEY_BLINK)) BlinkTimer = 0.0f;
		if (KeyDown(KEY_BLINK) & int(BlinkTimer < -10.0f)) BlinkTimer = -10.0f;
	}

	if (HeartBeatVolume > 0.0f) {
		if (HeartBeatTimer <= 0.0f) {
			tempchn = PlaySound_Strict(HeartBeatSFX);
			ChannelVolume(tempchn, HeartBeatVolume * SFXVolume);

			HeartBeatTimer = 70.0f * (60.0f / Max(HeartBeatRate, 1.0f));
		} else {
			HeartBeatTimer -= FPSfactor;
		}

		HeartBeatVolume = Max(HeartBeatVolume - FPSfactor * 0.05f, 0.0f);
	}

	CatchErrors("MovePlayer");
}

void MouseLook() {
	int i = 0;

	CameraShake = Max(CameraShake - FPSfactor / 10.0f, 0.0f);

	// CameraZoomTemp = CurveValue(CurrCameraZoom,CameraZoomTemp, 5.0)
	CameraZoom(Camera, Min(1.0f + CurrCameraZoom / 400.0f, 1.1f));
	CurrCameraZoom = Max(CurrCameraZoom - FPSfactor, 0.0f);

	if (KillTimer >= 0.0f && FallTimer >= 0.0f) {
		HeadDropSpeed = 0.0f;

		// If 0 Then
		// fixing the black screen bug with some bubblegum code
		float Zero = 0.0f;
		float Nan1 = 0.0f / Zero;
		if (bbInt(EntityX(Collider)) == bbInt(Nan1)) {
			PositionEntity(Collider, EntityX(Camera, 1), EntityY(Camera, 1) - 0.5f, EntityZ(Camera, 1), 1);
			Msg = "EntityX(Collider) = NaN, RESETTING COORDINATES    -    New coordinates: " + bbStr(EntityX(Collider));
			MsgTimer = 300.0f;
		}
		// EndIf

		float up = Sin(Shake) / (20.0f + CrouchState * 20.0f) * 0.6f; // , side# = Cos(Shake / 2.0) / 35.0
		float roll = Max(Min(Sin(Shake / 2.0f) * 2.5f * Min(Injuries + 0.25f, 3.0f), 8.0f), -8.0f);

		// kaannetaan kameraa sivulle jos pelaaja on vammautunut
		// RotateEntity Collider, EntityPitch(Collider), EntityYaw(Collider), Max(Min(up*30*Injuries,50),-50)
		PositionEntity(Camera, EntityX(Collider), EntityY(Collider), EntityZ(Collider));
		RotateEntity(Camera, 0.0f, EntityYaw(Collider), roll * 0.5f);

		MoveEntity(Camera, side, up + 0.6f + CrouchState * -0.3f, 0.0f);

		// RotateEntity Collider, EntityPitch(Collider), EntityYaw(Collider), 0
		// moveentity player, side, up, 0
		// -- Update the smoothing que To smooth the movement of the mouse.
		mouse_x_speed_1 = CurveValue(float(MouseXSpeed()) * (MouseSens + 0.6f), mouse_x_speed_1, 6.0f / (MouseSens + 1.0f) * MouseSmooth);
		if (bbInt(mouse_x_speed_1) == bbInt(Nan1)) mouse_x_speed_1 = 0.0f;
		if (PrevFPSFactor > 0.0f) {
			if (bbAbs(FPSfactor / PrevFPSFactor - 1.0f) > 1.0f) {
				// lag spike detected - stop all camera movement
				mouse_x_speed_1 = 0.0f;
				mouse_y_speed_1 = 0.0f;
			}
		}
		if (InvertMouse) {
			mouse_y_speed_1 = CurveValue(float(-MouseYSpeed()) * (MouseSens + 0.6f), mouse_y_speed_1, 6.0f / (MouseSens + 1.0f) * MouseSmooth);
		} else {
			mouse_y_speed_1 = CurveValue(float(MouseYSpeed()) * (MouseSens + 0.6f), mouse_y_speed_1, 6.0f / (MouseSens + 1.0f) * MouseSmooth);
		}
		if (bbInt(mouse_y_speed_1) == bbInt(Nan1)) mouse_y_speed_1 = 0.0f;

		float the_yaw = mouse_x_speed_1 * mouselook_x_inc / (1.0f + float(WearingVest));
		float the_pitch = mouse_y_speed_1 * mouselook_y_inc / (1.0f + float(WearingVest));

		TurnEntity(Collider, 0.0f, -the_yaw, 0.0f); // Turn the user on the Y (yaw) axis.
		user_camera_pitch += the_pitch;
		// -- Limit the user;s camera To within 180 degrees of pitch rotation. ;EntityPitch(); returns useless values so we need To use a variable To keep track of the camera pitch.
		if (user_camera_pitch > 70.0f) user_camera_pitch = 70.0f;
		if (user_camera_pitch < -70.0f) user_camera_pitch = -70.0f;

		float tmp = Rnd(-CameraShake, CameraShake);
		RotateEntity(Camera, WrapAngle(user_camera_pitch + Rnd(-CameraShake, CameraShake)), WrapAngle(EntityYaw(Collider) + tmp), roll); // Pitch the user;s camera up And down.

		if (PlayerRoom->RoomTemplate->Name == "pocketdimension") {
			if ((EntityY(Collider) < 2000.0f * RoomScale) | (EntityY(Collider) > 2608.0f * RoomScale)) {
				RotateEntity(Camera, WrapAngle(EntityPitch(Camera)), WrapAngle(EntityYaw(Camera)), roll + WrapAngle(Sin(float(MilliSecs2()) / 150.0f) * 30.0f)); // Pitch the user;s camera up And down.
			}
		}

	} else {
		HideEntity(Collider);
		PositionEntity(Camera, EntityX(Head), EntityY(Head), EntityZ(Head));

		int CollidedFloor = 0;
		for (i = 1; i <= CountCollisions(Head); i++) {
			if (CollisionY(Head, i) < EntityY(Head) - 0.01f) CollidedFloor = 1;
		}

		if (CollidedFloor == 1) {
			HeadDropSpeed = 0.0f;
		} else {
			if (KillAnim == 0) {
				MoveEntity(Head, 0.0f, 0.0f, HeadDropSpeed);
				RotateEntity(Head, CurveAngle(-90.0f, EntityPitch(Head), 20.0f), EntityYaw(Head), EntityRoll(Head));
				RotateEntity(Camera, CurveAngle(EntityPitch(Head) - 40.0f, EntityPitch(Camera), 40.0f), EntityYaw(Camera), EntityRoll(Camera));
			} else {
				MoveEntity(Head, 0.0f, 0.0f, -HeadDropSpeed);
				RotateEntity(Head, CurveAngle(90.0f, EntityPitch(Head), 20.0f), EntityYaw(Head), EntityRoll(Head));
				RotateEntity(Camera, CurveAngle(EntityPitch(Head) + 40.0f, EntityPitch(Camera), 40.0f), EntityYaw(Camera), EntityRoll(Camera));
			}

			HeadDropSpeed -= 0.002f * FPSfactor;
		}

		if (InvertMouse) {
			int tmp2 = MouseXSpeed();
			TurnEntity(Camera, float(-MouseYSpeed()) * 0.05f * FPSfactor, float(-tmp2) * 0.15f * FPSfactor, 0.0f);
		} else {
			int tmp3 = MouseXSpeed();
			TurnEntity(Camera, float(MouseYSpeed()) * 0.05f * FPSfactor, float(-tmp3) * 0.15f * FPSfactor, 0.0f);
		}
	}

	// polyhiukkasia
	if (ParticleAmount == 2) {
		if (Rand(35) == 1) {
			int pvt = CreatePivot();
			PositionEntity(pvt, EntityX(Camera, 1), EntityY(Camera, 1), EntityZ(Camera, 1));
			RotateEntity(pvt, 0.0f, Rnd(360.0f), 0.0f);
			if (Rand(2) == 1) {
				float tmp4 = Rnd(-0.5f, 0.5f);
				MoveEntity(pvt, 0.0f, tmp4, Rnd(0.5f, 1.0f));
			} else {
				float tmp5 = Rnd(-0.5f, 0.5f);
				MoveEntity(pvt, 0.0f, tmp5, Rnd(0.5f, 1.0f));
			}

			bbRef<Particles> p = CreateParticle(EntityX(pvt), EntityY(pvt), EntityZ(pvt), 2, 0.002f, 0.0f, 300);
			p->speed = 0.001f;
			float tmp6 = Rnd(360.0f);
			RotateEntity(p->pvt, Rnd(-20.0f, 20.0f), tmp6, 0.0f);

			p->SizeChange = -1e-05f;

			FreeEntity(pvt);
		}
	}

	// -- Limit the mouse;s movement. Using this method produces smoother mouselook movement than centering the mouse Each loop.
	if ((MouseX() > mouse_right_limit) | (MouseX() < mouse_left_limit) | int(MouseY() > mouse_bottom_limit) | int(MouseY() < mouse_top_limit)) {
		MoveMouse(viewport_center_x, viewport_center_y);
	}

	if (WearingGasMask || WearingHazmat || Wearing1499) {
		if (Wearing714 == 0) {
			if (WearingGasMask == 2 || Wearing1499 == 2 || WearingHazmat == 2) {
				Stamina = Min(100.0f, Stamina + (100.0f - Stamina) * 0.01f * FPSfactor);
			}
		}
		if (WearingHazmat == 1) {
			Stamina = Min(60.0f, Stamina);
		}

		ShowEntity(GasMaskOverlay);
	} else {
		HideEntity(GasMaskOverlay);
	}

	if (!(WearingNightVision == 0)) {
		ShowEntity(NVOverlay);
		if (WearingNightVision == 2) {
			EntityColor(NVOverlay, 0.0f, 100.0f, 255.0f);
			AmbientLightRooms(15);
		} else if (WearingNightVision == 3) {
			EntityColor(NVOverlay, 255.0f, 0.0f, 0.0f);
			AmbientLightRooms(15);
		} else {
			EntityColor(NVOverlay, 0.0f, 255.0f, 0.0f);
			AmbientLightRooms(15);
		}
		EntityTexture(Fog, FogNVTexture);
	} else {
		AmbientLightRooms(0);
		HideEntity(NVOverlay);
		EntityTexture(Fog, FogTexture);
	}

	for (i = 0; i <= 5; i++) {
		if (SCP1025state[i] > 0.0f) {
			switch (i) {
				case 0: { // common cold
					if (FPSfactor > 0.0f) {
						if (Rand(1000) == 1) {
							if (CoughCHN == 0) {
								CoughCHN = PlaySound_Strict(CoughSFX(Rand(0, 2)));
							} else {
								if (!ChannelPlaying(CoughCHN)) CoughCHN = PlaySound_Strict(CoughSFX(Rand(0, 2)));
							}
						}
					}
					Stamina -= FPSfactor * 0.3f;
					break;
				}
				case 1: { // chicken pox
					if (Rand(9000) == 1 && MsgTimer <= 0.0f) { // no message on screen (Msg itself is never cleared)
						Msg = "Your skin is feeling itchy.";
						MsgTimer = 280.0f;
					}
					break;
				}
				case 2: { // cancer of the lungs
					if (FPSfactor > 0.0f) {
						if (Rand(800) == 1) {
							if (CoughCHN == 0) {
								CoughCHN = PlaySound_Strict(CoughSFX(Rand(0, 2)));
							} else {
								if (!ChannelPlaying(CoughCHN)) CoughCHN = PlaySound_Strict(CoughSFX(Rand(0, 2)));
							}
						}
					}
					Stamina -= FPSfactor * 0.1f;
					break;
				}
				case 3: { // appendicitis
					// 0.035/sec = 2.1/min
					float prevState = SCP1025state[i]; // each warning shows once, on the frame its threshold is crossed
					if (!(I_427->Using & int(I_427->Timer < 25200.0f))) {
						SCP1025state[i] += FPSfactor * 0.0005f;
					}
					if (SCP1025state[i] > 20.0f) {
						if (prevState <= 20.0f) {
							Msg = "The pain in your stomach is becoming unbearable.";
							MsgTimer = 280.0f;
						}
						Stamina -= FPSfactor * 0.3f;
					} else if (SCP1025state[i] > 10.0f) {
						if (prevState <= 10.0f) {
							Msg = "Your stomach is aching.";
							MsgTimer = 280.0f;
						}
					}
					break;
				}
				case 4: { // asthma
					if (Stamina < 35.0f) {
						if (Rand(bbInt(140.0f + Stamina * 8.0f)) == 1) {
							if (CoughCHN == 0) {
								CoughCHN = PlaySound_Strict(CoughSFX(Rand(0, 2)));
							} else {
								if (!ChannelPlaying(CoughCHN)) CoughCHN = PlaySound_Strict(CoughSFX(Rand(0, 2)));
							}
						}
						CurrSpeed = CurveValue(0.0f, CurrSpeed, 10.0f + Max(Stamina, 0.0f) * 15.0f); // exhausted (negative stamina): the strongest slowdown
					}
					break;
				}
				case 5: { // cardiac arrest
					if (!(I_427->Using & int(I_427->Timer < 25200.0f))) {
						SCP1025state[i] += FPSfactor * 0.35f;
					}
					// 35/sec
					if (SCP1025state[i] > 110.0f) {
						HeartBeatRate = 0.0f;
						BlurTimer = Max(BlurTimer, 500.0f);
						if (SCP1025state[i] > 140.0f) {
							DeathMSG = Chr(34) + "He died of a cardiac arrest after reading SCP-1025, that's for sure. Is there such a thing as psychosomatic cardiac arrest, or does SCP-1025 have some ";
							DeathMSG = DeathMSG + "anomalous properties we are not yet aware of?" + Chr(34);
							Kill();
						}
					} else {
						HeartBeatRate = Max(HeartBeatRate, 70.0f + SCP1025state[i]);
						HeartBeatVolume = 1.0f;
					}
					break;
				}
			}
		}
	}
}
