// Machine-translated from DevilParticleSystem.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

// This is the include file for the "Devil Particle System" by "bytecode77"
// The link to the system's BlitzBasic.com page: "http://www.blitzbasic.com/toolbox/toolbox.php?tool=174"
// The link to the original page: "https://bytecode77.com/coding/devilengines/devilparticlesystem"
// All rights for this file go to "bytecode77"
//
// This file also has been modified a bit to suit better for SCP:CB

int ParticleCam, ParticlePiv;

void InitParticles(int cam) {
	ParticleCam = cam;
	ParticlePiv = CreatePivot();
	SeedRnd(MilliSecs());
}

void FreeParticles() {
	bbRef<DpsTemplate> tmp;
	bbRef<DpsEmitter> e;
	for (tmp = bbFirst<DpsTemplate>(); tmp != nullptr; tmp = bbAfter(tmp)) {
		FreeTemplate(bbHandle(tmp));
	}
	for (e = bbFirst<DpsEmitter>(); e != nullptr; e = bbAfter(e)) {
		FreeEmitter(e->ent);
	}
	bbDeleteEach<DpsTemplate>();
	bbDeleteEach<DpsEmitter>();
	bbDeleteEach<DpsParticle>();
	if (ParticlePiv) FreeEntity(ParticlePiv);
}

int CreateTemplate() {
	bbRef<DpsTemplate> tmp;
	int template_ = 0;
	tmp = bbNew<DpsTemplate>();
	template_ = bbHandle(tmp);
	SetTemplateEmitterBlend(template_, 3);
	SetTemplateInterval(template_, 1);
	SetTemplateParticlesPerInterval(template_, 1);
	SetTemplateMaxParticles(template_, -1);
	SetTemplateEmitterLifeTime(template_, 100);
	SetTemplateParticleLifeTime(template_, 0, 20);
	SetTemplateAlpha(template_, 1.0f);
	SetTemplateSize(template_, 1.0f, 1.0f);
	SetTemplateSizeVel(template_, 0.0f, 1.0f);
	SetTemplateColors(template_, 0xFFFFFF, 0xFFFFFF);
	SetTemplateBrightness(template_, 1);
	SetTemplateFloor(template_, -1000000.0f);
	SetTemplateFixAngles(template_, -1, -1);
	return bbHandle(tmp);
}

void FreeTemplate(int template_) {
	bbRef<DpsTemplate> tmp;
	int i = 0;
	tmp = bbObject<DpsTemplate>(template_);
	if (tmp->tex) FreeTexture(tmp->tex);
	for (i = 0; i <= 7; i++) {
		if (tmp->sub_template[i] != nullptr) FreeTemplate(bbHandle(tmp->sub_template[i]));
	}
	bbDelete(tmp);
}

void SetTemplateEmitterBlend(int template_, int emitter_blend) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->emitter_blend = emitter_blend;
}

void SetTemplateInterval(int template_, int interval) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->interval = interval;
}

void SetTemplateParticlesPerInterval(int template_, int particles_per_interval) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->particles_per_interval = particles_per_interval;
}

void SetTemplateMaxParticles(int template_, int max_particles) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->max_particles = max_particles;
}

void SetTemplateParticleLifeTime(int template_, int min_time, int max_time) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->min_time = min_time;
	tmp->max_time = max_time;
}

void SetTemplateEmitterLifeTime(int template_, int emitter_max_time) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->emitter_max_time = emitter_max_time;
}

void SetTemplateTexture(int template_, const std::string &path, int mode, int blend) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->tex = LoadTexture(path, mode);
	TextureBlend(tmp->tex, blend);
}

void SetTemplateAnimTexture(int template_, const std::string &path, int mode, int blend, int w, int h, int maxframes, float speed) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->animtex = 1;
	tmp->maxtexframes = maxframes;
	tmp->texspeed = speed;
	tmp->tex = LoadAnimTexture(path, mode, w, h, 0, tmp->maxtexframes);
	TextureBlend(tmp->tex, blend);
}

void SetTemplateOffset(int template_, float min_ox, float max_ox, float min_oy, float max_oy, float min_oz, float max_oz) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->min_ox = min_ox;
	tmp->max_ox = max_ox;
	tmp->min_oy = min_oy;
	tmp->max_oy = max_oy;
	tmp->min_oz = min_oz;
	tmp->max_oz = max_oz;
}

void SetTemplateVelocity(int template_, float min_xv, float max_xv, float min_yv, float max_yv, float min_zv, float max_zv) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->min_xv = min_xv;
	tmp->max_xv = max_xv;
	tmp->min_yv = min_yv;
	tmp->max_yv = max_yv;
	tmp->min_zv = min_zv;
	tmp->max_zv = max_zv;
}

void SetTemplateRotation(int template_, float rot_vel1, float rot_vel2) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->rot_vel1 = rot_vel1;
	tmp->rot_vel2 = rot_vel2;
}

void SetTemplateAlignToFall(int template_, int align_to_fall, int align_to_fall_offset) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->align_to_fall = align_to_fall;
	tmp->align_to_fall_offset = align_to_fall_offset;
}

void SetTemplateGravity(int template_, float gravity) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->gravity = gravity;
}

void SetTemplateSize(int template_, float sx, float sy, float size_multiplicator1, float size_multiplicator2) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->sx = sx;
	tmp->sy = sy;
	tmp->size_multiplicator1 = size_multiplicator1;
	tmp->size_multiplicator2 = size_multiplicator2;
}

void SetTemplateSizeVel(int template_, float size_add, float size_mult) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->size_add = size_add;
	tmp->size_mult = size_mult;
}

void SetTemplateAlpha(int template_, float alpha) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->alpha = alpha;
}

void SetTemplateAlphaVel(int template_, int alpha_vel) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->alpha_vel = alpha_vel;
}

void SetTemplateColors(int template_, int col1, int col2) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->r1 = (col1 & 0xFF0000) >> 16;
	tmp->g1 = (col1 & 0xFF00) >> 8;
	tmp->b1 = col1 & 0xFF;
	tmp->r2 = (col2 & 0xFF0000) >> 16;
	tmp->g2 = (col2 & 0xFF00) >> 8;
	tmp->b2 = col2 & 0xFF;
}

void SetTemplateBrightness(int template_, int brightness) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->Brightness = brightness;
}

void SetTemplateFloor(int template_, float floor_y, float floor_bounce) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->floor_y = floor_y;
	tmp->floor_bounce = floor_bounce;
}

void SetTemplateFixAngles(int template_, int pitch_fix, int yaw_fix) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->pitch_fix = pitch_fix;
	tmp->yaw_fix = yaw_fix;
}

void SetTemplateSubTemplate(int template_, int sub_template, int for_each_particle) {
	bbRef<DpsTemplate> tmp;
	int i = 0;
	tmp = bbObject<DpsTemplate>(template_);
	for (i = 0; i <= 7; i++) {
		if (tmp->sub_template[i] == nullptr) {
			tmp->sub_template[i] = bbObject<DpsTemplate>(sub_template);
			break;
		}
	}
}

int SetEmitter(int owner, int template_, int fixed) {
	bbRef<DpsEmitter> e;
	int i = 0;
	e = bbNew<DpsEmitter>();
	if (fixed) {
		e->owner = CreatePivot();
		PositionEntity(e->owner, EntityX(owner), EntityY(owner), EntityZ(owner));
		e->fixed = 1;
	} else {
		e->owner = owner;
	}
	e->ent = CreateMesh();
	NameEntity(e->ent, "Emitter3");
	e->surf = CreateSurface(e->ent);
	e->tmp = bbObject<DpsTemplate>(template_);
	e->max_time = float(e->tmp->emitter_max_time);
	EntityBlend(e->ent, e->tmp->emitter_blend);
	EntityFX(e->ent, 34);
	if (e->tmp->tex) EntityTexture(e->ent, e->tmp->tex);
	for (i = 0; i <= 7; i++) {
		if (e->tmp->sub_template[i] != nullptr) {
			if (e->tmp->sub_template[i]->tex) SetEmitter(owner, bbHandle(e->tmp->sub_template[i]), fixed);
		}
	}
	return e->ent;
}

void FreeEmitter(int ent, int delete_particles) {
	bbRef<DpsEmitter> e;
	bbRef<DpsParticle> p;
	for (e = bbFirst<DpsEmitter>(); e != nullptr; e = bbAfter(e)) {
		if (e->owner == ent) {
			if (delete_particles) {
				for (p = bbFirst<DpsParticle>(); p != nullptr; p = bbAfter(p)) {
					if (p->emitter == e) bbDelete(p);
				}
				FreeEntity(e->ent);
				if (e->fixed & e->owner) FreeEntity(e->owner);
				bbDelete(e);
			} else {
				e->del = 1;
			}
		}
	}
}

void FreezeEmitter(int ent) {
	bbRef<DpsEmitter> e;
	for (e = bbFirst<DpsEmitter>(); e != nullptr; e = bbAfter(e)) {
		if (e->owner == ent) e->frozen = 1;
	}
}

void UnfreezeEmitter(int ent) {
	bbRef<DpsEmitter> e;
	for (e = bbFirst<DpsEmitter>(); e != nullptr; e = bbAfter(e)) {
		if (e->owner == ent) e->frozen = 0;
	}
}

void SetTemplateYaw(int template_, float yaw) {
	bbRef<DpsTemplate> tmp;
	tmp = bbObject<DpsTemplate>(template_);
	tmp->yaw = yaw;
}

void UpdateParticles_Devil() {
	int cnt_particles = 0, i = 0, frame = 0, del = 0, v1 = 0, v2 = 0, v3 = 0, v4 = 0, r = 0, g = 0, b = 0;
	float sm = 0.0f, texspeed = 0.0f, x = 0.0f, y = 0.0f, z = 0.0f, sx = 0.0f, sy = 0.0f, v1x = 0.0f, v1y = 0.0f, v1z = 0.0f, v2x = 0.0f, v2y = 0.0f, v2z = 0.0f, v3x = 0.0f, v3y = 0.0f, v3z = 0.0f, v4x = 0.0f, v4y = 0.0f, v4z = 0.0f, a = 0.0f;
	bbRef<DpsEmitter> e;
	bbRef<DpsParticle> p;

	for (e = bbFirst<DpsEmitter>(); e != nullptr; e = bbAfter(e)) {
		if (e->tmp->max_particles > -1) {
			cnt_particles = 0;
			for (p = bbFirst<DpsParticle>(); p != nullptr; p = bbAfter(p)) {
				if (p->emitter == e) cnt_particles++;
			}
		}
		ClearSurface(e->surf);
		if (e->max_time > -1.0f) {
			if (e->age > e->max_time) {
				e->del = 1;
			} else {
				e->age += 1.0f;
			}
		}
		if (e->frozen == 0) {
			e->cnt_loop = std::fmod(e->cnt_loop + 1.0f, float(e->tmp->interval));
			if (bbEq(e->cnt_loop, 0.0f) && e->del == 0) {
				for (i = 1; i <= e->tmp->particles_per_interval; i++) {
					if ((e->tmp->max_particles > -1 && cnt_particles < e->tmp->max_particles) || e->tmp->max_particles == -1) {
						p = bbNew<DpsParticle>();
						p->emitter = e;
						p->max_time = Rand(e->tmp->min_time, e->tmp->max_time);
						p->x = EntityX(e->owner, 1) + Rnd(e->tmp->min_ox, e->tmp->max_ox);
						p->y = EntityY(e->owner, 1) + Rnd(e->tmp->min_oy, e->tmp->max_oy);
						p->z = EntityZ(e->owner, 1) + Rnd(e->tmp->min_oz, e->tmp->max_oz);
						p->xv = Rnd(e->tmp->min_xv, e->tmp->max_xv);
						p->yv = Rnd(e->tmp->min_yv, e->tmp->max_yv);
						p->zv = Rnd(e->tmp->min_zv, e->tmp->max_zv);
						p->rot_vel = Rnd(e->tmp->rot_vel1, e->tmp->rot_vel2);
						sm = Rnd(e->tmp->size_multiplicator1, e->tmp->size_multiplicator2);
						p->sx = p->emitter->tmp->sx * sm;
						p->sy = p->emitter->tmp->sy * sm;
					}
				}
			}
		}
		if (e->tmp->animtex) {
			e->tmp->texframe += e->tmp->texspeed;
			if (e->tmp->texframe > double(e->tmp->maxtexframes - 1)) e->tmp->texframe = 0.0f;
			EntityTexture(e->ent, e->tmp->tex, bbInt(e->tmp->texframe));
		}
		frame = bbInt(float(frame) + texspeed);
		if (e->del) {
			del = 1;
			for (p = bbFirst<DpsParticle>(); p != nullptr; p = bbAfter(p)) {
				if (p->emitter == e) del = 0;
			}
			if (del) {
				FreeEntity(e->ent);
				if (e->fixed & e->owner) FreeEntity(e->owner);
				bbDelete(e);
			}
		}
	}
	PositionEntity(ParticlePiv, EntityX(ParticleCam, 1), EntityY(ParticleCam, 1), EntityZ(ParticleCam, 1));
	float cam_pitch = EntityPitch(ParticleCam, 1);
	float cam_yaw = EntityYaw(ParticleCam, 1);
	float cam_roll = EntityRoll(ParticleCam, 1);
	for (p = bbFirst<DpsParticle>(); p != nullptr; p = bbAfter(p)) {
		if (p->age > p->max_time) {
			bbDelete(p);
		} else {
			if (p->emitter->frozen == 0) {
				p->age++;
				if (p->emitter->tmp->align_to_fall) {
					p->rot = float(p->emitter->tmp->align_to_fall_offset) - ATan2(p->xv, p->yv);
				} else {
					p->rot += p->rot_vel;
				}
				p->yv -= p->emitter->tmp->gravity;
				p->x += p->xv;
				p->y += p->yv;
				p->z += p->zv;
				if (p->y < p->emitter->tmp->floor_y) p->yv *= -p->emitter->tmp->floor_bounce;
				p->sx = (p->sx + p->emitter->tmp->size_add) * p->emitter->tmp->size_mult;
				p->sy = (p->sy + p->emitter->tmp->size_add) * p->emitter->tmp->size_mult;
			}
			RotateEntity(ParticlePiv, cam_pitch, cam_yaw, cam_roll + (p->rot + float(p->emitter->tmp->align_to_fall_offset)));
			if (p->emitter->tmp->pitch_fix > -1) RotateEntity(ParticlePiv, float(p->emitter->tmp->pitch_fix), EntityYaw(ParticlePiv), EntityRoll(ParticlePiv));
			if (p->emitter->tmp->yaw_fix > -1) RotateEntity(ParticlePiv, EntityPitch(ParticlePiv), float(p->emitter->tmp->yaw_fix), EntityRoll(ParticlePiv));
			x = EntityX(p->emitter->ent) + p->x;
			y = EntityY(p->emitter->ent) + p->y;
			z = EntityZ(p->emitter->ent) + p->z;
			sx = p->sx;
			sy = p->sy;
			TFormVector(sx, -sy, 0.0f, ParticlePiv, 0);
			v1x = TFormedX() + x;
			v1y = TFormedY() + y;
			v1z = TFormedZ() + z;
			TFormVector(-sx, -sy, 0.0f, ParticlePiv, 0);
			v2x = TFormedX() + x;
			v2y = TFormedY() + y;
			v2z = TFormedZ() + z;
			TFormVector(sx, sy, 0.0f, ParticlePiv, 0);
			v3x = TFormedX() + x;
			v3y = TFormedY() + y;
			v3z = TFormedZ() + z;
			TFormVector(-sx, sy, 0.0f, ParticlePiv, 0);
			v4x = TFormedX() + x;
			v4y = TFormedY() + y;
			v4z = TFormedZ() + z;
			v1 = AddVertex(p->emitter->surf, v1x, v1y, v1z, 0.0f, 0.0f);
			v2 = AddVertex(p->emitter->surf, v2x, v2y, v2z, 1.0f, 0.0f);
			v3 = AddVertex(p->emitter->surf, v3x, v3y, v3z, 0.0f, 1.0f);
			v4 = AddVertex(p->emitter->surf, v4x, v4y, v4z, 1.0f, 1.0f);
			r = bbInt(float(p->emitter->tmp->r1) + float(p->emitter->tmp->r2 - p->emitter->tmp->r1) * float(p->age) / float(p->max_time));
			g = bbInt(float(p->emitter->tmp->g1) + float(p->emitter->tmp->g2 - p->emitter->tmp->g1) * float(p->age) / float(p->max_time));
			b = bbInt(float(p->emitter->tmp->b1) + float(p->emitter->tmp->b2 - p->emitter->tmp->b1) * float(p->age) / float(p->max_time));
			if (p->emitter->tmp->alpha_vel) {
				a = (1.0f - float(p->age) / float(p->max_time)) * p->emitter->tmp->alpha;
			} else {
				a = p->emitter->tmp->alpha;
			}
			VertexColor(p->emitter->surf, v1, float(r), float(g), float(b), a);
			VertexColor(p->emitter->surf, v2, float(r), float(g), float(b), a);
			VertexColor(p->emitter->surf, v3, float(r), float(g), float(b), a);
			VertexColor(p->emitter->surf, v4, float(r), float(g), float(b), a);
			for (i = 1; i <= p->emitter->tmp->Brightness; i++) {
				AddTriangle(p->emitter->surf, v1, v2, v3);
				AddTriangle(p->emitter->surf, v3, v2, v4);
			}
		}
	}
}
