// Machine-translated from Particles.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

bbArray<int> ParticleTextures;

bbRef<Particles> CreateParticle(float x, float y, float z, int image, float size, float gravity, int lifetime) {
	int BLEND_ADD = 0;
	bbRef<Particles> p = bbNew<Particles>();
	p->lifetime = float(lifetime);

	p->obj = CreateSprite();
	PositionEntity(p->obj, x, y, z, 1);
	EntityTexture(p->obj, ParticleTextures(image));
	RotateEntity(p->obj, 0.0f, 0.0f, Rnd(360.0f));
	EntityFX(p->obj, 1 + 8);

	SpriteViewMode(p->obj, 3);

	switch (image) {
		case 0:
		case 5:
		case 6: {
			EntityBlend(p->obj, 1);
			break;
		}
		case 1:
		case 2:
		case 3:
		case 4:
		case 7: {
			EntityBlend(p->obj, BLEND_ADD);
			break;
		}
	}

	p->pvt = CreatePivot();
	PositionEntity(p->pvt, x, y, z, 1);

	p->image = image;
	p->gravity = gravity * 0.004f;
	p->R = 255.0f;
	p->G = 255.0f;
	p->B = 255.0f;
	p->A = 1.0f;
	p->size = size;
	ScaleSprite(p->obj, p->size, p->size);
	return p;
}

void UpdateParticles() {
	bbRef<Particles> p;
	for (p = bbFirst<Particles>(); p != nullptr; p = bbAfter(p)) {
		MoveEntity(p->pvt, 0.0f, 0.0f, p->speed * FPSfactor);
		if (bbNe(p->gravity, 0.0f)) p->yspeed -= p->gravity * FPSfactor;
		TranslateEntity(p->pvt, 0.0f, p->yspeed * FPSfactor, 0.0f, 1);

		PositionEntity(p->obj, EntityX(p->pvt, 1), EntityY(p->pvt, 1), EntityZ(p->pvt, 1), 1);

		// TurnEntity(p\obj, 0, 0, FPSfactor)

		if (bbNe(p->Achange, 0.0f)) {
			p->A = Min(Max(p->A + p->Achange * FPSfactor, 0.0f), 1.0f);
			EntityAlpha(p->obj, p->A);
		}

		if (bbNe(p->SizeChange, 0.0f)) {
			p->size += p->SizeChange * FPSfactor;
			ScaleSprite(p->obj, p->size, p->size);
		}

		p->lifetime -= FPSfactor;
		if (p->lifetime <= 0.0f || p->size < 1e-05f || p->A <= 0.0f) {
			RemoveParticle(p);
		}
	}
}

void RemoveParticle(bbRef<Particles> p) {
	FreeEntity(p->obj);
	FreeEntity(p->pvt);
	bbDelete(p);
}

int InSmoke;
int HissSFX;
float SmokeDelay;

void UpdateEmitters() {
	bbRef<Emitters> e;
	InSmoke = 0;
	for (e = bbFirst<Emitters>(); e != nullptr; e = bbAfter(e)) {
		if (FPSfactor > 0.0f && (PlayerRoom == e->Room || e->Room->dist < 8.0f)) {
			// If ParticleAmount = 2 Or SmokeDelay#=0.0
			bbRef<Particles> p = CreateParticle(EntityX(e->Obj, 1), EntityY(e->Obj, 1), EntityZ(e->Obj, 1), Rand(e->MinImage, e->MaxImage), e->Size, e->Gravity, e->LifeTime);
			p->speed = e->Speed;
			RotateEntity(p->pvt, EntityPitch(e->Obj, 1), EntityYaw(e->Obj, 1), EntityRoll(e->Obj, 1), 1);
			float tmp = Rnd(-e->RandAngle, e->RandAngle);
			TurnEntity(p->pvt, tmp, Rnd(-e->RandAngle, e->RandAngle), 0.0f);

			TurnEntity(p->obj, 0.0f, 0.0f, Rnd(360.0f));

			p->SizeChange = e->SizeChange;

			p->Achange = e->Achange;
			// EndIf
			e->SoundCHN = LoopSound2(HissSFX, e->SoundCHN, Camera, e->Obj);

			if (InSmoke == 0) {
				if (WearingGasMask == 0 && WearingHazmat == 0) {
					float dist = Distance(EntityX(Camera, 1), EntityZ(Camera, 1), EntityX(e->Obj, 1), EntityZ(e->Obj, 1));
					if (dist < 0.8f) {
						if (bbAbs(EntityY(Camera, 1) - EntityY(e->Obj, 1)) < 5.0f) InSmoke = 1;
					}
				}
			}
			// If ParticleAmount <> 2
			//	If SmokeDelay#<(10-(5*ParticleAmount))
			//		SmokeDelay#=SmokeDelay#+FPSfactor
			//	Else
			//		SmokeDelay#=0.0
			//	EndIf
			// EndIf
		}
	}

	if (InSmoke) {
		if (EyeIrritation > 420.0f) BlurVolume = Max(BlurVolume, (EyeIrritation - 420.0f) / (70.0f * 24.0f));
		if (EyeIrritation > 1680.0f) {
			DeathMSG = "Subject D-9341 found dead in [DATA REDACTED]. Cause of death: Suffocation due to decontamination gas.";
			Kill();
		}

		if (KillTimer >= 0.0f) {
			if (Rand(150) == 1) {
				if (CoughCHN == 0) {
					CoughCHN = PlaySound_Strict(CoughSFX(Rand(0, 2)));
				} else {
					if (!ChannelPlaying(CoughCHN)) CoughCHN = PlaySound_Strict(CoughSFX(Rand(0, 2)));
				}
			}
		}

		EyeIrritation += FPSfactor * 4.0f;
	}
}

bbRef<Emitters> CreateEmitter(float x, float y, float z, int emittertype) {
	bbRef<Rooms> r;
	bbRef<Emitters> e = bbNew<Emitters>();

	e->Obj = CreatePivot();
	NameEntity(e->Obj, "Emitter1");
	PositionEntity(e->Obj, x, y, z, 1);

	switch (emittertype) {
		case 0: { // savu
			e->Size = 0.03f;
			e->Gravity = -0.2f;
			e->LifeTime = 200;
			e->SizeChange = 0.005f;
			e->Speed = 0.004f;
			e->RandAngle = 20.0f;
			e->Achange = -0.008f;
			break;
		}
		case 1: {
			e->Size = 0.03f;
			e->Gravity = -0.2f;
			e->LifeTime = 200;
			e->SizeChange = 0.008f;
			e->Speed = 0.004f;
			e->RandAngle = 40.0f;
			e->Achange = -0.01f;

			e->MinImage = 6;
			e->MaxImage = 6;
			break;
		}
	}

	for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
		if ((bbAbs(EntityX(e->Obj) - EntityX(r->obj)) < 4.0f) & (bbAbs(EntityZ(e->Obj) - EntityZ(r->obj)) < 4.0f)) {
			e->Room = r;
		}
	}

	return e;
}

bbRef<DevilEmitters> CreateDevilEmitter(float x, float y, float z, bbRef<Rooms> room, int particleID, float maxTime) {
	bbRef<DevilEmitters> dem = bbNew<DevilEmitters>();

	dem->obj = CreatePivot();
	NameEntity(dem->obj, "Emitter2");
	PositionEntity(dem->obj, x, y, z, 1);
	EntityParent(dem->obj, room->obj);
	dem->room = room;
	dem->x = x;
	dem->y = y;
	dem->z = z;
	dem->particleID = particleID;
	dem->maxtimer = maxTime;

	return dem;
}

void UpdateDevilEmitters() {
	bbRef<DevilEmitters> dem;
	int InSmoke_ = 0;

	for (dem = bbFirst<DevilEmitters>(); dem != nullptr; dem = bbAfter(dem)) {
		if (FPSfactor > 0.0f && (PlayerRoom == dem->room || dem->room->dist < 8.0f)) {
			if (bbEq(dem->timer, 0.0f)) {
				SetEmitter(dem->obj, ParticleEffect[dem->particleID]);
				dem->timer = FPSfactor;
			} else if (dem->timer < dem->maxtimer) {
				dem->timer = Min(dem->timer + FPSfactor, dem->maxtimer);
			} else {
				dem->timer = 0.0f;
			}
			if (dem->isDeconGas) {
				dem->SoundCHN = LoopSound2(HissSFX, dem->SoundCHN, Camera, dem->obj);
				if (InSmoke_ == 0) {
					if (WearingGasMask == 0 && WearingHazmat == 0) {
						float dist = Distance(EntityX(Camera, 1), EntityZ(Camera, 1), EntityX(dem->obj, 1), EntityZ(dem->obj, 1));
						if (dist < 0.8f) {
							if (bbAbs(EntityY(Camera, 1) - EntityY(dem->obj, 1)) < 5.0f) InSmoke_ = 1;
						}
					}
				}
			}
		}
	}

	if (InSmoke_) {
		if (EyeIrritation > 420.0f) BlurVolume = Max(BlurVolume, (EyeIrritation - 420.0f) / (70.0f * 24.0f));
		if (EyeIrritation > 1680.0f) {
			DeathMSG = "Subject D-9341 found dead in [DATA REDACTED]. Cause of death: Suffocation due to decontamination gas.";
			Kill();
		}

		if (KillTimer >= 0.0f) {
			if (Rand(150) == 1) {
				if (CoughCHN == 0) {
					CoughCHN = PlaySound_Strict(CoughSFX(Rand(0, 2)));
				} else {
					if (!ChannelPlaying(CoughCHN)) CoughCHN = PlaySound_Strict(CoughSFX(Rand(0, 2)));
				}
			}
		}

		EyeIrritation += FPSfactor * 4.0f;
	}
}

void DeleteDevilEmitters() {
	bbDeleteEach<DevilEmitters>();
}

// ~IDEal Editor Parameters:
// ~F#4#10#2E#4A#54#66#A0#C5#D0#E0#112
// ~C#Blitz3D

// Top-level statements of Particles.bb, in program order.
void bbInclude_Particles() {
	ParticleTextures.dim(10);
	HissSFX = LoadSound_Strict("SFX\\General\\Hiss.ogg");
	SmokeDelay = 0.0f;
}
