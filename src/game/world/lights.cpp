#include "game.h"

// -------------------------------------------------------------------------------------------------------

float LightVolume, TempLightVolume;
int AddLight(bbRef<Rooms> room, float x, float y, float z, int ltype, float range, int r, int g, int b) {
	int i = 0;

	if (room != nullptr) {
		for (i = 0; i <= MaxRoomLights - 1; i++) {
			if (room->Lights[i] == 0) {
				room->Lights[i] = CreateLight(ltype);
				// room\LightDist[i] = range
				LightRange(room->Lights[i], range);
				LightColor(room->Lights[i], float(r), float(g), float(b));
				PositionEntity(room->Lights[i], x, y, z, 1);
				EntityParent(room->Lights[i], room->obj);

				room->LightIntensity[i] = float(r + g + b) / 255.0f / 3.0f;

				room->LightSprites[i] = CreateSprite();
				PositionEntity(room->LightSprites[i], x, y, z);
				ScaleSprite(room->LightSprites[i], 0.13f, 0.13f);
				EntityTexture(room->LightSprites[i], LightSpriteTex(0));
				EntityBlend(room->LightSprites[i], 3);

				EntityParent(room->LightSprites[i], room->obj);

				room->LightSpritesPivot[i] = CreatePivot();
				EntityRadius(room->LightSpritesPivot[i], 0.05f);
				PositionEntity(room->LightSpritesPivot[i], x, y, z);
				EntityParent(room->LightSpritesPivot[i], room->obj);

				room->LightSprites2[i] = CreateSprite();
				PositionEntity(room->LightSprites2[i], x, y, z);
				ScaleSprite(room->LightSprites2[i], 0.6f, 0.6f);
				EntityTexture(room->LightSprites2[i], LightSpriteTex(2));
				EntityBlend(room->LightSprites2[i], 3);
				EntityOrder(room->LightSprites2[i], -1);
				EntityColor(room->LightSprites2[i], float(r), float(g), float(b));
				EntityParent(room->LightSprites2[i], room->obj);
				EntityFX(room->LightSprites2[i], 1);
				RotateEntity(room->LightSprites2[i], 0.0f, 0.0f, float(Rand(360)));
				SpriteViewMode(room->LightSprites2[i], 1);
				room->LightSpriteHidden[i] = 1;
				HideEntity(room->LightSprites2[i]);
				room->LightFlicker[i] = Rand(1, 10);

				room->LightR[i] = float(r);
				room->LightG[i] = float(g);
				room->LightB[i] = float(b);

				HideEntity(room->Lights[i]);

				room->MaxLights++;

				return room->Lights[i];
			}
		}
	} else {
		int light = 0, sprite = 0;
		light = CreateLight(ltype);
		LightRange(light, range);
		LightColor(light, float(r), float(g), float(b));
		PositionEntity(light, x, y, z, 1);
		sprite = CreateSprite();
		PositionEntity(sprite, x, y, z);
		ScaleSprite(sprite, 0.13f, 0.13f);
		EntityTexture(sprite, LightSpriteTex(0));
		EntityBlend(sprite, 3);
		return light;
	}
	return 0;
}

bbRef<LightTemplates> AddTempLight(bbRef<RoomTemplates> rt, float x, float y, float z, int ltype, float range, int r, int g, int b) {
	bbRef<LightTemplates> lt;
	lt = bbNew<LightTemplates>();
	lt->roomtemplate = rt;
	lt->x = x;
	lt->y = y;
	lt->z = z;
	lt->ltype = ltype;
	lt->range = range;
	lt->r = r;
	lt->g = g;
	lt->b = b;

	return lt;
}

float UpdateRoomLightsTimer;

void UpdateRoomLights(int cam) {
	bbRef<Rooms> r;
	int i = 0;
	float random = 0.0f, alpha = 0.0f, dist = 0.0f;

	for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
		if (r->dist < HideDistance * 0.7f || r == PlayerRoom) {
			for (i = 0; i <= r->MaxLights; i++) {
				if (r->Lights[i] != 0) {
					if (EnableRoomLights & int(SecondaryLightOn > 0.5f) & int(cam == Camera)) {
						EntityOrder(r->LightSprites2[i], -1);
						if (bbEq(UpdateRoomLightsTimer, 0.0f)) {
							ShowEntity(r->LightSprites[i]);

							if (EntityDistance(cam, r->Lights[i]) < 8.5f) {
								if (r->LightHidden[i]) {
									ShowEntity(r->Lights[i]);
									r->LightHidden[i] = 0;
								}
							} else {
								if (!r->LightHidden[i]) {
									HideEntity(r->Lights[i]);
									r->LightHidden[i] = 1;
								}
							}

							if (EntityDistance(cam, r->LightSprites2[i]) < 8.5f || r->RoomTemplate->UseLightCones) {
								if (EntityVisible(cam, r->LightSpritesPivot[i]) || r->RoomTemplate->UseLightCones) {
									if (r->LightSpriteHidden[i]) {
										ShowEntity(r->LightSprites2[i]);
										r->LightSpriteHidden[i] = 0;
									}
									if (PlayerRoom->RoomTemplate->Name == "173") {
										random = Rnd(0.38f, 0.42f);
									} else {
										if (r->LightFlicker[i] < 5) {
											random = Rnd(0.38f, 0.42f);
										} else if (r->LightFlicker[i] > 4 && r->LightFlicker[i] < 10) {
											random = Rnd(0.35f, 0.45f);
										} else {
											random = Rnd(0.3f, 0.5f);
										}
									}
									ScaleSprite(r->LightSprites2[i], random, random);

									dist = (EntityDistance(cam, r->LightSpritesPivot[i]) + 0.5f) / 7.5f;
									dist = Max(Min(dist, 1.0f), 0.0f);
									alpha = Inverse(dist);

									if (alpha > 0.0f) {
										EntityAlpha(r->LightSprites2[i], Max(float(3 * (Brightness / 255)) * (r->LightIntensity[i] / 2.0f), 1.0f) * alpha);
									} else {
										// Instead of rendering the sprite invisible, just hiding it if the player is far away from it
										if (!r->LightSpriteHidden[i]) {
											HideEntity(r->LightSprites2[i]);
											r->LightSpriteHidden[i] = 1;
										}
									}

									if (r->RoomTemplate->UseLightCones) {
										if ((EntityDistance(cam, r->LightSprites2[i]) >= 8.5f) | !EntityVisible(cam, r->LightSpritesPivot[i])) {
											HideEntity(r->LightSprites2[i]);
											r->LightSpriteHidden[i] = 1;
										}
									}
								} else {
									if (!r->LightSpriteHidden[i]) {
										HideEntity(r->LightSprites2[i]);
										r->LightSpriteHidden[i] = 1;
									}
								}
							} else {
								if (!r->LightSpriteHidden[i]) {
									HideEntity(r->LightSprites2[i]);
									r->LightSpriteHidden[i] = 1;
									if (r->LightCone[i] != 0) HideEntity(r->LightCone[i]);
									if (r->LightConeSpark[i] != 0) HideEntity(r->LightConeSpark[i]);
								}
							}

							if (r->LightCone[i] != 0) ShowEntity(r->LightCone[i]);

							if (r->LightConeSpark[i] != 0) {
								if (r->LightConeSparkTimer[i] > 0.0f && r->LightConeSparkTimer[i] < 10.0f) {
									ShowEntity(r->LightConeSpark[i]);
									r->LightConeSparkTimer[i] += FPSfactor;
								} else {
									HideEntity(r->LightConeSpark[i]);
									r->LightConeSparkTimer[i] = 0.0f;
								}
							}

							if (r->LightCone[i] != 0) {
								ScaleEntity(r->LightCone[i], 0.005f + Max((-0.4f + random) * 0.025f, 0.0f), 0.005f + Max((-0.4f + random) * 0.025f, 0.0f), 0.005f + Max((-0.4f + random) * 0.025f, 0.0f));
								if (r->LightFlicker[i] > 4) {
									if (Rand(400) == 1) {
										SetEmitter(r->LightSpritesPivot[i], ParticleEffect[0]);
										PlaySound2(IntroSFX(Rand(10, 12)), cam, r->LightSpritesPivot[i]);
										ShowEntity(r->LightConeSpark[i]);
										r->LightConeSparkTimer[i] = FPSfactor;
									}
								}
							}
						} else {
							if (EntityDistance(cam, r->LightSprites2[i]) < 8.5f || r->RoomTemplate->UseLightCones) {
								if (PlayerRoom->RoomTemplate->Name == "173") {
									random = Rnd(0.38f, 0.42f);
								} else {
									if (r->LightFlicker[i] < 5) {
										random = Rnd(0.38f, 0.42f);
									} else if (r->LightFlicker[i] > 4 && r->LightFlicker[i] < 10) {
										random = Rnd(0.35f, 0.45f);
									} else {
										random = Rnd(0.3f, 0.5f);
									}
								}

								if (!r->LightSpriteHidden[i]) {
									ScaleSprite(r->LightSprites2[i], random, random);
								}
							}

							if (r->LightCone[i] != 0) {
								ScaleEntity(r->LightCone[i], 0.005f + Max((-0.4f + random) * 0.025f, 0.0f), 0.005f + Max((-0.4f + random) * 0.025f, 0.0f), 0.005f + Max((-0.4f + random) * 0.025f, 0.0f));
							}

							if (r->LightConeSpark[i] != 0) {
								if (r->LightConeSparkTimer[i] > 0.0f && r->LightConeSparkTimer[i] < 10.0f) {
									ShowEntity(r->LightConeSpark[i]);
									r->LightConeSparkTimer[i] += FPSfactor;
								} else {
									HideEntity(r->LightConeSpark[i]);
									r->LightConeSparkTimer[i] = 0.0f;
								}
							}
						}
						UpdateRoomLightsTimer += FPSfactor;
						if (UpdateRoomLightsTimer >= 8.0f) {
							UpdateRoomLightsTimer = 0.0f;
						}
					} else if (cam == Camera) {
						if (SecondaryLightOn <= 0.5f) {
							HideEntity(r->LightSprites[i]);
						} else {
							ShowEntity(r->LightSprites[i]);
						}

						if (!r->LightHidden[i]) {
							HideEntity(r->Lights[i]);
							r->LightHidden[i] = 1;
						}
						if (!r->LightSpriteHidden[i]) {
							HideEntity(r->LightSprites2[i]);
							r->LightSpriteHidden[i] = 1;
						}
						if (r->LightCone[i] != 0) HideEntity(r->LightCone[i]);
						if (r->LightConeSpark[i] != 0) HideEntity(r->LightConeSpark[i]);
					} else {
						// This will make the lightsprites not glitch through the wall when they are rendered by the cameras
						EntityOrder(r->LightSprites2[i], 0);
					}
				}
			}
		}
	}
}

void AmbientLightRooms(int value) {
	int mesh = 0, surf = 0, brush = 0, tex0 = 0;

	if (value == AmbientLightRoomVal) return;
	AmbientLightRoomVal = value;

	int oldbuffer = BackBuffer(); // probably shouldn't make assumptions here but who cares, why wouldn't it use the backbuffer ;GetBuffer()

	SetBuffer(TextureBuffer(AmbientLightRoomTex));

	ClsColor(value, value, value);
	Cls();
	ClsColor(0, 0, 0);

	SetBuffer(oldbuffer);
}

void AddLightCones(bbRef<Rooms> room) {
	int i = 0;

	for (i = 0; i <= MaxRoomLights - 1; i++) {
		if (room->Lights[i] != 0) {
			room->LightCone[i] = CopyEntity(LightConeModel);
			ScaleEntity(room->LightCone[i], 0.01f, 0.01f, 0.01f);
			EntityColor(room->LightCone[i], room->LightR[i], room->LightG[i], room->LightB[i]);
			EntityAlpha(room->LightCone[i], 0.15f);
			EntityBlend(room->LightCone[i], 3);
			PositionEntity(room->LightCone[i], EntityX(room->LightSpritesPivot[i], 1), EntityY(room->LightSpritesPivot[i], 1), EntityZ(room->LightSpritesPivot[i], 1), 1);
			EntityParent(room->LightCone[i], room->LightSpritesPivot[i]);

			if (room->LightFlicker[i] > 4) {
				room->LightConeSpark[i] = CreateSprite();
				ScaleSprite(room->LightConeSpark[i], 1.0f, 1.0f);
				EntityTexture(room->LightConeSpark[i], ParticleTextures(8));
				SpriteViewMode(room->LightConeSpark[i], 2);
				EntityFX(room->LightConeSpark[i], 1);
				RotateEntity(room->LightConeSpark[i], -90.0f, 0.0f, 0.0f);
				EntityBlend(room->LightConeSpark[i], 3);
				EntityAlpha(room->LightConeSpark[i], 1.0f);
				PositionEntity(room->LightConeSpark[i], EntityX(room->LightSpritesPivot[i], 1), EntityY(room->LightSpritesPivot[i], 1) + 0.05f, EntityZ(room->LightSpritesPivot[i], 1), 1);
				EntityParent(room->LightConeSpark[i], room->LightSpritesPivot[i]);
			}
		}
	}
}
