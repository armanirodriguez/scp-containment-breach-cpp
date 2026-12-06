#include "game.h"

// Update any ailments inflicted by SCP-294 drinks.
void Update294() {
	int pvt = 0;
	bbRef<Decals> de;
	CatchErrors("Uncaught (Update294)");

	if (CameraShakeTimer > 0.0f) {
		CameraShakeTimer -= FPSfactor / 70.0f;
		CameraShake = 2.0f;
	}

	if (VomitTimer > 0.0f) {
		DebugLog(bbStr(VomitTimer));
		VomitTimer -= FPSfactor / 70.0f;

		if (MilliSecs2() % 1600 < Rand(200, 400)) {
			if (bbEq(BlurTimer, 0.0f)) BlurTimer = Rnd(10.0f, 20.0f) * 70.0f;
			CameraShake = Rnd(0.0f, 2.0f);
		}

		//		If (MilliSecs2() Mod 1000) < Rand(1200) Then

		if ((Rand(50) == 50) & (MilliSecs2() % 4000 < 200)) PlaySound_Strict(CoughSFX(Rand(0, 2)));

		// Regurgitate when timer is below 10 seconds. (ew)
		if ((VomitTimer < 10.0f) & (Rnd(0.0f, 500.0f * VomitTimer) < 2.0f)) {
			if (!ChannelPlaying(VomitCHN) && !Regurgitate) {
				VomitCHN = PlaySound_Strict(LoadTempSound("SFX\\SCP\\294\\Retch" + bbStr(Rand(1, 2)) + ".ogg"));
				Regurgitate = MilliSecs2() + 50;
			}
		}

		if (Regurgitate > MilliSecs2() && Regurgitate != 0) {
			mouse_y_speed_1 += 1.0f;
		} else {
			Regurgitate = 0;
		}

	} else if (VomitTimer < 0.0f) { // vomit
		VomitTimer -= FPSfactor / 70.0f;

		if (VomitTimer > -5.0f) {
			if (MilliSecs2() % 400 < 50) CameraShake = 4.0f;
			mouse_x_speed_1 = 0.0f;
			Playable = 0;
		} else {
			Playable = 1;
		}

		if (!Vomit) {
			BlurTimer = 2800.0f;
			VomitSFX = LoadSound_Strict("SFX\\SCP\\294\\Vomit.ogg");
			VomitCHN = PlaySound_Strict(VomitSFX);
			PrevInjuries = Injuries;
			PrevBloodloss = Bloodloss;
			Injuries = 1.5f;
			Bloodloss = 70.0f;
			EyeIrritation = 630.0f;

			pvt = CreatePivot();
			PositionEntity(pvt, EntityX(Camera), EntityY(Collider) - 0.05f, EntityZ(Camera));
			TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
			EntityPick(pvt, 0.3f);
			de = CreateDecal(5, PickedX(), PickedY() + 0.005f, PickedZ(), 90.0f, 180.0f, 0.0f);
			de->Size = 0.001f;
			de->SizeChange = 0.001f;
			de->MaxSize = 0.6f;
			EntityAlpha(de->obj, 1.0f);
			EntityColor(de->obj, 0.0f, Rnd(200.0f, 255.0f), 0.0f);
			ScaleSprite(de->obj, de->Size, de->Size);
			FreeEntity(pvt);
			Vomit = 1;
		}

		UpdateDecals();

		mouse_y_speed_1 += Max(1.0f + VomitTimer / 10.0f, 0.0f);

		if (VomitTimer < -15.0f) {
			FreeSound_Strict(VomitSFX);
			VomitTimer = 0.0f;
			if (KillTimer >= 0.0f) {
				PlaySound_Strict(BreathSFX(0, 0));
			}
			Injuries = PrevInjuries;
			Bloodloss = PrevBloodloss;
			Vomit = 0;
		}
	}

	CatchErrors("Update294");
}
