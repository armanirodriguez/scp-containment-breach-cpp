#include "game.h"
#include "content/register_base.h"

// The quick-load handlers of the events (docs/ARCHITECTURE.md 7.5): each loads an event's models and NPCs step by
// step, one step a frame, while the player plays on. QuickLoadEvents (event/event_system.cpp) keeps the cursor
// QuickLoad_CurrEvent, the percentage and CatchErrors. extract.py moves them here from the chain of QuickLoadEvents
// with the job tools/refactor/jobs/M25/quick_load.json. Each handler is the body of its branch, token for token.

static void quickLoadRoom2sl(bbRef<Event> &e, Game &g, QuickLoadScratch &s) {
	bbRef<Npc> &n = s.n;
	if (bbEq(e->EventState, 0.0f) && e->EventStr != "") {
		if ((e->EventStr != "") & (Left(e->EventStr, 4) != "load")) {
			QuickLoadPercent += 5;
			if (bbInt(e->EventStr) > 9) {
				e->EventStr = "load2";
			} else {
				e->EventStr = bbStr(bbInt(e->EventStr) + 1);
			}
		} else if (e->EventStr == "load2") {
			// For SCP-049
			int skip = 0;
			if (e->room->NPC[0] == nullptr) {
				for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
					if (n->NPCtype == NPCtype049) {
						// e\room\NPC[0] = n
						skip = 1;
						break;
					}
				}

				if (!skip) {
					e->room->NPC[0] = CreateNPC(NPCtype049, EntityX(e->room->Objects[7], 1), EntityY(e->room->Objects[7], 1) + 5.0f, EntityZ(e->room->Objects[7], 1));
					e->room->NPC[0]->HideFromNVG = 1;
					PositionEntity(e->room->NPC[0]->Collider, EntityX(e->room->Objects[7], 1), EntityY(e->room->Objects[7], 1) + 5.0f, EntityZ(e->room->Objects[7], 1));
					ResetEntity(e->room->NPC[0]->Collider);
					RotateEntity(e->room->NPC[0]->Collider, 0.0f, float(e->room->angle + 180), 0.0f);
					e->room->NPC[0]->State = 0.0f;
					e->room->NPC[0]->PrevState = 2;

					DebugLog(bbStr(EntityX(e->room->Objects[7], 1)) + ", " + bbStr(EntityY(e->room->Objects[7], 1)) + ", " + bbStr(EntityZ(e->room->Objects[7], 1)));
				} else {
					DebugLog("Skipped 049 spawning in room2sl");
				}
			}
			QuickLoadPercent = 80;
			e->EventStr = "load3";
		} else if (e->EventStr == "load3") {
			// PositionEntity e\room\NPC[0]\Collider,EntityX(e\room\Objects[7],True),EntityY(e\room\Objects[7],True)+5,EntityZ(e\room\Objects[7],True)
			// ResetEntity e\room\NPC[0]\Collider
			// RotateEntity e\room\NPC[0]\Collider,0,e\room\angle+180,0

			// DebugLog(EntityX(e\room\Objects[7],True)+", "+EntityY(e\room\Objects[7],True)+", "+EntityZ(e\room\Objects[7],True))

			// e\room\NPC[0]\State = 0
			// e\room\NPC[0]\PrevState = 2

			e->EventState = 1.0f;
			if (bbEq(e->EventState2, 0.0f)) e->EventState2 = -350.0f;

			QuickLoadPercent = 100;
		}
	}
}

static void quickLoadRoom2closets(bbRef<Event> &e, Game &g, QuickLoadScratch &s) {
	if (bbEq(e->EventState, 0.0f)) {
		if (e->EventStr == "load0") {
			QuickLoadPercent = 10;
			if (e->room->NPC[0] == nullptr) {
				e->room->NPC[0] = CreateNPC(NPCtypeD, EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1));
			}

			ChangeNPCTextureID(e->room->NPC[0], 4);
			e->EventStr = "load1";
		} else if (e->EventStr == "load1") {
			QuickLoadPercent = 20;
			e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\Room\\Storeroom\\Escape1.ogg");
			e->EventStr = "load2";
		} else if (e->EventStr == "load2") {
			QuickLoadPercent = 35;
			e->room->NPC[0]->SoundChn = PlaySound2(e->room->NPC[0]->Sound, Camera, e->room->NPC[0]->Collider, 12.0f);
			e->EventStr = "load3";
		} else if (e->EventStr == "load3") {
			QuickLoadPercent = 55;
			if (e->room->NPC[1] == nullptr) {
				e->room->NPC[1] = CreateNPC(NPCtypeD, EntityX(e->room->Objects[1], 1), EntityY(e->room->Objects[1], 1), EntityZ(e->room->Objects[1], 1));
			}

			ChangeNPCTextureID(e->room->NPC[1], 2);
			e->EventStr = "load4";
		} else if (e->EventStr == "load4") {
			QuickLoadPercent = 80;
			e->room->NPC[1]->Sound = LoadSound_Strict("SFX\\Room\\Storeroom\\Escape2.ogg");
			e->EventStr = "load5";
		} else if (e->EventStr == "load5") {
			QuickLoadPercent = 100;
			PointEntity(e->room->NPC[0]->Collider, e->room->NPC[1]->Collider);
			PointEntity(e->room->NPC[1]->Collider, e->room->NPC[0]->Collider);

			e->EventState = 1.0f;
		}
	}
}

static void quickLoadRoom3storage(bbRef<Event> &e, Game &g, QuickLoadScratch &s) {
	if (e->room->NPC[0] == nullptr) {
		e->room->NPC[0] = CreateNPC(NPCtype939, 0.0f, 0.0f, 0.0f);
		QuickLoadPercent = 20;
	} else if (e->room->NPC[1] == nullptr) {
		e->room->NPC[1] = CreateNPC(NPCtype939, 0.0f, 0.0f, 0.0f);
		QuickLoadPercent = 50;
	} else if (e->room->NPC[2] == nullptr) {
		e->room->NPC[2] = CreateNPC(NPCtype939, 0.0f, 0.0f, 0.0f);
		QuickLoadPercent = 100;
	} else {
		if (QuickLoadPercent > -1) QuickLoadPercent = 100;
	}
}

static void quickLoadRoom049(bbRef<Event> &e, Game &g, QuickLoadScratch &s) {
	bbRef<Npc> &n = s.n;
	if (bbEq(e->EventState, 0.0f)) {
		if (e->EventStr == "load0") {
			n = CreateNPC(NPCtypeZombie, EntityX(e->room->Objects[4], 1), EntityY(e->room->Objects[4], 1), EntityZ(e->room->Objects[4], 1));
			PointEntity(n->Collider, e->room->obj);
			TurnEntity(n->Collider, 0.0f, 190.0f, 0.0f);
			QuickLoadPercent = 20;
			e->EventStr = "load1";
		} else if (e->EventStr == "load1") {
			n = CreateNPC(NPCtypeZombie, EntityX(e->room->Objects[5], 1), EntityY(e->room->Objects[5], 1), EntityZ(e->room->Objects[5], 1));
			PointEntity(n->Collider, e->room->obj);
			TurnEntity(n->Collider, 0.0f, 20.0f, 0.0f);
			QuickLoadPercent = 60;
			e->EventStr = "load2";
		} else if (e->EventStr == "load2") {
			for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
				if (n->NPCtype == NPCtype049) {
					e->room->NPC[0] = n;
					e->room->NPC[0]->State = 2.0f;
					e->room->NPC[0]->Idle = 1.0f;
					e->room->NPC[0]->HideFromNVG = 1;
					PositionEntity(e->room->NPC[0]->Collider, EntityX(e->room->Objects[4], 1), EntityY(e->room->Objects[4], 1) + 3.0f, EntityZ(e->room->Objects[4], 1));
					ResetEntity(e->room->NPC[0]->Collider);
					break;
				}
			}
			if (e->room->NPC[0] == nullptr) {
				n = CreateNPC(NPCtype049, EntityX(e->room->Objects[4], 1), EntityY(e->room->Objects[4], 1) + 3.0f, EntityZ(e->room->Objects[4], 1));
				PointEntity(n->Collider, e->room->obj);
				n->State = 2.0f;
				n->Idle = 1.0f;
				n->HideFromNVG = 1;
				e->room->NPC[0] = n;
			}
			QuickLoadPercent = 100;
			e->EventState = 1.0f;
		}
	}
}

static void quickLoadRoom205(bbRef<Event> &e, Game &g, QuickLoadScratch &s) {
	int &i = s.i;
	if (bbEq(e->EventState, 0.0f) || e->room->Objects[0] == 0) {
		if (e->EventStr == "load0") {
			e->room->Objects[3] = LoadAnimMesh_Strict("GFX\\npcs\\205_demon1.b3d");
			QuickLoadPercent = 10;
			e->EventStr = "load1";
		} else if (e->EventStr == "load1") {
			e->room->Objects[4] = LoadAnimMesh_Strict("GFX\\npcs\\205_demon2.b3d");
			QuickLoadPercent = 20;
			e->EventStr = "load2";
		} else if (e->EventStr == "load2") {
			e->room->Objects[5] = LoadAnimMesh_Strict("GFX\\npcs\\205_demon3.b3d");
			QuickLoadPercent = 30;
			e->EventStr = "load3";
		} else if (e->EventStr == "load3") {
			e->room->Objects[6] = LoadAnimMesh_Strict("GFX\\npcs\\205_woman.b3d");
			QuickLoadPercent = 40;
			e->EventStr = "load4";
		} else if (e->EventStr == "load4") {
			QuickLoadPercent = 50;
			e->EventStr = "load5";
		} else if (e->EventStr == "load5") {
			for (i = 3; i <= 6; i++) {
				PositionEntity(e->room->Objects[i], EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1), 1);
				RotateEntity(e->room->Objects[i], -90.0f, EntityYaw(e->room->Objects[0], 1), 0.0f, 1);
				ScaleEntity(e->room->Objects[i], 0.05f, 0.05f, 0.05f, 1);
			}
			QuickLoadPercent = 70;
			e->EventStr = "load6";
		} else if (e->EventStr == "load6") {
			// GiveAchievement(Achv205)

			HideEntity(e->room->Objects[3]);
			HideEntity(e->room->Objects[4]);
			HideEntity(e->room->Objects[5]);
			QuickLoadPercent = 100;
			e->EventStr = "loaddone";
			// e\EventState = 1
		}
	}
}

static void quickLoadRoom860(bbRef<Event> &e, Game &g, QuickLoadScratch &s) {
	if (e->EventStr == "load0") {
		QuickLoadPercent = 15;
		ForestNPC = CreateSprite();
		// 0.75 = 0.75*(410.0/410.0) - 0.75*(width/height)
		ScaleSprite(ForestNPC, 0.75f * (140.0f / 410.0f), 0.75f);
		SpriteViewMode(ForestNPC, 4);
		EntityFX(ForestNPC, 1 + 8);
		ForestNPCTex = LoadAnimTexture("GFX\\npcs\\AgentIJ.AIJ", 1 + 2, 140, 410, 0, 4);
		ForestNPCData[0] = 0.0f;
		EntityTexture(ForestNPC, ForestNPCTex, bbInt(ForestNPCData[0]));
		ForestNPCData[1] = 0.0f;
		ForestNPCData[2] = 0.0f;
		HideEntity(ForestNPC);
		e->EventStr = "load1";
	} else if (e->EventStr == "load1") {
		QuickLoadPercent = 40;
		e->EventStr = "load2";
	} else if (e->EventStr == "load2") {
		QuickLoadPercent = 100;
		if (e->room->NPC[0] == nullptr) e->room->NPC[0] = CreateNPC(NPCtype860, 0.0f, 0.0f, 0.0f);
		e->EventStr = "loaddone";
	}
}

static void quickLoadRoom966(bbRef<Event> &e, Game &g, QuickLoadScratch &s) {
	if (bbEq(e->EventState, 1.0f)) {
		e->EventState2 += FPSfactor;
		if (e->EventState2 > 30.0f) {
			if (e->EventStr == "") {
				CreateNPC(NPCtype966, EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1));
				QuickLoadPercent = 50;
				e->EventStr = "load0";
			} else if (e->EventStr == "load0") {
				CreateNPC(NPCtype966, EntityX(e->room->Objects[2], 1), EntityY(e->room->Objects[2], 1), EntityZ(e->room->Objects[2], 1));
				QuickLoadPercent = 100;
				e->EventState = 2.0f;
			}
		} else {
			QuickLoadPercent = bbInt(e->EventState2);
		}
	}
}

static void quickLoadDimension1499(bbRef<Event> &e, Game &g, QuickLoadScratch &s) {
	int &i = s.i;
	float &x = s.x;
	float &z = s.z;
	if (bbEq(e->EventState, 0.0f)) {
		if (e->EventStr == "load0") {
			QuickLoadPercent = 10;
			e->room->Objects[0] = LoadMesh_Strict("GFX\\map\\dimension1499\\1499plane.b3d");
			// Local planetex% = LoadTexture_Strict("GFX\map\dimension1499\grit3.jpg")
			// ScaleTexture planetex%,0.5,0.5
			// EntityTexture e\room\Objects[0],planetex%
			// FreeTexture planetex%
			HideEntity(e->room->Objects[0]);
			e->EventStr = "load1";
		} else if (e->EventStr == "load1") {
			QuickLoadPercent = 30;
			NTF_1499Sky = sky_CreateSky("GFX\\map\\sky\\1499sky");
			e->EventStr = "1";
		} else {
			if (bbInt(e->EventStr) < 16) {
				QuickLoadPercent += 2;
				e->room->Objects[bbInt(e->EventStr)] = LoadMesh_Strict("GFX\\map\\dimension1499\\1499object" + bbStr(bbInt(e->EventStr)) + ".b3d");
				HideEntity(e->room->Objects[bbInt(e->EventStr)]);
				e->EventStr = bbStr(bbInt(e->EventStr) + 1);
			} else if (bbInt(e->EventStr) == 16) {
				QuickLoadPercent = 90;
				CreateChunkParts(e->room);
				e->EventStr = "17";
			} else if (bbInt(e->EventStr) == 17) {
				QuickLoadPercent = 100;
				x = EntityX(e->room->obj);
				z = EntityZ(e->room->obj);
				bbRef<Chunk> ch;
				for (i = -2; i <= 0; i += 2) {
					ch = CreateChunk(-1, x * (float(i) * 2.5f), EntityY(e->room->obj), z, 1);
				}
				for (i = -2; i <= 0; i += 2) {
					ch = CreateChunk(-1, x * (float(i) * 2.5f), EntityY(e->room->obj), z - 40.0f, 1);
				}
				e->EventState = 2.0f;
				e->EventStr = "18";
			}
		}
	}
}

static void registerQuickLoads(core::Registry<EventType> &reg) {
	content::set(reg, "room2sl", &EventType::quickLoad, quickLoadRoom2sl);
	content::set(reg, "room2closets", &EventType::quickLoad, quickLoadRoom2closets);
	content::set(reg, "room3storage", &EventType::quickLoad, quickLoadRoom3storage);
	content::set(reg, "room049", &EventType::quickLoad, quickLoadRoom049);
	content::set(reg, "room205", &EventType::quickLoad, quickLoadRoom205);
	content::set(reg, "room860", &EventType::quickLoad, quickLoadRoom860);
	content::set(reg, "room966", &EventType::quickLoad, quickLoadRoom966);
	content::set(reg, "dimension1499", &EventType::quickLoad, quickLoadDimension1499);
}

void content::registerEventsQuickLoad(Registries &reg) {
	registerQuickLoads(reg.events);
}
