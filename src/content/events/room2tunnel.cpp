#include "game.h"
#include "content/register_base.h"

// The update handler of the event room2tunnel, the maintenance tunnel maze (docs/ARCHITECTURE.md 7.5), in a file of
// its own because it is over about 300 lines. extract.py moves it here from the event chain in
// event/update_events.cpp with the job tools/refactor/jobs/M23/room2tunnel.json. The handler is the body of its
// branch, token for token.

static EventFlow updateRoom2tunnel(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &ia = s.ia;
	int &ib = s.ib;
	int &ic = s.ic;
	int &id = s.id;
	int &tempInt = s.tempInt;
	int &tempInt2 = s.tempInt2;
	int &ix = s.ix;
	int &iy = s.iy;
	int &oldSeed = s.oldSeed;
	int &dir = s.dir;
	int &firstX = s.firstX;
	int &lastX = s.lastX;
	int &firstY = s.firstY;
	int &lastY = s.lastY;
	bbRef<Door> &dr = s.dr;
	bbRef<WayPoint> &wayp = s.wayp;
	bbRef<Decal> &de = s.de;
	bbVec<int, 8> &Meshes = s.Meshes;
	float &dist = s.dist;
	int &i = s.i;
	int &temp = s.temp;
	bbRef<Room> &r = s.r;
	bbRef<Item> &it = s.it;
	float &x = s.x;

	if ((EntityY(Collider, 1) >= 8.0f) & (EntityY(Collider, 1) <= 12.0f)) {
		if ((EntityX(Collider, 1) >= e->room->x - 6.0f) & (EntityX(Collider, 1) <= e->room->x + 2.0f * float(gridsz) + 6.0f)) {
			if ((EntityZ(Collider, 1) >= e->room->z - 6.0f) & (EntityZ(Collider, 1) <= e->room->z + 2.0f * float(gridsz) + 6.0f)) {
				PlayerRoom = e->room;
			}
		}
	}

	if (PlayerRoom == e->room) {

		if (I_Zone->HasCustomMT) {
			if (e->room->grid->Meshes[0] == 0) {
				PlaceGrid_MapCreator(e->room);
			}
		}

		if (e->room->grid == nullptr) {
			e->room->grid = bbNew<Grid>();

			oldSeed = RndSeed();
			SeedRnd(GenerateSeedNumber(RandomSeed));

			dir = Rand(0, 1) << 1;
			// 0 = right
			// 1 = up
			// 2 = left
			// 3 = down

			ix = gridsz / 2 + Rand(-2, 2);
			iy = gridsz / 2 + Rand(-2, 2);

			e->room->grid->grid[ix + iy * gridsz] = 1;

			if (dir == 2) {
				e->room->grid->grid[ix + 1 + iy * gridsz] = 1;
			} else {
				e->room->grid->grid[ix - 1 + iy * gridsz] = 1;
			}

			int count = 2;

			while (count < 100) {
				int tmp4 = Rand(1, 5);
				tempInt = bbShl(tmp4, Rand(1, 2));
				for (i = 1; i <= tempInt; i++) {
					tempInt2 = 1;

					switch (dir) {
						case 0: {
							if (ix < gridsz - 2 - i % 2) {
								ix++;
							} else {
								tempInt2 = 0;
							}
							break;
						}
						case 1: {
							if (iy < gridsz - 2 - i % 2) {
								iy++;
							} else {
								tempInt2 = 0;
							}
							break;
						}
						case 2: {
							if (ix > 1 + i % 2) {
								ix--;
							} else {
								tempInt2 = 0;
							}
							break;
						}
						case 3: {
							if (iy > 1 + i % 2) {
								iy--;
							} else {
								tempInt2 = 0;
							}
							break;
						}
					}

					if (tempInt2) {
						if (e->room->grid->grid[ix + iy * gridsz] == 0) {
							e->room->grid->grid[ix + iy * gridsz] = 1;
							count++;
						}
					} else {
						break;
					}
				}
				dir += (Rand(0, 1) << 1) - 1;
				while (dir < 0) {
					dir += 4;
				}
				while (dir > 3) {
					dir -= 4;
				}
			}

			// generate the tunnels
			for (iy = 0; iy <= gridsz - 1; iy++) {
				for (ix = 0; ix <= gridsz - 1; ix++) {
					if (e->room->grid->grid[ix + iy * gridsz] > 0) {
						e->room->grid->grid[ix + iy * gridsz] = int(e->room->grid->grid[ix + (iy + 1) * gridsz] > 0) + int(e->room->grid->grid[ix + (iy - 1) * gridsz] > 0) + int(e->room->grid->grid[ix + 1 + iy * gridsz] > 0) + int(e->room->grid->grid[ix - 1 + iy * gridsz] > 0);
					}
				}
			}

			int maxX = gridsz - 1;
			int canRetry = 0;

			for (ix = 0; ix <= maxX; ix++) {
				for (iy = 0; iy <= gridsz - 1; iy++) {
					if (e->room->grid->grid[ix + 1 + iy * gridsz] > 0) {
						maxX = ix;
						if (e->room->grid->grid[ix + 1 + (iy + 1) * gridsz] < 3 && e->room->grid->grid[ix + 1 + (iy - 1) * gridsz] < 3) {
							canRetry = 1;
							if (Rand(0, 1) == 1) {
								e->room->grid->grid[ix + 1 + iy * gridsz] = e->room->grid->grid[ix + 1 + iy * gridsz] + 1;
								e->room->grid->grid[ix + iy * gridsz] = 7; // generator room
								canRetry = 0;
								break;
							}
						}
					}
				}
				if (canRetry) ix--;
			}

			firstX = -1;
			lastY = -1;
			firstX = -1;
			lastY = -1;

			for (iy = 0; iy <= gridsz - 1; iy++) {
				for (ix = 0; ix <= gridsz - 1; ix++) {
					if (e->room->grid->grid[ix + iy * gridsz] == 2) {
						if (e->room->grid->grid[ix + 1 + iy * gridsz] > 0 && e->room->grid->grid[ix - 1 + iy * gridsz] > 0) { // horizontal
							if (firstX == -1 || firstY == -1) {
								if (e->room->grid->grid[ix - 1 + iy * gridsz] < 3 && e->room->grid->grid[ix + 1 + iy * gridsz] < 3 && e->room->grid->grid[ix + (iy - 1) * gridsz] < 3 && e->room->grid->grid[ix + (iy + 1) * gridsz] < 3) {
									if (e->room->grid->grid[ix - 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix + 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix + 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix - 1 + (iy + 1) * gridsz] < 1) {
										firstX = ix;
										firstY = iy;
									}
								}
							}
							if (e->room->grid->grid[ix - 1 + iy * gridsz] < 3 && e->room->grid->grid[ix + 1 + iy * gridsz] < 3 && e->room->grid->grid[ix + (iy - 1) * gridsz] < 3 && e->room->grid->grid[ix + (iy + 1) * gridsz] < 3) {
								if (e->room->grid->grid[ix - 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix + 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix + 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix - 1 + (iy + 1) * gridsz] < 1) {
									lastX = ix;
									lastY = iy;
								}
							}
						} else if (e->room->grid->grid[ix + (iy + 1) * gridsz] > 0 && e->room->grid->grid[ix + (iy - 1) * gridsz] > 0) { // vertical
							if (firstX == -1 || firstY == -1) {
								if (e->room->grid->grid[ix - 1 + iy * gridsz] < 3 && e->room->grid->grid[ix + 1 + iy * gridsz] < 3 && e->room->grid->grid[ix + (iy - 1) * gridsz] < 3 && e->room->grid->grid[ix + (iy + 1) * gridsz] < 3) {
									if (e->room->grid->grid[ix - 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix + 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix + 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix - 1 + (iy + 1) * gridsz] < 1) {
										firstX = ix;
										firstY = iy;
									}
								}
							}
							if (e->room->grid->grid[ix - 1 + iy * gridsz] < 3 && e->room->grid->grid[ix + 1 + iy * gridsz] < 3 && e->room->grid->grid[ix + (iy - 1) * gridsz] < 3 && e->room->grid->grid[ix + (iy + 1) * gridsz] < 3) {
								if (e->room->grid->grid[ix - 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix + 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix + 1 + (iy - 1) * gridsz] < 1 && e->room->grid->grid[ix - 1 + (iy + 1) * gridsz] < 1) {
									lastX = ix;
									lastY = iy;
								}
							}
						}
					}
				}
			}

			if (lastX == firstX && lastY == firstY) {
				RuntimeError("The maintenance tunnels could not be generated properly!");
			}

			// place the tunnels

			for (i = 0; i <= 6; i++) {
				//		Select True
				//			Case i=2
				//				tempStr="2c"
				//			Case i>2
				//				tempStr=Str(i)
				//			Default
				//				tempStr=Str(i+1)
				//		End Select
				Meshes[i] = CopyEntity(OBJTunnel(i));
				// Meshes[i]=LoadRMesh("GFX\map\mt"+tempStr+".rmesh",Null)
				DebugLog(bbStr(i));
				HideEntity(Meshes[i]);
			}
			//	Meshes[5]=CopyEntity(OBJTunnel(5))
			//	Meshes[5]=LoadRMesh("GFX\map\mt_elevator.rmesh",Null)
			//	HideEntity Meshes[5]
			//	Meshes[6]=CopyEntity(OBJTunnel(6))
			//	Meshes[6]=LoadRMesh("GFX\map\mt_generator.rmesh",Null)
			//	HideEntity Meshes[6]

			FreeTextureCache();

			tempInt = 0;

			for (iy = 0; iy <= gridsz - 1; iy++) {
				for (ix = 0; ix <= gridsz - 1; ix++) {
					if (e->room->grid->grid[ix + iy * gridsz] > 0) {
						switch (e->room->grid->grid[ix + iy * gridsz]) {
							case 1:
							case 7: {
								tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz] - 1]);

								if (e->room->grid->grid[ix + 1 + iy * gridsz] > 0) {
									RotateEntity(tempInt, 0.0f, 90.0f, 0.0f);
									e->room->grid->angles[ix + iy * gridsz] = 1;
								} else if (e->room->grid->grid[ix - 1 + iy * gridsz] > 0) {
									RotateEntity(tempInt, 0.0f, 270.0f, 0.0f);
									e->room->grid->angles[ix + iy * gridsz] = 3;
								} else if (e->room->grid->grid[ix + (iy + 1) * gridsz] > 0) {
									RotateEntity(tempInt, 0.0f, 180.0f, 0.0f);
									e->room->grid->angles[ix + iy * gridsz] = 2;
								} else {
									RotateEntity(tempInt, 0.0f, 0.0f, 0.0f);
									e->room->grid->angles[ix + iy * gridsz] = 0;
								}
								break;
							}
							case 2: {
								if ((ix == firstX && iy == firstY) || (ix == lastX && iy == lastY)) {
									e->room->grid->grid[ix + iy * gridsz] = 6;
								}

								if (e->room->grid->grid[ix + 1 + iy * gridsz] > 0 && e->room->grid->grid[ix - 1 + iy * gridsz] > 0) { // horizontal
									tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz] - 1]);

									AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 368.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);

									tempInt2 = Rand(0, 1);
									RotateEntity(tempInt, 0.0f, float(tempInt2) * 180.0f + 90.0f, 0.0f);

									e->room->grid->angles[ix + iy * gridsz] = tempInt2 * 2 + 1;
								} else if (e->room->grid->grid[ix + (iy + 1) * gridsz] > 0 && e->room->grid->grid[ix + (iy - 1) * gridsz] > 0) { // vertical
									tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz] - 1]);

									AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 368.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);

									tempInt2 = Rand(0, 1);
									RotateEntity(tempInt, 0.0f, float(tempInt2) * 180.0f, 0.0f);
									e->room->grid->angles[ix + iy * gridsz] = tempInt2 * 2;
								} else {
									tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz]]);

									AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 412.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);

									ia = e->room->grid->grid[ix + (iy + 1) * gridsz];
									ib = e->room->grid->grid[ix + (iy - 1) * gridsz];
									ic = e->room->grid->grid[ix + 1 + iy * gridsz];
									id = e->room->grid->grid[ix - 1 + iy * gridsz];

									if (ia > 0 && ic > 0) {
										RotateEntity(tempInt, 0.0f, 0.0f, 0.0f);
										e->room->grid->angles[ix + iy * gridsz] = 0;
									} else if (ia > 0 && id > 0) {
										RotateEntity(tempInt, 0.0f, 90.0f, 0.0f);
										e->room->grid->angles[ix + iy * gridsz] = 1;
									} else if (ib > 0 && ic > 0) {
										RotateEntity(tempInt, 0.0f, 270.0f, 0.0f);
										e->room->grid->angles[ix + iy * gridsz] = 3;
									} else {
										RotateEntity(tempInt, 0.0f, 180.0f, 0.0f);
										e->room->grid->angles[ix + iy * gridsz] = 2;
									}
								}

								if (ix == firstX && iy == firstY) {
									e->room->grid->grid[ix + iy * gridsz] = 5;
								}

								break;
							}
							case 3: {
								tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz]]);

								ia = e->room->grid->grid[ix + (iy + 1) * gridsz];
								ib = e->room->grid->grid[ix + (iy - 1) * gridsz];
								ic = e->room->grid->grid[ix + 1 + iy * gridsz];
								id = e->room->grid->grid[ix - 1 + iy * gridsz];
								if (ia > 0 && ic > 0 && id > 0) {
									RotateEntity(tempInt, 0.0f, 90.0f, 0.0f);
									e->room->grid->angles[ix + iy * gridsz] = 1;
								} else if (ib > 0 && ic > 0 && id > 0) {
									RotateEntity(tempInt, 0.0f, 270.0f, 0.0f);
									e->room->grid->angles[ix + iy * gridsz] = 3;
								} else if (ic > 0 && ia > 0 && ib > 0) {
									RotateEntity(tempInt, 0.0f, 0.0f, 0.0f);
									e->room->grid->angles[ix + iy * gridsz] = 0;
								} else {
									RotateEntity(tempInt, 0.0f, 180.0f, 0.0f);
									e->room->grid->angles[ix + iy * gridsz] = 2;
								}
								break;
							}
							case 4: {
								tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz]]);

								tempInt2 = Rand(0, 3);
								RotateEntity(tempInt, 0.0f, float(tempInt2) * 90.0f, 0.0f);

								e->room->grid->angles[ix + iy * gridsz] = tempInt2;
								break;
							}
						}

						ScaleEntity(tempInt, RoomScale, RoomScale, RoomScale, 1);
						PositionEntity(tempInt, e->room->x + float(ix) * 2.0f, 8.0f, e->room->z + float(iy) * 2.0f, 1);

						switch (e->room->grid->grid[ix + iy * gridsz]) {
							case 1: { // ,5,6
								AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 368.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);
								break;
							}
							case 3:
							case 4: {
								AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 412.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);
								break;
							}
							case 7: {
								AddLight(nullptr, e->room->x + float(ix) * 2.0f - Sin(EntityYaw(tempInt, 1)) * 504.0f * RoomScale + Cos(EntityYaw(tempInt, 1)) * 16.0f * RoomScale, 8.0f + 396.0f * RoomScale, e->room->z + float(iy) * 2.0f + Cos(EntityYaw(tempInt, 1)) * 504.0f * RoomScale + Sin(EntityYaw(tempInt, 1)) * 16.0f * RoomScale, 2, 500.0f * RoomScale, 255, 200, 200);
								it = CreateItem("SCP-500-01", "scp500", e->room->x + float(ix) * 2.0f + Cos(EntityYaw(tempInt, 1)) * -208.0f * RoomScale - Sin(EntityYaw(tempInt, 1)) * 1226.0f * RoomScale, 8.0f + 80.0f * RoomScale, e->room->z + float(iy) * 2.0f + Sin(EntityYaw(tempInt, 1)) * -208.0f * RoomScale + Cos(EntityYaw(tempInt, 1)) * 1226.0f * RoomScale);
								EntityType(it->collider, HIT_ITEM);

								it = CreateItem("Night Vision Goggles", "nvgoggles", e->room->x + float(ix) * 2.0f - Sin(EntityYaw(tempInt, 1)) * 504.0f * RoomScale + Cos(EntityYaw(tempInt, 1)) * 16.0f * RoomScale, 8.0f + 80.0f * RoomScale, e->room->z + float(iy) * 2.0f + Cos(EntityYaw(tempInt, 1)) * 504.0f * RoomScale + Sin(EntityYaw(tempInt, 1)) * 16.0f * RoomScale);
								EntityType(it->collider, HIT_ITEM);
								break;
							}
						}

						if (e->room->grid->grid[ix + iy * gridsz] == 6 || e->room->grid->grid[ix + iy * gridsz] == 5) {
							dr = CreateDoor(e->room->zone, e->room->x + float(ix) * 2.0f + Cos(EntityYaw(tempInt, 1)) * 240.0f * RoomScale, 8.0f, e->room->z + float(iy) * 2.0f + Sin(EntityYaw(tempInt, 1)) * 240.0f * RoomScale, EntityYaw(tempInt, 1) + 90.0f, nullptr, 0, 3, 0, "");
							PositionEntity(dr->buttons[0], EntityX(dr->buttons[0], 1) + Cos(EntityYaw(tempInt, 1)) * 0.05f, EntityY(dr->buttons[0], 1) + 0.0f, EntityZ(dr->buttons[0], 1) + Sin(EntityYaw(tempInt, 1)) * 0.05f, 1);

							AddLight(nullptr, e->room->x + float(ix) * 2.0f + Cos(EntityYaw(tempInt, 1)) * 555.0f * RoomScale, 8.0f + 469.0f * RoomScale, e->room->z + float(iy) * 2.0f + Sin(EntityYaw(tempInt, 1)) * 555.0f * RoomScale, 2, 600.0f * RoomScale, 255, 255, 255);

							tempInt2 = CreatePivot();
							RotateEntity(tempInt2, 0.0f, EntityYaw(tempInt, 1) + 180.0f, 0.0f, 1);
							PositionEntity(tempInt2, e->room->x + float(ix) * 2.0f + Cos(EntityYaw(tempInt, 1)) * 552.0f * RoomScale, 8.0f + 240.0f * RoomScale, e->room->z + float(iy) * 2.0f + Sin(EntityYaw(tempInt, 1)) * 552.0f * RoomScale);
							if (e->room->grid->grid[ix + iy * gridsz] == 6) {
								if (e->room->RoomDoors[1] == nullptr) {
									dr->open = !e->room->RoomDoors[0]->open;
									e->room->RoomDoors[1] = dr;
								} else {
									RemoveDoor(dr);
								}
								if (e->room->Objects[3] == 0) {
									e->room->Objects[3] = eng::Entity(tempInt2);
									PositionEntity(e->room->Objects[1], e->room->x + float(ix) * 2.0f, 8.0f, e->room->z + float(iy) * 2.0f, 1);
								} else {
									FreeEntity(tempInt2);
								}
							} else {
								if (e->room->RoomDoors[3] == nullptr) {
									dr->open = !e->room->RoomDoors[2]->open;
									e->room->RoomDoors[3] = dr;
								} else {
									RemoveDoor(dr);
								}
								if (e->room->Objects[5] == 0) {
									e->room->Objects[5] = eng::Entity(tempInt2);
									PositionEntity(e->room->Objects[0], e->room->x + float(ix) * 2.0f, 8.0f, e->room->z + float(iy) * 2.0f, 1);
								} else {
									FreeEntity(tempInt2);
								}
							}
						}

						e->room->grid->Entities[ix + iy * gridsz] = tempInt;

						wayp = CreateWaypoint(e->room->x + float(ix) * 2.0f, 8.2f, e->room->z + float(iy) * 2.0f, nullptr, e->room);

						e->room->grid->waypoints[ix + iy * gridsz] = wayp;

						if (iy < gridsz - 1) {
							if (e->room->grid->waypoints[ix + (iy + 1) * gridsz] != nullptr) {
								dist = EntityDistance(e->room->grid->waypoints[ix + iy * gridsz]->obj, e->room->grid->waypoints[ix + (iy + 1) * gridsz]->obj);
								for (i = 0; i <= 3; i++) {
									if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + (iy + 1) * gridsz]) {
										break;
									} else if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == nullptr) {
										e->room->grid->waypoints[ix + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + (iy + 1) * gridsz];
										e->room->grid->waypoints[ix + iy * gridsz]->dist[i] = dist;
										break;
									}
								}
								for (i = 0; i <= 3; i++) {
									if (e->room->grid->waypoints[ix + (iy + 1) * gridsz]->connected[i] == e->room->grid->waypoints[ix + iy * gridsz]) {
										break;
									} else if (e->room->grid->waypoints[ix + (iy + 1) * gridsz]->connected[i] == nullptr) {
										e->room->grid->waypoints[ix + (iy + 1) * gridsz]->connected[i] = e->room->grid->waypoints[ix + iy * gridsz];
										e->room->grid->waypoints[ix + (iy + 1) * gridsz]->dist[i] = dist;
										break;
									}
								}
							}
						}
						if (iy > 0) {
							if (e->room->grid->waypoints[ix + (iy - 1) * gridsz] != nullptr) {
								dist = EntityDistance(e->room->grid->waypoints[ix + iy * gridsz]->obj, e->room->grid->waypoints[ix + (iy - 1) * gridsz]->obj);
								for (i = 0; i <= 3; i++) {
									if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + (iy - 1) * gridsz]) {
										break;
									} else if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == nullptr) {
										e->room->grid->waypoints[ix + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + (iy - 1) * gridsz];
										e->room->grid->waypoints[ix + iy * gridsz]->dist[i] = dist;
										break;
									}
								}
								for (i = 0; i <= 3; i++) {
									if (e->room->grid->waypoints[ix + (iy - 1) * gridsz]->connected[i] == e->room->grid->waypoints[ix + iy * gridsz]) {
										break;
									} else if (e->room->grid->waypoints[ix + (iy - 1) * gridsz]->connected[i] == nullptr) {
										e->room->grid->waypoints[ix + (iy - 1) * gridsz]->connected[i] = e->room->grid->waypoints[ix + iy * gridsz];
										e->room->grid->waypoints[ix + (iy - 1) * gridsz]->dist[i] = dist;
										break;
									}
								}
							}
						}
						if (ix > 0) {
							if (e->room->grid->waypoints[ix - 1 + iy * gridsz] != nullptr) {
								dist = EntityDistance(e->room->grid->waypoints[ix + iy * gridsz]->obj, e->room->grid->waypoints[ix - 1 + iy * gridsz]->obj);
								for (i = 0; i <= 3; i++) {
									if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix - 1 + iy * gridsz]) {
										break;
									} else if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == nullptr) {
										e->room->grid->waypoints[ix + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix - 1 + iy * gridsz];
										e->room->grid->waypoints[ix + iy * gridsz]->dist[i] = dist;
										break;
									}
								}
								for (i = 0; i <= 3; i++) {
									if (e->room->grid->waypoints[ix - 1 + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + iy * gridsz]) {
										break;
									} else if (e->room->grid->waypoints[ix - 1 + iy * gridsz]->connected[i] == nullptr) {
										e->room->grid->waypoints[ix - 1 + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + iy * gridsz];
										e->room->grid->waypoints[ix - 1 + iy * gridsz]->dist[i] = dist;
										break;
									}
								}
							}
						}
						if (ix < gridsz - 1) {
							if (e->room->grid->waypoints[ix + 1 + iy * gridsz] != nullptr) {
								dist = EntityDistance(e->room->grid->waypoints[ix + iy * gridsz]->obj, e->room->grid->waypoints[ix + 1 + iy * gridsz]->obj);
								for (i = 0; i <= 3; i++) {
									if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + 1 + iy * gridsz]) {
										break;
									} else if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == nullptr) {
										e->room->grid->waypoints[ix + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + 1 + iy * gridsz];
										e->room->grid->waypoints[ix + iy * gridsz]->dist[i] = dist;
										break;
									}
								}
								for (i = 0; i <= 3; i++) {
									if (e->room->grid->waypoints[ix + 1 + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + iy * gridsz]) {
										break;
									} else if (e->room->grid->waypoints[ix + 1 + iy * gridsz]->connected[i] == nullptr) {
										e->room->grid->waypoints[ix + 1 + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + iy * gridsz];
										e->room->grid->waypoints[ix + 1 + iy * gridsz]->dist[i] = dist;
										break;
									}
								}
							}
						}
					}
				}
			}

			for (i = 0; i <= 6; i++) {
				e->room->grid->Meshes[i] = Meshes[i];
				// FreeEntity Meshes[i]
			}

			PositionEntity(e->room->Objects[0], e->room->x + float(firstX) * 2.0f, 8.0f, e->room->z + float(firstY) * 2.0f, 1);
			PositionEntity(e->room->Objects[1], e->room->x + float(lastX) * 2.0f, 8.0f, e->room->z + float(lastY) * 2.0f, 1);

		} else if (e->room->grid->Meshes[0] == 0) {
			// place the tunnels
			for (i = 0; i <= 6; i++) {
				//		Select True
				//			Case i=2
				//				tempStr="2c"
				//			Case i>2
				//				tempStr=Str(i)
				//			Default
				//				tempStr=Str(i+1)
				//		End Select
				Meshes[i] = CopyEntity(OBJTunnel(i));
				DebugLog(bbStr(i));
				HideEntity(Meshes[i]);
			}
			//	Meshes[5]=CopyEntity(OBJTunnel(5))
			//	HideEntity Meshes[5]
			//	Meshes[6]=CopyEntity(OBJTunnel(6))
			//	HideEntity Meshes[6]

			//	For i=0 To 4
			//		Select True
			//			Case i=2
			//				tempStr="2c"
			//			Case i>2
			//				tempStr=Str(i)
			//			Default
			//				tempStr=Str(i+1)
			//		End Select
			//		Meshes[i]=LoadRMesh("GFX\map\mt"+tempStr+".rmesh",Null)
			//		DebugLog i
			//		HideEntity Meshes[i]
			//	Next
			//
			//	Meshes[5]=LoadRMesh("GFX\map\mt_elevator.rmesh",Null)
			//	HideEntity Meshes[5]
			//	Meshes[6]=LoadRMesh("GFX\map\mt_generator.rmesh",Null)
			//	HideEntity Meshes[6]

			FreeTextureCache();

			tempInt = 0;

			for (iy = 0; iy <= gridsz - 1; iy++) {
				for (ix = 0; ix <= gridsz - 1; ix++) {
					if (e->room->grid->grid[ix + iy * gridsz] > 0) {
						switch (e->room->grid->grid[ix + iy * gridsz]) {
							case 1:
							case 7: {
								tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz] - 1]);
								break;
							}
							case 2: {
								if (e->room->grid->grid[ix + 1 + iy * gridsz] > 0 && e->room->grid->grid[ix - 1 + iy * gridsz] > 0) { // horizontal
									tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz] - 1]);
									AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 368.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);
								} else if (e->room->grid->grid[ix + (iy + 1) * gridsz] > 0 && e->room->grid->grid[ix + (iy - 1) * gridsz] > 0) { // vertical
									tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz] - 1]);
									AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 368.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);
								} else {
									tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz]]);
									AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 412.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);
								}
								break;
							}
							case 3:
							case 4: {
								tempInt = CopyEntity(Meshes[e->room->grid->grid[ix + iy * gridsz]]);
								break;
							}
							case 5:
							case 6: {
								tempInt = CopyEntity(Meshes[5]);
								break;
							}
						}

						ScaleEntity(tempInt, RoomScale, RoomScale, RoomScale, 1);

						RotateEntity(tempInt, 0.0f, float(e->room->grid->angles[ix + iy * gridsz]) * 90.0f, 0.0f);
						PositionEntity(tempInt, e->room->x + float(ix) * 2.0f, 8.0f, e->room->z + float(iy) * 2.0f, 1);

						switch (e->room->grid->grid[ix + iy * gridsz]) {
							case 1:
							case 5:
							case 6: {
								AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 368.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);
								break;
							}
							case 3:
							case 4: {
								AddLight(nullptr, e->room->x + float(ix) * 2.0f, 8.0f + 412.0f * RoomScale, e->room->z + float(iy) * 2.0f, 2, 500.0f * RoomScale, 255, 255, 255);
								break;
							}
							case 7: {
								AddLight(nullptr, e->room->x + float(ix) * 2.0f - Sin(EntityYaw(tempInt, 1)) * 504.0f * RoomScale + Cos(EntityYaw(tempInt, 1)) * 16.0f * RoomScale, 8.0f + 396.0f * RoomScale, e->room->z + float(iy) * 2.0f + Cos(EntityYaw(tempInt, 1)) * 504.0f * RoomScale + Sin(EntityYaw(tempInt, 1)) * 16.0f * RoomScale, 2, 500.0f * RoomScale, 255, 200, 200);
								break;
							}
						}

						if (e->room->grid->grid[ix + iy * gridsz] == 6 || e->room->grid->grid[ix + iy * gridsz] == 5) {
							dr = CreateDoor(e->room->zone, e->room->x + float(ix) * 2.0f + Cos(EntityYaw(tempInt, 1)) * 240.0f * RoomScale, 8.0f, e->room->z + float(iy) * 2.0f + Sin(EntityYaw(tempInt, 1)) * 240.0f * RoomScale, EntityYaw(tempInt, 1) + 90.0f, nullptr, 0, 3, 0, "");

							AddLight(nullptr, e->room->x + float(ix) * 2.0f + Cos(EntityYaw(tempInt, 1)) * 555.0f * RoomScale, 8.0f + 469.0f * RoomScale, e->room->z + float(iy) * 2.0f + Sin(EntityYaw(tempInt, 1)) * 555.0f * RoomScale, 2, 600.0f * RoomScale, 255, 255, 255);

							PositionEntity(dr->buttons[0], EntityX(dr->buttons[0], 1) + Cos(EntityYaw(tempInt, 1)) * 0.05f, EntityY(dr->buttons[0], 1) + 0.0f, EntityZ(dr->buttons[0], 1) + Sin(EntityYaw(tempInt, 1)) * 0.05f, 1);
							tempInt2 = CreatePivot();
							RotateEntity(tempInt2, 0.0f, EntityYaw(tempInt, 1) + 180.0f, 0.0f, 1);
							PositionEntity(tempInt2, e->room->x + float(ix) * 2.0f + Cos(EntityYaw(tempInt, 1)) * 552.0f * RoomScale, 8.0f + 240.0f * RoomScale, e->room->z + float(iy) * 2.0f + Sin(EntityYaw(tempInt, 1)) * 552.0f * RoomScale);
							if (e->room->grid->grid[ix + iy * gridsz] == 6) {
								if (e->room->RoomDoors[1] == nullptr) {
									dr->open = !e->room->RoomDoors[0]->open;
									e->room->RoomDoors[1] = dr;
								} else {
									RemoveDoor(dr);
								}
								if (e->room->Objects[3] == 0) {
									e->room->Objects[3] = eng::Entity(tempInt2);
									PositionEntity(e->room->Objects[1], e->room->x + float(ix) * 2.0f, 8.0f, e->room->z + float(iy) * 2.0f, 1);
								} else {
									FreeEntity(tempInt2);
								}
							} else {
								if (e->room->RoomDoors[3] == nullptr) {
									dr->open = !e->room->RoomDoors[2]->open;
									e->room->RoomDoors[3] = dr;
								} else {
									RemoveDoor(dr);
								}
								if (e->room->Objects[5] == 0) {
									e->room->Objects[5] = eng::Entity(tempInt2);
									PositionEntity(e->room->Objects[0], e->room->x + float(ix) * 2.0f, 8.0f, e->room->z + float(iy) * 2.0f, 1);
								} else {
									FreeEntity(tempInt2);
								}
							}
						}

						e->room->grid->Entities[ix + iy * gridsz] = tempInt;

						wayp = CreateWaypoint(e->room->x + float(ix) * 2.0f, 8.2f, e->room->z + float(iy) * 2.0f, nullptr, e->room);

						e->room->grid->waypoints[ix + iy * gridsz] = wayp;

						if (iy < gridsz - 1) {
							if (e->room->grid->waypoints[ix + (iy + 1) * gridsz] != nullptr) {
								dist = EntityDistance(e->room->grid->waypoints[ix + iy * gridsz]->obj, e->room->grid->waypoints[ix + (iy + 1) * gridsz]->obj);
								for (i = 0; i <= 3; i++) {
									if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + (iy + 1) * gridsz]) {
										break;
									} else if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == nullptr) {
										e->room->grid->waypoints[ix + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + (iy + 1) * gridsz];
										e->room->grid->waypoints[ix + iy * gridsz]->dist[i] = dist;
										break;
									}
								}
								for (i = 0; i <= 3; i++) {
									if (e->room->grid->waypoints[ix + (iy + 1) * gridsz]->connected[i] == e->room->grid->waypoints[ix + iy * gridsz]) {
										break;
									} else if (e->room->grid->waypoints[ix + (iy + 1) * gridsz]->connected[i] == nullptr) {
										e->room->grid->waypoints[ix + (iy + 1) * gridsz]->connected[i] = e->room->grid->waypoints[ix + iy * gridsz];
										e->room->grid->waypoints[ix + (iy + 1) * gridsz]->dist[i] = dist;
										break;
									}
								}
							}
						}
						if (iy > 0) {
							if (e->room->grid->waypoints[ix + (iy - 1) * gridsz] != nullptr) {
								dist = EntityDistance(e->room->grid->waypoints[ix + iy * gridsz]->obj, e->room->grid->waypoints[ix + (iy - 1) * gridsz]->obj);
								for (i = 0; i <= 3; i++) {
									if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + (iy - 1) * gridsz]) {
										break;
									} else if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == nullptr) {
										e->room->grid->waypoints[ix + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + (iy - 1) * gridsz];
										e->room->grid->waypoints[ix + iy * gridsz]->dist[i] = dist;
										break;
									}
								}
								for (i = 0; i <= 3; i++) {
									if (e->room->grid->waypoints[ix + (iy - 1) * gridsz]->connected[i] == e->room->grid->waypoints[ix + iy * gridsz]) {
										break;
									} else if (e->room->grid->waypoints[ix + (iy - 1) * gridsz]->connected[i] == nullptr) {
										e->room->grid->waypoints[ix + (iy - 1) * gridsz]->connected[i] = e->room->grid->waypoints[ix + iy * gridsz];
										e->room->grid->waypoints[ix + (iy - 1) * gridsz]->dist[i] = dist;
										break;
									}
								}
							}
						}
						if (ix > 0) {
							if (e->room->grid->waypoints[ix - 1 + iy * gridsz] != nullptr) {
								dist = EntityDistance(e->room->grid->waypoints[ix + iy * gridsz]->obj, e->room->grid->waypoints[ix - 1 + iy * gridsz]->obj);
								for (i = 0; i <= 3; i++) {
									if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix - 1 + iy * gridsz]) {
										break;
									} else if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == nullptr) {
										e->room->grid->waypoints[ix + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix - 1 + iy * gridsz];
										e->room->grid->waypoints[ix + iy * gridsz]->dist[i] = dist;
										break;
									}
								}
								for (i = 0; i <= 3; i++) {
									if (e->room->grid->waypoints[ix - 1 + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + iy * gridsz]) {
										break;
									} else if (e->room->grid->waypoints[ix - 1 + iy * gridsz]->connected[i] == nullptr) {
										e->room->grid->waypoints[ix - 1 + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + iy * gridsz];
										e->room->grid->waypoints[ix - 1 + iy * gridsz]->dist[i] = dist;
										break;
									}
								}
							}
						}
						if (ix < gridsz - 1) {
							if (e->room->grid->waypoints[ix + 1 + iy * gridsz] != nullptr) {
								dist = EntityDistance(e->room->grid->waypoints[ix + iy * gridsz]->obj, e->room->grid->waypoints[ix + 1 + iy * gridsz]->obj);
								for (i = 0; i <= 3; i++) {
									if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + 1 + iy * gridsz]) {
										break;
									} else if (e->room->grid->waypoints[ix + iy * gridsz]->connected[i] == nullptr) {
										e->room->grid->waypoints[ix + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + 1 + iy * gridsz];
										e->room->grid->waypoints[ix + iy * gridsz]->dist[i] = dist;
										break;
									}
								}
								for (i = 0; i <= 3; i++) {
									if (e->room->grid->waypoints[ix + 1 + iy * gridsz]->connected[i] == e->room->grid->waypoints[ix + iy * gridsz]) {
										break;
									} else if (e->room->grid->waypoints[ix + 1 + iy * gridsz]->connected[i] == nullptr) {
										e->room->grid->waypoints[ix + 1 + iy * gridsz]->connected[i] = e->room->grid->waypoints[ix + iy * gridsz];
										e->room->grid->waypoints[ix + 1 + iy * gridsz]->dist[i] = dist;
										break;
									}
								}
							}
						}
					}
				}
			}

			for (i = 0; i <= 6; i++) {
				e->room->grid->Meshes[i] = Meshes[i];
			}

			SeedRnd(oldSeed);

			for (it = bbFirst<Item>(); it != nullptr; it = bbAfter(it)) {
				if ((EntityY(it->collider, 1) >= 8.0f) & (EntityY(it->collider, 1) <= 12.0f)) {
					DebugLog(it->name + " is within Y limits");
					if ((EntityX(it->collider, 1) >= e->room->x - 6.0f) & (EntityX(it->collider, 1) <= e->room->x + 2.0f * float(gridsz) + 6.0f)) {
						DebugLog("and within X limits");
					}
					if ((EntityZ(it->collider, 1) >= e->room->z - 6.0f) & (EntityZ(it->collider, 1) <= e->room->z + 2.0f * float(gridsz) + 6.0f)) {
						DebugLog("and within Z limits");
					}
				}

				if ((EntityY(it->collider, 1) >= 8.0f) & (EntityY(it->collider, 1) <= 12.0f) & int(EntityX(it->collider, 1) >= e->room->x - 6.0f) & int(EntityX(it->collider, 1) <= e->room->x + 2.0f * float(gridsz) + 6.0f) & int(EntityZ(it->collider, 1) >= e->room->z - 6.0f) & int(EntityZ(it->collider, 1) <= e->room->z + 2.0f * float(gridsz) + 6.0f)) {
					DebugLog(it->name);
					TranslateEntity(it->collider, 0.0f, 0.3f, 0.0f, 1);
					ResetEntity(it->collider);
				}
			}
		}

		if (EntityY(Collider, 1) > 4.0f) {
			for (iy = 0; iy <= gridsz - 1; iy++) {
				for (ix = 0; ix <= gridsz - 1; ix++) {
					if (e->room->grid->Entities[ix + iy * gridsz] != 0) {
						ShowEntity(e->room->grid->Entities[ix + iy * gridsz]);
					}
				}
			}

			for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
				if (r != e->room) {
					HideEntity(r->obj);
				}
			}
			EntityAlpha(GetChild(e->room->obj, 2), 0.0f);

			ShouldPlay = 7;

			if (bbEq(e->EventState, 0.0f)) {
				if (EntityDistance(Collider, e->room->Objects[0]) < EntityDistance(Collider, e->room->Objects[1])) {
					temp = 0;
				} else {
					temp = 1;
				}
				e->EventState = 2.0f;

				if (!Contained106) {
					de = CreateDecal(0, EntityX(e->room->Objects[temp], 1), EntityY(e->room->Objects[temp], 1) + 0.05f, EntityZ(e->room->Objects[temp], 1), 90.0f, float(Rand(360)), 0.0f);
					de->Size = 0.05f;
					de->SizeChange = 0.001f;
					EntityAlpha(de->obj, 0.8f);
					UpdateDecals();

					DebugLog("updateevents collider: " + bbStr(EntityY(Collider, 1)));
					PositionEntity(Curr106->Collider, EntityX(e->room->Objects[temp], 1), EntityY(Collider, 1) - 3.0f, EntityZ(e->room->Objects[temp], 1));
					SetAnimTime(Curr106->obj, 110.0f);
					Curr106->State = -0.1f;
					Curr106->PrevY = EntityY(Collider);
				}

				for (i = 0; i <= 1; i++) {
					bbRef<WayPoint> spawnPoint = nullptr;
					for (x = float(i) * (float(gridsz * gridsz) / 5.0f); x <= float(gridsz * gridsz - 1); x += 1.0f) {
						DebugLog("spawn 966 X: " + bbStr(x));
						if (Rand(2) == 1 && e->room->grid->waypoints[bbInt(x)] != nullptr) {
							spawnPoint = e->room->grid->waypoints[bbInt(x)];
							x = float(gridsz * gridsz);
						}
					}
					if (spawnPoint != nullptr) {
						e->room->NPC[i] = CreateNPC(NPCtype966, EntityX(spawnPoint->obj, 1), EntityY(spawnPoint->obj, 1), EntityZ(spawnPoint->obj, 1));
					}
				}
			}
		} else {
			for (iy = 0; iy <= gridsz - 1; iy++) {
				for (ix = 0; ix <= gridsz - 1; ix++) {
					if (e->room->grid->Entities[ix + iy * gridsz] != 0) {
						HideEntity(e->room->grid->Entities[ix + iy * gridsz]);
					}
				}
			}
		} // entityy(collider) >4

		e->EventState2 = UpdateElevators(e->EventState2, e->room->RoomDoors[0], e->room->RoomDoors[1], e->room->Objects[2], e->room->Objects[3], e, 0);
		e->EventState3 = UpdateElevators(e->EventState3, e->room->RoomDoors[2], e->room->RoomDoors[3], e->room->Objects[4], e->room->Objects[5], e, 0);
	} else {
		if (e->room->grid != nullptr) {
			if (e->room->grid->Meshes[0] != 0) {
				for (iy = 0; iy <= gridsz - 1; iy++) {
					for (ix = 0; ix <= gridsz - 1; ix++) {
						if (e->room->grid->Entities[ix + iy * gridsz] != 0) {
							HideEntity(e->room->grid->Entities[ix + iy * gridsz]);
						}
					}
				}
			}
		}
	}
	return EventFlow::Next;
}

static void registerUpdates(core::Registry<EventType> &reg) {
	content::add(reg, "room2tunnel", {.update = updateRoom2tunnel});
}

void content::registerEventsRoom2tunnel(Registries &reg) {
	registerUpdates(reg.events);
}
