// Machine-translated from UpdateEvents.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

void UpdateEvents() {
	Game &g = game(); // what the event handlers receive
	EventScratch s; // the locals that the update code uses, zeroed once per call as they were
	int &i = s.i; // the explosion tail uses these two as well
	bbRef<Particle> &p = s.p;
	std::string tempStr;
	CatchErrors("Uncaught (UpdateEvents)");
	int j = 0, k = 0;

	bbRef<Event> e;
	bbRef<SecurityCam> sc2;

	CurrStepSFX = 0;

	UpdateRooms();

	for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
		if (core::coverage::on()) {
			core::coverage::hit("event", e->EventName);
			if (e->room == PlayerRoom) core::coverage::hit("event_inroom", e->EventName);
		}
		const EventType *type = g.reg.events.find(e->EventName);
		EventFlow flow = EventFlow::Next; // an event with no update hook (gatea, roompj) does nothing here
		if (type != nullptr && type->update) {
			flow = type->update(e, g, s);
		}
		// StopAll is the Blitz Exit out of this loop (formerly goto bb_exit1): no CatchErrors, on to the explosion tail
		if (flow == EventFlow::StopAll) break;

		if (e != nullptr) {
			CatchErrors(Chr(34) + e->EventName + Chr(34) + " event");
		} else {
			CatchErrors("Deleted event");
		}
	}

	// This here is necessary because the 294 drinks with explosion effect didn't worked anymore - ENDSHN
	if (ExplosionTimer > 0.0f) {
		ExplosionTimer += FPSfactor;

		if (ExplosionTimer < 140.0f) {
			if (ExplosionTimer - FPSfactor < 5.0f) {
				ExplosionSFX = LoadSound_Strict("SFX\\Ending\\GateB\\Nuke1.ogg");
				PlaySound_Strict(ExplosionSFX);
				CameraShake = 10.0f;
				ExplosionTimer = 5.0f;
			}

			CameraShake = CurveValue(ExplosionTimer / 60.0f, CameraShake, 50.0f);
		} else {
			CameraShake = Min(ExplosionTimer / 20.0f, 20.0f);
			if (ExplosionTimer - FPSfactor < 140.0f) {
				BlinkTimer = 1.0f;
				ExplosionSFX = LoadSound_Strict("SFX\\Ending\\GateB\\Nuke2.ogg");
				PlaySound_Strict(ExplosionSFX);
				for (i = 0; i <= 10 + 10 * (ParticleAmount + 1); i++) {
					float tmp30 = Rnd(-0.5f, 0.5f);
					float tmp31 = Rnd(0.2f, 0.6f);
					float tmp32 = Rnd(0.2f, 1.5f);
					p = CreateParticle(EntityX(Collider) + Rnd(-0.5f, 0.5f), EntityY(Collider) - tmp32, EntityZ(Collider) + tmp30, 0, tmp31, 0.0f, 350);
					RotateEntity(p->pvt, -90.0f, 0.0f, 0.0f, 1);
					p->speed = Rnd(0.05f, 0.07f);
				}
			}
			LightFlash = Min((ExplosionTimer - 140.0f) / 10.0f, 5.0f);

			if (ExplosionTimer > 160.0f) KillTimer = Min(KillTimer, -0.1f);
			if (ExplosionTimer > 500.0f) ExplosionTimer = 0.0f;

			// a dirty workaround to prevent the collider from falling down into the facility once the nuke goes off,
			// causing the UpdateEvent function to be called again and crashing the game
			PositionEntity(Collider, EntityX(Collider), 200.0f, EntityZ(Collider));
		}
	}
}
