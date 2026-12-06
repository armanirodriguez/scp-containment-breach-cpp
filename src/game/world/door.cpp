#include "game.h"

bbRef<Doors> CreateDoor(int lvl, float x, float y, float z, float angle, bbRef<Rooms> room, int dopen, int big, int keycard, std::string code, int useCollisionMesh) {
	bbRef<Doors> d;
	int parent = 0, i = 0;
	if (room != nullptr) parent = room->obj;

	bbRef<Doors> d2;

	d = bbNew<Doors>();
	if (big == 1) {
		d->obj = CopyEntity(BigDoorOBJ(0));
		ScaleEntity(d->obj, 55.0f * RoomScale, 55.0f * RoomScale, 55.0f * RoomScale);
		d->obj2 = CopyEntity(BigDoorOBJ(1));
		ScaleEntity(d->obj2, 55.0f * RoomScale, 55.0f * RoomScale, 55.0f * RoomScale);

		d->frameobj = CopyEntity(DoorColl); // CopyMesh
		ScaleEntity(d->frameobj, RoomScale, RoomScale, RoomScale);
		EntityType(d->frameobj, HIT_MAP);
		EntityAlpha(d->frameobj, 0.0f);
	} else if (big == 2) {
		d->obj = CopyEntity(HeavyDoorObj(0));
		ScaleEntity(d->obj, RoomScale, RoomScale, RoomScale);
		d->obj2 = CopyEntity(HeavyDoorObj(1));
		ScaleEntity(d->obj2, RoomScale, RoomScale, RoomScale);

		d->frameobj = CopyEntity(DoorFrameOBJ);
	} else if (big == 3) {
		for (d2 = bbFirst<Doors>(); d2 != nullptr; d2 = bbAfter(d2)) {
			if (d2 != d && d2->dir == 3) {
				d->obj = CopyEntity(d2->obj);
				d->obj2 = CopyEntity(d2->obj2);
				ScaleEntity(d->obj, RoomScale, RoomScale, RoomScale);
				ScaleEntity(d->obj2, RoomScale, RoomScale, RoomScale);
				break;
			}
		}
		if (d->obj == 0) {
			d->obj = LoadMesh_Strict("GFX\\map\\elevatordoor.b3d");
			d->obj2 = CopyEntity(d->obj);
			ScaleEntity(d->obj, RoomScale, RoomScale, RoomScale);
			ScaleEntity(d->obj2, RoomScale, RoomScale, RoomScale);
		}
		d->frameobj = CopyEntity(DoorFrameOBJ);
	} else {
		d->obj = CopyEntity(DoorOBJ);
		ScaleEntity(d->obj, 204.0f * RoomScale / MeshWidth(d->obj), 312.0f * RoomScale / MeshHeight(d->obj), 16.0f * RoomScale / MeshDepth(d->obj));

		d->frameobj = CopyEntity(DoorFrameOBJ);
		d->obj2 = CopyEntity(DoorOBJ);

		ScaleEntity(d->obj2, 204.0f * RoomScale / MeshWidth(d->obj), 312.0f * RoomScale / MeshHeight(d->obj), 16.0f * RoomScale / MeshDepth(d->obj));
		// entityType d\obj2, HIT_MAP
	}

	// scaleentity(d\obj, 0.1, 0.1, 0.1)
	PositionEntity(d->frameobj, x, y, z);
	ScaleEntity(d->frameobj, 8.0f / 2048.0f, 8.0f / 2048.0f, 8.0f / 2048.0f);
	EntityPickMode(d->frameobj, 2);
	EntityType(d->obj, HIT_MAP);
	EntityType(d->obj2, HIT_MAP);

	d->ID = DoorTempID;
	DoorTempID++;

	d->KeyCard = keycard;
	d->Code = code;

	d->Level = lvl;
	d->LevelDest = 66;

	for (i = 0; i <= 1; i++) {
		if (code != "") {
			d->buttons[i] = CopyEntity(ButtonCodeOBJ);
			EntityFX(d->buttons[i], 1);
		} else {
			if (keycard > 0) {
				d->buttons[i] = CopyEntity(ButtonKeyOBJ);
			} else if (keycard < 0) {
				d->buttons[i] = CopyEntity(ButtonScannerOBJ);
			} else {
				d->buttons[i] = CopyEntity(ButtonOBJ);
			}
		}

		ScaleEntity(d->buttons[i], 0.03f, 0.03f, 0.03f);
	}

	if (big == 1) {
		PositionEntity(d->buttons[0], x - 432.0f * RoomScale, y + 0.7f, z + 192.0f * RoomScale);
		PositionEntity(d->buttons[1], x + 432.0f * RoomScale, y + 0.7f, z - 192.0f * RoomScale);
		RotateEntity(d->buttons[0], 0.0f, 90.0f, 0.0f);
		RotateEntity(d->buttons[1], 0.0f, 270.0f, 0.0f);
	} else {
		PositionEntity(d->buttons[0], x + 0.6f, y + 0.7f, z - 0.1f);
		PositionEntity(d->buttons[1], x - 0.6f, y + 0.7f, z + 0.1f);
		RotateEntity(d->buttons[1], 0.0f, 180.0f, 0.0f);
	}
	EntityParent(d->buttons[0], d->frameobj);
	EntityParent(d->buttons[1], d->frameobj);
	EntityPickMode(d->buttons[0], 2);
	EntityPickMode(d->buttons[1], 2);

	PositionEntity(d->obj, x, y, z);

	RotateEntity(d->obj, 0.0f, angle, 0.0f);
	RotateEntity(d->frameobj, 0.0f, angle, 0.0f);

	if (d->obj2 != 0) {
		PositionEntity(d->obj2, x, y, z);
		if (big == 1) {
			RotateEntity(d->obj2, 0.0f, angle, 0.0f);
		} else {
			RotateEntity(d->obj2, 0.0f, angle + 180.0f, 0.0f);
		}
		EntityParent(d->obj2, parent);
	}

	EntityParent(d->frameobj, parent);
	EntityParent(d->obj, parent);

	d->angle = bbInt(angle);
	d->open = dopen;

	EntityPickMode(d->obj, 2);
	if (d->obj2 != 0) {
		EntityPickMode(d->obj2, 2);
	}

	EntityPickMode(d->frameobj, 2);

	if (d->open & int(big == 0) & int(Rand(8) == 1)) d->AutoClose = 1;
	d->dir = big;
	d->room = room;

	d->MTFClose = 1;

	if (useCollisionMesh) {
		for (d2 = bbFirst<Doors>(); d2 != nullptr; d2 = bbAfter(d2)) {
			if (d2 != d) {
				if (d2->DoorHitOBJ != 0) {
					d->DoorHitOBJ = CopyEntity(d2->DoorHitOBJ, d->frameobj);
					EntityAlpha(d->DoorHitOBJ, 0.0f);
					EntityFX(d->DoorHitOBJ, 1);
					EntityType(d->DoorHitOBJ, HIT_MAP);
					EntityColor(d->DoorHitOBJ, 255.0f, 0.0f, 0.0f);
					HideEntity(d->DoorHitOBJ);
					break;
				}
			}
		}
		if (d->DoorHitOBJ == 0) {
			d->DoorHitOBJ = LoadMesh_Strict("GFX\\doorhit.b3d", d->frameobj);
			EntityAlpha(d->DoorHitOBJ, 0.0f);
			EntityFX(d->DoorHitOBJ, 1);
			EntityType(d->DoorHitOBJ, HIT_MAP);
			EntityColor(d->DoorHitOBJ, 255.0f, 0.0f, 0.0f);
			HideEntity(d->DoorHitOBJ);
		}
	}

	return d;
}

int CreateButton(float x, float y, float z, float pitch, float yaw, float roll) {
	int obj = CopyEntity(ButtonOBJ);

	ScaleEntity(obj, 0.03f, 0.03f, 0.03f);

	PositionEntity(obj, x, y, z);
	RotateEntity(obj, pitch, yaw, roll);

	EntityPickMode(obj, 2);

	return obj;
}

void UpdateDoors() {
	int sound = 0;

	int i = 0;
	bbRef<Doors> d;
	float x = 0.0f, z = 0.0f, dist = 0.0f;
	if (UpdateDoorsTimer <= 0.0f) {
		for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
			float xdist = bbAbs(EntityX(Collider) - EntityX(d->obj, 1));
			float zdist = bbAbs(EntityZ(Collider) - EntityZ(d->obj, 1));

			d->dist = xdist + zdist;

			if (d->dist > HideDistance * 2.0f) {
				if (d->obj != 0) HideEntity(d->obj);
				if (d->frameobj != 0) HideEntity(d->frameobj);
				if (d->obj2 != 0) HideEntity(d->obj2);
				if (d->buttons[0] != 0) HideEntity(d->buttons[0]);
				if (d->buttons[1] != 0) HideEntity(d->buttons[1]);
			} else {
				if (d->obj != 0) ShowEntity(d->obj);
				if (d->frameobj != 0) ShowEntity(d->frameobj);
				if (d->obj2 != 0) ShowEntity(d->obj2);
				if (d->buttons[0] != 0) ShowEntity(d->buttons[0]);
				if (d->buttons[1] != 0) ShowEntity(d->buttons[1]);
			}

			if (PlayerRoom->RoomTemplate->Name == "room2sl") {
				if (ValidRoom2slCamRoom(d->room)) {
					if (d->obj != 0) ShowEntity(d->obj);
					if (d->frameobj != 0) ShowEntity(d->frameobj);
					if (d->obj2 != 0) ShowEntity(d->obj2);
					if (d->buttons[0] != 0) ShowEntity(d->buttons[0]);
					if (d->buttons[1] != 0) ShowEntity(d->buttons[1]);
				}
			}
		}

		UpdateDoorsTimer = 30.0f;
	} else {
		UpdateDoorsTimer = Max(UpdateDoorsTimer - FPSfactor, 0.0f);
	}

	ClosestButton = 0;
	ClosestDoor = nullptr;

	for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
		if (d->dist < HideDistance * 2.0f || d->IsElevatorDoor > 0) { // Make elevator doors update everytime because if not, this can cause a bug where the elevators suddenly won't work, most noticeable in room2tunnel - ENDSHN

			if ((d->openstate >= 180.0f || d->openstate <= 0.0f) && GrabbedEntity == 0) {
				for (i = 0; i <= 1; i++) {
					if (d->buttons[i] != 0) {
						if (bbAbs(EntityX(Collider) - EntityX(d->buttons[i], 1)) < 1.0f) {
							if (bbAbs(EntityZ(Collider) - EntityZ(d->buttons[i], 1)) < 1.0f) {
								dist = Distance(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(d->buttons[i], 1), EntityZ(d->buttons[i], 1)); // entityDistance(collider, d\buttons[i])
								if (dist < 0.7f) {
									int temp = CreatePivot();
									PositionEntity(temp, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
									PointEntity(temp, d->buttons[i]);

									if (EntityPick(temp, 0.6f) == d->buttons[i]) {
										if (ClosestButton == 0) {
											ClosestButton = d->buttons[i];
											ClosestDoor = d;
										} else {
											if (dist < EntityDistance(Collider, ClosestButton)) {
												ClosestButton = d->buttons[i];
												ClosestDoor = d;
											}
										}
									}

									FreeEntity(temp);
								}
							}
						}
					}
				}
			}

			if (d->open) {
				if (d->openstate < 180.0f) {
					switch (d->dir) {
						case 0: {
							d->openstate = Min(180.0f, d->openstate + FPSfactor * 2.0f * float(d->fastopen + 1));
							MoveEntity(d->obj, Sin(d->openstate) * float(d->fastopen * 2 + 1) * FPSfactor / 80.0f, 0.0f, 0.0f);
							if (d->obj2 != 0) MoveEntity(d->obj2, Sin(d->openstate) * float(d->fastopen + 1) * FPSfactor / 80.0f, 0.0f, 0.0f);
							break;
						}
						case 1: {
							d->openstate = Min(180.0f, d->openstate + FPSfactor * 0.8f);
							MoveEntity(d->obj, Sin(d->openstate) * FPSfactor / 180.0f, 0.0f, 0.0f);
							if (d->obj2 != 0) MoveEntity(d->obj2, -Sin(d->openstate) * FPSfactor / 180.0f, 0.0f, 0.0f);
							break;
						}
						case 2: {
							d->openstate = Min(180.0f, d->openstate + FPSfactor * 2.0f * float(d->fastopen + 1));
							MoveEntity(d->obj, Sin(d->openstate) * float(d->fastopen + 1) * FPSfactor / 85.0f, 0.0f, 0.0f);
							if (d->obj2 != 0) MoveEntity(d->obj2, Sin(d->openstate) * float(d->fastopen * 2 + 1) * FPSfactor / 120.0f, 0.0f, 0.0f);
							break;
						}
						case 3: {
							d->openstate = Min(180.0f, d->openstate + FPSfactor * 2.0f * float(d->fastopen + 1));
							MoveEntity(d->obj, Sin(d->openstate) * float(d->fastopen * 2 + 1) * FPSfactor / 162.0f, 0.0f, 0.0f);
							if (d->obj2 != 0) MoveEntity(d->obj2, Sin(d->openstate) * float(d->fastopen * 2 + 1) * FPSfactor / 162.0f, 0.0f, 0.0f);
							break;
						}
						case 4: { // Used for 914 only
							d->openstate = Min(180.0f, d->openstate + FPSfactor * 1.4f);
							MoveEntity(d->obj, Sin(d->openstate) * FPSfactor / 114.0f, 0.0f, 0.0f);
							break;
						}
					}
				} else {
					d->fastopen = 0;
					ResetEntity(d->obj);
					if (d->obj2 != 0) ResetEntity(d->obj2);
					if (d->timerstate > 0.0f) {
						d->timerstate = Max(0.0f, d->timerstate - FPSfactor);
						if (d->timerstate + FPSfactor > 110.0f && d->timerstate <= 110.0f) d->SoundCHN = PlaySound2(CautionSFX, Camera, d->obj);
						// If d\timerstate = 0 Then d\open = (Not d\open) : PlaySound2(CloseDoorSFX(Min(d\dir,1),Rand(0, 2)), Camera, d\obj)
						if (d->dir == 1) {
							sound = Rand(0, 1);
						} else {
							sound = Rand(0, 2);
						}
						if (bbEq(d->timerstate, 0.0f)) {
							d->open = !d->open;
							d->SoundCHN = PlaySound2(CloseDoorSFX(d->dir, sound), Camera, d->obj);
						}
					}
					if (d->AutoClose & int(RemoteDoorOn == 1)) {
						if (EntityDistance(Camera, d->obj) < 2.1f) {
							if (!Wearing714) PlaySound_Strict(HorrorSFX(7));
							d->open = 0;
							d->SoundCHN = PlaySound2(CloseDoorSFX(bbInt(Min(float(d->dir), 1.0f)), Rand(0, 2)), Camera, d->obj);
							d->AutoClose = 0;
						}
					}
				}
			} else {
				if (d->openstate > 0.0f) {
					switch (d->dir) {
						case 0: {
							d->openstate = Max(0.0f, d->openstate - FPSfactor * 2.0f * float(d->fastopen + 1));
							MoveEntity(d->obj, Sin(d->openstate) * -FPSfactor * float(d->fastopen + 1) / 80.0f, 0.0f, 0.0f);
							if (d->obj2 != 0) MoveEntity(d->obj2, Sin(d->openstate) * float(d->fastopen + 1) * -FPSfactor / 80.0f, 0.0f, 0.0f);
							break;
						}
						case 1: {
							d->openstate = Max(0.0f, d->openstate - FPSfactor * 0.8f);
							MoveEntity(d->obj, Sin(d->openstate) * -FPSfactor / 180.0f, 0.0f, 0.0f);
							if (d->obj2 != 0) MoveEntity(d->obj2, Sin(d->openstate) * FPSfactor / 180.0f, 0.0f, 0.0f);
							if (d->openstate < 15.0f && d->openstate + FPSfactor >= 15.0f) {
								if (ParticleAmount == 2) {
									for (i = 0; i <= Rand(75, 99); i++) {
										int pvt = CreatePivot();
										float tmp = Rnd(0.0f, 1.2f);
										float tmp2 = Rnd(-0.2f, 0.2f);
										PositionEntity(pvt, EntityX(d->frameobj, 1) + Rnd(-0.2f, 0.2f), EntityY(d->frameobj, 1) + tmp, EntityZ(d->frameobj, 1) + tmp2);
										RotateEntity(pvt, 0.0f, Rnd(360.0f), 0.0f);

										bbRef<Particles> p = CreateParticle(EntityX(pvt), EntityY(pvt), EntityZ(pvt), 2, 0.002f, 0.0f, 300);
										p->speed = 0.005f;
										float tmp3 = Rnd(360.0f);
										RotateEntity(p->pvt, Rnd(-20.0f, 20.0f), tmp3, 0.0f);

										p->SizeChange = -1e-05f;
										p->size = 0.01f;
										ScaleSprite(p->obj, p->size, p->size);

										p->Achange = -0.01f;

										EntityOrder(p->obj, -1);

										FreeEntity(pvt);
									}
								}
							}
							break;
						}
						case 2: {
							d->openstate = Max(0.0f, d->openstate - FPSfactor * 2.0f * float(d->fastopen + 1));
							MoveEntity(d->obj, Sin(d->openstate) * -FPSfactor * float(d->fastopen + 1) / 85.0f, 0.0f, 0.0f);
							if (d->obj2 != 0) MoveEntity(d->obj2, Sin(d->openstate) * float(d->fastopen + 1) * -FPSfactor / 120.0f, 0.0f, 0.0f);
							break;
						}
						case 3: {
							d->openstate = Max(0.0f, d->openstate - FPSfactor * 2.0f * float(d->fastopen + 1));
							MoveEntity(d->obj, Sin(d->openstate) * -FPSfactor * float(d->fastopen + 1) / 162.0f, 0.0f, 0.0f);
							if (d->obj2 != 0) MoveEntity(d->obj2, Sin(d->openstate) * float(d->fastopen + 1) * -FPSfactor / 162.0f, 0.0f, 0.0f);
							break;
						}
						case 4: { // Used for 914 only
							d->openstate = Min(180.0f, d->openstate - FPSfactor * 1.4f);
							MoveEntity(d->obj, Sin(d->openstate) * -FPSfactor / 114.0f, 0.0f, 0.0f);
							break;
						}
					}

					// d->angle is the angle given to CreateDoor, before the room was turned: use the frame's world yaw
					float doorYaw = WrapAngle(EntityYaw(d->frameobj, 1));
					if (std::fmod(doorYaw + 45.0f, 180.0f) < 90.0f) { // the door spans x (yaw about 0 or 180): push along z
						if (bbAbs(EntityZ(d->frameobj, 1) - EntityZ(Collider)) < 0.15f) {
							if (bbAbs(EntityX(d->frameobj, 1) - EntityX(Collider)) < 0.7f * float(d->dir * 2 + 1)) {
								z = CurveValue(EntityZ(d->frameobj, 1) + 0.15f * bbSgn(EntityZ(Collider) - EntityZ(d->frameobj, 1)), EntityZ(Collider), 5.0f);
								PositionEntity(Collider, EntityX(Collider), EntityY(Collider), z);
							}
						}
					} else {
						if (bbAbs(EntityX(d->frameobj, 1) - EntityX(Collider)) < 0.15f) {
							if (bbAbs(EntityZ(d->frameobj, 1) - EntityZ(Collider)) < 0.7f * float(d->dir * 2 + 1)) {
								x = CurveValue(EntityX(d->frameobj, 1) + 0.15f * bbSgn(EntityX(Collider) - EntityX(d->frameobj, 1)), EntityX(Collider), 5.0f);
								PositionEntity(Collider, x, EntityY(Collider), EntityZ(Collider));
							}
						}
					}

					if (d->DoorHitOBJ != 0) {
						ShowEntity(d->DoorHitOBJ);
					}
				} else {
					d->fastopen = 0;
					PositionEntity(d->obj, EntityX(d->frameobj, 1), EntityY(d->frameobj, 1), EntityZ(d->frameobj, 1));
					if (d->obj2 != 0) PositionEntity(d->obj2, EntityX(d->frameobj, 1), EntityY(d->frameobj, 1), EntityZ(d->frameobj, 1));
					if (d->obj2 != 0 && d->dir == 0) {
						MoveEntity(d->obj, 0.0f, 0.0f, 8.0f * RoomScale);
						MoveEntity(d->obj2, 0.0f, 0.0f, 8.0f * RoomScale);
					}
					if (d->DoorHitOBJ != 0) {
						HideEntity(d->DoorHitOBJ);
					}
				}
			}
		}
		UpdateSoundOrigin(d->SoundCHN, Camera, d->frameobj);

		if (d->DoorHitOBJ != 0) {
			if (DebugHUD) {
				EntityAlpha(d->DoorHitOBJ, 0.5f);
			} else {
				EntityAlpha(d->DoorHitOBJ, 0.0f);
			}
		}
	}
}

void UseDoor(bbRef<Doors> d, int showmsg, int playsfx) {
	int temp = 0;
	if (d->KeyCard > 0) {
		if (SelectedItem == nullptr) {
			if (showmsg == 1) {
				if ((Instr(Msg, "The keycard") == 0) & (Instr(Msg, "A keycard with") == 0) || MsgTimer < 210.0f) {
					Msg = "A keycard is required to operate this door.";
					MsgTimer = 490.0f;
				}
			}
			return;
		} else {
			if (SelectedItem->itemtemplate->tempname == "key1") {
				temp = 1;
			} else if (SelectedItem->itemtemplate->tempname == "key2") {
				temp = 2;
			} else if (SelectedItem->itemtemplate->tempname == "key3") {
				temp = 3;
			} else if (SelectedItem->itemtemplate->tempname == "key4") {
				temp = 4;
			} else if (SelectedItem->itemtemplate->tempname == "key5") {
				temp = 5;
			} else if (SelectedItem->itemtemplate->tempname == "key6") {
				temp = 6;
			} else {
				temp = -1;
			}

			if (temp == -1) {
				if (showmsg == 1) {
					if ((Instr(Msg, "The keycard") == 0) & (Instr(Msg, "A keycard with") == 0) || MsgTimer < 210.0f) {
						Msg = "A keycard is required to operate this door.";
						MsgTimer = 490.0f;
					}
				}
				return;
			} else if (temp >= d->KeyCard) {
				SelectedItem = nullptr;
				if (showmsg == 1) {
					if (d->locked) {
						PlaySound_Strict(KeyCardSFX2);
						Msg = "The keycard was inserted into the slot but nothing happened.";
						MsgTimer = 490.0f;
						return;
					} else {
						PlaySound_Strict(KeyCardSFX1);
						Msg = "The keycard was inserted into the slot.";
						MsgTimer = 490.0f;
					}
				}
			} else {
				SelectedItem = nullptr;
				if (showmsg == 1) {
					PlaySound_Strict(KeyCardSFX2);
					if (d->locked) {
						Msg = "The keycard was inserted into the slot but nothing happened.";
					} else {
						Msg = "A keycard with security clearance " + bbStr(d->KeyCard) + " or higher is required to operate this door.";
					}
					MsgTimer = 490.0f;
				}
				return;
			}
		}
	} else if (d->KeyCard < 0) {
		// I can't find any way to produce short circuited boolean expressions so work around this by using a temporary variable - risingstar64
		if (SelectedItem != nullptr) {
			temp = (SelectedItem->itemtemplate->tempname == "hand" && d->KeyCard == -1) || (SelectedItem->itemtemplate->tempname == "hand2" && d->KeyCard == -2);
		}
		SelectedItem = nullptr;
		if (temp != 0) {
			PlaySound_Strict(ScannerSFX1);
			if (Instr(Msg, "You placed your") == 0 || MsgTimer < 210.0f) {
				Msg = "You place the palm of the hand onto the scanner. The scanner reads: " + Chr(34) + "DNA verified. Access granted." + Chr(34);
			}
			MsgTimer = 700.0f;
		} else {
			if (showmsg == 1) {
				PlaySound_Strict(ScannerSFX2);
				Msg = "You placed your palm onto the scanner. The scanner reads: " + Chr(34) + "DNA does not match known sample. Access denied." + Chr(34);
				MsgTimer = 700.0f;
			}
			return;
		}
	} else {
		if (d->locked) {
			if (showmsg == 1) {
				if (!(d->IsElevatorDoor > 0)) {
					PlaySound_Strict(ButtonSFX2);
					if (PlayerRoom->RoomTemplate->Name != "room2elevator") {
						if (d->open) {
							Msg = "You pushed the button but nothing happened.";
						} else {
							Msg = "The door appears to be locked.";
						}
					} else {
						Msg = "The elevator appears to be broken.";
					}
					MsgTimer = 350.0f;
				} else {
					if (d->IsElevatorDoor == 1) {
						Msg = "You called the elevator.";
						MsgTimer = 350.0f;
					} else if (d->IsElevatorDoor == 3) {
						Msg = "The elevator is already on this floor.";
						MsgTimer = 350.0f;
					} else if (Msg != "You called the elevator.") {
						if (Msg == "You already called the elevator." || MsgTimer < 210.0f) {
							switch (Rand(10)) {
								case 1: {
									Msg = "Stop spamming the button.";
									MsgTimer = 490.0f;
									break;
								}
								case 2: {
									Msg = "Pressing it harder does not make the elevator come faster.";
									MsgTimer = 490.0f;
									break;
								}
								case 3: {
									Msg = "If you continue pressing this button I will generate a Memory Access Violation.";
									MsgTimer = 490.0f;
									break;
								}
								default: {
									Msg = "You already called the elevator.";
									MsgTimer = 490.0f;
								}
							}
						}
					} else {
						Msg = "You already called the elevator.";
						MsgTimer = 490.0f;
					}
				}
			}
			return;
		}
	}

	d->open = !d->open;
	if (d->LinkedDoor != nullptr) d->LinkedDoor->open = !d->LinkedDoor->open;

	int sound = 0;
	// If d\dir = 1 Then sound = 0 Else sound=Rand(0, 2)
	if (d->dir == 1) {
		sound = Rand(0, 1);
	} else {
		sound = Rand(0, 2);
	}

	if (playsfx == 1) {
		if (d->open) {
			if (d->LinkedDoor != nullptr) d->LinkedDoor->timerstate = float(d->LinkedDoor->timer);
			d->timerstate = float(d->timer);
			d->SoundCHN = PlaySound2(OpenDoorSFX(d->dir, sound), Camera, d->obj);
		} else {
			d->SoundCHN = PlaySound2(CloseDoorSFX(d->dir, sound), Camera, d->obj);
		}
		UpdateSoundOrigin(d->SoundCHN, Camera, d->obj);
	} else {
		if (d->open) {
			if (d->LinkedDoor != nullptr) d->LinkedDoor->timerstate = float(d->LinkedDoor->timer);
			d->timerstate = float(d->timer);
		}
	}
}

void RemoveDoor(bbRef<Doors> d) {
	if (d->buttons[0] != 0) EntityParent(d->buttons[0], 0);
	if (d->buttons[1] != 0) EntityParent(d->buttons[1], 0);

	if (d->obj != 0) FreeEntity(d->obj);
	if (d->obj2 != 0) FreeEntity(d->obj2);
	if (d->frameobj != 0) FreeEntity(d->frameobj);
	if (d->buttons[0] != 0) FreeEntity(d->buttons[0]);
	if (d->buttons[1] != 0) FreeEntity(d->buttons[1]);

	bbDelete(d);
}

void UpdateButton(int obj) {
	float dist = EntityDistance(Collider, obj); // entityDistance(collider, d\buttons[i])
	if (dist < 0.8f) {
		int temp = CreatePivot();
		PositionEntity(temp, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
		PointEntity(temp, obj);

		if (EntityPick(temp, 0.65f) == obj) {
			if (ClosestButton == 0) {
				ClosestButton = obj;
			} else {
				if (dist < EntityDistance(Collider, ClosestButton)) ClosestButton = obj;
			}
		}

		FreeEntity(temp);
	}
}
