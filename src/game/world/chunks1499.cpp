#include "game.h"

// #########################################################################
// CHUNKS FOR 1499
// #########################################################################

bbArray<int> CHUNKDATA;

void SetChunkDataValues() {
	std::string StrTemp;
	int i = 0, j = 0;
	StrTemp = "";
	SeedRnd(GenerateSeedNumber(RandomSeed));

	for (i = 0; i <= 63; i++) {
		for (j = 0; j <= 63; j++) {
			CHUNKDATA(i, j) = Rand(0, GetINIInt("Data\\1499chunks.INI", "general", "count"));
		}
	}

	SeedRnd(MilliSecs2());
}

void CreateChunkParts(bbRef<Rooms> r) {
	std::string File = "Data\\1499chunks.INI";
	int ChunkAmount = GetINIInt(File, "general", "count");
	int i = 0;
	std::string StrTemp;
	int j = 0;
	bbRef<ChunkPart> chp, chp2;
	int obj = 0;
	StrTemp = "";
	SeedRnd(GenerateSeedNumber(RandomSeed));

	for (i = 0; i <= ChunkAmount; i++) {
		int loc = GetINISectionLocation(File, "chunk" + bbStr(i));
		if (loc > 0) {
			StrTemp = GetINIString2(File, loc, "count");
			chp = bbNew<ChunkPart>();
			chp->Amount = bbInt(StrTemp);
			DebugLog("------------------");
			for (j = 0; j <= bbInt(StrTemp); j++) {
				int objID = bbInt(GetINIString2(File, loc, "obj" + bbStr(j)));
				std::string x = GetINIString2(File, loc, "obj" + bbStr(j) + "-x");
				std::string z = GetINIString2(File, loc, "obj" + bbStr(j) + "-z");
				std::string yaw = GetINIString2(File, loc, "obj" + bbStr(j) + "-yaw");
				DebugLog("1499 chunk X/Z/Yaw: " + x + "|" + z + "|" + yaw);
				chp->obj[j] = CopyEntity(r->Objects[objID]);
				if (Lower(yaw) == "random") {
					chp->RandomYaw[j] = Rnd(360.0f);
					RotateEntity(chp->obj[j], 0.0f, chp->RandomYaw[j], 0.0f);
				} else {
					RotateEntity(chp->obj[j], 0.0f, bbFloat(yaw), 0.0f);
				}
				PositionEntity(chp->obj[j], bbFloat(x), 0.0f, bbFloat(z));
				ScaleEntity(chp->obj[j], RoomScale, RoomScale, RoomScale);
				EntityType(chp->obj[j], HIT_MAP);
				EntityPickMode(chp->obj[j], 2);
				HideEntity(chp->obj[j]);
				// EntityParent chp\obj[j],r\obj
			}
			chp2 = bbBefore(chp);
			if (chp2 != nullptr) {
				chp->ID = chp2->ID + 1;
			}
			DebugLog("<<<<<<<<<<<<<<<<");
			DebugLog("Generated 1499 chunk " + bbStr(chp->ID) + " sucessfully");
		}
	}

	SeedRnd(MilliSecs2());
}

bbRef<Chunk> CreateChunk(int obj, float x, float y, float z, int isSpawnChunk) {
	bbRef<Chunk> ch = bbNew<Chunk>();
	int i = 0;
	bbRef<ChunkPart> chp;

	ch->ChunkPivot = CreatePivot();
	ch->x = x;
	ch->y = y;
	ch->z = z;
	PositionEntity(ch->ChunkPivot, ch->x + 20.0f, ch->y, ch->z + 20.0f, 1);

	ch->IsSpawnChunk = isSpawnChunk;

	// ch\ChunkPivotDebug% = CreateSphere(8,ch\ChunkPivot)
	// EntityColor ch\ChunkPivotDebug,255*(Not isSpawnChunk),255*(isSpawnChunk),0
	// EntityFX ch\ChunkPivotDebug,1

	// ch\ChunkDebugObj = CreateCube(ch\ChunkPivotDebug)
	// ScaleEntity ch\ChunkDebugObj,20,0.1,20
	// EntityColor ch\ChunkDebugObj,Rand(255),Rand(255),Rand(255)
	// EntityFX ch\ChunkDebugObj,1
	// EntityAlpha ch\ChunkDebugObj,0.2

	if (obj > -1) {
		ch->Amount = GetINIInt("Data\\1499chunks.INI", "chunk" + bbStr(obj), "count");
		for (chp = bbFirst<ChunkPart>(); chp != nullptr; chp = bbAfter(chp)) {
			if (chp->ID == obj) {
				for (i = 0; i <= ch->Amount; i++) {
					ch->obj[i] = CopyEntity(chp->obj[i], ch->ChunkPivot);
				}
			}
		}
	}

	ch->PlatForm = CopyEntity(PlayerRoom->Objects[0], ch->ChunkPivot);
	EntityType(ch->PlatForm, HIT_MAP);
	EntityPickMode(ch->PlatForm, 2);

	return ch;
}

void UpdateChunks(bbRef<Rooms> r, int ChunkPartAmount, int spawnNPCs) {
	bbRef<Chunk> ch;
	std::string StrTemp;
	int i = 0;
	float x = 0.0f, z = 0.0f;
	bbRef<Chunk> ch2;
	float y = 0.0f;
	bbRef<NPCs> n;
	int j = 0;
	float ChunkX = 0.0f, ChunkZ = 0.0f, ChunkMaxDistance = 120.0f;

	ChunkX = float(bbInt(EntityX(Collider) / 40.0f));
	ChunkZ = float(bbInt(EntityZ(Collider) / 40.0f));

	y = EntityY(PlayerRoom->obj);
	x = -ChunkMaxDistance + ChunkX * 40.0f;
	z = -ChunkMaxDistance + ChunkZ * 40.0f;

	int CurrChunkData = 0, MaxChunks = GetINIInt("Data\\1499chunks.INI", "general", "count");

	do {
		int chunkfound = 0;
		for (ch = bbFirst<Chunk>(); ch != nullptr; ch = bbAfter(ch)) {
			if (bbEq(ch->x, x)) {
				if (bbEq(ch->z, z)) {
					chunkfound = 1;
					break;
				}
			}
		}
		if (!chunkfound) {
			CurrChunkData = CHUNKDATA(bbInt(bbAbs(std::fmod((x + 32.0f) / 40.0f, 64.0f))), bbInt(bbAbs(std::fmod((z + 32.0f) / 40.0f, 64.0f))));
			// ch2 = CreateChunk(Rand(0,GetINIInt("Data\1499chunks.INI","general","count")),x#,y#,z#)
			ch2 = CreateChunk(CurrChunkData, x, y, z);
			ch2->IsSpawnChunk = 0;
		}
		x += 40.0f;
		if (x > ChunkMaxDistance + ChunkX * 40.0f) {
			z += 40.0f;
			x = -ChunkMaxDistance + ChunkX * 40.0f;
		}
	} while (!(z > ChunkMaxDistance + ChunkZ * 40.0f));

	for (ch = bbFirst<Chunk>(); ch != nullptr; ch = bbAfter(ch)) {
		//		If DebugHUD
		//			ShowEntity ch\ChunkPivotDebug
		//		Else
		//			HideEntity ch\ChunkPivotDebug
		//		EndIf
		if (!ch->IsSpawnChunk) {
			if (Distance(EntityX(Collider), EntityZ(Collider), EntityX(ch->ChunkPivot), EntityZ(ch->ChunkPivot)) > ChunkMaxDistance) {
				FreeEntity(ch->ChunkPivot);
				bbDelete(ch);
			}
		}
	}

	int currNPCNumb = 0;
	for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
		if (n->NPCtype == NPCtype1499) {
			currNPCNumb++;
		}
	}

	int MaxNPCs = 64; // <---- the maximum amount of NPCs in dimension1499
	bbRef<Events> e;
	for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
		if (e->room == PlayerRoom) {
			if (e->room->NPC[0] != nullptr) {
				MaxNPCs = 16;
				break;
			}
		}
	}

	if (currNPCNumb < MaxNPCs) {
		switch (Rand(1, 8)) {
			case 1: {
				float tmp = Rnd(40.0f, 80.0f);
				n = CreateNPC(NPCtype1499, EntityX(Collider) + tmp, EntityY(PlayerRoom->obj) + 0.5f, EntityZ(Collider) + Rnd(40.0f, 80.0f));
				break;
			}
			case 2: {
				float tmp2 = Rnd(40.0f, 80.0f);
				n = CreateNPC(NPCtype1499, EntityX(Collider) + tmp2, EntityY(PlayerRoom->obj) + 0.5f, EntityZ(Collider) + Rnd(-40.0f, 40.0f));
				break;
			}
			case 3: {
				float tmp3 = Rnd(40.0f, 80.0f);
				n = CreateNPC(NPCtype1499, EntityX(Collider) + tmp3, EntityY(PlayerRoom->obj) + 0.5f, EntityZ(Collider) + Rnd(-40.0f, -80.0f));
				break;
			}
			case 4: {
				float tmp4 = Rnd(-40.0f, 40.0f);
				n = CreateNPC(NPCtype1499, EntityX(Collider) + tmp4, EntityY(PlayerRoom->obj) + 0.5f, EntityZ(Collider) + Rnd(-40.0f, -80.0f));
				break;
			}
			case 5: {
				float tmp5 = Rnd(-40.0f, -80.0f);
				n = CreateNPC(NPCtype1499, EntityX(Collider) + tmp5, EntityY(PlayerRoom->obj) + 0.5f, EntityZ(Collider) + Rnd(-40.0f, -80.0f));
				break;
			}
			case 6: {
				float tmp6 = Rnd(-40.0f, -80.0f);
				n = CreateNPC(NPCtype1499, EntityX(Collider) + tmp6, EntityY(PlayerRoom->obj) + 0.5f, EntityZ(Collider) + Rnd(-40.0f, 40.0f));
				break;
			}
			case 7: {
				float tmp7 = Rnd(-40.0f, -80.0f);
				n = CreateNPC(NPCtype1499, EntityX(Collider) + tmp7, EntityY(PlayerRoom->obj) + 0.5f, EntityZ(Collider) + Rnd(40.0f, 80.0f));
				break;
			}
			case 8: {
				float tmp8 = Rnd(-40.0f, 40.0f);
				n = CreateNPC(NPCtype1499, EntityX(Collider) + tmp8, EntityY(PlayerRoom->obj) + 0.5f, EntityZ(Collider) + Rnd(40.0f, 80.0f));
				break;
			}
		}
		if (Rand(2) == 1) n->State2 = 1500.0f;
		n->Angle = Rnd(360.0f);
	} else {
		for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
			if (n->NPCtype == NPCtype1499) {
				if (n->PrevState == 0) {
					if ((EntityDistance(n->Collider, Collider) > ChunkMaxDistance) | (EntityY(n->Collider) < EntityY(PlayerRoom->obj) - 5.0f)) {
						// This will be updated like this so that new NPCs can spawn for the player
						RemoveNPC(n);
					}
				}
			}
		}
	}
}

void HideChunks() {
	bbRef<Chunk> ch;
	int i = 0;

	for (ch = bbFirst<Chunk>(); ch != nullptr; ch = bbAfter(ch)) {
		if (!ch->IsSpawnChunk) {
			for (i = 0; i <= ch->Amount; i++) {
				FreeEntity(ch->obj[i]);
			}
			FreeEntity(ch->PlatForm);
			FreeEntity(ch->ChunkPivot);
			bbDelete(ch);
		}
	}
}

void DeleteChunks() {
	bbDeleteEach<Chunk>();
	bbDeleteEach<ChunkPart>();
}

void UpdateLeave1499() {
	bbRef<Rooms> r;
	bbRef<Items> it;
	bbRef<Rooms> r2;
	int i = 0;
	bbRef<Rooms> r1499;

	if (!Wearing1499 && PlayerRoom->RoomTemplate->Name == "dimension1499") {
		for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
			if (r == NTF_1499PrevRoom) {
				BlinkTimer = -1.0f;
				NTF_1499X = EntityX(Collider);
				NTF_1499Y = EntityY(Collider);
				NTF_1499Z = EntityZ(Collider);
				PositionEntity(Collider, NTF_1499PrevX, NTF_1499PrevY + 0.05f, NTF_1499PrevZ);
				ResetEntity(Collider);
				PlayerRoom = r;
				UpdateDoors();
				UpdateRooms();
				if (PlayerRoom->RoomTemplate->Name == "room3storage") {
					if (EntityY(Collider) < -4600.0f * RoomScale) {
						for (i = 0; i <= 2; i++) {
							PlayerRoom->NPC[i]->State = 2.0f;
							PositionEntity(PlayerRoom->NPC[i]->Collider, EntityX(PlayerRoom->Objects[bbInt(PlayerRoom->NPC[i]->State2)], 1), EntityY(PlayerRoom->Objects[bbInt(PlayerRoom->NPC[i]->State2)], 1) + 0.2f, EntityZ(PlayerRoom->Objects[bbInt(PlayerRoom->NPC[i]->State2)], 1));
							ResetEntity(PlayerRoom->NPC[i]->Collider);
							PlayerRoom->NPC[i]->State2 += 1.0f;
							if (PlayerRoom->NPC[i]->State2 > double(PlayerRoom->NPC[i]->PrevState)) PlayerRoom->NPC[i]->State2 = float(PlayerRoom->NPC[i]->PrevState - 3);
						}
					}
				} else if (PlayerRoom->RoomTemplate->Name == "pocketdimension") {
					CameraFogColor(Camera, 0.0f, 0.0f, 0.0f);
					CameraClsColor(Camera, 0.0f, 0.0f, 0.0f);
				}
				for (r2 = bbFirst<Rooms>(); r2 != nullptr; r2 = bbAfter(r2)) {
					if (r2->RoomTemplate->Name == "dimension1499") {
						r1499 = r2;
						break;
					}
				}
				for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
					it->disttimer = 0.0f;
					if (it->itemtemplate->tempname == "scp1499" || it->itemtemplate->tempname == "super1499") {
						if (EntityY(it->collider) >= EntityY(r1499->obj) - 5.0f) {
							PositionEntity(it->collider, NTF_1499PrevX, NTF_1499PrevY + (EntityY(it->collider) - EntityY(r1499->obj)), NTF_1499PrevZ);
							ResetEntity(it->collider);
							break;
						}
					}
				}
				r1499 = nullptr;
				ShouldEntitiesFall = 0;
				PlaySound_Strict(LoadTempSound("SFX\\SCP\\1499\\Exit.ogg"));
				NTF_1499PrevX = 0.0f;
				NTF_1499PrevY = 0.0f;
				NTF_1499PrevZ = 0.0f;
				NTF_1499PrevRoom = nullptr;
				break;
			}
		}
	}
}
