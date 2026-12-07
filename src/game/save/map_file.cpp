#include "game.h"

void LoadMap(std::string file) {
	bbRef<Forest> fr;
	bbRef<Room> r2;
	CatchErrors("Uncaught (LoadMap)");
	int f = 0, x = 0, y = 0;
	std::string name;
	int angle = 0;
	float prob = 0.0f;
	bbRef<Room> r;
	bbRef<RoomTemplate> rt;
	bbRef<Event> e;
	int roomamount = 0, forestpieceamount = 0, mtpieceamount = 0, i = 0;

	f = ReadFile(file);
	DebugLog(file);

	MapTemp.dim(MapWidth + 1, MapHeight + 1);
	MapFound.dim(MapWidth + 1, MapHeight + 1);
	CoffinDistance = 100.0f;

	for (x = 0; x <= MapWidth + 1; x++) {
		for (y = 0; y <= MapHeight + 1; y++) {
			MapTemp(x, y) = 0;
			MapFound(x, y) = 0;
		}
	}

	if (Right(file, 6) == "cbmap2") {
		ReadLine(f);
		ReadLine(f);
		I_Zone->Transition[0] = ReadByte(f);
		I_Zone->Transition[1] = ReadByte(f);
		roomamount = ReadInt(f);
		forestpieceamount = ReadInt(f);
		mtpieceamount = ReadInt(f);

		// a map without forest or tunnel pieces gets the generated ones, also after a custom map that had them
		I_Zone->HasCustomForest = int(forestpieceamount > 0);
		I_Zone->HasCustomMT = int(mtpieceamount > 0);

		// Facility rooms
		for (i = 0; i <= roomamount - 1; i++) {
			r = nullptr; // an unknown room name must not attach its event to the previous room
			x = ReadByte(f);
			y = ReadByte(f);
			name = Lower(ReadString(f));

			angle = bbInt(float(ReadByte(f)) * 90.0f);

			DebugLog(bbStr(x) + ", " + bbStr(y) + ": " + name);
			DebugLog("angle: " + bbStr(angle));

			for (rt = bbFirst<RoomTemplate>(); rt != nullptr; rt = bbAfter(rt)) {
				if (Lower(rt->Name) == name) {
					r = CreateRoom(0, rt->Shape, float(MapWidth - x) * 8.0f, 0.0f, float(y) * 8.0f, name);
					DebugLog("createroom");

					r->angle = angle;
					if (r->angle != 90 && r->angle != 270) {
						r->angle += 180;
					}
					r->angle = bbInt(WrapAngle(float(r->angle)));

					TurnEntity(r->obj, 0.0f, float(r->angle), 0.0f);

					MapTemp(MapWidth - x, y) = 1;

					break;
				}
			}

			name = ReadString(f);
			prob = ReadFloat(f);

			if (r != nullptr) {
				if (prob > 0.0f) {
					if (Rnd(0.0f, 1.0f) <= prob) {
						e = bbNew<Event>();
						e->EventName = name;
						e->room = r;
					}
				} else if (bbEq(prob, 0.0f) && name != "") {
					e = bbNew<Event>();
					e->EventName = name;
					e->room = r;
				}
			}
		}

		bbRef<Room> ForestRoom;
		for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
			if (r->roomTemplate->Name == "room860") {
				ForestRoom = r;
				break;
			}
		}

		if (ForestRoom != nullptr && forestpieceamount > 0) {
			fr = bbNew<Forest>();
		}

		// Forest rooms
		for (i = 0; i <= forestpieceamount - 1; i++) {
			x = ReadByte(f);
			y = ReadByte(f);
			name = Lower(ReadString(f));

			angle = ReadByte(f);

			DebugLog(bbStr(x) + ", " + bbStr(y) + ": " + name);
			DebugLog("angle: " + bbStr(angle));

			if (angle != 0 && angle != 2) {
				angle += 2;
			}
			angle++;
			if (angle > 3) {
				angle = angle % 4;
			}

			x = gridsize - 1 - x;

			if (fr != nullptr) {
				// 1,2,3,4 = ROOM1
				// 5,6,7,8 = ROOM2
				// 9,10,11,12 = ROOM2C
				// 13,14,15,16 = ROOM3
				// 17,18,19,20 = ROOM4
				// 21,22,23,24 = DOORROOM
				if (name == "scp-860-1 endroom") {
					fr->grid[y * gridsize + x] = 1 + angle;
				} else if (name == "scp-860-1 path") {
					fr->grid[y * gridsize + x] = 5 + angle;
				} else if (name == "scp-860-1 corner") {
					fr->grid[y * gridsize + x] = 9 + angle;
				} else if (name == "scp-860-1 t-shaped path") {
					fr->grid[y * gridsize + x] = 13 + angle;
				} else if (name == "scp-860-1 4-way path") {
					fr->grid[y * gridsize + x] = 17 + angle;
				} else if (name == "scp-860-1 door") {
					fr->grid[y * gridsize + x] = 21 + angle;
				}
				DebugLog("created forest piece " + Chr(34) + name + Chr(34) + " successfully");
			}
		}

		if (fr != nullptr) {
			ForestRoom->fr = fr;
			PlaceForest_MapCreator(ForestRoom->fr, ForestRoom->x, ForestRoom->y + 30.0f, ForestRoom->z, ForestRoom);
		}

		bbRef<Room> MTRoom;
		for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
			if (r->roomTemplate->Name == "room2tunnel") {
				MTRoom = r;
				break;
			}
		}

		if (MTRoom != nullptr && mtpieceamount > 0) {
			MTRoom->grid = bbNew<Grid>();
		}

		// Maintenance tunnels rooms
		for (i = 0; i <= mtpieceamount - 1; i++) {
			x = ReadByte(f);
			y = ReadByte(f);
			name = Lower(ReadString(f));

			angle = ReadByte(f);

			DebugLog(bbStr(x) + ", " + bbStr(y) + ": " + name);
			DebugLog("angle: " + bbStr(angle));

			if (angle != 1 && angle != 3) {
				angle += 2;
			}
			if (name == "maintenance tunnel corner" || name == "maintenance tunnel t-shaped room") {
				angle += 3;
			}
			if (angle > 3) {
				angle = angle % 4;
			}

			x = gridsz - 1 - x;

			if (MTRoom != nullptr) {
				if (name == "maintenance tunnel endroom") {
					MTRoom->grid->grid[x + y * gridsz] = ROOM1;
				} else if (name == "maintenance tunnel corridor") {
					MTRoom->grid->grid[x + y * gridsz] = ROOM2;
				} else if (name == "maintenance tunnel corner") {
					MTRoom->grid->grid[x + y * gridsz] = ROOM2C;
				} else if (name == "maintenance tunnel t-shaped room") {
					MTRoom->grid->grid[x + y * gridsz] = ROOM3;
				} else if (name == "maintenance tunnel 4-way room") {
					MTRoom->grid->grid[x + y * gridsz] = ROOM4;
				} else if (name == "maintenance tunnel elevator") {
					MTRoom->grid->grid[x + y * gridsz] = ROOM4 + 1;
				} else if (name == "maintenance tunnel generator room") {
					MTRoom->grid->grid[x + y * gridsz] = ROOM4 + 2;
				}
				MTRoom->grid->angles[x + y * gridsz] = angle;
				DebugLog("created mtunnel piece " + Chr(34) + name + Chr(34) + " successfully");
			}
		}

		// If MTRoom<>Null Then
		//	PlaceGrid_MapCreator(MTRoom)
		// EndIf
	} else {
		I_Zone->Transition[0] = 13;
		I_Zone->Transition[1] = 7;
		I_Zone->HasCustomForest = 0;
		I_Zone->HasCustomMT = 0;
		while (!Eof(f)) {
			r = nullptr; // an unknown room name must not attach its event to the previous room
			x = ReadByte(f);
			y = ReadByte(f);
			name = Lower(ReadString(f));

			angle = bbInt(float(ReadByte(f)) * 90.0f);

			DebugLog(bbStr(x) + ", " + bbStr(y) + ": " + name);
			DebugLog("angle: " + bbStr(angle));

			for (rt = bbFirst<RoomTemplate>(); rt != nullptr; rt = bbAfter(rt)) {
				if (Lower(rt->Name) == name) {
					r = CreateRoom(0, rt->Shape, float(MapWidth - x) * 8.0f, 0.0f, float(y) * 8.0f, name);
					DebugLog("createroom");

					r->angle = angle;
					if (r->angle != 90 && r->angle != 270) {
						r->angle += 180;
					}
					r->angle = bbInt(WrapAngle(float(r->angle)));

					TurnEntity(r->obj, 0.0f, float(r->angle), 0.0f);

					MapTemp(MapWidth - x, y) = 1;

					break;
				}
			}

			name = ReadString(f);
			prob = ReadFloat(f);

			if (r != nullptr) {
				if (prob > 0.0f) {
					if (Rnd(0.0f, 1.0f) <= prob) {
						e = bbNew<Event>();
						e->EventName = name;
						e->room = r;
					}
				} else if (bbEq(prob, 0.0f) && name != "") {
					e = bbNew<Event>();
					e->EventName = name;
					e->room = r;
				}
			}
		}
	}

	CloseFile(f);

	int temp = 0, zone = 0;
	float spacing = 8.0f;
	int shouldSpawnDoor = 0;
	bbRef<Door> d;
	for (y = MapHeight; y >= 0; y--) {
		if (y < I_Zone->Transition[1]) {
			zone = 3;
		} else if (y >= I_Zone->Transition[1] && y < I_Zone->Transition[0]) {
			zone = 2;
		} else {
			zone = 1;
		}

		for (x = MapWidth; x >= 0; x--) {
			if (MapTemp(x, y) > 0) {
				if (zone == 2) {
					temp = 2;
				} else {
					temp = 0;
				}

				for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
					r->angle = bbInt(WrapAngle(float(r->angle)));
					if (bbInt(r->x / 8.0f) == x && bbInt(r->z / 8.0f) == y) {
						shouldSpawnDoor = 0;
						switch (r->roomTemplate->Shape) {
							case ROOM1: {
								if (r->angle == 90) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							case ROOM2: {
								if (r->angle == 90 || r->angle == 270) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							case ROOM2C: {
								if (r->angle == 0 || r->angle == 90) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							case ROOM3: {
								if (r->angle == 0 || r->angle == 180 || r->angle == 90) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							default: {
								shouldSpawnDoor = 1;
							}
						}
						if (shouldSpawnDoor) {
							if (x + 1 < MapWidth + 1) {
								if (MapTemp(x + 1, y) > 0) {
									d = CreateDoor(r->zone, float(x) * spacing + spacing / 2.0f, 0.0f, float(y) * spacing, 90.0f, r, bbInt(Max(float(Rand(-3, 1)), 0.0f)), temp);
									r->AdjDoor[0] = d;
								}
							}
						}

						shouldSpawnDoor = 0;
						switch (r->roomTemplate->Shape) {
							case ROOM1: {
								if (r->angle == 180) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							case ROOM2: {
								if (r->angle == 0 || r->angle == 180) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							case ROOM2C: {
								if (r->angle == 180 || r->angle == 90) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							case ROOM3: {
								if (r->angle == 180 || r->angle == 90 || r->angle == 270) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							default: {
								shouldSpawnDoor = 1;
							}
						}
						if (shouldSpawnDoor) {
							if (y + 1 < MapHeight + 1) {
								if (MapTemp(x, y + 1) > 0) {
									d = CreateDoor(r->zone, float(x) * spacing, 0.0f, float(y) * spacing + spacing / 2.0f, 0.0f, r, bbInt(Max(float(Rand(-3, 1)), 0.0f)), temp);
									r->AdjDoor[3] = d;
								}
							}
						}

						break;
					}
				}
			}
		}
	}

	// r = CreateRoom(0, ROOM1, 8, 0, (MapHeight-1) * 8, "173")
	// r = CreateRoom(0, ROOM1, (MapWidth-1) * 8, 0, (MapHeight-1) * 8, "pocketdimension")
	// r = CreateRoom(0, ROOM1, 0, 0, 8, "gatea")
	if (IntroEnabled) r = CreateRoom(0, ROOM1, 8.0f, 0.0f, float((MapHeight + 2) * 8), "173");
	r = CreateRoom(0, ROOM1, float((MapWidth + 2) * 8), 0.0f, float((MapHeight + 2) * 8), "pocketdimension");
	r = CreateRoom(0, ROOM1, 0.0f, 500.0f, -16.0f, "gatea");
	r = CreateRoom(0, ROOM1, -16.0f, 800.0f, 0.0f, "dimension1499");

	CreateEvent("173", "173", 0);
	CreateEvent("pocketdimension", "pocketdimension", 0);
	CreateEvent("gatea", "gatea", 0);
	CreateEvent("dimension1499", "dimension1499", 0);

	for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
		r->Adjacent[0] = nullptr;
		r->Adjacent[1] = nullptr;
		r->Adjacent[2] = nullptr;
		r->Adjacent[3] = nullptr;
		for (r2 = bbFirst<Room>(); r2 != nullptr; r2 = bbAfter(r2)) {
			if (r != r2) {
				if (bbEq(r2->z, r->z)) {
					if (bbEq(r2->x, r->x + 8.0f)) {
						r->Adjacent[0] = r2;
						if (r->AdjDoor[0] == nullptr) r->AdjDoor[0] = r2->AdjDoor[2];
					} else if (bbEq(r2->x, r->x - 8.0f)) {
						r->Adjacent[2] = r2;
						if (r->AdjDoor[2] == nullptr) r->AdjDoor[2] = r2->AdjDoor[0];
					}
				} else if (bbEq(r2->x, r->x)) {
					if (bbEq(r2->z, r->z - 8.0f)) {
						r->Adjacent[1] = r2;
						if (r->AdjDoor[1] == nullptr) r->AdjDoor[1] = r2->AdjDoor[3];
					} else if (bbEq(r2->z, r->z + 8.0f)) {
						r->Adjacent[3] = r2;
						if (r->AdjDoor[3] == nullptr) r->AdjDoor[3] = r2->AdjDoor[1];
					}
				}
			}
			if (r->Adjacent[0] != nullptr && r->Adjacent[1] != nullptr && r->Adjacent[2] != nullptr && r->Adjacent[3] != nullptr) break;
		}
	}

	for (x = 0; x <= MapWidth + 1; x++) {
		for (y = 0; y <= MapHeight + 1; y++) {
			if (MapTemp(x, y) > 0) {
				DebugLog("MapTemp(" + bbStr(x) + "," + bbStr(y) + ") = True");
			} else {
				DebugLog("MapTemp(" + bbStr(x) + "," + bbStr(y) + ") = False");
			}
		}
	}

	spawnRoomNpcs(game()); // the NPCs that mods put in rooms (Data/rooms.ini), now that every room is turned
	dumpWorld("LoadMap");
	CatchErrors("LoadMap");
}
