#include "game.h"
#include "content/register_base.h"

// The NPC types of the base game (docs/ARCHITECTURE.md 7.4). extract.py moves their hooks here from the chains
// of CreateNPC (npc/npc_system.cpp), NPCSpeedChange and Console_SpawnNPC (npc/ai.cpp) and from the realType
// switch of UpdateMTFUnit (npc/mtf.cpp, since M20 content/npcs/mtf_unit.cpp), with the jobs in tools/refactor/jobs/M17. Each hook is the body of its
// branch, token for token.

// What a handler of the realType switch writes into realType: the name of its kind in UpdateMTFUnit's message.
static std::string mtfNameOf(void (*handler)(std::string &realType)) {
	std::string realType;
	handler(realType);
	return realType;
}

// A name the spawn command accepts for the type of key.
static void addConsoleName(core::Registry<NpcType> &reg, const std::string &name, const std::string &key) {
	const NpcType *type = reg.find(key);
	if (type == nullptr) RuntimeError("Base content: there is no NPC type \"" + key + "\"");
	std::vector<std::string> names = type->consoleNames;
	names.push_back(name);
	content::set(reg, key, &NpcType::consoleNames, std::move(names));
}

// The branch of Console_SpawnNPC whose first name is name, on the type of key.
static void setConsoleSpawned(core::Registry<NpcType> &reg, const std::string &name, const std::string &key, decltype(NpcType::consoleSpawned) hook) {
	addConsoleName(reg, name, key);
	content::set(reg, key, &NpcType::consoleSpawned, std::move(hook));
}

static void createScp173(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	float &temp = s.temp;
	n->NVName = "SCP-173";
	n->Collider = CreatePivot();
	EntityRadius(n->Collider, 0.23f, 0.32f);
	EntityType(n->Collider, HIT_PLAYER);
	n->Gravity = 1;

	n->obj = LoadMesh_Strict("GFX\\npcs\\173_2.b3d");

	// On Halloween set jack-o-latern texture.
	if (Left(CurrentDate(), 7) == "31 Oct ") {
		HalloweenTex = 1;
		int texFestive = LoadTexture_Strict("GFX\\npcs\\173h.pt", 1);
		EntityTexture(n->obj, texFestive, 0, 0);
		FreeTexture(texFestive);
	}

	float tmp = GetINIFloat("DATA\\NPCs.ini", "SCP-173", "scale");
	temp = tmp / MeshDepth(n->obj);
	ScaleEntity(n->obj, temp, temp, temp);

	n->Speed = GetINIFloat("DATA\\NPCs.ini", "SCP-173", "speed") / 100.0f;

	n->obj2 = LoadMesh_Strict("GFX\\173box.b3d");
	ScaleEntity(n->obj2, RoomScale, RoomScale, RoomScale);
	HideEntity(n->obj2);

	n->CollRadius = 0.32f;
}

static void createScp106(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	float &temp = s.temp;
	n->NVName = "SCP-106";
	n->Collider = CreatePivot();
	n->GravityMult = 0.0f;
	n->MaxGravity = 0.0f;
	EntityRadius(n->Collider, 0.2f);
	EntityType(n->Collider, HIT_PLAYER);
	n->obj = LoadAnimMesh_Strict("GFX\\npcs\\106_2.b3d");

	temp = GetINIFloat("DATA\\NPCs.ini", "SCP-106", "scale") / 2.2f;
	ScaleEntity(n->obj, temp, temp, temp);

	int OldManEyes = LoadTexture_Strict("GFX\\npcs\\oldmaneyes.jpg");

	n->Speed = GetINIFloat("DATA\\NPCs.ini", "SCP-106", "speed") / 100.0f;

	n->obj2 = CreateSprite();
	ScaleSprite(n->obj2, 0.03f, 0.03f);
	EntityTexture(n->obj2, OldManEyes);
	EntityBlend(n->obj2, 3);
	EntityFX(n->obj2, 1 + 8);
	SpriteViewMode(n->obj2, 2);

	FreeTexture(OldManEyes);
}

static void createGuard(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	float &temp = s.temp;
	n->NVName = "Human";
	n->Collider = CreatePivot();
	EntityRadius(n->Collider, 0.2f);
	// EntityRadius Collider, 0.15, 0.30
	EntityType(n->Collider, HIT_PLAYER);
	n->obj = CopyEntity(GuardObj); // LoadAnimMesh_Strict("GFX\npcs\mtf.b3d")

	n->Speed = GetINIFloat("DATA\\NPCs.ini", "Guard", "speed") / 100.0f;
	temp = GetINIFloat("DATA\\NPCs.ini", "Guard", "scale") / 2.5f;

	ScaleEntity(n->obj, temp, temp, temp);

	MeshCullBox(n->obj, -MeshWidth(GuardObj), -MeshHeight(GuardObj), -MeshDepth(GuardObj), MeshWidth(GuardObj) * 2.0f, MeshHeight(GuardObj) * 2.0f, MeshDepth(GuardObj) * 2.0f);
}

static void createMtf(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	bbRef<Room> &r = s.r;
	float &temp = s.temp;
	n->NVName = "Human";
	n->Collider = CreatePivot();
	EntityRadius(n->Collider, 0.2f);
	// EntityRadius Collider, 0.15, 0.30
	EntityType(n->Collider, HIT_PLAYER);
	// EntityPickMode n\Collider, 1
	n->obj = CopyEntity(MTFObj); // LoadAnimMesh_Strict("GFX\npcs\mtf.b3d")

	n->Speed = GetINIFloat("DATA\\NPCs.ini", "MTF", "speed") / 100.0f;

	temp = GetINIFloat("DATA\\NPCs.ini", "MTF", "scale") / 2.5f;

	ScaleEntity(n->obj, temp, temp, temp);

	MeshCullBox(n->obj, -MeshWidth(MTFObj), -MeshHeight(MTFObj), -MeshDepth(MTFObj), MeshWidth(MTFObj) * 2.0f, MeshHeight(MTFObj) * 2.0f, MeshDepth(MTFObj) * 2.0f);

	if (MTFSFX(0) == 0) {
		MTFSFX(0) = LoadSound_Strict("SFX\\Character\\MTF\\ClassD1.ogg");
		MTFSFX(1) = LoadSound_Strict("SFX\\Character\\MTF\\ClassD2.ogg");
		MTFSFX(2) = LoadSound_Strict("SFX\\Character\\MTF\\ClassD3.ogg");
		MTFSFX(3) = LoadSound_Strict("SFX\\Character\\MTF\\ClassD4.ogg");
		// MTFSFX(4)=LoadSound_Strict("SFX\Character\MTF\Tesla0.ogg")
		MTFSFX(5) = LoadSound_Strict("SFX\\Character\\MTF\\Beep.ogg");
		MTFSFX(6) = LoadSound_Strict("SFX\\Character\\MTF\\Breath.ogg");
	}
	if (MTFrooms[6] == nullptr) {
		for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
			if (std::string sel = Lower(r->roomTemplate->Name); sel == "room106") {
				MTFrooms[0] = r;
			} else if (sel == "roompj") {
				MTFrooms[1] = r;
			} else if (sel == "room079") {
				MTFrooms[2] = r;
			} else if (sel == "room2poffices") {
				MTFrooms[3] = r;
			} else if (sel == "914") {
				MTFrooms[4] = r;
			} else if (sel == "coffin") {
				MTFrooms[5] = r;
			} else if (sel == "start") {
				MTFrooms[6] = r;
			}
		}
	}
}

static void createClassD(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	float &temp = s.temp;
	n->NVName = "Human";
	n->Collider = CreatePivot();
	EntityRadius(n->Collider, 0.32f);
	EntityType(n->Collider, HIT_PLAYER);

	n->obj = CopyEntity(ClassDObj);

	temp = 0.5f / MeshWidth(n->obj);
	ScaleEntity(n->obj, temp, temp, temp);

	n->Speed = 2.0f / 100.0f;

	MeshCullBox(n->obj, -MeshWidth(ClassDObj), -MeshHeight(ClassDObj), -MeshDepth(ClassDObj), MeshWidth(ClassDObj) * 2.0f, MeshHeight(ClassDObj) * 2.0f, MeshDepth(ClassDObj) * 2.0f);

	n->CollRadius = 0.32f;
}

static void createScp372(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	float &temp = s.temp;
	n->Collider = CreatePivot();
	EntityRadius(n->Collider, 0.2f);
	n->obj = LoadAnimMesh_Strict("GFX\\npcs\\372.b3d");

	temp = 0.35f / MeshWidth(n->obj);
	ScaleEntity(n->obj, temp, temp, temp);
}

static void createScp5131(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	float &temp = s.temp;
	n->NVName = "SCP-513-1";
	n->Collider = CreatePivot();
	EntityRadius(n->Collider, 0.2f);
	n->obj = LoadAnimMesh_Strict("GFX\\npcs\\bll.b3d");

	n->obj2 = CopyEntity(n->obj);
	EntityAlpha(n->obj2, 0.6f);

	temp = 1.8f / MeshWidth(n->obj);
	ScaleEntity(n->obj, temp, temp, temp);
	ScaleEntity(n->obj2, temp, temp, temp);
}

static void createScp096(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	float &temp = s.temp;
	n->NVName = "SCP-096";
	n->Collider = CreatePivot();
	EntityRadius(n->Collider, 0.26f);
	EntityType(n->Collider, HIT_PLAYER);
	n->obj = LoadAnimMesh_Strict("GFX\\npcs\\scp096.b3d");

	n->Speed = GetINIFloat("DATA\\NPCs.ini", "SCP-096", "speed") / 100.0f;

	temp = GetINIFloat("DATA\\NPCs.ini", "SCP-096", "scale") / 3.0f;
	ScaleEntity(n->obj, temp, temp, temp);

	MeshCullBox(n->obj, -MeshWidth(n->obj) * 2.0f, -MeshHeight(n->obj) * 2.0f, -MeshDepth(n->obj) * 2.0f, MeshWidth(n->obj) * 2.0f, MeshHeight(n->obj) * 4.0f, MeshDepth(n->obj) * 4.0f);

	n->CollRadius = 0.26f;
}

static void createScp049(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	float &temp = s.temp;
	n->NVName = "SCP-049";
	n->Collider = CreatePivot();
	EntityRadius(n->Collider, 0.2f);
	EntityType(n->Collider, HIT_PLAYER);
	// n\obj = LoadAnimMesh_Strict("GFX\npcs\scp-049.b3d")
	n->obj = CopyEntity(NPC049OBJ);

	n->Speed = GetINIFloat("DATA\\NPCs.ini", "SCP-049", "speed") / 100.0f;

	temp = GetINIFloat("DATA\\NPCs.ini", "SCP-049", "scale");
	ScaleEntity(n->obj, temp, temp, temp);

	n->Sound = LoadSound_Strict("SFX\\Horror\\Horror12.ogg");

	if (HorrorSFX(13) == 0) HorrorSFX(13) = LoadSound_Strict("SFX\\Horror\\Horror13.ogg");

	n->CanUseElevator = 1;
}

static void createScp0492(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	float &temp = s.temp;
	n->NVName = "Human";
	n->Collider = CreatePivot();
	EntityRadius(n->Collider, 0.2f);
	EntityType(n->Collider, HIT_PLAYER);

	// For n2.NPCs = Each NPCs
	//	If n\NPCtype = n2\NPCtype And n<>n2 Then
	//		n\obj = CopyEntity (n2\obj)
	//		Exit
	//	EndIf
	// Next

	if (n->obj == 0) {
		// n\obj = LoadAnimMesh_Strict("GFX\npcs\zombie1.b3d")
		n->obj = CopyEntity(NPC0492OBJ);

		temp = GetINIFloat("DATA\\NPCs.ini", "SCP-049-2", "scale") / 2.5f;
		ScaleEntity(n->obj, temp, temp, temp);

		MeshCullBox(n->obj, -MeshWidth(n->obj), -MeshHeight(n->obj), -MeshDepth(n->obj), MeshWidth(n->obj) * 2.0f, MeshHeight(n->obj) * 2.0f, MeshDepth(n->obj) * 2.0f);
	}

	n->Speed = GetINIFloat("DATA\\NPCs.ini", "SCP-049-2", "speed") / 100.0f;

	SetAnimTime(n->obj, 107.0f);

	n->Sound = LoadSound_Strict("SFX\\SCP\\049\\0492Breath.ogg");

	n->HP = 100;
}

static void createApache(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	float &temp = s.temp;
	int &i = s.i;
	n->NVName = "Human";
	n->GravityMult = 0.0f;
	n->MaxGravity = 0.0f;
	n->Collider = CreatePivot();
	EntityRadius(n->Collider, 0.2f);
	n->obj = CopyEntity(ApacheObj); // LoadAnimMesh_Strict("GFX\apache.b3d")

	n->obj2 = CopyEntity(ApacheRotorObj); // LoadAnimMesh_Strict("GFX\apacherotor.b3d",n\obj)
	EntityParent(n->obj2, n->obj);

	for (i = -1; i <= 1; i += 2) {
		int rotor2 = CopyEntity(n->obj2, n->obj2);
		RotateEntity(rotor2, 0.0f, 4.0f * float(i), 0.0f);
		EntityAlpha(rotor2, 0.5f);
	}

	n->obj3 = LoadAnimMesh_Strict("GFX\\apacherotor2.b3d", n->obj);
	PositionEntity(n->obj3, 0.0f, 2.15f, -5.48f);

	EntityType(n->Collider, HIT_APACHE);
	EntityRadius(n->Collider, 3.0f);

	for (i = -1; i <= 1; i += 2) {
		int Light1 = CreateLight(2, n->obj);
		// room\LightDist[i] = range
		LightRange(Light1, 2.0f);
		LightColor(Light1, 255.0f, 255.0f, 255.0f);
		PositionEntity(Light1, 1.65f * float(i), 1.17f, -0.25f);

		int lightsprite = CreateSprite(n->obj);
		PositionEntity(lightsprite, 1.65f * float(i), 1.17f, 0.0f, 0);
		ScaleSprite(lightsprite, 0.13f, 0.13f);
		EntityTexture(lightsprite, LightSpriteTex(0));
		EntityBlend(lightsprite, 3);
		EntityFX(lightsprite, 1 + 8);
	}

	temp = 0.6f;
	ScaleEntity(n->obj, temp, temp, temp);
}

static void createTentacle(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	bbRef<Npc> &n2 = s.n2;
	n->NVName = "Unidentified";

	n->Collider = CreatePivot();

	for (n2 = bbFirst<Npc>(); n2 != nullptr; n2 = bbAfter(n2)) {
		if (n->NPCtype == n2->NPCtype && n != n2) {
			n->obj = CopyEntity(n2->obj);
			break;
		}
	}

	if (n->obj == 0) {
		n->obj = LoadAnimMesh_Strict("GFX\\NPCs\\035tentacle.b3d");
		ScaleEntity(n->obj, 0.065f, 0.065f, 0.065f);
	}

	SetAnimTime(n->obj, 283.0f);
}

static void createScp860(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	int &tex = s.tex;
	int &BLEND_ADD = s.BLEND_ADD;
	float &temp = s.temp;
	n->NVName = "Unidentified";

	n->Collider = CreatePivot();
	EntityRadius(n->Collider, 0.25f);
	EntityType(n->Collider, HIT_PLAYER);
	n->obj = LoadAnimMesh_Strict("GFX\\npcs\\forestmonster.b3d");

	EntityFX(n->obj, 1);

	tex = LoadTexture_Strict("GFX\\npcs\\860_eyes.png", 1 + 2);

	n->obj2 = CreateSprite();
	ScaleSprite(n->obj2, 0.1f, 0.1f);
	EntityTexture(n->obj2, tex);
	FreeTexture(tex);

	EntityFX(n->obj2, 1 + 8);
	EntityBlend(n->obj2, BLEND_ADD); // BUG?: BLEND_ADD is an undeclared variable in NPCs.bb, not a constant (here the scratch int, always 0), so the eyes of SCP-860-2 get blend mode 0 instead of the additive mode 3. Kept: the original does the same.
	SpriteViewMode(n->obj2, 2);

	n->Speed = GetINIFloat("DATA\\NPCs.ini", "forestmonster", "speed") / 100.0f;

	temp = GetINIFloat("DATA\\NPCs.ini", "forestmonster", "scale") / 20.0f;
	ScaleEntity(n->obj, temp, temp, temp);

	MeshCullBox(n->obj, -MeshWidth(n->obj) * 2.0f, -MeshHeight(n->obj) * 2.0f, -MeshDepth(n->obj) * 2.0f, MeshWidth(n->obj) * 2.0f, MeshHeight(n->obj) * 4.0f, MeshDepth(n->obj) * 4.0f);

	n->CollRadius = 0.25f;
}

static void createScp939(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	bbRef<Npc> &n2 = s.n2;
	float &temp = s.temp;
	int &i = s.i;
	// i = 53
	// For n2.NPCs = Each NPCs
	//	If (n\NPCtype = n2\NPCtype) And (n<>n2) Then i=i+36
	// Next
	// n\NVName = "SCP-939-"+i
	int amount939 = 0;
	for (n2 = bbFirst<Npc>(); n2 != nullptr; n2 = bbAfter(n2)) {
		if (n->NPCtype == n2->NPCtype && n != n2) {
			amount939++;
		}
	}
	if (amount939 == 0) i = 53;
	if (amount939 == 1) i = 89;
	if (amount939 == 2) i = 96;
	n->NVName = "SCP-939-" + bbStr(i);

	n->Collider = CreatePivot();
	EntityRadius(n->Collider, 0.3f);
	EntityType(n->Collider, HIT_PLAYER);
	for (n2 = bbFirst<Npc>(); n2 != nullptr; n2 = bbAfter(n2)) {
		if (n->NPCtype == n2->NPCtype && n != n2) {
			n->obj = CopyEntity(n2->obj);
			break;
		}
	}

	if (n->obj == 0) {
		n->obj = LoadAnimMesh_Strict("GFX\\NPCs\\scp-939.b3d");

		// If BumpEnabled Then
		//	bump1 = LoadTexture_Strict("GFX\npcs\scp-939_licker_normal.png")
		//	;TextureBlend bump1, FE_BUMP ;USE DOT3
		//
		//	For i = 2 To CountSurfaces(n\obj)
		//		sf = GetSurface(n\obj,i)
		//		b = GetSurfaceBrush( sf )
		//		If b<>0 Then
		//			t1 = GetBrushTexture(b,0)
		//			If t1<>0 Then
		//				Select Lower(StripPath(TextureName(t1)))
		//					Case "scp-939-licker_diffusetest01.png"
		//
		//						;BrushTexture b, bump1, 0, 0
		//						BrushTexture b, t1, 0, 1
		//						PaintSurface sf,b
		//
		//                  ;If StripPath(TextureName(t1)) <> "" Then FreeTexture t1
		//                  ;FreeBrush b
		//				End Select
		//				FreeTexture t1
		//			EndIf
		//			FreeBrush b
		//		EndIf
		//	Next
		//	FreeTexture bump1
		// EndIf

		temp = GetINIFloat("DATA\\NPCs.ini", "SCP-939", "scale") / 2.5f;
		ScaleEntity(n->obj, temp, temp, temp);
	}

	n->Speed = GetINIFloat("DATA\\NPCs.ini", "SCP-939", "speed") / 100.0f;

	n->CollRadius = 0.3f;
}

static void createScp066(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	float &temp = s.temp;
	n->NVName = "SCP-066";
	n->Collider = CreatePivot();
	EntityRadius(n->Collider, 0.2f);
	EntityType(n->Collider, HIT_PLAYER);

	n->obj = LoadAnimMesh_Strict("GFX\\NPCs\\scp-066.b3d");
	temp = GetINIFloat("DATA\\NPCs.ini", "SCP-066", "scale") / 2.5f;
	ScaleEntity(n->obj, temp, temp, temp);

	// If BumpEnabled Then
	//	diff1 = LoadTexture_Strict("GFX\npcs\scp-066_diffuse01.jpg")
	//	bump1 = LoadTexture_Strict("GFX\npcs\scp-066_normal.png")
	//	;TextureBlend bump1, FE_BUMP ;USE DOT3
	//	EntityTexture n\obj, bump1, 0, 1
	//	EntityTexture n\obj, diff1, 0, 2
	//	FreeTexture diff1
	//	FreeTexture bump1
	// EndIf

	n->Speed = GetINIFloat("DATA\\NPCs.ini", "SCP-066", "speed") / 100.0f;
}

static void createScp966(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	bbRef<Npc> &n2 = s.n2;
	float &temp = s.temp;
	int &i = s.i;
	i = 1;
	for (n2 = bbFirst<Npc>(); n2 != nullptr; n2 = bbAfter(n2)) {
		if (n->NPCtype == n2->NPCtype && n != n2) i++;
	}
	n->NVName = "SCP-966-" + bbStr(i);

	n->Collider = CreatePivot();
	EntityRadius(n->Collider, 0.2f);

	for (n2 = bbFirst<Npc>(); n2 != nullptr; n2 = bbAfter(n2)) {
		if (n->NPCtype == n2->NPCtype && n != n2) {
			n->obj = CopyEntity(n2->obj);
			break;
		}
	}

	if (n->obj == 0) {
		n->obj = LoadAnimMesh_Strict("GFX\\npcs\\scp-966.b3d");
	}

	EntityFX(n->obj, 1);

	temp = GetINIFloat("DATA\\NPCs.ini", "SCP-966", "scale") / 40.0f;
	ScaleEntity(n->obj, temp, temp, temp);

	// EntityColor n\obj,Rnd(0,50),0,Rnd(50,100)

	SetAnimTime(n->obj, 15.0f);

	EntityType(n->Collider, HIT_PLAYER);

	n->Speed = GetINIFloat("DATA\\NPCs.ini", "SCP-966", "speed") / 100.0f;
}

static void createScp1048a(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	n->NVName = "SCP-1048-A";
	n->obj = LoadAnimMesh_Strict("GFX\\npcs\\scp-1048a.b3d");
	ScaleEntity(n->obj, 0.05f, 0.05f, 0.05f);
	SetAnimTime(n->obj, 2.0f);

	n->Sound = LoadSound_Strict("SFX\\SCP\\1048A\\Shriek.ogg");
	n->Sound2 = LoadSound_Strict("SFX\\SCP\\1048A\\Growth.ogg");
}

static void createScp1499(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	bbRef<Npc> &n2 = s.n2;
	float &temp = s.temp;
	n->NVName = "Unidentified";
	n->Collider = CreatePivot();
	EntityRadius(n->Collider, 0.2f);
	EntityType(n->Collider, HIT_PLAYER);
	for (n2 = bbFirst<Npc>(); n2 != nullptr; n2 = bbAfter(n2)) {
		if (n->NPCtype == n2->NPCtype && n != n2) {
			n->obj = CopyEntity(n2->obj);
			break;
		}
	}

	if (n->obj == 0) {
		n->obj = LoadAnimMesh_Strict("GFX\\npcs\\1499-1.b3d");
	}

	n->Speed = GetINIFloat("DATA\\NPCs.ini", "SCP-1499-1", "speed") / 100.0f * Rnd(0.9f, 1.1f);
	temp = GetINIFloat("DATA\\NPCs.ini", "SCP-1499-1", "scale") / 4.0f * Rnd(0.8f, 1.0f);

	ScaleEntity(n->obj, temp, temp, temp);

	EntityFX(n->obj, 1);

	EntityAutoFade(n->obj, HideDistance * 2.5f, HideDistance * 2.95f);
}

static void createScp008(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	float &temp = s.temp;
	n->NVName = "Human";
	n->Collider = CreatePivot();
	EntityRadius(n->Collider, 0.2f);
	EntityType(n->Collider, HIT_PLAYER);

	n->obj = LoadAnimMesh_Strict("GFX\\npcs\\zombiesurgeon.b3d");

	temp = 0.5f / MeshWidth(n->obj);
	ScaleEntity(n->obj, temp, temp, temp);

	n->Speed = 2.0f / 100.0f;

	MeshCullBox(n->obj, -MeshWidth(n->obj), -MeshHeight(n->obj), -MeshDepth(n->obj), MeshWidth(n->obj) * 2.0f, MeshHeight(n->obj) * 2.0f, MeshDepth(n->obj) * 2.0f);

	SetNPCFrame(n, 11.0f);

	n->Sound = LoadSound_Strict("SFX\\SCP\\049\\0492Breath.ogg");

	n->HP = 120;
}

static void createClerk(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s) {
	float &temp = s.temp;
	n->NVName = "Human";
	n->Collider = CreatePivot();
	EntityRadius(n->Collider, 0.32f);
	EntityType(n->Collider, HIT_PLAYER);

	n->obj = CopyEntity(ClerkOBJ);

	temp = 0.5f / MeshWidth(n->obj);
	ScaleEntity(n->obj, temp, temp, temp);

	n->Speed = 2.0f / 100.0f;

	MeshCullBox(n->obj, -MeshWidth(ClerkOBJ), -MeshHeight(ClerkOBJ), -MeshDepth(ClerkOBJ), MeshWidth(ClerkOBJ) * 2.0f, MeshHeight(ClerkOBJ) * 2.0f, MeshDepth(ClerkOBJ) * 2.0f);

	n->CollRadius = 0.32f;
}

// The hooks of the chains on the NPCtype number, which fill base by that number before the types are added.
static void registerCreate(BaseNpcTypes &base) {
	base[NPCtype173].create = createScp173;
	base[NPCtypeOldMan].create = createScp106;
	base[NPCtypeGuard].create = createGuard;
	base[NPCtypeMTF].create = createMtf;
	base[NPCtypeD].create = createClassD;
	base[NPCtype372].create = createScp372;
	base[NPCtype5131].create = createScp5131;
	base[NPCtype096].create = createScp096;
	base[NPCtype049].create = createScp049;
	base[NPCtypeZombie].create = createScp0492;
	base[NPCtypeApache].create = createApache;
	base[NPCtypeTentacle].create = createTentacle;
	base[NPCtype860].create = createScp860;
	base[NPCtype939].create = createScp939;
	base[NPCtype066].create = createScp066;
	base[NPCtype966].create = createScp966;
	base[NPCtype1048a].create = createScp1048a;
	base[NPCtype1499].create = createScp1499;
	base[NPCtype008].create = createScp008;
	base[NPCtypeClerk].create = createClerk;
}

static void speedByDifficulty(core::Ref<Npc> &n) {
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
}

static void registerSpeed(BaseNpcTypes &base) {
	base[NPCtype173].speedChange = speedByDifficulty;
	base[NPCtypeOldMan].speedChange = speedByDifficulty;
	base[NPCtype096].speedChange = speedByDifficulty;
	base[NPCtype049].speedChange = speedByDifficulty;
	base[NPCtype939].speedChange = speedByDifficulty;
	base[NPCtypeMTF].speedChange = speedByDifficulty;
}

static void mtfNameScp173(std::string &realType) {
	realType = "173";
}

static void mtfNameScp106(std::string &realType) {
	realType = "106";
}

static void mtfNameGuard(std::string &realType) {
	realType = "guard";
}

static void mtfNameClassD(std::string &realType) {
	realType = "d";
}

static void mtfNameScp372(std::string &realType) {
	realType = "372";
}

static void mtfNameApache(std::string &realType) {
	realType = "apache";
}

static void mtfNameScp096(std::string &realType) {
	realType = "096";
}

static void mtfNameScp049(std::string &realType) {
	realType = "049";
}

static void mtfNameScp0492(std::string &realType) {
	realType = "zombie";
}

static void mtfNameScp5131(std::string &realType) {
	realType = "513-1";
}

static void mtfNameTentacle(std::string &realType) {
	realType = "tentacle";
}

static void mtfNameScp860(std::string &realType) {
	realType = "860";
}

static void mtfNameScp939(std::string &realType) {
	realType = "939";
}

static void mtfNameScp066(std::string &realType) {
	realType = "066";
}

static void mtfNamePdPlane(std::string &realType) {
	realType = "PDPlane";
}

static void mtfNameScp966(std::string &realType) {
	realType = "966";
}

static void mtfNameScp1048a(std::string &realType) {
	realType = "1048-A";
}

static void mtfNameScp1499(std::string &realType) {
	realType = "1499-1";
}

static void registerMtfNames(BaseNpcTypes &base) {
	base[NPCtype173].mtfName = mtfNameOf(mtfNameScp173);
	base[NPCtypeOldMan].mtfName = mtfNameOf(mtfNameScp106);
	base[NPCtypeGuard].mtfName = mtfNameOf(mtfNameGuard);
	base[NPCtypeD].mtfName = mtfNameOf(mtfNameClassD);
	base[NPCtype372].mtfName = mtfNameOf(mtfNameScp372);
	base[NPCtypeApache].mtfName = mtfNameOf(mtfNameApache);
	base[NPCtype096].mtfName = mtfNameOf(mtfNameScp096);
	base[NPCtype049].mtfName = mtfNameOf(mtfNameScp049);
	base[NPCtypeZombie].mtfName = mtfNameOf(mtfNameScp0492);
	base[NPCtype5131].mtfName = mtfNameOf(mtfNameScp5131);
	base[NPCtypeTentacle].mtfName = mtfNameOf(mtfNameTentacle);
	base[NPCtype860].mtfName = mtfNameOf(mtfNameScp860);
	base[NPCtype939].mtfName = mtfNameOf(mtfNameScp939);
	base[NPCtype066].mtfName = mtfNameOf(mtfNameScp066);
	base[NPCtypePdPlane].mtfName = mtfNameOf(mtfNamePdPlane);
	base[NPCtype966].mtfName = mtfNameOf(mtfNameScp966);
	base[NPCtype1048a].mtfName = mtfNameOf(mtfNameScp1048a);
	base[NPCtype1499].mtfName = mtfNameOf(mtfNameScp1499);
}

static void spawnScp008(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	n = CreateNPC(NPCtype008, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
	n->State = 1.0f;
	consoleMSG = "SCP-008 infected human spawned.";
}

static void spawnScp049(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	n = CreateNPC(NPCtype049, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
	n->State = 1.0f;
	consoleMSG = "SCP-049 spawned.";
}

static void spawnScp0492(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	n = CreateNPC(NPCtypeZombie, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
	n->State = 1.0f;
	consoleMSG = "SCP-049-2 spawned.";
}

static void spawnScp066(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	n = CreateNPC(NPCtype066, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
	consoleMSG = "SCP-066 spawned.";
}

static void spawnScp096(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	n = CreateNPC(NPCtype096, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
	n->State = 5.0f;
	if (Curr096 == nullptr) Curr096 = n;
	consoleMSG = "SCP-096 spawned.";
}

static void spawnScp106(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	n = CreateNPC(NPCtypeOldMan, EntityX(Collider), EntityY(Collider) - 0.5f, EntityZ(Collider));
	n->State = -1.0f;
	consoleMSG = "SCP-106 spawned.";
}

static void spawnScp173(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	n = CreateNPC(NPCtype173, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
	Curr173 = n;
	if (bbEq(Curr173->Idle, 3.0f)) Curr173->Idle = 0.0f;
	consoleMSG = "SCP-173 spawned.";
}

static void spawnScp372(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	n = CreateNPC(NPCtype372, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
	consoleMSG = "SCP-372 spawned.";
}

static void spawnScp5131(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	n = CreateNPC(NPCtype5131, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
	consoleMSG = "SCP-513-1 spawned.";
}

static void spawnScp860(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	CreateConsoleMsg("SCP-860-2 cannot be spawned with the console. Sorry!", 255, 0, 0);
}

static void spawnScp939(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	CreateConsoleMsg("SCP-939 instances cannot be spawned with the console. Sorry!", 255, 0, 0);
}

static void spawnScp966(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	n = CreateNPC(NPCtype966, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
	consoleMSG = "SCP-966 instance spawned.";
}

static void spawnScp1048a(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	CreateConsoleMsg("SCP-1048-A cannot be spawned with the console. Sorry!", 255, 0, 0);
}

static void spawnScp1499(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	n = CreateNPC(NPCtype1499, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
	consoleMSG = "SCP-1499-1 instance spawned.";
}

static void spawnClassD(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	n = CreateNPC(NPCtypeD, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
	consoleMSG = "D-Class spawned.";
}

static void spawnGuard(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	n = CreateNPC(NPCtypeGuard, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
	consoleMSG = "Guard spawned.";
}

static void spawnMtf(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	n = CreateNPC(NPCtypeMTF, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
	consoleMSG = "MTF unit spawned.";
}

static void spawnApache(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	n = CreateNPC(NPCtypeApache, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
	consoleMSG = "Apache spawned.";
}

static void spawnTentacle(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	n = CreateNPC(NPCtypeTentacle, EntityX(Collider), EntityY(Collider), EntityZ(Collider));
	consoleMSG = "SCP-035 tentacle spawned.";
}

static void spawnClerk(core::Ref<Npc> &n, Game &g, std::string &consoleMSG) {
	n = CreateNPC(NPCtypeClerk, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
	consoleMSG = "Clerk spawned.";
}

// The hooks of the chain on the console name, on the types added already.
static void registerConsoleSpawn(core::Registry<NpcType> &reg) {
	setConsoleSpawned(reg, "008", "scp008", spawnScp008);
	addConsoleName(reg, "008zombie", "scp008");
	setConsoleSpawned(reg, "049", "scp049", spawnScp049);
	addConsoleName(reg, "scp049", "scp049");
	addConsoleName(reg, "scp-049", "scp049");
	setConsoleSpawned(reg, "049-2", "scp0492", spawnScp0492);
	addConsoleName(reg, "0492", "scp0492");
	addConsoleName(reg, "scp-049-2", "scp0492");
	addConsoleName(reg, "scp049-2", "scp0492");
	addConsoleName(reg, "049zombie", "scp0492");
	setConsoleSpawned(reg, "066", "scp066", spawnScp066);
	addConsoleName(reg, "scp066", "scp066");
	addConsoleName(reg, "scp-066", "scp066");
	setConsoleSpawned(reg, "096", "scp096", spawnScp096);
	addConsoleName(reg, "scp096", "scp096");
	addConsoleName(reg, "scp-096", "scp096");
	setConsoleSpawned(reg, "106", "scp106", spawnScp106);
	addConsoleName(reg, "scp106", "scp106");
	addConsoleName(reg, "scp-106", "scp106");
	addConsoleName(reg, "larry", "scp106");
	setConsoleSpawned(reg, "173", "scp173", spawnScp173);
	addConsoleName(reg, "scp173", "scp173");
	addConsoleName(reg, "scp-173", "scp173");
	addConsoleName(reg, "statue", "scp173");
	setConsoleSpawned(reg, "372", "scp372", spawnScp372);
	addConsoleName(reg, "scp372", "scp372");
	addConsoleName(reg, "scp-372", "scp372");
	setConsoleSpawned(reg, "513-1", "scp5131", spawnScp5131);
	addConsoleName(reg, "5131", "scp5131");
	addConsoleName(reg, "scp513-1", "scp5131");
	addConsoleName(reg, "scp-513-1", "scp5131");
	setConsoleSpawned(reg, "860-2", "scp860", spawnScp860);
	addConsoleName(reg, "8602", "scp860");
	addConsoleName(reg, "scp860-2", "scp860");
	addConsoleName(reg, "scp-860-2", "scp860");
	setConsoleSpawned(reg, "939", "scp939", spawnScp939);
	addConsoleName(reg, "scp939", "scp939");
	addConsoleName(reg, "scp-939", "scp939");
	setConsoleSpawned(reg, "966", "scp966", spawnScp966);
	addConsoleName(reg, "scp966", "scp966");
	addConsoleName(reg, "scp-966", "scp966");
	setConsoleSpawned(reg, "1048-a", "scp1048a", spawnScp1048a);
	addConsoleName(reg, "scp1048-a", "scp1048a");
	addConsoleName(reg, "scp-1048-a", "scp1048a");
	addConsoleName(reg, "scp1048a", "scp1048a");
	addConsoleName(reg, "scp-1048a", "scp1048a");
	setConsoleSpawned(reg, "1499-1", "scp1499", spawnScp1499);
	addConsoleName(reg, "14991", "scp1499");
	addConsoleName(reg, "scp-1499-1", "scp1499");
	addConsoleName(reg, "scp1499-1", "scp1499");
	setConsoleSpawned(reg, "class-d", "classd", spawnClassD);
	addConsoleName(reg, "classd", "classd");
	addConsoleName(reg, "d", "classd");
	setConsoleSpawned(reg, "guard", "guard", spawnGuard);
	setConsoleSpawned(reg, "mtf", "mtf", spawnMtf);
	setConsoleSpawned(reg, "apache", "apache", spawnApache);
	addConsoleName(reg, "helicopter", "apache");
	setConsoleSpawned(reg, "tentacle", "tentacle", spawnTentacle);
	setConsoleSpawned(reg, "clerk", "clerk", spawnClerk);
}

// The base types in the order of their NPCtype numbers, each with the hooks base holds for it.
static void addTypes(core::Registry<NpcType> &reg, BaseNpcTypes &base) {
	const auto add = [&](const std::string &key, NpcKind kind) {
		NpcType &type = base[int(kind)];
		type.legacyId = int(kind);
		content::add(reg, key, std::move(type));
	};
	add("scp173", NpcKind::Scp173);
	add("scp106", NpcKind::Scp106);
	add("guard", NpcKind::Guard);
	add("classd", NpcKind::ClassD);
	add("scp372", NpcKind::Scp372);
	add("apache", NpcKind::Apache);
	add("mtf", NpcKind::Mtf);
	add("scp096", NpcKind::Scp096);
	add("scp049", NpcKind::Scp049);
	add("scp0492", NpcKind::Scp0492);
	add("scp5131", NpcKind::Scp5131);
	add("tentacle", NpcKind::Tentacle);
	add("scp860", NpcKind::Scp860);
	add("scp939", NpcKind::Scp939);
	add("scp066", NpcKind::Scp066);
	add("pdplane", NpcKind::PdPlane);
	add("scp966", NpcKind::Scp966);
	add("scp1048a", NpcKind::Scp1048a);
	add("scp1499", NpcKind::Scp1499);
	add("scp008", NpcKind::Scp008);
	add("clerk", NpcKind::Clerk);
}

void content::registerNpcs(Registries &reg) {
	BaseNpcTypes base{};
	registerCreate(base);
	registerSpeed(base);
	registerMtfNames(base);
	registerNpcsUpdate(base);
	addTypes(reg.npcTypes, base);
	registerConsoleSpawn(reg.npcTypes);
	registerModNpcTypes(reg.npcTypes, game().mods); // the types of the mods' Data/NPCs.ini, behind the base types
}
