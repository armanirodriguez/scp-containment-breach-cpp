#include "game.h"

bbRef<Decals> CreateDecal(int id, float x, float y, float z, float pitch, float yaw, float roll) {
	bbRef<Decals> d = bbNew<Decals>();

	d->x = x;
	d->y = y;
	d->z = z;
	d->pitch = pitch;
	d->yaw = yaw;
	d->roll = roll;

	d->MaxSize = 1.0f;

	d->Alpha = 1.0f;
	d->Size = 1.0f;
	d->obj = CreateSprite();
	d->blendmode = 1;

	EntityTexture(d->obj, DecalTextures(id));
	EntityFX(d->obj, 0);
	SpriteViewMode(d->obj, 2);
	PositionEntity(d->obj, x, y, z);
	RotateEntity(d->obj, pitch, yaw, roll);

	d->ID = id;

	if (DecalTextures(id) == 0 || d->obj == 0) return nullptr;

	return d;
}

void UpdateDecals() {
	bbRef<Decals> d;
	for (d = bbFirst<Decals>(); d != nullptr; d = bbAfter(d)) {
		if (bbNe(d->SizeChange, 0.0f)) {
			d->Size += d->SizeChange * FPSfactor;
			ScaleSprite(d->obj, d->Size, d->Size);

			switch (d->ID) {
				case 0: {
					if (d->Timer <= 0.0f) {
						float angle = float(Rand(360));
						float temp = Rnd(d->Size);
						bbRef<Decals> d2 = CreateDecal(1, EntityX(d->obj) + Cos(angle) * temp, EntityY(d->obj) - 0.0005f, EntityZ(d->obj) + Sin(angle) * temp, EntityPitch(d->obj), Rnd(360.0f), EntityRoll(d->obj));
						d2->Size = Rnd(0.1f, 0.5f);
						ScaleSprite(d2->obj, d2->Size, d2->Size);
						float tmp = Rnd(0.1f, 0.5f);
						PlaySound2(DecaySFX(Rand(1, 3)), Camera, d2->obj, 10.0f, tmp);
						// d\Timer = d\Timer + Rand(50,150)
						d->Timer = float(Rand(50, 100));
					} else {
						d->Timer -= FPSfactor;
					}
					// Case 6
					//	EntityBlend d\obj, 2
					break;
				}
			}

			if (d->Size >= d->MaxSize) {
				d->SizeChange = 0.0f;
				d->Size = d->MaxSize;
			}
		}

		if (bbNe(d->AlphaChange, 0.0f)) {
			d->Alpha = Min(d->Alpha + FPSfactor * d->AlphaChange, 1.0f);
			EntityAlpha(d->obj, d->Alpha);
		}

		if (d->lifetime > 0.0f) {
			d->lifetime = Max(d->lifetime - FPSfactor, 5.0f);
		}

		if (d->Size <= 0.0f || d->Alpha <= 0.0f || bbEq(d->lifetime, 5.0f)) {
			FreeEntity(d->obj);
			bbDelete(d);
		}
	}
}
