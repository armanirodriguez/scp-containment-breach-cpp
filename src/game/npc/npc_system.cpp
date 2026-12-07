// Machine-translated from NPCs.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

bbRef<Npc> CreateNPC(int NPCtype, float x, float y, float z) {
	Game &g = game();
	NpcCreateScratch s;
	bbRef<Room> &r = s.r;
	int &tex = s.tex;
	int &BLEND_ADD = s.BLEND_ADD;
	bbRef<Npc> n = bbNew<Npc>();
	bbRef<Npc> &n2 = s.n2;
	float &temp = s.temp;
	int &i = s.i;
	int diff1 = 0, bump1 = 0, spec1 = 0;
	int sf = 0, b = 0, t1 = 0;

	n->NPCtype = NPCtype;
	n->GravityMult = 1.0f;
	n->MaxGravity = 0.2f;
	n->CollRadius = 0.2f;
	n->FallingPickDistance = 10.0f;
	if (core::coverage::on()) core::coverage::hit("npc_create", bbStr(NPCtype));
	if (const NpcType *type = findNpcType(g.reg.npcTypes, NpcKind(NPCtype)); type != nullptr && type->create) {
		type->create(n, g, s);
	}

	PositionEntity(n->Collider, x, y, z, 1);
	PositionEntity(n->obj, x, y, z, 1);

	ResetEntity(n->Collider);

	n->ID = 0;
	n->ID = FindFreeNPCID();

	DebugLog("Created NPC " + n->NVName + " (ID: " + bbStr(n->ID) + ")");

	NPCSpeedChange(n);

	return n;
}

void RemoveNPC(bbRef<Npc> n) {
	if (n == nullptr) return;

	if (n->obj2 != 0) {
		FreeEntity(n->obj2);
		n->obj2 = 0;
	}
	if (n->obj3 != 0) {
		FreeEntity(n->obj3);
		n->obj3 = 0;
	}
	if (n->obj4 != 0) {
		FreeEntity(n->obj4);
		n->obj4 = 0;
	}

	if (!n->SoundChn_IsStream) {
		if (int(n->SoundChn != 0) & ChannelPlaying(n->SoundChn)) {
			StopChannel(n->SoundChn);
		}
	} else {
		if (n->SoundChn != 0) {
			StopStream_Strict(n->SoundChn);
		}
	}

	if (!n->SoundChn2_IsStream) {
		if (int(n->SoundChn2 != 0) & ChannelPlaying(n->SoundChn2)) {
			StopChannel(n->SoundChn2);
		}
	} else {
		if (n->SoundChn2 != 0) {
			StopStream_Strict(n->SoundChn2);
		}
	}

	if (n->Sound != 0) FreeSound_Strict(n->Sound);
	if (n->Sound2 != 0) FreeSound_Strict(n->Sound2);

	FreeEntity(n->obj);
	n->obj = 0;
	FreeEntity(n->Collider);
	n->Collider = 0;

	bbDelete(n);
}

void UpdateNPCs() {
	Game &g = game();
	NpcScratch s;
	int &temp = s.temp;
	int &pvt = s.pvt;
	int &pick = s.pick;
	int &j = s.j;
	int &instaKillPlayer = s.instaKillPlayer;
	int &x2 = s.x2;
	int &z2 = s.z2;
	float &SoundVol = s.SoundVol;
	float &closestdist = s.closestdist;
	float &currdist = s.currdist;
	float MaxX = 0.0f, MinX = 0.0f, MaxZ = 0.0f, MinZ = 0.0f;
	bbRef<WayPoint> &w = s.w;
	bbRef<WayPoint> &wayPointCloseToPlayer = s.wayPointCloseToPlayer;
	bbRef<WayPoint> &wp = s.wp;
	bbRef<Event> &e = s.e;
	bbRef<Room> &closestRoom = s.closestRoom;
	bbRef<Particle> &p = s.p;
	CatchErrors("Uncaught (UpdateNPCs)");
	bbRef<Npc> n;
	bbRef<Npc> &n2 = s.n2;
	bbRef<Door> &d = s.d;
	bbRef<Decal> &de = s.de;
	bbRef<Room> &r = s.r;
	bbRef<ElevatorObj> eo, eo2;
	int &i = s.i;
	float &dist = s.dist;
	float &dist2 = s.dist2;
	float &angle = s.angle;
	float &x = s.x;
	float y = 0.0f;
	float &z = s.z;
	float &prevFrame = s.prevFrame;
	int &PlayerSeeAble = s.PlayerSeeAble;
	std::string &RN = s.RN;

	int &target = s.target;

	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
		// A variable to determine if the NPC is in the facility or not
		n->InFacility = CheckForNPCInFacility(n);

		if (core::coverage::on() && core::get(n)) core::coverage::hit("npc", bbStr(n->NPCtype));
		switch (n->NPCtype) {
			default: {
				if (const NpcType *type = findNpcType(g.reg.npcTypes, NpcKind(n->NPCtype)); type != nullptr && type->update) {
					type->update(n, g, s);
				}
				break;
			}
		}

		if (n->IsDead) {
			EntityType(n->Collider, HIT_DEAD);
		}

		int gravityDist = bbInt(Distance(EntityX(Collider), EntityZ(Collider), EntityX(n->Collider), EntityZ(n->Collider)));

		if (double(gravityDist) < HideDistance * 0.7f || n->NPCtype == NPCtype1499) {
			if (n->InFacility == InFacility) {
				TranslateEntity(n->Collider, 0.0f, n->DropSpeed, 0.0f);

				int CollidedFloor = 0;
				for (i = 1; i <= CountCollisions(n->Collider); i++) {
					if (CollisionY(n->Collider, i) < EntityY(n->Collider) - 0.01f) {
						CollidedFloor = 1;
						break;
					}
				}

				if (CollidedFloor == 1) {
					n->DropSpeed = 0.0f;
				} else {
					if (ShouldEntitiesFall) {
						//						If n\FallingPickDistance>0
						//							Local pick = LinePick(EntityX(n\Collider),EntityY(n\Collider),EntityZ(n\Collider),0,-n\FallingPickDistance,0)
						//							If pick
						//								n\DropSpeed# = Max(n\DropSpeed - 0.005*FPSfactor*n\GravityMult,-n\MaxGravity)
						//							Else
						//								n\DropSpeed# = 0
						//							EndIf
						//						Else
						//							n\DropSpeed# = Max(n\DropSpeed - 0.005*FPSfactor*n\GravityMult,-n\MaxGravity)
						//						EndIf
						int UpdateGravity = 0;
						if (n->InFacility == 1) {
							if (PlayerRoom->roomTemplate->Name != "173") {
								for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
									if (e->EventName == "room860") {
										if (bbEq(e->EventState, 1.0f)) {
											UpdateGravity = 1;
											break;
										}
									}
								}
							} else {
								UpdateGravity = 1;
							}
							if (!UpdateGravity) {
								for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
									if (bbNe(r->MaxX, 0.0f) || bbNe(r->MinX, 0.0f) || bbNe(r->MaxZ, 0.0f) || bbNe(r->MinZ, 0.0f)) {
										MaxX = r->MaxX;
										MinX = r->MinX;
										MaxZ = r->MaxZ;
										MinZ = r->MinZ;
									} else {
										MaxX = 4.0f;
										MinX = 0.0f;
										MaxZ = 4.0f;
										MinZ = 0.0f;
									}
									if (bbAbs(EntityX(n->Collider) - EntityX(r->obj)) <= bbAbs(MaxX - MinX)) {
										if (bbAbs(EntityZ(n->Collider) - EntityZ(r->obj)) <= bbAbs(MaxZ - MinZ)) {
											if (r == PlayerRoom) {
												UpdateGravity = 1;
												break;
											}
											if (IsRoomAdjacent(PlayerRoom, r)) {
												UpdateGravity = 1;
												break;
											}
											for (i = 0; i <= 3; i++) {
												if (IsRoomAdjacent(PlayerRoom->Adjacent[i], r)) {
													UpdateGravity = 1;
													break;
												}
											}
										}
									}
								}
							}
						} else {
							UpdateGravity = 1;
						}
						if (UpdateGravity) {
							n->DropSpeed = Max(n->DropSpeed - 0.005f * FPSfactor * n->GravityMult, -n->MaxGravity);
						} else {
							if (n->FallingPickDistance > 0.0f) {
								n->DropSpeed = 0.0f;
							} else {
								n->DropSpeed = Max(n->DropSpeed - 0.005f * FPSfactor * n->GravityMult, -n->MaxGravity);
							}
						}
					} else {
						n->DropSpeed = 0.0f;
					}
				}
			} else {
				n->DropSpeed = 0.0f;
			}
		} else {
			n->DropSpeed = 0.0f;
		}

		CatchErrors(Chr(34) + n->NVName + Chr(34) + " NPC");
	}

	if (MTF_CameraCheckTimer > 0.0f && MTF_CameraCheckTimer < 6300.0f) {
		MTF_CameraCheckTimer += FPSfactor;
	} else if (MTF_CameraCheckTimer >= 6300.0f) {
		MTF_CameraCheckTimer = 0.0f;
		if (!PlayerDetected) {
			if (MTF_CameraCheckDetected) {
				PlayAnnouncement("SFX\\Character\\MTF\\AnnouncCameraFound" + bbStr(Rand(1, 2)) + ".ogg");
				PlayerDetected = 1;
				MTF_CameraCheckTimer = 4200.0f;
			} else {
				PlayAnnouncement("SFX\\Character\\MTF\\AnnouncCameraNoFound.ogg");
			}
		}
		MTF_CameraCheckDetected = 0;
		if (bbEq(MTF_CameraCheckTimer, 0.0f)) {
			PlayerDetected = 0;
		}
	}
}

void AnimateNPC(bbRef<Npc> n, float start, float quit, float speed, int loop) {
	int temp = 0;
	float newTime = 0.0f;

	if (speed > 0.0f) {
		newTime = Max(Min(n->Frame + speed * FPSfactor, quit), start);

		if (loop & int(newTime >= quit)) {
			newTime = start;
		}
	} else {
		if (start < quit) {
			temp = bbInt(start);
			start = quit;
			quit = float(temp);
		}

		if (loop) {
			newTime = n->Frame + speed * FPSfactor;

			if (newTime < quit) {
				newTime = start;
			} else if (newTime > start) {
				newTime = quit;
			}
		} else {
			newTime = Max(Min(n->Frame + speed * FPSfactor, start), quit);
		}
	}
	SetNPCFrame(n, newTime);
}

void SetNPCFrame(bbRef<Npc> n, float frame) {
	if (bbAbs(n->Frame - frame) < 0.001f) return;

	SetAnimTime(n->obj, frame);

	n->Frame = frame;
}

float Animate2(int entity, float curr, int start, int quit, float speed, int loop) {
	int temp = 0;

	float newTime = 0.0f;

	if (speed > 0.0f) {
		newTime = Max(Min(curr + speed * FPSfactor, float(quit)), float(start));

		if (loop) {
			if (newTime >= double(quit)) {
				// SetAnimTime entity, start
				newTime = float(start);
			} else {
				// SetAnimTime entity, newTime
			}
		} else {
			// SetAnimTime entity, newTime
		}
	} else {
		if (start < quit) {
			temp = start;
			start = quit;
			quit = temp;
		}

		if (loop) {
			newTime = curr + speed * FPSfactor;

			if (newTime < double(quit)) newTime = float(start);
			if (newTime > double(start)) newTime = float(quit);

			// SetAnimTime entity, newTime
		} else {
			// SetAnimTime (entity, Max(Min(curr + speed * FPSfactor,start),quit))
			newTime = Max(Min(curr + speed * FPSfactor, float(start)), float(quit));
		}
	}

	SetAnimTime(entity, newTime);
	return newTime;
}

const NpcType *findNpcType(const core::Registry<NpcType> &types, NpcKind kind) {
	for (const NpcType &type : types)
		if (type.legacyId == int(kind)) return &type;
	return nullptr;
}

const NpcType *findNpcConsoleName(const core::Registry<NpcType> &types, std::string_view name) {
	for (const NpcType &type : types)
		for (const std::string &consoleName : type.consoleNames)
			if (consoleName == name) return &type;
	return nullptr;
}
