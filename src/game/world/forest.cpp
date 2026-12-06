#include "game.h"

int move_forward(int dir, int pathx, int pathy, int retval) {
	// move 1 unit along the grid in the designated direction
	if (dir == 1) {
		if (retval == 0) {
			return pathx;
		} else {
			return pathy + 1;
		}
	}
	if (retval == 0) {
		return pathx - 1 + dir;
	} else {
		return pathy;
	}
	return 0;
}

int chance(int chanc) {
	// perform a chance given a probability
	return Rand(0, 100) <= chanc;
}

int turn_if_deviating(int max_deviation_distance_, int pathx, int center_, int dir, int retval) {
	// check if deviating and return the answer. if deviating, turn around
	int current_deviation = center_ - pathx;
	int deviated = 0;
	if ((dir == 0 && current_deviation >= max_deviation_distance_) || (dir == 2 && current_deviation <= -max_deviation_distance_)) {
		dir = (dir + 2) % 4;
		deviated = 1;
	}
	if (retval == 0) {
		return dir;
	} else {
		return deviated;
	}
	return 0;
}

void GenForestGrid(bbRef<Forest> fr) {
	int LastForestID = 0, cobble_chance = 0, leftmost = 0, rightmost = 0, n = 0;
	CatchErrors("Uncaught (GenForestGrid)");
	fr->ID = LastForestID + 1;
	LastForestID++;

	int door1_pos = 0, door2_pos = 0;
	int i = 0, j = 0;
	door1_pos = Rand(3, 7);
	door2_pos = Rand(3, 7);

	// clear the grid
	for (i = 0; i <= gridsize - 1; i++) {
		for (j = 0; j <= gridsize - 1; j++) {
			fr->grid[j * gridsize + i] = 0;
		}
	}

	// set the position of the concrete and doors
	// For i=0 To gridsize-1
	//	fr\grid[i]=2
	//	fr\grid[((gridsize-1)*gridsize)+i]=2
	// Next
	fr->grid[door1_pos] = 3;
	fr->grid[(gridsize - 1) * gridsize + door2_pos] = 3;

	// generate the path
	int pathx = door2_pos;
	int pathy = 1;
	int dir = 1; // 0 = left, 1 = up, 2 = right
	fr->grid[(gridsize - 1 - pathy) * gridsize + pathx] = 1;

	int deviated = 0;

	while (pathy < gridsize - 4) {
		if (dir == 1) { // determine whether to go forward or to the side
			if (chance(deviation_chance)) {
				// pick a branch direction
				dir = 2 * Rand(0, 1);
				// make sure you have not passed max side distance
				dir = turn_if_deviating(max_deviation_distance, pathx, center, dir);
				deviated = turn_if_deviating(max_deviation_distance, pathx, center, dir, 1);
				if (deviated) fr->grid[(gridsize - 1 - pathy) * gridsize + pathx] = 1;
				pathx = move_forward(dir, pathx, pathy);
				pathy = move_forward(dir, pathx, pathy, 1);
			}

		} else {
			// we are going to the side, so determine whether to keep going or go forward again
			dir = turn_if_deviating(max_deviation_distance, pathx, center, dir);
			deviated = turn_if_deviating(max_deviation_distance, pathx, center, dir, 1);
			if (deviated | chance(return_chance)) dir = 1;

			pathx = move_forward(dir, pathx, pathy);
			pathy = move_forward(dir, pathx, pathy, 1);
			// if we just started going forward go twice so as to avoid creating a potential 2x2 line
			if (dir == 1) {
				fr->grid[(gridsize - 1 - pathy) * gridsize + pathx] = 1;
				pathx = move_forward(dir, pathx, pathy);
				pathy = move_forward(dir, pathx, pathy, 1);
			}
		}

		// add our position to the grid
		fr->grid[(gridsize - 1 - pathy) * gridsize + pathx] = 1;
	}
	// finally, bring the path back to the door now that we have reached the end
	dir = 1;
	while (pathy < gridsize - 2) {
		pathx = move_forward(dir, pathx, pathy);
		pathy = move_forward(dir, pathx, pathy, 1);
		fr->grid[(gridsize - 1 - pathy) * gridsize + pathx] = 1;
	}

	if (pathx != door1_pos) {
		dir = 0;
		if (door1_pos > pathx) dir = 2;
		while (pathx != door1_pos) {
			pathx = move_forward(dir, pathx, pathy);
			pathy = move_forward(dir, pathx, pathy, 1);
			fr->grid[(gridsize - 1 - pathy) * gridsize + pathx] = 1;
		}
	}

	// attempt to create new branches
	int new_y = 0, temp_y = 0, new_x = 0;
	int branch_type = 0, branch_pos = 0;
	new_y = -3; // used for counting off; branches will only be considered once every 4 units so as to avoid potentially too many branches
	while (new_y < gridsize - 6) {
		new_y += 4;
		temp_y = new_y;
		new_x = 0;
		if (chance(branch_chance)) {
			branch_type = -1;
			if (chance(cobble_chance)) {
				branch_type = -2;
			}
			// create a branch at this spot
			// determine if on left or on right
			branch_pos = 2 * Rand(0, 1);
			// get leftmost or rightmost path in this row
			leftmost = gridsize;
			rightmost = 0;
			for (i = 0; i <= gridsize; i++) {
				if (fr->grid[(gridsize - 1 - new_y) * gridsize + i] == 1) {
					if (i < leftmost) leftmost = i;
					if (i > rightmost) rightmost = i;
				}
			}
			if (branch_pos == 0) {
				new_x = leftmost - 1;
			} else {
				new_x = rightmost + 1;
			}
			// before creating a branch make sure there are no 1's above or below
			if ((temp_y != 0 && fr->grid[(gridsize - 1 - temp_y + 1) * gridsize + new_x] == 1) || fr->grid[(gridsize - 1 - temp_y - 1) * gridsize + new_x] == 1) {
				break; // break simply to stop creating the branch
			}
			fr->grid[(gridsize - 1 - temp_y) * gridsize + new_x] = branch_type; // make 4s so you don't confuse your branch for a path; will be changed later
			if (branch_pos == 0) {
				new_x = leftmost - 2;
			} else {
				new_x = rightmost + 2;
			}
			fr->grid[(gridsize - 1 - temp_y) * gridsize + new_x] = branch_type; // branch out twice to avoid creating an unwanted 2x2 path with the real path
			i = 2;
			while (i < branch_max_life) {
				i++;
				if (chance(branch_die_chance)) {
					break;
				}
				if (Rand(0, 3) == 0) { // have a higher chance to go up to confuse the player
					if (branch_pos == 0) {
						new_x--;
					} else {
						new_x++;
					}
				} else {
					temp_y++;
				}

				// before creating a branch make sure there are no 1's above or below
				n = (gridsize - 1 - temp_y + 1) * gridsize + new_x;
				if (n < gridsize - 1) {
					if (temp_y != 0 && fr->grid[n] == 1) break;
				}
				n = (gridsize - 1 - temp_y - 1) * gridsize + new_x;
				if (n > 0) {
					if (fr->grid[n] == 1) break;
				}

				// If (temp_y <> 0 And fr\grid[((gridsize - 1 - temp_y + 1)*gridsize)+new_x]=1) Or fr\grid[((gridsize - 1 - temp_y - 1)*gridsize)+new_x] = 1 Then
				//	Exit
				// EndIf
				fr->grid[(gridsize - 1 - temp_y) * gridsize + new_x] = branch_type; // make 4s so you don't confuse your branch for a path; will be changed later
				if (temp_y >= gridsize - 2) break;
			}
		}
	}

	// change branches from 4s to 1s (they were 4s so that they didn't accidently create a 2x2 path unintentionally)
	for (i = 0; i <= gridsize - 1; i++) {
		for (j = 0; j <= gridsize - 1; j++) {
			if (fr->grid[i * gridsize + j] == -1) {
				fr->grid[i * gridsize + j] = 1;
			} else if (fr->grid[i * gridsize + j] == -2) {
				fr->grid[i * gridsize + j] = 1;
				// ElseIf fr\grid[(i*gridsize)+j]=0
			}
		}
	}

	CatchErrors("GenForestGrid");
}

void PlaceForest(bbRef<Forest> fr, float x, float y, float z, bbRef<Rooms> r) {
	bbVec<int, 5> itemPlaced;
	int width = 0, lx = 0, ly = 0, d = 0, frame = 0;
	float tempf4 = 0.0f;
	CatchErrors("Uncaught (PlaceForest)");
	// local variables
	int tx = 0, ty = 0;
	float tile_size = 12.0f;
	int tile_type = 0;
	int tile_entity = 0, detail_entity = 0;

	float tempf1 = 0.0f, tempf2 = 0.0f, tempf3 = 0.0f;
	int i = 0;

	if (fr->Forest_Pivot != 0) {
		FreeEntity(fr->Forest_Pivot);
		fr->Forest_Pivot = 0;
	}
	for (i = 0; i <= 3; i++) {
		if (fr->TileMesh[i] != 0) {
			FreeEntity(fr->TileMesh[i]);
			fr->TileMesh[i] = 0;
		}
	}
	for (i = 0; i <= 4; i++) {
		if (fr->DetailMesh[i] != 0) {
			FreeEntity(fr->DetailMesh[i]);
			fr->DetailMesh[i] = 0;
		}
	}
	for (i = 0; i <= 9; i++) {
		if (fr->TileTexture[i] != 0) {
			FreeEntity(fr->TileTexture[i]);
			fr->TileTexture[i] = 0;
		}
	}

	fr->Forest_Pivot = CreatePivot();
	PositionEntity(fr->Forest_Pivot, x, y, z, 1);

	// load assets

	bbVec<int, 6> hmap, mask;
	int GroundTexture = LoadTexture_Strict("GFX\\map\\forest\\forestfloor.jpg");
	// TextureBlend GroundTexture, FE_ALPHACURRENT
	int PathTexture = LoadTexture_Strict("GFX\\map\\forest\\forestpath.jpg");
	// TextureBlend PathTexture, FE_ALPHACURRENT

	hmap[ROOM1] = LoadImage_Strict("GFX\\map\\forest\\forest1h.png");
	mask[ROOM1] = LoadTexture_Strict("GFX\\map\\forest\\forest1h_mask.png", 1 + 2);

	hmap[ROOM2] = LoadImage_Strict("GFX\\map\\forest\\forest2h.png");
	mask[ROOM2] = LoadTexture_Strict("GFX\\map\\forest\\forest2h_mask.png", 1 + 2);

	hmap[ROOM2C] = LoadImage_Strict("GFX\\map\\forest\\forest2Ch.png");
	mask[ROOM2C] = LoadTexture_Strict("GFX\\map\\forest\\forest2Ch_mask.png", 1 + 2);

	hmap[ROOM3] = LoadImage_Strict("GFX\\map\\forest\\forest3h.png");
	mask[ROOM3] = LoadTexture_Strict("GFX\\map\\forest\\forest3h_mask.png", 1 + 2);

	hmap[ROOM4] = LoadImage_Strict("GFX\\map\\forest\\forest4h.png");
	mask[ROOM4] = LoadTexture_Strict("GFX\\map\\forest\\forest4h_mask.png", 1 + 2);

	for (i = ROOM1; i <= ROOM4; i++) {
		// TextureBlend mask[i], FE_ALPHAMODULATE

		fr->TileMesh[i] = load_terrain(hmap[i], 0.03f, GroundTexture, PathTexture, mask[i]);
	}

	// detail meshes
	// fr\DetailMesh[0]=LoadMesh_strict("GFX\map\forest\detail\860_1_tree1.b3d")
	// fr\DetailMesh[1]=LoadMesh_strict("GFX\map\forest\detail\860_1_tree1_leaves.b3d")
	fr->DetailMesh[1] = LoadMesh_Strict("GFX\\map\\forest\\detail\\treetest4.b3d"); // 1.b3d)
	// EntityParent fr\DetailMesh[1],fr\DetailMesh[0]
	fr->DetailMesh[2] = LoadMesh_Strict("GFX\\map\\forest\\detail\\rock.b3d");
	fr->DetailMesh[3] = LoadMesh_Strict("GFX\\map\\forest\\detail\\rock2.b3d");
	fr->DetailMesh[4] = LoadMesh_Strict("GFX\\map\\forest\\detail\\treetest5.b3d");
	fr->DetailMesh[5] = LoadMesh_Strict("GFX\\map\\forest\\wall.b3d");

	for (i = ROOM1; i <= ROOM4; i++) {
		HideEntity(fr->TileMesh[i]);
	}
	for (i = 1; i <= 5; i++) {
		HideEntity(fr->DetailMesh[i]);
	}

	tempf3 = MeshWidth(fr->TileMesh[ROOM1]);
	tempf1 = tile_size / tempf3;

	for (tx = 1; tx <= gridsize - 1; tx++) {
		for (ty = 1; ty <= gridsize - 1; ty++) {
			if (fr->grid[ty * gridsize + tx] == 1) {
				tile_type = 0;
				if (tx + 1 < gridsize) tile_type = fr->grid[ty * gridsize + tx + 1] > 0;
				if (tx - 1 >= 0) tile_type += int(fr->grid[ty * gridsize + tx - 1] > 0);

				if (ty + 1 < gridsize) tile_type += int(fr->grid[(ty + 1) * gridsize + tx] > 0);
				if (ty - 1 >= 0) tile_type += int(fr->grid[(ty - 1) * gridsize + tx] > 0);

				// fr\grid[(ty*gridsize)+tx]=tile_type

				int angle = 0;
				switch (tile_type) {
					case 1: {
						tile_entity = CopyEntity(fr->TileMesh[ROOM1]);

						if (fr->grid[(ty + 1) * gridsize + tx] > 0) {
							angle = 180;
						} else if (fr->grid[ty * gridsize + tx - 1] > 0) {
							angle = 270;
						} else if (fr->grid[ty * gridsize + tx + 1] > 0) {
							angle = 90;
						}

						tile_type = ROOM1;
						break;
					}
					case 2: {
						if (fr->grid[(ty - 1) * gridsize + tx] > 0 && fr->grid[(ty + 1) * gridsize + tx] > 0) {
							tile_entity = CopyEntity(fr->TileMesh[ROOM2]);
							tile_type = ROOM2;
						} else if (fr->grid[ty * gridsize + tx + 1] > 0 && fr->grid[ty * gridsize + tx - 1] > 0) {
							tile_entity = CopyEntity(fr->TileMesh[ROOM2]);
							angle = 90;
							tile_type = ROOM2;
						} else {
							tile_entity = CopyEntity(fr->TileMesh[ROOM2C]);
							if (fr->grid[ty * gridsize + tx - 1] > 0 && fr->grid[(ty + 1) * gridsize + tx] > 0) {
								angle = 180;
							} else if (fr->grid[ty * gridsize + tx + 1] > 0 && fr->grid[(ty - 1) * gridsize + tx] > 0) {
							} else if (fr->grid[ty * gridsize + tx - 1] > 0 && fr->grid[(ty - 1) * gridsize + tx] > 0) {
								angle = 270;
							} else {
								angle = 90;
							}
							tile_type = ROOM2C;
						}
						break;
					}
					case 3: {
						tile_entity = CopyEntity(fr->TileMesh[ROOM3]);

						if (fr->grid[(ty - 1) * gridsize + tx] == 0) {
							angle = 180;
						} else if (fr->grid[ty * gridsize + tx - 1] == 0) {
							angle = 90;
						} else if (fr->grid[ty * gridsize + tx + 1] == 0) {
							angle = 270;
						}

						tile_type = ROOM3;
						break;
					}
					case 4: {
						tile_entity = CopyEntity(fr->TileMesh[ROOM4]);
						tile_type = ROOM4;
						break;
					}
					default: {
						DebugLog("tile_type: " + bbStr(tile_type));
					}
				}

				if (tile_type > 0) {
					// 2, 5, 8
					bbRef<Items> it = nullptr;
					if ((ty % 3 == 2) & (itemPlaced[bbInt(Floor(float(ty / 3)))] == 0)) {
						itemPlaced[bbInt(Floor(float(ty / 3)))] = 1;
						it = CreateItem("Log #" + bbStr(bbInt(Floor(float(ty / 3)) + 1.0f)), "paper", 0.0f, 0.5f, 0.0f);
						EntityType(it->collider, HIT_ITEM);
						EntityParent(it->collider, tile_entity);
					}

					// place trees and other details
					// only placed on spots where the value of the heightmap is above 100
					SetBuffer(ImageBuffer(hmap[tile_type]));
					width = ImageWidth(hmap[tile_type]);
					tempf4 = tempf3 / float(width);
					for (lx = 3; lx <= width - 2; lx++) {
						for (ly = 3; ly <= width - 2; ly++) {
							GetColor(lx, width - ly);

							if (ColorRed() > Rand(100, 260)) {
								if (int sel = Rand(0, 7); sel == 0 || sel == 1 || sel == 2 || sel == 3 || sel == 4 || sel == 5 || sel == 6) { // create a tree
									detail_entity = CopyEntity(fr->DetailMesh[1]);
									// EntityType detail_entity,HIT_MAP
									tempf2 = Rnd(0.25f, 0.4f);

									for (i = 0; i <= 3; i++) {
										d = CopyEntity(fr->DetailMesh[4]);
										// ScaleEntity d,tempf2*1.1,tempf2,tempf2*1.1,True
										RotateEntity(d, 0.0f, float(90 * i) + Rnd(-20.0f, 20.0f), 0.0f);
										EntityParent(d, detail_entity);

										EntityFX(d, 1); // +8
									}

									ScaleEntity(detail_entity, tempf2 * 1.1f, tempf2, tempf2 * 1.1f, 1);
									PositionEntity(detail_entity, float(lx) * tempf4 - tempf3 / 2.0f, float(ColorRed()) * 0.03f - Rnd(3.0f, 3.2f), float(ly) * tempf4 - tempf3 / 2.0f, 1);

									float tmp = Rnd(360.0f);
									RotateEntity(detail_entity, Rnd(-5.0f, 5.0f), tmp, 0.0f, 1);

									// EntityAutoFade(detail_entity,4.0,6.0)
								} else if (sel == 7) { // add a rock
									detail_entity = CopyEntity(fr->DetailMesh[2]);
									// EntityType detail_entity,HIT_MAP
									tempf2 = Rnd(0.01f, 0.012f);
									// ScaleEntity detail_entity,tempf2,tempf2*Rnd(1.0,2.0),tempf2,True

									PositionEntity(detail_entity, float(lx) * tempf4 - tempf3 / 2.0f, float(ColorRed()) * 0.03f - 1.3f, float(ly) * tempf4 - tempf3 / 2.0f, 1);

									EntityFX(detail_entity, 1);

									RotateEntity(detail_entity, 0.0f, Rnd(360.0f), 0.0f, 1);
								} else if (sel == 6) { // add a stump
									detail_entity = CopyEntity(fr->DetailMesh[4]);
									// EntityType detail_entity,HIT_MAP
									tempf2 = Rnd(0.1f, 0.12f);
									ScaleEntity(detail_entity, tempf2, tempf2, tempf2, 1);

									PositionEntity(detail_entity, float(lx) * tempf4 - tempf3 / 2.0f, float(ColorRed()) * 0.03f - 1.3f, float(ly) * tempf4 - tempf3 / 2.0f, 1);
								}

								EntityFX(detail_entity, 1);
								// PositionEntity detail_entity,Rnd(0.0,tempf3)-(tempf3/2.0),ColorRed()*0.03-0.05,Rnd(0.0,tempf3)-(tempf3/2.0),True
								EntityParent(detail_entity, tile_entity);
							}
						}
					}
					SetBuffer(BackBuffer());

					TurnEntity(tile_entity, 0.0f, float(angle), 0.0f);

					PositionEntity(tile_entity, x + float(tx) * tile_size, y, z + float(ty) * tile_size, 1);

					ScaleEntity(tile_entity, tempf1, tempf1, tempf1);
					EntityType(tile_entity, HIT_MAP);
					EntityFX(tile_entity, 1);
					EntityParent(tile_entity, fr->Forest_Pivot);
					EntityPickMode(tile_entity, 2);

					if (it != nullptr) EntityParent(it->collider, 0);

					fr->TileEntities[tx + ty * gridsize] = tile_entity;
				} else {
					DebugLog("INVALID TILE @ (" + bbStr(tx) + ", " + bbStr(ty) + "): " + bbStr(tile_type));
				}
			}
		}
	}

	// place the wall
	for (i = 0; i <= 1; i++) {
		ty = (gridsize - 1) * i;

		for (tx = 1; tx <= gridsize - 1; tx++) {
			if (fr->grid[ty * gridsize + tx] == 3) {
				fr->DetailEntities[i] = CopyEntity(fr->DetailMesh[5]);
				ScaleEntity(fr->DetailEntities[i], RoomScale, RoomScale, RoomScale);

				fr->Door[i] = CopyEntity(r->Objects[3]);
				PositionEntity(fr->Door[i], 72.0f * RoomScale, 32.0f * RoomScale, 0.0f, 1);
				RotateEntity(fr->Door[i], 0.0f, 180.0f, 0.0f);
				ScaleEntity(fr->Door[i], 48.0f * RoomScale, 45.0f * RoomScale, 48.0f * RoomScale, 1);
				EntityParent(fr->Door[i], fr->DetailEntities[i]);
				// SetAnimTime fr\Door[i], 0

				frame = CopyEntity(r->Objects[2], fr->Door[i]);
				PositionEntity(frame, 0.0f, 32.0f * RoomScale, 0.0f, 1);
				ScaleEntity(frame, 48.0f * RoomScale, 45.0f * RoomScale, 48.0f * RoomScale, 1);
				EntityParent(frame, fr->DetailEntities[i]);

				EntityType(fr->DetailEntities[i], HIT_MAP);
				// EntityParent frame,fr\DetailEntities[i]
				EntityPickMode(fr->DetailEntities[i], 2);

				PositionEntity(fr->DetailEntities[i], x + float(tx) * tile_size, y, z + float(ty) * tile_size + tile_size / 2.0f - tile_size * float(i), 1);
				RotateEntity(fr->DetailEntities[i], 0.0f, float(180 * i), 0.0f);

				EntityParent(fr->DetailEntities[i], fr->Forest_Pivot);
			}
		}
	}

	CatchErrors("PlaceForest");
}

void PlaceForest_MapCreator(bbRef<Forest> fr, float x, float y, float z, bbRef<Rooms> r) {
	bbVec<int, 5> itemPlaced;
	int width = 0, lx = 0, ly = 0, d = 0;
	float tempf4 = 0.0f;
	CatchErrors("Uncaught (PlaceForest_MapCreator)");
	// local variables
	int tx = 0, ty = 0;
	float tile_size = 12.0f;
	int tile_type = 0;
	int tile_entity = 0, detail_entity = 0;

	float tempf1 = 0.0f, tempf2 = 0.0f, tempf3 = 0.0f;
	int i = 0;

	if (fr->Forest_Pivot != 0) {
		FreeEntity(fr->Forest_Pivot);
		fr->Forest_Pivot = 0;
	}
	for (i = 0; i <= 3; i++) {
		if (fr->TileMesh[i] != 0) {
			FreeEntity(fr->TileMesh[i]);
			fr->TileMesh[i] = 0;
		}
	}
	for (i = 0; i <= 4; i++) {
		if (fr->DetailMesh[i] != 0) {
			FreeEntity(fr->DetailMesh[i]);
			fr->DetailMesh[i] = 0;
		}
	}
	for (i = 0; i <= 9; i++) {
		if (fr->TileTexture[i] != 0) {
			FreeEntity(fr->TileTexture[i]);
			fr->TileTexture[i] = 0;
		}
	}

	fr->Forest_Pivot = CreatePivot();
	PositionEntity(fr->Forest_Pivot, x, y, z, 1);

	// load assets

	bbVec<int, 6> hmap, mask;
	int GroundTexture = LoadTexture_Strict("GFX\\map\\forest\\forestfloor.jpg");
	// TextureBlend GroundTexture, FE_ALPHACURRENT
	int PathTexture = LoadTexture_Strict("GFX\\map\\forest\\forestpath.jpg");
	// TextureBlend PathTexture, FE_ALPHACURRENT

	hmap[ROOM1] = LoadImage_Strict("GFX\\map\\forest\\forest1h.png");
	mask[ROOM1] = LoadTexture_Strict("GFX\\map\\forest\\forest1h_mask.png", 1 + 2);

	hmap[ROOM2] = LoadImage_Strict("GFX\\map\\forest\\forest2h.png");
	mask[ROOM2] = LoadTexture_Strict("GFX\\map\\forest\\forest2h_mask.png", 1 + 2);

	hmap[ROOM2C] = LoadImage_Strict("GFX\\map\\forest\\forest2Ch.png");
	mask[ROOM2C] = LoadTexture_Strict("GFX\\map\\forest\\forest2Ch_mask.png", 1 + 2);

	hmap[ROOM3] = LoadImage_Strict("GFX\\map\\forest\\forest3h.png");
	mask[ROOM3] = LoadTexture_Strict("GFX\\map\\forest\\forest3h_mask.png", 1 + 2);

	hmap[ROOM4] = LoadImage_Strict("GFX\\map\\forest\\forest4h.png");
	mask[ROOM4] = LoadTexture_Strict("GFX\\map\\forest\\forest4h_mask.png", 1 + 2);

	for (i = ROOM1; i <= ROOM4; i++) {
		// TextureBlend mask[i], FE_ALPHAMODULATE

		fr->TileMesh[i] = load_terrain(hmap[i], 0.03f, GroundTexture, PathTexture, mask[i]);
	}

	// detail meshes
	// fr\DetailMesh[0]=LoadMesh_strict("GFX\map\forest\detail\860_1_tree1.b3d")
	// fr\DetailMesh[1]=LoadMesh_strict("GFX\map\forest\detail\860_1_tree1_leaves.b3d")
	fr->DetailMesh[1] = LoadMesh_Strict("GFX\\map\\forest\\detail\\treetest4.b3d"); // 1.b3d)
	// EntityParent fr\DetailMesh[1],fr\DetailMesh[0]
	fr->DetailMesh[2] = LoadMesh_Strict("GFX\\map\\forest\\detail\\rock.b3d");
	fr->DetailMesh[3] = LoadMesh_Strict("GFX\\map\\forest\\detail\\rock2.b3d");
	fr->DetailMesh[4] = LoadMesh_Strict("GFX\\map\\forest\\detail\\treetest5.b3d");
	fr->DetailMesh[5] = LoadMesh_Strict("GFX\\map\\forest\\wall.b3d");

	for (i = ROOM1; i <= ROOM4; i++) {
		HideEntity(fr->TileMesh[i]);
	}
	for (i = 1; i <= 5; i++) {
		HideEntity(fr->DetailMesh[i]);
	}

	tempf3 = MeshWidth(fr->TileMesh[ROOM1]);
	tempf1 = tile_size / tempf3;

	DebugLog("ForestINIT");

	for (tx = 0; tx <= gridsize - 1; tx++) {
		for (ty = 0; ty <= gridsize - 1; ty++) {
			if (fr->grid[ty * gridsize + tx] > 0) {
				tile_type = 0;
				int angle = 0;

				tile_type = bbInt(Ceil(float(fr->grid[ty * gridsize + tx]) / 4.0f));
				if (tile_type == 6) {
					tile_type = 2;
				}
				angle = fr->grid[ty * gridsize + tx] % 4 * 90;

				tile_entity = CopyEntity(fr->TileMesh[tile_type]);

				DebugLog("Tile: " + bbStr(tile_type) + "| Angle: " + bbStr(angle));

				if (tile_type > 0) {
					// 2, 5, 8
					bbRef<Items> it = nullptr;
					if ((ty % 3 == 2) & (itemPlaced[bbInt(Floor(float(ty / 3)))] == 0)) {
						itemPlaced[bbInt(Floor(float(ty / 3)))] = 1;
						it = CreateItem("Log #" + bbStr(bbInt(Floor(float(ty / 3)) + 1.0f)), "paper", 0.0f, 0.5f, 0.0f);
						EntityType(it->collider, HIT_ITEM);
						EntityParent(it->collider, tile_entity);
					}

					// place trees and other details
					// only placed on spots where the value of the heightmap is above 100
					SetBuffer(ImageBuffer(hmap[tile_type]));
					width = ImageWidth(hmap[tile_type]);
					tempf4 = tempf3 / float(width);
					for (lx = 3; lx <= width - 2; lx++) {
						for (ly = 3; ly <= width - 2; ly++) {
							GetColor(lx, width - ly);

							if (ColorRed() > Rand(100, 260)) {
								detail_entity = 0;
								if (int sel = Rand(0, 7); sel == 0 || sel == 1 || sel == 2 || sel == 3 || sel == 4 || sel == 5 || sel == 6) { // create a tree
									detail_entity = CopyEntity(fr->DetailMesh[1]);
									// EntityType detail_entity,HIT_MAP
									tempf2 = Rnd(0.25f, 0.4f);

									for (i = 0; i <= 3; i++) {
										d = CopyEntity(fr->DetailMesh[4]);
										// ScaleEntity d,tempf2*1.1,tempf2,tempf2*1.1,True
										RotateEntity(d, 0.0f, float(90 * i) + Rnd(-20.0f, 20.0f), 0.0f);
										EntityParent(d, detail_entity);

										EntityFX(d, 1); // +8
									}

									ScaleEntity(detail_entity, tempf2 * 1.1f, tempf2, tempf2 * 1.1f, 1);
									PositionEntity(detail_entity, float(lx) * tempf4 - tempf3 / 2.0f, float(ColorRed()) * 0.03f - Rnd(3.0f, 3.2f), float(ly) * tempf4 - tempf3 / 2.0f, 1);

									float tmp = Rnd(360.0f);
									RotateEntity(detail_entity, Rnd(-5.0f, 5.0f), tmp, 0.0f, 1);

									// EntityAutoFade(detail_entity,4.0,6.0)
								} else if (sel == 7) { // add a rock
									detail_entity = CopyEntity(fr->DetailMesh[2]);
									// EntityType detail_entity,HIT_MAP
									tempf2 = Rnd(0.01f, 0.012f);
									// ScaleEntity detail_entity,tempf2,tempf2*Rnd(1.0,2.0),tempf2,True

									PositionEntity(detail_entity, float(lx) * tempf4 - tempf3 / 2.0f, float(ColorRed()) * 0.03f - 1.3f, float(ly) * tempf4 - tempf3 / 2.0f, 1);

									EntityFX(detail_entity, 1);

									RotateEntity(detail_entity, 0.0f, Rnd(360.0f), 0.0f, 1);
								} else if (sel == 6) { // add a stump
									detail_entity = CopyEntity(fr->DetailMesh[4]);
									// EntityType detail_entity,HIT_MAP
									tempf2 = Rnd(0.1f, 0.12f);
									ScaleEntity(detail_entity, tempf2, tempf2, tempf2, 1);

									PositionEntity(detail_entity, float(lx) * tempf4 - tempf3 / 2.0f, float(ColorRed()) * 0.03f - 1.3f, float(ly) * tempf4 - tempf3 / 2.0f, 1);
								}

								if (detail_entity != 0) {
									EntityFX(detail_entity, 1);
									// PositionEntity detail_entity,Rnd(0.0,tempf3)-(tempf3/2.0),ColorRed()*0.03-0.05,Rnd(0.0,tempf3)-(tempf3/2.0),True
									EntityParent(detail_entity, tile_entity);
								}
							}
						}
					}
					SetBuffer(BackBuffer());

					TurnEntity(tile_entity, 0.0f, float(angle), 0.0f);

					PositionEntity(tile_entity, x + float(tx) * tile_size, y, z + float(ty) * tile_size, 1);

					DebugLog("tile_entity: " + bbStr(x + float(tx) * tile_size) + "|" + bbStr(y) + "|" + bbStr(z + float(ty) * tile_size));

					ScaleEntity(tile_entity, tempf1, tempf1, tempf1);
					EntityType(tile_entity, HIT_MAP);
					EntityFX(tile_entity, 1);
					EntityParent(tile_entity, fr->Forest_Pivot);
					EntityPickMode(tile_entity, 2);

					if (it != nullptr) EntityParent(it->collider, 0);

					fr->TileEntities[tx + ty * gridsize] = tile_entity;
				} else {
					DebugLog("INVALID TILE @ (" + bbStr(tx) + ", " + bbStr(ty) + "): " + bbStr(tile_type));
				}

				if (bbEq(Ceil(float(fr->grid[ty * gridsize + tx]) / 4.0f), 6.0f)) {
					for (i = 0; i <= 1; i++) {
						if (fr->Door[i] == 0) {
							fr->DetailEntities[i] = CopyEntity(fr->DetailMesh[5]);
							ScaleEntity(fr->DetailEntities[i], RoomScale, RoomScale, RoomScale);

							fr->Door[i] = CopyEntity(r->Objects[3]);
							PositionEntity(fr->Door[i], 72.0f * RoomScale, 32.0f * RoomScale, 0.0f, 1);
							RotateEntity(fr->Door[i], 0.0f, 180.0f, 0.0f);
							ScaleEntity(fr->Door[i], 48.0f * RoomScale, 45.0f * RoomScale, 48.0f * RoomScale, 1);
							EntityParent(fr->Door[i], fr->DetailEntities[i]);

							int frame = CopyEntity(r->Objects[2], fr->Door[i]);
							PositionEntity(frame, 0.0f, 32.0f * RoomScale, 0.0f, 1);
							ScaleEntity(frame, 48.0f * RoomScale, 45.0f * RoomScale, 48.0f * RoomScale, 1);
							EntityParent(frame, fr->DetailEntities[i]);

							EntityType(fr->DetailEntities[i], HIT_MAP);
							EntityPickMode(fr->DetailEntities[i], 2);

							PositionEntity(fr->DetailEntities[i], x + float(tx) * tile_size, y, z + float(ty) * tile_size, 1);
							RotateEntity(fr->DetailEntities[i], 0.0f, float(angle + 180), 0.0f);
							MoveEntity(fr->DetailEntities[i], 0.0f, 0.0f, -6.0f);

							EntityParent(fr->DetailEntities[i], fr->Forest_Pivot);
							break;
						}
					}
				}
			} else {
				DebugLog("NO TILE FOUND @ (" + bbStr(tx) + ", " + bbStr(ty) + ")");
			}
		}
	}

	DebugLog("ForestINIT END");

	CatchErrors("PlaceForest_MapCreator");
}

void DestroyForest(bbRef<Forest> fr) {
	int i = 0;
	CatchErrors("Uncaught (DestroyForest)");
	int tx = 0, ty = 0;
	for (tx = 0; tx <= gridsize - 1; tx++) {
		for (ty = 0; ty <= gridsize - 1; ty++) {
			if (fr->TileEntities[tx + ty * gridsize] != 0) {
				FreeEntity(fr->TileEntities[tx + ty * gridsize]);
				fr->TileEntities[tx + ty * gridsize] = 0;
				fr->grid[tx + ty * gridsize] = 0;
			}
		}
	}
	if (fr->Door[0] != 0) {
		FreeEntity(fr->Door[0]);
		fr->Door[0] = 0;
	}
	if (fr->Door[1] != 0) {
		FreeEntity(fr->Door[1]);
		fr->Door[0] = 1;
	}
	if (fr->DetailEntities[0] != 0) {
		FreeEntity(fr->DetailEntities[0]);
		fr->DetailEntities[0] = 0;
	}
	if (fr->DetailEntities[1] != 0) {
		FreeEntity(fr->DetailEntities[1]);
		fr->DetailEntities[1] = 0;
	}

	if (fr->Forest_Pivot != 0) {
		FreeEntity(fr->Forest_Pivot);
		fr->Forest_Pivot = 0;
	}
	for (i = 0; i <= 3; i++) {
		if (fr->TileMesh[i] != 0) {
			FreeEntity(fr->TileMesh[i]);
			fr->TileMesh[i] = 0;
		}
	}
	for (i = 0; i <= 4; i++) {
		if (fr->DetailMesh[i] != 0) {
			FreeEntity(fr->DetailMesh[i]);
			fr->DetailMesh[i] = 0;
		}
	}
	for (i = 0; i <= 9; i++) {
		if (fr->TileTexture[i] != 0) {
			FreeEntity(fr->TileTexture[i]);
			fr->TileTexture[i] = 0;
		}
	}

	CatchErrors("DestroyForest");
	// Delete fr
}

void UpdateForest(bbRef<Forest> fr, int ent) {
	CatchErrors("Uncaught (UpdateForest)");
	// local variables
	int tx = 0, ty = 0;
	if (bbAbs(EntityY(ent, 1) - EntityY(fr->Forest_Pivot, 1)) < 12.0f) {
		for (tx = 0; tx <= gridsize - 1; tx++) {
			for (ty = 0; ty <= gridsize - 1; ty++) {
				if (fr->TileEntities[tx + ty * gridsize] != 0) {
					if (bbAbs(EntityX(ent, 1) - EntityX(fr->TileEntities[tx + ty * gridsize], 1)) < 20.0f) {
						if (bbAbs(EntityZ(ent, 1) - EntityZ(fr->TileEntities[tx + ty * gridsize], 1)) < 20.0f) {
							ShowEntity(fr->TileEntities[tx + ty * gridsize]);
						} else {
							HideEntity(fr->TileEntities[tx + ty * gridsize]);
						}
					} else {
						HideEntity(fr->TileEntities[tx + ty * gridsize]);
					}
				}
			}
		}
	}
	CatchErrors("UpdateForest");
}

// -------------------------------------------------------------------------------------------------------

int load_terrain(int hmap, float yscale, int t1, int t2, int mask) {
	int RGB1 = 0, r = 0;

	DebugLog("load_terrain: " + bbStr(hmap));

	// load the heightmap
	if (hmap == 0) RuntimeError("Heightmap image " + bbStr(hmap) + " does not exist.");

	// store heightmap dimensions
	int x = ImageWidth(hmap) - 1, y = ImageHeight(hmap) - 1;
	int lx = 0, ly = 0, index = 0;

	// load texture and lightmaps
	if (t1 == 0) RuntimeError("load_terrain error: invalid texture 1");
	if (t2 == 0) RuntimeError("load_terrain error: invalid texture 2");
	if (mask == 0) RuntimeError("load_terrain error: invalid texture mask");

	// auto scale the textures to the right size
	if (t1) ScaleTexture(t1, float(x >> 2), float(y >> 2));
	if (t2) ScaleTexture(t2, float(x >> 2), float(y >> 2));
	if (mask) ScaleTexture(mask, float(x), float(y));

	// start building the terrain
	int mesh = CreateMesh();
	int surf = CreateSurface(mesh);

	// create some verts for the terrain
	for (ly = 0; ly <= y; ly++) {
		for (lx = 0; lx <= x; lx++) {
			AddVertex(surf, float(lx), 0.0f, float(ly), 1.0f / float(lx), 1.0f / float(ly));
		}
	}
	RenderWorld();

	// connect the verts with faces
	for (ly = 0; ly <= y - 1; ly++) {
		for (lx = 0; lx <= x - 1; lx++) {
			AddTriangle(surf, lx + (x + 1) * ly, lx + (x + 1) * ly + (x + 1), lx + 1 + (x + 1) * ly);
			AddTriangle(surf, lx + 1 + (x + 1) * ly, lx + (x + 1) * ly + (x + 1), lx + 1 + (x + 1) * ly + (x + 1));
		}
	}

	// position the terrain to center 0,0,0
	int mesh2 = CopyMesh(mesh, mesh);
	int surf2 = GetSurface(mesh2, 1);
	PositionMesh(mesh, float(-x) / 2.0f, 0.0f, float(-y) / 2.0f);
	PositionMesh(mesh2, float(-x) / 2.0f, 0.01f, float(-y) / 2.0f);

	// alter vertice height to match the heightmap red channel
	LockBuffer(ImageBuffer(hmap));
	LockBuffer(TextureBuffer(mask));
	// SetBuffer
	for (lx = 0; lx <= x; lx++) {
		for (ly = 0; ly <= y; ly++) {
			// using vertex alpha and two meshes instead of FE_ALPHAWHATEVER
			// it doesn't look perfect but it does the job
			// you might get better results by downscaling the mask to the same size as the heightmap
			float maskX = Min(float(lx) * float(TextureWidth(mask)) / float(ImageWidth(hmap)), float(TextureWidth(mask) - 1));
			float maskY = float(TextureHeight(mask)) - Min(float(ly) * float(TextureHeight(mask)) / float(ImageHeight(hmap)), float(TextureHeight(mask) - 1));
			RGB1 = ReadPixelFast(bbInt(Min(float(lx), float(x - 1))), bbInt(float(y) - Min(float(ly), float(y - 1))), ImageBuffer(hmap));
			r = bbShr(RGB1 & 0xFF0000, 16); // separate out the red
			float alpha = float(bbShr(ReadPixelFast(bbInt(Max(maskX - 5.0f, 5.0f)), bbInt(Max(maskY - 5.0f, 5.0f)), TextureBuffer(mask)) & (int)0xFF000000, 24) / 0xFF);
			alpha += float(bbShr(ReadPixelFast(bbInt(Min(maskX + 5.0f, float(TextureWidth(mask) - 5))), bbInt(Min(maskY + 5.0f, float(TextureHeight(mask) - 5))), TextureBuffer(mask)) & (int)0xFF000000, 24) / 0xFF);
			alpha += float(bbShr(ReadPixelFast(bbInt(Max(maskX - 5.0f, 5.0f)), bbInt(Min(maskY + 5.0f, float(TextureHeight(mask) - 5))), TextureBuffer(mask)) & (int)0xFF000000, 24) / 0xFF);
			alpha += float(bbShr(ReadPixelFast(bbInt(Min(maskX + 5.0f, float(TextureWidth(mask) - 5))), bbInt(Max(maskY - 5.0f, 5.0f)), TextureBuffer(mask)) & (int)0xFF000000, 24) / 0xFF);
			alpha *= 0.25f;
			alpha = Sqr(alpha);

			index = lx + (x + 1) * ly;
			VertexCoords(surf, index, VertexX(surf, index), float(r) * yscale, VertexZ(surf, index));
			VertexCoords(surf2, index, VertexX(surf2, index), float(r) * yscale, VertexZ(surf2, index));
			VertexColor(surf2, index, 255.0f, 255.0f, 255.0f, alpha);
			// set the terrain texture coordinates
			VertexTexCoords(surf, index, float(lx), float(-ly));
			VertexTexCoords(surf2, index, float(lx), float(-ly));
		}
	}
	UnlockBuffer(TextureBuffer(mask));
	UnlockBuffer(ImageBuffer(hmap));

	UpdateNormals(mesh);
	UpdateNormals(mesh2);

	EntityTexture(mesh, t1, 0, 0);
	// EntityTexture mesh,mask,0,1
	EntityTexture(mesh2, t2, 0, 0); // 2

	EntityFX(mesh, 1);
	EntityFX(mesh2, 1 + 2 + 32);

	return mesh;
}
