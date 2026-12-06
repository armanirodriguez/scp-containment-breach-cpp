#include "game.h"

bbArray<std::string> MapName;
bbArray<int> MapRoomID;
bbArray<std::string> MapRoom;

// -------------------------------------------------------------------------------------------------------

void CreateMap() {
	int yhallways = 0, tempheight = 0, placed = 0, temp2 = 0;
	bbRef<Rooms> r2;
	DebugLog("Generating a map using the seed " + RandomSeed);

	I_Zone->Transition[0] = 13;
	I_Zone->Transition[1] = 7;
	I_Zone->HasCustomForest = 0;
	I_Zone->HasCustomMT = 0;

	int x = 0, y = 0, temp = 0;
	int i = 0, x2 = 0, y2 = 0;
	int width = 0, height = 0;

	int zone = 0;

	SeedRnd(GenerateSeedNumber(RandomSeed));

	MapName.dim(MapWidth, MapHeight);

	MapRoomID.dim(ROOM4 + 1);

	x = bbInt(Floor(float(MapWidth >> 1)));
	y = MapHeight - 2; // Rand(3, 5)

	for (i = y; i <= MapHeight - 1; i++) {
		MapTemp(x, i) = 1;
	}

	do {
		width = Rand(10, 15);

		if (double(x) > float(MapWidth) * 0.6f) {
			width = -width;
		} else if (double(x) > float(MapWidth) * 0.4f) {
			x -= width >> 1;
		}

		// make sure the hallway doesn't go outside the array
		if (x + width > MapWidth - 3) {
			// x = -width+MapWidth-4

			width = MapWidth - 3 - x;
		} else if (x + width < 2) {
			// x = 3-width
			width = -x + 2;
		}

		x = bbInt(Min(float(x), float(x + width)));
		width = bbAbs(width);
		for (i = x; i <= x + width; i++) {
			MapTemp(bbInt(Min(float(i), float(MapWidth))), y) = 1;
		}

		height = Rand(3, 4);
		if (y - height < 1) height = y - 1;

		yhallways = Rand(4, 5);

		if (GetZone(y - height) != GetZone(y - height + 1)) height--;

		for (i = 1; i <= yhallways; i++) {
			x2 = bbInt(Max(Min(float(Rand(x, x + width - 1)), float(MapWidth - 2)), 2.0f));
			while (MapTemp(x2, y - 1) || MapTemp(x2 - 1, y - 1) || MapTemp(x2 + 1, y - 1)) {
				x2++;
			}

			if (x2 < x + width) {
				if (i == 1) {
					tempheight = height;
					if (Rand(2) == 1) {
						x2 = x;
					} else {
						x2 = x + width;
					}
				} else {
					tempheight = Rand(1, height);
				}

				for (y2 = y - tempheight; y2 <= y; y2++) {
					if (GetZone(y2) != GetZone(y2 + 1)) { // a room leading from zone to another
						MapTemp(x2, y2) = 255;
					} else {
						MapTemp(x2, y2) = 1;
					}
				}

				if (tempheight == height) temp = x2;
			}
		}

		x = temp;
		y -= height;
	} while (y >= 2);

	int ZoneAmount = 3;
	bbVec<int, 4> Room1Amount, Room2Amount, Room2CAmount, Room3Amount, Room4Amount;

	// count the amount of rooms
	for (y = 1; y <= MapHeight - 1; y++) {
		zone = GetZone(y);

		for (x = 1; x <= MapWidth - 1; x++) {
			if (MapTemp(x, y) > 0) {
				temp = bbInt(Min(float(MapTemp(x + 1, y)), 1.0f) + Min(float(MapTemp(x - 1, y)), 1.0f));
				temp = bbInt(float(temp) + Min(float(MapTemp(x, y + 1)), 1.0f) + Min(float(MapTemp(x, y - 1)), 1.0f));
				if (MapTemp(x, y) < 255) MapTemp(x, y) = temp;
				switch (MapTemp(x, y)) {
					case 1: {
						Room1Amount[zone]++;
						break;
					}
					case 2: {
						if (bbEq(Min(float(MapTemp(x + 1, y)), 1.0f) + Min(float(MapTemp(x - 1, y)), 1.0f), 2.0f)) {
							Room2Amount[zone]++;
						} else if (bbEq(Min(float(MapTemp(x, y + 1)), 1.0f) + Min(float(MapTemp(x, y - 1)), 1.0f), 2.0f)) {
							Room2Amount[zone]++;
						} else {
							Room2CAmount[zone]++;
						}
						break;
					}
					case 3: {
						Room3Amount[zone]++;
						break;
					}
					case 4: {
						Room4Amount[zone]++;
						break;
					}
				}
			}
		}
	}

	// force more room1s (if needed)
	for (i = 0; i <= 2; i++) {
		// need more rooms if there are less than 5 of them
		temp = -Room1Amount[i] + 5;

		if (temp > 0) {
			for (y = MapHeight / ZoneAmount * (2 - i) + 1; y <= bbInt(float(MapHeight / ZoneAmount) * (float(2 - i) + 1.0f) - 2.0f); y++) {
				for (x = 2; x <= MapWidth - 2; x++) {
					if (MapTemp(x, y) == 0) {
						if (bbEq(Min(float(MapTemp(x + 1, y)), 1.0f) + Min(float(MapTemp(x - 1, y)), 1.0f) + Min(float(MapTemp(x, y + 1)), 1.0f) + Min(float(MapTemp(x, y - 1)), 1.0f), 1.0f)) {
							// If Rand(4)=1 Then

							if (MapTemp(x + 1, y)) {
								x2 = x + 1;
								y2 = y;
							} else if (MapTemp(x - 1, y)) {
								x2 = x - 1;
								y2 = y;
							} else if (MapTemp(x, y + 1)) {
								x2 = x;
								y2 = y + 1;
							} else if (MapTemp(x, y - 1)) {
								x2 = x;
								y2 = y - 1;
							}

							placed = 0;
							if (MapTemp(x2, y2) > 1 && MapTemp(x2, y2) < 4) {
								switch (MapTemp(x2, y2)) {
									case 2: {
										if (bbEq(Min(float(MapTemp(x2 + 1, y2)), 1.0f) + Min(float(MapTemp(x2 - 1, y2)), 1.0f), 2.0f)) {
											Room2Amount[i]--;
											Room3Amount[i]++;
											placed = 1;
										} else if (bbEq(Min(float(MapTemp(x2, y2 + 1)), 1.0f) + Min(float(MapTemp(x2, y2 - 1)), 1.0f), 2.0f)) {
											Room2Amount[i]--;
											Room3Amount[i]++;
											placed = 1;
										}
										break;
									}
									case 3: {
										Room3Amount[i]--;
										Room4Amount[i]++;
										placed = 1;
										break;
									}
								}

								if (placed) {
									MapTemp(x2, y2)++;

									MapTemp(x, y) = 1;
									Room1Amount[i]++;

									temp--;
								}
							}
						}
					}
					if (temp == 0) break;
				}
				if (temp == 0) break;
			}
		}
	}

	// force more room4s and room2Cs
	for (i = 0; i <= 2; i++) {
		switch (i) {
			case 2: {
				zone = 2;
				temp2 = MapHeight / 3; // -1
				break;
			}
			case 1: {
				zone = MapHeight / 3 + 1;
				temp2 = bbInt(float(MapHeight) * (2.0f / 3.0f) - 1.0f);
				break;
			}
			case 0: {
				zone = bbInt(float(MapHeight) * (2.0f / 3.0f) + 1.0f);
				temp2 = MapHeight - 2;
				break;
			}
		}

		if (Room4Amount[i] < 1) { // we want at least 1 ROOM4
			DebugLog("forcing a ROOM4 into zone " + bbStr(i));
			temp = 0;

			for (y = zone; y <= temp2; y++) {
				for (x = 2; x <= MapWidth - 2; x++) {
					if (MapTemp(x, y) == 3) {
						// see if adding a ROOM1 is possible
						if (int sel = 0; sel == (MapTemp(x + 1, y) | MapTemp(x + 1, y + 1) | MapTemp(x + 1, y - 1) | MapTemp(x + 2, y))) {
							MapTemp(x + 1, y) = 1;
							temp = 1;
						} else if (sel == (MapTemp(x - 1, y) | MapTemp(x - 1, y + 1) | MapTemp(x - 1, y - 1) | MapTemp(x - 2, y))) {
							MapTemp(x - 1, y) = 1;
							temp = 1;
						} else if (sel == (MapTemp(x, y + 1) | MapTemp(x + 1, y + 1) | MapTemp(x - 1, y + 1) | MapTemp(x, y + 2))) {
							MapTemp(x, y + 1) = 1;
							temp = 1;
						} else if (sel == (MapTemp(x, y - 1) | MapTemp(x + 1, y - 1) | MapTemp(x - 1, y - 1) | MapTemp(x, y - 2))) {
							MapTemp(x, y - 1) = 1;
							temp = 1;
						}
						if (temp == 1) {
							MapTemp(x, y) = 4; // turn this room into a ROOM4
							DebugLog("ROOM4 forced into slot (" + bbStr(x) + ", " + bbStr(y) + ")");
							Room4Amount[i]++;
							Room3Amount[i]--;
							Room1Amount[i]++;
						}
					}
					if (temp == 1) break;
				}
				if (temp == 1) break;
			}

			if (temp == 0) DebugLog("Couldn't place ROOM4 in zone " + bbStr(i));
		}

		if (Room2CAmount[i] < 1) { // we want at least 1 ROOM2C
			DebugLog("forcing a ROOM2C into zone " + bbStr(i));
			temp = 0;

			zone++;
			temp2--;

			for (y = zone; y <= temp2; y++) {
				for (x = 3; x <= MapWidth - 3; x++) {
					if (MapTemp(x, y) == 1) {
						// see if adding some rooms is possible
						if (int sel2 = 1; sel2 == int(MapTemp(x - 1, y) > 0)) {
							if (MapTemp(x, y - 1) + MapTemp(x, y + 1) + MapTemp(x + 2, y) == 0) {
								if (MapTemp(x + 1, y - 2) + MapTemp(x + 2, y - 1) + MapTemp(x + 1, y - 1) == 0) {
									MapTemp(x, y) = 2;
									MapTemp(x + 1, y) = 2;
									DebugLog("ROOM2C forced into slot (" + bbStr(x + 1) + ", " + bbStr(y) + ")");
									MapTemp(x + 1, y - 1) = 1;
									temp = 1;
								} else if (MapTemp(x + 1, y + 2) + MapTemp(x + 2, y + 1) + MapTemp(x + 1, y + 1) == 0) {
									MapTemp(x, y) = 2;
									MapTemp(x + 1, y) = 2;
									DebugLog("ROOM2C forced into slot (" + bbStr(x + 1) + ", " + bbStr(y) + ")");
									MapTemp(x + 1, y + 1) = 1;
									temp = 1;
								}
							}
						} else if (sel2 == int(MapTemp(x + 1, y) > 0)) {
							if (MapTemp(x, y - 1) + MapTemp(x, y + 1) + MapTemp(x - 2, y) == 0) {
								if (MapTemp(x - 1, y - 2) + MapTemp(x - 2, y - 1) + MapTemp(x - 1, y - 1) == 0) {
									MapTemp(x, y) = 2;
									MapTemp(x - 1, y) = 2;
									DebugLog("ROOM2C forced into slot (" + bbStr(x - 1) + ", " + bbStr(y) + ")");
									MapTemp(x - 1, y - 1) = 1;
									temp = 1;
								} else if (MapTemp(x - 1, y + 2) + MapTemp(x - 2, y + 1) + MapTemp(x - 1, y + 1) == 0) {
									MapTemp(x, y) = 2;
									MapTemp(x - 1, y) = 2;
									DebugLog("ROOM2C forced into slot (" + bbStr(x - 1) + ", " + bbStr(y) + ")");
									MapTemp(x - 1, y + 1) = 1;
									temp = 1;
								}
							}
						} else if (sel2 == int(MapTemp(x, y - 1) > 0)) {
							if (MapTemp(x - 1, y) + MapTemp(x + 1, y) + MapTemp(x, y + 2) == 0) {
								if (MapTemp(x - 2, y + 1) + MapTemp(x - 1, y + 2) + MapTemp(x - 1, y + 1) == 0) {
									MapTemp(x, y) = 2;
									MapTemp(x, y + 1) = 2;
									DebugLog("ROOM2C forced into slot (" + bbStr(x) + ", " + bbStr(y + 1) + ")");
									MapTemp(x - 1, y + 1) = 1;
									temp = 1;
								} else if (MapTemp(x + 2, y + 1) + MapTemp(x + 1, y + 2) + MapTemp(x + 1, y + 1) == 0) {
									MapTemp(x, y) = 2;
									MapTemp(x, y + 1) = 2;
									DebugLog("ROOM2C forced into slot (" + bbStr(x) + ", " + bbStr(y + 1) + ")");
									MapTemp(x + 1, y + 1) = 1;
									temp = 1;
								}
							}
						} else if (sel2 == int(MapTemp(x, y + 1) > 0)) {
							if (MapTemp(x - 1, y) + MapTemp(x + 1, y) + MapTemp(x, y - 2) == 0) {
								if (MapTemp(x - 2, y - 1) + MapTemp(x - 1, y - 2) + MapTemp(x - 1, y - 1) == 0) {
									MapTemp(x, y) = 2;
									MapTemp(x, y - 1) = 2;
									DebugLog("ROOM2C forced into slot (" + bbStr(x) + ", " + bbStr(y - 1) + ")");
									MapTemp(x - 1, y - 1) = 1;
									temp = 1;
								} else if (MapTemp(x + 2, y - 1) + MapTemp(x + 1, y - 2) + MapTemp(x + 1, y - 1) == 0) {
									MapTemp(x, y) = 2;
									MapTemp(x, y - 1) = 2;
									DebugLog("ROOM2C forced into slot (" + bbStr(x) + ", " + bbStr(y - 1) + ")");
									MapTemp(x + 1, y - 1) = 1;
									temp = 1;
								}
							}
						}
						if (temp == 1) {
							Room2CAmount[i]++;
							Room2Amount[i]++;
						}
					}
					if (temp == 1) break;
				}
				if (temp == 1) break;
			}

			if (temp == 0) DebugLog("Couldn't place ROOM2C in zone " + bbStr(i));
		}
	}

	int MaxRooms = 55 * MapWidth / 20;
	MaxRooms = bbInt(Max(float(MaxRooms), float(Room1Amount[0] + Room1Amount[1] + Room1Amount[2] + 1)));
	MaxRooms = bbInt(Max(float(MaxRooms), float(Room2Amount[0] + Room2Amount[1] + Room2Amount[2] + 1)));
	MaxRooms = bbInt(Max(float(MaxRooms), float(Room2CAmount[0] + Room2CAmount[1] + Room2CAmount[2] + 1)));
	MaxRooms = bbInt(Max(float(MaxRooms), float(Room3Amount[0] + Room3Amount[1] + Room3Amount[2] + 1)));
	MaxRooms = bbInt(Max(float(MaxRooms), float(Room4Amount[0] + Room4Amount[1] + Room4Amount[2] + 1)));
	MapRoom.dim(ROOM4 + 1, MaxRooms);

	// zone 1 --------------------------------------------------------------------------------------------------

	int min_pos = 1, max_pos = Room1Amount[0] - 1;

	MapRoom(ROOM1, 0) = "start";
	SetRoom("roompj", ROOM1, bbInt(Floor(0.1f * float(Room1Amount[0]))), min_pos, max_pos);
	SetRoom("914", ROOM1, bbInt(Floor(0.3f * float(Room1Amount[0]))), min_pos, max_pos);
	SetRoom("room1archive", ROOM1, bbInt(Floor(0.5f * float(Room1Amount[0]))), min_pos, max_pos);
	SetRoom("room205", ROOM1, bbInt(Floor(0.6f * float(Room1Amount[0]))), min_pos, max_pos);

	MapRoom(ROOM2C, 0) = "lockroom";

	min_pos = 1;
	max_pos = Room2Amount[0] - 1;

	MapRoom(ROOM2, 0) = "room2closets";
	SetRoom("room2testroom2", ROOM2, bbInt(Floor(0.1f * float(Room2Amount[0]))), min_pos, max_pos);
	SetRoom("room2scps", ROOM2, bbInt(Floor(0.2f * float(Room2Amount[0]))), min_pos, max_pos);
	SetRoom("room2storage", ROOM2, bbInt(Floor(0.3f * float(Room2Amount[0]))), min_pos, max_pos);
	SetRoom("room2gw_b", ROOM2, bbInt(Floor(0.4f * float(Room2Amount[0]))), min_pos, max_pos);
	SetRoom("room2sl", ROOM2, bbInt(Floor(0.5f * float(Room2Amount[0]))), min_pos, max_pos);
	SetRoom("room012", ROOM2, bbInt(Floor(0.55f * float(Room2Amount[0]))), min_pos, max_pos);
	SetRoom("room2scps2", ROOM2, bbInt(Floor(0.6f * float(Room2Amount[0]))), min_pos, max_pos);
	SetRoom("room1123", ROOM2, bbInt(Floor(0.7f * float(Room2Amount[0]))), min_pos, max_pos);
	SetRoom("room2elevator", ROOM2, bbInt(Floor(0.85f * float(Room2Amount[0]))), min_pos, max_pos);

	MapRoom(ROOM3, bbInt(Floor(Rnd(0.2f, 0.8f) * float(Room3Amount[0])))) = "room3storage";

	MapRoom(ROOM2C, bbInt(Floor(0.5f * float(Room2CAmount[0])))) = "room1162";

	MapRoom(ROOM4, bbInt(Floor(0.3f * float(Room4Amount[0])))) = "room4info";

	// zone 2 --------------------------------------------------------------------------------------------------

	min_pos = Room1Amount[0];
	max_pos = Room1Amount[0] + Room1Amount[1] - 1;

	SetRoom("room079", ROOM1, bbInt(float(Room1Amount[0]) + Floor(0.15f * float(Room1Amount[1]))), min_pos, max_pos);
	SetRoom("room106", ROOM1, bbInt(float(Room1Amount[0]) + Floor(0.3f * float(Room1Amount[1]))), min_pos, max_pos);
	SetRoom("008", ROOM1, bbInt(float(Room1Amount[0]) + Floor(0.4f * float(Room1Amount[1]))), min_pos, max_pos);
	SetRoom("room035", ROOM1, bbInt(float(Room1Amount[0]) + Floor(0.5f * float(Room1Amount[1]))), min_pos, max_pos);
	SetRoom("coffin", ROOM1, bbInt(float(Room1Amount[0]) + Floor(0.7f * float(Room1Amount[1]))), min_pos, max_pos);

	min_pos = Room2Amount[0];
	max_pos = Room2Amount[0] + Room2Amount[1] - 1;

	MapRoom(ROOM2, bbInt(float(Room2Amount[0]) + Floor(0.1f * float(Room2Amount[1])))) = "room2nuke";
	SetRoom("room2tunnel", ROOM2, bbInt(float(Room2Amount[0]) + Floor(0.25f * float(Room2Amount[1]))), min_pos, max_pos);
	SetRoom("room049", ROOM2, bbInt(float(Room2Amount[0]) + Floor(0.4f * float(Room2Amount[1]))), min_pos, max_pos);
	SetRoom("room2shaft", ROOM2, bbInt(float(Room2Amount[0]) + Floor(0.6f * float(Room2Amount[1]))), min_pos, max_pos);
	SetRoom("testroom", ROOM2, bbInt(float(Room2Amount[0]) + Floor(0.7f * float(Room2Amount[1]))), min_pos, max_pos);
	SetRoom("room2servers", ROOM2, bbInt(float(Room2Amount[0]) + Floor(0.9f * float(Room2Amount[1]))), min_pos, max_pos);

	MapRoom(ROOM3, bbInt(float(Room3Amount[0]) + Floor(0.3f * float(Room3Amount[1])))) = "room513";
	MapRoom(ROOM3, bbInt(float(Room3Amount[0]) + Floor(0.6f * float(Room3Amount[1])))) = "room966";

	MapRoom(ROOM2C, bbInt(float(Room2CAmount[0]) + Floor(0.5f * float(Room2CAmount[1])))) = "room2cpit";

	// zone 3  --------------------------------------------------------------------------------------------------

	MapRoom(ROOM1, Room1Amount[0] + Room1Amount[1] + Room1Amount[2] - 2) = "exit1";
	MapRoom(ROOM1, Room1Amount[0] + Room1Amount[1] + Room1Amount[2] - 1) = "gateaentrance";
	MapRoom(ROOM1, Room1Amount[0] + Room1Amount[1]) = "room1lifts";

	min_pos = Room2Amount[0] + Room2Amount[1];
	max_pos = Room2Amount[0] + Room2Amount[1] + Room2Amount[2] - 1;

	MapRoom(ROOM2, bbInt(float(min_pos) + Floor(0.1f * float(Room2Amount[2])))) = "room2poffices";
	SetRoom("room2cafeteria", ROOM2, bbInt(float(min_pos) + Floor(0.2f * float(Room2Amount[2]))), min_pos, max_pos);
	SetRoom("room2sroom", ROOM2, bbInt(float(min_pos) + Floor(0.3f * float(Room2Amount[2]))), min_pos, max_pos);
	SetRoom("room2servers2", ROOM2, bbInt(float(min_pos) + Floor(0.4f * float(Room2Amount[2]))), min_pos, max_pos);
	SetRoom("room2offices", ROOM2, bbInt(float(min_pos) + Floor(0.45f * float(Room2Amount[2]))), min_pos, max_pos);
	SetRoom("room2offices4", ROOM2, bbInt(float(min_pos) + Floor(0.5f * float(Room2Amount[2]))), min_pos, max_pos);
	SetRoom("room860", ROOM2, bbInt(float(min_pos) + Floor(0.6f * float(Room2Amount[2]))), min_pos, max_pos);
	SetRoom("medibay", ROOM2, bbInt(float(min_pos) + Floor(0.7f * float(Room2Amount[2]))), min_pos, max_pos);
	SetRoom("room2poffices2", ROOM2, bbInt(float(min_pos) + Floor(0.8f * float(Room2Amount[2]))), min_pos, max_pos);
	SetRoom("room2offices2", ROOM2, bbInt(float(min_pos) + Floor(0.9f * float(Room2Amount[2]))), min_pos, max_pos);

	MapRoom(ROOM2C, Room2CAmount[0] + Room2CAmount[1]) = "room2ccont";
	MapRoom(ROOM2C, Room2CAmount[0] + Room2CAmount[1] + 1) = "lockroom2";

	MapRoom(ROOM3, bbInt(float(Room3Amount[0] + Room3Amount[1]) + Floor(0.3f * float(Room3Amount[2])))) = "room3servers";
	MapRoom(ROOM3, bbInt(float(Room3Amount[0] + Room3Amount[1]) + Floor(0.7f * float(Room3Amount[2])))) = "room3servers2";
	// MapRoom(ROOM3, Room3Amount[0]+Room3Amount[1]) = "room3gw"
	MapRoom(ROOM3, bbInt(float(Room3Amount[0] + Room3Amount[1]) + Floor(0.5f * float(Room3Amount[2])))) = "room3offices";

	// ----------------------- luodaan kartta --------------------------------

	temp = 0;
	bbRef<Rooms> r;
	float spacing = 8.0f;
	for (y = MapHeight - 1; y >= 1; y--) {
		// zone% = GetZone(y)

		if (y < MapHeight / 3 + 1) {
			zone = 3;
		} else if (double(y) < float(MapHeight) * (2.0f / 3.0f)) { // -1
			zone = 2;
		} else {
			zone = 1;
		}

		for (x = 1; x <= MapWidth - 2; x++) {
			if (MapTemp(x, y) == 255) {
				if (y > MapHeight >> 1) { // zone = 2
					r = CreateRoom(zone, ROOM2, float(x * 8), 0.0f, float(y * 8), "checkpoint1");
				} else { // If zone = 3
					r = CreateRoom(zone, ROOM2, float(x * 8), 0.0f, float(y * 8), "checkpoint2");
				}
			} else if (MapTemp(x, y) > 0) {
				temp = bbInt(Min(float(MapTemp(x + 1, y)), 1.0f) + Min(float(MapTemp(x - 1, y)), 1.0f) + Min(float(MapTemp(x, y + 1)), 1.0f) + Min(float(MapTemp(x, y - 1)), 1.0f));

				switch (temp) { // viereisiss? ruuduissa olevien huoneiden m??r?
					case 1: {
						if (MapRoomID(ROOM1) < MaxRooms && MapName(x, y) == "") {
							if (MapRoom(ROOM1, MapRoomID(ROOM1)) != "") MapName(x, y) = MapRoom(ROOM1, MapRoomID(ROOM1));
						}

						r = CreateRoom(zone, ROOM1, float(x * 8), 0.0f, float(y * 8), MapName(x, y));
						if (MapTemp(x, y + 1)) {
							r->angle = 180;
							TurnEntity(r->obj, 0.0f, float(r->angle), 0.0f);
						} else if (MapTemp(x - 1, y)) {
							r->angle = 270;
							TurnEntity(r->obj, 0.0f, float(r->angle), 0.0f);
						} else if (MapTemp(x + 1, y)) {
							r->angle = 90;
							TurnEntity(r->obj, 0.0f, float(r->angle), 0.0f);
						} else {
							r->angle = 0;
						}
						MapRoomID(ROOM1)++;
						break;
					}
					case 2: {
						if (MapTemp(x - 1, y) > 0 && MapTemp(x + 1, y) > 0) {
							if (MapRoomID(ROOM2) < MaxRooms && MapName(x, y) == "") {
								if (MapRoom(ROOM2, MapRoomID(ROOM2)) != "") MapName(x, y) = MapRoom(ROOM2, MapRoomID(ROOM2));
							}
							r = CreateRoom(zone, ROOM2, float(x * 8), 0.0f, float(y * 8), MapName(x, y));
							if (Rand(2) == 1) {
								r->angle = 90;
							} else {
								r->angle = 270;
							}
							TurnEntity(r->obj, 0.0f, float(r->angle), 0.0f);
							MapRoomID(ROOM2)++;
						} else if (MapTemp(x, y - 1) > 0 && MapTemp(x, y + 1) > 0) {
							if (MapRoomID(ROOM2) < MaxRooms && MapName(x, y) == "") {
								if (MapRoom(ROOM2, MapRoomID(ROOM2)) != "") MapName(x, y) = MapRoom(ROOM2, MapRoomID(ROOM2));
							}
							r = CreateRoom(zone, ROOM2, float(x * 8), 0.0f, float(y * 8), MapName(x, y));
							if (Rand(2) == 1) {
								r->angle = 180;
							} else {
								r->angle = 0;
							}
							TurnEntity(r->obj, 0.0f, float(r->angle), 0.0f);
							MapRoomID(ROOM2)++;
						} else {
							if (MapRoomID(ROOM2C) < MaxRooms && MapName(x, y) == "") {
								if (MapRoom(ROOM2C, MapRoomID(ROOM2C)) != "") MapName(x, y) = MapRoom(ROOM2C, MapRoomID(ROOM2C));
							}

							if (MapTemp(x - 1, y) > 0 && MapTemp(x, y + 1) > 0) {
								r = CreateRoom(zone, ROOM2C, float(x * 8), 0.0f, float(y * 8), MapName(x, y));
								r->angle = 180;
								TurnEntity(r->obj, 0.0f, float(r->angle), 0.0f);
							} else if (MapTemp(x + 1, y) > 0 && MapTemp(x, y + 1) > 0) {
								r = CreateRoom(zone, ROOM2C, float(x * 8), 0.0f, float(y * 8), MapName(x, y));
								r->angle = 90;
								TurnEntity(r->obj, 0.0f, float(r->angle), 0.0f);
							} else if (MapTemp(x - 1, y) > 0 && MapTemp(x, y - 1) > 0) {
								r = CreateRoom(zone, ROOM2C, float(x * 8), 0.0f, float(y * 8), MapName(x, y));
								TurnEntity(r->obj, 0.0f, 270.0f, 0.0f);
								r->angle = 270;
							} else {
								r = CreateRoom(zone, ROOM2C, float(x * 8), 0.0f, float(y * 8), MapName(x, y));
							}
							MapRoomID(ROOM2C)++;
						}
						break;
					}
					case 3: {
						if (MapRoomID(ROOM3) < MaxRooms && MapName(x, y) == "") {
							if (MapRoom(ROOM3, MapRoomID(ROOM3)) != "") MapName(x, y) = MapRoom(ROOM3, MapRoomID(ROOM3));
						}

						r = CreateRoom(zone, ROOM3, float(x * 8), 0.0f, float(y * 8), MapName(x, y));
						if (!MapTemp(x, y - 1)) {
							TurnEntity(r->obj, 0.0f, 180.0f, 0.0f);
							r->angle = 180;
						} else if (!MapTemp(x - 1, y)) {
							TurnEntity(r->obj, 0.0f, 90.0f, 0.0f);
							r->angle = 90;
						} else if (!MapTemp(x + 1, y)) {
							TurnEntity(r->obj, 0.0f, -90.0f, 0.0f);
							r->angle = 270;
						}
						MapRoomID(ROOM3)++;
						break;
					}
					case 4: {
						if (MapRoomID(ROOM4) < MaxRooms && MapName(x, y) == "") {
							if (MapRoom(ROOM4, MapRoomID(ROOM4)) != "") MapName(x, y) = MapRoom(ROOM4, MapRoomID(ROOM4));
						}

						r = CreateRoom(zone, ROOM4, float(x * 8), 0.0f, float(y * 8), MapName(x, y));
						MapRoomID(ROOM4)++;
						break;
					}
				}
			}
		}
	}

	r = CreateRoom(0, ROOM1, float((MapWidth - 1) * 8), 500.0f, 8.0f, "gatea");
	MapRoomID(ROOM1)++;

	r = CreateRoom(0, ROOM1, float((MapWidth - 1) * 8), 0.0f, float((MapHeight - 1) * 8), "pocketdimension");
	MapRoomID(ROOM1)++;

	if (IntroEnabled) {
		r = CreateRoom(0, ROOM1, 8.0f, 0.0f, float((MapHeight - 1) * 8), "173");
		MapRoomID(ROOM1)++;
	}

	r = CreateRoom(0, ROOM1, 8.0f, 800.0f, 0.0f, "dimension1499");
	MapRoomID(ROOM1)++;

	for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
		PreventRoomOverlap(r);
	}

	if (0) {
		do {
			Cls();
			for (x = 0; x <= MapWidth - 1; x++) {
				for (y = 0; y <= MapHeight - 1; y++) {
					if (MapTemp(x, y) == 0) {
						zone = GetZone(y);

						Color(50 * zone, 50 * zone, 50 * zone);
						Rect(x * 32, y * 32, 30, 30);
					} else {
						if (MapTemp(x, y) == 255) {
							Color(0, 200, 0);
						} else if (MapTemp(x, y) == 4) {
							Color(50, 50, 255);
						} else if (MapTemp(x, y) == 3) {
							Color(50, 255, 255);
						} else if (MapTemp(x, y) == 2) {
							Color(255, 255, 50);
						} else {
							Color(255, 255, 255);
						}
						Rect(x * 32, y * 32, 30, 30);
					}
				}
			}

			for (x = 0; x <= MapWidth - 1; x++) {
				for (y = 0; y <= MapHeight - 1; y++) {
					if ((MouseX() > x * 32) & (MouseX() < x * 32 + 32)) {
						if ((MouseY() > y * 32) & (MouseY() < y * 32 + 32)) {
							Color(255, 0, 0);
						} else {
							Color(200, 200, 200);
						}
					} else {
						Color(200, 200, 200);
					}

					if (MapTemp(x, y) > 0) {
						Text(x * 32 + 2, y * 32 + 2, bbStr(MapTemp(x, y)) + " " + MapName(x, y));
					}
				}
			}

			Flip();
		} while (!KeyHit(28));
	}

	for (y = 0; y <= MapHeight; y++) {
		for (x = 0; x <= MapWidth; x++) {
			MapTemp(x, y) = bbInt(Min(float(MapTemp(x, y)), 1.0f));
		}
	}

	bbRef<Doors> d;
	int shouldSpawnDoor = 0;
	for (y = MapHeight; y >= 0; y--) {
		if (y < I_Zone->Transition[1] - 1) {
			zone = 3;
		} else if (y >= I_Zone->Transition[1] - 1 && y < I_Zone->Transition[0] - 1) {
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

				for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
					r->angle = bbInt(WrapAngle(float(r->angle)));
					if (bbInt(r->x / 8.0f) == x && bbInt(r->z / 8.0f) == y) {
						shouldSpawnDoor = 0;
						switch (r->RoomTemplate->Shape) {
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
						switch (r->RoomTemplate->Shape) {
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

	for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
		// If r\angle >= 360
		//    r\angle = r\angle-360
		// EndIf
		r->angle = bbInt(WrapAngle(float(r->angle)));
		r->Adjacent[0] = nullptr;
		r->Adjacent[1] = nullptr;
		r->Adjacent[2] = nullptr;
		r->Adjacent[3] = nullptr;
		for (r2 = bbFirst<Rooms>(); r2 != nullptr; r2 = bbAfter(r2)) {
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
}

int SetRoom(std::string room_name, int room_type, int pos, int min_pos, int max_pos) { // place a room without overwriting others

	if (max_pos < min_pos) {
		DebugLog("Can't place " + room_name);
		return 0;
	}

	DebugLog("--- SETROOM: " + Upper(room_name) + " ---");
	int looped = 0, can_place = 0;
	looped = 0;
	can_place = 1;
	while (MapRoom(room_type, pos) != "") {
		DebugLog("found " + MapRoom(room_type, pos));
		pos++;
		if (pos > max_pos) {
			if (looped == 0) {
				pos = min_pos + 1;
				looped = 1;
			} else {
				can_place = 0;
				break;
			}
		}
	}
	DebugLog(room_name + " " + bbStr(pos));
	if (can_place == 1) {
		DebugLog("--------------");
		MapRoom(room_type, pos) = room_name;
		return 1;
	} else {
		DebugLog("couldn't place " + room_name);
		return 0;
	}
	return 0;
}

int GetZone(int y) {
	return bbInt(Min(Floor(float(MapWidth - y) / float(MapWidth) * float(ZONEAMOUNT)), float(ZONEAMOUNT - 1)));
}
