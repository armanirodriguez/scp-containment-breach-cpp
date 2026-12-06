#include "game.h"

float Update096ElevatorEvent(bbRef<Events> e, float EventState, bbRef<Doors> d, int elevatorobj) {
	float prevEventState = EventState;

	if (EventState < 0.0f) {
		EventState = 0.0f;
		prevEventState = 0.0f;
	}

	if (bbEq(d->openstate, 0.0f) && d->open == 0) {
		if (bbAbs(EntityX(Collider) - EntityX(elevatorobj, 1)) <= 280.0f * RoomScale + 0.015f * FPSfactor) {
			if (bbAbs(EntityZ(Collider) - EntityZ(elevatorobj, 1)) <= 280.0f * RoomScale + 0.015f * FPSfactor) {
				if (bbAbs(EntityY(Collider) - EntityY(elevatorobj, 1)) <= 280.0f * RoomScale + 0.015f * FPSfactor) {
					d->locked = 1;
					if (bbEq(EventState, 0.0f)) {
						TeleportEntity(Curr096->Collider, EntityX(d->frameobj), EntityY(d->frameobj) + 1.0f, EntityZ(d->frameobj), Curr096->CollRadius);
						PointEntity(Curr096->Collider, elevatorobj);
						RotateEntity(Curr096->Collider, 0.0f, EntityYaw(Curr096->Collider), 0.0f);
						MoveEntity(Curr096->Collider, 0.0f, 0.0f, -0.5f);
						ResetEntity(Curr096->Collider);
						Curr096->State = 6.0f;
						SetNPCFrame(Curr096, 0.0f);
						e->Sound = LoadSound_Strict("SFX\\SCP\\096\\ElevatorSlam.ogg");
						EventState += FPSfactor * 1.4f;
					}
				}
			}
		}
	}

	if (EventState > 0.0f) {
		if (bbEq(prevEventState, 0.0f)) {
			e->SoundCHN = PlaySound_Strict(e->Sound);
		}

		if (EventState > 70.0f * 1.9f && EventState < 140.0f + FPSfactor) {
			CameraShake = 7.0f;
		} else if (EventState > 70.0f * 4.2f && EventState < 70.0f * 4.25f + FPSfactor) {
			CameraShake = 1.0f;
		} else if (EventState > 70.0f * 5.9f && EventState < 70.0f * 5.95f + FPSfactor) {
			CameraShake = 1.0f;
		} else if (EventState > 70.0f * 7.25f && EventState < 70.0f * 7.3f + FPSfactor) {
			CameraShake = 1.0f;
			d->fastopen = 1;
			d->open = 1;
			Curr096->State = 4.0f;
			Curr096->LastSeen = 1;
		} else if (EventState > 70.0f * 8.1f && EventState < 70.0f * 8.15f + FPSfactor) {
			CameraShake = 1.0f;
		}

		if (EventState <= 70.0f * 8.1f) {
			d->openstate = Min(d->openstate, 20.0f);
		}
		EventState += FPSfactor * 1.4f;
	}
	return EventState;
}
