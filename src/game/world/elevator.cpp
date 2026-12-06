#include "game.h"

float UpdateElevators(float State, bbRef<Doors> door1, bbRef<Doors> door2, int room1, int room2, bbRef<Events> event, int ignorerotation) {
	float x = 0.0f, z = 0.0f;
	int sound = 0;
	float dist = 0.0f, dir = 0.0f;
	bbRef<NPCs> n;
	bbRef<Items> it;

	door1->IsElevatorDoor = 1;
	door2->IsElevatorDoor = 1;
	if (door1->open == 1 && door2->open == 0 && bbEq(door1->openstate, 180.0f)) {
		State = -1.0f;
		door1->locked = 0;
		if (int(ClosestButton == door2->buttons[0] || ClosestButton == door2->buttons[1]) & MouseHit1) {
			UseDoor(door1, 0);
		}
	} else if (door2->open == 1 && door1->open == 0 && bbEq(door2->openstate, 180.0f)) {
		State = 1.0f;
		door2->locked = 0;
		if (int(ClosestButton == door1->buttons[0] || ClosestButton == door1->buttons[1]) & MouseHit1) {
			UseDoor(door2, 0);
		}
	} else if (bbAbs(door1->openstate - door2->openstate) < 0.2f) {
		door1->IsElevatorDoor = 2;
		door2->IsElevatorDoor = 2;
	}

	door1->locked = 1;
	door2->locked = 1;
	if (door1->open) {
		door1->IsElevatorDoor = 3;
		if (bbAbs(EntityX(Collider) - EntityX(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
			if (bbAbs(EntityZ(Collider) - EntityZ(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
				if (bbAbs(EntityY(Collider) - EntityY(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
					door1->locked = 0;
					door1->IsElevatorDoor = 1;
				}
			}
		}
	}
	if (door2->open) {
		door2->IsElevatorDoor = 3;
		if (bbAbs(EntityX(Collider) - EntityX(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
			if (bbAbs(EntityZ(Collider) - EntityZ(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
				if (bbAbs(EntityY(Collider) - EntityY(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
					door2->locked = 0;
					door2->IsElevatorDoor = 1;
				}
			}
		}
	}

	int inside = 0;

	if (door1->open == 0 && door2->open == 0) {
		door1->locked = 1;
		door2->locked = 1;
		if (bbEq(door1->openstate, 0.0f) && bbEq(door2->openstate, 0.0f)) {
			if (State < 0.0f) {
				State -= FPSfactor;
				if (bbAbs(EntityX(Collider) - EntityX(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
					if (bbAbs(EntityZ(Collider) - EntityZ(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
						if (bbAbs(EntityY(Collider) - EntityY(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
							inside = 1;

							if (event->SoundCHN == 0) {
								event->SoundCHN = PlaySound_Strict(ElevatorMoveSFX);
							} else {
								if (!ChannelPlaying(event->SoundCHN)) event->SoundCHN = PlaySound_Strict(ElevatorMoveSFX);
							}

							CameraShake = Sin(bbAbs(State) / 3.0f) * 0.3f;
						}
					}
				}

				if (State < -500.0f) {
					door1->locked = 1;
					door2->locked = 0;
					State = 0.0f;

					if (inside) {
						if (!ignorerotation) {
							dist = Distance(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(room1, 1), EntityZ(room1, 1));
							dir = point_direction(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(room1, 1), EntityZ(room1, 1));
							dir = dir + EntityYaw(room2, 1) - EntityYaw(room1, 1);
							dir = WrapAngle(dir);
							x = Max(Min(Cos(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
							z = Max(Min(Sin(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
							RotateEntity(Collider, EntityPitch(Collider, 1), EntityYaw(room2, 1) + angleDist(EntityYaw(Collider, 1), EntityYaw(room1, 1)), EntityRoll(Collider, 1), 1);
						} else {
							x = Max(Min(EntityX(Collider) - EntityX(room1, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
							z = Max(Min(EntityZ(Collider) - EntityZ(room1, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
						}

						TeleportEntity(Collider, EntityX(room2, 1) + x, 0.1f * FPSfactor + EntityY(room2, 1) + (EntityY(Collider) - EntityY(room1, 1)), EntityZ(room2, 1) + z, 0.3f, 1);
						UpdateDoorsTimer = 0.0f;
						DropSpeed = 0.0f;
						UpdateDoors();
						UpdateRooms();

						sound = Rand(0, 2);
						door2->SoundCHN = PlaySound_Strict(OpenDoorSFX(3, sound));
					}

					for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
						if (bbAbs(EntityX(n->Collider) - EntityX(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
							if (bbAbs(EntityZ(n->Collider) - EntityZ(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
								if (bbAbs(EntityY(n->Collider) - EntityY(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
									if (!ignorerotation) {
										dist = Distance(EntityX(n->Collider, 1), EntityZ(n->Collider, 1), EntityX(room1, 1), EntityZ(room1, 1));
										dir = point_direction(EntityX(n->Collider, 1), EntityZ(n->Collider, 1), EntityX(room1, 1), EntityZ(room1, 1));
										dir = dir + EntityYaw(room2, 1) - EntityYaw(room1, 1);
										dir = WrapAngle(dir);
										x = Max(Min(Cos(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										z = Max(Min(Sin(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										RotateEntity(n->Collider, EntityPitch(n->Collider, 1), EntityYaw(room2, 1) + angleDist(EntityYaw(n->Collider, 1), EntityYaw(room1, 1)), EntityRoll(n->Collider, 1), 1);
									} else {
										x = Max(Min(EntityX(n->Collider) - EntityX(room1, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										z = Max(Min(EntityZ(n->Collider) - EntityZ(room1, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
									}

									TeleportEntity(n->Collider, EntityX(room2, 1) + x, 0.1f * FPSfactor + EntityY(room2, 1) + (EntityY(n->Collider) - EntityY(room1, 1)), EntityZ(room2, 1) + z, n->CollRadius, 1);
									if (n == Curr173) {
										Curr173->IdleTimer = 10.0f;
									}
								}
							}
						}
					}
					for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
						if (bbAbs(EntityX(it->collider) - EntityX(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
							if (bbAbs(EntityZ(it->collider) - EntityZ(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
								if (bbAbs(EntityY(it->collider) - EntityY(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
									if (!ignorerotation) {
										dist = Distance(EntityX(it->collider, 1), EntityZ(it->collider, 1), EntityX(room1, 1), EntityZ(room1, 1));
										dir = point_direction(EntityX(it->collider, 1), EntityZ(it->collider, 1), EntityX(room1, 1), EntityZ(room1, 1));
										dir = dir + EntityYaw(room2, 1) - EntityYaw(room1, 1);
										dir = WrapAngle(dir);
										x = Max(Min(Cos(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										z = Max(Min(Sin(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										RotateEntity(it->collider, EntityPitch(it->collider, 1), EntityYaw(room2, 1) + angleDist(EntityYaw(it->collider, 1), EntityYaw(room1, 1)), EntityRoll(it->collider, 1), 1);
									} else {
										x = Max(Min(EntityX(it->collider) - EntityX(room1, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										z = Max(Min(EntityZ(it->collider) - EntityZ(room1, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
									}

									TeleportEntity(it->collider, EntityX(room2, 1) + x, 0.1f * FPSfactor + EntityY(room2, 1) + (EntityY(it->collider) - EntityY(room1, 1)), EntityZ(room2, 1) + z, 0.01f, 1);
								}
							}
						}
					}

					UseDoor(door2, 0, !inside);
					door1->open = 0;

					PlaySound2(ElevatorBeepSFX, Camera, room1, 4.0f);
				}
			} else {
				State += FPSfactor;
				if (bbAbs(EntityX(Collider) - EntityX(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
					if (bbAbs(EntityZ(Collider) - EntityZ(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
						if (bbAbs(EntityY(Collider) - EntityY(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
							inside = 1;

							if (event->SoundCHN == 0) {
								event->SoundCHN = PlaySound_Strict(ElevatorMoveSFX);
							} else {
								if (!ChannelPlaying(event->SoundCHN)) event->SoundCHN = PlaySound_Strict(ElevatorMoveSFX);
							}

							CameraShake = Sin(bbAbs(State) / 3.0f) * 0.3f;
						}
					}
				}

				if (State > 500.0f) {
					door1->locked = 0;
					door2->locked = 1;
					State = 0.0f;

					if (inside) {
						if (!ignorerotation) {
							dist = Distance(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(room2, 1), EntityZ(room2, 1));
							dir = point_direction(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(room2, 1), EntityZ(room2, 1));
							dir = dir + EntityYaw(room1, 1) - EntityYaw(room2, 1);
							x = Max(Min(Cos(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
							z = Max(Min(Sin(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
							RotateEntity(Collider, EntityPitch(Collider, 1), EntityYaw(room1, 1) + angleDist(EntityYaw(Collider, 1), EntityYaw(room2, 1)), EntityRoll(Collider, 1), 1);
						} else {
							x = Max(Min(EntityX(Collider) - EntityX(room2, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
							z = Max(Min(EntityZ(Collider) - EntityZ(room2, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
						}

						TeleportEntity(Collider, EntityX(room1, 1) + x, 0.1f * FPSfactor + EntityY(room1, 1) + (EntityY(Collider) - EntityY(room2, 1)), EntityZ(room1, 1) + z, 0.3f, 1);
						UpdateDoorsTimer = 0.0f;
						DropSpeed = 0.0f;
						UpdateDoors();
						UpdateRooms();

						sound = Rand(0, 2);
						door1->SoundCHN = PlaySound_Strict(OpenDoorSFX(3, sound));
					}

					for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
						if (bbAbs(EntityX(n->Collider) - EntityX(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
							if (bbAbs(EntityZ(n->Collider) - EntityZ(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
								if (bbAbs(EntityY(n->Collider) - EntityY(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
									if (!ignorerotation) {
										dist = Distance(EntityX(n->Collider, 1), EntityZ(n->Collider, 1), EntityX(room2, 1), EntityZ(room2, 1));
										dir = point_direction(EntityX(n->Collider, 1), EntityZ(n->Collider, 1), EntityX(room2, 1), EntityZ(room2, 1));
										dir = dir + EntityYaw(room1, 1) - EntityYaw(room2, 1);
										x = Max(Min(Cos(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										z = Max(Min(Sin(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										RotateEntity(n->Collider, EntityPitch(n->Collider, 1), EntityYaw(room1, 1) + angleDist(EntityYaw(n->Collider, 1), EntityYaw(room2, 1)), EntityRoll(n->Collider, 1), 1);
									} else {
										x = Max(Min(EntityX(n->Collider) - EntityX(room2, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										z = Max(Min(EntityZ(n->Collider) - EntityZ(room2, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
									}

									TeleportEntity(n->Collider, EntityX(room1, 1) + x, 0.1f * FPSfactor + EntityY(room1, 1) + (EntityY(n->Collider) - EntityY(room2, 1)), EntityZ(room1, 1) + z, n->CollRadius, 1);
									if (n == Curr173) {
										Curr173->IdleTimer = 10.0f;
									}
								}
							}
						}
					}
					for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
						if (bbAbs(EntityX(it->collider) - EntityX(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
							if (bbAbs(EntityZ(it->collider) - EntityZ(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
								if (bbAbs(EntityY(it->collider) - EntityY(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
									if (!ignorerotation) {
										dist = Distance(EntityX(it->collider, 1), EntityZ(it->collider, 1), EntityX(room2, 1), EntityZ(room2, 1));
										dir = point_direction(EntityX(it->collider, 1), EntityZ(it->collider, 1), EntityX(room2, 1), EntityZ(room2, 1));
										dir = dir + EntityYaw(room1, 1) - EntityYaw(room2, 1);
										x = Max(Min(Cos(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										z = Max(Min(Sin(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										RotateEntity(it->collider, EntityPitch(it->collider, 1), EntityYaw(room1, 1) + angleDist(EntityYaw(it->collider, 1), EntityYaw(room2, 1)), EntityRoll(it->collider, 1), 1);
									} else {
										x = Max(Min(EntityX(it->collider) - EntityX(room2, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										z = Max(Min(EntityZ(it->collider) - EntityZ(room2, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
									}

									TeleportEntity(it->collider, EntityX(room1, 1) + x, 0.1f * FPSfactor + EntityY(room1, 1) + (EntityY(it->collider) - EntityY(room2, 1)), EntityZ(room1, 1) + z, 0.01f, 1);
								}
							}
						}
					}

					UseDoor(door1, 0, !inside);
					door2->open = 0;

					PlaySound2(ElevatorBeepSFX, Camera, room2, 4.0f);
				}
			}
		}
	}

	return State;
}

bbRef<ElevatorObj> AssignElevatorObj(int obj, bbRef<Doors> door, int in_facility) {
	bbRef<ElevatorObj> eo = bbNew<ElevatorObj>();

	eo->obj = obj;
	eo->door = door;
	eo->InFacility = in_facility;

	return eo;
}

void DeleteElevatorObjects() {
	bbDeleteEach<ElevatorObj>();
}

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
