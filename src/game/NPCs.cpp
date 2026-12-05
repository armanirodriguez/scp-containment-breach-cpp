// Machine-translated from NPCs.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

// [Block]
bbRef<NPCs> Curr173, Curr106, Curr096, Curr5131;

bbRef<NPCs> CreateNPC(int NPCtype, float x, float y, float z) {
	bbRef<Rooms> r;
	int tex = 0, BLEND_ADD = 0;
	bbRef<NPCs> n = bbNew<NPCs>(), n2;
	float temp = 0.0f;
	int i = 0, diff1 = 0, bump1 = 0, spec1 = 0;
	int sf = 0, b = 0, t1 = 0;

	n->NPCtype = NPCtype;
	n->GravityMult = 1.0f;
	n->MaxGravity = 0.2f;
	n->CollRadius = 0.2f;
	n->FallingPickDistance = 10.0f;
	switch (NPCtype) {
		case NPCtype173: {
			// [Block]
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
			// [End Block]
			break;
		}
		case NPCtypeOldMan: {
			// [Block]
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
			// [End Block]
			break;
		}
		case NPCtypeGuard: {
			// [Block]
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
			// [End Block]
			break;
		}
		case NPCtypeMTF: {
			// [Block]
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
				for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
					if (std::string sel = Lower(r->RoomTemplate->Name); sel == "room106") {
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
			// [End Block]
			break;
		}
		case NPCtypeD: {
			// [Block]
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
			// [End Block]
			break;
		}
		case NPCtype372: {
			// [Block]
			n->Collider = CreatePivot();
			EntityRadius(n->Collider, 0.2f);
			n->obj = LoadAnimMesh_Strict("GFX\\npcs\\372.b3d");

			temp = 0.35f / MeshWidth(n->obj);
			ScaleEntity(n->obj, temp, temp, temp);
			// [End Block]
			break;
		}
		case NPCtype5131: {
			// [Block]
			n->NVName = "SCP-513-1";
			n->Collider = CreatePivot();
			EntityRadius(n->Collider, 0.2f);
			n->obj = LoadAnimMesh_Strict("GFX\\npcs\\bll.b3d");

			n->obj2 = CopyEntity(n->obj);
			EntityAlpha(n->obj2, 0.6f);

			temp = 1.8f / MeshWidth(n->obj);
			ScaleEntity(n->obj, temp, temp, temp);
			ScaleEntity(n->obj2, temp, temp, temp);
			// [End Block]
			break;
		}
		case NPCtype096: {
			// [Block]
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
			// [End Block]
			break;
		}
		case NPCtype049: {
			// [Block]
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
			// [End Block]
			break;
		}
		case NPCtypeZombie: {
			// [Block]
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
			// [End Block]
			break;
		}
		case NPCtypeApache: {
			// [Block]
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
			// [End Block]
			break;
		}
		case NPCtypeTentacle: {
			// [Block]
			n->NVName = "Unidentified";

			n->Collider = CreatePivot();

			for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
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
			// [End Block]
			break;
		}
		case NPCtype860: {
			// [Block]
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
			EntityBlend(n->obj2, BLEND_ADD);
			SpriteViewMode(n->obj2, 2);

			n->Speed = GetINIFloat("DATA\\NPCs.ini", "forestmonster", "speed") / 100.0f;

			temp = GetINIFloat("DATA\\NPCs.ini", "forestmonster", "scale") / 20.0f;
			ScaleEntity(n->obj, temp, temp, temp);

			MeshCullBox(n->obj, -MeshWidth(n->obj) * 2.0f, -MeshHeight(n->obj) * 2.0f, -MeshDepth(n->obj) * 2.0f, MeshWidth(n->obj) * 2.0f, MeshHeight(n->obj) * 4.0f, MeshDepth(n->obj) * 4.0f);

			n->CollRadius = 0.25f;
			// [End Block]
			break;
		}
		case NPCtype939: {
			// [Block]
			// i = 53
			// For n2.NPCs = Each NPCs
			//	If (n\NPCtype = n2\NPCtype) And (n<>n2) Then i=i+36
			// Next
			// n\NVName = "SCP-939-"+i
			int amount939 = 0;
			for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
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
			for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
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
			// [End Block]
			break;
		}
		case NPCtype066: {
			// [Block]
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
			// [End Block]
			break;
		}
		case NPCtype966: {
			// [Block]
			i = 1;
			for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
				if (n->NPCtype == n2->NPCtype && n != n2) i++;
			}
			n->NVName = "SCP-966-" + bbStr(i);

			n->Collider = CreatePivot();
			EntityRadius(n->Collider, 0.2f);

			for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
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
			// [End Block]
			break;
		}
		case NPCtype1048a: {
			// [Block]
			n->NVName = "SCP-1048-A";
			n->obj = LoadAnimMesh_Strict("GFX\\npcs\\scp-1048a.b3d");
			ScaleEntity(n->obj, 0.05f, 0.05f, 0.05f);
			SetAnimTime(n->obj, 2.0f);

			n->Sound = LoadSound_Strict("SFX\\SCP\\1048A\\Shriek.ogg");
			n->Sound2 = LoadSound_Strict("SFX\\SCP\\1048A\\Growth.ogg");
			// [End Block]
			break;
		}
		case NPCtype1499: {
			// [Block]
			n->NVName = "Unidentified";
			n->Collider = CreatePivot();
			EntityRadius(n->Collider, 0.2f);
			EntityType(n->Collider, HIT_PLAYER);
			for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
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
			// [End Block]
			break;
		}
		case NPCtype008: {
			// [Block]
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
			// [End Block]
			break;
		}
		case NPCtypeClerk: {
			// [Block]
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
			// [End Block]
			break;
		}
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

void RemoveNPC(bbRef<NPCs> n) {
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
	int temp = 0, pvt = 0, pick = 0, j = 0, instaKillPlayer = 0, x2 = 0, z2 = 0;
	float SoundVol = 0.0f, closestdist = 0.0f, currdist = 0.0f, MaxX = 0.0f, MinX = 0.0f, MaxZ = 0.0f, MinZ = 0.0f;
	bbRef<WayPoints> w, wayPointCloseToPlayer, wp;
	bbRef<Events> e;
	bbRef<Rooms> closestRoom;
	bbRef<Particles> p;
	CatchErrors("Uncaught (UpdateNPCs)");
	bbRef<NPCs> n, n2;
	bbRef<Doors> d;
	bbRef<Decals> de;
	bbRef<Rooms> r;
	bbRef<ElevatorObj> eo, eo2;
	int i = 0;
	float dist = 0.0f, dist2 = 0.0f, angle = 0.0f, x = 0.0f, y = 0.0f, z = 0.0f, prevFrame = 0.0f;
	int PlayerSeeAble = 0;
	std::string RN;

	int target = 0;

	for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
		// A variable to determine if the NPC is in the facility or not
		n->InFacility = CheckForNPCInFacility(n);

		switch (n->NPCtype) {
			case NPCtype173: {
				// [Block]

				if (bbNe(Curr173->Idle, 3.0f)) {
					dist = EntityDistance(n->Collider, Collider);

					n->State3 = 1.0f;

					if (n->Idle < 2.0f) {
						if (n->IdleTimer > 0.1f) {
							n->Idle = 1.0f;
							n->IdleTimer = Max(n->IdleTimer - FPSfactor, 0.1f);
						} else if (bbEq(n->IdleTimer, 0.1f)) {
							n->Idle = 0.0f;
							n->IdleTimer = 0.0f;
						}

						PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.32f, EntityZ(n->Collider));
						RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider) - 180.0f, 0.0f);

						if (bbEq(n->Idle, 0.0f)) {
							temp = 0;
							int move = 1;
							if (dist < 15.0f) {
								if (dist < 10.0f) {
									if (EntityVisible(n->Collider, Collider)) {
										temp = 1;
										n->EnemyX = EntityX(Collider, 1);
										n->EnemyY = EntityY(Collider, 1);
										n->EnemyZ = EntityZ(Collider, 1);
									}
								}

								SoundVol = Max(Min(Distance(EntityX(n->Collider), EntityZ(n->Collider), n->PrevX, n->PrevZ) * 2.5f, 1.0f), 0.0f);
								n->SoundChn = LoopSound2(StoneDragSFX, n->SoundChn, Camera, n->Collider, 10.0f, n->State);

								n->PrevX = EntityX(n->Collider);
								n->PrevZ = EntityZ(n->Collider);

								if ((BlinkTimer < -16.0f || BlinkTimer > -6.0f) && IsNVGBlinking == 0) {
									if (EntityInView(n->obj, Camera)) move = 0;
								}
							}

							if (NoTarget) move = 1;

							// player is looking at it -> doesn't move
							if (move == 0) {
								BlurVolume = Max(Max(Min((4.0f - dist) / 6.0f, 0.9f), 0.1f), BlurVolume);
								CurrCameraZoom = Max(CurrCameraZoom, (Sin(float(MilliSecs2()) / 20.0f) + 1.0f) * 15.0f * Max((3.5f - dist) / 3.5f, 0.0f));

								if ((dist < 3.5f) & (MilliSecs2() - n->LastSeen > 60000) & temp) {
									PlaySound_Strict(HorrorSFX(Rand(3, 4)));

									n->LastSeen = MilliSecs2();
								}

								if ((dist < 1.5f) & (Rand(700) == 1)) PlaySound2(Scp173SFX(Rand(0, 2)), Camera, n->obj);

								if (int(dist < 1.5f && n->LastDist > 2.0f) & temp) {
									CurrCameraZoom = 40.0f;
									HeartBeatRate = Max(HeartBeatRate, 140.0f);
									HeartBeatVolume = 0.5f;

									switch (Rand(5)) {
										case 1: {
											PlaySound_Strict(HorrorSFX(1));
											break;
										}
										case 2: {
											PlaySound_Strict(HorrorSFX(2));
											break;
										}
										case 3: {
											PlaySound_Strict(HorrorSFX(9));
											break;
										}
										case 4: {
											PlaySound_Strict(HorrorSFX(10));
											break;
										}
										case 5: {
											PlaySound_Strict(HorrorSFX(14));
											break;
										}
									}
								}

								n->LastDist = dist;

								n->State = Max(0.0f, n->State - FPSfactor / 20.0f);
							} else {
								// more than 6 room lengths away from the player -> teleport to a room closer to the player
								if (dist > 50.0f) {
									if (Rand(70) == 1) {
										if (PlayerRoom->RoomTemplate->Name != "exit1" && PlayerRoom->RoomTemplate->Name != "gatea" && PlayerRoom->RoomTemplate->Name != "pocketdimension") {
											for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
												if ((w->door == nullptr) & (Rand(5) == 1)) {
													x = bbAbs(EntityX(Collider) - EntityX(w->obj, 1));
													if (x < 25.0f && x > 15.0f) {
														z = bbAbs(EntityZ(Collider) - EntityZ(w->obj, 1));
														if (z < 25.0f && z > 15.0f) {
															DebugLog("MOVING 173 TO " + w->room->RoomTemplate->Name);
															PositionEntity(n->Collider, EntityX(w->obj, 1), EntityY(w->obj, 1) + 0.25f, EntityZ(w->obj, 1));
															ResetEntity(n->Collider);
															break;
														}
													}

												}
											}
										}
									}
								} else if (dist > HideDistance * 0.8f) { // 3-6 rooms away from the player -> move randomly from waypoint to another
									if (Rand(70) == 1) TeleportCloser(n);
								} else { // less than 3 rooms away -> actively move towards the player
									n->State = CurveValue(SoundVol, n->State, 3.0f);

									// try to open doors
									if (Rand(20) == 1) {
										for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
											if (!d->locked && d->open == 0 && d->Code == "" && d->KeyCard == 0) {
												for (i = 0; i <= 1; i++) {
													if (d->buttons[i] != 0) {
														if (bbAbs(EntityX(n->Collider) - EntityX(d->buttons[i])) < 0.5f) {
															if (bbAbs(EntityZ(n->Collider) - EntityZ(d->buttons[i])) < 0.5f) {
																if (d->openstate >= 180.0f || d->openstate <= 0.0f) {
																	pvt = CreatePivot();
																	PositionEntity(pvt, EntityX(n->Collider), EntityY(n->Collider) + 0.5f, EntityZ(n->Collider));
																	PointEntity(pvt, d->buttons[i]);
																	MoveEntity(pvt, 0.0f, 0.0f, n->Speed * 0.6f);

																	if (EntityPick(pvt, 0.5f) == d->buttons[i]) {
																		PlaySound_Strict(LoadTempSound("SFX\\Door\\DoorOpen173.ogg"));
																		UseDoor(d, 0);
																	}

																	FreeEntity(pvt);
																}
															}
														}
													}
												}
											}
										}
									}

									if (NoTarget) {
										temp = 0;
										n->EnemyX = 0.0f;
										n->EnemyY = 0.0f;
										n->EnemyZ = 0.0f;
									}

									// player is not looking and is visible from 173's position -> attack
									if (temp) {
										if (dist < 0.65f) {
											if (KillTimer >= 0.0f && !GodMode) {
												if (PlayerRoom->RoomTemplate->Name == "lockroom" || PlayerRoom->RoomTemplate->Name == "room2closets" || PlayerRoom->RoomTemplate->Name == "coffin") {
													DeathMSG = "Subject D-9341. Cause of death: Fatal cervical fracture. The surveillance tapes confirm that the subject was killed by SCP-173.";
												} else if (PlayerRoom->RoomTemplate->Name == "173") {
													DeathMSG = "Subject D-9341. Cause of death: Fatal cervical fracture. According to Security Chief Franklin who was present at SCP-173's containment ";
													DeathMSG += "chamber during the breach, the subject was killed by SCP-173 as soon as the disruptions in the electrical network started.";
												} else if (PlayerRoom->RoomTemplate->Name == "room2doors") {
													DeathMSG = Chr(34) + "If I'm not mistaken, one of the main purposes of these rooms was to stop SCP-173 from moving further in the event of a containment breach. ";
													DeathMSG = DeathMSG + "So, who's brilliant idea was it to put A GODDAMN MAN-SIZED VENTILATION DUCT in there?" + Chr(34);
												} else {
													DeathMSG = "Subject D-9341. Cause of death: Fatal cervical fracture. Assumed to be attacked by SCP-173.";
												}

												if (!GodMode) n->Idle = 1.0f;
												PlaySound_Strict(NeckSnapSFX(Rand(0, 2)));
												if (Rand(2) == 1) {
													TurnEntity(Camera, 0.0f, float(Rand(80, 100)), 0.0f);
												} else {
													TurnEntity(Camera, 0.0f, float(Rand(-100, -80)), 0.0f);
												}
												Kill();

											}
										} else {
											PointEntity(n->Collider, Collider);
											RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider), EntityRoll(n->Collider));
											// MoveEntity(n\Collider, 0, 0, n\Speed * FPSfactor)
											TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider) + 90.0f) * n->Speed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider) + 90.0f) * n->Speed * FPSfactor);
										}

									} else { // player is not visible -> move to the location where he was last seen
										if (bbNe(n->EnemyX, 0.0f)) {
											if (Distance(EntityX(n->Collider), EntityZ(n->Collider), n->EnemyX, n->EnemyZ) > 0.5f) {
												AlignToVector(n->Collider, n->EnemyX - EntityX(n->Collider), 0.0f, n->EnemyZ - EntityZ(n->Collider), 3);
												MoveEntity(n->Collider, 0.0f, 0.0f, n->Speed * FPSfactor);
												if (Rand(500) == 1) {
													n->EnemyX = 0.0f;
													n->EnemyY = 0.0f;
													n->EnemyZ = 0.0f;
												}
											} else {
												n->EnemyX = 0.0f;
												n->EnemyY = 0.0f;
												n->EnemyZ = 0.0f;
											}
										} else {
											if (Rand(400) == 1) RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 10.0f);
											TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider) + 90.0f) * n->Speed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider) + 90.0f) * n->Speed * FPSfactor);

										}
									}

								} // less than 2 rooms away from the player

							}

						} // idle = false

						PositionEntity(n->Collider, EntityX(n->Collider), Min(EntityY(n->Collider), 0.35f), EntityZ(n->Collider));

					} else { // idle = 2

						if (n->Target != nullptr) {
							int tmp = 0;
							if (dist > HideDistance * 0.7f) {
								if (EntityVisible(n->obj, Collider) == 0) {
									tmp = 1;
								}
							}
							if (!tmp) {
								PointEntity(n->obj, n->Target->Collider);
								RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 10.0f), 0.0f, 1);
								dist = EntityDistance(n->Collider, n->Target->Collider);
								// MoveEntity n\Collider, 0, 0, 0.008*FPSfactor*Max(Min((dist*2-1.0)*0.5,1.0),-0.5)
								MoveEntity(n->Collider, 0.0f, 0.0f, 0.016f * FPSfactor * Max(Min((dist * 2.0f - 1.0f) * 0.5f, 1.0f), -0.5f));
								n->GravityMult = 1.0f;
							} else {
								PositionEntity(n->Collider, EntityX(n->Target->Collider), EntityY(n->Target->Collider) + 0.3f, EntityZ(n->Target->Collider));
								ResetEntity(n->Collider);
								n->DropSpeed = 0.0f;
								n->GravityMult = 0.0f;
								// PointEntity n\Collider, n\Target\Collider
								// RotateEntity n\Collider, 0, CurveAngle(EntityYaw(n\obj),EntityYaw(n\Collider),10.0), 0, True
								// dist = EntityDistance(n\Collider, n\Target\Collider)
								// MoveEntity n\Collider, 0, 0, dist-0.6
							}

							// For r.Rooms = Each Rooms
							//	If r\RoomTemplate\Name = "start" Then
							//		If Distance(EntityX(n\Collider),EntityZ(n\Collider),EntityX(r\obj,True)+1024*RoomScale,EntityZ(r\obj,True)+384*RoomScale)<1.6 Then
							//			n\Idle = 3
							//			n\Target = Null
							//		EndIf
							//		Exit
							//	EndIf
							// Next
						}

						PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) + 0.05f + Sin(float(MilliSecs2()) * 0.08f) * 0.02f, EntityZ(n->Collider));
						RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider) - 180.0f, 0.0f);

						ShowEntity(n->obj2);

						PositionEntity(n->obj2, EntityX(n->Collider), EntityY(n->Collider) - 0.05f + Sin(float(MilliSecs2()) * 0.08f) * 0.02f, EntityZ(n->Collider));
						RotateEntity(n->obj2, 0.0f, EntityYaw(n->Collider) - 180.0f, 0.0f);
					}
				}

				// [End block]
				break;
			}
			case NPCtypeOldMan: { // ------------------------------------------------------------------------------------------------------------------
				// [Block]
				if (Contained106) {
					n->Idle = 1.0f;
					HideEntity(n->obj);
					HideEntity(n->obj2);
					PositionEntity(n->obj, 0.0f, 500.0f, 0.0f, 1);
				} else {
					dist = EntityDistance(n->Collider, Collider);

					int spawn106 = 1;
					// checking if 106 is allowed to spawn
					if (PlayerRoom->RoomTemplate->Name == "dimension1499") spawn106 = 0;
					for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
						if (e->EventName == "room860") {
							if (bbEq(e->EventState, 1.0f)) {
								spawn106 = 0;
							}
							break;
						}
					}
					if ((PlayerRoom->RoomTemplate->Name == "room049") & (EntityY(Collider) <= -2848.0f * RoomScale)) {
						spawn106 = 0;
					}
					// GateA event has been triggered - don't make 106 disapper!
					// The reason why this is a seperate For loop is because we need to make sure that room860 would not be able to overwrite the "spawn106%" variable
					for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
						if (e->EventName == "gatea") {
							if (bbNe(e->EventState, 0.0f)) {
								spawn106 = 1;
								if (PlayerRoom->RoomTemplate->Name == "dimension1499") {
									n->Idle = 1.0f;
								} else {
									n->Idle = 0.0f;
								}
							}
							break;
						}
					}
					if (!spawn106 && n->State <= 0.0f) {
						n->State = float(Rand(22000, 27000));
						PositionEntity(n->Collider, 0.0f, 500.0f, 0.0f);
					}

					if (int(bbEq(n->Idle, 0.0f)) & spawn106) {
						if (n->State <= 0.0f) { // attacking
							if (EntityY(n->Collider) < EntityY(Collider) - 20.0f - 0.55f) {
								if (!PlayerRoom->RoomTemplate->DisableDecals) {
									de = CreateDecal(0, EntityX(Collider), 0.01f, EntityZ(Collider), 90.0f, float(Rand(360)), 0.0f);
									de->Size = 0.05f;
									de->SizeChange = 0.001f;
									EntityAlpha(de->obj, 0.8f);
									UpdateDecals();
								}

								n->PrevY = EntityY(Collider);

								SetAnimTime(n->obj, 110.0f);

								if (PlayerRoom->RoomTemplate->Name != "coffin") {
									PositionEntity(n->Collider, EntityX(Collider), EntityY(Collider) - 15.0f, EntityZ(Collider));
								}

								PlaySound_Strict(DecaySFX(0));
							}

							if (Rand(500) == 1) PlaySound2(OldManSFX(Rand(0, 2)), Camera, n->Collider);
							n->SoundChn = LoopSound2(OldManSFX(4), n->SoundChn, Camera, n->Collider, 8.0f, 0.8f);

							if (n->State > -10.0f) {
								ShouldPlay = 66;
								if (n->Frame < 259.0f) {
									PositionEntity(n->Collider, EntityX(n->Collider), n->PrevY - 0.15f, EntityZ(n->Collider));
									PointEntity(n->obj, Collider);
									RotateEntity(n->Collider, 0.0f, CurveValue(EntityYaw(n->obj), EntityYaw(n->Collider), 100.0f), 0.0f, 1);

									AnimateNPC(n, 110.0f, 259.0f, 0.15f, 0);
								} else {
									n->State = -10.0f;
								}
							} else {
								if (PlayerRoom->RoomTemplate->Name != "gatea") ShouldPlay = 10;

								int Visible = 0;
								if (dist < 8.0f) {
									Visible = EntityVisible(n->Collider, Collider);
								}

								if (NoTarget) Visible = 0;

								if (Visible) {
									if (PlayerRoom->RoomTemplate->Name != "gatea") n->PathTimer = 0.0f;
									if (EntityInView(n->Collider, Camera)) {
										GiveAchievement(Achv106);

										// Achievements(Achv106) = True

										BlurVolume = Max(Max(Min((4.0f - dist) / 6.0f, 0.9f), 0.1f), BlurVolume);
										CurrCameraZoom = Max(CurrCameraZoom, (Sin(float(MilliSecs2()) / 20.0f) + 1.0f) * 20.0f * Max((4.0f - dist) / 4.0f, 0.0f));

										if (MilliSecs2() - n->LastSeen > 60000) {
											CurrCameraZoom = 40.0f;
											PlaySound_Strict(HorrorSFX(6));
											n->LastSeen = MilliSecs2();
										}
									}
								} else {
									n->State -= FPSfactor;
								}

								if (dist > 0.8f) {
									if ((int(dist > 25.0f || PlayerRoom->RoomTemplate->Name == "pocketdimension") | Visible | int(n->PathStatus != 1)) & int(PlayerRoom->RoomTemplate->Name != "gatea")) {
										if (dist > 40.0f || PlayerRoom->RoomTemplate->Name == "pocketdimension") {
											TranslateEntity(n->Collider, 0.0f, (EntityY(Collider) - 0.14f - EntityY(n->Collider)) / 50.0f, 0.0f);
										}

										n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 10.0f);

										PointEntity(n->obj, Collider);
										RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 10.0f), 0.0f);

										if (KillTimer >= 0.0f) {
											prevFrame = n->Frame;
											AnimateNPC(n, 284.0f, 333.0f, n->CurrSpeed * 43.0f);
											// Animate2(n\obj, AnimTime(n\obj), 284, 333, n\CurrSpeed*43)

											if (prevFrame <= 286.0f && n->Frame > 286.0f) {
												float tmp_ = Rnd(0.8f, 1.0f);
												PlaySound2(Step2SFX(Rand(0, 2)), Camera, n->Collider, 6.0f, tmp_);
											} else if (prevFrame <= 311.0f && n->Frame > 311.0f) {
												float tmp2 = Rnd(0.8f, 1.0f);
												PlaySound2(Step2SFX(Rand(0, 2)), Camera, n->Collider, 6.0f, tmp2);
											}
										} else {
											n->CurrSpeed = 0.0f;
										}

										n->PathTimer = Max(n->PathTimer - FPSfactor, 0.0f);
										if (n->PathTimer <= 0.0f) {
											n->PathStatus = FindPath(n, EntityX(Collider, 1), EntityY(Collider, 1), EntityZ(Collider, 1));
											n->PathTimer = 700.0f;
										}
									} else {
										if (n->PathTimer <= 0.0f) {
											n->PathStatus = FindPath(n, EntityX(Collider, 1), EntityY(Collider, 1), EntityZ(Collider, 1));
											n->PathTimer = 700.0f;
											n->CurrSpeed = 0.0f;
										} else {
											n->PathTimer = Max(n->PathTimer - FPSfactor, 0.0f);

											if (n->PathStatus == 2) {
												n->CurrSpeed = 0.0f;
											} else if (n->PathStatus == 1) {
												while (n->Path[n->PathLocation] == nullptr) {
													if (n->PathLocation > 19) {
														n->PathLocation = 0;
														n->PathStatus = 0;
														break;
													} else {
														n->PathLocation++;
													}
												}

												if (n->Path[n->PathLocation] != nullptr) {
													TranslateEntity(n->Collider, 0.0f, (EntityY(n->Path[n->PathLocation]->obj, 1) - 0.11f - EntityY(n->Collider)) / 50.0f, 0.0f);

													PointEntity(n->obj, n->Path[n->PathLocation]->obj);

													dist2 = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

													RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), Min(20.0f, dist2 * 10.0f)), 0.0f);
													n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 10.0f);

													prevFrame = AnimTime(n->obj);
													AnimateNPC(n, 284.0f, 333.0f, n->CurrSpeed * 43.0f);
													// Animate2(n\obj, AnimTime(n\obj), 284, 333, n\CurrSpeed*43)
													if (prevFrame <= 286.0f && n->Frame > 286.0f) {
														float tmp3 = Rnd(0.8f, 1.0f);
														PlaySound2(Step2SFX(Rand(0, 2)), Camera, n->Collider, 6.0f, tmp3);
													} else if (prevFrame <= 311.0f && n->Frame > 311.0f) {
														float tmp4 = Rnd(0.8f, 1.0f);
														PlaySound2(Step2SFX(Rand(0, 2)), Camera, n->Collider, 6.0f, tmp4);
													}

													if (dist2 < 0.2f) n->PathLocation++;
												}
											} else if (n->PathStatus == 0) {
												if (bbEq(n->State3, 0.0f)) AnimateNPC(n, 334.0f, 494.0f, 0.3f);
												// Animate2(n\obj, AnimTime(n\obj), 334, 494, 0.3)
												n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 10.0f);
											}
										}

									}

								} else if (PlayerRoom->RoomTemplate->Name != "gatea" && !NoTarget) { // dist < 0.8

									if (dist > 0.5f) {
										n->CurrSpeed = CurveValue(n->Speed * 2.5f, n->CurrSpeed, 10.0f);
									} else {
										n->CurrSpeed = 0.0f;
									}
									AnimateNPC(n, 105.0f, 110.0f, 0.15f, 0);
									// Animate2(n\obj, AnimTime(n\obj), 105, 110, 0.15, False)
									// If Floor(AnimTime(n\obj)) = 43 Then SetAnimTime(n\obj, 43)

									if (KillTimer >= 0.0f && FallTimer >= 0.0f) {
										PointEntity(n->obj, Collider);
										RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 10.0f), 0.0f);

										if (bbEq(Ceil(n->Frame), 110.0f) && !GodMode) {
											PlaySound_Strict(DamageSFX(1));
											PlaySound_Strict(HorrorSFX(5));
											if (PlayerRoom->RoomTemplate->Name == "pocketdimension") {
												DeathMSG = "Subject D-9341. Body partially decomposed by what is assumed to be SCP-106's " + Chr(34) + "corrosion" + Chr(34) + " effect. Body disposed of via incineration.";
												Kill();
											} else {
												PlaySound_Strict(OldManSFX(3));
												FallTimer = Min(-1.0f, FallTimer);
												PositionEntity(Head, EntityX(Camera, 1), EntityY(Camera, 1), EntityZ(Camera, 1), 1);
												ResetEntity(Head);
												RotateEntity(Head, 0.0f, EntityYaw(Camera) + float(Rand(-45, 45)), 0.0f);
											}
										}
									}

								}

							}

							MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

							if (n->State <= double(Rand(-3500, -3000))) {
								if (!EntityInView(n->obj, Camera) && dist > 5.0f) {
									n->State = float(Rand(22000, 27000));
									PositionEntity(n->Collider, 0.0f, 500.0f, 0.0f);
								}
							}

							if (FallTimer < -250.0f) {
								MoveToPocketDimension();
								n->State = 250.0f; // make 106 idle for a while
							}

							if (bbEq(n->Reload, 0.0f)) {
								if (dist > 10.0f && PlayerRoom->RoomTemplate->Name != "pocketdimension" && PlayerRoom->RoomTemplate->Name != "gatea" && n->State < -5.0f) { // timer idea by Juanjpro
									if (!EntityInView(n->obj, Camera)) {
										TurnEntity(Collider, 0.0f, 180.0f, 0.0f);
										pick = EntityPick(Collider, 5.0f);
										TurnEntity(Collider, 0.0f, 180.0f, 0.0f);
										if (pick != 0) {
											TeleportEntity(n->Collider, PickedX(), PickedY(), PickedZ(), n->CollRadius);
											PointEntity(n->Collider, Collider);
											RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider), 0.0f);
											MoveEntity(n->Collider, 0.0f, 0.0f, -2.0f);
											PlaySound2(OldManSFX(3), Camera, n->Collider);
											n->SoundChn2 = PlaySound2(OldManSFX(6 + Rand(0, 2)), Camera, n->Collider);
											n->PathTimer = 0.0f;
											n->Reload = 70.0f * 10.0f / float(SelectedDifficulty->otherFactors + 1);
											DebugLog("Teleported 106 (Distance: " + bbStr(EntityDistance(n->Collider, Collider)) + ")");
										}
									}
								}
							}
							n->Reload = Max(0.0f, n->Reload - FPSfactor);
							DebugLog("106 in... " + bbStr(n->Reload));

							UpdateSoundOrigin(n->SoundChn2, Camera, n->Collider);
						} else { // idling outside the map
							n->CurrSpeed = 0.0f;
							MoveEntity(n->Collider, 0.0f, (EntityY(Collider) - 30.0f - EntityY(n->Collider)) / 200.0f, 0.0f);
							n->DropSpeed = 0.0f;
							n->Frame = 110.0f;
							// SetAnimTime n\obj, 110.0

							if (!PlayerRoom->RoomTemplate->DisableDecals) {
								if (PlayerRoom->RoomTemplate->Name != "gatea") {
									if (SelectedDifficulty->aggressiveNPCs) {
										n->State -= FPSfactor * 2.0f;
									} else {
										n->State -= FPSfactor;
									}
								}
							}
						}

						ResetEntity(n->Collider);
						n->DropSpeed = 0.0f;
						PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.15f, EntityZ(n->Collider));

						RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider), 0.0f);

						PositionEntity(n->obj2, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));
						RotateEntity(n->obj2, 0.0f, EntityYaw(n->Collider) - 180.0f, 0.0f);
						MoveEntity(n->obj2, 0.0f, 8.6f * 0.11f, -1.5f * 0.11f);

						if (PlayerRoom->RoomTemplate->Name == "pocketdimension" || PlayerRoom->RoomTemplate->Name == "gatea") {
							HideEntity(n->obj2);
						} else {
							if (dist < CameraFogFar * LightVolume * 0.6f) {
								HideEntity(n->obj2);
							} else {
								ShowEntity(n->obj2);
								EntityAlpha(n->obj2, Min(dist - CameraFogFar * LightVolume * 0.6f, 1.0f));
							}
						}
					} else {
						HideEntity(n->obj2);
					}

				}

				// [End Block]
				break;
			}
			case NPCtype096: {
				// [Block]
				dist = EntityDistance(Collider, n->Collider);

				if (bbEq(n->State, 0.0f)) {
					// [Block]
					if (dist < 8.0f) {
						GiveAchievement(Achv096);
						// If n\Sound = 0 Then
						//	n\Sound = LoadSound_Strict("SFX\Music\096.ogg")
						// Else
						//	n\SoundChn = LoopSound2(n\Sound, n\SoundChn, Camera, n\Collider, 8.0, 1.0)
						// EndIf
						if (n->SoundChn == 0) {
							n->SoundChn = StreamSound_Strict("SFX\\Music\\096.ogg", 0.0f);
							n->SoundChn_IsStream = 1;
						} else {
							UpdateStreamSoundOrigin(n->SoundChn, Camera, n->Collider, 8.0f, 1.0f);
						}

						if (bbEq(n->State3, -1.0f)) {
							AnimateNPC(n, 936.0f, 1263.0f, 0.1f, 0);
							if (n->Frame >= 1262.9f) {
								n->State = 5.0f;
								n->State3 = 0.0f;
								n->Frame = 312.0f;
							}
						} else {
							AnimateNPC(n, 936.0f, 1263.0f, 0.1f);
							if (n->State3 < 420.0f) {
								n->State3 += FPSfactor;
							} else {
								if (Rand(1, 5) == 1) {
									n->State3 = -1.0f;
								} else {
									n->State3 = float(70 * Rand(0, 3));
								}
							}
						}
						// AnimateNPC(n, 1085,1412, 0.1) ;sitting

						angle = WrapAngle(DeltaYaw(n->Collider, Collider)); // -EntityYaw(n\Collider,True))

						if (!NoTarget) {
							if (angle < 90.0f || angle > 270.0f) {
								CameraProject(Camera, EntityX(n->Collider), EntityY(n->Collider) + 0.25f, EntityZ(n->Collider));

								if ((ProjectedX() > 0.0f) & (ProjectedX() < double(GraphicWidth))) {
									if ((ProjectedY() > 0.0f) & (ProjectedY() < double(GraphicHeight))) {
										if (EntityVisible(Collider, n->Collider)) {
											if (BlinkTimer < -16.0f || BlinkTimer > -6.0f) {
												PlaySound_Strict(LoadTempSound("SFX\\SCP\\096\\Triggered.ogg"));

												CurrCameraZoom = 10.0f;

												n->Frame = 194.0f;
												// n\Frame = 307
												StopStream_Strict(n->SoundChn);
												n->SoundChn = 0;
												n->Sound = 0;
												n->State = 1.0f;
												n->State3 = 0.0f;
											}
										}
									}
								}

							}
						}
					}
					// [End Block]
				} else if (bbEq(n->State, 4.0f)) {
					// [Block]
					CurrCameraZoom = CurveValue(Max(CurrCameraZoom, (Sin(float(MilliSecs2()) / 20.0f) + 1.0f) * 10.0f), CurrCameraZoom, 8.0f);

					if (n->Target == nullptr) {
						// If n\Sound = 0 Then
						//	n\Sound = LoadSound_Strict("SFX\SCP\096\Scream.ogg")
						// Else
						//	n\SoundChn = LoopSound2(n\Sound, n\SoundChn, Camera, n\Collider, 7.5, 1.0)
						// EndIf
						if (n->SoundChn == 0) {
							n->SoundChn = StreamSound_Strict("SFX\\SCP\\096\\Scream.ogg", 0.0f);
							n->SoundChn_IsStream = 1;
						} else {
							UpdateStreamSoundOrigin(n->SoundChn, Camera, n->Collider, 7.5f, 1.0f);
						}

						// If n\Sound2 = 0 Then
						//	n\Sound2 = LoadSound_Strict("SFX\Music\096Chase.ogg")
						// Else
						//	If n\SoundChn2 = 0 Then
						//		n\SoundChn2 = PlaySound_Strict (n\Sound2)
						//	Else
						//		If (Not ChannelPlaying(n\SoundChn2)) Then n\SoundChn2 = PlaySound_Strict(n\Sound2)
						//		ChannelVolume(n\SoundChn2, Min(Max(8.0-dist,0.6),1.0)*SFXVolume#)
						//	EndIf
						// EndIf
						if (n->SoundChn2 == 0) {
							n->SoundChn2 = StreamSound_Strict("SFX\\Music\\096Chase.ogg", 0.0f);
							n->SoundChn2_IsStream = 2;
						} else {
							SetStreamVolume_Strict(n->SoundChn2, Min(Max(8.0f - dist, 0.6f), 1.0f) * SFXVolume);
						}
					}

					if (NoTarget & int(n->Target == nullptr)) n->State = 5.0f;

					if (KillTimer >= 0.0f) {
						if (double(MilliSecs2()) > n->State3) {
							n->LastSeen = 0;
							if (n->Target == nullptr) {
								if (EntityVisible(Collider, n->Collider)) n->LastSeen = 1;
							} else {
								if (EntityVisible(n->Target->Collider, n->Collider)) n->LastSeen = 1;
							}
							n->State3 = float(MilliSecs2() + 3000);
						}

						if (n->LastSeen == 1) {
							n->PathTimer = Max(210.0f, n->PathTimer);
							n->PathStatus = 0;

							if (n->Target != nullptr) dist = EntityDistance(n->Target->Collider, n->Collider);

							if (dist < 2.8f || n->Frame < 150.0f) {
								if (n->Frame > 193.0f) n->Frame = 2.0f; // go to the start of the jump animation

								AnimateNPC(n, 2.0f, 193.0f, 0.7f);

								if (dist > 1.0f) {
									n->CurrSpeed = CurveValue(n->Speed * 2.0f, n->CurrSpeed, 15.0f);
								} else {
									n->CurrSpeed = 0.0f;

									if (n->Target == nullptr) {
										if (!GodMode) {
											PlaySound_Strict(DamageSFX(4));

											pvt = CreatePivot();
											CameraShake = 30.0f;
											BlurTimer = 2000.0f;
											DeathMSG = "A large amount of blood found in [DATA REDACTED]. DNA indentified as Subject D-9341. Most likely [DATA REDACTED] by SCP-096.";
											Kill();
											KillAnim = 1;
											for (i = 0; i <= 6; i++) {
												float tmp5 = Rnd(-0.1f, 0.1f);
												PositionEntity(pvt, EntityX(Collider) + tmp5, EntityY(Collider) - 0.05f, EntityZ(Collider) + Rnd(-0.1f, 0.1f));
												TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
												EntityPick(pvt, 0.3f);

												int tmp6 = Rand(360);
												de = CreateDecal(Rand(15, 16), PickedX(), PickedY() + 0.005f, PickedZ(), 90.0f, float(tmp6), 0.0f);
												de->Size = Rnd(0.2f, 0.6f);
												EntityAlpha(de->obj, 1.0f);
												ScaleSprite(de->obj, de->Size, de->Size);
											}
											FreeEntity(pvt);
										}
									}
								}

								if (n->Target == nullptr) {
									PointEntity(n->Collider, Collider);
								} else {
									PointEntity(n->Collider, n->Target->Collider);
								}

							} else {
								if (n->Target == nullptr) {
									PointEntity(n->obj, Collider);
								} else {
									PointEntity(n->obj, n->Target->Collider);
								}

								RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 5.0f), 0.0f);

								// 1000
								if (n->Frame > 847.0f) n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);

								if (n->Frame < 906.0f) { // 1058
									AnimateNPC(n, 737.0f, 906.0f, n->Speed * 8.0f, 0);
									// AnimateNPC(n, 892,1058, n\Speed*8, False)
								} else {
									AnimateNPC(n, 907.0f, 935.0f, n->CurrSpeed * 8.0f);
									// AnimateNPC(n, 1059,1084, n\CurrSpeed*8)
								}
							}

							RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider), 0.0f, 1);
							MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

						} else {
							if (n->PathStatus == 1) {
								if (n->Path[n->PathLocation] == nullptr) {
									if (n->PathLocation > 19) {
										n->PathLocation = 0;
										n->PathStatus = 0;
									} else {
										n->PathLocation++;
									}
								} else {
									PointEntity(n->obj, n->Path[n->PathLocation]->obj);

									RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 5.0f), 0.0f);

									// 1000
									if (n->Frame > 847.0f) n->CurrSpeed = CurveValue(n->Speed * 1.5f, n->CurrSpeed, 15.0f);
									MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

									if (n->Frame < 906.0f) { // 1058
										AnimateNPC(n, 737.0f, 906.0f, n->Speed * 8.0f, 0);
										// AnimateNPC(n, 892,1058, n\Speed*8, False)
									} else {
										AnimateNPC(n, 907.0f, 935.0f, n->CurrSpeed * 8.0f);
										// AnimateNPC(n, 1059,1084, n\CurrSpeed*8)
									}

									dist2 = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);
									if (dist2 < 0.8f) { // 0.4
										if (n->Path[n->PathLocation]->door != nullptr) {
											if (n->Path[n->PathLocation]->door->open == 0) {
												n->Path[n->PathLocation]->door->open = 1;
												n->Path[n->PathLocation]->door->fastopen = 1;
												PlaySound2(OpenDoorFastSFX, Camera, n->Path[n->PathLocation]->door->obj);
											}
										}
										if (dist2 < 0.7f) n->PathLocation++; // 0.2
									}
								}

							} else {
								// AnimateNPC(n, 892,972, 0.2)
								AnimateNPC(n, 737.0f, 822.0f, 0.2f);

								n->PathTimer = Max(0.0f, n->PathTimer - FPSfactor);
								if (n->PathTimer <= 0.0f) {
									if (n->Target != nullptr) {
										n->PathStatus = FindPath(n, EntityX(n->Target->Collider), EntityY(n->Target->Collider) + 0.2f, EntityZ(n->Target->Collider));
									} else {
										n->PathStatus = FindPath(n, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
									}
									n->PathTimer = 350.0f;
								}
							}
						}

						if ((dist > 32.0f) | (EntityY(n->Collider) < -50.0f)) {
							if (Rand(50) == 1) TeleportCloser(n);
						}
					} else { // play the eating animation if killtimer < 0
						AnimateNPC(n, Min(27.0f, AnimTime(n->obj)), 193.0f, 0.5f);

						// Animate2(n\obj, AnimTime(n\obj), Min(27,AnimTime(n\obj)), 193, 0.5)
					}

					// [End Block]
				} else if (bbEq(n->State, 1.0f) || bbEq(n->State, 2.0f) || bbEq(n->State, 3.0f)) {
					// [Block]
					// If n\Sound = 0 Then
					//	n\Sound = LoadSound_Strict("SFX\Music\096Angered.ogg")
					// Else
					//	n\SoundChn = LoopSound2(n\Sound, n\SoundChn, Camera, n\Collider, 10.0, 1.0)
					// EndIf
					if (n->SoundChn == 0) {
						n->SoundChn = StreamSound_Strict("SFX\\Music\\096Angered.ogg", 0.0f);
						n->SoundChn_IsStream = 1;
					} else {
						UpdateStreamSoundOrigin(n->SoundChn, Camera, n->Collider, 10.0f, 1.0f);
					}

					if (bbEq(n->State, 1.0f)) { // get up
						if (n->Frame < 312.0f) {
							AnimateNPC(n, 193.0f, 311.0f, 0.3f, 0);
							if (n->Frame > 310.9f) {
								n->State = 2.0f;
								n->Frame = 737.0f;
							}
						} else if (n->Frame >= 312.0f && n->Frame <= 422.0f) {
							AnimateNPC(n, 312.0f, 422.0f, 0.3f, 0);
							if (n->Frame > 421.9f) n->Frame = 677.0f;
						} else {
							AnimateNPC(n, 677.0f, 736.0f, 0.3f, 0);
							if (n->Frame > 735.9f) {
								n->State = 2.0f;
								n->Frame = 737.0f;
							}
						}
						// If n\Frame>1085 Then
						//	AnimateNPC(n, 1085, 1412, 0.3,False)
						//	If n\Frame> 1411.9 Then n\Frame = 307
						// Else
						//	AnimateNPC(n, 307, 424, 0.3, False)
						//	If n\Frame > 423.9 Then n\State = 2 : n\Frame = 892
						// EndIf
					} else if (bbEq(n->State, 2.0f)) {
						AnimateNPC(n, 737.0f, 822.0f, 0.3f, 0);
						if (n->Frame >= 822.0f) {
							n->State = 3.0f;
							n->State2 = 0.0f;
						}
						// AnimateNPC(n, 833, 972, 0.3, False)
						// If n\Frame=>972 Then n\State = 3 : n\State2=0
					} else if (bbEq(n->State, 3.0f)) {
						n->State2 += FPSfactor;
						if (n->State2 > 1260.0f) {
							AnimateNPC(n, 823.0f, 847.0f, n->Speed * 8.0f, 0);
							// AnimateNPC(n, 973, 1001, 0.5, False)
							if (n->Frame > 846.9f) { // 1000.9
								n->State = 4.0f;
								StopStream_Strict(n->SoundChn);
								n->SoundChn = 0;
							}
						} else {
							AnimateNPC(n, 737.0f, 822.0f, 0.3f);
							// AnimateNPC(n, 892,978, 0.3)
						}
					}
					// [End Block]
				} else if (bbEq(n->State, 5.0f)) {
					// [Block]
					if (dist < 16.0f) {
						if (dist < 4.0f) {
							GiveAchievement(Achv096);
						}

						// If n\Sound = 0 Then
						//	n\Sound = LoadSound_Strict("SFX\Music\096.ogg")
						// Else
						//	n\SoundChn = LoopSound2(n\Sound, n\SoundChn, Camera, n\Collider, 14.0, 1.0)
						// EndIf
						if (n->SoundChn == 0) {
							n->SoundChn = StreamSound_Strict("SFX\\Music\\096.ogg", 0.0f);
							n->SoundChn_IsStream = 1;
						} else {
							UpdateStreamSoundOrigin(n->SoundChn, Camera, n->Collider, 14.0f, 1.0f);
						}

						if (n->Frame >= 422.0f) {
							n->State2 += FPSfactor;
							if (n->State2 > 1000.0f) { // walking around
								if (n->State2 > 1600.0f) n->State2 = float(Rand(0, 500)); // : n\Frame = 1457 ;1652

								// 1652
								if (n->Frame < 1382.0f) { // idle to walk
									n->CurrSpeed = CurveValue(n->Speed * 0.1f, n->CurrSpeed, 5.0f);
									AnimateNPC(n, 1369.0f, 1382.0f, n->CurrSpeed * 45.0f, 0);
									// AnimateNPC(n, 1638,1652, n\CurrSpeed*45,False)
								} else {
									n->CurrSpeed = CurveValue(n->Speed * 0.1f, n->CurrSpeed, 5.0f);
									AnimateNPC(n, 1383.0f, 1456.0f, n->CurrSpeed * 45.0f);
									// AnimateNPC(n, 1653,1724, n\CurrSpeed*45) ;walk
								}

								if (double(MilliSecs2()) > n->State3) {
									n->LastSeen = 0;
									if (EntityVisible(Collider, n->Collider)) {
										n->LastSeen = 1;
									} else {
										HideEntity(n->Collider);
										EntityPick(n->Collider, 1.5f);
										if (PickedEntity() != 0) {
											n->Angle = EntityYaw(n->Collider) + Rnd(80.0f, 110.0f);
										}
										ShowEntity(n->Collider);
									}
									n->State3 = float(MilliSecs2() + 3000);
								}

								if (n->LastSeen) {
									PointEntity(n->obj, Collider);
									RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 130.0f), 0.0f);
									if (dist < 1.5f) n->State2 = 0.0f;
								} else {
									RotateEntity(n->Collider, 0.0f, CurveAngle(n->Angle, EntityYaw(n->Collider), 50.0f), 0.0f);
								}
							} else {
								// 1638
								if (n->Frame > 472.0f) { // walk to idle
									n->CurrSpeed = CurveValue(n->Speed * 0.05f, n->CurrSpeed, 8.0f);
									AnimateNPC(n, 1383.0f, 1469.0f, n->CurrSpeed * 45.0f, 0);
									if (n->Frame >= 1468.9f) n->Frame = 423.0f;
									// AnimateNPC(n, 1652, 1638, -n\CurrSpeed*45,False)
								} else { // idle
									n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 4.0f);
									AnimateNPC(n, 423.0f, 471.0f, 0.2f);
									// AnimateNPC(n, 585, 633, 0.2) ;idle
								}
							}

							MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);
						} else {
							AnimateNPC(n, 312.0f, 422.0f, 0.3f, 0);
						}

						angle = WrapAngle(DeltaYaw(n->Collider, Camera)); // -EntityYaw(n\Collider))
						if (!NoTarget) {
							if (angle < 55.0f || angle > 305.0f) {
								CameraProject(Camera, EntityX(n->Collider), EntityY(Collider) + 5.8f * 0.2f - 0.25f, EntityZ(n->Collider));

								if ((ProjectedX() > 0.0f) & (ProjectedX() < double(GraphicWidth))) {
									if ((ProjectedY() > 0.0f) & (ProjectedY() < double(GraphicHeight))) {
										if (EntityVisible(Collider, n->Collider)) {
											if (BlinkTimer < -16.0f || BlinkTimer > -6.0f) {
												PlaySound_Strict(LoadTempSound("SFX\\SCP\\096\\Triggered.ogg"));

												CurrCameraZoom = 10.0f;

												if (n->Frame >= 422.0f) {
													n->Frame = 677.0f; // 833
												}
												StopStream_Strict(n->SoundChn);
												n->SoundChn = 0;
												n->Sound = 0;
												n->State = 1.0f; // State 1 plays the 677-736 reaction (after the stand-up) before crying
											}
										}
									}
								}

							}
						}
					}
					// [End Block]
				}

				// ResetEntity(n\Collider)
				PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.03f, EntityZ(n->Collider)); // -0.07

				RotateEntity(n->obj, EntityPitch(n->Collider), EntityYaw(n->Collider), 0.0f);
				// [End Block]
				break;
			}
			case NPCtype049: {
				// [Block]
				// n\state = the "main state" of the NPC
				// n\state2 = attacks the player when the value is above 0.0
				// n\state3 = timer for updating the path again

				prevFrame = n->Frame;

				dist = EntityDistance(Collider, n->Collider);

				n->BlinkTimer = 1.0f;

				if (n->Idle > 0.1f) {
					if (PlayerRoom->RoomTemplate->Name != "room049") {
						n->Idle = Max(n->Idle - float(1 + SelectedDifficulty->aggressiveNPCs) * FPSfactor, 0.1f);
					}
					n->DropSpeed = 0.0f;
					if (ChannelPlaying(n->SoundChn)) StopChannel(n->SoundChn);
					if (ChannelPlaying(n->SoundChn2)) StopChannel(n->SoundChn2);
					PositionEntity(n->Collider, 0.0f, -500.0f, 0.0f);
					PositionEntity(n->obj, 0.0f, -500.0f, 0.0f);
				} else {
					if (bbEq(n->Idle, 0.1f)) {
						if (PlayerInReachableRoom()) {
							for (i = 0; i <= 3; i++) {
								if (PlayerRoom->Adjacent[i] != nullptr) {
									for (j = 0; j <= 3; j++) {
										if (PlayerRoom->Adjacent[i]->Adjacent[j] != nullptr && PlayerRoom->Adjacent[i]->Adjacent[j] != PlayerRoom) {
											TeleportEntity(n->Collider, PlayerRoom->Adjacent[i]->Adjacent[j]->x, 0.5f, PlayerRoom->Adjacent[i]->Adjacent[j]->z, n->CollRadius, 1);
											break;
										}
									}
									if (j <= 3) break; // placed two rooms away; otherwise try the next neighbour
								}
							}
							n->Idle = 0.0f;
							DebugLog("SCP-049 not idle");
						}
					}

					if (bbEq(n->State, 0.0f)) { // nothing (used for events)
					} else if (bbEq(n->State, 1.0f)) { // looking around before getting active
						// [Block]
						if (n->Frame >= 538.0f) {
							AnimateNPC(n, 659.0f, 538.0f, -0.45f, 0);
							if (n->Frame > 537.9f) n->Frame = 37.0f;

							// Animate2(n\obj, AnimTime(n\obj), 659, 538, -0.45, False)
							// If AnimTime(n\obj)=538 Then SetAnimTime(n\obj, 37)
						} else {
							AnimateNPC(n, 37.0f, 269.0f, 0.7f, 0);
							if (n->Frame > 268.9f) n->State = 2.0f;

							// Animate2(n\obj, AnimTime(n\obj), 37, 269, 0.7, False)
							// If AnimTime(n\obj)=269 Then n\State = 2
						}
						// [End Block]
					} else if (bbEq(n->State, 2.0f)) { // being active
						// [Block]
						if (int(dist < HideDistance * 2.0f && bbEq(n->Idle, 0.0f)) & PlayerInReachableRoom(1)) {
							n->SoundChn = LoopSound2(n->Sound, n->SoundChn, Camera, n->Collider);
							PlayerSeeAble = MeNPCSeesPlayer(n);
							if (PlayerSeeAble == 1 || n->State2 > 0.0f) { // Player is visible for 049's sight - attacking
								GiveAchievement(Achv049);

								// Playing a sound after detecting the player
								if ((n->PrevState <= 1) & (ChannelPlaying(n->SoundChn2) == 0)) {
									if (n->Sound2 != 0) FreeSound_Strict(n->Sound2);
									n->Sound2 = LoadSound_Strict("SFX\\SCP\\049\\Spotted" + bbStr(Rand(1, 7)) + ".ogg");
									n->SoundChn2 = LoopSound2(n->Sound2, n->SoundChn2, Camera, n->obj);
									n->PrevState = 2;
								}
								n->PathStatus = 0;
								n->PathTimer = 0.0f;
								n->PathLocation = 0;
								if (PlayerSeeAble == 1) n->State2 = 140.0f;

								PointEntity(n->obj, Collider);
								RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 10.0f), 0.0f);

								if (dist < 0.5f) {
									if (WearingHazmat > 0) {
										BlurTimer += FPSfactor * 2.5f;
										if (BlurTimer > 250.0f && BlurTimer - FPSfactor * 2.5f <= 250.0f && n->PrevState != 3) {
											if (n->SoundChn2 != 0) StopChannel(n->SoundChn2);
											n->SoundChn2 = PlaySound_Strict(LoadTempSound("SFX\\SCP\\049\\TakeOffHazmat.ogg"));
											n->PrevState = 3;
										} else if (BlurTimer >= 500.0f) {
											for (i = 0; i <= MaxItemAmount - 1; i++) {
												if (Inventory(i) != nullptr) {
													if (Instr(Inventory(i)->itemtemplate->tempname, "hazmatsuit") & int(WearingHazmat < 3)) {
														if (Inventory(i)->state2 < 3.0f) {
															Inventory(i)->state2 += 1.0f;
															BlurTimer = 260.0f;
															CameraShake = 2.0f;
														} else {
															RemoveItem(Inventory(i));
															WearingHazmat = 0;
														}
														break;
													}
												}
											}
										}
									} else if (Wearing714) {
										BlurTimer += FPSfactor * 2.5f;
										if (BlurTimer > 250.0f && BlurTimer - FPSfactor * 2.5f <= 250.0f && n->PrevState != 3) {
											if (n->SoundChn2 != 0) StopChannel(n->SoundChn2);
											n->SoundChn2 = PlaySound_Strict(LoadTempSound("SFX\\SCP\\049\\714Equipped.ogg"));
											n->PrevState = 3;
										} else if (BlurTimer >= 500.0f) {
											Wearing714 = 0;
										}
									} else {
										CurrCameraZoom = 20.0f;
										BlurTimer = 500.0f;

										if (!GodMode) {
											if (PlayerRoom->RoomTemplate->Name == "room049") {
												DeathMSG = "Three (3) active instances of SCP-049-2 discovered in the tunnel outside SCP-049's containment chamber. Terminated by Nine-Tailed Fox.";
												for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
													if (e->EventName == "room049") {
														e->EventState = -1.0f;
														break;
													}
												}
											} else {
												DeathMSG = "An active instance of SCP-049-2 was discovered in [REDACTED]. Terminated by Nine-Tailed Fox.";
												Kill();
											}
											PlaySound_Strict(HorrorSFX(13));
											if (n->Sound2 != 0) FreeSound_Strict(n->Sound2);
											n->Sound2 = LoadSound_Strict("SFX\\SCP\\049\\Kidnap" + bbStr(Rand(1, 2)) + ".ogg");
											n->SoundChn2 = LoopSound2(n->Sound2, n->SoundChn2, Camera, n->obj);
											n->State = 3.0f;
										}
									}
								} else {
									n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
									MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

									if (n->PrevState == 3) n->PrevState = 2;

									if (dist < 3.0f) {
										AnimateNPC(n, Max(Min(AnimTime(n->obj), 428.0f), 387.0f), 463.0f, n->CurrSpeed * 38.0f);
									} else {
										if (n->Frame > 428.0f) {
											AnimateNPC(n, Min(AnimTime(n->obj), 463.0f), 498.0f, n->CurrSpeed * 38.0f, 0);
											if (n->Frame > 497.9f) n->Frame = 358.0f;
										} else {
											AnimateNPC(n, Max(Min(AnimTime(n->obj), 358.0f), 346.0f), 393.0f, n->CurrSpeed * 38.0f);
										}
									}
								}
							} else { // Finding a path to the player
								if (n->PathStatus == 1) { // Path to player found
									while (n->Path[n->PathLocation] == nullptr) {
										if (n->PathLocation > 19) {
											n->PathLocation = 0;
											n->PathStatus = 0;
											break;
										} else {
											n->PathLocation++;
										}
									}
									if (n->Path[n->PathLocation] != nullptr) {
										// closes doors behind him
										if (n->PathLocation > 0) {
											if (n->Path[n->PathLocation - 1] != nullptr) {
												if (n->Path[n->PathLocation - 1]->door != nullptr) {
													if (!n->Path[n->PathLocation - 1]->door->IsElevatorDoor) {
														if (EntityDistance(n->Path[n->PathLocation - 1]->obj, n->Collider) > 0.3f) {
															if (n->Path[n->PathLocation - 1]->door->MTFClose & n->Path[n->PathLocation - 1]->door->open & int(n->Path[n->PathLocation - 1]->door->buttons[0] != 0 || n->Path[n->PathLocation - 1]->door->buttons[1] != 0)) {
																UseDoor(n->Path[n->PathLocation - 1]->door, 0);
															}
														}
													}
												}
											}
										}

										n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
										PointEntity(n->obj, n->Path[n->PathLocation]->obj);
										RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 10.0f), 0.0f);
										MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

										// opens doors in front of him
										dist2 = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);
										if (dist2 < 0.6f) {
											temp = 1;
											if (n->Path[n->PathLocation]->door != nullptr) {
												if (!n->Path[n->PathLocation]->door->IsElevatorDoor) {
													if ((n->Path[n->PathLocation]->door->locked | int(n->Path[n->PathLocation]->door->KeyCard != 0) | int(n->Path[n->PathLocation]->door->Code != "")) & int(!n->Path[n->PathLocation]->door->open)) {
														temp = 0;
													} else {
														if (n->Path[n->PathLocation]->door->open == 0 && (n->Path[n->PathLocation]->door->buttons[0] != 0 || n->Path[n->PathLocation]->door->buttons[1] != 0)) {
															UseDoor(n->Path[n->PathLocation]->door, 0);
														}
													}
												}
											}
											if (int(dist2 < 0.2f) & temp) {
												n->PathLocation++;
											} else if (dist2 < 0.5f && !temp) {
												// Breaking up the path when the door in front of 049 cannot be operated by himself
												n->PathStatus = 0;
												n->PathTimer = 0.0f;
											}
										}

										AnimateNPC(n, Max(Min(AnimTime(n->obj), 358.0f), 346.0f), 393.0f, n->CurrSpeed * 38.0f);

										// Playing a sound if he hears the player
										if ((n->PrevState == 0) & (ChannelPlaying(n->SoundChn2) == 0)) {
											if (n->Sound2 != 0) FreeSound_Strict(n->Sound2);
											if (Rand(30) == 1) {
												n->Sound2 = LoadSound_Strict("SFX\\SCP\\049\\Searching7.ogg");
											} else {
												n->Sound2 = LoadSound_Strict("SFX\\SCP\\049\\Searching" + bbStr(Rand(1, 6)) + ".ogg");
											}
											n->SoundChn2 = LoopSound2(n->Sound2, n->SoundChn2, Camera, n->obj);
											n->PrevState = 1;
										}

										// Resetting the "PrevState" value randomly, to make 049 talking randomly
										if ((Rand(600) == 1) & (ChannelPlaying(n->SoundChn2) == 0)) n->PrevState = 0;

										if (n->PrevState > 1) n->PrevState = 1;
									}
								} else { // No Path to the player found - stands still and tries to find a path
									// [Block]
									n->PathTimer += FPSfactor;
									if (n->PathTimer > double(70 * (5 - 2 * SelectedDifficulty->aggressiveNPCs))) {
										n->PathStatus = FindPath(n, EntityX(Collider), EntityY(Collider), EntityZ(Collider));
										n->PathTimer = 0.0f;
										n->State3 = 0.0f;

										// Attempt to find a room (the Playerroom or one of it's adjacent rooms) for 049 to go to but select the one closest to him
										if (n->PathStatus != 1) {
											closestdist = EntityDistance(PlayerRoom->obj, n->Collider);
											closestRoom = PlayerRoom;
											currdist = 0.0f;
											for (i = 0; i <= 3; i++) {
												if (PlayerRoom->Adjacent[i] != nullptr) {
													currdist = EntityDistance(PlayerRoom->Adjacent[i]->obj, n->Collider);
													if (currdist < closestdist) {
														closestdist = currdist;
														closestRoom = PlayerRoom->Adjacent[i];
													}
												}
											}
											n->PathStatus = FindPath(n, EntityX(closestRoom->obj), 0.5f, EntityZ(closestRoom->obj));
											DebugLog("Find path for 049 in another room (pathstatus: " + bbStr(n->PathStatus) + ")");
										}

										// Making 3 attempts at finding a path
										while (bbInt(n->State3) < 3) {
											// Breaking up the path if no "real" path has been found (only 1 waypoint and it is too close)
											if (n->PathStatus == 1) {
												if (n->Path[1] != nullptr) {
													if ((n->Path[2] == nullptr) & (EntityDistance(n->Path[1]->obj, n->Collider) < 0.4f)) {
														n->PathLocation = 0;
														n->PathStatus = 0;
														DebugLog("Breaking up path for 049 because no waypoint number 2 has been found and waypoint number 1 is too close.");
													}
												}
												if (n->Path[0] != nullptr && n->Path[1] == nullptr) {
													n->PathLocation = 0;
													n->PathStatus = 0;
													DebugLog("Breaking up path for 049 because no waypoint number 1 has been found.");
												}
											}

											// No path could still be found, just make 049 go to a room (further away than the very first attempt)
											if (n->PathStatus != 1) {
												closestdist = 100.0f; // Prevent the PlayerRoom to be considered the closest, so 049 wouldn't try to find a path there
												closestRoom = PlayerRoom;
												currdist = 0.0f;
												for (i = 0; i <= 3; i++) {
													if (PlayerRoom->Adjacent[i] != nullptr) {
														currdist = EntityDistance(PlayerRoom->Adjacent[i]->obj, n->Collider);
														if (currdist < closestdist) {
															closestdist = currdist;
															for (j = 0; j <= 3; j++) {
																if (PlayerRoom->Adjacent[i]->Adjacent[j] != nullptr) {
																	if (PlayerRoom->Adjacent[i]->Adjacent[j] != PlayerRoom) {
																		closestRoom = PlayerRoom->Adjacent[i]->Adjacent[j];
																		break;
																	}
																}
															}
														}
													}
												}
												n->PathStatus = FindPath(n, EntityX(closestRoom->obj), 0.5f, EntityZ(closestRoom->obj));
												DebugLog("Find path for 049 in another further away room (pathstatus: " + bbStr(n->PathStatus) + ")");
											}

											// Making 049 skip waypoints for doors he can't interact with, but only if the actual path is behind him
											if (n->PathStatus == 1) {
												if (n->Path[1] != nullptr) {
													if (n->Path[1]->door != nullptr) {
														if ((n->Path[1]->door->locked | int(n->Path[1]->door->KeyCard != 0) | int(n->Path[1]->door->Code != "")) & int(!n->Path[1]->door->open)) {
															for (;;) {
																if (n->PathLocation > 19) {
																	n->PathLocation = 0;
																	n->PathStatus = 0;
																	break;
																} else {
																	n->PathLocation++;
																}
																if (n->Path[n->PathLocation] != nullptr) {
																	if (bbAbs(DeltaYaw(n->Collider, n->Path[n->PathLocation]->obj)) > 45.0f - bbAbs(DeltaYaw(n->Collider, n->Path[1]->obj))) {
																		DebugLog("Skip until waypoint number " + bbStr(n->PathLocation));
																		n->State3 = 3.0f;
																		break;
																	}
																}
															}
														} else {
															n->State3 = 3.0f;
														}
													} else {
														n->State3 = 3.0f;
													}
												}
											}
											n->State3 += 1.0f;
										}
									}
									AnimateNPC(n, 269.0f, 345.0f, 0.2f);
									// [End Block]
								}
							}

							if (n->CurrSpeed > 0.005f) {
								if ((prevFrame < 361.0f && n->Frame >= 361.0f) || (prevFrame < 377.0f && n->Frame >= 377.0f)) {
									float tmp7 = Rnd(0.8f, 1.0f);
									PlaySound2(StepSFX(3, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp7);
								} else if ((prevFrame < 431.0f && n->Frame >= 431.0f) || (prevFrame < 447.0f && n->Frame >= 447.0f)) {
									float tmp8 = Rnd(0.8f, 1.0f);
									PlaySound2(StepSFX(3, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp8);
								}
							}

							if (ChannelPlaying(n->SoundChn2)) {
								UpdateSoundOrigin(n->SoundChn2, Camera, n->obj);
							}
						} else if (bbEq(n->Idle, 0.0f)) {
							if (ChannelPlaying(n->SoundChn)) {
								StopChannel(n->SoundChn);
							}
							if (PlayerInReachableRoom(1) & int(InFacility == 1)) { // Player is in a room where SCP-049 can teleport to
								if (Rand(1, 3 - SelectedDifficulty->otherFactors) == 1) {
									TeleportCloser(n);
									DebugLog("SCP-049 teleported closer due to distance");
								} else {
									n->Idle = 4200.0f;
									DebugLog("SCP-049 is now idle");
								}
							}
						}
						// [End Block]
					} else if (bbEq(n->State, 3.0f)) { // The player was killed by SCP-049
						// [Block]
						AnimateNPC(n, 537.0f, 660.0f, 0.7f, 0);

						// Animate2(n\obj, AnimTime(n\obj), 537, 660, 0.7, False)
						PositionEntity(n->Collider, CurveValue(EntityX(Collider), EntityX(n->Collider), 20.0f), EntityY(n->Collider), CurveValue(EntityZ(Collider), EntityZ(n->Collider), 20.0f));
						RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(Collider) - 180.0f, EntityYaw(n->Collider), 40.0f), 0.0f);
						// [End Block]
					} else if (bbEq(n->State, 4.0f)) { // Standing on catwalk in room4
						// [Block]
						if (dist < 8.0f) {
							AnimateNPC(n, 18.0f, 19.0f, 0.05f);

							// Animate2(n\obj, AnimTime(n\obj), 18, 19, 0.05)
							PointEntity(n->obj, Collider);
							RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 45.0f), 0.0f);

							n->State3 = 1.0f;
						} else if (dist > HideDistance * 0.8f && n->State3 > 0.0f) {
							n->State = 2.0f;
							n->State3 = 0.0f;
							for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
								if (EntityDistance(r->obj, n->Collider) < 4.0f) {
									TeleportEntity(n->Collider, EntityX(r->obj), 0.1f, EntityZ(r->obj), n->CollRadius, 1);
									break;
								}
							}
						}
						// [End Block]
					} else if (bbEq(n->State, 5.0f)) { // used for "room2sl"
						// [Block]
						n->SoundChn = LoopSound2(n->Sound, n->SoundChn, Camera, n->Collider);
						PlayerSeeAble = MeNPCSeesPlayer(n, 1);
						if (PlayerSeeAble == 1) {
							n->State = 2.0f;
							n->PathStatus = 0;
							n->PathLocation = 0;
							n->PathTimer = 0.0f;
							n->State3 = 0.0f;
							n->State2 = 140.0f;
							n->PrevState = 0;
							PlaySound_Strict(LoadTempSound("SFX\\Room\\Room2SL049Spawn.ogg"));
						} else if (PlayerSeeAble == 2 && n->State3 > 0.0f) {
							n->PathStatus = FindPath(n, EntityX(Collider), EntityY(Collider), EntityZ(Collider));
						} else {
							if (bbEq(n->State3, 6.0f)) {
								if (EntityDistance(n->Collider, Collider) > HideDistance) {
									n->State = 2.0f;
									n->PathStatus = 0;
									n->PathLocation = 0;
									n->PathTimer = 0.0f;
									n->State3 = 0.0f;
									n->PrevState = 0;
								} else {
									if (n->PathStatus != 1) n->PathStatus = FindPath(n, EntityX(Collider), EntityY(Collider), EntityZ(Collider));
								}
							}

							if (n->PathStatus == 1) {
								if (n->Path[n->PathLocation] == nullptr) {
									if (n->PathLocation > 19) {
										n->PathLocation = 0;
										n->PathStatus = 0;
									} else {
										n->PathLocation++;
									}
								} else {
									n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
									PointEntity(n->obj, n->Path[n->PathLocation]->obj);
									RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 10.0f), 0.0f);
									MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

									// closes doors behind him
									if (n->PathLocation > 0) {
										if (n->Path[n->PathLocation - 1] != nullptr) {
											if (n->Path[n->PathLocation - 1]->door != nullptr) {
												if (n->Path[n->PathLocation - 1]->door->KeyCard == 0) {
													if (EntityDistance(n->Path[n->PathLocation - 1]->obj, n->Collider) > 0.3f) {
														if (n->Path[n->PathLocation - 1]->door->open) UseDoor(n->Path[n->PathLocation - 1]->door, 0);
													}
												}
											}
										}
									}

									// opens doors in front of him
									dist2 = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);
									if (dist2 < 0.6f) {
										if (n->Path[n->PathLocation]->door != nullptr) {
											if (n->Path[n->PathLocation]->door->open == 0) UseDoor(n->Path[n->PathLocation]->door, 0);
										}
									}

									if (dist2 < 0.2f) {
										n->PathLocation++;
									}

									AnimateNPC(n, Max(Min(AnimTime(n->obj), 358.0f), 346.0f), 393.0f, n->CurrSpeed * 38.0f);
								}
							} else {
								switch (n->PrevState) {
									case 0: {
										AnimateNPC(n, 269.0f, 345.0f, 0.2f);
										break;
									}
									case 1: {
										AnimateNPC(n, 661.0f, 891.0f, 0.4f, 0);
										break;
									}
									case 2: {
										AnimateNPC(n, 892.0f, 1119.0f, 0.4f, 0);
										break;
									}
								}
							}
						}

						if (PlayerRoom->RoomTemplate->Name == "room2sl") {
							ShouldPlay = 20;
						}

						if (n->CurrSpeed > 0.005f) {
							if ((prevFrame < 361.0f && n->Frame >= 361.0f) || (prevFrame < 377.0f && n->Frame >= 377.0f)) {
								float tmp9 = Rnd(0.8f, 1.0f);
								PlaySound2(StepSFX(3, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp9);
							} else if ((prevFrame < 431.0f && n->Frame >= 431.0f) || (prevFrame < 447.0f && n->Frame >= 447.0f)) {
								float tmp10 = Rnd(0.8f, 1.0f);
								PlaySound2(StepSFX(3, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp10);
							}
						}

						if (ChannelPlaying(n->SoundChn2)) {
							UpdateSoundOrigin(n->SoundChn2, Camera, n->obj);
						}
						// [End Block]
					}
				}

				PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.22f, EntityZ(n->Collider));

				RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider), 0.0f);

				n->LastSeen = bbInt(Max(float(n->LastSeen) - FPSfactor, 0.0f));

				n->State2 = Max(n->State2 - FPSfactor, 0.0f);

				// [End Block]
				break;
			}
			case NPCtypeZombie: {
				// [Block]

				if (bbAbs(EntityY(Collider) - EntityY(n->Collider)) < 4.0f) {
					prevFrame = n->Frame;

					if (!n->IsDead) {
						if (bbEq(n->State, 0.0f)) {
							// [Block]
							AnimateNPC(n, 719.0f, 777.0f, 0.2f, 0);

							if (bbEq(n->Frame, 777.0f)) {
								if (Rand(700) == 1) {
									if (EntityDistance(Collider, n->Collider) < 5.0f) {
										n->Frame = 719.0f;
									}
								}
							}
							// [End Block]
						} else if (bbEq(n->State, 1.0f)) { // stands up
							// [Block]
							if (n->Frame >= 682.0f) {
								AnimateNPC(n, 926.0f, 935.0f, 0.3f, 0);
								if (bbEq(n->Frame, 935.0f)) n->State = 2.0f;

								// Animate2(n\obj, AnimTime(n\obj), 926, 935, 0.3, False)
								// If AnimTime(n\obj)=935 Then n\State = 2
							} else {
								AnimateNPC(n, 155.0f, 682.0f, 1.5f, 0);
								// Animate2(n\obj, AnimTime(n\obj), 155, 682, 1.5, False)
							}
							// [End Block]
						} else if (bbEq(n->State, 2.0f)) { // following the player
							// [Block]
							if (n->State3 < 0.0f) { // check if the player is visible every three seconds
								if (EntityDistance(Collider, n->Collider) < 5.0f) {
									if (EntityVisible(Collider, n->Collider)) n->State2 = 350.0f;
								}
								n->State3 = 210.0f;
							} else {
								n->State3 -= FPSfactor;
							}

							if (n->State2 > 0.0f && !NoTarget) { // player is visible -> attack
								n->SoundChn = LoopSound2(n->Sound, n->SoundChn, Camera, n->Collider, 6.0f, 0.6f);

								n->PathStatus = 0;

								dist = EntityDistance(Collider, n->Collider);

								PointEntity(n->obj, Collider);
								RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 30.0f), 0.0f);

								if (dist < 0.7f) {
									n->State = 3.0f;
									if (Rand(2) == 1) {
										n->Frame = 2.0f;
										// SetAnimTime n\obj, 2
									} else {
										n->Frame = 66.0f;
										// SetAnimTime n\obj, 66
									}
								} else {
									n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
									MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

									AnimateNPC(n, 936.0f, 1017.0f, n->CurrSpeed * 60.0f);

									// Animate2(n\obj, AnimTime(n\obj), 936, 1017, n\CurrSpeed*60)

								}

								n->State2 -= FPSfactor;
							} else {
								if (n->PathStatus == 1) { // path found
									if (n->Path[n->PathLocation] == nullptr) {
										if (n->PathLocation > 19) {
											n->PathLocation = 0;
											n->PathStatus = 0;
										} else {
											n->PathLocation++;
										}
									} else {
										PointEntity(n->obj, n->Path[n->PathLocation]->obj);

										RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 30.0f), 0.0f);
										n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
										MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

										AnimateNPC(n, 936.0f, 1017.0f, n->CurrSpeed * 60.0f);
										// Animate2(n\obj, AnimTime(n\obj), 936, 1017, n\CurrSpeed*60)

										if (EntityDistance(n->Collider, n->Path[n->PathLocation]->obj) < 0.2f) {
											n->PathLocation++;
										}
									}
								} else { // no path to the player, stands still
									n->CurrSpeed = 0.0f;
									AnimateNPC(n, 778.0f, 926.0f, 0.1f);
									// Animate2(n\obj, AnimTime(n\obj), 778, 926, 0.1)

									n->PathTimer -= FPSfactor;
									if (n->PathTimer <= 0.0f) {
										n->PathStatus = FindPath(n, EntityX(Collider), EntityY(Collider) + 0.1f, EntityZ(Collider));
										n->PathTimer += 350.0f;
									}
								}
							}

							// 65, 80, 93, 109, 123
							if (n->CurrSpeed > 0.005f) {
								if ((prevFrame < 977.0f && n->Frame >= 977.0f) || (prevFrame > 1010.0f && n->Frame < 940.0f)) {
									// PlaySound2(StepSFX(0,0,Rand(0,2)),Camera, n\Collider, 8.0, Rnd(0.3,0.5))
									float tmp11 = Rnd(0.3f, 0.5f);
									PlaySound2(StepSFX(2, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp11);
								}
							}
							// [End Block]
						} else if (bbEq(n->State, 3.0f)) {
							// [Block]
							if (NoTarget) n->State = 2.0f;
							if (n->Frame < 66.0f) {
								AnimateNPC(n, 2.0f, 65.0f, 0.7f, 0);

								// Animate2(n\obj, AnimTime(n\obj), 2, 65, 0.7, False)
								if (prevFrame < 23.0f && n->Frame >= 23.0f) {
									if (EntityDistance(n->Collider, Collider) < 1.1f) {
										if (bbAbs(DeltaYaw(n->Collider, Collider)) <= 60.0f) {
											PlaySound_Strict(DamageSFX(Rand(5, 8)));
											Injuries += Rnd(0.4f, 1.0f);
											DeathMSG = "Subject D-9341. Cause of death: multiple lacerations and severe blunt force trauma caused by an instance of SCP-049-2.";
										}
									}
								} else if (bbEq(n->Frame, 65.0f)) {
									n->State = 2.0f;
								}
							} else {
								AnimateNPC(n, 66.0f, 132.0f, 0.7f, 0);
								// Animate2(n\obj, AnimTime(n\obj), 66, 132, 0.7, False)
								if (prevFrame < 90.0f && n->Frame >= 90.0f) {
									if (EntityDistance(n->Collider, Collider) < 1.1f) {
										if (bbAbs(DeltaYaw(n->Collider, Collider)) <= 60.0f) {
											PlaySound_Strict(DamageSFX(Rand(5, 8)));
											Injuries += Rnd(0.4f, 1.0f);
											DeathMSG = "Subject D-9341. Cause of death: multiple lacerations and severe blunt force trauma caused by an instance of SCP-049-2.";
										}
									}
								} else if (bbEq(n->Frame, 132.0f)) {
									n->State = 2.0f;
								}
							}
							// [End Block]
						}
					} else {
						AnimateNPC(n, 133.0f, 157.0f, 0.5f, 0);
					}

					PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.2f, EntityZ(n->Collider));

					RotateEntity(n->obj, -90.0f, EntityYaw(n->Collider), 0.0f);
				}

				// [End Block]
				break;
			}
			case NPCtypeGuard: { // ------------------------------------------------------------------------------------------------------------------
				// [Block]
				prevFrame = n->Frame;

				n->BoneToManipulate = "";
				// n\BoneToManipulate2 = ""
				n->ManipulateBone = 0;
				n->ManipulationType = 0;
				n->NPCNameInSection = "Guard";

				if (bbEq(n->State, 1.0f)) { // aims and shoots at the player
					// [Block]
					if (n->Frame < 39.0f || (n->Frame > 76.0f && n->Frame < 245.0f) || (n->Frame > 248.0f && n->Frame < 302.0f) || n->Frame > 344.0f) {
						AnimateNPC(n, 345.0f, 357.0f, 0.2f, 0);
						if (n->Frame >= 356.0f) SetNPCFrame(n, 302.0f);
					}
					// Animate2(n\obj, AnimTime(n\obj), 1539, 1553, 0.2, False)

					if (KillTimer >= 0.0f) {
						dist = EntityDistance(n->Collider, Collider);
						float ShootAccuracy = 0.4f + 0.5f * float(SelectedDifficulty->aggressiveNPCs);
						float DetectDistance = 11.0f;

						// If at Gate B increase his distance so that he can shoot the player from a distance after they are spotted.
						if (PlayerRoom->RoomTemplate->Name == "exit1") {
							DetectDistance = 21.0f;
							ShootAccuracy = 0.0f;
							if (Rand(1, 8 - SelectedDifficulty->aggressiveNPCs * 4) < 2) ShootAccuracy = 0.03f;

							// increase accuracy if the player is going slow
							ShootAccuracy += 0.5f - CurrSpeed * 20.0f;
						}

						if (dist < DetectDistance) {
							pvt = CreatePivot();
							PositionEntity(pvt, EntityX(n->Collider), EntityY(n->Collider), EntityZ(n->Collider));
							PointEntity(pvt, Collider);
							RotateEntity(pvt, Min(EntityPitch(pvt), 20.0f), EntityYaw(pvt), 0.0f);

							RotateEntity(n->Collider, CurveAngle(EntityPitch(pvt), EntityPitch(n->Collider), 10.0f), CurveAngle(EntityYaw(pvt), EntityYaw(n->Collider), 10.0f), 0.0f, 1);

							PositionEntity(pvt, EntityX(n->Collider), EntityY(n->Collider) + 0.8f, EntityZ(n->Collider));
							PointEntity(pvt, Collider);
							RotateEntity(pvt, Min(EntityPitch(pvt), 40.0f), EntityYaw(n->Collider), 0.0f);

							if (bbEq(n->Reload, 0.0f)) { // And n\Frame>1550 Then
								DebugLog("entitypick");
								EntityPick(pvt, dist);
								if (PickedEntity() == Collider || bbEq(n->State3, 1.0f)) {
									instaKillPlayer = 0;

									if (PlayerRoom->RoomTemplate->Name == "start") {
										DeathMSG = "Subject D-9341. Cause of death: Gunshot wound to the head. The surveillance tapes confirm that the subject was terminated by Agent Ulgrin shortly after the site lockdown was initiated.";
										instaKillPlayer = 1;
									} else if (PlayerRoom->RoomTemplate->Name == "exit1") {
										DeathMSG = Chr(34) + "Agent G. to control. Eliminated a Class D escapee in Gate B's courtyard." + Chr(34);
									} else {
										DeathMSG = "";
									}

									PlaySound2(GunshotSFX, Camera, n->Collider, 35.0f);

									RotateEntity(pvt, EntityPitch(n->Collider), EntityYaw(n->Collider), 0.0f, 1);
									PositionEntity(pvt, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));
									MoveEntity(pvt, 0.8f * 0.079f, 10.75f * 0.079f, 6.9f * 0.079f);

									PointEntity(pvt, Collider);
									Shoot(EntityX(pvt), EntityY(pvt), EntityZ(pvt), ShootAccuracy, 0, instaKillPlayer);
									n->Reload = 7.0f;
								} else {
									n->CurrSpeed = n->Speed;
								}
							}

							if (n->Reload > 0.0f && n->Reload <= 7.0f) {
								AnimateNPC(n, 245.0f, 248.0f, 0.35f, 1);
							} else {
								if (n->Frame < 302.0f) {
									AnimateNPC(n, 302.0f, 344.0f, 0.35f, 1);
								}
							}

							FreeEntity(pvt);
						} else {
							AnimateNPC(n, 302.0f, 344.0f, 0.35f, 1);
						}

						n->ManipulateBone = 1;

						if (bbEq(n->State2, 10.0f)) { // Hacky way of applying spine pitch to specific guards.
							n->BoneToManipulate = "Chest";
							n->ManipulationType = 3;
						} else {
							n->BoneToManipulate = "Chest";
							n->ManipulationType = 0;
						}
					} else {
						n->State = 0.0f;
					}
					// [End Block]
				} else if (bbEq(n->State, 2.0f)) { // shoots
					// [Block]
					AnimateNPC(n, 245.0f, 248.0f, 0.35f, 1);
					// DebugLog "shoot"
					// Animate2(n\obj, AnimTime(n\obj), 1539, 1553, 0.35, False)
					if (bbEq(n->Reload, 0.0f)) { // And n\Frame > 1545 Then
						PlaySound2(GunshotSFX, Camera, n->Collider, 20.0f);
						p = CreateParticle(EntityX(n->obj, 1), EntityY(n->obj, 1), EntityZ(n->obj, 1), 1, 0.2f, 0.0f, 5);
						PositionEntity(p->pvt, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));
						RotateEntity(p->pvt, EntityPitch(n->Collider), EntityYaw(n->Collider), 0.0f, 1);
						MoveEntity(p->pvt, 0.8f * 0.079f, 10.75f * 0.079f, 6.9f * 0.079f);
						n->Reload = 7.0f;
					}
					// [End Block]
				} else if (bbEq(n->State, 3.0f)) { // follows a path
					// [Block]
					if (n->PathStatus == 2) {
						n->State = 0.0f;
						n->CurrSpeed = 0.0f;
					} else if (n->PathStatus == 1) {
						if (n->Path[n->PathLocation] == nullptr) {
							if (n->PathLocation > 19) {
								n->PathLocation = 0;
								n->PathStatus = 0;
							} else {
								n->PathLocation++;
							}
						} else {
							PointEntity(n->obj, n->Path[n->PathLocation]->obj);

							RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);

							AnimateNPC(n, 1.0f, 38.0f, n->CurrSpeed * 40.0f);
							// Animate2(n\obj, AnimTime(n\obj), 1614, 1641, n\CurrSpeed*30)
							n->CurrSpeed = CurveValue(n->Speed * 0.7f, n->CurrSpeed, 20.0f);

							MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

							if (EntityDistance(n->Collider, n->Path[n->PathLocation]->obj) < 0.2f) {
								n->PathLocation++;
							}
						}
					} else {
						n->CurrSpeed = 0.0f;
						n->State = 4.0f;
					}
					// [End Block]
				} else if (bbEq(n->State, 4.0f)) {
					// [Block]
					AnimateNPC(n, 77.0f, 201.0f, 0.2f);
					// Animate2(n\obj, AnimTime(n\obj), 923, 1354, 0.2)

					if (Rand(400) == 1) n->Angle = Rnd(-180.0f, 180.0f);

					RotateEntity(n->Collider, 0.0f, CurveAngle(n->Angle + Sin(float(MilliSecs2() / 50)) * 2.0f, EntityYaw(n->Collider), 150.0f), 0.0f, 1);

					dist = EntityDistance(n->Collider, Collider);
					if (dist < 15.0f) {
						if (WrapAngle(EntityYaw(n->Collider) - DeltaYaw(n->Collider, Collider)) < 90.0f) {
							if (EntityVisible(pvt, Collider)) n->State = 1.0f;
						}

					}

					// [End Block]
				} else if (bbEq(n->State, 5.0f)) { // following a target
					// [Block]

					RotateEntity(n->Collider, 0.0f, CurveAngle(VectorYaw(n->EnemyX - EntityX(n->Collider), 0.0f, n->EnemyZ - EntityZ(n->Collider)) + n->Angle, EntityYaw(n->Collider), 20.0f), 0.0f);

					dist = Distance(EntityX(n->Collider), EntityZ(n->Collider), n->EnemyX, n->EnemyZ);

					AnimateNPC(n, 1.0f, 38.0f, n->CurrSpeed * 40.0f);

					if (dist > 2.0f || dist < 1.0f) {
						n->CurrSpeed = CurveValue(n->Speed * bbSgn(dist - 1.5f) * 0.75f, n->CurrSpeed, 10.0f);
					} else {
						n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 10.0f);
					}

					MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);
					// [End Block]
				} else if (bbEq(n->State, 7.0f)) {
					// [Block]
					AnimateNPC(n, 77.0f, 201.0f, 0.2f);
					// Animate2(n\obj, AnimTime(n\obj), 923, 1354, 0.2)
					// [End Block]
				} else if (bbEq(n->State, 8.0f)) {
				} else if (bbEq(n->State, 9.0f)) {
					// [Block]
					AnimateNPC(n, 77.0f, 201.0f, 0.2f);
					n->BoneToManipulate = "head";
					n->ManipulateBone = 1;
					n->ManipulationType = 0;
					n->Angle = EntityYaw(n->Collider);
					// [End Block]
				} else if (bbEq(n->State, 10.0f)) {
					// [Block]
					AnimateNPC(n, 1.0f, 38.0f, n->CurrSpeed * 40.0f);

					n->CurrSpeed = CurveValue(n->Speed * 0.7f, n->CurrSpeed, 20.0f);

					MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);
					// [End Block]
				} else if (bbEq(n->State, 11.0f)) {
					// [Block]
					if (n->Frame < 39.0f || (n->Frame > 76.0f && n->Frame < 245.0f) || (n->Frame > 248.0f && n->Frame < 302.0f) || n->Frame > 344.0f) {
						AnimateNPC(n, 345.0f, 357.0f, 0.2f, 0);
						if (n->Frame >= 356.0f) SetNPCFrame(n, 302.0f);
					}

					if (KillTimer >= 0.0f) {
						dist = EntityDistance(n->Collider, Collider);

						int SearchPlayer = 0;
						if (dist < 11.0f) {
							if (EntityVisible(n->Collider, Collider)) {
								SearchPlayer = 1;
							}
						}

						if (SearchPlayer) {
							pvt = CreatePivot();
							PositionEntity(pvt, EntityX(n->Collider), EntityY(n->Collider), EntityZ(n->Collider));
							PointEntity(pvt, Collider);
							RotateEntity(pvt, Min(EntityPitch(pvt), 20.0f), EntityYaw(pvt), 0.0f);

							RotateEntity(n->Collider, CurveAngle(EntityPitch(pvt), EntityPitch(n->Collider), 10.0f), CurveAngle(EntityYaw(pvt), EntityYaw(n->Collider), 10.0f), 0.0f, 1);

							PositionEntity(pvt, EntityX(n->Collider), EntityY(n->Collider) + 0.8f, EntityZ(n->Collider));
							PointEntity(pvt, Collider);
							RotateEntity(pvt, Min(EntityPitch(pvt), 40.0f), EntityYaw(n->Collider), 0.0f);

							if (bbEq(n->Reload, 0.0f)) {
								DebugLog("entitypick");
								EntityPick(pvt, dist);
								if (PickedEntity() == Collider || bbEq(n->State3, 1.0f)) {
									instaKillPlayer = 0;

									DeathMSG = "";

									PlaySound2(GunshotSFX, Camera, n->Collider, 35.0f);

									RotateEntity(pvt, EntityPitch(n->Collider), EntityYaw(n->Collider), 0.0f, 1);
									PositionEntity(pvt, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));
									MoveEntity(pvt, 0.8f * 0.079f, 10.75f * 0.079f, 6.9f * 0.079f);

									PointEntity(pvt, Collider);
									Shoot(EntityX(pvt), EntityY(pvt), EntityZ(pvt), 1.0f, 0, instaKillPlayer);
									n->Reload = 7.0f;
								} else {
									n->CurrSpeed = n->Speed;
								}
							}

							if (n->Reload > 0.0f && n->Reload <= 7.0f) {
								AnimateNPC(n, 245.0f, 248.0f, 0.35f, 1);
							} else {
								if (n->Frame < 302.0f) {
									AnimateNPC(n, 302.0f, 344.0f, 0.35f, 1);
								}
							}

							FreeEntity(pvt);
						} else {
							if (n->PathStatus == 1) {
								if (n->Path[n->PathLocation] == nullptr) {
									if (n->PathLocation > 19) {
										n->PathLocation = 0;
										n->PathStatus = 0;
									} else {
										n->PathLocation++;
									}
								} else {
									AnimateNPC(n, 39.0f, 76.0f, n->CurrSpeed * 40.0f);
									n->CurrSpeed = CurveValue(n->Speed * 0.7f, n->CurrSpeed, 20.0f);
									MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

									PointEntity(n->obj, n->Path[n->PathLocation]->obj);

									RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);

									if (EntityDistance(n->Collider, n->Path[n->PathLocation]->obj) < 0.2f) {
										n->PathLocation++;
									}
								}
							} else {
								if (bbEq(n->PathTimer, 0.0f)) n->PathStatus = FindPath(n, EntityX(Collider), EntityY(Collider) + 0.5f, EntityZ(Collider));

								wayPointCloseToPlayer = nullptr;

								for (wp = bbFirst<WayPoints>(); wp != nullptr; wp = bbAfter(wp)) {
									if (EntityDistance(wp->obj, Collider) < 2.0f) {
										wayPointCloseToPlayer = wp;
										break;
									}
								}

								if (wayPointCloseToPlayer != nullptr) {
									n->PathTimer = 1.0f;
									if (EntityVisible(wayPointCloseToPlayer->obj, n->Collider)) {
										if (bbAbs(DeltaYaw(n->Collider, wayPointCloseToPlayer->obj)) > 0.0f) {
											PointEntity(n->obj, wayPointCloseToPlayer->obj);
											RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);
										}
									}
								} else {
									n->PathTimer = 0.0f;
								}

								if (bbEq(n->PathTimer, 1.0f)) {
									AnimateNPC(n, 39.0f, 76.0f, n->CurrSpeed * 40.0f);
									n->CurrSpeed = CurveValue(n->Speed * 0.7f, n->CurrSpeed, 20.0f);
									MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);
								}
							}

							if (prevFrame < 43.0f && n->Frame >= 43.0f) {
								float tmp12 = Rnd(0.5f, 0.7f);
								PlaySound2(StepSFX(2, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp12);
							} else if (prevFrame < 61.0f && n->Frame >= 61.0f) {
								float tmp13 = Rnd(0.5f, 0.7f);
								PlaySound2(StepSFX(2, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp13);
							}
						}

					} else {
						n->State = 0.0f;
					}
					// [End Block]
				} else if (bbEq(n->State, 12.0f)) {
					// [Block]
					if (n->Frame < 39.0f || (n->Frame > 76.0f && n->Frame < 245.0f) || (n->Frame > 248.0f && n->Frame < 302.0f) || n->Frame > 344.0f) {
						AnimateNPC(n, 345.0f, 357.0f, 0.2f, 0);
						if (n->Frame >= 356.0f) SetNPCFrame(n, 302.0f);
					}
					if (n->Frame < 345.0f) {
						AnimateNPC(n, 302.0f, 344.0f, 0.35f, 1);
					}

					pvt = CreatePivot();
					PositionEntity(pvt, EntityX(n->Collider), EntityY(n->Collider), EntityZ(n->Collider));
					if (bbEq(n->State2, 1.0f)) {
						PointEntity(pvt, Collider);
					} else {
						RotateEntity(pvt, 0.0f, n->Angle, 0.0f);
					}
					RotateEntity(pvt, Min(EntityPitch(pvt), 20.0f), EntityYaw(pvt), 0.0f);

					RotateEntity(n->Collider, CurveAngle(EntityPitch(pvt), EntityPitch(n->Collider), 10.0f), CurveAngle(EntityYaw(pvt), EntityYaw(n->Collider), 10.0f), 0.0f, 1);

					PositionEntity(pvt, EntityX(n->Collider), EntityY(n->Collider) + 0.8f, EntityZ(n->Collider));
					if (bbEq(n->State2, 1.0f)) {
						PointEntity(pvt, Collider);
						n->ManipulateBone = 1;
						n->BoneToManipulate = "Chest";
						n->ManipulationType = 0;
					} else {
						RotateEntity(pvt, 0.0f, n->Angle, 0.0f);
					}
					RotateEntity(pvt, Min(EntityPitch(pvt), 40.0f), EntityYaw(n->Collider), 0.0f);

					FreeEntity(pvt);

					UpdateSoundOrigin(n->SoundChn, Camera, n->Collider, 20.0f);
					// [End Block]
				} else if (bbEq(n->State, 13.0f)) {
					// [Block]
					AnimateNPC(n, 202.0f, 244.0f, 0.35f, 1);
					// [End Block]
				} else if (bbEq(n->State, 14.0f)) {
					// [Block]
					if (n->PathStatus == 2) {
						n->State = 13.0f;
						n->CurrSpeed = 0.0f;
					} else if (n->PathStatus == 1) {
						if (n->Path[n->PathLocation] == nullptr) {
							if (n->PathLocation > 19) {
								n->PathLocation = 0;
								n->PathStatus = 0;
							} else {
								n->PathLocation++;
							}
						} else {
							PointEntity(n->obj, n->Path[n->PathLocation]->obj);

							RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);

							AnimateNPC(n, 39.0f, 76.0f, n->CurrSpeed * 40.0f);
							n->CurrSpeed = CurveValue(n->Speed * 0.7f, n->CurrSpeed, 20.0f);

							MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

							if (EntityDistance(n->Collider, n->Path[n->PathLocation]->obj) < 0.2f) {
								n->PathLocation++;
							}
						}
					} else {
						n->CurrSpeed = 0.0f;
						n->State = 13.0f;
					}

					if (prevFrame < 43.0f && n->Frame >= 43.0f) {
						float tmp14 = Rnd(0.5f, 0.7f);
						PlaySound2(StepSFX(2, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp14);
					} else if (prevFrame < 61.0f && n->Frame >= 61.0f) {
						float tmp15 = Rnd(0.5f, 0.7f);
						PlaySound2(StepSFX(2, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp15);
					}
					// [End Block]
				} else {
					// [Block]
					if (Rand(400) == 1) n->PrevState = bbInt(Rnd(-30.0f, 30.0f));
					n->PathStatus = 0;
					AnimateNPC(n, 77.0f, 201.0f, 0.2f);

					RotateEntity(n->Collider, 0.0f, CurveAngle(n->Angle + float(n->PrevState) + Sin(float(MilliSecs2() / 50)) * 2.0f, EntityYaw(n->Collider), 50.0f), 0.0f, 1);
					// [End Block]
				}

				if (n->CurrSpeed > 0.01f) {
					if (prevFrame < 5.0f && n->Frame >= 5.0f) {
						float tmp16 = Rnd(0.5f, 0.7f);
						PlaySound2(StepSFX(2, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp16);
					} else if (prevFrame < 23.0f && n->Frame >= 23.0f) {
						float tmp17 = Rnd(0.5f, 0.7f);
						PlaySound2(StepSFX(2, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp17);
					}
				}

				if (n->Frame > 286.5f && n->Frame < 288.5f) {
					n->IsDead = 1;
				}

				n->Reload = Max(0.0f, n->Reload - FPSfactor);
				// RotateEntity(n\Collider, 0, EntityYaw(n\Collider), 0, True)
				PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.2f, EntityZ(n->Collider));

				// RotateEntity n\obj, EntityPitch(n\Collider)-90, EntityYaw(n\Collider), 0
				RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider) + 180.0f, 0.0f);
				// [End Block]
				break;
			}
			case NPCtypeMTF: { // ------------------------------------------------------------------------------------------------------------------
				// [Block]
				UpdateMTFUnit(n);

				// [End Block]
				break;
			}
			case NPCtypeD: case NPCtypeClerk: { // ------------------------------------------------------------------------------------------------------------------
				// [Block]
				RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider), EntityRoll(n->Collider), 1);

				prevFrame = AnimTime(n->obj);

				if (bbEq(n->State, 0.0f)) { // idle
					n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 5.0f);
					Animate2(n->obj, AnimTime(n->obj), 210, 235, 0.1f);
				} else if (bbEq(n->State, 1.0f)) { // walking
					if (bbEq(n->State2, 1.0f)) {
						n->CurrSpeed = CurveValue(n->Speed * 0.7f, n->CurrSpeed, 20.0f);
					} else {
						n->CurrSpeed = CurveValue(0.015f, n->CurrSpeed, 5.0f);
					}
					Animate2(n->obj, AnimTime(n->obj), 236, 260, n->CurrSpeed * 18.0f);
				} else if (bbEq(n->State, 2.0f)) { // running
					n->CurrSpeed = CurveValue(0.03f, n->CurrSpeed, 5.0f);
					Animate2(n->obj, AnimTime(n->obj), 301, 319, n->CurrSpeed * 18.0f);
				}

				if (bbNe(n->State2, 2.0f)) {
					if (bbEq(n->State, 1.0f)) {
						if (n->CurrSpeed > 0.01f) {
							if ((prevFrame < 244.0f) & (AnimTime(n->obj) >= 244.0f)) {
								int tmp18 = Rand(0, 2);
								PlaySound2(StepSFX(GetStepSound(n->Collider), 0, tmp18), Camera, n->Collider, 8.0f, Rnd(0.3f, 0.5f));
							} else if ((prevFrame < 256.0f) & (AnimTime(n->obj) >= 256.0f)) {
								int tmp19 = Rand(0, 2);
								PlaySound2(StepSFX(GetStepSound(n->Collider), 0, tmp19), Camera, n->Collider, 8.0f, Rnd(0.3f, 0.5f));
							}
						}
					} else if (bbEq(n->State, 2.0f)) {
						if (n->CurrSpeed > 0.01f) {
							if ((prevFrame < 309.0f) & (AnimTime(n->obj) >= 309.0f)) {
								int tmp20 = Rand(0, 2);
								PlaySound2(StepSFX(GetStepSound(n->Collider), 1, tmp20), Camera, n->Collider, 8.0f, Rnd(0.3f, 0.5f));
							} else if ((prevFrame <= 319.0f) & (AnimTime(n->obj) <= 301.0f)) {
								int tmp21 = Rand(0, 2);
								PlaySound2(StepSFX(GetStepSound(n->Collider), 1, tmp21), Camera, n->Collider, 8.0f, Rnd(0.3f, 0.5f));
							}
						}
					}
				}

				if (bbEq(n->Frame, 19.0f) || bbEq(n->Frame, 60.0f)) {
					n->IsDead = 1;
				}
				if (bbEq(AnimTime(n->obj), 19.0f) | bbEq(AnimTime(n->obj), 60.0f)) {
					n->IsDead = 1;
				}

				MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

				PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.32f, EntityZ(n->Collider));

				RotateEntity(n->obj, EntityPitch(n->Collider), EntityYaw(n->Collider) - 180.0f, 0.0f);
				// [End Block]
				break;
			}
			case NPCtype5131: {
				// [Block]
				// If KeyHit(48) Then n\Idle = True : n\State2 = 0

				if (PlayerRoom->RoomTemplate->Name != "pocketdimension") {
					if (bbInt(n->Idle)) {
						HideEntity(n->obj);
						HideEntity(n->obj2);
						if (Rand(200) == 1) {
							for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
								if (w->room != PlayerRoom) {
									x = bbAbs(EntityX(Collider) - EntityX(w->obj, 1));
									if (x > 3.0f && x < 9.0f) {
										z = bbAbs(EntityZ(Collider) - EntityZ(w->obj, 1));
										if (z > 3.0f && z < 9.0f) {
											PositionEntity(n->Collider, EntityX(w->obj, 1), EntityY(w->obj, 1), EntityZ(w->obj, 1));
											PositionEntity(n->obj, EntityX(w->obj, 1), EntityY(w->obj, 1), EntityZ(w->obj, 1));
											ResetEntity(n->Collider);
											ShowEntity(n->obj);
											ShowEntity(n->obj2);

											n->LastSeen = 0;

											n->Path[0] = w;

											n->Idle = 0.0f;
											n->State2 = float(Rand(15, 20) * 70);
											n->State = Max(float(Rand(-1, 2)), 0.0f);
											n->PrevState = Rand(0, 1);
											break;
										}
									}
								}
							}
						}
					} else {
						dist = EntityDistance(Collider, n->Collider);

						// use the prev-values to do a "twitching" effect
						n->PrevX = CurveValue(0.0f, n->PrevX, 10.0f);
						n->PrevZ = CurveValue(0.0f, n->PrevZ, 10.0f);

						if (Rand(100) == 1) {
							if (Rand(5) == 1) {
								n->PrevX = (EntityX(Collider) - EntityX(n->Collider)) * 0.9f;
								n->PrevZ = (EntityZ(Collider) - EntityZ(n->Collider)) * 0.9f;
							} else {
								n->PrevX = Rnd(0.1f, 0.5f);
								n->PrevZ = Rnd(0.1f, 0.5f);
							}
						}

						temp = bbInt(Rnd(-1.0f, 1.0f));
						PositionEntity(n->obj2, EntityX(n->Collider) + n->PrevX * float(temp), EntityY(n->Collider) - 0.2f + Sin(float(((MilliSecs2() >> 3) - 45) % 360)) * 0.05f, EntityZ(n->Collider) + n->PrevZ * float(temp));
						RotateEntity(n->obj2, 0.0f, EntityYaw(n->obj), 0.0f);
						if (bbNe(Floor(AnimTime(n->obj2)), Floor(n->Frame))) SetAnimTime(n->obj2, n->Frame);

						if (bbEq(n->State, 0.0f)) {
							if (n->PrevState == 0) {
								AnimateNPC(n, 2.0f, 74.0f, 0.2f);
							} else {
								AnimateNPC(n, 75.0f, 124.0f, 0.2f);
							}
							// AnimateNPC(n, 229, 299, 0.2)

							if (n->LastSeen) {
								PointEntity(n->obj2, Collider);
								RotateEntity(n->obj, 0.0f, CurveAngle(EntityYaw(n->obj2), EntityYaw(n->obj), 40.0f), 0.0f);
								if (dist < 4.0f) n->State = float(Rand(1, 2));
							} else {
								if ((dist < 6.0f) & (Rand(5) == 1)) {
									if (EntityInView(n->Collider, Camera)) {
										if (EntityVisible(Collider, n->Collider)) {
											n->LastSeen = 1;
											PlaySound_Strict(LoadTempSound("SFX\\SCP\\513\\Bell" + bbStr(Rand(2, 3)) + ".ogg"));
										}
									}
								}
							}

						} else {
							if (n->Path[0] == nullptr) {
								// move towards a waypoint that is:
								// 1. max 8 units away from 513-1
								// 2. further away from the player than 513-1's current position
								for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
									x = bbAbs(EntityX(n->Collider, 1) - EntityX(w->obj, 1));
									if (x < 8.0f && x > 1.0f) {
										z = bbAbs(EntityZ(n->Collider, 1) - EntityZ(w->obj, 1));
										if (z < 8.0f && z > 1.0f) {
											if (EntityDistance(Collider, w->obj) > dist) {
												n->Path[0] = w;
												break;
											}
										}
									}
								}

								// no suitable path found -> 513-1 simply disappears
								if (n->Path[0] == nullptr) {
									n->Idle = 1.0f;
									n->State2 = 0.0f;
								}
							} else {
								if (EntityDistance(n->Collider, n->Path[0]->obj) > 1.0f) {
									PointEntity(n->obj, n->Path[0]->obj);
									RotateEntity(n->Collider, CurveAngle(EntityPitch(n->obj), EntityPitch(n->Collider), 15.0f), CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 15.0f), 0.0f, 1);
									n->CurrSpeed = CurveValue(0.05f * Max((7.0f - dist) / 7.0f, 0.0f), n->CurrSpeed, 15.0f);
									MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);
									if (Rand(200) == 1) MoveEntity(n->Collider, 0.0f, 0.0f, 0.5f);
									RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider), 0.0f, 1);
								} else {
									bool found = false;
									for (i = 0; i <= 4; i++) {
										if (n->Path[0]->connected[i] != nullptr) {
											if (EntityDistance(Collider, n->Path[0]->connected[i]->obj) > dist) {
												if (n->LastSeen == 0) {
													if (EntityInView(n->Collider, Camera)) {
														if (EntityVisible(Collider, n->Collider)) {
															n->LastSeen = 1;
															PlaySound_Strict(LoadTempSound("SFX\\SCP\\513\\Bell" + bbStr(Rand(2, 3)) + ".ogg"));
														}
													}
												}

												n->Path[0] = n->Path[0]->connected[i];
												found = true;
												break;
											}
										}
									}

									if (!found) n->State2 = 0.0f; // dead end -> 513-1 disappears (Path[0] is never Null here)
								}
							}
						}

						PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.2f + Sin(float((MilliSecs2() >> 3) % 360)) * 0.1f, EntityZ(n->Collider));

						if (bbEq(n->State, 1.0f)) {
							if (n->PrevState == 0) {
								AnimateNPC(n, 125.0f, 194.0f, n->CurrSpeed * 20.0f);
							} else {
								AnimateNPC(n, 195.0f, 264.0f, n->CurrSpeed * 20.0f);
							}
							// AnimateNPC(n, 458, 527, n\CurrSpeed*20)
							RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider), 0.0f);
						} else if (bbEq(n->State, 2.0f)) {
							if (n->PrevState == 0) {
								AnimateNPC(n, 2.0f, 74.0f, 0.2f);
							} else {
								AnimateNPC(n, 75.0f, 124.0f, 0.2f);
							}
							// AnimateNPC(n, 229, 299, 0.2)
							RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider), 0.0f);
						}

						if (n->State2 > 0.0f) {
							if (dist < 4.0f) n->State2 -= FPSfactor * 4.0f;
							n->State2 -= FPSfactor;
						} else {
							n->Path[0] = nullptr;
							n->Idle = 1.0f;
							n->State2 = 0.0f;
						}

					}

				}

				n->DropSpeed = 0.0f;
				ResetEntity(n->Collider);
				// [End Block]
				break;
			}
			case NPCtype372: { // ------------------------------------------------------------------------------------------------------------------
				// [Block]
				RN = PlayerRoom->RoomTemplate->Name;
				if (RN != "pocketdimension" && RN != "dimension1499") {
					if (bbInt(n->Idle)) {
						HideEntity(n->obj);
						if (Rand(50) == 1 && (BlinkTimer < -5.0f && BlinkTimer > -15.0f)) {
							ShowEntity(n->obj);
							angle = EntityYaw(Collider) + Rnd(-90.0f, 90.0f);

							dist = Rnd(1.5f, 2.0f);
							PositionEntity(n->Collider, EntityX(Collider) - Sin(angle) * dist, EntityY(Collider) + 0.2f, EntityZ(Collider) + Cos(angle) * dist); // forward is (-Sin(yaw), Cos(yaw))
							n->Idle = 0.0f;
							n->State = float(Rand(20, 60));

							if (Rand(300) == 1) {
								float tmp22 = Rnd(0.0f, 0.2f);
								PlaySound2(RustleSFX(Rand(0, 2)), Camera, n->obj, 8.0f, tmp22);
							}
						}
					} else {
						float tmp23 = Rnd(-0.005f, 0.005f);
						PositionEntity(n->obj, EntityX(n->Collider) + Rnd(-0.005f, 0.005f), EntityY(n->Collider) + 0.3f + 0.1f * Sin(float(MilliSecs2() >> 1)), EntityZ(n->Collider) + tmp23);
						RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider), float(MilliSecs2() / 5 % 360));

						AnimateNPC(n, 32.0f, 113.0f, 0.4f);
						// Animate2(n\obj, AnimTime(n\obj), 32, 113, 0.4)

						if (EntityInView(n->obj, Camera)) {
							GiveAchievement(Achv372);

							if (Rand(30) == 1) {
								if (!ChannelPlaying(n->SoundChn)) {
									if (EntityVisible(Camera, n->obj)) {
										n->SoundChn = PlaySound2(RustleSFX(Rand(0, 2)), Camera, n->obj, 8.0f, 0.3f);
									}
								}
							}

							temp = CreatePivot();
							PositionEntity(temp, EntityX(Collider), EntityY(Collider), EntityZ(Collider));
							PointEntity(temp, n->Collider);

							angle = WrapAngle(EntityYaw(Collider) - EntityYaw(temp));
							if (angle < 180.0f) {
								RotateEntity(n->Collider, 0.0f, EntityYaw(Collider) - 80.0f, 0.0f);
							} else {
								RotateEntity(n->Collider, 0.0f, EntityYaw(Collider) + 80.0f, 0.0f);
							}
							FreeEntity(temp);

							MoveEntity(n->Collider, 0.0f, 0.0f, 0.03f * FPSfactor);

							n->State -= FPSfactor;
						}
						n->State -= FPSfactor / 80.0f;
						if (n->State <= 0.0f) n->Idle = 1.0f;
					}

				}

				n->DropSpeed = 0.0f;
				ResetEntity(n->Collider);
				// [End Block]
				break;
			}
			case NPCtypeApache: { // ------------------------------------------------------------------------------------------------------------------
				// [Block]
				dist = EntityDistance(Collider, n->Collider);
				if (dist < 60.0f) {
					if (PlayerRoom->RoomTemplate->Name == "exit1") {
						dist2 = Max(Min(EntityDistance(n->Collider, PlayerRoom->Objects[3]) / (8000.0f * RoomScale), 1.0f), 0.0f);
					} else {
						dist2 = 1.0f;
					}

					n->SoundChn = LoopSound2(ApacheSFX, n->SoundChn, Camera, n->Collider, 25.0f, dist2);
				}

				n->DropSpeed = 0.0f;

				if (bbEq(n->State, 0.0f) || bbEq(n->State, 1.0f)) {
					TurnEntity(n->obj2, 0.0f, 20.0f * FPSfactor, 0.0f);
					TurnEntity(n->obj3, 20.0f * FPSfactor, 0.0f, 0.0f);

					if (bbEq(n->State, 1.0f) && !NoTarget) {
						if (bbAbs(EntityX(Collider) - EntityX(n->Collider)) < 30.0f) {
							if (bbAbs(EntityZ(Collider) - EntityZ(n->Collider)) < 30.0f) {
								if (bbAbs(EntityY(Collider) - EntityY(n->Collider)) < 20.0f) {
									if (Rand(20) == 1) {
										if (EntityVisible(Collider, n->Collider)) {
											n->State = 2.0f;
											PlaySound2(AlarmSFX(2), Camera, n->Collider, 50.0f, 1.0f);
										}
									}
								}
							}
						}
					}
				} else if (bbEq(n->State, 2.0f) || bbEq(n->State, 3.0f)) { // player located -> attack

					if (bbEq(n->State, 2.0f)) {
						target = Collider;
					} else if (bbEq(n->State, 3.0f)) {
						target = CreatePivot();
						PositionEntity(target, n->EnemyX, n->EnemyY, n->EnemyZ, 1);
					}

					if (NoTarget & int(bbEq(n->State, 2.0f))) n->State = 1.0f;

					TurnEntity(n->obj2, 0.0f, 20.0f * FPSfactor, 0.0f);
					TurnEntity(n->obj3, 20.0f * FPSfactor, 0.0f, 0.0f);

					if (bbAbs(EntityX(target) - EntityX(n->Collider)) < 55.0f) {
						if (bbAbs(EntityZ(target) - EntityZ(n->Collider)) < 55.0f) {
							if (bbAbs(EntityY(target) - EntityY(n->Collider)) < 20.0f) {
								PointEntity(n->obj, target);
								RotateEntity(n->Collider, CurveAngle(Min(WrapAngle(EntityPitch(n->obj)), 40.0f), EntityPitch(n->Collider), 40.0f), CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 90.0f), EntityRoll(n->Collider), 1);
								PositionEntity(n->Collider, EntityX(n->Collider), CurveValue(EntityY(target) + 8.0f, EntityY(n->Collider), 70.0f), EntityZ(n->Collider));

								dist = Distance(EntityX(target), EntityZ(target), EntityX(n->Collider), EntityZ(n->Collider));

								n->CurrSpeed = CurveValue(Min(dist - 6.5f, 6.5f) * 0.008f, n->CurrSpeed, 50.0f);

								// If Distance(EntityX(Collider),EntityZ(Collider),EntityX(n\collider),EntityZ(n\collider)) > 6.5 Then
								//	n\currspeed = CurveValue(0.08,n\currspeed,50.0)
								// Else
								//	n\currspeed = CurveValue(0.0,n\currspeed,30.0)
								// EndIf
								MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

								if (bbEq(n->PathTimer, 0.0f)) {
									n->PathStatus = EntityVisible(n->Collider, target);
									n->PathTimer = float(Rand(100, 200));
								} else {
									n->PathTimer = Min(n->PathTimer - FPSfactor, 0.0f);
								}

								if (n->PathStatus == 1) { // player visible
									RotateEntity(n->Collider, EntityPitch(n->Collider), EntityYaw(n->Collider), CurveAngle(0.0f, EntityRoll(n->Collider), 40.0f), 1);

									if (n->Reload <= 0.0f) {
										if (dist < 20.0f) {
											pvt = CreatePivot();

											PositionEntity(pvt, EntityX(n->Collider), EntityY(n->Collider), EntityZ(n->Collider));
											RotateEntity(pvt, EntityPitch(n->Collider), EntityYaw(n->Collider), EntityRoll(n->Collider));
											MoveEntity(pvt, 0.0f, 8.87f * (0.21f / 9.0f), 8.87f * (1.7f / 9.0f)); // 2.3
											PointEntity(pvt, target);

											if (WrapAngle(EntityYaw(pvt) - EntityYaw(n->Collider)) < 10.0f) { // BUG?: one-sided: fires only when the target is 0-10 degrees to one side (a +-10 cone would also need > 350). Kept: fixing it makes the Apache at the gates much deadlier.
												PlaySound2(Gunshot2SFX, Camera, n->Collider, 20.0f);

												if (PlayerRoom->RoomTemplate->Name == "exit1") {
													DeathMSG = Chr(34) + "CH-2 to control. Shot down a runaway Class D at Gate B." + Chr(34);
												} else {
													DeathMSG = Chr(34) + "CH-2 to control. Shot down a runaway Class D at Gate A." + Chr(34);
												}

												Shoot(EntityX(pvt), EntityY(pvt), EntityZ(pvt), 10.0f / dist * (1.0f / dist) * float(bbEq(n->State, 2.0f)), bbEq(n->State, 2.0f));

												n->Reload = 5.0f;
											}

											FreeEntity(pvt);
										}
									}
								} else {
									RotateEntity(n->Collider, EntityPitch(n->Collider), EntityYaw(n->Collider), CurveAngle(-20.0f, EntityRoll(n->Collider), 40.0f), 1);
								}
								MoveEntity(n->Collider, -EntityRoll(n->Collider) * 0.002f, 0.0f, 0.0f);

								n->Reload -= FPSfactor;

							}
						}
					}

					if (bbEq(n->State, 3.0f)) FreeEntity(target);
				} else if (bbEq(n->State, 4.0f)) { // crash
					if (n->State2 < 300.0f) {
						TurnEntity(n->obj2, 0.0f, 20.0f * FPSfactor, 0.0f);
						TurnEntity(n->obj3, 20.0f * FPSfactor, 0.0f, 0.0f);

						TurnEntity(n->Collider, 0.0f, -FPSfactor * 7.0f, 0.0f); // Sin(MilliSecs2()/40)*FPSfactor
						n->State2 += FPSfactor * 0.3f;

						target = CreatePivot();
						PositionEntity(target, n->EnemyX, n->EnemyY, n->EnemyZ, 1);

						PointEntity(n->obj, target);
						MoveEntity(n->obj, 0.0f, 0.0f, FPSfactor * 0.001f * n->State2);
						PositionEntity(n->Collider, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));

						if (EntityDistance(n->obj, target) < 0.3f) {
							// If TempSound2 <> 0 Then FreeSound_Strict TempSound2 : TempSound2 = 0
							// TempSound2 = LoadSound_Strict("SFX\Character\Apache\Crash"+Rand(1,2)+".ogg")
							CameraShake = Max(CameraShake, 3.0f);
							// PlaySound_Strict TempSound2
							PlaySound_Strict(LoadTempSound("SFX\\Character\\Apache\\Crash" + bbStr(Rand(1, 2)) + ".ogg"));
							n->State = 5.0f;
						}

						FreeEntity(target);
					}
				}

				PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider), EntityZ(n->Collider));
				RotateEntity(n->obj, EntityPitch(n->Collider), EntityYaw(n->Collider), EntityRoll(n->Collider), 1);
				// [End Block]
				break;
			}
			case NPCtypeTentacle: {
				// [Block]
				dist = EntityDistance(n->Collider, Collider);

				if (dist < HideDistance) {
					if (bbEq(n->State, 0.0f)) { // spawn

						if (n->Frame > 283.0f) {
							HeartBeatVolume = Max(CurveValue(1.0f, HeartBeatVolume, 50.0f), HeartBeatVolume);
							HeartBeatRate = Max(CurveValue(130.0f, HeartBeatRate, 100.0f), HeartBeatRate);

							PointEntity(n->obj, Collider);
							RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 25.0f), 0.0f);

							AnimateNPC(n, 283.0f, 389.0f, 0.3f, 0);
							// Animate2(n\obj, AnimTime(n\obj), 283, 389, 0.3, False)

							if (n->Frame > 388.0f) {
								n->State = 1.0f;
								FreeSound_Strict(n->Sound2);
								n->Sound2 = 0;
							}
						} else {
							if (dist < 2.5f) {
								SetNPCFrame(n, 284.0f);
								n->Sound2 = LoadSound_Strict("SFX\\Room\\035Chamber\\TentacleSpawn.ogg");
								PlaySound_Strict(n->Sound2);
							}
						}
						// spawn 283,389
						// attack 2, 32
						// idle 33, 174
					} else if (bbEq(n->State, 1.0f)) { // idle
						if (n->Sound2 == 0) {
							FreeSound_Strict(n->Sound2);
							n->Sound2 = 0;
							n->Sound2 = LoadSound_Strict("SFX\\Room\\035Chamber\\TentacleIdle.ogg");
						}
						n->SoundChn2 = LoopSound2(n->Sound2, n->SoundChn2, Camera, n->Collider);

						if (dist < 1.8f) {
							if (bbAbs(DeltaYaw(n->Collider, Collider)) < 20.0f) {
								n->State = 2.0f;
								if (n->Sound != 0) {
									FreeSound_Strict(n->Sound);
									n->Sound = 0;
								}
								// If n\Sound2<>0 Then FreeSound_Strict n\Sound2 : n\Sound2 = 0
							}
						}

						PointEntity(n->obj, Collider);
						RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 25.0f), 0.0f);

						AnimateNPC(n, 33.0f, 174.0f, 0.3f, 1);
						// Animate2(n\obj, AnimTime(n\obj), 33, 174, 0.3, True)
					} else if (bbEq(n->State, 2.0f)) {
						// finish the idle animation before playing the attack animation
						if (n->Frame > 33.0f && n->Frame < 174.0f) {
							AnimateNPC(n, 33.0f, 174.0f, 2.0f, 0);
							// Animate2(n\obj, AnimTime(n\obj), 33, 174, 2.0, False)
						} else {
							PointEntity(n->obj, Collider);
							RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 10.0f), 0.0f);

							if (n->Frame > 33.0f) {
								// SetAnimTime(n\obj,2)
								if (n->Sound2 != 0) {
									FreeSound_Strict(n->Sound2);
									n->Sound2 = 0;
								}
								n->Frame = 2.0f;
								n->Sound = LoadSound_Strict("SFX\\Room\\035Chamber\\TentacleAttack" + bbStr(Rand(1, 2)) + ".ogg");
								PlaySound_Strict(n->Sound);
							}
							AnimateNPC(n, 2.0f, 32.0f, 0.3f, 0);
							// Animate2(n\obj, AnimTime(n\obj), 2, 32, 0.3, False)

							if (n->Frame >= 5.0f && n->Frame < 6.0f) {
								if (dist < 1.8f) {
									if (bbAbs(DeltaYaw(n->Collider, Collider)) < 20.0f) {
										if (WearingHazmat) {
											Injuries += Rnd(0.5f);
											PlaySound_Strict(LoadTempSound("SFX\\General\\BodyFall.ogg"));
										} else {
											BlurTimer = 100.0f;
											Injuries += Rnd(1.0f, 1.5f);
											PlaySound_Strict(DamageSFX(Rand(2, 3)));

											if (Injuries > 3.0f) {
												if (PlayerRoom->RoomTemplate->Name == "room2offices") {
													DeathMSG = Chr(34) + "One large and highly active tentacle-like appendage seems ";
													DeathMSG += "to have grown outside the dead body of a scientist within office area [REDACTED]. Its level of aggression is ";
													DeathMSG += "unlike anything we've seen before - it looks like it has ";
													DeathMSG = DeathMSG + "beaten some unfortunate Class D to death at some point during the breach." + Chr(34);
												} else {
													DeathMSG = Chr(34) + "We will need more than the regular cleaning team to take care of this. ";
													DeathMSG += "Two large and highly active tentacle-like appendages seem ";
													DeathMSG += "to have formed inside the chamber. Their level of aggression is ";
													DeathMSG += "unlike anything we've seen before - it looks like they have ";
													DeathMSG = DeathMSG + "beaten some unfortunate Class D to death at some point during the breach." + Chr(34);
												}
												Kill();
											}
										}

									}
								}

								n->Frame = 6.0f;
								// SetAnimTime(n\obj, 6)
							} else if (bbEq(n->Frame, 32.0f)) {
								n->State = 1.0f;
								n->Frame = 173.0f;
								// SetAnimTime(n\obj, 173)
							}
						}

					}

				}

				PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider), EntityZ(n->Collider));
				RotateEntity(n->obj, EntityPitch(n->Collider) - 90.0f, EntityYaw(n->Collider) - 180.0f, EntityRoll(n->Collider), 1);

				n->DropSpeed = 0.0f;

				ResetEntity(n->Collider);
				// [End Block]
				break;
			}
			case NPCtype860: {
				// [Block]
				if (PlayerRoom->RoomTemplate->Name == "room860") {
					bbRef<Forest> fr = PlayerRoom->fr; // Object.Forest(e\room\Objects[1])

					dist = EntityDistance(Collider, n->Collider);

					if (ForestNPC != 0) {
						if (bbEq(ForestNPCData[2], 1.0f)) {
							ShowEntity(ForestNPC);
							if (bbNe(n->State, 1.0f)) {
								if ((BlinkTimer < -8.0f && BlinkTimer > -12.0f) | !EntityInView(ForestNPC, Camera)) {
									ForestNPCData[2] = 0.0f;
									HideEntity(ForestNPC);
								}
							}
						} else {
							HideEntity(ForestNPC);
						}
					}

					if (bbEq(n->State, 0.0f)) { // idle (hidden)

						HideEntity(n->Collider);
						HideEntity(n->obj);
						HideEntity(n->obj2);

						n->State2 = 0.0f;
						PositionEntity(n->Collider, 0.0f, -100.0f, 0.0f);
					} else if (bbEq(n->State, 1.0f)) { // appears briefly behind the trees
						n->DropSpeed = 0.0f;

						if (EntityY(n->Collider) <= -100.0f) {
							// transform the position of the player to the local coordinates of the forest
							TFormPoint(EntityX(Collider), EntityY(Collider), EntityZ(Collider), 0, fr->Forest_Pivot);

							// calculate the indices of the forest cell the player is in
							x = Floor((TFormedX() + 6.0f) / 12.0f);
							z = Floor((TFormedZ() + 6.0f) / 12.0f);

							// step through nearby cells
							for (x2 = bbInt(Max(x - 1.0f, 1.0f)); x2 <= bbInt(Min(x + 1.0f, float(gridsize))); x2 += 2) {
								for (z2 = bbInt(Max(z - 1.0f, 1.0f)); z2 <= bbInt(Min(z + 1.0f, float(gridsize))); z2 += 2) {
									// choose an empty cell (not on the path)
									if (fr->grid[z2 * gridsize + x2] == 0) {
										// spawn the monster between the empty cell and the cell the player is in
										TFormPoint((float(x2) + x) / 2.0f * 12.0f, 0.0f, (float(z2) + z) / 2.0f * 12.0f, fr->Forest_Pivot, 0);
										// placed before the test, so that it checks the candidate spot, not the parked collider
										PositionEntity(n->Collider, TFormedX(), EntityY(fr->Forest_Pivot, 1) + 2.3f, TFormedZ());

										// in view -> nope, keep searching for a more suitable cell
										if (EntityInView(n->Collider, Camera)) {
											PositionEntity(n->Collider, 0.0f, -110.0f, 0.0f);
											DebugLog("spawned monster in view -> hide");
										} else { // not in view -> all good
											DebugLog("spawned monster successfully");

											x2 = gridsize;
											break;
										}
									}
								}
							}

							if (EntityY(n->Collider) > -100.0f) {
								PlaySound2(Step2SFX(Rand(3, 5)), Camera, n->Collider, 15.0f, 0.5f);

								if (bbNe(ForestNPCData[2], 1.0f)) ForestNPCData[2] = 0.0f;

								switch (Rand(3)) {
									case 1: {
										PointEntity(n->Collider, Collider);
										n->Frame = 2.0f;
										// SetAnimTime(n\obj, 2)
										break;
									}
									case 2: {
										PointEntity(n->Collider, Collider);
										n->Frame = 201.0f;
										// SetAnimTime(n\obj, 201)
										break;
									}
									case 3: {
										PointEntity(n->Collider, Collider);
										TurnEntity(n->Collider, 0.0f, 90.0f, 0.0f);
										n->Frame = 299.0f;
										// SetAnimTime(n\obj, 299)
										break;
									}
								}

								n->State2 = 0.0f;
							}
						} else {
							ShowEntity(n->obj);
							ShowEntity(n->Collider);

							PositionEntity(n->Collider, EntityX(n->Collider), EntityY(fr->Forest_Pivot, 1) + 2.3f, EntityZ(n->Collider));

							// [TODO]
							if (ForestNPC != 0) {
								if (bbEq(ForestNPCData[2], 0.0f)) {
									int docchance = 0;
									int docamount = 0;
									for (i = 0; i <= MaxItemAmount - 1; i++) {
										if (Inventory(i) != nullptr) {
											std::string docname = Inventory(i)->itemtemplate->name;
											if (docname == "Log #1" || docname == "Log #2" || docname == "Log #3") {
												// 860,850,830,800
												docamount++;
												docchance += 10 * docamount;
											}
										}
									}

									if (Rand(1, 860 - docchance) == 1) {
										ShowEntity(ForestNPC);
										ForestNPCData[2] = 1.0f;
										if (Rand(2) == 1) {
											ForestNPCData[0] = 0.0f;
										} else {
											ForestNPCData[0] = 2.0f;
										}
										ForestNPCData[1] = 0.0f;
										PositionEntity(ForestNPC, EntityX(n->Collider), EntityY(n->Collider) + 0.5f, EntityZ(n->Collider));
										RotateEntity(ForestNPC, 0.0f, EntityYaw(n->Collider), 0.0f);
										MoveEntity(ForestNPC, 0.75f, 0.0f, 0.0f);
										RotateEntity(ForestNPC, 0.0f, 0.0f, 0.0f);
										EntityTexture(ForestNPC, ForestNPCTex, bbInt(ForestNPCData[0]));
									} else {
										ForestNPCData[2] = 2.0f;
									}
								} else if (bbEq(ForestNPCData[2], 1.0f)) {
									if (bbEq(ForestNPCData[1], 0.0f)) {
										if (Rand(200) == 1) {
											ForestNPCData[1] = FPSfactor;
											EntityTexture(ForestNPC, ForestNPCTex, bbInt(ForestNPCData[0] + 1.0f));
										}
									} else if (ForestNPCData[1] > 0.0f && ForestNPCData[1] < 5.0f) {
										ForestNPCData[1] = Min(ForestNPCData[1] + FPSfactor, 5.0f);
									} else {
										ForestNPCData[1] = 0.0f;
										EntityTexture(ForestNPC, ForestNPCTex, bbInt(ForestNPCData[0]));
									}
								}
							}

							if (bbEq(n->State2, 0.0f)) { // don't start moving until the player is looking
								if (EntityInView(n->Collider, Camera)) {
									n->State2 = 1.0f;
									if (Rand(8) == 1) {
										PlaySound2(LoadTempSound("SFX\\SCP\\860\\Cancer" + bbStr(Rand(0, 2)) + ".ogg"), Camera, n->Collider, 20.0f);
									}
								}
							} else {
								if (n->Frame <= 199.0f) {
									AnimateNPC(n, 2.0f, 199.0f, 0.5f, 0);
									if (bbEq(n->Frame, 199.0f)) {
										n->Frame = 298.0f;
										PlaySound2(Step2SFX(Rand(3, 5)), Camera, n->Collider, 15.0f);
									}
								} else if (n->Frame <= 297.0f) {
									PointEntity(n->Collider, Collider);

									AnimateNPC(n, 200.0f, 297.0f, 0.5f, 0);
									if (bbEq(n->Frame, 297.0f)) {
										n->Frame = 298.0f;
										PlaySound2(Step2SFX(Rand(3, 5)), Camera, n->Collider, 15.0f);
									}
								} else {
									angle = CurveAngle(point_direction(EntityX(n->Collider), EntityZ(n->Collider), EntityX(Collider), EntityZ(Collider)), EntityYaw(n->Collider) + 90.0f, 20.0f);

									RotateEntity(n->Collider, 0.0f, angle - 90.0f, 0.0f, 1);

									AnimateNPC(n, 298.0f, 316.0f, n->CurrSpeed * 10.0f);

									// Animate2(n\obj, AnimTime(n\obj), 298, 316, n\CurrSpeed*10)

									n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 10.0f);
									MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

									if (dist > 15.0f) {
										PositionEntity(n->Collider, 0.0f, -110.0f, 0.0f);
										n->State = 0.0f;
										n->State2 = 0.0f;
									}
								}
							}

						}

						ResetEntity(n->Collider);
					} else if (bbEq(n->State, 2.0f)) { // appears on the path and starts to walk towards the player
						ShowEntity(n->obj);
						ShowEntity(n->Collider);

						prevFrame = n->Frame;

						if (EntityY(n->Collider) <= -100.0f) {
							// transform the position of the player to the local coordinates of the forest
							TFormPoint(EntityX(Collider), EntityY(Collider), EntityZ(Collider), 0, fr->Forest_Pivot);

							// calculate the indices of the forest cell the player is in
							x = Floor((TFormedX() + 6.0f) / 12.0f);
							z = Floor((TFormedZ() + 6.0f) / 12.0f);

							for (x2 = bbInt(Max(x - 1.0f, 1.0f)); x2 <= bbInt(Min(x + 1.0f, float(gridsize))); x2++) {
								for (z2 = bbInt(Max(z - 1.0f, 1.0f)); z2 <= bbInt(Min(z + 1.0f, float(gridsize))); z2++) {
									// find a nearby cell that's on the path and NOT the cell the player is in
									if (fr->grid[z2 * gridsize + x2] > 0 && (bbNe(double(x2), x) || bbNe(double(z2), z)) && (bbEq(double(x2), x) || bbEq(double(z2), z))) {
										// transform the position of the cell back to world coordinates
										TFormPoint(float(x2) * 12.0f, 0.0f, float(z2) * 12.0f, fr->Forest_Pivot, 0);

										PositionEntity(n->Collider, TFormedX(), EntityY(fr->Forest_Pivot, 1) + 1.0f, TFormedZ());

										DebugLog(bbStr(TFormedX()) + ", " + bbStr(TFormedZ()));

										if (EntityInView(n->Collider, Camera)) {
											BlinkTimer = -10.0f;
										} else {
											x2 = gridsize;
											break;
										}
									}
								}
							}
						} else {
							int tmp24 = Find860Angle(n, fr);
							angle = CurveAngle(float(tmp24), EntityYaw(n->Collider) + 90.0f, 80.0f);

							RotateEntity(n->Collider, 0.0f, angle - 90.0f, 0.0f, 1);

							n->CurrSpeed = CurveValue(n->Speed * 0.3f, n->CurrSpeed, 50.0f);
							MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

							AnimateNPC(n, 494.0f, 569.0f, n->CurrSpeed * 25.0f);

							if (bbEq(n->State2, 0.0f)) {
								if (dist < 8.0f) {
									if (EntityInView(n->Collider, Camera)) {
										PlaySound_Strict(LoadTempSound("SFX\\SCP\\860\\Chase" + bbStr(Rand(1, 2)) + ".ogg"));

										PlaySound2(LoadTempSound("SFX\\SCP\\860\\Cancer" + bbStr(Rand(0, 2)) + ".ogg"), Camera, n->Collider);
										n->State2 = 1.0f;
									}
								}
							}

							if (CurrSpeed > 0.03f) { // the player is running
								n->State3 += FPSfactor;
								if (Rnd(5000.0f) < n->State3) {
									temp = 1;
									if (n->SoundChn != 0) {
										if (ChannelPlaying(n->SoundChn)) temp = 0;
									}
									if (temp) {
										n->SoundChn = PlaySound2(LoadTempSound("SFX\\SCP\\860\\Cancer" + bbStr(Rand(0, 2)) + ".ogg"), Camera, n->Collider);
									}
								}
							} else {
								n->State3 = Max(n->State3 - FPSfactor, 0.0f);
							}

							if ((dist < 4.5f) | (n->State3 > Rnd(200.0f, 250.0f))) {
								n->SoundChn = PlaySound2(LoadTempSound("SFX\\SCP\\860\\Cancer" + bbStr(Rand(3, 5)) + ".ogg"), Camera, n->Collider);
								n->State = 3.0f;
							}

							if (dist > 20.0f) {
								n->State = 0.0f;
								n->State2 = 0.0f;
								PositionEntity(n->Collider, 0.0f, -110.0f, 0.0f);
							}
						}

						// 535, 568
						if ((prevFrame < 533.0f && n->Frame >= 533.0f) || n->Frame < prevFrame) { // or the walk loop wrapped to 494
							PlaySound2(Step2SFX(Rand(3, 5)), Camera, n->Collider, 15.0f, 0.6f);
						}

					} else if (bbEq(n->State, 3.0f)) { // runs towards the player and attacks
						ShowEntity(n->obj);
						ShowEntity(n->Collider);

						prevFrame = n->Frame;

						int tmp25 = Find860Angle(n, fr);
						angle = CurveAngle(float(tmp25), EntityYaw(n->Collider) + 90.0f, 40.0f);

						RotateEntity(n->Collider, 0.0f, angle - 90.0f, 0.0f, 1);

						if (n->Sound == 0) n->Sound = LoadSound_Strict("SFX\\General\\Slash1.ogg");
						if (n->Sound2 == 0) n->Sound2 = LoadSound_Strict("SFX\\General\\Slash2.ogg");

						// if close enough to attack OR already attacking, play the attack anim
						if (dist < 1.1f || (n->Frame > 451.0f && n->Frame < 493.0f) || KillTimer < 0.0f) {
							DeathMSG = "";

							n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 5.0f);

							AnimateNPC(n, 451.0f, 493.0f, 0.5f, 0);

							// Animate2(n\obj, AnimTime(n\obj), 451,493, 0.5, False)
							if (prevFrame < 461.0f && n->Frame >= 461.0f) {
								if (KillTimer >= 0.0f) {
									Kill();
									KillAnim = 0;
								}
								PlaySound_Strict(n->Sound);
							}
							if (prevFrame < 476.0f && n->Frame >= 476.0f) PlaySound_Strict(n->Sound2);
							if (prevFrame < 486.0f && n->Frame >= 486.0f) PlaySound_Strict(n->Sound2);
						} else {
							n->CurrSpeed = CurveValue(n->Speed * 0.8f, n->CurrSpeed, 10.0f);

							AnimateNPC(n, 298.0f, 316.0f, n->CurrSpeed * 10.0f);
							// Animate2(n\obj, AnimTime(n\obj), 298, 316, n\CurrSpeed*10)

							if (prevFrame < 307.0f && n->Frame >= 307.0f) {
								PlaySound2(Step2SFX(Rand(3, 5)), Camera, n->Collider, 10.0f);
							}
						}

						MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);
					}

					if (bbNe(n->State, 0.0f)) {
						RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider), 0.0f, 1);

						PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.1f, EntityZ(n->Collider));
						RotateEntity(n->obj, EntityPitch(n->Collider) - 90.0f, EntityYaw(n->Collider), EntityRoll(n->Collider), 1);

						if (dist > 8.0f) {
							ShowEntity(n->obj2);
							EntityAlpha(n->obj2, Min(dist - 8.0f, 1.0f));

							PositionEntity(n->obj2, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));
							RotateEntity(n->obj2, 0.0f, EntityYaw(n->Collider) - 180.0f, 0.0f);
							MoveEntity(n->obj2, 0.0f, 30.0f * 0.025f, -33.0f * 0.025f);

							// render distance is set to 8.5 inside the forest,
							// so we need to cheat a bit to make the eyes visible if they're further than that
							pvt = CreatePivot();
							PositionEntity(pvt, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
							PointEntity(pvt, n->obj2);
							MoveEntity(pvt, 0.0f, 0.0f, 8.0f);
							PositionEntity(n->obj2, EntityX(pvt), EntityY(pvt), EntityZ(pvt));
							FreeEntity(pvt);
						} else {
							HideEntity(n->obj2);
						}
					}
				}
				// [End Block]
				break;
			}
			case NPCtype939: {
				// [Block]

				if (PlayerRoom->RoomTemplate->Name != "room3storage") {
					n->State = 66.0f;
				}

				// state is set to 66 in the room3storage-event if player isn't inside the room
				if (n->State < 66.0f) {
					if (bbEq(n->State, 0.0f)) {
						AnimateNPC(n, 290.0f, 405.0f, 0.1f);

						// Animate2(n\obj,AnimTime(n\obj),290,405,0.1)
					} else if (bbEq(n->State, 1.0f)) {
						if (n->Frame >= 644.0f && n->Frame < 683.0f) { // finish the walking animation
							// n\CurrSpeed = CurveValue(n\Speed*0.2, n\CurrSpeed, 10.0)
							n->CurrSpeed = CurveValue(n->Speed * 0.05f, n->CurrSpeed, 10.0f);
							AnimateNPC(n, 644.0f, 683.0f, 28.0f * n->CurrSpeed * 4.0f, 0);
							if (n->Frame >= 682.0f) n->Frame = 175.0f;

							// Animate2(n\obj,AnimTime(n\obj),644,683,28*n\CurrSpeed,False)
							// If AnimTime(n\obj)=683 Then SetAnimTime(n\obj,175)
						} else {
							n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 5.0f);
							AnimateNPC(n, 175.0f, 297.0f, 0.22f, 0);
							if (n->Frame >= 296.0f) n->State = 2.0f;

							// Animate2(n\obj,AnimTime(n\obj),175,297,0.22,False)
							// If AnimTime(n\obj)=297 Then n\State = 2
						}

						n->LastSeen = 0;
						n->SeenTimer = 0.0f;

						MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

					} else if (bbEq(n->State, 2.0f)) {
						n->State2 = Max(n->State2, float(n->PrevState - 3));

						dist = EntityDistance(n->Collider, PlayerRoom->Objects[bbInt(n->State2)]);

						n->CurrSpeed = CurveValue(n->Speed * 0.3f * Min(dist, 1.0f), n->CurrSpeed, 10.0f);
						MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

						prevFrame = n->Frame;
						AnimateNPC(n, 644.0f, 683.0f, 28.0f * n->CurrSpeed); // walk

						// prevFrame = AnimTime(n\obj)
						// Animate2(n\obj,AnimTime(n\obj),644,683,28*n\CurrSpeed) ;walk

						if ((prevFrame < 664.0f && n->Frame >= 664.0f) || (prevFrame > 673.0f && n->Frame < 654.0f)) {
							PlaySound2(StepSFX(4, 0, Rand(0, 3)), Camera, n->Collider, 12.0f);
							if (Rand(10) == 1) {
								temp = 0;
								if (n->SoundChn == 0) {
									temp = 1;
								} else if (!ChannelPlaying(n->SoundChn)) {
									temp = 1;
								}
								if (temp) {
									if (n->Sound != 0) {
										FreeSound_Strict(n->Sound);
										n->Sound = 0;
									}
									n->Sound = LoadSound_Strict("SFX\\SCP\\939\\" + bbStr(n->ID % 3) + "Lure" + bbStr(Rand(1, 10)) + ".ogg");
									n->SoundChn = PlaySound2(n->Sound, Camera, n->Collider);
								}
							}
						}

						PointEntity(n->obj, PlayerRoom->Objects[bbInt(n->State2)]);
						RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);

						if (dist < 0.4f) {
							n->State2 += 1.0f;
							if (n->State2 > double(n->PrevState)) n->State2 = float(n->PrevState - 3);
							n->State = 1.0f;
						}

					} else if (bbEq(n->State, 3.0f)) {
						// The 70-tick countdown runs in the float SeenTimer: the int LastSeen (kept for saves) stalled
						// when FPSfactor < 0.5, above 140 FPS.
						const bool seenNow = EntityVisible(Collider, n->Collider) != 0;
						if (seenNow) {
							if (n->Sound2 == 0) n->Sound2 = LoadSound_Strict("SFX\\General\\Slash1.ogg");

							n->EnemyX = EntityX(Collider);
							n->EnemyZ = EntityZ(Collider);
							n->LastSeen = 10 * 7;
							n->SeenTimer = 70.0f;
						}

						if (n->SeenTimer > 0.0f && !NoTarget) {
							prevFrame = n->Frame;

							if (n->Frame >= 18.0f && n->Frame < 68.0f) {
								n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 5.0f);
								AnimateNPC(n, 18.0f, 68.0f, 0.5f, 1);
								// Animate2(n\obj,AnimTime(n\obj),18,68,0.5,True)

								// hasn't hit
								temp = 0;

								if (prevFrame < 24.0f && n->Frame >= 24.0f) {
									temp = 1;
								} else if (prevFrame < 57.0f && n->Frame >= 57.0f) {
									temp = 1;
								}

								if (temp) {
									if (Distance(n->EnemyX, n->EnemyZ, EntityX(n->Collider), EntityZ(n->Collider)) < 1.5f) {
										PlaySound_Strict(n->Sound2);
										Injuries = Injuries + Rnd(1.5f, 2.5f) - float(WearingVest) * 0.5f;
										BlurTimer = 500.0f;
									} else {
										n->Frame = 449.0f;
										// SetAnimTime(n\obj, 449)
									}
								}

								if (Injuries > 4.0f) {
									DeathMSG = Chr(34) + "All four (4) escaped SCP-939 specimens have been captured and recontained successfully. ";
									DeathMSG = DeathMSG + "Three (3) of them made quite a mess at Storage Area 6. A cleaning team has been dispatched." + Chr(34);
									Kill();
									if (!GodMode) n->State = 5.0f;
								}
							} else {
								if (seenNow) {
									n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);

									AnimateNPC(n, 449.0f, 464.0f, 6.0f * n->CurrSpeed); // run
									// Animate2(n\obj,AnimTime(n\obj),449,464,6*n\CurrSpeed) ;run

									if ((prevFrame < 452.0f && n->Frame >= 452.0f) || (prevFrame < 459.0f && n->Frame >= 459.0f)) {
										PlaySound2(StepSFX(1, 1, Rand(0, 7)), Camera, n->Collider, 12.0f);
									}

									if (Distance(n->EnemyX, n->EnemyZ, EntityX(n->Collider), EntityZ(n->Collider)) < 1.1f) { // player is visible
										n->Frame = 18.0f;
										// SetAnimTime(n\obj, 18.0)
									}
								} else {
									n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 5.0f);
									AnimateNPC(n, 175.0f, 297.0f, 5.0f * n->CurrSpeed, 1);
									// Animate2(n\obj,AnimTime(n\obj),175,297,5*n\CurrSpeed,True)
								}

							}

							angle = VectorYaw(n->EnemyX - EntityX(n->Collider), 0.0f, n->EnemyZ - EntityZ(n->Collider));
							RotateEntity(n->Collider, 0.0f, CurveAngle(angle, EntityYaw(n->Collider), 15.0f), 0.0f);

							MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

							n->SeenTimer -= FPSfactor;
							n->LastSeen = bbInt(n->SeenTimer);
						} else {
							n->State = 2.0f;
						}

						// Animate2(n\obj,AnimTime(n\obj),406,437,0.1) ;leap
					} else if (bbEq(n->State, 5.0f)) {
						if (n->Frame < 68.0f) {
							AnimateNPC(n, 18.0f, 68.0f, 0.5f, 0); // finish the attack animation

							// Animate2(n\obj,AnimTime(n\obj),18,68,0.5,False) ;finish the attack animation
						} else {
							AnimateNPC(n, 464.0f, 473.0f, 0.5f, 0); // attack to idle

							// Animate2(n\obj,AnimTime(n\obj),464,473,0.5,False) ;attack to idle
						}

					}

					if (n->State < 3.0f && !NoTarget && !n->IgnorePlayer) {
						dist = EntityDistance(n->Collider, Collider);

						if (dist < 4.0f) dist -= float(EntityVisible(Collider, n->Collider));
						if (PlayerSoundVolume * 1.2f > dist || dist < 1.5f) {
							if (bbEq(n->State3, 0.0f)) {
								if (n->Sound != 0) {
									FreeSound_Strict(n->Sound);
									n->Sound = 0;
								}
								n->Sound = LoadSound_Strict("SFX\\SCP\\939\\" + bbStr(n->ID % 3) + "Attack" + bbStr(Rand(1, 3)) + ".ogg");
								n->SoundChn = PlaySound2(n->Sound, Camera, n->Collider);

								PlaySound_Strict(LoadTempSound("SFX\\SCP\\939\\attack.ogg"));
								n->State3 = 1.0f;
							}

							n->State = 3.0f;
						} else if (PlayerSoundVolume * 1.6f > dist) {
							if (bbNe(n->State, 1.0f) && n->Reload <= 0.0f) {
								if (n->Sound != 0) {
									FreeSound_Strict(n->Sound);
									n->Sound = 0;
								}
								n->Sound = LoadSound_Strict("SFX\\SCP\\939\\" + bbStr(n->ID % 3) + "Alert" + bbStr(Rand(1, 3)) + ".ogg");
								n->SoundChn = PlaySound2(n->Sound, Camera, n->Collider);

								n->Frame = 175.0f;
								n->Reload = 210.0f;
								// SetAnimTime(n\obj, 175)
							}

							n->State = 1.0f;

						}

						n->Reload -= FPSfactor;

					}

					RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider), 0.0f, 1);

					PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.28f, EntityZ(n->Collider));
					RotateEntity(n->obj, EntityPitch(n->Collider) - 90.0f, EntityYaw(n->Collider), EntityRoll(n->Collider), 1);
				}
				// [End Block]
				break;
			}
			case NPCtype066: {
				// [Block]
				dist = Distance(EntityX(Collider), EntityZ(Collider), EntityX(n->Collider), EntityZ(n->Collider));

				if (bbEq(n->State, 0.0f)) {
					// idle: moves around randomly from waypoint to another if the player is far enough
					// starts staring at the player when the player is close enough

					if (dist > 20.0f) {
						AnimateNPC(n, 451.0f, 612.0f, 0.2f, 1);
						// Animate2(n\obj, AnimTime(n\obj), 451, 612, 0.2, True)

						if (n->State2 < double(MilliSecs2())) {
							for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
								if (w->door == nullptr) {
									if (bbAbs(EntityX(w->obj, 1) - EntityX(n->Collider)) < 4.0f) {
										if (bbAbs(EntityZ(w->obj, 1) - EntityZ(n->Collider)) < 4.0f) {
											PositionEntity(n->Collider, EntityX(w->obj, 1), EntityY(w->obj, 1) + 0.3f, EntityZ(w->obj, 1));
											ResetEntity(n->Collider);
											break;
										}
									}
								}
							}
							n->State2 = float(MilliSecs2() + 5000);
						}
					} else if (dist < 8.0f) {
						n->LastDist = Rnd(1.0f, 2.5f);
						n->State = 1.0f;
						n->State2 = 0.0f; // State 0 keeps a MilliSecs2 deadline here; States 2 and 3 count ticks in it
					}
				} else if (bbEq(n->State, 1.0f)) { // staring at the player

					if (n->Frame < 451.0f) {
						angle = WrapAngle(CurveAngle(DeltaYaw(n->Collider, Collider) - 180.0f, (AnimTime(n->obj) - 2.0f) / 1.2445f, 15.0f));
						// 0->360 = 2->450
						SetNPCFrame(n, angle * 1.2445f + 2.0f);

						// SetAnimTime(n\obj, angle*1.2445+2.0)
					} else {
						AnimateNPC(n, 636.0f, 646.0f, 0.4f, 0);
						if (bbEq(n->Frame, 646.0f)) SetNPCFrame(n, 2.0f);
						// Animate2(n\obj, AnimTime(n\obj), 636, 646, 0.4, False)
						// If AnimTime(n\obj)=646 Then SetAnimTime (n\obj, 2)
					}
					dist = Distance(EntityX(Collider), EntityZ(Collider), EntityX(n->Collider), EntityZ(n->Collider));

					if (Rand(700) == 1) PlaySound2(LoadTempSound("SFX\\SCP\\066\\Eric" + bbStr(Rand(1, 3)) + ".ogg"), Camera, n->Collider, 8.0f);

					if (dist < 1.0f + n->LastDist) n->State = float(Rand(2, 3));
				} else if (bbEq(n->State, 2.0f)) { // roll towards the player and make a sound, and then escape
					if (n->Frame < 647.0f) {
						angle = CurveAngle(0.0f, (AnimTime(n->obj) - 2.0f) / 1.2445f, 5.0f);

						if (angle < 5.0f || angle > 355.0f) {
							SetNPCFrame(n, 647.0f);
						} else {
							SetNPCFrame(n, angle * 1.2445f + 2.0f);
						}
						// SetAnimTime(n\obj, angle*1.2445+2.0)
						// If angle < 5 Or angle > 355 Then SetAnimTime(n\obj, 647)
					} else {
						if (bbEq(n->Frame, 683.0f)) {
							if (bbEq(n->State2, 0.0f)) {
								if (Rand(2) == 1) {
									PlaySound2(LoadTempSound("SFX\\SCP\\066\\Eric" + bbStr(Rand(1, 3)) + ".ogg"), Camera, n->Collider, 8.0f);
								} else {
									PlaySound2(LoadTempSound("SFX\\SCP\\066\\Notes" + bbStr(Rand(1, 6)) + ".ogg"), Camera, n->Collider, 8.0f);
								}

								switch (Rand(1, 6)) {
									case 1: {
										if (n->Sound2 == 0) n->Sound2 = LoadSound_Strict("SFX\\SCP\\066\\Beethoven.ogg");
										n->SoundChn2 = PlaySound2(n->Sound2, Camera, n->Collider);
										DeafTimer = float(70 * (45 + 15 * SelectedDifficulty->aggressiveNPCs));
										DeafPlayer = 1;
										CameraShake = 10.0f;
										break;
									}
									case 2: {
										n->State3 = float(Rand(700, 1400));
										break;
									}
									case 3: {
										for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
											if (d->locked == 0 && d->KeyCard == 0 && d->Code == "") {
												if (bbAbs(EntityX(d->frameobj) - EntityX(n->Collider)) < 16.0f) {
													if (bbAbs(EntityZ(d->frameobj) - EntityZ(n->Collider)) < 16.0f) {
														UseDoor(d, 0);
													}
												}
											}
										}
										break;
									}
									case 4: {
										if (PlayerRoom->RoomTemplate->DisableDecals == 0) {
											CameraShake = 5.0f;
											de = CreateDecal(1, EntityX(n->Collider), 0.01f, EntityZ(n->Collider), 90.0f, float(Rand(360)), 0.0f);
											de->Size = 0.3f;
											UpdateDecals();
											PlaySound_Strict(LoadTempSound("SFX\\General\\BodyFall.ogg"));
											if (Distance(EntityX(Collider), EntityZ(Collider), EntityX(n->Collider), EntityZ(n->Collider)) < 0.8f) {
												Injuries += Rnd(0.3f, 0.5f);
											}
										}
										break;
									}
								}
							}

							n->State2 += FPSfactor;
							if (n->State2 > 70.0f) {
								n->State = 3.0f;
								n->State2 = 0.0f;
							}
						} else {
							n->CurrSpeed = CurveValue(n->Speed * 1.5f, n->CurrSpeed, 10.0f);
							PointEntity(n->obj, Collider);
							// angle = CurveAngle(EntityYaw(n\obj), EntityYaw(n\Collider), 10);1.0/Max(n\CurrSpeed,0.0001))
							RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj) - 180.0f, EntityYaw(n->Collider), 10.0f), 0.0f);

							AnimateNPC(n, 647.0f, 683.0f, n->CurrSpeed * 25.0f, 0);
							// Animate2(n\obj, AnimTime(n\obj), 647, 683, n\CurrSpeed*25, False)

							MoveEntity(n->Collider, 0.0f, 0.0f, -n->CurrSpeed * FPSfactor);

						}
					}
				} else if (bbEq(n->State, 3.0f)) {
					PointEntity(n->obj, Collider);
					angle = CurveAngle(EntityYaw(n->obj) + n->Angle - 180.0f, EntityYaw(n->Collider), 10.0f); // 1.0/Max(n\CurrSpeed,0.0001))
					RotateEntity(n->Collider, 0.0f, angle, 0.0f);

					n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 10.0f);
					MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

					// Animate2(n\obj, AnimTime(n\obj), 684, 647, -n\CurrSpeed*25)

					if (Rand(100) == 1) n->Angle = Rnd(-20.0f, 20.0f);

					n->State2 += FPSfactor;
					if (n->State2 > 250.0f) {
						AnimateNPC(n, 684.0f, 647.0f, -n->CurrSpeed * 25.0f, 0);
						// Animate2(n\obj, AnimTime(n\obj), 684, 647, -n\CurrSpeed*25, False)
						if (bbEq(n->Frame, 647.0f)) {
							n->State = 0.0f;
							n->State2 = 0.0f;
						}
					} else {
						AnimateNPC(n, 684.0f, 647.0f, -n->CurrSpeed * 25.0f);

						// Animate2(n\obj, AnimTime(n\obj), 684, 647, -n\CurrSpeed*25)
					}

				}

				if (n->State > 1.0f) {
					if (n->Sound == 0) n->Sound = LoadSound_Strict("SFX\\SCP\\066\\Rolling.ogg");
					if (n->SoundChn != 0) {
						if (ChannelPlaying(n->SoundChn)) {
							n->SoundChn = LoopSound2(n->Sound, n->SoundChn, Camera, n->Collider, 20.0f);
						}
					} else {
						n->SoundChn = PlaySound2(n->Sound, Camera, n->Collider, 20.0f);
					}
				} else if (n->SoundChn != 0 && !ChannelPlaying(n->SoundChn)) {
					n->SoundChn = 0; // the rolling sound has ended: let the next roll play it again
				}

				// If n\SoundChn2<>0 Then
				//	If ChannelPlaying(n\SoundChn2) Then
				//		n\SoundChn2 = LoopSound2(n\Sound2, n\SoundChn2, Camera, n\Collider, 20)
				//		BlurTimer = Max((5.0-dist)*300,0)
				//	EndIf
				// EndIf

				if (n->State3 > 0.0f) {
					n->State3 -= FPSfactor;
					LightVolume = TempLightVolume - TempLightVolume * Min(Max(n->State3 / 500.0f, 0.01f), 0.6f);
					HeartBeatRate = Max(HeartBeatRate, 130.0f);
					HeartBeatVolume = Max(HeartBeatVolume, Min(n->State3 / 1000.0f, 1.0f));
				}

				if (ChannelPlaying(n->SoundChn2)) {
					UpdateSoundOrigin2(n->SoundChn2, Camera, n->Collider, 20.0f);
					BlurTimer = Max((5.0f - dist) * 300.0f, 0.0f);
				}

				PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.2f, EntityZ(n->Collider));

				RotateEntity(n->obj, EntityPitch(n->Collider) - 90.0f, EntityYaw(n->Collider), 0.0f);
				// [End Block]
				break;
			}
			case NPCtype966: {
				// [Block]
				dist = EntityDistance(n->Collider, Collider);

				if (dist < HideDistance) {
					// n\state = the "general" state (idle/wander/attack/echo etc)
					// n\state2 = timer for doing raycasts

					prevFrame = n->Frame;

					if (n->Sound > 0) {
						temp = 0;
						// the ambient sound gets louder when the npcs are attacking
						if (n->State > 0.0f) temp = 1;

						n->SoundChn = LoopSound2(n->Sound, n->SoundChn, Camera, Camera, 10.0f, float(temp));
					}

					temp = bbInt(Rnd(-1.0f, 1.0f));
					PositionEntity(n->obj, EntityX(n->Collider, 1), EntityY(n->Collider, 1) - 0.2f, EntityZ(n->Collider, 1));
					RotateEntity(n->obj, -90.0f, EntityYaw(n->Collider), 0.0f);

					if (WearingNightVision == 0) {
						HideEntity(n->obj);
						if (dist < 1.0f && n->Reload <= 0.0f && MsgTimer <= 0.0f) {
							switch (Rand(6)) {
								case 1: {
									Msg = "You feel something breathing right next to you.";
									break;
								}
								case 2: {
									Msg = Chr(34) + "It feels like something's in this room with me." + Chr(34);
									break;
								}
								case 3: {
									Msg = "You feel like something is here with you, but you do not see anything.";
									break;
								}
								case 4: {
									Msg = Chr(34) + "Is my mind playing tricks on me or is there someone else here?" + Chr(34);
									break;
								}
								case 5: {
									Msg = "You feel like something is following you.";
									break;
								}
								case 6: {
									Msg = "You can feel something near you, but you are unable to see it. Perhaps its time is now.";
									break;
								}
							}
							n->Reload = 1400.0f;
							MsgTimer = 560.0f;
						}
						n->Reload -= FPSfactor;

					} else {
						ShowEntity(n->obj);
					}

					if (n->State3 > 350.0f) {
						// n\State = 1
						if (n->State3 < 1000.0f) {
							for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
								if (n2->NPCtype == n->NPCtype) n2->State3 = 1000.0f;
							}
						}

						n->State = Max(n->State, 8.0f);
						n->State3 = 1000.0f;

					}

					if (Stamina < 10.0f) {
						n->State3 += FPSfactor;
					} else if (n->State3 < 900.0f) {
						n->State3 = Max(n->State3 - FPSfactor * 0.2f, 0.0f);
					}

					if (bbNe(n->State, 10.0f)) {
						n->LastSeen = 0;
					}

					if (bbEq(n->State, 0.0f)) { // idle, standing
						// If n\Frame>2300.0 Then
						if (n->Frame > 556.0f) {
							// AnimateNPC(n, 2391, 2416, 1.0, False)
							// If n\Frame>2415.0 Then SetNPCFrame(n, 201)
							AnimateNPC(n, 628.0f, 652.0f, 0.25f, 0);
							if (n->Frame > 651.0f) SetNPCFrame(n, 2.0f);
						} else {
							// AnimateNPC(n, 201, 1015, 1.0, False)
							AnimateNPC(n, 2.0f, 214.0f, 0.25f, 0);

							// echo/stare/walk around periodically
							// If n\Frame>1014.0 Then
							if (n->Frame > 213.0f) {
								if (Rand(3) == 1 && dist < 4.0f) {
									n->State = float(Rand(1, 4));
								} else {
									n->State = float(Rand(5, 6));
								}
							}

							// echo if player gets close
							if (dist < 2.0f) {
								n->State = float(Rand(1, 4));
							}
						}

						n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 10.0f);

						MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed);

					} else if (bbEq(n->State, 1.0f) || bbEq(n->State, 2.0f)) { // echo
						//							If n\State=1 Then
						//								AnimateNPC(n, 1015, 1180, 1.0, False)
						//								If n\Frame > 1179.0 Then n\State = 0
						//							Else
						//								AnimateNPC(n, 1180, 1379, 1.0, False)
						//								If n\Frame > 1378.0 Then n\State = 0
						//							EndIf
						AnimateNPC(n, 214.0f, 257.0f, 0.25f, 0);
						if (n->Frame > 256.0f) n->State = 0.0f;

						// If n\Frame>1029.0 And prevFrame<=1029.0 Or n\Frame>1203.0 And prevFrame<=1203.0 Then
						if (n->Frame > 228.0f && prevFrame <= 228.0f) {
							PlaySound2(LoadTempSound("SFX\\SCP\\966\\Echo" + bbStr(Rand(1, 3)) + ".ogg"), Camera, n->Collider);
						}

						angle = VectorYaw(EntityX(Collider) - EntityX(n->Collider), 0.0f, EntityZ(Collider) - EntityZ(n->Collider));
						RotateEntity(n->Collider, 0.0f, CurveAngle(angle, EntityYaw(n->Collider), 20.0f), 0.0f);

						if (n->State3 < 900.0f) {
							BlurTimer = (Sin(float(MilliSecs2() / 50)) + 1.0f) * 200.0f / dist;

							if (WearingNightVision > 0) GiveAchievement(Achv966);

							if (!Wearing714 && WearingGasMask < 3 && WearingHazmat < 3 && dist < 16.0f) {
								BlinkEffect = Max(BlinkEffect, 1.5f);
								BlinkEffectTimer = 1000.0f;

								const float prevStaminaEffect = StaminaEffect; // the message announces the onset of the drain
								StaminaEffect = 2.0f;
								StaminaEffectTimer = 1000.0f;

								if (MsgTimer <= 0.0f && prevStaminaEffect < 1.5f) {
									switch (Rand(4)) {
										case 1: {
											Msg = "You feel exhausted.";
											break;
										}
										case 2: {
											Msg = Chr(34) + "Could really go for a nap now..." + Chr(34);
											break;
										}
										case 3: {
											Msg = Chr(34) + "If I wasn't in this situation I would take a nap somewhere." + Chr(34);
											break;
										}
										case 4: {
											Msg = "You feel restless.";
											break;
										}
									}

									MsgTimer = 490.0f;
								}
							}
						}

					} else if (bbEq(n->State, 3.0f) || bbEq(n->State, 4.0f)) { // stare at player
						//							If n\State=3 Then
						//								AnimateNPC(n, 1379.0, 1692.0, 1.0, False)
						//
						//								If n\Frame>1691.0 Then n\State = 0
						//							Else
						//								AnimateNPC(n, 1692.0, 2156.0, 1.0, False)
						//
						//								If n\Frame>2155.0 Then n\State = 0
						//							EndIf
						if (bbEq(n->State, 3.0f)) {
							AnimateNPC(n, 257.0f, 332.0f, 0.25f, 0);
							if (n->Frame > 331.0f) n->State = 0.0f;
						} else {
							AnimateNPC(n, 332.0f, 457.0f, 0.25f, 0);
							if (n->Frame > 456.0f) n->State = 0.0f;
						}

						// If n\Frame>1393.0 And prevFrame<=1393.0 Or n\Frame>1589.0 And prevFrame<=1589.0 Or n\Frame>2000.0 And prevFrame<=2000.0 Then
						if (((((n->Frame > 271.0f && prevFrame <= 271.0f) || n->Frame > 354.0f || n->Frame > 314.0f) && prevFrame <= 314.0f) || n->Frame > 301.0f) && prevFrame <= 301.0f) {
							PlaySound2(LoadTempSound("SFX\\SCP\\966\\Idle" + bbStr(Rand(1, 3)) + ".ogg"), Camera, n->Collider);
						}

						angle = VectorYaw(EntityX(Collider) - EntityX(n->Collider), 0.0f, EntityZ(Collider) - EntityZ(n->Collider));
						RotateEntity(n->Collider, 0.0f, CurveAngle(angle, EntityYaw(n->Collider), 20.0f), 0.0f);
					} else if (bbEq(n->State, 5.0f) || bbEq(n->State, 6.0f) || bbEq(n->State, 8.0f)) { // walking or chasing
						// If n\Frame<2343.0 Then
						if (n->Frame < 580.0f && n->Frame > 214.0f) { // start walking
							// AnimateNPC(n, 2319, 2343, 0.5, False)
							AnimateNPC(n, 556.0f, 580.0f, 0.25f, 0);
						} else {
							// AnimateNPC(n, 2343, 2391, n\CurrSpeed*25.0)
							if (n->CurrSpeed >= 0.005f) {
								AnimateNPC(n, 580.0f, 628.0f, n->CurrSpeed * 25.0f);
							} else {
								AnimateNPC(n, 2.0f, 214.0f, 0.25f);
							}

							// chasing the player
							if (bbEq(n->State, 8.0f) && dist < 32.0f) {
								if (n->PathTimer <= 0.0f) {
									n->PathStatus = FindPath(n, EntityX(Collider, 1), EntityY(Collider, 1), EntityZ(Collider, 1));
									n->PathTimer = 400.0f;
									n->CurrSpeed = 0.0f;
								}
								n->PathTimer = Max(n->PathTimer - FPSfactor, 0.0f);

								if (!EntityVisible(n->Collider, Collider)) {
									if (n->PathStatus == 2) {
										n->CurrSpeed = 0.0f;
										// SetNPCFrame(n,201)
										SetNPCFrame(n, 2.0f);
									} else if (n->PathStatus == 1) {
										if (n->Path[n->PathLocation] == nullptr) {
											if (n->PathLocation > 19) {
												n->PathLocation = 0;
												n->PathStatus = 0;
											} else {
												n->PathLocation++;
											}
										} else {
											n->Angle = VectorYaw(EntityX(n->Path[n->PathLocation]->obj, 1) - EntityX(n->Collider), 0.0f, EntityZ(n->Path[n->PathLocation]->obj, 1) - EntityZ(n->Collider));
											// RotateEntity n\Collider,0.0,CurveAngle(angle,EntityYaw(n\Collider),10.0),0.0

											dist2 = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

											temp = 1;
											if (dist2 < 0.8f) {
												if (n->Path[n->PathLocation]->door != nullptr) {
													if (!n->Path[n->PathLocation]->door->IsElevatorDoor) {
														if ((n->Path[n->PathLocation]->door->locked | int(n->Path[n->PathLocation]->door->KeyCard != 0) | int(n->Path[n->PathLocation]->door->Code != "")) & int(!n->Path[n->PathLocation]->door->open)) {
															temp = 0;
														} else {
															if (n->Path[n->PathLocation]->door->open == 0 && (n->Path[n->PathLocation]->door->buttons[0] != 0 || n->Path[n->PathLocation]->door->buttons[1] != 0)) {
																UseDoor(n->Path[n->PathLocation]->door, 0);
															}
														}
													}
												}
												if (dist2 < 0.3f) n->PathLocation++;
											}

											if (temp == 0) {
												n->PathStatus = 0;
												n->PathLocation = 0;
												n->PathTimer = 400.0f;
											}
										}

										n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 10.0f);
									} else if (n->PathStatus == 0) {
										n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 10.0f);
									}
								} else {
									n->Angle = VectorYaw(EntityX(Collider) - EntityX(n->Collider), 0.0f, EntityZ(Collider) - EntityZ(n->Collider));
									n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 10.0f);

									if (dist < 1.0f) n->State = 10.0f;

								}
							} else {
								if (double(MilliSecs2()) > n->State2 && dist < 16.0f) {
									HideEntity(n->Collider);
									EntityPick(n->Collider, 1.5f);
									if (PickedEntity() != 0) {
										n->Angle = EntityYaw(n->Collider) + Rnd(80.0f, 110.0f);
									}
									ShowEntity(n->Collider);

									n->State2 = float(MilliSecs2() + 1000);

									if (Rand(5) == 1) n->State = 0.0f;
								}

								n->CurrSpeed = CurveValue(n->Speed * 0.5f, n->CurrSpeed, 20.0f);

							}

							if ((prevFrame < 604.0f && n->Frame >= 604.0f) || (prevFrame < 627.0f && n->Frame >= 627.0f)) {
								float tmp26 = Rnd(0.5f, 0.7f);
								PlaySound2(StepSFX(4, 0, Rand(0, 3)), Camera, n->Collider, 7.0f, tmp26);
							}

							RotateEntity(n->Collider, 0.0f, CurveAngle(n->Angle, EntityYaw(n->Collider), 10.0f), 0.0f);

							MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);
						}
					} else if (bbEq(n->State, 10.0f)) { // attack
						if (n->LastSeen == 0) {
							PlaySound2(LoadTempSound("SFX\\SCP\\966\\Echo" + bbStr(Rand(1, 3)) + ".ogg"), Camera, n->Collider);
							n->LastSeen = 1;
						}

						// If n\Frame>2300.0 Then
						if (n->Frame > 557.0f) {
							// AnimateNPC(n, 2391, 2416, 1.0, False
							AnimateNPC(n, 628.0f, 652.0f, 0.25f, 0);
							// If n\Frame>2415.0 Then
							if (n->Frame > 651.0f) {
								switch (Rand(3)) {
									case 1: {
										// SetNPCFrame(n, 2160)
										SetNPCFrame(n, 458.0f);
										break;
									}
									case 2: {
										// SetNPCFrame(n, 2192)
										SetNPCFrame(n, 488.0f);
										break;
									}
									case 3: {
										// SetNPCFrame(n, 2221)
										SetNPCFrame(n, 518.0f);
										break;
									}
								}

							}
						} else {
							//								If n\Frame <= 2191 Then
							//									AnimateNPC(n, 2160, 2191, 0.3, False)
							//									If n\Frame > 2190 Then n\State = 8
							//								ElseIf n\Frame <= 2220
							//									AnimateNPC(n, 2192, 2220, 0.3, False)
							//									If n\Frame > 2219 Then n\State = 8
							//								ElseIf n\Frame <= 2260
							//									AnimateNPC(n, 2221, 2260, 0.3, False)
							//									If n\Frame > 2259 Then n\State = 8
							//								EndIf

							if (n->Frame <= 487.0f) {
								AnimateNPC(n, 458.0f, 487.0f, 0.3f, 0);
								if (n->Frame > 486.0f) n->State = 8.0f;
							} else if (n->Frame <= 517.0f) {
								AnimateNPC(n, 488.0f, 517.0f, 0.3f, 0);
								if (n->Frame > 516.0f) n->State = 8.0f;
							} else if (n->Frame <= 557.0f) {
								AnimateNPC(n, 518.0f, 557.0f, 0.3f, 0);
								if (n->Frame > 556.0f) n->State = 8.0f;
							}
						}

						if (dist < 1.0f) {
							// If n\Frame>2173.0 And prevFrame<=2173.0 Or n\Frame>2203.0 And prevFrame<=2203.0 Or n\Frame>2227.0 And prevFrame<=2227.0 Then
							if (((((n->Frame > 470.0f && prevFrame <= 470.0f) || n->Frame > 500.0f) && prevFrame <= 500.0f) || n->Frame > 527.0f) && prevFrame <= 527.0f) {
								PlaySound2(LoadTempSound("SFX\\General\\Slash" + bbStr(Rand(1, 2)) + ".ogg"), Camera, n->Collider);
								Injuries += Rnd(0.5f, 1.0f);
							}
						}

						n->Angle = VectorYaw(EntityX(Collider) - EntityX(n->Collider), 0.0f, EntityZ(Collider) - EntityZ(n->Collider));
						RotateEntity(n->Collider, 0.0f, CurveAngle(n->Angle, EntityYaw(n->Collider), 30.0f), 0.0f);

					}
				} else {
					HideEntity(n->obj);
					if (Rand(600) == 1) {
						TeleportCloser(n);
					}
				}

				// [End Block]
				break;
			}
			case NPCtype1048a: {
				// [Block]

				if (bbEq(n->State, 1.0f)) {
					n->PathStatus = FindPath(n, n->EnemyX, n->EnemyY + 0.1f, n->EnemyZ);
					// 649, 677
				}
				// [End block]
				break;
			}
			case NPCtype1499: {
				// [Block]
				// n\State: Current State of the NPC
				// n\State2: A second state variable (dependend on the current NPC's n\State)
				// n\State3: Determines if the NPC will always be aggressive against the player
				// n\PrevState: Determines the type/behaviour of the NPC
				//	0 = Normal / Citizen
				//	1 = Stair guard / Guard next to king
				//	2 = King
				//	3 = Front guard

				prevFrame = n->Frame;

				if (bbEq(n->Idle, 0.0f) & (EntityDistance(n->Collider, Collider) < HideDistance * 3.0f)) {
					if (n->PrevState == 0) {
						if (bbEq(n->State, 0.0f) || bbEq(n->State, 2.0f)) {
							for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
								if (n2->NPCtype == n->NPCtype && n2 != n) {
									if (bbNe(n2->State, 0.0f) && bbNe(n2->State, 2.0f)) {
										if (n2->PrevState == 0) {
											n->State = 1.0f;
											n->State2 = 0.0f;
											break;
										}
									}
								}
							}
						}
					}

					if (bbEq(n->State, 0.0f)) {
						// [Block]
						if (n->PrevState == 0) {
							if (bbEq(n->CurrSpeed, 0.0f)) {
								if (bbEq(n->Reload, 0.0f)) {
									if (n->State2 < 500.0f * Rnd(1.0f, 3.0f)) {
										n->CurrSpeed = 0.0f;
										n->State2 += FPSfactor;
									} else {
										if (bbEq(n->CurrSpeed, 0.0f)) n->CurrSpeed += 0.0001f;
									}
								} else {
									if (n->State2 < 1500.0f) {
										n->CurrSpeed = 0.0f;
										n->State2 += FPSfactor;
									} else {
										if (n->Target != nullptr) {
											if (n->Target->Target != nullptr) {
												n->Target->Target = nullptr;
											}
											n->Target->Reload = 0.0f;
											n->Target->Angle += Rnd(-45.0f, 45.0f);
											n->Target = nullptr;
											n->Reload = 0.0f;
											n->Angle += Rnd(-45.0f, 45.0f);
										}
										if (bbEq(n->CurrSpeed, 0.0f)) n->CurrSpeed += 0.0001f;
									}
								}
							} else {
								if (n->Target != nullptr) {
									n->State2 = 0.0f;
								}

								if (n->State2 < 10000.0f * Rnd(1.0f, 3.0f)) {
									n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 10.0f);
									n->State2 += FPSfactor;
								} else {
									n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 50.0f);
								}

								RotateEntity(n->Collider, 0.0f, CurveAngle(n->Angle, EntityYaw(n->Collider), 10.0f), 0.0f);

								if (n->Target == nullptr) {
									if (Rand(200) == 1) n->Angle += Rnd(-45.0f, 45.0f);

									HideEntity(n->Collider);
									EntityPick(n->Collider, 1.5f);
									if (PickedEntity() != 0) {
										n->Angle = EntityYaw(n->Collider) + Rnd(80.0f, 110.0f);
									}
									ShowEntity(n->Collider);
								} else {
									n->Angle = EntityYaw(n->Collider) + DeltaYaw(n->Collider, n->Target->Collider);
									if (EntityDistance(n->Collider, n->Target->Collider) < 1.5f) {
										n->CurrSpeed = 0.0f;
										n->Target->CurrSpeed = 0.0f;
										n->Reload = 1.0f;
										n->Target->Reload = 1.0f;
										temp = Rand(0, 2);
										if (temp == 0) {
											SetNPCFrame(n, 296.0f);
										} else if (temp == 1) {
											SetNPCFrame(n, 856.0f);
										} else {
											SetNPCFrame(n, 905.0f);
										}
										temp = Rand(0, 2);
										if (temp == 0) {
											SetNPCFrame(n->Target, 296.0f);
										} else if (temp == 1) {
											SetNPCFrame(n->Target, 856.0f);
										} else {
											SetNPCFrame(n->Target, 905.0f);
										}
									}
								}
							}
						} else {
							RotateEntity(n->Collider, 0.0f, CurveAngle(n->Angle, EntityYaw(n->Collider), 10.0f), 0.0f);
						}

						if (bbEq(n->CurrSpeed, 0.0f)) {
							if (bbEq(n->Reload, 0.0f) && n->PrevState != 2) {
								AnimateNPC(n, 296.0f, 320.0f, 0.2f);
							} else if (bbEq(n->Reload, 0.0f) && n->PrevState == 2) {
								// 509-533
								// 534-601
								if (n->Frame <= 532.5f) {
									AnimateNPC(n, 509.0f, 533.0f, 0.2f, 0);
								} else if (n->Frame > 533.5f && n->Frame <= 600.5f) {
									AnimateNPC(n, 534.0f, 601.0f, 0.2f, 0);
								} else {
									temp = Rand(0, 1);
									if (temp == 0) {
										SetNPCFrame(n, 509.0f);
									} else {
										SetNPCFrame(n, 534.0f);
									}
								}
								// SetNPCFrame(n,855)
							} else {
								if (n->PrevState == 2) {
									AnimateNPC(n, 713.0f, 855.0f, 0.2f, 0);
									if (n->Frame > 833.5f) {
										PointEntity(n->obj, Collider);
										RotateEntity(n->Collider, 0.0f, CurveAngle(n->Angle, EntityYaw(n->Collider), 10.0f), 0.0f);
									}
								} else if (n->PrevState == 1) {
									AnimateNPC(n, 602.0f, 712.0f, 0.2f, 0);
									if (n->Frame > 711.5f) {
										n->Reload = 0.0f;
									}
								} else {
									if (n->Frame <= 319.5f) {
										AnimateNPC(n, 296.0f, 320.0f, 0.2f, 0);
										// 856-904
									} else if (n->Frame > 320.5f && n->Frame < 903.5f) {
										AnimateNPC(n, 856.0f, 904.0f, 0.2f, 0);
										// 905-953
									} else if (n->Frame > 904.5f && n->Frame < 952.5f) {
										AnimateNPC(n, 905.0f, 953.0f, 0.2f, 0);
									} else {
										temp = Rand(0, 2);
										if (temp == 0) {
											SetNPCFrame(n, 296.0f);
										} else if (temp == 1) {
											SetNPCFrame(n, 856.0f);
										} else {
											SetNPCFrame(n, 905.0f);
										}
									}
								}
							}
						} else {
							if (n->ID % 2 == 0) {
								AnimateNPC(n, 1.0f, 62.0f, n->CurrSpeed * 28.0f);
							} else {
								AnimateNPC(n, 100.0f, 167.0f, n->CurrSpeed * 28.0f);
							}
							if (n->PrevState == 0) {
								if (n->Target == nullptr) {
									if (Rand(1, 1200) == 1) {
										for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
											if (n2 != n) {
												if (n2->NPCtype == n->NPCtype) {
													if (n2->Target == nullptr) {
														if (n2->PrevState == 0) {
															if (EntityDistance(n->Collider, n2->Collider) < 20.0f) {
																n->Target = n2;
																n2->Target = n;
																n->Target->CurrSpeed += 0.0001f;
																break;
															}
														}
													}
												}
											}
										}
									}
								}
							}
						}

						// randomly play the "screaming animation" and revert back to state 0
						if (n->Target == nullptr && n->PrevState == 0) {
							if (Rand(5000) == 1) {
								n->State = 2.0f;
								n->State2 = 0.0f;

								if (!ChannelPlaying(n->SoundChn)) {
									dist = EntityDistance(n->Collider, Collider);
									if (dist < 20.0f) {
										if (n->Sound != 0) {
											FreeSound_Strict(n->Sound);
											n->Sound = 0;
										}
										n->Sound = LoadSound_Strict("SFX\\SCP\\1499\\Idle" + bbStr(Rand(1, 4)) + ".ogg");
										n->SoundChn = PlaySound2(n->Sound, Camera, n->Collider, 20.0f);
									}
								}
							}

							if (n->ID % 2 == 0 && !NoTarget) {
								dist = EntityDistance(n->Collider, Collider);
								if (dist < 10.0f) {
									if (EntityVisible(n->Collider, Collider)) {
										// play the "screaming animation"
										n->State = 2.0f;
										if (dist < 5.0f) {
											if (n->Sound != 0) {
												FreeSound_Strict(n->Sound);
												n->Sound = 0;
											}
											n->Sound = LoadSound_Strict("SFX\\SCP\\1499\\Triggered.ogg");
											n->SoundChn = PlaySound2(n->Sound, Camera, n->Collider, 20.0f);

											n->State2 = 1.0f; // if player is too close, switch to attack after screaming

											for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
												// If n2\NPCtype = n\NPCtype And n2 <> n And (n\ID Mod 2 = 0) Then
												if (n2->NPCtype == n->NPCtype && n2 != n) {
													if (n2->PrevState == 0) {
														n2->State = 1.0f;
														n2->State2 = 0.0f;
													}
												}
											}
										} else {
											n->State2 = 0.0f; // otherwise keep idling
										}

										n->Frame = 203.0f;
									}
								}
							}
						} else if (n->PrevState == 1) {
							dist = EntityDistance(n->Collider, Collider);
							if (!NoTarget) {
								if (dist < 4.0f) {
									if (EntityVisible(n->Collider, Collider)) {
										if (n->Sound != 0) {
											FreeSound_Strict(n->Sound);
											n->Sound = 0;
										}
										n->Sound = LoadSound_Strict("SFX\\SCP\\1499\\Triggered.ogg");
										n->SoundChn = PlaySound2(n->Sound, Camera, n->Collider, 20.0f);

										n->State = 1.0f;

										n->Frame = 203.0f;
									}
								}
							}
						}
						// [End Block]
					} else if (bbEq(n->State, 1.0f)) { // attacking the player
						// [Block]
						if (NoTarget) n->State = 0.0f;

						if (PlayerRoom->RoomTemplate->Name == "dimension1499" && n->PrevState == 0) {
							ShouldPlay = 19;
						}

						PointEntity(n->obj, Collider);
						RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);

						dist = EntityDistance(n->Collider, Collider);

						if (bbEq(n->State2, 0.0f)) {
							if (n->PrevState == 1) {
								n->CurrSpeed = CurveValue(n->Speed * 2.0f, n->CurrSpeed, 10.0f);
								if (n->Target != nullptr) {
									n->Target->State = 1.0f;
								}
							} else {
								n->CurrSpeed = CurveValue(n->Speed * 1.75f, n->CurrSpeed, 10.0f);
							}

							if (n->ID % 2 == 0) {
								AnimateNPC(n, 1.0f, 62.0f, n->CurrSpeed * 28.0f);
							} else {
								AnimateNPC(n, 100.0f, 167.0f, n->CurrSpeed * 28.0f);
							}
						}

						if (dist < 0.75f) {
							if (n->ID % 2 == 0 || bbEq(n->State3, 1.0f) || n->PrevState == 1 || n->PrevState == 3 || n->PrevState == 4) {
								n->State2 = float(Rand(1, 2));
								n->State = 3.0f;
								if (bbEq(n->State2, 1.0f)) {
									SetNPCFrame(n, 63.0f);
								} else {
									SetNPCFrame(n, 168.0f);
								}
							} else {
								n->State = 4.0f;
							}
						}
						// [End Block]
					} else if (bbEq(n->State, 2.0f)) { // play the "screaming animation" and switch to n\state2 after it's finished
						// [Block]
						n->CurrSpeed = 0.0f;
						AnimateNPC(n, 203.0f, 295.0f, 0.1f, 0);

						if (n->Frame > 294.0f) {
							n->State = n->State2;
						}
						// [End Block]
					} else if (bbEq(n->State, 3.0f)) { // slashing at the player
						// [Block]
						n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 5.0f);
						dist = EntityDistance(n->Collider, Collider);
						if (bbEq(n->State2, 1.0f)) {
							AnimateNPC(n, 63.0f, 100.0f, 0.6f, 0);
							if (prevFrame < 89.0f && n->Frame >= 89.0f) {
								if ((dist > 0.85f) | (bbAbs(DeltaYaw(n->Collider, Collider)) > 60.0f)) {
									// Miss
								} else {
									Injuries += Rnd(0.75f, 1.5f);
									PlaySound2(LoadTempSound("SFX\\General\\Slash" + bbStr(Rand(1, 2)) + ".ogg"), Camera, n->Collider);
									if (Injuries > 10.0f) {
										Kill();
										if (PlayerRoom->RoomTemplate->Name == "dimension1499") {
											DeathMSG = "All personnel situated within Evacuation Shelter LC-2 during the breach have been administered ";
											DeathMSG += "Class-B amnestics due to Incident 1499-E. The Class D subject involved in the event ";
											DeathMSG += "died shortly after being shot by Agent [REDACTED].";
										} else {
											DeathMSG = "An unidentified male and a deceased Class D subject were discovered in [REDACTED] by the Nine-Tailed Fox. ";
											DeathMSG += "The man was described as highly agitated and seemed to only speak Russian. ";
											DeathMSG += "He's been taken into a temporary holding area at [REDACTED] while waiting for a translator to arrive.";
										}
									}
								}
							} else if (n->Frame >= 99.0f) {
								n->State2 = 0.0f;
								n->State = 1.0f;
							}
						} else {
							AnimateNPC(n, 168.0f, 202.0f, 0.6f, 0);
							if (prevFrame < 189.0f && n->Frame >= 189.0f) {
								if ((dist > 0.85f) | (bbAbs(DeltaYaw(n->Collider, Collider)) > 60.0f)) {
									// Miss
								} else {
									Injuries += Rnd(0.75f, 1.5f);
									PlaySound2(LoadTempSound("SFX\\General\\Slash" + bbStr(Rand(1, 2)) + ".ogg"), Camera, n->Collider);
									if (Injuries > 10.0f) {
										Kill();
										if (PlayerRoom->RoomTemplate->Name == "dimension1499") {
											DeathMSG = "All personnel situated within Evacuation Shelter LC-2 during the breach have been administered ";
											DeathMSG += "Class-B amnestics due to Incident 1499-E. The Class D subject involved in the event ";
											DeathMSG += "died shortly after being shot by Agent [REDACTED].";
										} else {
											DeathMSG = "An unidentified male and a deceased Class D subject were discovered in [REDACTED] by the Nine-Tailed Fox. ";
											DeathMSG += "The man was described as highly agitated and seemed to only speak Russian. ";
											DeathMSG += "He's been taken into a temporary holding area at [REDACTED] while waiting for a translator to arrive.";
										}
									}
								}
							} else if (n->Frame >= 201.0f) {
								n->State2 = 0.0f;
								n->State = 1.0f;
							}
						}
						// [End Block]
					} else if (bbEq(n->State, 4.0f)) { // standing in front of the player
						// [Block]
						dist = EntityDistance(n->Collider, Collider);
						n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 5.0f);
						AnimateNPC(n, 296.0f, 320.0f, 0.2f);

						PointEntity(n->obj, Collider);
						RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);

						if (dist > 0.85f) {
							n->State = 1.0f;
						}
						// [End Block]
					}

					if (int(n->SoundChn != 0) & ChannelPlaying(n->SoundChn)) {
						UpdateSoundOrigin(n->SoundChn, Camera, n->Collider, 20.0f);
					}

					MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

					RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider) - 180.0f, 0.0f);
					PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.2f, EntityZ(n->Collider));

					ShowEntity(n->obj);
				} else {
					HideEntity(n->obj);
				}

				// [End Block]
				break;
			}
			case NPCtype008: {
				// [Block]
				// n\State: Main State
				// n\State2: A timer used for the player detection
				// n\State3: A timer for making the NPC idle (if the player escapes during that time)

				if (!n->IsDead) {
					if (bbEq(n->State, 0.0f)) {
						EntityType(n->Collider, HIT_DEAD);
					} else {
						EntityType(n->Collider, HIT_PLAYER);
					}

					prevFrame = n->Frame;

					n->BlinkTimer = 1.0f;

					if (bbEq(n->State, 0.0f)) { // Lying next to the wall
						SetNPCFrame(n, 11.0f);
					} else if (bbEq(n->State, 1.0f)) { // Standing up
						AnimateNPC(n, 11.0f, 32.0f, 0.1f, 0);
						if (n->Frame >= 29.0f) {
							n->State = 2.0f;
						}
					} else if (bbEq(n->State, 2.0f)) { // Being active
						PlayerSeeAble = MeNPCSeesPlayer(n);
						if (PlayerSeeAble == 1 || n->State2 > 0.0f) {
							if (PlayerSeeAble == 1) {
								n->State2 = 140.0f;
							} else {
								n->State2 = Max(n->State2 - FPSfactor, 0.0f);
							}
							PointEntity(n->obj, Collider);
							RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);

							AnimateNPC(n, 64.0f, 93.0f, n->CurrSpeed * 30.0f);
							n->CurrSpeed = CurveValue(n->Speed * 0.7f, n->CurrSpeed, 20.0f);
							MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

							if (EntityDistance(n->Collider, Collider) < 1.0f) {
								if (bbAbs(DeltaYaw(n->Collider, Collider)) <= 60.0f) {
									n->State = 3.0f;
								}
							}

							n->PathTimer = 0.0f;
							n->PathStatus = 0;
							n->PathLocation = 0;
							n->State3 = 0.0f;
						} else {
							if (n->PathStatus == 1) {
								if (n->Path[n->PathLocation] == nullptr) {
									if (n->PathLocation > 19) {
										n->PathLocation = 0;
										n->PathStatus = 0;
									} else {
										n->PathLocation++;
									}
								} else {
									PointEntity(n->obj, n->Path[n->PathLocation]->obj);
									RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);

									AnimateNPC(n, 64.0f, 93.0f, n->CurrSpeed * 30.0f);
									n->CurrSpeed = CurveValue(n->Speed * 0.7f, n->CurrSpeed, 20.0f);
									MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

									// opens doors in front of him
									dist2 = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);
									if (dist2 < 0.6f) {
										temp = 1;
										if (n->Path[n->PathLocation]->door != nullptr) {
											if (!n->Path[n->PathLocation]->door->IsElevatorDoor) {
												if (n->Path[n->PathLocation]->door->locked || n->Path[n->PathLocation]->door->KeyCard > 0 || n->Path[n->PathLocation]->door->Code != "") {
													temp = 0;
												} else {
													if (n->Path[n->PathLocation]->door->open == 0) UseDoor(n->Path[n->PathLocation]->door, 0);
												}
											}
										}
										if (int(dist2 < 0.2f) & temp) {
											n->PathLocation++;
										} else if (dist2 < 0.5f && !temp) {
											n->PathStatus = 0;
											n->PathTimer = 0.0f;
										}
									}

									// If Rand(100)=3
									//	n\PathStatus = FindPath(n,EntityX(Collider),EntityY(Collider),EntityZ(Collider))
									// EndIf
								}
							} else {
								AnimateNPC(n, 323.0f, 344.0f, 0.2f, 1);
								n->CurrSpeed = 0.0f;
								if (n->PathTimer < 350.0f) {
									n->PathTimer += Rnd(1.0f, float(2 + 2 * SelectedDifficulty->aggressiveNPCs)) * FPSfactor;
								} else {
									n->PathStatus = FindPath(n, EntityX(Collider), EntityY(Collider), EntityZ(Collider));
									n->PathTimer = 0.0f;
								}
							}

							if (EntityDistance(n->Collider, Collider) > HideDistance) {
								if (n->State3 < double(70 * (15 + 10 * SelectedDifficulty->aggressiveNPCs))) {
									n->State3 += FPSfactor;
								} else {
									DebugLog("SCP-008-1 IDLE");
									n->Idle = 25200.0f; // 70*(6*60): idle for 6 minutes (3 on aggressive), counted down in State 4
									n->State = 4.0f;
								}
							}
						}

						if (n->CurrSpeed > 0.005f) {
							if ((prevFrame < 80.0f && n->Frame >= 80.0f) || (prevFrame > 92.0f && n->Frame < 65.0f)) {
								float tmp27 = Rnd(0.3f, 0.5f);
								PlaySound2(StepSFX(0, 0, Rand(0, 7)), Camera, n->Collider, 8.0f, tmp27);
							}
						}

						n->SoundChn = LoopSound2(n->Sound, n->SoundChn, Camera, n->Collider);
					} else if (bbEq(n->State, 3.0f)) { // Attacking
						AnimateNPC(n, 126.0f, 165.0f, 0.4f, 0);
						if (n->Frame >= 146.0f && prevFrame < 146.0f) {
							if (EntityDistance(n->Collider, Collider) < 1.1f) {
								if (bbAbs(DeltaYaw(n->Collider, Collider)) <= 60.0f) {
									PlaySound_Strict(DamageSFX(Rand(5, 8)));
									Injuries += Rnd(0.4f, 1.0f);
									Infect += float(1 + 1 * SelectedDifficulty->aggressiveNPCs);
									DeathMSG = "Subject D-9341. Cause of death: multiple lacerations and severe blunt force trauma caused by [DATA EXPUNGED], who was infected with SCP-008. Said subject was located by Nine-Tailed Fox and terminated.";
								}
							}
						} else if (n->Frame >= 164.0f) {
							if (EntityDistance(n->Collider, Collider) < 1.1f) {
								if (bbAbs(DeltaYaw(n->Collider, Collider)) <= 60.0f) {
									SetNPCFrame(n, 126.0f);
								} else {
									n->State = 2.0f;
								}
							} else {
								n->State = 2.0f;
							}
						}
					} else if (bbEq(n->State, 4.0f)) { // Idling
						HideEntity(n->obj);
						HideEntity(n->Collider);
						n->DropSpeed = 0.0f;
						PositionEntity(n->Collider, 0.0f, 500.0f, 0.0f);
						ResetEntity(n->Collider);
						if (n->Idle > 0.0f) {
							n->Idle = Max(n->Idle - float(1 + 1 * SelectedDifficulty->aggressiveNPCs) * FPSfactor, 0.0f);
						} else {
							if (PlayerInReachableRoom()) { // Player is in a room where SCP-008-1 can teleport to
								if (Rand(50 - 20 * SelectedDifficulty->aggressiveNPCs) == 1) {
									// The waypoint is measured from the player: the collider is parked at (0, 500, 0) in State 4. A failed
									// search stays idle and tries again.
									for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
										if ((w->door == nullptr && w->room->dist < HideDistance) & (Rand(3) == 1)) {
											if (bbAbs(EntityY(w->obj, 1) - EntityY(Collider)) < 4.0f) { // on the player's floor
												x = bbAbs(EntityX(Collider) - EntityX(w->obj, 1));
												if (x < 12.0f && x > 4.0f) {
													z = bbAbs(EntityZ(Collider) - EntityZ(w->obj, 1));
													if (z < 12.0f && z > 4.0f) {
														if (w->room->dist > 4.0f) {
															DebugLog("MOVING 008-1 TO " + w->room->RoomTemplate->Name);
															ShowEntity(n->Collider);
															ShowEntity(n->obj);
															PositionEntity(n->Collider, EntityX(w->obj, 1), EntityY(w->obj, 1) + 0.25f, EntityZ(w->obj, 1));
															ResetEntity(n->Collider);
															n->PathStatus = 0;
															n->PathTimer = 0.0f;
															n->PathLocation = 0;
															n->State = 2.0f;
															n->State3 = 0.0f;
															break;
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}
				} else {
					if (n->SoundChn != 0) {
						StopChannel(n->SoundChn);
						n->SoundChn = 0;
						FreeSound_Strict(n->Sound);
						n->Sound = 0;
					}
					AnimateNPC(n, 344.0f, 363.0f, 0.5f, 0);
				}

				RotateEntity(n->obj, 0.0f, EntityYaw(n->Collider) - 180.0f, 0.0f);
				PositionEntity(n->obj, EntityX(n->Collider), EntityY(n->Collider) - 0.2f, EntityZ(n->Collider));
				// [End Block]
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
							if (PlayerRoom->RoomTemplate->Name != "173") {
								for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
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
								for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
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

void TeleportCloser(bbRef<NPCs> n) {
	float closestDist = 0.0f;
	bbRef<WayPoints> closestWaypoint;
	bbRef<WayPoints> w;

	float xtemp = 0.0f, ztemp = 0.0f;

	for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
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

int OtherNPCSeesMeNPC(bbRef<NPCs> me, bbRef<NPCs> other) {
	if (other->BlinkTimer <= 0.0f) return 0;

	if (EntityDistance(other->Collider, me->Collider) < 6.0f) {
		if (bbAbs(DeltaYaw(other->Collider, me->Collider)) < 60.0f) {
			return 1;
		}
	}
	return 0;
}

int MeNPCSeesPlayer(bbRef<NPCs> me, int disablesoundoncrouch) {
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

void TeleportMTFGroup(bbRef<NPCs> n) {
	bbRef<NPCs> n2;

	if (n->MTFLeader != nullptr) return;

	TeleportCloser(n);

	for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
		if (n2->NPCtype == NPCtypeMTF) {
			if (n2->MTFLeader != nullptr) {
				PositionEntity(n2->Collider, EntityX(n2->MTFLeader->Collider), EntityY(n2->MTFLeader->Collider) + 0.1f, EntityZ(n2->MTFLeader->Collider));
			}
		}
	}

	DebugLog("Teleported MTF Group (dist:" + bbStr(EntityDistance(n->Collider, Collider)) + ")");

}

void UpdateMTFUnit(bbRef<NPCs> n) {
	int pvt = 0, sound = 0, playerDist = 0, prev = 0;
	float SoundVol173 = 0.0f;
	bbRef<WayPoints> wp;
	// [Block]

	if (n->NPCtype != NPCtypeMTF) {
		std::string realType = "";
		switch (n->NPCtype) {
			case NPCtype173: {
				realType = "173";
				break;
			}
			case NPCtypeOldMan: {
				realType = "106";
				break;
			}
			case NPCtypeGuard: {
				realType = "guard";
				break;
			}
			case NPCtypeD: {
				realType = "d";
				break;
			}
			case NPCtype372: {
				realType = "372";
				break;
			}
			case NPCtypeApache: {
				realType = "apache";
				break;
			}
			case NPCtype096: {
				realType = "096";
				break;
			}
			case NPCtype049: {
				realType = "049";
				break;
			}
			case NPCtypeZombie: {
				realType = "zombie";
				break;
			}
			case NPCtype5131: {
				realType = "513-1";
				break;
			}
			case NPCtypeTentacle: {
				realType = "tentacle";
				break;
			}
			case NPCtype860: {
				realType = "860";
				break;
			}
			case NPCtype939: {
				realType = "939";
				break;
			}
			case NPCtype066: {
				realType = "066";
				break;
			}
			case NPCtypePdPlane: {
				realType = "PDPlane";
				break;
			}
			case NPCtype966: {
				realType = "966";
				break;
			}
			case NPCtype1048a: {
				realType = "1048-A";
				break;
			}
			case NPCtype1499: {
				realType = "1499-1";
				break;
			}
		}
		RuntimeError("Called UpdateMTFUnit on " + realType);
	}
	// [End Block]

	float x = 0.0f, y = 0.0f, z = 0.0f;
	bbRef<Rooms> r;
	float prevDist = 0.0f, newDist = 0.0f;
	bbRef<NPCs> n2;

	bbRef<Particles> p;
	int target = 0;
	float dist = 0.0f, dist2 = 0.0f;

	if (n->IsDead) {
		n->BlinkTimer = -1.0f;
		SetNPCFrame(n, 532.0f);
		if (ChannelPlaying(n->SoundChn2)) {
			StopChannel(n->SoundChn2);
		}
		return;
	}

	n->MaxGravity = 0.03f;

	n->BlinkTimer -= FPSfactor;
	if (n->BlinkTimer <= -5.0f) {
		// only play the "blinking" sound clip if searching/containing 173
		if (bbEq(n->State, 2.0f)) {
			// facing 173 within 6 units (OtherNPCSeesMeNPC would reject n itself: it is blinking right now)
			if (EntityDistance(n->Collider, Curr173->Collider) < 6.0f && bbAbs(DeltaYaw(n->Collider, Curr173->Collider)) < 60.0f) {
				PlayMTFSound(LoadTempSound("SFX\\Character\\MTF\\173\\BLINKING.ogg"), n);
			}
		}
		n->BlinkTimer = 70.0f * Rnd(10.0f, 15.0f);
	}

	n->Reload -= FPSfactor;

	float prevFrame = n->Frame;

	n->BoneToManipulate = "";
	// n\BoneToManipulate2 = ""
	n->ManipulateBone = 0;
	n->ManipulationType = 0;
	n->NPCNameInSection = "MTF";

	if (bbInt(n->State) != 1) n->PrevState = 0;

	n->SoundChn2 = LoopSound2(MTFSFX(6), n->SoundChn2, Camera, n->Collider);

	if (n->Idle > 0.0f) {
		FinishWalking(n, 488.0f, 522.0f, 0.015f * 26.0f);
		n->Idle -= FPSfactor;
		if (n->Idle <= 0.0f) n->Idle = 0.0f;
	} else {
		switch (bbInt(n->State)) { // what is this MTF doing
			case 0: { // wandering around
				// [Block]
				n->Speed = 0.015f;
				if (n->PathTimer <= 0.0f) { // update path
					if (n->MTFLeader != nullptr) { // i'll follow the leader
						n->PathStatus = FindPath(n, EntityX(n->MTFLeader->Collider, 1), EntityY(n->MTFLeader->Collider, 1) + 0.1f, EntityZ(n->MTFLeader->Collider, 1)); // whatever you say boss
					} else { // i am the leader
						if (bbNe(Curr173->Idle, 2.0f)) {
							if (bbEq(Curr173->Idle, 3.0f)) { // 173 recontained: close its chamber once nobody is near it
								for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
									if (r->RoomTemplate->Name == "start") {
										float cx = EntityX(r->obj, 1) + 4736.0f * RoomScale, cz = EntityZ(r->obj, 1) + 1692.0f * RoomScale;
										// the door has no buttons: never shut the player in
										if (r->RoomDoors[1]->open == 1 && Distance(cx, cz, EntityX(n->Collider), EntityZ(n->Collider)) > 4.0f && Distance(cx, cz, EntityX(Collider), EntityZ(Collider)) > 4.0f) {
											UseDoor(r->RoomDoors[1], 0);
										}
										break;
									}
								}
							}
							for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
								if (((bbAbs(r->x - EntityX(n->Collider, 1)) > 12.0f) | (bbAbs(r->z - EntityZ(n->Collider, 1)) > 12.0f)) & int(Rand(1, bbInt(Max(float(4 - bbInt(bbAbs(r->z - EntityZ(n->Collider, 1) / 8.0f))), 2.0f))) == 1)) {
									x = r->x;
									y = 0.1f;
									z = r->z;
									DebugLog(r->RoomTemplate->Name);
									break;
								}
							}
						} else {
							int tmp = 0;
							if (EntityDistance(n->Collider, Curr173->Collider) > 4.0f) {
								if (!EntityVisible(n->Collider, Curr173->Collider)) {
									tmp = 1;
								}
							}

							if (!tmp) {
								for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
									if (r->RoomTemplate->Name == "start") {
										int foundChamber = 0;
										pvt = CreatePivot();
										PositionEntity(pvt, EntityX(r->obj, 1) + 4736.0f * RoomScale, 0.5f, EntityZ(r->obj, 1) + 1692.0f * RoomScale);

										if (Distance(EntityX(pvt), EntityZ(pvt), EntityX(n->Collider), EntityZ(n->Collider)) < 3.5f) {
											foundChamber = 1;
											DebugLog(bbStr(Distance(EntityX(pvt), EntityZ(pvt), EntityX(n->Collider), EntityZ(n->Collider))));
										}

										FreeEntity(pvt);

										if (Distance(EntityX(n->Collider), EntityZ(n->Collider), EntityX(r->obj, 1) + 4736.0f * RoomScale, EntityZ(r->obj, 1) + 1692.0f * RoomScale) > 1.6f && !foundChamber) {
											x = EntityX(r->obj, 1) + 4736.0f * RoomScale;
											y = 0.1f;
											z = EntityZ(r->obj, 1) + 1692.0f * RoomScale;
											DebugLog("Move to 173's chamber");
											break;
										} else if (int(Distance(EntityX(n->Collider), EntityZ(n->Collider), EntityX(r->obj, 1) + 4736.0f * RoomScale, EntityZ(r->obj, 1) + 1692.0f * RoomScale) > 1.6f) & foundChamber) {
											n->PathX = EntityX(r->obj, 1) + 4736.0f * RoomScale;
											n->PathZ = EntityZ(r->obj, 1) + 1692.0f * RoomScale;
											DebugLog("Move inside 173's chamber");
											break;
										} else {
											Curr173->Idle = 3.0f;
											Curr173->Target = nullptr;
											Curr173->IsDead = 1;
											if (n->Sound != 0) {
												FreeSound_Strict(n->Sound);
												n->Sound = 0;
											}
											n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\173\\Cont" + bbStr(Rand(1, 4)) + ".ogg");
											PlayMTFSound(n->Sound, n);
											PlayAnnouncement("SFX\\Character\\MTF\\Announc173Contain.ogg");
											DebugLog("173 contained");
											break;
										}
									}
								}
							} else {
								x = EntityX(Curr173->Collider);
								y = 0.1f;
								z = EntityZ(Curr173->Collider);
								DebugLog("Going back to 173's cage");
							}
						}
						if (bbEq(n->PathX, 0.0f)) n->PathStatus = FindPath(n, x, y, z); // we're going to this room for no particular reason
					}
					if (n->PathStatus == 1) {
						while (n->Path[n->PathLocation] == nullptr) {
							if (n->PathLocation > 19) break;
							n->PathLocation++;
						}
						if (n->PathLocation < 19) {
							if (n->Path[n->PathLocation] != nullptr && n->Path[n->PathLocation + 1] != nullptr) {
								if (n->Path[n->PathLocation]->door == nullptr) {
									if (bbAbs(DeltaYaw(n->Collider, n->Path[n->PathLocation]->obj)) > bbAbs(DeltaYaw(n->Collider, n->Path[n->PathLocation + 1]->obj))) {
										n->PathLocation++;
									}
								}
							}
						}
					}
					n->PathTimer = 70.0f * Rnd(6.0f, 10.0f); // search again after 6-10 seconds
				} else if (n->PathTimer <= 70.0f * 2.5f && n->MTFLeader == nullptr) {
					n->PathTimer -= FPSfactor;
					n->CurrSpeed = 0.0f;
					if (Rand(1, 35) == 1) {
						RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
					}
					FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
					n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
					RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
				} else {
					if (n->PathStatus == 2) {
						n->PathTimer -= FPSfactor * 2.0f; // timer goes down fast
						n->CurrSpeed = 0.0f;
						if (Rand(1, 35) == 1) {
							RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
						}
						FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
						n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
						RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
					} else if (n->PathStatus == 1) {
						if (n->Path[n->PathLocation] == nullptr) {
							if (n->PathLocation > 19) {
								n->PathLocation = 0;
								n->PathStatus = 0;
							} else {
								n->PathLocation++;
							}
						} else {
							prevDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

							PointEntity(n->Collider, n->Path[n->PathLocation]->obj);
							RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);

							n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);

							RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

							n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
							// MoveEntity n\Collider, 0, 0, n\CurrSpeed * FPSfactor

							TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
							AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);

							newDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

							if (newDist < 1.0f && n->Path[n->PathLocation]->door != nullptr) {
								// open the door and make it automatically close after 5 seconds
								if (!n->Path[n->PathLocation]->door->open) {
									sound = 0;
									if (n->Path[n->PathLocation]->door->dir == 1) {
										sound = 0;
									} else {
										sound = Rand(0, 2);
									}
									PlaySound2(OpenDoorSFX(n->Path[n->PathLocation]->door->dir, sound), Camera, n->Path[n->PathLocation]->door->obj);
									PlayMTFSound(MTFSFX(5), n);
								}
								n->Path[n->PathLocation]->door->open = 1;
								if (n->Path[n->PathLocation]->door->MTFClose) {
									n->Path[n->PathLocation]->door->timerstate = 70.0f * 5.0f;
								}
							}

							if (newDist < 0.2f || (prevDist < newDist && prevDist < 1.0f)) {
								n->PathLocation++;
							}
						}
						n->PathTimer -= FPSfactor; // timer goes down slow
					} else if (bbNe(n->PathX, 0.0f)) {
						pvt = CreatePivot();
						PositionEntity(pvt, n->PathX, 0.5f, n->PathZ);

						PointEntity(n->Collider, pvt);
						RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
						n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
						RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

						n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
						TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
						AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);

						if (Distance(EntityX(n->Collider), EntityZ(n->Collider), n->PathX, n->PathZ) < 0.2f) {
							n->PathX = 0.0f;
							n->PathZ = 0.0f;
							n->PathTimer = 70.0f * Rnd(6.0f, 10.0f);
						}

						FreeEntity(pvt);
					} else {
						n->PathTimer -= FPSfactor * 2.0f; // timer goes down fast
						if (n->MTFLeader == nullptr) {
							if (Rand(1, 35) == 1) {
								RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
							}
							FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
							n->CurrSpeed = 0.0f;
						} else if (EntityDistance(n->Collider, n->MTFLeader->Collider) > 1.0f) {
							PointEntity(n->Collider, n->MTFLeader->Collider);
							RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);

							n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
							TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
							AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);
						} else {
							if (Rand(1, 35) == 1) {
								RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
							}
							FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
							n->CurrSpeed = 0.0f;
						}
						n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
						RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
					}
				}

				int temp = MeNPCSeesPlayer(n);

				if (NoTarget) temp = 0;

				if (temp > 0) {
					if (n->LastSeen > 0 && n->LastSeen < 70 * 15) {
						if (temp < 2) {
							if (n->Sound != 0) {
								FreeSound_Strict(n->Sound);
								n->Sound = 0;
							}
							n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\ThereHeIs" + bbStr(Rand(1, 6)) + ".ogg");
							PlayMTFSound(n->Sound, n);
						}
					} else {
						if (temp == 1) {
							if (n->Sound != 0) {
								FreeSound_Strict(n->Sound);
								n->Sound = 0;
							}
							n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\Stop" + bbStr(Rand(1, 6)) + ".ogg");
							PlayMTFSound(n->Sound, n);
						} else if (temp == 2) {
							// If n\Sound <> 0 Then FreeSound_Strict n\Sound : n\Sound = 0
							// n\Sound = MTFSFX(Rand(0,3))
							// PlayMTFSound(n\Sound, n)
							PlayMTFSound(MTFSFX(Rand(0, 3)), n);
						}
					}

					n->LastSeen = bbInt(70.0f * Rnd(30.0f, 40.0f));
					n->LastDist = 1.0f;

					n->State = 1.0f;
					n->EnemyX = EntityX(Collider, 1);
					n->EnemyY = EntityY(Collider, 1);
					n->EnemyZ = EntityZ(Collider, 1);
					n->State2 = 70.0f * (15.0f * float(temp)); // give up after 15 seconds (30 seconds if detected by loud noise, over camera: 45)
					DebugLog("player spotted :" + bbStr(n->State2));
					n->PathTimer = 0.0f;
					n->PathStatus = 0;
					n->Reload = float(200 - 100 * SelectedDifficulty->aggressiveNPCs);

					// If EntityDistance(n\Collider,Collider)>HideDistance*0.7
					//	TeleportMTFGroup(n)
					// EndIf
				}

				// B3D doesn't do short-circuit evaluation, so this retarded nesting is an optimization
				if (Curr173->Idle < 2.0f) {
					SoundVol173 = Max(Min(Distance(EntityX(Curr173->Collider), EntityZ(Curr173->Collider), Curr173->PrevX, Curr173->PrevZ) * 2.5f, 1.0f), 0.0f);
					if (OtherNPCSeesMeNPC(Curr173, n) | ((SoundVol173 > 0.0f) & (EntityDistance(n->Collider, Curr173->Collider) < 6.0f))) {
						if (EntityVisible(n->Collider, Curr173->Collider) || SoundVol173 > 0.0f) {
							n->State = 2.0f;
							n->EnemyX = EntityX(Curr173->Collider, 1);
							n->EnemyY = EntityY(Curr173->Collider, 1);
							n->EnemyZ = EntityZ(Curr173->Collider, 1);
							n->State2 = 70.0f * 15.0f; // give up after 15 seconds
							n->State3 = 0.0f;
							n->PathTimer = 0.0f;
							n->PathStatus = 0;
							DebugLog("173 spotted :" + bbStr(n->State2));
							if (n->Sound != 0) {
								FreeSound_Strict(n->Sound);
								n->Sound = 0;
							}
							n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\173\\Spotted" + bbStr(Rand(1, 2)) + ".ogg");
							PlayMTFSound(n->Sound, n);
						}
					}
				}

				if (Curr106->State <= 0.0f) {
					if (OtherNPCSeesMeNPC(Curr106, n) | int(EntityDistance(n->Collider, Curr106->Collider) < 3.0f)) {
						if (EntityVisible(n->Collider, Curr106->Collider)) {
							n->State = 4.0f;
							n->EnemyX = EntityX(Curr106->Collider, 1);
							n->EnemyY = EntityY(Curr106->Collider, 1);
							n->EnemyZ = EntityZ(Curr106->Collider, 1);
							n->State2 = 70.0f * 15.0f;
							n->State3 = 0.0f;
							n->PathTimer = 0.0f;
							n->PathStatus = 0;
							n->Target = Curr106;
							DebugLog("106 spotted :" + bbStr(n->State2));
							// If n\MTFLeader=Null
							if (n->Sound != 0) {
								FreeSound_Strict(n->Sound);
								n->Sound = 0;
							}
							n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\106\\Spotted" + bbStr(Rand(1, 3)) + ".ogg");
							PlayMTFSound(n->Sound, n);
							// EndIf
						}
					}
				}

				if (Curr096 != nullptr) {
					if (OtherNPCSeesMeNPC(Curr096, n)) {
						if (EntityVisible(n->Collider, Curr096->Collider)) {
							n->State = 8.0f;
							n->EnemyX = EntityX(Curr096->Collider, 1);
							n->EnemyY = EntityY(Curr096->Collider, 1);
							n->EnemyZ = EntityZ(Curr096->Collider, 1);
							n->State2 = 70.0f * 15.0f;
							n->State3 = 0.0f;
							n->PathTimer = 0.0f;
							n->PathStatus = 0;
							DebugLog("096 spotted :" + bbStr(n->State2));
							// If n\MTFLeader=Null
							if (n->Sound != 0) {
								FreeSound_Strict(n->Sound);
								n->Sound = 0;
							}
							n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\096\\Spotted" + bbStr(Rand(1, 2)) + ".ogg");
							PlayMTFSound(n->Sound, n);
							// EndIf
						}
					}
				}

				for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
					if (n2->NPCtype == NPCtype049) {
						if (OtherNPCSeesMeNPC(n2, n)) {
							if (EntityVisible(n->Collider, n2->Collider)) {
								n->State = 4.0f;
								n->EnemyX = EntityX(n2->Collider, 1);
								n->EnemyY = EntityY(n2->Collider, 1);
								n->EnemyZ = EntityZ(n2->Collider, 1);
								n->State2 = 70.0f * 15.0f;
								n->State3 = 0.0f;
								n->PathTimer = 0.0f;
								n->PathStatus = 0;
								n->Target = n2;
								DebugLog("049 spotted :" + bbStr(n->State2));
								if (n->Sound != 0) {
									FreeSound_Strict(n->Sound);
									n->Sound = 0;
								}
								n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\049\\Spotted" + bbStr(Rand(1, 5)) + ".ogg");
								PlayMTFSound(n->Sound, n);
								break;
							}
						}
					} else if (n2->NPCtype == NPCtypeZombie && n2->IsDead == 0) {
						if (OtherNPCSeesMeNPC(n2, n)) {
							if (EntityVisible(n->Collider, n2->Collider)) {
								n->State = 9.0f;
								n->EnemyX = EntityX(n2->Collider, 1);
								n->EnemyY = EntityY(n2->Collider, 1);
								n->EnemyZ = EntityZ(n2->Collider, 1);
								n->State2 = 70.0f * 15.0f;
								n->State3 = 0.0f;
								n->PathTimer = 0.0f;
								n->PathStatus = 0;
								n->Target = n2;
								n->Reload = 350.0f;
								DebugLog("049-2 spotted :" + bbStr(n->State2));
								if (n->Sound != 0) {
									FreeSound_Strict(n->Sound);
									n->Sound = 0;
								}
								n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\049\\Player0492_1.ogg");
								PlayMTFSound(n->Sound, n);
								break;
							}
						}
					} else if (n2->NPCtype == NPCtype008 && n2->IsDead == 0) {
						if (OtherNPCSeesMeNPC(n2, n)) {
							if (EntityVisible(n->Collider, n2->Collider)) {
								n->State = 9.0f;
								n->EnemyX = EntityX(n2->Collider, 1);
								n->EnemyY = EntityY(n2->Collider, 1);
								n->EnemyZ = EntityZ(n2->Collider, 1);
								n->State2 = 70.0f * 15.0f;
								n->State3 = 0.0f;
								n->PathTimer = 0.0f;
								n->PathStatus = 0;
								n->Target = n2;
								n->Reload = 350.0f;
								DebugLog("008 spotted :" + bbStr(n->State2));
								// If n\Sound <> 0 Then FreeSound_Strict n\Sound : n\Sound = 0
								// n\Sound = LoadSound_Strict("SFX\Character\MTF\049\Player0492_1.ogg")
								// PlayMTFSound(n\Sound, n)
								break;
							}
						}
					}
				}
				// [End Block]
				break;
			}
			case 1: { // searching for player
				// [Block]
				n->Speed = 0.015f;
				n->State2 -= FPSfactor;
				if (MeNPCSeesPlayer(n) == 1) {
					// if close enough, start shooting at the player
					if (double(playerDist) < 4.0f) {
						float angle = VectorYaw(EntityX(Collider) - EntityX(n->Collider), 0.0f, EntityZ(Collider) - EntityZ(n->Collider));

						RotateEntity(n->Collider, 0.0f, CurveAngle(angle, EntityYaw(n->Collider), 10.0f), 0.0f, 1);
						n->Angle = EntityYaw(n->Collider);

						if (n->Reload <= 0.0f && bbEq(KillTimer, 0.0f)) {
							if (EntityVisible(n->Collider, Camera)) {
								angle = WrapAngle(angle - EntityYaw(n->Collider));
								if (angle < 5.0f || angle > 355.0f) {
									prev = bbInt(KillTimer);

									PlaySound2(GunshotSFX, Camera, n->Collider, 15.0f);

									pvt = CreatePivot();

									RotateEntity(pvt, EntityPitch(n->Collider), EntityYaw(n->Collider), 0.0f, 1);
									PositionEntity(pvt, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));
									MoveEntity(pvt, 0.8f * 0.079f, 10.75f * 0.079f, 6.9f * 0.079f);

									Shoot(EntityX(pvt), EntityY(pvt), EntityZ(pvt), 5.0f / float(playerDist), 0);
									n->Reload = 7.0f;

									FreeEntity(pvt);

									DeathMSG = "Subject D-9341. Died of blood loss after being shot by Nine-Tailed Fox.";

									// player killed -> "target terminated"
									if (prev >= 0 && KillTimer < 0.0f) {
										DeathMSG = "Subject D-9341. Terminated by Nine-Tailed Fox.";
										PlayMTFSound(LoadTempSound("SFX\\Character\\MTF\\Targetterminated" + bbStr(Rand(1, 4)) + ".ogg"), n);
									}
								}
							}
						}

						for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
							if (n2->NPCtype == NPCtypeMTF && n2 != n) {
								if (bbEq(n2->State, 0.0f)) {
									if (EntityDistance(n->Collider, n2->Collider) < 6.0f) {
										n->PrevState = 1;
										n2->LastSeen = bbInt(70.0f * Rnd(30.0f, 40.0f));
										n2->LastDist = 1.0f;

										n2->State = 1.0f;
										n2->EnemyX = EntityX(Collider, 1);
										n2->EnemyY = EntityY(Collider, 1);
										n2->EnemyZ = EntityZ(Collider, 1);
										n2->State2 = n->State2;
										n2->PathTimer = 0.0f;
										n2->PathStatus = 0;
										n2->Reload = float(200 - 100 * SelectedDifficulty->aggressiveNPCs);
										n2->PrevState = 0;
									}
								}
							}
						}

						if (n->PrevState == 1) {
							SetNPCFrame(n, 423.0f);
							n->PrevState = 2;
						} else if (n->PrevState == 2) {
							if (n->Frame > 200.0f) {
								n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 20.0f);
								AnimateNPC(n, 423.0f, 463.0f, 0.4f, 0);
								if (n->Frame > 462.9f) n->Frame = 78.0f;
							} else {
								AnimateNPC(n, 78.0f, 193.0f, 0.2f, 0);
								n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 20.0f);
							}
						} else {
							if (n->Frame > 958.0f) {
								AnimateNPC(n, 1374.0f, 1383.0f, 0.3f, 0);
								n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 20.0f);
								if (n->Frame > 1382.9f) n->Frame = 78.0f;
							} else {
								AnimateNPC(n, 78.0f, 193.0f, 0.2f, 0);
								n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 20.0f);
							}
						}
					} else {
						PositionEntity(n->obj, n->EnemyX, n->EnemyY, n->EnemyZ, 1);
						PointEntity(n->Collider, n->obj);
						RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
						n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
						RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

						n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
						TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
						AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);
					}
				} else {
					// The countdown runs in the float SeenTimer and LastSeen (saved, and set elsewhere) is its rounded value:
					// bbInt(LastSeen - FPSfactor) stood still when FPSfactor < 0.5, above 140 FPS.
					if (bbInt(n->SeenTimer) != n->LastSeen) n->SeenTimer = float(n->LastSeen);
					n->SeenTimer -= FPSfactor;
					n->LastSeen = bbInt(n->SeenTimer);

					// n\Reload = 200-(100*SelectedDifficulty\aggressiveNPCs)
					if (n->Reload <= 7.0f) {
						n->Reload = 7.0f;
					}

					if (n->PathTimer <= 0.0f) { // update path
						n->PathStatus = FindPath(n, n->EnemyX, n->EnemyY + 0.1f, n->EnemyZ);
						n->PathTimer = 70.0f * Rnd(6.0f, 10.0f); // search again after 6 seconds
					} else if (n->PathTimer <= 70.0f * 2.5f) {
						n->PathTimer -= FPSfactor;
						n->CurrSpeed = 0.0f;
						if (Rand(1, 35) == 1) {
							RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
						}
						FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
						n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
						RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
					} else {
						if (n->PathStatus == 2) {
							n->PathTimer -= FPSfactor * 2.0f; // timer goes down fast
							n->CurrSpeed = 0.0f;
							if (Rand(1, 35) == 1) {
								RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
							}
							FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
							n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
							RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
						} else if (n->PathStatus == 1) {
							if (n->Path[n->PathLocation] == nullptr) {
								if (n->PathLocation > 19) {
									n->PathLocation = 0;
									n->PathStatus = 0;
								} else {
									n->PathLocation++;
								}
							} else {
								prevDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

								PointEntity(n->Collider, n->Path[n->PathLocation]->obj);
								RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
								n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
								RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

								n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);

								TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
								AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);

								newDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

								if (newDist < 1.0f && n->Path[n->PathLocation]->door != nullptr) {
									// open the door and make it automatically close after 5 seconds
									if (!n->Path[n->PathLocation]->door->open) {
										sound = 0;
										if (n->Path[n->PathLocation]->door->dir == 1) {
											sound = 0;
										} else {
											sound = Rand(0, 2);
										}
										PlaySound2(OpenDoorSFX(n->Path[n->PathLocation]->door->dir, sound), Camera, n->Path[n->PathLocation]->door->obj);
										PlayMTFSound(MTFSFX(5), n);
									}
									n->Path[n->PathLocation]->door->open = 1;
									if (n->Path[n->PathLocation]->door->MTFClose) {
										n->Path[n->PathLocation]->door->timerstate = 70.0f * 5.0f;
									}
								}

								if (newDist < 0.2f || (prevDist < newDist && prevDist < 1.0f)) {
									n->PathLocation++;
								}
							}
							n->PathTimer -= FPSfactor; // timer goes down slow
						} else {
							PositionEntity(n->obj, n->EnemyX, n->EnemyY, n->EnemyZ, 1);
							if ((Distance(EntityX(n->Collider, 1), EntityZ(n->Collider, 1), n->EnemyX, n->EnemyZ) < 0.2f) | !EntityVisible(n->obj, n->Collider)) {
								if (Rand(1, 35) == 1) {
									RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
								}
								FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
								if (Rand(1, 35) == 1) {
									for (wp = bbFirst<WayPoints>(); wp != nullptr; wp = bbAfter(wp)) {
										if (Rand(1, 3) == 1) {
											if (EntityDistance(wp->obj, n->Collider) < 6.0f) {
												n->EnemyX = EntityX(wp->obj, 1);
												n->EnemyY = EntityY(wp->obj, 1);
												n->EnemyZ = EntityZ(wp->obj, 1);
												n->PathTimer = 0.0f;
												break;
											}
										}
									}
								}
								n->PathTimer -= FPSfactor; // timer goes down slow
							} else {
								PointEntity(n->Collider, n->obj);
								RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
								n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
								RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

								n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
								TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
								AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);
							}
						}
					}

					if (n->MTFLeader == nullptr && n->SeenTimer < 70 * 30 && n->SeenTimer + FPSfactor >= 2100.0f) {
						if (Rand(2) == 1) {
							PlayMTFSound(LoadTempSound("SFX\\Character\\MTF\\Searching" + bbStr(Rand(1, 6)) + ".ogg"), n);
						}
					}

					// If EntityDistance(n\Collider,Collider)>HideDistance*0.7
					//	TeleportMTFGroup(n)
					// EndIf
				}

				if (n->State2 <= 0.0f && n->State2 + FPSfactor > 0.0f) {
					if (n->MTFLeader == nullptr) {
						DebugLog("targetlost: " + bbStr(n->State2));
						PlayMTFSound(LoadTempSound("SFX\\Character\\MTF\\Targetlost" + bbStr(Rand(1, 3)) + ".ogg"), n);
						if (bbEq(MTF_CameraCheckTimer, 0.0f)) {
							if (Rand(15 - 7 * SelectedDifficulty->aggressiveNPCs) == 1) { // Maybe change this to another chance - ENDSHN
								PlayAnnouncement("SFX\\Character\\MTF\\AnnouncCameraCheck.ogg");
								MTF_CameraCheckTimer = FPSfactor;
							}
						}
					}
					n->State = 0.0f;
				}

				// B3D doesn't do short-circuit evaluation, so this retarded nesting is an optimization
				if (Curr173->Idle < 2.0f) {
					SoundVol173 = Max(Min(Distance(EntityX(Curr173->Collider), EntityZ(Curr173->Collider), Curr173->PrevX, Curr173->PrevZ) * 2.5f, 1.0f), 0.0f);
					if (OtherNPCSeesMeNPC(Curr173, n) | ((SoundVol173 > 0.0f) & (EntityDistance(n->Collider, Curr173->Collider) < 6.0f))) {
						if (EntityVisible(n->Collider, Curr173->Collider) || SoundVol173 > 0.0f) {
							n->State = 2.0f;
							n->EnemyX = EntityX(Curr173->Collider, 1);
							n->EnemyY = EntityY(Curr173->Collider, 1);
							n->EnemyZ = EntityZ(Curr173->Collider, 1);
							n->State2 = 70.0f * 15.0f; // give up after 15 seconds
							DebugLog("173 spotted :" + bbStr(n->State2));
							if (n->Sound != 0) {
								FreeSound_Strict(n->Sound);
								n->Sound = 0;
							}
							n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\173\\Spotted3.ogg");
							PlayMTFSound(n->Sound, n);
							n->State3 = 0.0f;
							n->PathTimer = 0.0f;
							n->PathStatus = 0;
						}
					}
				}

				if (Curr106->State <= 0.0f) {
					if (OtherNPCSeesMeNPC(Curr106, n) | int(EntityDistance(n->Collider, Curr106->Collider) < 3.0f)) {
						if (EntityVisible(n->Collider, Curr106->Collider)) {
							n->State = 4.0f;
							n->EnemyX = EntityX(Curr106->Collider, 1);
							n->EnemyY = EntityY(Curr106->Collider, 1);
							n->EnemyZ = EntityZ(Curr106->Collider, 1);
							n->State2 = 70.0f * 15.0f;
							n->State3 = 0.0f;
							n->PathTimer = 0.0f;
							n->PathStatus = 0;
							n->Target = Curr106;
							DebugLog("106 spotted :" + bbStr(n->State2));
							if (n->MTFLeader == nullptr) {
								if (n->Sound != 0) {
									FreeSound_Strict(n->Sound);
									n->Sound = 0;
								}
								n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\106\\Spotted4.ogg");
								PlayMTFSound(n->Sound, n);
							}
						}
					}
				}

				if (Curr096 != nullptr) {
					if (OtherNPCSeesMeNPC(Curr096, n)) {
						if (EntityVisible(n->Collider, Curr096->Collider)) {
							n->State = 8.0f;
							n->EnemyX = EntityX(Curr096->Collider, 1);
							n->EnemyY = EntityY(Curr096->Collider, 1);
							n->EnemyZ = EntityZ(Curr096->Collider, 1);
							n->State2 = 70.0f * 15.0f;
							n->State3 = 0.0f;
							n->PathTimer = 0.0f;
							n->PathStatus = 0;
							DebugLog("096 spotted :" + bbStr(n->State2));
							if (n->MTFLeader == nullptr) {
								if (n->Sound != 0) {
									FreeSound_Strict(n->Sound);
									n->Sound = 0;
								}
								n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\096\\Spotted" + bbStr(Rand(1, 2)) + ".ogg");
								PlayMTFSound(n->Sound, n);
							}
						}
					}
				}

				for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
					if (n2->NPCtype == NPCtype049) {
						if (OtherNPCSeesMeNPC(n2, n)) {
							if (EntityVisible(n->Collider, n2->Collider)) {
								n->State = 4.0f;
								n->EnemyX = EntityX(n2->Collider, 1);
								n->EnemyY = EntityY(n2->Collider, 1);
								n->EnemyZ = EntityZ(n2->Collider, 1);
								n->State2 = 70.0f * 15.0f;
								n->State3 = 0.0f;
								n->PathTimer = 0.0f;
								n->PathStatus = 0;
								n->Target = n2;
								DebugLog("049 spotted :" + bbStr(n->State2));
								if (n->Sound != 0) {
									FreeSound_Strict(n->Sound);
									n->Sound = 0;
								}
								n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\049\\Spotted" + bbStr(Rand(1, 5)) + ".ogg");
								PlayMTFSound(n->Sound, n);
								break;
							}
						}
					} else if (n2->NPCtype == NPCtypeZombie && n2->IsDead == 0) {
						if (OtherNPCSeesMeNPC(n2, n)) {
							if (EntityVisible(n->Collider, n2->Collider)) {
								n->State = 9.0f;
								n->EnemyX = EntityX(n2->Collider, 1);
								n->EnemyY = EntityY(n2->Collider, 1);
								n->EnemyZ = EntityZ(n2->Collider, 1);
								n->State2 = 70.0f * 15.0f;
								n->State3 = 0.0f;
								n->PathTimer = 0.0f;
								n->PathStatus = 0;
								n->Target = n2;
								n->Reload = 350.0f;
								DebugLog("049-2 spotted :" + bbStr(n->State2));
								// If n\MTFLeader=Null
								if (n->Sound != 0) {
									FreeSound_Strict(n->Sound);
									n->Sound = 0;
								}
								n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\049\\Player0492_1.ogg");
								PlayMTFSound(n->Sound, n);
								// EndIf
								break;
							}
						}
					}
				}

				// DebugLog Distance(EntityX(n\Collider,True),EntityZ(n\Collider,True),n\EnemyX,n\EnemyZ)

				// [End Block]
				break;
			}
			case 2: { // searching for/looking at 173
				// [Block]
				if (bbEq(Curr173->Idle, 2.0f)) {
					n->State = 0.0f;
				} else {
					for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
						if (n2 != n) {
							if (n2->NPCtype == NPCtypeMTF) {
								n2->State = 2.0f;
							}
						}
					}

					float curr173Dist = Distance(EntityX(n->Collider, 1), EntityZ(n->Collider, 1), EntityX(Curr173->Collider, 1), EntityZ(Curr173->Collider, 1));

					if (curr173Dist < 5.0f) {
						if (bbNe(Curr173->Idle, 2.0f)) Curr173->Idle = 1.0f;
						n->State2 = 70.0f * 15.0f;
						n->PathTimer = 0.0f;
						float tempDist = 1.0f;
						if (n->MTFLeader != nullptr) tempDist = 2.0f;
						if (curr173Dist < tempDist) {
							if (n->MTFLeader == nullptr) {
								n->State3 += FPSfactor;
								DebugLog("CONTAINING 173: " + bbStr(n->State3));
								// If n\State3>=70.0*10.0 Then
								if (n->State3 >= 70.0f * 15.0f) {
									Curr173->Idle = 2.0f;
									if (n->MTFLeader == nullptr) Curr173->Target = n;
									if (n->Sound != 0) {
										FreeSound_Strict(n->Sound);
										n->Sound = 0;
									}
									n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\173\\Box" + bbStr(Rand(1, 3)) + ".ogg");
									PlayMTFSound(n->Sound, n);
								}
							}
							PositionEntity(n->obj, EntityX(Curr173->Collider, 1), EntityY(Curr173->Collider, 1), EntityZ(Curr173->Collider, 1), 1);
							PointEntity(n->Collider, n->obj);
							RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
							n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
							FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
							RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
						} else {
							PositionEntity(n->obj, EntityX(Curr173->Collider, 1), EntityY(Curr173->Collider, 1), EntityZ(Curr173->Collider, 1), 1);
							PointEntity(n->Collider, n->obj);
							RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
							n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
							RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

							n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
							TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
							AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);
						}
					} else {
						if (bbNe(Curr173->Idle, 2.0f)) Curr173->Idle = 0.0f;
						if (n->PathTimer <= 0.0f) { // update path
							n->PathStatus = FindPath(n, EntityX(Curr173->Collider, 1), EntityY(Curr173->Collider, 1) + 0.1f, EntityZ(Curr173->Collider, 1));
							n->PathTimer = 70.0f * Rnd(6.0f, 10.0f); // search again after 6 seconds
						} else if (n->PathTimer <= 70.0f * 2.5f) {
							n->PathTimer -= FPSfactor;
							n->CurrSpeed = 0.0f;
							if (Rand(1, 35) == 1) {
								RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
							}
							FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
							n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
							RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
						} else {
							if (n->PathStatus == 2) {
								n->PathTimer -= FPSfactor * 2.0f; // timer goes down fast
								n->CurrSpeed = 0.0f;
								if (Rand(1, 35) == 1) {
									RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
								}
								FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
								n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
								RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
							} else if (n->PathStatus == 1) {
								if (n->Path[n->PathLocation] == nullptr) {
									if (n->PathLocation > 19) {
										n->PathLocation = 0;
										n->PathStatus = 0;
									} else {
										n->PathLocation++;
									}
								} else {
									prevDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

									PointEntity(n->Collider, n->Path[n->PathLocation]->obj);
									RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
									n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
									RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

									n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);

									TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
									AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);

									newDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

									if (newDist < 1.0f && n->Path[n->PathLocation]->door != nullptr) {
										// open the door and make it automatically close after 5 seconds
										if (!n->Path[n->PathLocation]->door->open) {
											sound = 0;
											if (n->Path[n->PathLocation]->door->dir == 1) {
												sound = 0;
											} else {
												sound = Rand(0, 2);
											}
											PlaySound2(OpenDoorSFX(n->Path[n->PathLocation]->door->dir, sound), Camera, n->Path[n->PathLocation]->door->obj);
											PlayMTFSound(MTFSFX(5), n);
										}
										n->Path[n->PathLocation]->door->open = 1;
										if (n->Path[n->PathLocation]->door->MTFClose) {
											n->Path[n->PathLocation]->door->timerstate = 70.0f * 5.0f;
										}
									}

									if (newDist < 0.2f || (prevDist < newDist && prevDist < 1.0f)) {
										n->PathLocation++;
									}
								}
								n->PathTimer -= FPSfactor; // timer goes down slow
							} else {
								n->PathTimer -= FPSfactor * 2.0f; // timer goes down fast
								n->CurrSpeed = 0.0f;
								if (Rand(1, 35) == 1) {
									RotateEntity(n->Collider, 0.0f, Rnd(360.0f), 0.0f, 1);
								}
								FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
								n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
								RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
							}
						}
					}
				}
				// [End Block]
				break;
			}
			case 3: { // following a path
				// [Block]

				n->Angle = CurveValue(0.0f, n->Angle, 40.0f);

				if (n->PathStatus == 2) {
					n->State = 5.0f;
					n->CurrSpeed = 0.0f;
				} else if (n->PathStatus == 1) {
					if (n->Path[n->PathLocation] == nullptr) {
						if (n->PathLocation > 19) {
							n->PathLocation = 0;
							n->PathStatus = 0;
							if (n->LastSeen > 0) n->State = 5.0f;
						} else {
							n->PathLocation++;
						}
					} else {
						if (n->Path[n->PathLocation]->door != nullptr) {
							if (n->Path[n->PathLocation]->door->open == 0) {
								n->Path[n->PathLocation]->door->open = 1;
								n->Path[n->PathLocation]->door->timerstate = 8.0f * 70.0f;
								PlayMTFSound(MTFSFX(5), n);
							}
						}

						if (dist < HideDistance * 0.7f) {
							dist2 = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

							// If Rand(5)=1 Then
							//	For n2.NPCs = Each NPCs
							//		If n2\NPCtype = n\NPCtype And n2<>n Then
							//			If EntityDistance(n\Collider, n2\Collider)<2 Then
							//				n\Idle = 150
							//			EndIf
							//		EndIf
							//	Next
							// EndIf

							PointEntity(n->obj, n->Path[n->PathLocation]->obj);

							RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 10.0f), 0.0f);
							if (bbEq(n->Idle, 0.0f)) {
								n->CurrSpeed = CurveValue(n->Speed * Max(Min(dist2, 1.0f), 0.1f), n->CurrSpeed, 20.0f);
								MoveEntity(n->Collider, 0.0f, 0.0f, n->CurrSpeed * FPSfactor);

								// If dist2 < (0.25+((n\Path[Min(n\PathLocation+1,19)]=Null)*0.3 * (n\ID Mod 3))) Then
								if (EntityDistance(n->Collider, n->Path[n->PathLocation]->obj) < 0.5f) {
									n->PathLocation++;
								}
							}
						} else {
							if (Rand(20) == 1) {
								PositionEntity(n->Collider, EntityX(n->Path[n->PathLocation]->obj, 1), EntityY(n->Path[n->PathLocation]->obj, 1) + 0.25f, EntityZ(n->Path[n->PathLocation]->obj, 1), 1);
								n->PathLocation++;
								ResetEntity(n->Collider);
							}
						}

					}
				} else {
					n->CurrSpeed = 0.0f;
					n->State = 5.0f;
				}

				if (bbEq(n->Idle, 0.0f) && n->PathStatus == 1) {
					if (dist < HideDistance) {
						if (n->Frame > 959.0f) {
							AnimateNPC(n, 1376.0f, 1383.0f, 0.2f, 0);
							if (n->Frame > 1382.9f) n->Frame = 488.0f;
						} else {
							AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 30.0f);
						}
					}
				} else {
					if (dist < HideDistance) {
						if (n->LastSeen > 0) {
							AnimateNPC(n, 78.0f, 312.0f, 0.2f, 1);
						} else {
							if (n->Frame < 962.0f) {
								if (n->Frame > 487.0f) n->Frame = 463.0f;
								AnimateNPC(n, 463.0f, 487.0f, 0.3f, 0);
								if (n->Frame > 486.9f) n->Frame = 962.0f;
							} else {
								AnimateNPC(n, 962.0f, 1259.0f, 0.3f);
							}
						}
					}

					n->CurrSpeed = CurveValue(0.0f, n->CurrSpeed, 20.0f);
				}

				n->Angle = EntityYaw(n->Collider);
				// [End Block]
				break;
			}
			case 4: { // SCP-106/049 detected
				// [Block]
				n->Speed = 0.03f;
				n->State2 -= FPSfactor;
				if (n->State2 > 0.0f) {
					if (OtherNPCSeesMeNPC(n->Target, n)) {
						n->State2 = 1050.0f;
					}

					if (EntityDistance(n->Target->Collider, n->Collider) > HideDistance) {
						if (n->State2 > 70.0f) {
							n->State2 = 70.0f;
						}
					}

					if (EntityDistance(n->Target->Collider, n->Collider) < 3.0f && n->State3 >= 0.0f) {
						n->State3 = 350.0f;
					}

					if (n->State3 > 0.0f) {
						n->PathStatus = 0;
						n->PathLocation = 0;
						n->Speed = 0.02f;
						PointEntity(n->Collider, n->Target->Collider);
						RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
						n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
						RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
						n->CurrSpeed = CurveValue(-n->Speed, n->CurrSpeed, 20.0f);
						TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
						AnimateNPC(n, 522.0f, 488.0f, n->CurrSpeed * 26.0f);

						n->PathTimer = 1.0f;

						n->State3 = Max(n->State3 - FPSfactor, 0.0f);

						HideEntity(n->Collider);
						TurnEntity(n->Collider, 0.0f, 180.0f, 0.0f);
						EntityPick(n->Collider, 1.0f);
						if (PickedEntity() != 0) {
							n->State3 = -140.0f;
						}
						ShowEntity(n->Collider);
						TurnEntity(n->Collider, 0.0f, 180.0f, 0.0f);
					} else if (n->State3 < 0.0f) {
						n->State3 = Min(n->State3 + FPSfactor, 0.0f);
					}

					if (n->PathTimer <= 0.0f) {
						if (n->MTFLeader != nullptr) {
							n->PathStatus = FindPath(n, EntityX(n->MTFLeader->Collider, 1), EntityY(n->MTFLeader->Collider, 1) + 0.1f, EntityZ(n->MTFLeader->Collider, 1));
						} else {
							for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
								if (((bbAbs(r->x - EntityX(n->Collider, 1)) > 12.0f) | (bbAbs(r->z - EntityZ(n->Collider, 1)) > 12.0f)) & int(Rand(1, bbInt(Max(float(4 - bbInt(bbAbs(r->z - EntityZ(n->Collider, 1) / 8.0f))), 2.0f))) == 1)) {
									if (EntityDistance(r->obj, n->Target->Collider) > 6.0f) {
										x = r->x;
										y = 0.1f;
										z = r->z;
										DebugLog(r->RoomTemplate->Name);
										break;
									}
								}
							}
							n->PathStatus = FindPath(n, x, y, z);
						}
						if (n->PathStatus == 1) {
							while (n->Path[n->PathLocation] == nullptr) {
								if (n->PathLocation > 19) break;
								n->PathLocation++;
							}
							if (n->PathLocation < 19) {
								if (n->Path[n->PathLocation] != nullptr && n->Path[n->PathLocation + 1] != nullptr) {
									if (n->Path[n->PathLocation]->door == nullptr) {
										if (bbAbs(DeltaYaw(n->Collider, n->Path[n->PathLocation]->obj)) > bbAbs(DeltaYaw(n->Collider, n->Path[n->PathLocation + 1]->obj))) {
											n->PathLocation++;
										}
									}
								}
							}
						}
						n->PathTimer = 700.0f;
					} else {
						if (n->PathStatus == 1) {
							if (n->Path[n->PathLocation] == nullptr) {
								if (n->PathLocation > 19) {
									n->PathLocation = 0;
									n->PathStatus = 0;
								} else {
									n->PathLocation++;
								}
							} else {
								prevDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

								PointEntity(n->Collider, n->Path[n->PathLocation]->obj);
								RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
								n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
								RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

								n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
								TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
								AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f); // Placeholder (until running animation has been implemented)

								newDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

								if (newDist < 2.0f && n->Path[n->PathLocation]->door != nullptr) {
									if (!n->Path[n->PathLocation]->door->open) {
										sound = 0;
										if (n->Path[n->PathLocation]->door->dir == 1) {
											sound = 0;
										} else {
											sound = Rand(0, 2);
										}
										PlaySound2(OpenDoorSFX(n->Path[n->PathLocation]->door->dir, sound), Camera, n->Path[n->PathLocation]->door->obj);
										PlayMTFSound(MTFSFX(5), n);
									}
									n->Path[n->PathLocation]->door->open = 1;
									if (n->Path[n->PathLocation]->door->MTFClose) {
										n->Path[n->PathLocation]->door->timerstate = 70.0f * 5.0f;
									}
								}

								if (newDist < 0.2f || (prevDist < newDist && prevDist < 1.0f)) {
									n->PathLocation++;
								}
							}
							n->PathTimer -= FPSfactor;
						} else {
							n->PathTimer = 0.0f;
						}
					}
				} else {
					n->State = 0.0f;
				}
				// [End Block]
				break;
			}
			case 5: { // looking at some other target than the player
				// [Block]
				target = CreatePivot();
				PositionEntity(target, n->EnemyX, n->EnemyY, n->EnemyZ, 1);

				if (dist < HideDistance) {
					AnimateNPC(n, 346.0f, 351.0f, 0.2f, 0);
				}

				if ((bbAbs(EntityX(target) - EntityX(n->Collider)) < 55.0f) & (bbAbs(EntityZ(target) - EntityZ(n->Collider)) < 55.0f) & int(bbAbs(EntityY(target) - EntityY(n->Collider)) < 20.0f)) {
					PointEntity(n->obj, target);
					RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 30.0f), 0.0f, 1);

					if (bbEq(n->PathTimer, 0.0f)) {
						n->PathStatus = EntityVisible(n->Collider, target);
						n->PathTimer = float(Rand(100, 200));
					} else {
						n->PathTimer = Min(n->PathTimer - FPSfactor, 0.0f);
					}

					if (n->PathStatus == 1 && n->Reload <= 0.0f) {
						dist = Distance(EntityX(target), EntityZ(target), EntityX(n->Collider), EntityZ(n->Collider));

						// If dist<20.0 Then
						//	pvt = CreatePivot()
						//
						//	PositionEntity pvt, EntityX(n\obj),EntityY(n\obj), EntityZ(n\obj)
						//	RotateEntity pvt, EntityPitch(n\Collider), EntityYaw(n\Collider),0
						//	MoveEntity (pvt,0.8*0.079, 10.75*0.079, 6.9*0.079)
						//
						//	If WrapAngle(EntityYaw(pvt)-EntityYaw(n\Collider))<5 Then
						//		PlaySound2(GunshotSFX, Camera, n\Collider, 20)
						//		p.Particles = CreateParticle(EntityX(n\obj, True), EntityY(n\obj, True), EntityZ(n\obj, True), 1, 0.2, 0.0, 5)
						//		PositionEntity(p\pvt, EntityX(pvt), EntityY(pvt), EntityZ(pvt))
						//
						//		n\Reload = 7
						//	EndIf
						//
						//	FreeEntity pvt
						// EndIf
					}
				}

				FreeEntity(target);

				n->Angle = EntityYaw(n->Collider);
				// [End Block]
				break;
			}
			case 6: { // seeing the player as a 049-2 instance
				// [Block]

				PointEntity(n->obj, Collider);
				RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);
				n->Angle = EntityYaw(n->Collider);

				AnimateNPC(n, 346.0f, 351.0f, 0.2f, 0);

				if (n->Reload <= 0.0f && bbEq(KillTimer, 0.0f)) {
					if (EntityVisible(n->Collider, Collider)) {
						// angle# = WrapAngle(angle - EntityYaw(n\Collider))
						// If angle < 5 Or angle > 355 Then
						if (bbAbs(DeltaYaw(n->Collider, Collider)) < 50.0f) {
							// prev% = KillTimer

							PlaySound2(GunshotSFX, Camera, n->Collider, 15.0f);

							pvt = CreatePivot();

							RotateEntity(pvt, EntityPitch(n->Collider), EntityYaw(n->Collider), 0.0f, 1);
							PositionEntity(pvt, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));
							MoveEntity(pvt, 0.8f * 0.079f, 10.75f * 0.079f, 6.9f * 0.079f);

							Shoot(EntityX(pvt), EntityY(pvt), EntityZ(pvt), 0.9f, 0);
							n->Reload = 7.0f;

							FreeEntity(pvt);

							// If prev => 0 And KillTimer < 0 Then
							// DeathMSG="Subject D-9341. Terminated by Nine-Tailed Fox."
							// If n\MTFLeader = Null Then PlayMTFSound(LoadTempSound("SFX\Character\MTF\049\Player0492_2.ogg"),n)
							// EndIf
						}
					}
				}

				// [End Block]
				break;
			}
			case 7: { // just shooting
				// [Block]
				AnimateNPC(n, 346.0f, 351.0f, 0.2f, 0);

				RotateEntity(n->Collider, 0.0f, CurveAngle(n->State2, EntityYaw(n->Collider), 20.0f), 0.0f);
				n->Angle = EntityYaw(n->Collider);

				if (n->Reload <= 0.0f) {
					LightVolume = TempLightVolume * 1.2f;
					PlaySound2(GunshotSFX, Camera, n->Collider, 20.0f);

					pvt = CreatePivot();

					RotateEntity(pvt, EntityPitch(n->Collider), EntityYaw(n->Collider), 0.0f, 1);
					PositionEntity(pvt, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));
					MoveEntity(pvt, 0.8f * 0.079f, 10.75f * 0.079f, 6.9f * 0.079f);

					p = CreateParticle(EntityX(pvt), EntityY(pvt), EntityZ(pvt), 1, Rnd(0.08f, 0.1f), 0.0f, 5);
					TurnEntity(p->obj, 0.0f, 0.0f, Rnd(360.0f));
					p->Achange = -0.15f;

					FreeEntity(pvt);
					n->Reload = 7.0f;
				}
				// [End Block]
				break;
			}
			case 8: { // SCP-096 spotted
				// [Block]
				n->Speed = 0.015f;
				n->BoneToManipulate = "head";
				n->ManipulateBone = 1;
				n->ManipulationType = 2;
				if (n->PathTimer <= 0.0f) { // update path
					if (n->MTFLeader != nullptr) { // i'll follow the leader
						n->PathStatus = FindPath(n, EntityX(n->MTFLeader->Collider, 1), EntityY(n->MTFLeader->Collider, 1) + 0.1f, EntityZ(n->MTFLeader->Collider, 1)); // whatever you say boss
					} else { // i am the leader
						for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
							if (((bbAbs(r->x - EntityX(n->Collider, 1)) > 12.0f) | (bbAbs(r->z - EntityZ(n->Collider, 1)) > 12.0f)) & int(Rand(1, bbInt(Max(float(4 - bbInt(bbAbs(r->z - EntityZ(n->Collider, 1) / 8.0f))), 2.0f))) == 1)) {
								x = r->x;
								y = 0.1f;
								z = r->z;
								DebugLog(r->RoomTemplate->Name);
								break;
							}
						}
						n->PathStatus = FindPath(n, x, y, z); // we're going to this room for no particular reason
					}
					if (n->PathStatus == 1) {
						while (n->Path[n->PathLocation] == nullptr) {
							if (n->PathLocation > 19) break;
							n->PathLocation++;
						}
						if (n->PathLocation < 19) {
							if (n->Path[n->PathLocation] != nullptr && n->Path[n->PathLocation + 1] != nullptr) {
								if (n->Path[n->PathLocation]->door == nullptr) {
									if (bbAbs(DeltaYaw(n->Collider, n->Path[n->PathLocation]->obj)) > bbAbs(DeltaYaw(n->Collider, n->Path[n->PathLocation + 1]->obj))) {
										n->PathLocation++;
									}
								}
							}
						}
					}
					n->PathTimer = 70.0f * Rnd(6.0f, 10.0f); // search again after 6-10 seconds
				} else if (n->PathTimer <= 70.0f * 2.5f && n->MTFLeader == nullptr) {
					n->PathTimer -= FPSfactor;
					n->CurrSpeed = 0.0f;
					// If Rand(1,35)=1 Then
					//	RotateEntity n\Collider,0.0,Rnd(360.0),0.0,True
					// EndIf
					FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
					n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
					RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
				} else {
					if (n->PathStatus == 2) {
						n->PathTimer -= FPSfactor * 2.0f; // timer goes down fast
						n->CurrSpeed = 0.0f;
						// If Rand(1,35)=1 Then
						//	RotateEntity n\Collider,0.0,Rnd(360.0),0.0,True
						// EndIf
						FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
						n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
						RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
					} else if (n->PathStatus == 1) {
						if (n->Path[n->PathLocation] == nullptr) {
							if (n->PathLocation > 19) {
								n->PathLocation = 0;
								n->PathStatus = 0;
							} else {
								n->PathLocation++;
							}
						} else {
							prevDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

							PointEntity(n->Collider, n->Path[n->PathLocation]->obj);
							RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
							n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
							RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

							n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
							// MoveEntity n\Collider, 0, 0, n\CurrSpeed * FPSfactor
							TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
							AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);

							newDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

							if (newDist < 1.0f && n->Path[n->PathLocation]->door != nullptr) {
								// open the door and make it automatically close after 5 seconds
								if (!n->Path[n->PathLocation]->door->open) {
									sound = 0;
									if (n->Path[n->PathLocation]->door->dir == 1) {
										sound = 0;
									} else {
										sound = Rand(0, 2);
									}
									PlaySound2(OpenDoorSFX(n->Path[n->PathLocation]->door->dir, sound), Camera, n->Path[n->PathLocation]->door->obj);
									PlayMTFSound(MTFSFX(5), n);
								}
								n->Path[n->PathLocation]->door->open = 1;
								if (n->Path[n->PathLocation]->door->MTFClose) {
									n->Path[n->PathLocation]->door->timerstate = 70.0f * 5.0f;
								}
							}

							if (newDist < 0.2f || (prevDist < newDist && prevDist < 1.0f)) {
								n->PathLocation++;
							}
						}
						n->PathTimer -= FPSfactor; // timer goes down slow
					} else {
						n->PathTimer -= FPSfactor * 2.0f; // timer goes down fast
						if (n->MTFLeader == nullptr) {
							// If Rand(1,35)=1 Then
							//	RotateEntity n\Collider,0.0,Rnd(360.0),0.0,True
							// EndIf
							FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
							n->CurrSpeed = 0.0f;
						} else if (EntityDistance(n->Collider, n->MTFLeader->Collider) > 1.0f) {
							PointEntity(n->Collider, n->MTFLeader->Collider);
							RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);

							n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
							TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
							AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);
						} else {
							// If Rand(1,35)=1 Then
							//	RotateEntity n\Collider,0.0,Rnd(360.0),0.0,True
							// EndIf
							FinishWalking(n, 488.0f, 522.0f, n->Speed * 26.0f);
							n->CurrSpeed = 0.0f;
						}
						n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
						RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);
					}
				}

				if (!EntityVisible(n->Collider, Curr096->Collider) | (EntityDistance(n->Collider, Curr096->Collider) > 6.0f)) {
					n->State = 0.0f;
				}
				// [End Block]
				break;
			}
			case 9: { // SCP-049-2/008 spotted
				// [Block]
				if (EntityVisible(n->Collider, n->Target->Collider)) {
					PointEntity(n->obj, n->Target->Collider);
					RotateEntity(n->Collider, 0.0f, CurveAngle(EntityYaw(n->obj), EntityYaw(n->Collider), 20.0f), 0.0f);
					n->Angle = EntityYaw(n->Collider);

					if (EntityDistance(n->Target->Collider, n->Collider) < 1.3f) {
						n->State3 = 140.0f;
					}

					if (n->State3 > 0.0f) {
						n->PathStatus = 0;
						n->PathLocation = 0;
						n->Speed = 0.02f;
						n->CurrSpeed = CurveValue(-n->Speed, n->CurrSpeed, 20.0f);
						TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
						AnimateNPC(n, 522.0f, 488.0f, n->CurrSpeed * 26.0f);

						n->PathTimer = 1.0f;

						n->State3 = Max(n->State3 - FPSfactor, 0.0f);
					} else {
						n->State3 = 0.0f;
						AnimateNPC(n, 346.0f, 351.0f, 0.2f, 0);
					}
					if (n->Reload <= 0.0f && n->Target->IsDead == 0) {
						// angle# = WrapAngle(angle - EntityYaw(n\Collider))
						// If angle < 5 Or angle > 355 Then
						if (bbAbs(DeltaYaw(n->Collider, n->Target->Collider)) < 50.0f) {
							// prev% = KillTimer

							PlaySound2(GunshotSFX, Camera, n->Collider, 15.0f);

							pvt = CreatePivot();

							RotateEntity(pvt, EntityPitch(n->Collider), EntityYaw(n->Collider), 0.0f, 1);
							PositionEntity(pvt, EntityX(n->obj), EntityY(n->obj), EntityZ(n->obj));
							MoveEntity(pvt, 0.8f * 0.079f, 10.75f * 0.079f, 6.9f * 0.079f);

							p = CreateParticle(EntityX(pvt), EntityY(pvt), EntityZ(pvt), 1, Rnd(0.08f, 0.1f), 0.0f, 5);
							TurnEntity(p->obj, 0.0f, 0.0f, Rnd(360.0f));
							p->Achange = -0.15f;
							if (n->Target->HP > 0) {
								n->Target->HP = bbInt(Max(float(n->Target->HP - Rand(5, 10)), 0.0f));
							} else {
								if (!n->Target->IsDead) {
									if (n->Sound != 0) {
										FreeSound_Strict(n->Sound);
										n->Sound = 0;
									}
									if (n->Target->NPCtype == NPCtypeZombie) {
										n->Sound = LoadSound_Strict("SFX\\Character\\MTF\\049\\Player0492_2.ogg");
										PlayMTFSound(n->Sound, n);
									} else {
										// Still needs to be added! (for 008)
									}
								}
								SetNPCFrame(n->Target, 133.0f);
								n->Target->IsDead = 1;
								n->Target = nullptr;
								n->State = 0.0f;
								return;
							}
							n->Reload = 7.0f;

							FreeEntity(pvt);
						}
					}
					n->PathStatus = 0;
				} else {
					if (n->PathTimer <= 0.0f) {
						n->PathStatus = FindPath(n, EntityX(n->Target->Collider), EntityY(n->Target->Collider), EntityZ(n->Target->Collider));
						if (n->PathStatus == 1) {
							while (n->Path[n->PathLocation] == nullptr) {
								if (n->PathLocation > 19) break;
								n->PathLocation++;
							}
							if (n->PathLocation < 19) {
								if (n->Path[n->PathLocation] != nullptr && n->Path[n->PathLocation + 1] != nullptr) {
									if (n->Path[n->PathLocation]->door == nullptr) {
										if (bbAbs(DeltaYaw(n->Collider, n->Path[n->PathLocation]->obj)) > bbAbs(DeltaYaw(n->Collider, n->Path[n->PathLocation + 1]->obj))) {
											n->PathLocation++;
										}
									}
								}
							}
						}
						n->PathTimer = 700.0f;
					} else {
						if (n->PathStatus == 1) {
							if (n->Path[n->PathLocation] == nullptr) {
								if (n->PathLocation > 19) {
									n->PathLocation = 0;
									n->PathStatus = 0;
								} else {
									n->PathLocation++;
								}
							} else {
								prevDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

								PointEntity(n->Collider, n->Path[n->PathLocation]->obj);
								RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
								n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);
								RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

								n->CurrSpeed = CurveValue(n->Speed, n->CurrSpeed, 20.0f);
								TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * n->CurrSpeed * FPSfactor, 1);
								AnimateNPC(n, 488.0f, 522.0f, n->CurrSpeed * 26.0f);

								newDist = EntityDistance(n->Collider, n->Path[n->PathLocation]->obj);

								if (newDist < 1.0f && n->Path[n->PathLocation]->door != nullptr) {
									if (!n->Path[n->PathLocation]->door->open) {
										sound = 0;
										if (n->Path[n->PathLocation]->door->dir == 1) {
											sound = 0;
										} else {
											sound = Rand(0, 2);
										}
										PlaySound2(OpenDoorSFX(n->Path[n->PathLocation]->door->dir, sound), Camera, n->Path[n->PathLocation]->door->obj);
										PlayMTFSound(MTFSFX(5), n);
									}
									n->Path[n->PathLocation]->door->open = 1;
									if (n->Path[n->PathLocation]->door->MTFClose) {
										n->Path[n->PathLocation]->door->timerstate = 70.0f * 5.0f;
									}
								}

								if (newDist < 0.2f || (prevDist < newDist && prevDist < 1.0f)) {
									n->PathLocation++;
								}
							}
							n->PathTimer -= FPSfactor;
						} else {
							n->PathTimer = 0.0f;
						}
					}
				}

				if (n->Target->IsDead == 1) {
					n->Target = nullptr;
					n->State = 0.0f;
				}

				// [End Block]
				break;
			}
		}

		if (n->CurrSpeed > 0.01f) {
			if (prevFrame > 500.0f && n->Frame < 495.0f) {
				float tmp_ = Rnd(0.5f, 0.7f);
				PlaySound2(StepSFX(2, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp_);
			} else if (prevFrame < 505.0f && n->Frame >= 505.0f) {
				float tmp2 = Rnd(0.5f, 0.7f);
				PlaySound2(StepSFX(2, 0, Rand(0, 2)), Camera, n->Collider, 8.0f, tmp2);
			}
		}

		if (NoTarget & int(bbEq(n->State, 1.0f))) n->State = 0.0f;

		if (bbNe(n->State, 3.0f) && bbNe(n->State, 5.0f) && bbNe(n->State, 6.0f) && bbNe(n->State, 7.0f)) {
			if (n->MTFLeader != nullptr) {
				if (EntityDistance(n->Collider, n->MTFLeader->Collider) < 0.7f) {
					PointEntity(n->Collider, n->MTFLeader->Collider);
					RotateEntity(n->Collider, 0.0f, EntityYaw(n->Collider, 1), 0.0f, 1);
					n->Angle = CurveAngle(EntityYaw(n->Collider, 1), n->Angle, 20.0f);

					TranslateEntity(n->Collider, Cos(EntityYaw(n->Collider, 1) - 45.0f) * 0.01f * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) - 45.0f) * 0.01f * FPSfactor, 1);
				}
			} else {
				for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
					if (n2 != n && n2->IsDead == 0) {
						if (bbAbs(DeltaYaw(n->Collider, n2->Collider)) < 80.0f) {
							if (EntityDistance(n->Collider, n2->Collider) < 0.7f) {
								TranslateEntity(n2->Collider, Cos(EntityYaw(n->Collider, 1) + 90.0f) * 0.01f * FPSfactor, 0.0f, Sin(EntityYaw(n->Collider, 1) + 90.0f) * 0.01f * FPSfactor, 1);
							}
						}
					}
				}
			}
		}

		// teleport back to the facility if fell through the floor
		if (bbNe(n->State, 6.0f) && bbNe(n->State, 7.0f)) {
			if (EntityY(n->Collider) < -10.0f) {
				TeleportCloser(n);
			}
		}

		RotateEntity(n->obj, -90.0f, n->Angle, 0.0f, 1);

		PositionEntity(n->obj, EntityX(n->Collider, 1), EntityY(n->Collider, 1) - 0.15f, EntityZ(n->Collider, 1), 1);

	}
}

void Shoot(float x, float y, float z, float hitProb, int particles, int instaKill) {
	int pvt = 0, i = 0;

	// muzzle flash
	bbRef<Particles> p = CreateParticle(x, y, z, 1, Rnd(0.08f, 0.1f), 0.0f, 5);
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
						case 1: case 2: case 3: case 4: case 5: {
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
					bbRef<Decals> de = CreateDecal(Rand(13, 14), PickedX(), PickedY(), PickedZ(), 0.0f, 0.0f, 0.0f);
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

void PlayMTFSound(int sound, bbRef<NPCs> n) {
	if (n != nullptr) {
		n->SoundChn = PlaySound2(sound, Camera, n->Collider, 8.0f);
	}

	if (SelectedItem != nullptr) {
		if (bbEq(SelectedItem->state2, 3.0f) && SelectedItem->state > 0.0f) {
			if (SelectedItem->itemtemplate->tempname == "radio" || SelectedItem->itemtemplate->tempname == "fineradio" || SelectedItem->itemtemplate->tempname == "18vradio") {
				if ((sound != MTFSFX(5)) | !ChannelPlaying(RadioCHN(3))) {
					if (RadioCHN(3) != 0) StopChannel(RadioCHN(3));
					RadioCHN(3) = PlaySound_Strict(sound);
				}
			}
		}
	}
}

void MoveToPocketDimension() {
	bbRef<Rooms> r;

	for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
		if (r->RoomTemplate->Name == "pocketdimension") {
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
	bbRef<NPCs> n2;
	int id = 1;
	while (1) {
		int taken = 0;
		for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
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

void ForceSetNPCID(bbRef<NPCs> n, int newID) {
	bbRef<NPCs> n2;
	n->ID = newID;

	for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
		if (n2 != n && n2->ID == newID) {
			n2->ID = FindFreeNPCID();
		}
	}
}

int Find860Angle(bbRef<NPCs> n, bbRef<Forest> fr) {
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
	bbRef<NPCs> n;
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
	bbRef<NPCs> n;
	int bone = 0, pvt = 0;
	std::string bonename;
	float maxvalue = 0.0f, minvalue = 0.0f, offset = 0.0f, smooth = 0.0f;
	int i = 0;
	float tovalue = 0.0f;

	for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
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

void NPCSpeedChange(bbRef<NPCs> n) {
	switch (n->NPCtype) {
		case NPCtype173: case NPCtypeOldMan: case NPCtype096: case NPCtype049: case NPCtype939: case NPCtypeMTF: {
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
	std::string RN = PlayerRoom->RoomTemplate->Name;
	bbRef<Events> e;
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
	for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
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

int CheckForNPCInFacility(bbRef<NPCs> n) {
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

void FindNextElevator(bbRef<NPCs> n) {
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

void GoToElevator(bbRef<NPCs> n) {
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

void FinishWalking(bbRef<NPCs> n, float startframe, float endframe, float speed) {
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

void ChangeNPCTextureID(bbRef<NPCs> n, int textureid) {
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

// ~IDEal Editor Parameters:
// ~F#0#A#4F#6B#85#95#C5#D5#DE#EC#FB#10F#12F#159#16D#18A#1CB#1E2#203#226
// ~F#230#248#25C#27C#2AC#3A0#49B#5FE#803#89E#9FB#A00#A37#AD9#B15#BA8#C14#D28#DF7#EAE
// ~F#F61#107F#1088#1248#126F#127A#12A2#12B5#12B6#1313#1472#15BE#1640#169F#171F#174F#1775#178E#180E#18BC
// ~F#1946#1957#1971#1982#198C#19AD#1A18#1A99#1AB2#1ACB#1AD9#1AF5#1B07#1B2B#1B4E#1B5C
// ~B#197#12A9#1343#13DC#1590#169B#185C#18B8
// ~C#Blitz3D
