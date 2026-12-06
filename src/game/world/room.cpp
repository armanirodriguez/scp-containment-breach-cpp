#include "game.h"

int RoomTempID;

bbRef<RoomTemplates> CreateRoomTemplate(std::string meshpath) {
	bbRef<RoomTemplates> rt = bbNew<RoomTemplates>();

	rt->objPath = meshpath;

	rt->id = RoomTempID;
	RoomTempID++;

	return rt;
}

void LoadRoomTemplates(std::string file) {
	CatchErrors("Uncaught (LoadRoomTemplates)");
	std::string TemporaryString;
	int i = 0;
	bbRef<RoomTemplates> rt = nullptr;
	std::string StrTemp = "";

	int f = OpenFile(file);

	while (!Eof(f)) {
		TemporaryString = Trim(ReadLine(f));
		if (Left(TemporaryString, 1) == "[") {
			TemporaryString = Mid(TemporaryString, 2, Len(TemporaryString) - 2);
			StrTemp = GetINIString(file, TemporaryString, "mesh path");

			rt = CreateRoomTemplate(StrTemp);
			rt->Name = Lower(TemporaryString);

			StrTemp = Lower(GetINIString(file, TemporaryString, "shape"));

			if (StrTemp == "room1" || StrTemp == "1") {
				rt->Shape = ROOM1;
			} else if (StrTemp == "room2" || StrTemp == "2") {
				rt->Shape = ROOM2;
			} else if (StrTemp == "room2c" || StrTemp == "2c") {
				rt->Shape = ROOM2C;
			} else if (StrTemp == "room3" || StrTemp == "3") {
				rt->Shape = ROOM3;
			} else if (StrTemp == "room4" || StrTemp == "4") {
				rt->Shape = ROOM4;
			} else {
			}

			for (i = 0; i <= 4; i++) {
				rt->zone[i] = GetINIInt(file, TemporaryString, "zone" + bbStr(i + 1));
			}

			rt->Commonness = bbInt(Max(Min(float(GetINIInt(file, TemporaryString, "commonness")), 100.0f), 0.0f));
			rt->Large = GetINIInt(file, TemporaryString, "large");
			rt->DisableDecals = GetINIInt(file, TemporaryString, "disabledecals");
			rt->UseLightCones = GetINIInt(file, TemporaryString, "usevolumelighting");
			rt->DisableOverlapCheck = GetINIInt(file, TemporaryString, "disableoverlapcheck");
		}
	}

	i = 1;
	for (;;) {
		StrTemp = GetINIString(file, "room ambience", "ambience" + bbStr(i));
		if (StrTemp == "") break;

		RoomAmbience[i] = LoadSound_Strict(StrTemp);
		i++;
	}

	CloseFile(f);

	CatchErrors("LoadRoomTemplates");
}

void LoadRoomMesh(bbRef<RoomTemplates> rt) {
	int mapfile = 0;

	if (Instr(rt->objPath, ".rmesh") != 0) { // file is roommesh
		rt->obj = LoadRMesh(rt->objPath, rt);
	} else { // file is b3d
		if (rt->objPath != "") {
			rt->obj = LoadWorld(rt->objPath, rt);
		} else {
			rt->obj = CreatePivot();
		}
	}

	if (!rt->obj) RuntimeError("Failed to load map file " + Chr(34) + bbStr(mapfile) + Chr(34) + ".");

	CalculateRoomTemplateExtents(rt);

	HideEntity(rt->obj);
}

void LoadRoomMeshes() {
	bbRef<RoomTemplates> rt;
	int mapfile = 0;
	int temp = 0;
	for (rt = bbFirst<RoomTemplates>(); rt != nullptr; rt = bbAfter(rt)) {
		temp++;
	}

	int i = 0;
	for (rt = bbFirst<RoomTemplates>(); rt != nullptr; rt = bbAfter(rt)) {
		if (Instr(rt->objPath, ".rmesh") != 0) { // file is roommesh
			rt->obj = LoadRMesh(rt->objPath, rt);
		} else { // file is b3d
			if (rt->objPath != "") {
				rt->obj = LoadWorld(rt->objPath, rt);
			} else {
				rt->obj = CreatePivot();
			}
		}
		if (!rt->obj) RuntimeError("Failed to load map file " + Chr(34) + bbStr(mapfile) + Chr(34) + ".");

		HideEntity(rt->obj);
		DrawLoading(bbInt(30.0f + 15.0f / float(temp) * float(i)));
		i++;
	}
}

float RoomScale;
int MapWidth, MapHeight;
bbArray<int> MapTemp;
bbArray<int> MapFound;

bbVec<int, 21> RoomAmbience;

int Sky;

float HideDistance;

float SecondaryLightOn;
float PrevSecondaryLightOn;
int RemoteDoorOn;
int Contained106;

void UpdateGrid(bbRef<Grids> grid) {
	// local variables
	int tx = 0, ty = 0;
	for (tx = 0; tx <= gridsz - 1; tx++) {
		for (ty = 0; ty <= gridsz - 1; ty++) {
			if (grid->Entities[tx + ty * gridsz] != 0) {
				if (bbAbs(EntityY(Collider, 1) - EntityY(grid->Entities[tx + ty * gridsz], 1)) > 4.0f) break;
				if (bbAbs(EntityX(Collider, 1) - EntityX(grid->Entities[tx + ty * gridsz], 1)) < HideDistance) {
					if (bbAbs(EntityZ(Collider, 1) - EntityZ(grid->Entities[tx + ty * gridsz], 1)) < HideDistance) {
						ShowEntity(grid->Entities[tx + ty * gridsz]);
					} else {
						HideEntity(grid->Entities[tx + ty * gridsz]);
					}
				} else {
					HideEntity(grid->Entities[tx + ty * gridsz]);
				}
			}
		}
	}
}

void PlaceGrid_MapCreator(bbRef<Rooms> r) {
	bbRef<WayPoints> wayp;
	int dist = 0;
	int x = 0, y = 0, i = 0;
	bbVec<int, 7> Meshes;
	bbRef<Doors> dr;
	bbRef<Items> it;

	for (i = 0; i <= 6; i++) {
		Meshes[i] = CopyEntity(OBJTunnel(i));
		DebugLog(bbStr(i));
		HideEntity(Meshes[i]);
	}

	for (y = 0; y <= gridsz - 1; y++) {
		for (x = 0; x <= gridsz - 1; x++) {
			if (r->grid->grid[x + y * gridsz] > 0) {
				int tile_type = 0;
				int angle = 0;

				tile_type = r->grid->grid[x + y * gridsz];
				angle = bbInt(float(r->grid->angles[x + y * gridsz]) * 90.0f);

				int tile_entity = CopyEntity(Meshes[tile_type - 1]);
				RotateEntity(tile_entity, 0.0f, float(angle), 0.0f);
				ScaleEntity(tile_entity, RoomScale, RoomScale, RoomScale, 1);
				PositionEntity(tile_entity, r->x + float(x) * 2.0f, 8.0f, r->z + float(y) * 2.0f, 1);

				if (int sel = r->grid->grid[x + y * gridsz]; sel == ROOM1) {
					AddLight(nullptr, r->x + float(x) * 2.0f, 8.0f + 368.0f * RoomScale, r->z + float(y) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);
				} else if (sel == ROOM2) {
					AddLight(nullptr, r->x + float(x) * 2.0f, 8.0f + 368.0f * RoomScale, r->z + float(y) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);
				} else if (sel == ROOM2C) {
					AddLight(nullptr, r->x + float(x) * 2.0f, 8.0f + 412.0f * RoomScale, r->z + float(y) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);
				} else if (sel == ROOM3 || sel == ROOM4) {
					AddLight(nullptr, r->x + float(x) * 2.0f, 8.0f + 412.0f * RoomScale, r->z + float(y) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);
				} else if (sel == ROOM4 + 1) {
					dr = CreateDoor(r->zone, r->x + float(x) * 2.0f + Cos(EntityYaw(tile_entity, 1)) * 240.0f * RoomScale, 8.0f, r->z + float(y) * 2.0f + Sin(EntityYaw(tile_entity, 1)) * 240.0f * RoomScale, EntityYaw(tile_entity, 1) + 90.0f, nullptr, 0, 3, 0, "");
					PositionEntity(dr->buttons[0], EntityX(dr->buttons[0], 1) + Cos(EntityYaw(tile_entity, 1)) * 0.05f, EntityY(dr->buttons[0], 1) + 0.0f, EntityZ(dr->buttons[0], 1) + Sin(EntityYaw(tile_entity, 1)) * 0.05f, 1);

					AddLight(nullptr, r->x + float(x) * 2.0f + Cos(EntityYaw(tile_entity, 1)) * 555.0f * RoomScale, 8.0f + 469.0f * RoomScale, r->z + float(y) * 2.0f + Sin(EntityYaw(tile_entity, 1)) * 555.0f * RoomScale, 2, 600.0f * RoomScale, 255, 255, 255);

					int tempInt2 = CreatePivot();
					RotateEntity(tempInt2, 0.0f, EntityYaw(tile_entity, 1) + 180.0f, 0.0f, 1);
					PositionEntity(tempInt2, r->x + float(x) * 2.0f + Cos(EntityYaw(tile_entity, 1)) * 552.0f * RoomScale, 8.0f + 240.0f * RoomScale, r->z + float(y) * 2.0f + Sin(EntityYaw(tile_entity, 1)) * 552.0f * RoomScale);
					if (r->RoomDoors[1] == nullptr) {
						r->RoomDoors[1] = dr;
						r->Objects[3] = tempInt2;
						PositionEntity(r->Objects[0], r->x + float(x) * 2.0f, 8.0f, r->z + float(y) * 2.0f, 1);
						DebugLog("Created door 1 successfully!");
					} else if (r->RoomDoors[1] != nullptr && r->RoomDoors[3] == nullptr) {
						r->RoomDoors[3] = dr;
						r->Objects[5] = tempInt2;
						PositionEntity(r->Objects[1], r->x + float(x) * 2.0f, 8.0f, r->z + float(y) * 2.0f, 1);
						DebugLog("Created door 2 successfully!");
					}
				} else if (sel == ROOM4 + 2) {
					AddLight(nullptr, r->x + float(x) * 2.0f - Sin(EntityYaw(tile_entity, 1)) * 504.0f * RoomScale + Cos(EntityYaw(tile_entity, 1)) * 16.0f * RoomScale, 8.0f + 396.0f * RoomScale, r->z + float(y) * 2.0f + Cos(EntityYaw(tile_entity, 1)) * 504.0f * RoomScale + Sin(EntityYaw(tile_entity, 1)) * 16.0f * RoomScale, 2, 500.0f * RoomScale, 255, 200, 200);
					it = CreateItem("SCP-500-01", "scp500", r->x + float(x) * 2.0f + Cos(EntityYaw(tile_entity, 1)) * -208.0f * RoomScale - Sin(EntityYaw(tile_entity, 1)) * 1226.0f * RoomScale, 8.0f + 80.0f * RoomScale, r->z + float(y) * 2.0f + Sin(EntityYaw(tile_entity, 1)) * -208.0f * RoomScale + Cos(EntityYaw(tile_entity, 1)) * 1226.0f * RoomScale);
					EntityType(it->collider, HIT_ITEM);

					it = CreateItem("Night Vision Goggles", "nvgoggles", r->x + float(x) * 2.0f - Sin(EntityYaw(tile_entity, 1)) * 504.0f * RoomScale + Cos(EntityYaw(tile_entity, 1)) * 16.0f * RoomScale, 8.0f + 80.0f * RoomScale, r->z + float(y) * 2.0f + Cos(EntityYaw(tile_entity, 1)) * 504.0f * RoomScale + Sin(EntityYaw(tile_entity, 1)) * 16.0f * RoomScale);
					EntityType(it->collider, HIT_ITEM);
				}

				r->grid->Entities[x + y * gridsz] = tile_entity;
				wayp = CreateWaypoint(r->x + float(x) * 2.0f, 8.2f, r->z + float(y) * 2.0f, nullptr, r);
				r->grid->waypoints[x + y * gridsz] = wayp;

				if (y < gridsz - 1) {
					if (r->grid->waypoints[x + (y + 1) * gridsz] != nullptr) {
						dist = bbInt(EntityDistance(r->grid->waypoints[x + y * gridsz]->obj, r->grid->waypoints[x + (y + 1) * gridsz]->obj));
						for (i = 0; i <= 3; i++) {
							if (r->grid->waypoints[x + y * gridsz]->connected[i] == r->grid->waypoints[x + (y + 1) * gridsz]) {
								break;
							} else if (r->grid->waypoints[x + y * gridsz]->connected[i] == nullptr) {
								r->grid->waypoints[x + y * gridsz]->connected[i] = r->grid->waypoints[x + (y + 1) * gridsz];
								r->grid->waypoints[x + y * gridsz]->dist[i] = float(dist);
								break;
							}
						}
						for (i = 0; i <= 3; i++) {
							if (r->grid->waypoints[x + (y + 1) * gridsz]->connected[i] == r->grid->waypoints[x + y * gridsz]) {
								break;
							} else if (r->grid->waypoints[x + (y + 1) * gridsz]->connected[i] == nullptr) {
								r->grid->waypoints[x + (y + 1) * gridsz]->connected[i] = r->grid->waypoints[x + y * gridsz];
								r->grid->waypoints[x + (y + 1) * gridsz]->dist[i] = float(dist);
								break;
							}
						}
					}
				}
				if (y > 0) {
					if (r->grid->waypoints[x + (y - 1) * gridsz] != nullptr) {
						dist = bbInt(EntityDistance(r->grid->waypoints[x + y * gridsz]->obj, r->grid->waypoints[x + (y - 1) * gridsz]->obj));
						for (i = 0; i <= 3; i++) {
							if (r->grid->waypoints[x + y * gridsz]->connected[i] == r->grid->waypoints[x + (y - 1) * gridsz]) {
								break;
							} else if (r->grid->waypoints[x + y * gridsz]->connected[i] == nullptr) {
								r->grid->waypoints[x + y * gridsz]->connected[i] = r->grid->waypoints[x + (y - 1) * gridsz];
								r->grid->waypoints[x + y * gridsz]->dist[i] = float(dist);
								break;
							}
						}
						for (i = 0; i <= 3; i++) {
							if (r->grid->waypoints[x + (y - 1) * gridsz]->connected[i] == r->grid->waypoints[x + y * gridsz]) {
								break;
							} else if (r->grid->waypoints[x + (y - 1) * gridsz]->connected[i] == nullptr) {
								r->grid->waypoints[x + (y - 1) * gridsz]->connected[i] = r->grid->waypoints[x + y * gridsz];
								r->grid->waypoints[x + (y - 1) * gridsz]->dist[i] = float(dist);
								break;
							}
						}
					}
				}
				if (x > 0) {
					if (r->grid->waypoints[x - 1 + y * gridsz] != nullptr) {
						dist = bbInt(EntityDistance(r->grid->waypoints[x + y * gridsz]->obj, r->grid->waypoints[x - 1 + y * gridsz]->obj));
						for (i = 0; i <= 3; i++) {
							if (r->grid->waypoints[x + y * gridsz]->connected[i] == r->grid->waypoints[x - 1 + y * gridsz]) {
								break;
							} else if (r->grid->waypoints[x + y * gridsz]->connected[i] == nullptr) {
								r->grid->waypoints[x + y * gridsz]->connected[i] = r->grid->waypoints[x - 1 + y * gridsz];
								r->grid->waypoints[x + y * gridsz]->dist[i] = float(dist);
								break;
							}
						}
						for (i = 0; i <= 3; i++) {
							if (r->grid->waypoints[x - 1 + y * gridsz]->connected[i] == r->grid->waypoints[x + y * gridsz]) {
								break;
							} else if (r->grid->waypoints[x - 1 + y * gridsz]->connected[i] == nullptr) {
								r->grid->waypoints[x - 1 + y * gridsz]->connected[i] = r->grid->waypoints[x + y * gridsz];
								r->grid->waypoints[x - 1 + y * gridsz]->dist[i] = float(dist);
								break;
							}
						}
					}
				}
				if (x < gridsz - 1) {
					if (r->grid->waypoints[x + 1 + y * gridsz] != nullptr) {
						dist = bbInt(EntityDistance(r->grid->waypoints[x + y * gridsz]->obj, r->grid->waypoints[x + 1 + y * gridsz]->obj));
						for (i = 0; i <= 3; i++) {
							if (r->grid->waypoints[x + y * gridsz]->connected[i] == r->grid->waypoints[x + 1 + y * gridsz]) {
								break;
							} else if (r->grid->waypoints[x + y * gridsz]->connected[i] == nullptr) {
								r->grid->waypoints[x + y * gridsz]->connected[i] = r->grid->waypoints[x + 1 + y * gridsz];
								r->grid->waypoints[x + y * gridsz]->dist[i] = float(dist);
								break;
							}
						}
						for (i = 0; i <= 3; i++) {
							if (r->grid->waypoints[x + 1 + y * gridsz]->connected[i] == r->grid->waypoints[x + y * gridsz]) {
								break;
							} else if (r->grid->waypoints[x + 1 + y * gridsz]->connected[i] == nullptr) {
								r->grid->waypoints[x + 1 + y * gridsz]->connected[i] = r->grid->waypoints[x + y * gridsz];
								r->grid->waypoints[x + 1 + y * gridsz]->dist[i] = float(dist);
								break;
							}
						}
					}
				}
			}
		}
	}

	for (i = 0; i <= 6; i++) {
		r->grid->Meshes[i] = Meshes[i];
	}
}

bbRef<Rooms> CreateRoom(int zone, int roomshape, float x, float y, float z, std::string name) {
	int i = 0;
	CatchErrors("Uncaught (CreateRoom)");
	bbRef<Rooms> r = bbNew<Rooms>();
	bbRef<RoomTemplates> rt;

	r->zone = zone;

	r->x = x;
	r->y = y;
	r->z = z;

	if (name != "") {
		name = Lower(name);
		for (rt = bbFirst<RoomTemplates>(); rt != nullptr; rt = bbAfter(rt)) {
			if (rt->Name == name) {
				r->RoomTemplate = rt;

				if (rt->obj == 0) LoadRoomMesh(rt);

				r->obj = CopyEntity(rt->obj);
				ScaleEntity(r->obj, RoomScale, RoomScale, RoomScale);
				EntityType(r->obj, HIT_MAP);
				EntityPickMode(r->obj, 2);

				PositionEntity(r->obj, x, y, z);
				FillRoom(r);

				if (r->RoomTemplate->UseLightCones) {
					AddLightCones(r);
				}

				CalculateRoomExtents(r);
				return r;
			}
		}
	}

	int temp = 0;
	for (rt = bbFirst<RoomTemplates>(); rt != nullptr; rt = bbAfter(rt)) {
		for (i = 0; i <= 4; i++) {
			if (rt->zone[i] == zone) {
				if (rt->Shape == roomshape) {
					temp += rt->Commonness;
					break;
				}
			}
		}
	}

	int RandomRoom = Rand(temp);
	temp = 0;
	for (rt = bbFirst<RoomTemplates>(); rt != nullptr; rt = bbAfter(rt)) {
		for (i = 0; i <= 4; i++) {
			if (rt->zone[i] == zone && rt->Shape == roomshape) {
				temp += rt->Commonness;
				if (RandomRoom > temp - rt->Commonness && RandomRoom <= temp) {
					r->RoomTemplate = rt;

					if (rt->obj == 0) LoadRoomMesh(rt);

					r->obj = CopyEntity(rt->obj);
					ScaleEntity(r->obj, RoomScale, RoomScale, RoomScale);
					EntityType(r->obj, HIT_MAP);
					EntityPickMode(r->obj, 2);

					PositionEntity(r->obj, x, y, z);
					FillRoom(r);

					if (r->RoomTemplate->UseLightCones) {
						AddLightCones(r);
					}

					CalculateRoomExtents(r);
					return r;
				}
			}
		}
	}

	CatchErrors("CreateRoom");
	return nullptr;
}

void UpdateRooms() {
	CatchErrors("Uncaught (UpdateRooms)");
	float dist = 0.0f;
	int i = 0, j = 0;
	bbRef<Rooms> r;

	float x = 0.0f, z = 0.0f;
	int hide = 1;

	// The reason why it is like this:
	//	When the map gets spawned by a seed, it starts from LCZ to HCZ to EZ (bottom to top)
	//	A map loaded by the map creator starts from EZ to HCZ to LCZ (top to bottom) and that's why this little code thing with the (SelectedMap="") needs to be there
	//	- ENDSHN
	if (EntityZ(Collider) / 8.0f < double(I_Zone->Transition[1] - int(SelectedMap == ""))) {
		PlayerZone = 2;
	} else if ((EntityZ(Collider) / 8.0f >= double(I_Zone->Transition[1] - int(SelectedMap == ""))) & (EntityZ(Collider) / 8.0f < double(I_Zone->Transition[0] - int(SelectedMap == "")))) {
		PlayerZone = 1;
	} else {
		PlayerZone = 0;
	}

	TempLightVolume = 0.0f;
	int foundNewPlayerRoom = 0;
	if (PlayerRoom != nullptr) {
		if (bbAbs(EntityY(Collider) - EntityY(PlayerRoom->obj)) < 1.5f) {
			x = bbAbs(PlayerRoom->x - EntityX(Collider, 1));
			if (x < 4.0f) {
				z = bbAbs(PlayerRoom->z - EntityZ(Collider, 1));
				if (z < 4.0f) {
					foundNewPlayerRoom = 1;
				}
			}

			if (foundNewPlayerRoom == 0) { // it's likely that an adjacent room is the new player room, check for that
				for (i = 0; i <= 3; i++) {
					if (PlayerRoom->Adjacent[i] != nullptr) {
						x = bbAbs(PlayerRoom->Adjacent[i]->x - EntityX(Collider, 1));
						if (x < 4.0f) {
							z = bbAbs(PlayerRoom->Adjacent[i]->z - EntityZ(Collider, 1));
							if (z < 4.0f) {
								foundNewPlayerRoom = 1;
								PlayerRoom = PlayerRoom->Adjacent[i];
								break;
							}
						}
					}
				}
			}
		} else {
			foundNewPlayerRoom = 1; // PlayerRoom stays the same when you're high up, or deep down
		}
	}

	for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
		x = bbAbs(r->x - EntityX(Collider, 1));
		z = bbAbs(r->z - EntityZ(Collider, 1));
		r->dist = Max(x, z);

		if (x < 16.0f && z < 16.0f) {
			for (i = 0; i <= MaxRoomEmitters - 1; i++) {
				if (r->SoundEmitter[i] != 0) {
					dist = EntityDistance(r->SoundEmitterObj[i], Collider);
					if (dist < r->SoundEmitterRange[i]) {
						r->SoundEmitterCHN[i] = LoopSound2(RoomAmbience[r->SoundEmitter[i]], r->SoundEmitterCHN[i], Camera, r->SoundEmitterObj[i], r->SoundEmitterRange[i]);
					}
				}
			}

			if (!foundNewPlayerRoom && PlayerRoom != r) {
				if (x < 4.0f) {
					if (z < 4.0f) {
						if (bbAbs(EntityY(Collider) - EntityY(r->obj)) < 1.5f) PlayerRoom = r;
						foundNewPlayerRoom = 1;
					}
				}
			}
		}

		hide = 1;

		if (r == PlayerRoom) hide = 0;
		if (hide) {
			if (IsRoomAdjacent(PlayerRoom, r)) hide = 0;
		}
		if (hide) {
			for (i = 0; i <= 3; i++) {
				if (IsRoomAdjacent(PlayerRoom->Adjacent[i], r)) {
					hide = 0;
					break;
				}
			}
		}

		if (hide) {
			HideEntity(r->obj);
		} else {
			ShowEntity(r->obj);
			for (i = 0; i <= MaxRoomLights - 1; i++) {
				if (r->Lights[i] != 0) {
					dist = EntityDistance(Collider, r->Lights[i]);
					if (dist < HideDistance) {
						TempLightVolume += r->LightIntensity[i] * r->LightIntensity[i] * ((HideDistance - dist) / HideDistance);
						// ShowEntity(r\Lights[i])
					}
				} else {
					break;
				}
			}
			if (DebugHUD) {
				if (r->TriggerboxAmount > 0) {
					for (i = 0; i <= r->TriggerboxAmount - 1; i++) {
						EntityColor(r->Triggerbox[i], 255.0f, 255.0f, 0.0f);
						EntityAlpha(r->Triggerbox[i], 0.2f);
					}
				}
			} else {
				if (r->TriggerboxAmount > 0) {
					for (i = 0; i <= r->TriggerboxAmount - 1; i++) {
						EntityColor(r->Triggerbox[i], 255.0f, 255.0f, 255.0f);
						EntityAlpha(r->Triggerbox[i], 0.0f);
					}
				}
			}
		}
	}

	MapFound(bbInt(Floor(EntityX(PlayerRoom->obj) / 8.0f)), bbInt(Floor(EntityZ(PlayerRoom->obj) / 8.0f))) = 1;
	PlayerRoom->found = 1;

	TempLightVolume = Max(TempLightVolume / 4.5f, 1.0f);

	if (PlayerRoom != nullptr) {
		EntityAlpha(GetChild(PlayerRoom->obj, 2), 1.0f);
		for (i = 0; i <= 3; i++) {
			if (PlayerRoom->Adjacent[i] != nullptr) {
				if (PlayerRoom->AdjDoor[i] != nullptr) {
					x = bbAbs(EntityX(Collider, 1) - EntityX(PlayerRoom->AdjDoor[i]->frameobj, 1));
					z = bbAbs(EntityZ(Collider, 1) - EntityZ(PlayerRoom->AdjDoor[i]->frameobj, 1));
					if (bbEq(PlayerRoom->AdjDoor[i]->openstate, 0.0f)) {
						EntityAlpha(GetChild(PlayerRoom->Adjacent[i]->obj, 2), 0.0f);
					} else if (!EntityInView(PlayerRoom->AdjDoor[i]->frameobj, Camera)) {
						EntityAlpha(GetChild(PlayerRoom->Adjacent[i]->obj, 2), 0.0f);
					} else {
						EntityAlpha(GetChild(PlayerRoom->Adjacent[i]->obj, 2), 1.0f);
					}
				}

				for (j = 0; j <= 3; j++) {
					if (PlayerRoom->Adjacent[i]->Adjacent[j] != nullptr) {
						if (PlayerRoom->Adjacent[i]->Adjacent[j] != PlayerRoom) EntityAlpha(GetChild(PlayerRoom->Adjacent[i]->Adjacent[j]->obj, 2), 0.0f);
					}
				}
			}
		}
	}

	CatchErrors("UpdateErrors");
}

int IsRoomAdjacent(bbRef<Rooms> this_, bbRef<Rooms> that) {
	int i = 0;
	if (this_ == nullptr) return 0;
	if (this_ == that) return 1;
	for (i = 0; i <= 3; i++) {
		if (that == this_->Adjacent[i]) return 1;
	}
	return 0;
}

int UpdateLever(int obj, int locked) {
	float prevpitch = 0.0f;

	float dist = EntityDistance(Camera, obj);
	if (dist < 8.0f) {
		if (dist < 0.8f && !locked) {
			if (EntityInView(obj, Camera)) {
				EntityPick(Camera, 0.65f);

				if (PickedEntity() == obj) {
					DrawHandIcon = 1;
					if (MouseHit1) GrabbedEntity = obj;
				}

				prevpitch = EntityPitch(obj);

				if (MouseDown1 || MouseHit1) {
					if (GrabbedEntity != 0) {
						if (GrabbedEntity == obj) {
							DrawHandIcon = 1;
							// TurnEntity(obj, , 0, 0)
							RotateEntity(GrabbedEntity, Max(Min(EntityPitch(obj) + Max(Min(mouse_y_speed_1 * 8.0f, 30.0f), -30.0f), 80.0f), -80.0f), EntityYaw(obj), 0.0f);

							DrawArrowIcon(0) = 1;
							DrawArrowIcon(2) = 1;
						}
					}
				}

				if (EntityPitch(obj, 1) > 75.0f) { // p??ll?
					if (prevpitch <= 75.0f) PlaySound2(LeverSFX, Camera, obj, 1.0f);
				} else if (EntityPitch(obj, 1) < -75.0f) { // pois p??lt?
					if (prevpitch >= -75.0f) PlaySound2(LeverSFX, Camera, obj, 1.0f);
				}
			}
		}

		if (MouseDown1 == 0 && MouseHit1 == 0) {
			if (EntityPitch(obj, 1) > 0.0f) {
				RotateEntity(obj, CurveValue(80.0f, EntityPitch(obj), 10.0f), EntityYaw(obj), 0.0f);
			} else {
				RotateEntity(obj, CurveValue(-80.0f, EntityPitch(obj), 10.0f), EntityYaw(obj), 0.0f);
			}
			GrabbedEntity = 0;
		}
	}

	if (EntityPitch(obj, 1) > 0.0f) { // p??ll?
		return 1;
	} else { // pois p??lt?
		return 0;
	}

	return 0;
}

void CalculateRoomTemplateExtents(bbRef<RoomTemplates> r) {
	if (r->DisableOverlapCheck) return;

	GetMeshExtents(GetChild(r->obj, 2));
	r->MinX = Mesh_MinX;
	r->MinY = Mesh_MinY;
	r->MinZ = Mesh_MinZ;
	r->MaxX = Mesh_MaxX;
	r->MaxY = Mesh_MaxY;
	r->MaxZ = Mesh_MaxZ;

	DebugLog("roomtemplateextents: " + bbStr(r->MinX) + ", " + bbStr(r->MinY) + ", " + bbStr(r->MinZ) + ", " + bbStr(r->MaxX) + ", " + bbStr(r->MaxY) + ", " + bbStr(r->MaxZ));
}

void CalculateRoomExtents(bbRef<Rooms> r) {
	if (r->RoomTemplate->DisableOverlapCheck) return;

	// shrink the extents slightly - we don't care if the overlap is smaller than the thickness of the walls
	float shrinkAmount = 0.05f;

	// convert from the rooms local space to world space
	TFormVector(r->RoomTemplate->MinX, r->RoomTemplate->MinY, r->RoomTemplate->MinZ, r->obj, 0);
	r->MinX = TFormedX() + shrinkAmount + r->x;
	r->MinY = TFormedY() + shrinkAmount;
	r->MinZ = TFormedZ() + shrinkAmount + r->z;

	// convert from the rooms local space to world space
	TFormVector(r->RoomTemplate->MaxX, r->RoomTemplate->MaxY, r->RoomTemplate->MaxZ, r->obj, 0);
	r->MaxX = TFormedX() - shrinkAmount + r->x;
	r->MaxY = TFormedY() - shrinkAmount;
	r->MaxZ = TFormedZ() - shrinkAmount + r->z;

	if (r->MinX > r->MaxX) {
		float tempX = r->MaxX;
		r->MaxX = r->MinX;
		r->MinX = tempX;
	}
	if (r->MinZ > r->MaxZ) {
		float tempZ = r->MaxZ;
		r->MaxZ = r->MinZ;
		r->MinZ = tempZ;
	}

	DebugLog("roomextents: " + bbStr(r->MinX) + ", " + bbStr(r->MinY) + ", " + bbStr(r->MinZ) + ", " + bbStr(r->MaxX) + ", " + bbStr(r->MaxY) + ", " + bbStr(r->MaxZ));
}

int CheckRoomOverlap(bbRef<Rooms> r1, bbRef<Rooms> r2) {
	if (r1->MaxX <= r2->MinX || r1->MaxY <= r2->MinY || r1->MaxZ <= r2->MinZ) return 0;
	if (r1->MinX >= r2->MaxX || r1->MinY >= r2->MaxY || r1->MinZ >= r2->MaxZ) return 0;

	return 1;
}

int PreventRoomOverlap(bbRef<Rooms> r) {
	if (r->RoomTemplate->DisableOverlapCheck) return 0;

	bbRef<Rooms> r2, r3;

	int isIntersecting = 0;

	// Just skip it when it would try to check for the checkpoints
	if (r->RoomTemplate->Name == "checkpoint1" || r->RoomTemplate->Name == "checkpoint2" || r->RoomTemplate->Name == "start") return 1;

	// First, check if the room is actually intersecting at all
	for (r2 = bbFirst<Rooms>(); r2 != nullptr; r2 = bbAfter(r2)) {
		if (r2 != r && !r2->RoomTemplate->DisableOverlapCheck) {
			if (CheckRoomOverlap(r, r2)) {
				isIntersecting = 1;
				break;
			}
		}
	}

	// If not, then simply return it as True
	if (!isIntersecting) {
		return 1;
	}

	// Room is interseting: First, check if the given room is a ROOM2, so we could potentially just turn it by 180 degrees
	isIntersecting = 0;
	int x = bbInt(r->x / 8.0f);
	int y = bbInt(r->z / 8.0f);
	if (r->RoomTemplate->Shape == ROOM2) {
		// Room is a ROOM2, let's check if turning it 180 degrees fixes the overlapping issue
		r->angle += 180;
		RotateEntity(r->obj, 0.0f, float(r->angle), 0.0f);
		CalculateRoomExtents(r);

		for (r2 = bbFirst<Rooms>(); r2 != nullptr; r2 = bbAfter(r2)) {
			if (r2 != r && !r2->RoomTemplate->DisableOverlapCheck) {
				if (CheckRoomOverlap(r, r2)) {
					// didn't work -> rotate the room back and move to the next step
					isIntersecting = 1;
					r->angle -= 180;
					RotateEntity(r->obj, 0.0f, float(r->angle), 0.0f);
					CalculateRoomExtents(r);
					break;
				}
			}
		}
	} else {
		isIntersecting = 1;
	}

	// room is ROOM2 and was able to be turned by 180 degrees
	if (!isIntersecting) {
		DebugLog("ROOM2 turning succesful! " + r->RoomTemplate->Name);
		return 1;
	}

	// Room is either not a ROOM2 or the ROOM2 is still intersecting, now trying to swap the room with another of the same type
	isIntersecting = 1;
	int temp2 = 0, x2 = 0, y2 = 0, rot = 0, rot2 = 0;
	for (r2 = bbFirst<Rooms>(); r2 != nullptr; r2 = bbAfter(r2)) {
		if (r2 != r && !r2->RoomTemplate->DisableOverlapCheck) {
			if (r->RoomTemplate->Shape == r2->RoomTemplate->Shape && r->zone == r2->zone && (r2->RoomTemplate->Name != "checkpoint1" && r2->RoomTemplate->Name != "checkpoint2" && r2->RoomTemplate->Name != "start")) {
				x = bbInt(r->x / 8.0f);
				y = bbInt(r->z / 8.0f);
				rot = r->angle;

				x2 = bbInt(r2->x / 8.0f);
				y2 = bbInt(r2->z / 8.0f);
				rot2 = r2->angle;

				isIntersecting = 0;

				r->x = float(x2) * 8.0f;
				r->z = float(y2) * 8.0f;
				r->angle = rot2;
				PositionEntity(r->obj, r->x, r->y, r->z);
				RotateEntity(r->obj, 0.0f, float(r->angle), 0.0f);
				CalculateRoomExtents(r);

				r2->x = float(x) * 8.0f;
				r2->z = float(y) * 8.0f;
				r2->angle = rot;
				PositionEntity(r2->obj, r2->x, r2->y, r2->z);
				RotateEntity(r2->obj, 0.0f, float(r2->angle), 0.0f);
				CalculateRoomExtents(r2);

				// make sure neither room overlaps with anything after the swap
				for (r3 = bbFirst<Rooms>(); r3 != nullptr; r3 = bbAfter(r3)) {
					if (!r3->RoomTemplate->DisableOverlapCheck) {
						if (r3 != r) {
							if (CheckRoomOverlap(r, r3)) {
								isIntersecting = 1;
								break;
							}
						}
						if (r3 != r2) {
							if (CheckRoomOverlap(r2, r3)) {
								isIntersecting = 1;
								break;
							}
						}
					}
				}

				// Either the original room or the "reposition" room is intersecting, reset the position of each room to their original one
				if (isIntersecting) {
					r->x = float(x) * 8.0f;
					r->z = float(y) * 8.0f;
					r->angle = rot;
					PositionEntity(r->obj, r->x, r->y, r->z);
					RotateEntity(r->obj, 0.0f, float(r->angle), 0.0f);
					CalculateRoomExtents(r);

					r2->x = float(x2) * 8.0f;
					r2->z = float(y2) * 8.0f;
					r2->angle = rot2;
					PositionEntity(r2->obj, r2->x, r2->y, r2->z);
					RotateEntity(r2->obj, 0.0f, float(r2->angle), 0.0f);
					CalculateRoomExtents(r2);

					isIntersecting = 0;
				}
			}
		}
	}

	// room was able to the placed in a different spot
	if (!isIntersecting) {
		DebugLog("Room re-placing successful! " + r->RoomTemplate->Name);
		return 1;
	}

	DebugLog("Couldn't fix overlap issue for room " + r->RoomTemplate->Name);
	return 0;
}


// Top-level statements of MapSystem.bb, in program order.
void bbInclude_MapSystem() {
	// Include "DrawPortals.bb": declarations only

	LoadRoomTemplates("Data\\rooms.ini");
	RoomScale = 8.0f / 2048.0f;
	MapWidth = GetINIInt("options.ini", "options", "map size");
	MapHeight = GetINIInt("options.ini", "options", "map size");
	MapTemp.dim(MapWidth + 1, MapHeight + 1);
	MapFound.dim(MapWidth + 1, MapHeight + 1);
	HideDistance = 15.0f;
	SecondaryLightOn = 1.0f;
	PrevSecondaryLightOn = 1.0f;
	RemoteDoorOn = 1;
	Contained106 = 0;
	MapF.dim(MapWidth + 1, MapHeight + 1);
	MapG.dim(MapWidth + 1, MapHeight + 1);
	MapH.dim(MapWidth + 1, MapHeight + 1);
	MapState.dim(MapWidth + 1, MapHeight + 1);
	MapParent.dim(MapWidth + 1, MapHeight + 1, 2);
	MapName.dim(MapWidth, MapHeight);
	MapRoomID.dim(ROOM4 + 1);
	MapRoom.dim(ROOM4 + 1, 0);
	GorePics.dim(10);

	bbInclude_Skybox();
	UpdateRoomLightsTimer = 0.0f;
	CHUNKDATA.dim(64, 64);
}

std::string CheckTriggers() {
	int i = 0;
	int inside = -1;

	if (PlayerRoom->TriggerboxAmount == 0) {
		return "";
	} else {
		for (i = 0; i <= PlayerRoom->TriggerboxAmount - 1; i++) {
			EntityAlpha(PlayerRoom->Triggerbox[i], 1.0f);
			GetMeshExtents(PlayerRoom->Triggerbox[i]);
			if (DebugHUD) {
				EntityColor(PlayerRoom->Triggerbox[i], 255.0f, 255.0f, 0.0f);
				EntityAlpha(PlayerRoom->Triggerbox[i], 0.2f);
			} else {
				EntityColor(PlayerRoom->Triggerbox[i], 255.0f, 255.0f, 255.0f);
				EntityAlpha(PlayerRoom->Triggerbox[i], 0.0f);
			}
			// test the player in the box's own space, so that the room's turn and scale apply to the box
			TFormPoint(EntityX(Collider), EntityY(Collider), EntityZ(Collider), 0, PlayerRoom->Triggerbox[i]);
			if ((TFormedX() > Mesh_MinX) & (TFormedX() < Mesh_MaxX)) {
				if ((TFormedY() > Mesh_MinY) & (TFormedY() < Mesh_MaxY)) {
					if ((TFormedZ() > Mesh_MinZ) & (TFormedZ() < Mesh_MaxZ)) {
						inside = i;
						break;
					}
				}
			}
		}

		if (inside > -1) return PlayerRoom->TriggerboxName[inside];
	}

	return "";
}

void TeleportEntity(int entity, float x, float y, float z, float customradius, int isglobal, float pickrange, int dir) {
	int pvt = 0, pick = 0;
	// dir = 0 - towards the floor (default)
	// dir = 1 - towrads the ceiling (mostly for PD decal after leaving dimension)

	pvt = CreatePivot();
	PositionEntity(pvt, x, y + 0.05f, z, isglobal);
	if (dir == 0) {
		RotateEntity(pvt, 90.0f, 0.0f, 0.0f);
	} else {
		RotateEntity(pvt, -90.0f, 0.0f, 0.0f);
	}
	pick = EntityPick(pvt, pickrange);
	if (pick != 0) {
		if (dir == 0) {
			PositionEntity(entity, x, PickedY() + customradius + 0.02f, z, isglobal);
		} else {
			PositionEntity(entity, x, PickedY() + customradius - 0.02f, z, isglobal);
		}
		DebugLog("Entity teleported successfully");
	} else {
		PositionEntity(entity, x, y, z, isglobal);
		DebugLog("Warning: no ground found when teleporting an entity");
	}
	FreeEntity(pvt);
	ResetEntity(entity);
	DebugLog("Teleported entity to: " + bbStr(EntityX(entity)) + "/" + bbStr(EntityY(entity)) + "/" + bbStr(EntityZ(entity)));
}
