#include "game.h"

void TeleportCloser(bbRef<Npc> n) {
	float closestDist = 0.0f;
	bbRef<WayPoint> closestWaypoint;
	bbRef<WayPoint> w;

	float xtemp = 0.0f, ztemp = 0.0f;

	for (w = bbFirst<WayPoint>(); w != nullptr; w = bbAfter(w)) {
		if (w->door == nullptr) {
			xtemp = bbAbs(EntityX(w->obj, 1) - EntityX(n->Collider, 1));
			if (xtemp < 10.0f && xtemp > 1.0f) {
				ztemp = bbAbs(EntityZ(w->obj, 1) - EntityZ(n->Collider, 1));
				if (ztemp < 10.0f && ztemp > 1.0f) {
					if (EntityDistance(Collider, w->obj) > double(16 - 8 * SelectedDifficulty->aggressiveNPCs)) {
						// teleports to the nearby waypoint that takes it closest to the player
						float newDist = EntityDistance(Collider, w->obj);
						if (newDist < closestDist || closestWaypoint == nullptr) {
							closestDist = newDist;
							closestWaypoint = w;
						}
					}
				}
			}
		}
	}

	int shouldTeleport = 0;
	if (closestWaypoint != nullptr) {
		if (n->InFacility != 1 || SelectedDifficulty->aggressiveNPCs) {
			shouldTeleport = 1;
		} else if ((EntityY(closestWaypoint->obj, 1) <= 7.0f) & (EntityY(closestWaypoint->obj, 1) >= -10.0f)) {
			shouldTeleport = 1;
		}

		if (shouldTeleport) {
			PositionEntity(n->Collider, EntityX(closestWaypoint->obj, 1), EntityY(closestWaypoint->obj, 1) + 0.15f, EntityZ(closestWaypoint->obj, 1), 1);
			ResetEntity(n->Collider);
			n->PathStatus = 0;
			n->PathTimer = 0.0f;
			n->PathLocation = 0;
		}
	}
}

int OtherNPCSeesMeNPC(bbRef<Npc> me, bbRef<Npc> other) {
	if (other->BlinkTimer <= 0.0f) return 0;

	if (EntityDistance(other->Collider, me->Collider) < 6.0f) {
		if (bbAbs(DeltaYaw(other->Collider, me->Collider)) < 60.0f) {
			return 1;
		}
	}
	return 0;
}

int MeNPCSeesPlayer(bbRef<Npc> me, int disablesoundoncrouch) {
	// Return values:
	// False (=0): Player is not detected anyhow
	// True (=1): Player is detected by vision
	// 2: Player is detected by emitting a sound
	// 3: Player is detected by a camera (only for MTF Units!)
	// 4: Player is detected through glass

	if (NoTarget) return 0;

	if (!PlayerDetected || me->NPCtype != NPCtypeMTF) {
		if (me->BlinkTimer <= 0.0f) return 0;
		if (EntityDistance(Collider, me->Collider) > 8.0f - CrouchState + PlayerSoundVolume) return 0;

		// spots the player if he's either in view or making a loud sound
		if (PlayerSoundVolume > 1.0f) {
			if (int(bbAbs(DeltaYaw(me->Collider, Collider)) > 60.0f) & EntityVisible(me->Collider, Collider)) {
				return 1;
			} else if (!EntityVisible(me->Collider, Collider)) {
				if (disablesoundoncrouch & Crouch) {
					return 0;
				} else {
					return 2;
				}
			}
		} else {
			if (bbAbs(DeltaYaw(me->Collider, Collider)) > 60.0f) return 0;
		}
		return EntityVisible(me->Collider, Collider);
	} else {
		if (EntityDistance(Collider, me->Collider) > 8.0f - CrouchState + PlayerSoundVolume) return 3;
		if (EntityVisible(me->Collider, Camera)) return 1;

		// spots the player if he's either in view or making a loud sound
		if (PlayerSoundVolume > 1.0f) return 2;
		return 3;
	}

	return 0;
}

void Shoot(float x, float y, float z, float hitProb, int particles, int instaKill) {
	int pvt = 0, i = 0;

	// muzzle flash
	bbRef<Particle> p = CreateParticle(x, y, z, 1, Rnd(0.08f, 0.1f), 0.0f, 5);
	TurnEntity(p->obj, 0.0f, 0.0f, Rnd(360.0f));
	p->Achange = -0.15f;

	LightVolume = TempLightVolume * 1.2f;

	if (!GodMode) {
		if (instaKill) {
			Kill();
			PlaySound_Strict(BullethitSFX);
			return;
		}

		if (Rnd(1.0f) <= hitProb) {
			float tmp = Rnd(-3.0f, 3.0f);
			TurnEntity(Camera, Rnd(-3.0f, 3.0f), tmp, 0.0f);

			std::string ShotMessageUpdate;
			if (WearingVest > 0) {
				if (WearingVest == 1) {
					switch (Rand(8)) {
						case 1:
						case 2:
						case 3:
						case 4:
						case 5: {
							BlurTimer = 500.0f;
							Stamina = 0.0f;
							ShotMessageUpdate = "A bullet penetrated your vest, making you gasp.";
							Injuries += Rnd(0.1f, 0.5f);
							break;
						}
						case 6: {
							BlurTimer = 500.0f;
							ShotMessageUpdate = "A bullet hit your left leg.";
							Injuries += Rnd(0.8f, 1.2f);
							break;
						}
						case 7: {
							BlurTimer = 500.0f;
							ShotMessageUpdate = "A bullet hit your right leg.";
							Injuries += Rnd(0.8f, 1.2f);
							break;
						}
						case 8: {
							BlurTimer = 500.0f;
							Stamina = 0.0f;
							ShotMessageUpdate = "A bullet struck your neck, making you gasp.";
							Injuries += Rnd(1.2f, 1.6f);
							break;
						}
					}
				} else {
					if (Rand(10) == 1) {
						BlurTimer = 500.0f;
						Stamina -= 1.0f;
						ShotMessageUpdate = "A bullet hit your chest. The vest absorbed some of the damage.";
						Injuries += Rnd(0.8f, 1.1f);
					} else {
						ShotMessageUpdate = "A bullet hit your chest. The vest absorbed most of the damage.";
						Injuries += Rnd(0.1f, 0.5f);
					}
				}

				if (Injuries >= 5.0f) {
					if (Rand(3) == 1) Kill();
				}
			} else {
				switch (Rand(6)) {
					case 1: {
						Kill();
						break;
					}
					case 2: {
						BlurTimer = 500.0f;
						ShotMessageUpdate = "A bullet hit your left leg.";
						Injuries += Rnd(0.8f, 1.2f);
						break;
					}
					case 3: {
						BlurTimer = 500.0f;
						ShotMessageUpdate = "A bullet hit your right leg.";
						Injuries += Rnd(0.8f, 1.2f);
						break;
					}
					case 4: {
						BlurTimer = 500.0f;
						ShotMessageUpdate = "A bullet hit your right shoulder.";
						Injuries += Rnd(0.8f, 1.2f);
						break;
					}
					case 5: {
						BlurTimer = 500.0f;
						ShotMessageUpdate = "A bullet hit your left shoulder.";
						Injuries += Rnd(0.8f, 1.2f);
						break;
					}
					case 6: {
						BlurTimer = 500.0f;
						ShotMessageUpdate = "A bullet hit your right shoulder.";
						Injuries += Rnd(2.5f, 4.0f);
						break;
					}
				}
			}

			// Only updates the message if it's been more than two seconds.
			if (MsgTimer < 256.0f) {
				Msg = ShotMessageUpdate;
				MsgTimer = 420.0f;
			}

			Injuries = Min(Injuries, 4.0f);

			// Kill()
			PlaySound_Strict(BullethitSFX);
		} else if (particles & int(ParticleAmount > 0)) {
			pvt = CreatePivot();
			PositionEntity(pvt, EntityX(Collider), (EntityY(Collider) + EntityY(Camera)) / 2.0f, EntityZ(Collider));
			PointEntity(pvt, p->obj);
			TurnEntity(pvt, 0.0f, 180.0f, 0.0f);

			EntityPick(pvt, 2.5f);

			if (PickedEntity() != 0) {
				PlaySound2(Gunshot3SFX, Camera, pvt, 0.4f, Rnd(0.8f, 1.0f));

				if (particles) {
					// dust/smoke particles
					p = CreateParticle(PickedX(), PickedY(), PickedZ(), 0, 0.03f, 0.0f, 80);
					p->speed = 0.001f;
					p->SizeChange = 0.003f;
					p->A = 0.8f;
					p->Achange = -0.01f;
					RotateEntity(p->pvt, EntityPitch(pvt) - 180.0f, EntityYaw(pvt), 0.0f);

					for (i = 0; i <= Rand(2, 3); i++) {
						p = CreateParticle(PickedX(), PickedY(), PickedZ(), 0, 0.006f, 0.003f, 80);
						p->speed = 0.02f;
						p->A = 0.8f;
						p->Achange = -0.01f;
						float tmp2 = Rnd(170.0f, 190.0f);
						RotateEntity(p->pvt, EntityPitch(pvt) + tmp2, EntityYaw(pvt) + Rnd(-10.0f, 10.0f), 0.0f);
					}

					// bullet hole decal
					bbRef<Decal> de = CreateDecal(Rand(13, 14), PickedX(), PickedY(), PickedZ(), 0.0f, 0.0f, 0.0f);
					AlignToVector(de->obj, -PickedNX(), -PickedNY(), -PickedNZ(), 3);
					MoveEntity(de->obj, 0.0f, 0.0f, -0.001f);
					EntityFX(de->obj, 1);
					de->lifetime = 1400.0f;
					EntityBlend(de->obj, 2);
					de->Size = Rnd(0.028f, 0.034f);
					ScaleSprite(de->obj, de->Size, de->Size);
				}
			}
			FreeEntity(pvt);
		}
	}
}

void MoveToPocketDimension() {
	bbRef<Room> r;

	for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
		if (r->roomTemplate->Name == "pocketdimension") {
			FallTimer = 0.0f;
			UpdateDoors();
			UpdateRooms();
			ShowEntity(Collider);
			PlaySound_Strict(Use914SFX);
			PlaySound_Strict(OldManSFX(5));
			PositionEntity(Collider, EntityX(r->obj), 0.8f, EntityZ(r->obj));
			DropSpeed = 0.0f;
			ResetEntity(Collider);

			BlinkTimer = -10.0f;

			Injuries += 0.5f;

			PlayerRoom = r;

			return;
		}
	}
}

int FindFreeNPCID() {
	bbRef<Npc> n2;
	int id = 1;
	while (1) {
		int taken = 0;
		for (n2 = bbFirst<Npc>(); n2 != nullptr; n2 = bbAfter(n2)) {
			if (n2->ID == id) {
				taken = 1;
				break;
			}
		}
		if (!taken) {
			return id;
		}
		id++;
	}
	return 0;
}

void ForceSetNPCID(bbRef<Npc> n, int newID) {
	bbRef<Npc> n2;
	n->ID = newID;

	for (n2 = bbFirst<Npc>(); n2 != nullptr; n2 = bbAfter(n2)) {
		if (n2 != n && n2->ID == newID) {
			n2->ID = FindFreeNPCID();
		}
	}
}

int Find860Angle(bbRef<Npc> n, bbRef<Forest> fr) {
	TFormPoint(EntityX(Collider), EntityY(Collider), EntityZ(Collider), 0, fr->Forest_Pivot);
	int playerx = bbInt(Floor((TFormedX() + 6.0f) / 12.0f));
	int playerz = bbInt(Floor((TFormedZ() + 6.0f) / 12.0f));

	TFormPoint(EntityX(n->Collider), EntityY(n->Collider), EntityZ(n->Collider), 0, fr->Forest_Pivot);
	float x = (TFormedX() + 6.0f) / 12.0f;
	float z = (TFormedZ() + 6.0f) / 12.0f;

	int xt = bbInt(Floor(x)), zt = bbInt(Floor(z));

	int x2 = 0, z2 = 0;
	if (xt != playerx || zt != playerz) { // the monster is not on the same tile as the player
		for (x2 = bbInt(Max(float(xt - 1), 0.0f)); x2 <= bbInt(Min(float(xt + 1), float(gridsize - 1))); x2++) {
			for (z2 = bbInt(Max(float(zt - 1), 0.0f)); z2 <= bbInt(Min(float(zt + 1), float(gridsize - 1))); z2++) {
				if (fr->grid[z2 * gridsize + x2] > 0 && (x2 != xt || z2 != zt) && (x2 == xt || z2 == zt)) {
					// tile (x2,z2) is closer to the player than the monsters current tile
					if (bbAbs(playerx - x2) + bbAbs(playerz - z2) < bbAbs(playerx - xt) + bbAbs(playerz - zt)) {
						// calculate the position of the tile in world coordinates
						TFormPoint(float(x2) * 12.0f, 0.0f, float(z2) * 12.0f, fr->Forest_Pivot, 0);

						return bbInt(point_direction(EntityX(n->Collider), EntityZ(n->Collider), TFormedX(), TFormedZ()) + 180.0f);
					}
				}
			}
		}
	} else {
		return bbInt(point_direction(EntityX(n->Collider), EntityZ(n->Collider), EntityX(Collider), EntityZ(Collider)) + 180.0f);
	}
	return 0;
}

void Console_SpawnNPC(std::string c_input, std::string c_state) {
	Game &g = game();
	bbRef<Npc> n;
	std::string consoleMSG;

	if (c_input == "008" || c_input == "008zombie") {
		n = CreateNPC(NPCtype008, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
		n->State = 1.0f;
		consoleMSG = "SCP-008 infected human spawned.";

	} else if (c_input == "049" || c_input == "scp049" || c_input == "scp-049") {
		n = CreateNPC(NPCtype049, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
		n->State = 1.0f;
		consoleMSG = "SCP-049 spawned.";

	} else if (c_input == "049-2" || c_input == "0492" || c_input == "scp-049-2" || c_input == "scp049-2" || c_input == "049zombie") {
		n = CreateNPC(NPCtypeZombie, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
		n->State = 1.0f;
		consoleMSG = "SCP-049-2 spawned.";

	} else if (c_input == "066" || c_input == "scp066" || c_input == "scp-066") {
		n = CreateNPC(NPCtype066, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
		consoleMSG = "SCP-066 spawned.";

	} else if (c_input == "096" || c_input == "scp096" || c_input == "scp-096") {
		n = CreateNPC(NPCtype096, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
		n->State = 5.0f;
		if (Curr096 == nullptr) Curr096 = n;
		consoleMSG = "SCP-096 spawned.";

	} else if (c_input == "106" || c_input == "scp106" || c_input == "scp-106" || c_input == "larry") {
		n = CreateNPC(NPCtypeOldMan, EntityX(Collider), EntityY(Collider) - 0.5f, EntityZ(Collider));
		n->State = -1.0f;
		consoleMSG = "SCP-106 spawned.";

	} else if (c_input == "173" || c_input == "scp173" || c_input == "scp-173" || c_input == "statue") {
		n = CreateNPC(NPCtype173, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
		Curr173 = n;
		if (bbEq(Curr173->Idle, 3.0f)) Curr173->Idle = 0.0f;
		consoleMSG = "SCP-173 spawned.";
	} else if (c_input == "372" || c_input == "scp372" || c_input == "scp-372") {
		n = CreateNPC(NPCtype372, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
		consoleMSG = "SCP-372 spawned.";

	} else if (c_input == "513-1" || c_input == "5131" || c_input == "scp513-1" || c_input == "scp-513-1") {
		n = CreateNPC(NPCtype5131, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
		consoleMSG = "SCP-513-1 spawned.";

	} else if (c_input == "860-2" || c_input == "8602" || c_input == "scp860-2" || c_input == "scp-860-2") {
		CreateConsoleMsg("SCP-860-2 cannot be spawned with the console. Sorry!", 255, 0, 0);

	} else if (c_input == "939" || c_input == "scp939" || c_input == "scp-939") {
		CreateConsoleMsg("SCP-939 instances cannot be spawned with the console. Sorry!", 255, 0, 0);

	} else if (c_input == "966" || c_input == "scp966" || c_input == "scp-966") {
		n = CreateNPC(NPCtype966, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
		consoleMSG = "SCP-966 instance spawned.";

	} else if (c_input == "1048-a" || c_input == "scp1048-a" || c_input == "scp-1048-a" || c_input == "scp1048a" || c_input == "scp-1048a") {
		CreateConsoleMsg("SCP-1048-A cannot be spawned with the console. Sorry!", 255, 0, 0);

	} else if (c_input == "1499-1" || c_input == "14991" || c_input == "scp-1499-1" || c_input == "scp1499-1") {
		n = CreateNPC(NPCtype1499, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
		consoleMSG = "SCP-1499-1 instance spawned.";

	} else if (c_input == "class-d" || c_input == "classd" || c_input == "d") {
		n = CreateNPC(NPCtypeD, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
		consoleMSG = "D-Class spawned.";

	} else if (c_input == "guard") {
		n = CreateNPC(NPCtypeGuard, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
		consoleMSG = "Guard spawned.";

	} else if (c_input == "mtf") {
		n = CreateNPC(NPCtypeMTF, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
		consoleMSG = "MTF unit spawned.";

	} else if (c_input == "apache" || c_input == "helicopter") {
		n = CreateNPC(NPCtypeApache, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
		consoleMSG = "Apache spawned.";

	} else if (c_input == "tentacle") {
		n = CreateNPC(NPCtypeTentacle, EntityX(Collider), EntityY(Collider), EntityZ(Collider));
		consoleMSG = "SCP-035 tentacle spawned.";

	} else if (c_input == "clerk") {
		n = CreateNPC(NPCtypeClerk, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
		consoleMSG = "Clerk spawned.";

	} else {
		CreateConsoleMsg("NPC type not found.", 255, 0, 0);
		return;
	}

	if (n != nullptr) {
		if (c_state != "") {
			n->State = bbFloat(c_state);
			consoleMSG = consoleMSG + " (State = " + bbStr(n->State) + ")";
		}
	}

	CreateConsoleMsg(consoleMSG);
}

void ManipulateNPCBones() {
	bbRef<Npc> n;
	int bone = 0, pvt = 0;
	std::string bonename;
	float maxvalue = 0.0f, minvalue = 0.0f, offset = 0.0f, smooth = 0.0f;
	int i = 0;
	float tovalue = 0.0f;

	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
		if (n->ManipulateBone) {
			bonename = GetNPCManipulationValue(n->NPCNameInSection, n->BoneToManipulate, "bonename", 0);
			if (bonename != "") {
				pvt = CreatePivot();
				bone = FindChild(n->obj, bonename);
				if (bone == 0) RuntimeError("ERROR: NPC bone " + Chr(34) + bonename + Chr(34) + " does not exist.");
				PositionEntity(pvt, EntityX(bone, 1), EntityY(bone, 1), EntityZ(bone, 1));
				switch (n->ManipulationType) {
					case 0: { // <--- looking at player
						for (i = 1; i <= bbInt(GetNPCManipulationValue(n->NPCNameInSection, n->BoneToManipulate, "controller_max", 1)); i++) {
							if (GetNPCManipulationValue(n->NPCNameInSection, n->BoneToManipulate, "controlleraxis" + bbStr(i), 0) == "pitch") {
								maxvalue = bbFloat(GetNPCManipulationValue(n->NPCNameInSection, n->BoneToManipulate, "controlleraxis" + bbStr(i) + "_max", 2));
								minvalue = bbFloat(GetNPCManipulationValue(n->NPCNameInSection, n->BoneToManipulate, "controlleraxis" + bbStr(i) + "_min", 2));
								offset = bbFloat(GetNPCManipulationValue(n->NPCNameInSection, n->BoneToManipulate, "controlleraxis" + bbStr(i) + "_offset", 2));
								if (bbInt(GetNPCManipulationValue(n->NPCNameInSection, n->BoneToManipulate, "controlleraxis" + bbStr(i) + "_inverse", 3))) {
									tovalue = -DeltaPitch(bone, Camera) + offset;
								} else {
									tovalue = DeltaPitch(bone, Camera) + offset;
								}
								// n\BonePitch = CurveAngle(tovalue,n\BonePitch,20.0)
								smooth = bbFloat(GetNPCManipulationValue(n->NPCNameInSection, n->BoneToManipulate, "controlleraxis" + bbStr(i) + "_smoothing", 2));
								if (smooth > 0.0f) {
									n->BonePitch = CurveAngle(tovalue, n->BonePitch, smooth);
								} else {
									n->BonePitch = tovalue;
								}
								n->BonePitch = float(ChangeAngleValueForCorrectBoneAssigning(n->BonePitch));
								n->BonePitch = Max(Min(n->BonePitch, maxvalue), minvalue);
							} else if (GetNPCManipulationValue(n->NPCNameInSection, n->BoneToManipulate, "controlleraxis1", 0) == "yaw") {
								maxvalue = bbFloat(GetNPCManipulationValue(n->NPCNameInSection, n->BoneToManipulate, "controlleraxis" + bbStr(i) + "_max", 2));
								minvalue = bbFloat(GetNPCManipulationValue(n->NPCNameInSection, n->BoneToManipulate, "controlleraxis" + bbStr(i) + "_min", 2));
								offset = bbFloat(GetNPCManipulationValue(n->NPCNameInSection, n->BoneToManipulate, "controlleraxis" + bbStr(i) + "_offset", 2));
								if (bbInt(GetNPCManipulationValue(n->NPCNameInSection, n->BoneToManipulate, "controlleraxis" + bbStr(i) + "_inverse", 3))) {
									tovalue = -DeltaYaw(bone, Camera) + offset;
								} else {
									tovalue = DeltaYaw(bone, Camera) + offset;
								}
								// n\BoneYaw = CurveAngle(tovalue,n\BoneYaw,20.0)
								smooth = bbFloat(GetNPCManipulationValue(n->NPCNameInSection, n->BoneToManipulate, "controlleraxis" + bbStr(i) + "_smoothing", 2));
								if (smooth > 0.0f) {
									n->BoneYaw = CurveAngle(tovalue, n->BoneYaw, smooth);
								} else {
									n->BoneYaw = tovalue;
								}
								n->BoneYaw = float(ChangeAngleValueForCorrectBoneAssigning(n->BoneYaw));
								n->BoneYaw = Max(Min(n->BoneYaw, maxvalue), minvalue);
								// ElseIf --> (Roll Value)
								//
							}
						}

						RotateEntity(bone, EntityPitch(bone) + n->BonePitch, EntityYaw(bone) + n->BoneYaw, EntityRoll(bone) + n->BoneRoll);
						break;
					}
				}
				FreeEntity(pvt);
			}
		} else {
		}
	}
}

std::string GetNPCManipulationValue(std::string NPC, std::string bone, std::string section, int valuetype) {
	// valuetype determines what type of variable should the Output be returned
	// 0 - String
	// 1 - Int
	// 2 - Float
	// 3 - Boolean

	std::string value = GetINIString("Data\\NPCBones.ini", NPC, bone + "_" + section);
	switch (valuetype) {
		case 0: {
			return value;
		}
		case 1: {
			return bbStr(bbInt(value));
		}
		case 2: {
			return bbStr(bbFloat(value));
		}
		case 3: {
			if (value == "true" || value == "1") {
				return "1";
			} else {
				return "0";
			}
			break;
		}
	}

	return "";
}

int ChangeAngleValueForCorrectBoneAssigning(float value) {
	float numb = 0.0f;

	if (value <= 180.0f) {
		numb = value;
	} else {
		numb = -360.0f + value;
	}

	return bbInt(numb);
}

void NPCSpeedChange(bbRef<Npc> n) {
	Game &g = game();
	switch (n->NPCtype) {
		case NPCtype173:
		case NPCtypeOldMan:
		case NPCtype096:
		case NPCtype049:
		case NPCtype939:
		case NPCtypeMTF: {
			switch (SelectedDifficulty->otherFactors) {
				case NORMAL: {
					n->Speed *= 1.1f;
					break;
				}
				case HARD: {
					n->Speed *= 1.2f;
					break;
				}
			}
			break;
		}
	}
}

int PlayerInReachableRoom(int canSpawnIn049Chamber) {
	std::string RN = PlayerRoom->roomTemplate->Name;
	bbRef<Event> e;
	int temp = 0;

	// Player is in these rooms, returning false
	if (RN == "pocketdimension" || RN == "gatea" || RN == "dimension1499" || RN == "173") {
		return 0;
	}
	// Player is at GateB and is at the surface, returning false
	if ((RN == "exit1") & (EntityY(Collider) > 1040.0f * RoomScale)) {
		return 0;
	}
	// Player is in 860's test room and inside the forest, returning false
	temp = 0;
	for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
		if (e->EventName == "room860" && bbEq(e->EventState, 1.0f)) {
			temp = 1;
			break;
		}
	}
	if (int(RN == "room860") & temp) {
		return 0;
	}
	if (!canSpawnIn049Chamber) {
		if (SelectedDifficulty->aggressiveNPCs == 0) {
			if ((RN == "room049") & (EntityY(Collider) <= -2848.0f * RoomScale)) {
				return 0;
			}
		}
	}
	// Return true, this means player is in reachable room
	return 1;
}

int CheckForNPCInFacility(bbRef<Npc> n) {
	// False (=0): NPC is not in facility (mostly meant for "dimension1499")
	// True (=1): NPC is in facility
	// 2: NPC is in tunnels (maintenance tunnels/049 tunnels/939 storage room, etc...)

	if (EntityY(n->Collider) > 100.0f) {
		return 0;
	}
	if (EntityY(n->Collider) < -10.0f) {
		return 2;
	}
	if ((EntityY(n->Collider) > 7.0f) & (EntityY(n->Collider) <= 100.0f)) {
		return 2;
	}

	return 1;
}

void FindNextElevator(bbRef<Npc> n) {
	bbRef<ElevatorObj> eo, eo2;

	for (eo = bbFirst<ElevatorObj>(); eo != nullptr; eo = bbAfter(eo)) {
		if (eo->InFacility == n->InFacility) {
			if (bbAbs(EntityY(eo->obj, 1) - EntityY(n->Collider)) < 10.0f) {
				for (eo2 = bbFirst<ElevatorObj>(); eo2 != nullptr; eo2 = bbAfter(eo2)) {
					if (eo2 != eo) {
						if (eo2->InFacility == n->InFacility) {
							if (bbAbs(EntityY(eo2->obj, 1) - EntityY(n->Collider)) < 10.0f) {
								if (EntityDistance(eo2->obj, n->Collider) < EntityDistance(eo->obj, n->Collider)) {
									n->PathStatus = FindPath(n, EntityX(eo2->obj, 1), EntityY(eo2->obj, 1), EntityZ(eo2->obj, 1));
									n->CurrElevator = eo2;
									DebugLog("eo2 found for " + bbStr(n->NPCtype));
									break;
								}
							}
						}
					}
				}
				if (n->CurrElevator == nullptr) {
					n->PathStatus = FindPath(n, EntityX(eo->obj, 1), EntityY(eo->obj, 1), EntityZ(eo->obj, 1));
					n->CurrElevator = eo;
					DebugLog("eo found for " + bbStr(n->NPCtype));
				}
				if (n->PathStatus != 1) {
					n->CurrElevator = nullptr;
					DebugLog("Unable to find elevator path: Resetting CurrElevator");
				}
				break;
			}
		}
	}
}

void GoToElevator(bbRef<Npc> n) {
	float dist = 0.0f;
	int inside = 0;

	if (n->PathStatus != 1) {
		PointEntity(n->obj, n->CurrElevator->obj);
		RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);

		inside = 0;
		if (bbAbs(EntityX(n->Collider) - EntityX(n->CurrElevator->obj, 1)) < 280.0f * RoomScale) {
			if (bbAbs(EntityZ(n->Collider) - EntityZ(n->CurrElevator->obj, 1)) < 280.0f * RoomScale) {
				if (bbAbs(EntityY(n->Collider) - EntityY(n->CurrElevator->obj, 1)) < 280.0f * RoomScale) {
					inside = 1;
				}
			}
		}

		dist = EntityDistance(n->Collider, n->CurrElevator->door->frameobj);
		if (n->CurrElevator->door->open) {
			if (int(dist > 0.4f && dist < 0.7f) & inside) {
				UseDoor(n->CurrElevator->door, 0);
				DebugLog(bbStr(n->NPCtype) + " used elevator");
			}
		} else {
			if (dist < 0.7f) {
				n->CurrSpeed = 0.0f;
				if (n->CurrElevator->door->NPCCalledElevator == 0) {
					n->CurrElevator->door->NPCCalledElevator = 1;
					DebugLog(bbStr(n->NPCtype) + " called elevator");
				}
			}
		}
	}
}

void FinishWalking(bbRef<Npc> n, float startframe, float endframe, float speed) {
	float centerframe = 0.0f;

	if (n != nullptr) {
		centerframe = startframe + (endframe - startframe) / 2.0f;
		if (n->Frame >= centerframe) {
			AnimateNPC(n, startframe, endframe, speed, 0);
		} else {
			AnimateNPC(n, endframe, startframe, -speed, 0);
		}
	}
}

void ChangeNPCTextureID(bbRef<Npc> n, int textureid) {
	float temp = 0.0f;
	if (n == nullptr) {
		CreateConsoleMsg("Tried to change the texture of an invalid NPC");
		if (ConsoleOpening) {
			ConsoleOpen = 1;
		}
		return;
	}

	n->TextureID = textureid + 1;
	FreeEntity(n->obj);
	n->obj = CopyEntity(DTextures[textureid + 1]);

	temp = 0.5f / MeshWidth(n->obj);
	ScaleEntity(n->obj, temp, temp, temp);
	MeshCullBox(n->obj, -MeshWidth(ClassDObj), -MeshHeight(ClassDObj), -MeshDepth(ClassDObj), MeshWidth(ClassDObj) * 2.0f, MeshHeight(ClassDObj) * 2.0f, MeshDepth(ClassDObj) * 2.0f);

	SetNPCFrame(n, n->Frame);
}
