#include "game.h"

void Use427() {
	int i = 0, pvt = 0;
	bbRef<Decal> de;
	int tempchn = 0;
	float prevI427Timer = I_427->Timer;

	if (I_427->Timer < 25200.0f) {
		if (I_427->Using == 1) {
			I_427->Timer += FPSfactor;
			if (Injuries > 0.0f) {
				Injuries = Max(Injuries - 0.0005f * FPSfactor, 0.0f);
			}
			if (Bloodloss > 0.0f && Injuries <= 1.0f) {
				Bloodloss = Max(Bloodloss - 0.001f * FPSfactor, 0.0f);
			}
			if (Infect > 0.0f) {
				Infect = Max(Infect - 0.001f * FPSfactor, 0.0f);
			}
			for (i = 0; i <= 5; i++) {
				if (SCP1025state[i] > 0.0f) {
					SCP1025state[i] = Max(SCP1025state[i] - 0.001f * FPSfactor, 0.0f);
				}
			}
			if (I_427->Sound[0] == 0) {
				I_427->Sound[0] = LoadSound_Strict("SFX\\SCP\\427\\Effect.ogg");
			}
			if (!ChannelPlaying(I_427->SoundCHN[0])) {
				I_427->SoundCHN[0] = PlaySound_Strict(I_427->Sound[0]);
			}
			if (I_427->Timer >= 12600.0f) {
				if (I_427->Sound[1] == 0) {
					I_427->Sound[1] = LoadSound_Strict("SFX\\SCP\\427\\Transform.ogg");
				}
				if (!ChannelPlaying(I_427->SoundCHN[1])) {
					I_427->SoundCHN[1] = PlaySound_Strict(I_427->Sound[1]);
				}
			}
			if (prevI427Timer < 4200.0f && I_427->Timer >= 4200.0f) {
				Msg = "You feel refreshed and energetic.";
				MsgTimer = 350.0f;
			} else if (prevI427Timer < 12600.0f && I_427->Timer >= 12600.0f) {
				Msg = "You feel gentle muscle spasms all over your body.";
				MsgTimer = 350.0f;
			} else if (prevI427Timer < 25200.0f && I_427->Timer >= 25200.0f) { // the timer passes 25200 here
				Msg = "Your muscles are swelling. You feel more powerful than ever.";
				MsgTimer = 350.0f;
			}
		} else {
			for (i = 0; i <= 1; i++) {
				if (I_427->SoundCHN[i] != 0) {
					if (ChannelPlaying(I_427->SoundCHN[i])) {
						StopChannel(I_427->SoundCHN[i]);
					}
				}
			}
		}
	} else {
		I_427->Timer += FPSfactor;
		if (prevI427Timer < 27300.0f && I_427->Timer >= 27300.0f) {
			Msg = "You can't feel your legs. But you don't need legs anymore.";
			MsgTimer = 350.0f;
		}
		if (I_427->Sound[0] == 0) {
			I_427->Sound[0] = LoadSound_Strict("SFX\\SCP\\427\\Effect.ogg");
		}
		if (I_427->Sound[1] == 0) {
			I_427->Sound[1] = LoadSound_Strict("SFX\\SCP\\427\\Transform.ogg");
		}
		for (i = 0; i <= 1; i++) {
			if (!ChannelPlaying(I_427->SoundCHN[i])) {
				I_427->SoundCHN[i] = PlaySound_Strict(I_427->Sound[i]);
			}
		}
		if (Rnd(200.0f) < 2.0f) {
			pvt = CreatePivot();
			float tmp = Rnd(-0.05f, 0.05f);
			PositionEntity(pvt, EntityX(Collider) + tmp, EntityY(Collider) - 0.05f, EntityZ(Collider) + Rnd(-0.05f, 0.05f));
			TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
			EntityPick(pvt, 0.3f);
			de = CreateDecal(20, PickedX(), PickedY() + 0.005f, PickedZ(), 90.0f, float(Rand(360)), 0.0f);
			de->Size = Rnd(0.03f, 0.08f) * 2.0f;
			EntityAlpha(de->obj, 1.0f);
			ScaleSprite(de->obj, de->Size, de->Size);
			tempchn = PlaySound_Strict(DripSFX(Rand(0, 2)));
			ChannelVolume(tempchn, Rnd(0.0f, 0.8f) * SFXVolume);
			ChannelPitch(tempchn, Rand(20000, 30000));
			FreeEntity(pvt);
			BlurTimer = 800.0f;
		}
		if (I_427->Timer >= 29400.0f) {
			Kill();
			DeathMSG = Chr(34) + "Requesting support from MTF Nu-7. We need more firepower to take this thing down." + Chr(34);
		} else if (I_427->Timer >= 27300.0f) {
			Crouch = 1;
		}
	}
}

void UpdateInfect() {
	bbRef<Event> e;
	int tex = 0;
	bbRef<Decal> de;
	bbRef<Particle> p;
	float temp = 0.0f;
	int i = 0;
	bbRef<Room> r;

	int teleportForInfect = 1;

	if (PlayerRoom->roomTemplate->Name == "room860") {
		for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
			if (e->EventName == "room860") {
				if (bbEq(e->EventState, 1.0f)) {
					teleportForInfect = 0;
				}
				break;
			}
		}
	} else if (PlayerRoom->roomTemplate->Name == "dimension1499" || PlayerRoom->roomTemplate->Name == "pocketdimension" || PlayerRoom->roomTemplate->Name == "gatea") {
		teleportForInfect = 0;
	} else if ((PlayerRoom->roomTemplate->Name == "exit1") & (EntityY(Collider) > 1040.0f * RoomScale)) {
		teleportForInfect = 0;
	}

	if (Infect > 0.0f) {
		ShowEntity(InfectOverlay);

		if (Infect < 93.0f) {
			temp = Infect;
			if (!(I_427->Using & int(I_427->Timer < 25200.0f))) {
				Infect = Min(Infect + FPSfactor * 0.002f, 100.0f);
			}

			BlurTimer = Max(Infect * 3.0f * (2.0f - CrouchState), BlurTimer);

			HeartBeatRate = Max(HeartBeatRate, 100.0f);
			HeartBeatVolume = Max(HeartBeatVolume, Infect / 120.0f);

			EntityAlpha(InfectOverlay, Min(bbPow(Infect * 0.2f, 2.0f) / 1000.0f, 0.5f) * (Sin(float(MilliSecs2()) / 8.0f) + 2.0f));

			for (i = 0; i <= 6; i++) {
				if (Infect > double(i * 15 + 10) && temp <= double(i * 15 + 10)) {
					PlaySound_Strict(LoadTempSound("SFX\\SCP\\008\\Voices" + bbStr(i) + ".ogg"));
				}
			}

			if (Infect > 20.0f && temp <= 20.0f) {
				Msg = "You feel kinda feverish.";
				MsgTimer = 420.0f;
			} else if (Infect > 40.0f && temp <= 40.0f) {
				Msg = "You feel nauseated.";
				MsgTimer = 420.0f;
			} else if (Infect > 60.0f && temp <= 60.0f) {
				Msg = "The nausea's getting worse.";
				MsgTimer = 420.0f;
			} else if (Infect > 80.0f && temp <= 80.0f) {
				Msg = "You feel very faint.";
				MsgTimer = 420.0f;
			} else if (Infect >= 91.5f) {
				BlinkTimer = Max(Min(-10.0f * (Infect - 91.5f), BlinkTimer), -10.0f);
				IsZombie = 1;
				UnableToMove = 1;
				if (Infect >= 92.7f && temp < 92.7f) {
					if (teleportForInfect) {
						for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
							if (r->roomTemplate->Name == "008") {
								PositionEntity(Collider, EntityX(r->Objects[7], 1), EntityY(r->Objects[7], 1), EntityZ(r->Objects[7], 1), 1);
								ResetEntity(Collider);
								r->NPC[0] = CreateNPC(NPCtypeD, EntityX(r->Objects[6], 1), EntityY(r->Objects[6], 1) + 0.2f, EntityZ(r->Objects[6], 1));
								r->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\008\\KillScientist1.ogg");
								r->NPC[0]->SoundChn = PlaySound_Strict(r->NPC[0]->Sound);
								tex = LoadTexture_Strict("GFX\\npcs\\scientist2.jpg");
								EntityTexture(r->NPC[0]->obj, tex);
								FreeTexture(tex);
								r->NPC[0]->State = 6.0f;
								PlayerRoom = r;
								UnableToMove = 0;
								break;
							}
						}
					}
				}
			}
		} else {
			temp = Infect;
			Infect = Min(Infect + FPSfactor * 0.004f, 100.0f);

			if (teleportForInfect) {
				if (Infect < 94.7f) {
					EntityAlpha(InfectOverlay, 0.5f * (Sin(float(MilliSecs2()) / 8.0f) + 2.0f));
					BlurTimer = 900.0f;

					if (Infect > 94.5f) BlinkTimer = Max(Min(-50.0f * (Infect - 94.5f), BlinkTimer), -10.0f);
					PointEntity(Collider, PlayerRoom->NPC[0]->Collider);
					PointEntity(PlayerRoom->NPC[0]->Collider, Collider);
					PointEntity(Camera, PlayerRoom->NPC[0]->Collider, EntityRoll(Camera));
					ForceMove = 0.75f;
					Injuries = 2.5f;
					Bloodloss = 0.0f;
					UnableToMove = 0;

					Animate2(PlayerRoom->NPC[0]->obj, AnimTime(PlayerRoom->NPC[0]->obj), 357, 381, 0.3f);
				} else if (Infect < 98.5f) {
					EntityAlpha(InfectOverlay, 0.5f * (Sin(float(MilliSecs2()) / 5.0f) + 2.0f));
					BlurTimer = 950.0f;

					ForceMove = 0.0f;
					UnableToMove = 1;
					PointEntity(Camera, PlayerRoom->NPC[0]->Collider);

					if (temp < 94.7f) {
						PlayerRoom->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\008\\KillScientist2.ogg");
						PlayerRoom->NPC[0]->SoundChn = PlaySound_Strict(PlayerRoom->NPC[0]->Sound);

						DeathMSG = "Subject D-9341 found ingesting Dr. [REDACTED] at Sector [REDACTED]. Subject was immediately terminated by Nine-Tailed Fox and sent for autopsy. ";
						DeathMSG += "SCP-008 infection was confirmed, after which the body was incinerated.";

						Kill();
						de = CreateDecal(3, EntityX(PlayerRoom->NPC[0]->Collider), 544.0f * RoomScale + 0.01f, EntityZ(PlayerRoom->NPC[0]->Collider), 90.0f, Rnd(360.0f), 0.0f);
						de->Size = 0.8f;
						ScaleSprite(de->obj, de->Size, de->Size);
					} else if (Infect > 96.0f) {
						BlinkTimer = Max(Min(-10.0f * (Infect - 96.0f), BlinkTimer), -10.0f);
					} else {
						KillTimer = Max(-350.0f, KillTimer);
					}

					if (bbEq(PlayerRoom->NPC[0]->State2, 0.0f)) {
						Animate2(PlayerRoom->NPC[0]->obj, AnimTime(PlayerRoom->NPC[0]->obj), 13, 19, 0.3f, 0);
						if (AnimTime(PlayerRoom->NPC[0]->obj) >= 19.0f) PlayerRoom->NPC[0]->State2 = 1.0f;
					} else {
						Animate2(PlayerRoom->NPC[0]->obj, AnimTime(PlayerRoom->NPC[0]->obj), 19, 13, -0.3f);
						if (AnimTime(PlayerRoom->NPC[0]->obj) <= 13.0f) PlayerRoom->NPC[0]->State2 = 0.0f;
					}

					if (ParticleAmount > 0) {
						if (Rand(50) == 1) {
							p = CreateParticle(EntityX(PlayerRoom->NPC[0]->Collider), EntityY(PlayerRoom->NPC[0]->Collider), EntityZ(PlayerRoom->NPC[0]->Collider), 5, Rnd(0.05f, 0.1f), 0.15f, 200);
							p->speed = 0.01f;
							p->SizeChange = 0.01f;
							p->A = 0.5f;
							p->Achange = -0.01f;
							float tmp = Rnd(360.0f);
							RotateEntity(p->pvt, Rnd(360.0f), tmp, 0.0f);
						}
					}

					PositionEntity(Head, EntityX(PlayerRoom->NPC[0]->Collider, 1), EntityY(PlayerRoom->NPC[0]->Collider, 1) + 0.65f, EntityZ(PlayerRoom->NPC[0]->Collider, 1), 1);
					RotateEntity(Head, (1.0f + Sin(float(MilliSecs2()) / 5.0f)) * 15.0f, float(PlayerRoom->angle - 180), 0.0f, 1);
					MoveEntity(Head, 0.0f, 0.0f, -0.4f);
					TurnEntity(Head, 80.0f + Sin(float(MilliSecs2()) / 5.0f) * 30.0f, Sin(float(MilliSecs2()) / 5.0f) * 40.0f, 0.0f);
				}
			} else {
				Kill();
				BlinkTimer = Max(Min(-10.0f * (Infect - 96.0f), BlinkTimer), -10.0f);
				if (PlayerRoom->roomTemplate->Name == "dimension1499") {
					DeathMSG = "The whereabouts of SCP-1499 are still unknown, but a recon team has been dispatched to investigate reports of a violent attack to a church in the Russian town of [REDACTED].";
				} else if (PlayerRoom->roomTemplate->Name == "gatea" || PlayerRoom->roomTemplate->Name == "exit1") {
					DeathMSG = "Subject D-9341 found wandering around Gate ";
					if (PlayerRoom->roomTemplate->Name == "gatea") {
						DeathMSG += "A";
					} else {
						DeathMSG += "B";
					}
					DeathMSG += ". Subject was immediately terminated by Nine-Tailed Fox and sent for autopsy. ";
					DeathMSG += "SCP-008 infection was confirmed, after which the body was incinerated.";
				} else {
					DeathMSG = "";
				}
			}
		}

	} else {
		HideEntity(InfectOverlay);
	}
}

int CheckForPlayerInFacility() {
	// False (=0): NPC is not in facility (mostly meant for "dimension1499")
	// True (=1): NPC is in facility
	// 2: NPC is in tunnels (maintenance tunnels/049 tunnels/939 storage room, etc...)

	if (EntityY(Collider) > 100.0f) {
		return 0;
	}
	if (EntityY(Collider) < -10.0f) {
		return 2;
	}
	if ((EntityY(Collider) > 7.0f) & (EntityY(Collider) <= 100.0f)) {
		return 2;
	}

	return 1;
}

// The blink, sanity and status block of the main loop, called by the game frame after the blur: blinking, sanity,
// eye drops, death and falling darken the screen, and the light flash.
void updatePlayerStatus(Game &g) {
	float darkA = 0.0f;

	darkA = 0.0f;
	if (!MenuOpen) {
		if (Sanity < 0.0f) {
			if (RestoreSanity) Sanity = Min(Sanity + FPSfactor, 0.0f);
			if (Sanity < -200.0f) {
				darkA = Max(Min((-Sanity - 200.0f) / 700.0f, 0.6f), darkA);
				if (KillTimer >= 0.0f) {
					HeartBeatVolume = Min(bbAbs(Sanity + 200.0f) / 500.0f, 1.0f);
					HeartBeatRate = Max(70.0f + bbAbs(Sanity + 200.0f) / 6.0f, HeartBeatRate);
				}
			}
		}

		if (EyeStuck > 0.0f) {
			BlinkTimer = BLINKFREQ;
			EyeStuck = Max(EyeStuck - FPSfactor, 0.0f);

			if (EyeStuck < 9000.0f) BlurTimer = Max(BlurTimer, (9000.0f - EyeStuck) * 0.5f);
			if (EyeStuck < 6000.0f) darkA = Min(Max(darkA, (6000.0f - EyeStuck) / 5000.0f), 1.0f);
			if (EyeStuck < 9000.0f && EyeStuck + FPSfactor >= 9000.0f) {
				Msg = "The eyedrops are causing your eyes to tear up.";
				MsgTimer = 420.0f;
			}
		}

		if (BlinkTimer < 0.0f) {
			if (BlinkTimer > -5.0f) {
				darkA = Max(darkA, Sin(bbAbs(BlinkTimer * 18.0f)));
			} else if (BlinkTimer > -15.0f) {
				darkA = 1.0f;
			} else {
				darkA = Max(darkA, bbAbs(Sin(BlinkTimer * 18.0f)));
			}

			if (BlinkTimer <= -20.0f) {
				// Randomizes the frequency of blinking. Scales with difficulty.
				switch (SelectedDifficulty->otherFactors) {
					case EASY: {
						BLINKFREQ = Rnd(490.0f, 700.0f);
						break;
					}
					case NORMAL: {
						BLINKFREQ = Rnd(455.0f, 665.0f);
						break;
					}
					case HARD: {
						BLINKFREQ = Rnd(420.0f, 630.0f);
						break;
					}
				}
				BlinkTimer = BLINKFREQ;
			}

			BlinkTimer -= FPSfactor;
		} else {
			BlinkTimer -= FPSfactor * 0.6f * BlinkEffect;
			if (EyeIrritation > 0.0f) BlinkTimer -= Min(EyeIrritation / 100.0f + 1.0f, 4.0f) * FPSfactor;

			darkA = Max(darkA, 0.0f);
		}

		EyeIrritation = Max(0.0f, EyeIrritation - FPSfactor);

		if (BlinkEffectTimer > 0.0f) {
			BlinkEffectTimer -= FPSfactor / 70.0f;
		} else {
			if (bbNe(BlinkEffect, 1.0f)) BlinkEffect = 1.0f;
		}

		LightBlink = Max(LightBlink - FPSfactor / 35.0f, 0.0f);
		if (LightBlink > 0.0f) darkA = Min(Max(darkA, LightBlink * Rnd(0.3f, 0.8f)), 1.0f);

		if (Using294) darkA = 1.0f;

		if (!WearingNightVision) darkA = Max((1.0f - SecondaryLightOn) * 0.9f, darkA);

		if (KillTimer < 0.0f) {
			InvOpen = 0;
			SelectedItem = nullptr;
			SelectedScreen = nullptr;
			SelectedMonitor = nullptr;
			BlurTimer = bbAbs(KillTimer * 5.0f);
			KillTimer -= FPSfactor * 0.8f;
			if (KillTimer < -360.0f) {
				MenuOpen = 1;
				if (SelectedEnding != "") EndingTimer = Min(KillTimer, -0.1f);
			}
			darkA = Max(darkA, Min(bbAbs(KillTimer / 400.0f), 1.0f));
		}

		if (FallTimer < 0.0f) {
			if (SelectedItem != nullptr) {
				if (Instr(SelectedItem->itemtemplate->tempname, "hazmatsuit") | Instr(SelectedItem->itemtemplate->tempname, "vest")) {
					if (WearingHazmat == 0 && WearingVest == 0) {
						DropItem(SelectedItem);
					}
				}
			}
			InvOpen = 0;
			SelectedItem = nullptr;
			SelectedScreen = nullptr;
			SelectedMonitor = nullptr;
			BlurTimer = bbAbs(FallTimer * 10.0f);
			FallTimer -= FPSfactor;
			darkA = Max(darkA, Min(bbAbs(FallTimer / 400.0f), 1.0f));
		}

		if (SelectedItem != nullptr) {
			if (SelectedItem->itemtemplate->tempname == "navigator" || SelectedItem->itemtemplate->tempname == "nav") darkA = Max(darkA, 0.5f);
		}
		if (SelectedScreen != nullptr) darkA = Max(darkA, 0.5f);

		EntityAlpha(Dark, darkA);
	}

	if (LightFlash > 0.0f) {
		ShowEntity(Light);
		EntityAlpha(Light, Max(Min(LightFlash + Rnd(-0.2f, 0.2f), 1.0f), 0.0f));
		LightFlash = Max(LightFlash - FPSfactor / 70.0f, 0.0f);
	} else {
		HideEntity(Light);
		// EntityAlpha(Light, LightFlash)
	}

	EntityColor(Light, 255.0f, 255.0f, 255.0f);
}
