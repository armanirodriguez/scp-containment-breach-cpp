// Machine-translated from MapSystem.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

void LoadMaterials(std::string file) {
	CatchErrors("Uncaught (LoadMaterials)");
	// If Not BumpEnabled Then Return

	std::string TemporaryString;
	bbRef<Materials> mat = nullptr;
	std::string StrTemp = "";

	int f = OpenFile(file);

	while (!Eof(f)) {
		TemporaryString = Trim(ReadLine(f));
		if (Left(TemporaryString, 1) == "[") {
			TemporaryString = Mid(TemporaryString, 2, Len(TemporaryString) - 2);

			mat = bbNew<Materials>();

			mat->name = Lower(TemporaryString);

			if (BumpEnabled) {
				StrTemp = GetINIString(file, TemporaryString, "bump");
				if (StrTemp != "") {
					mat->Bump = LoadTexture_Strict(StrTemp);

					TextureBlend(mat->Bump, 6);
					TextureBumpEnvMat(mat->Bump, 0, 0, -0.012f);
					TextureBumpEnvMat(mat->Bump, 0, 1, -0.012f);
					TextureBumpEnvMat(mat->Bump, 1, 0, 0.012f);
					TextureBumpEnvMat(mat->Bump, 1, 1, 0.012f);
					TextureBumpEnvOffset(mat->Bump, 0.5f);
					TextureBumpEnvScale(mat->Bump, 1.0f);
				}
			}

			mat->StepSound = GetINIInt(file, TemporaryString, "stepsound") + 1;
		}
	}

	CloseFile(f);

	CatchErrors("LoadMaterials");
}

int LoadWorld(std::string file, bbRef<RoomTemplates> rt) {
	float range = 0.0f, intensity = 0.0f, pitch = 0.0f, yaw = 0.0f, roll = 0.0f;
	std::string lcolor, angles;
	int r = 0, g = 0, b = 0, cam = 0;
	int map = LoadAnimMesh_Strict(file);
	if (!map) return 0;

	float x = 0.0f, y = 0.0f, z = 0.0f;
	int i = 0, c = 0;
	bbRef<Materials> mat;

	int world = CreatePivot();
	int meshes = CreatePivot(world);
	int renderbrushes = CreateMesh(world);
	int collisionbrushes = CreatePivot(world);
	// Local pointentities=CreatePivot(world)
	// Local solidentities=CreatePivot(world)
	EntityType(collisionbrushes, HIT_MAP);

	for (c = 1; c <= CountChildren(map); c++) {
		int node = GetChild(map, c);
		std::string classname = Lower(KeyValue(node, "classname"));

		// ===============================================================================
		// Map Geometry
		// ===============================================================================

		if (classname == "mesh") {
			EntityParent(node, meshes);

			if (KeyValue(node, "disablecollisions") != "1") {
				EntityType(node, HIT_MAP);
				EntityPickMode(node, 2);
			}

			c--;
			// EntityType node,HIT_MAP

		} else if (classname == "brush") {
			RotateMesh(node, EntityPitch(node), EntityYaw(node), EntityRoll(node));
			PositionMesh(node, EntityX(node), EntityY(node), EntityZ(node));

			AddMesh(node, renderbrushes);

			EntityAlpha(node, 0.0f);
			EntityType(node, HIT_MAP);
			EntityAlpha(node, 0.0f);
			EntityParent(node, collisionbrushes);
			EntityPickMode(node, 2);

			c--;

			// ===============================================================================
			// Solid Entities
			// ===============================================================================
		} else if (classname == "item") {
			// name$ = KeyValue(node,"name","")
			// tempname$ = KeyValue(node,"tempname","")
			// CreateItem(name,tempname,EntityX(node)*RoomScale,EntityY(node)*RoomScale,EntityZ(node)*RoomScale)
		} else if (classname == "screen") {
			x = EntityX(node) * RoomScale;
			y = EntityY(node) * RoomScale;
			z = EntityZ(node) * RoomScale;

			if (bbNe(x, 0.0f) || bbNe(y, 0.0f) || bbNe(z, 0.0f)) {
				bbRef<TempScreens> ts = bbNew<TempScreens>();
				ts->x = x;
				ts->y = y;
				ts->z = z;
				ts->imgpath = KeyValue(node, "imgpath", "");
				ts->roomtemplate = rt;
			}

		} else if (classname == "waypoint") {
			x = EntityX(node) * RoomScale;
			y = EntityY(node) * RoomScale;
			z = EntityZ(node) * RoomScale;
			bbRef<TempWayPoints> w = bbNew<TempWayPoints>();
			w->roomtemplate = rt;
			w->x = x;
			w->y = y;
			w->z = z;
			// EntityParent (w\obj, collisionbrushes)

		} else if (classname == "light") {
			x = EntityX(node) * RoomScale;
			y = EntityY(node) * RoomScale;
			z = EntityZ(node) * RoomScale;

			if (bbNe(x, 0.0f) || bbNe(y, 0.0f) || bbNe(z, 0.0f)) {
				range = bbFloat(KeyValue(node, "range", "1")) / 2000.0f;
				lcolor = KeyValue(node, "color", "255 255 255");
				intensity = Min(bbFloat(KeyValue(node, "intensity", "1.0")) * 0.8f, 1.0f);
				r = bbInt(float(bbInt(Piece(lcolor, 1, " "))) * intensity);
				g = bbInt(float(bbInt(Piece(lcolor, 2, " "))) * intensity);
				b = bbInt(float(bbInt(Piece(lcolor, 3, " "))) * intensity);

				AddTempLight(rt, x, y, z, 2, range, r, g, b);
			}
		} else if (classname == "spotlight") {
			x = EntityX(node) * RoomScale;
			y = EntityY(node) * RoomScale;
			z = EntityZ(node) * RoomScale;
			if (bbNe(x, 0.0f) || bbNe(y, 0.0f) || bbNe(z, 0.0f)) {
				range = bbFloat(KeyValue(node, "range", "1")) / 700.0f;
				lcolor = KeyValue(node, "color", "255 255 255");
				intensity = Min(bbFloat(KeyValue(node, "intensity", "1.0")) * 0.8f, 1.0f);
				r = bbInt(float(bbInt(Piece(lcolor, 1, " "))) * intensity);
				g = bbInt(float(bbInt(Piece(lcolor, 2, " "))) * intensity);
				b = bbInt(float(bbInt(Piece(lcolor, 3, " "))) * intensity);

				bbRef<LightTemplates> lt = AddTempLight(rt, x, y, z, 3, range, r, g, b);
				angles = KeyValue(node, "angles", "0 0 0");
				pitch = bbFloat(Piece(angles, 1, " "));
				yaw = bbFloat(Piece(angles, 2, " "));
				lt->pitch = pitch;
				lt->yaw = yaw;

				lt->innerconeangle = bbInt(KeyValue(node, "innerconeangle", ""));
				lt->outerconeangle = float(bbInt(KeyValue(node, "outerconeangle", "")));
			}
		} else if (classname == "soundemitter") {
			for (i = 0; i <= 3; i++) {
				if (rt->TempSoundEmitter[i] == 0) {
					rt->TempSoundEmitterX[i] = EntityX(node) * RoomScale;
					rt->TempSoundEmitterY[i] = EntityY(node) * RoomScale;
					rt->TempSoundEmitterZ[i] = EntityZ(node) * RoomScale;
					rt->TempSoundEmitter[i] = bbInt(KeyValue(node, "sound", "0"));

					rt->TempSoundEmitterRange[i] = bbFloat(KeyValue(node, "range", "1"));
					break;
				}
			}

			// Invisible collision brush
		} else if (classname == "field_hit") {
			EntityParent(node, collisionbrushes);
			EntityType(node, HIT_MAP);
			EntityAlpha(node, 0.0f);
			c--;

			// ===============================================================================
			// Point Entities
			// ===============================================================================

			// Camera start position point entity
		} else if (classname == "playerstart") {
			angles = KeyValue(node, "angles", "0 0 0");
			pitch = bbFloat(Piece(angles, 1, " "));
			yaw = bbFloat(Piece(angles, 2, " "));
			roll = bbFloat(Piece(angles, 3, " "));
			if (cam) {
				PositionEntity(cam, EntityX(node), EntityY(node), EntityZ(node));
				RotateEntity(cam, pitch, yaw, roll);
			}

		}
	}

	// If BumpEnabled Then
	//
	//	For i = 1 To CountSurfaces(renderbrushes)
	//		sf = GetSurface(renderbrushes,i)
	//		b = GetSurfaceBrush( sf )
	//		t = GetBrushTexture(b, 1)
	//		texname$ =  StripPath(TextureName(t))
	//
	//		For mat.Materials = Each Materials
	//			If texname = mat\name Then
	//				If mat\Bump <> 0 Then
	//					t1 = GetBrushTexture(b,0)
	//
	//					BrushTexture b, t1, 0, 0 ;light map
	//					BrushTexture b, mat\Bump, 0, 1 ;bump
	//					BrushTexture b, t, 0, 2 ;diff
	//
	//					PaintSurface sf,b
	//
	//					If StripPath(TextureName(t1)) <> "" Then FreeTexture t1
	//
	//					;If t1<>0 Then FreeTexture t1
	//					;If t2 <> 0 Then FreeTexture t2
	//				EndIf
	//				Exit
	//			EndIf
	//		Next
	//
	//		FreeTexture t
	//		FreeBrush b
	//
	//	Next
	//
	// EndIf

	EntityFX(renderbrushes, 1);

	FreeEntity(map);

	return world;

}

// RMESH STUFF;;;;

std::string StripFilename(const std::string &file) {
	int i = 0;
	std::string mi = "";
	int lastSlash = 0;
	if (Len(file) > 0) {
		for (i = 1; i <= Len(file); i++) {
			mi = Mid(file, i, 1);
			if (mi == "\\" || mi == "/") {
				lastSlash = i;
			}
		}
	}

	return Left(file, lastSlash);
}

int GetTextureFromCache(const std::string &name) {
	bbRef<Materials> tc;
	for (tc = bbFirst<Materials>(); tc != nullptr; tc = bbAfter(tc)) {
		if (tc->name == name) return tc->Diff;
	}
	return 0;
}

int GetBumpFromCache(const std::string &name) {
	bbRef<Materials> tc;
	for (tc = bbFirst<Materials>(); tc != nullptr; tc = bbAfter(tc)) {
		if (tc->name == name) return tc->Bump;
	}
	return 0;
}

bbRef<Materials> GetCache(const std::string &name) {
	bbRef<Materials> tc;
	for (tc = bbFirst<Materials>(); tc != nullptr; tc = bbAfter(tc)) {
		if (tc->name == name) return tc;
	}
	return nullptr;
}

void AddTextureToCache(int texture) {
	bbRef<Materials> tc = GetCache(StripPath(TextureName(texture)));
	if (tc == nullptr) {
		tc = bbNew<Materials>();
		tc->name = StripPath(TextureName(texture));
		if (BumpEnabled) {
			std::string temp = GetINIString("Data\\materials.ini", tc->name, "bump");
			if (temp != "") {
				tc->Bump = LoadTexture_Strict(temp);
				TextureBlend(tc->Bump, 6);
				TextureBumpEnvMat(tc->Bump, 0, 0, -0.012f);
				TextureBumpEnvMat(tc->Bump, 0, 1, -0.012f);
				TextureBumpEnvMat(tc->Bump, 1, 0, 0.012f);
				TextureBumpEnvMat(tc->Bump, 1, 1, 0.012f);
				TextureBumpEnvOffset(tc->Bump, 0.5f);
				TextureBumpEnvScale(tc->Bump, 1.0f);
			} else {
				tc->Bump = 0;
			}
		}
		tc->Diff = 0;
	}
	if (tc->Diff == 0) tc->Diff = texture;
}

void ClearTextureCache() {
	bbRef<Materials> tc;
	for (tc = bbFirst<Materials>(); tc != nullptr; tc = bbAfter(tc)) {
		if (tc->Diff != 0) FreeTexture(tc->Diff);
		if (tc->Bump != 0) FreeTexture(tc->Bump);
		bbDelete(tc);
	}
}

void FreeTextureCache() {
	bbRef<Materials> tc;
	for (tc = bbFirst<Materials>(); tc != nullptr; tc = bbAfter(tc)) {
		if (tc->Diff != 0) FreeTexture(tc->Diff);
		if (tc->Bump != 0) FreeTexture(tc->Bump);
		tc->Diff = 0;
		tc->Bump = 0;
	}
}

int LoadRMesh(std::string file, bbRef<RoomTemplates> rt) {
	int bumptex = 0, tb = 0, r = 0, g = 0, b = 0, cam = 0;
	float range = 0.0f, intensity = 0.0f, pitch = 0.0f, roll = 0.0f;
	std::string lcolor, angles;
	CatchErrors("Uncaught (LoadRMesh)");
	// generate a texture made of white
	int blankTexture = 0;
	blankTexture = CreateTexture(4, 4, 1, 1);
	ClsColor(255, 255, 255);
	SetBuffer(TextureBuffer(blankTexture));
	Cls();
	SetBuffer(BackBuffer());

	int pinkTexture = 0;
	pinkTexture = CreateTexture(4, 4, 1, 1);
	ClsColor(255, 255, 255);
	SetBuffer(TextureBuffer(pinkTexture));
	Cls();
	SetBuffer(BackBuffer());

	ClsColor(0, 0, 0);

	// read the file
	int f = ReadFile(file);
	int i = 0, j = 0, k = 0;
	float x = 0.0f, y = 0.0f, z = 0.0f, yaw = 0.0f;
	int vertex = 0;
	int temp1i = 0, temp2i = 0, temp3i = 0;
	float temp1 = 0.0f, temp2 = 0.0f, temp3 = 0.0f;
	std::string temp1s, temp2s;

	int collisionMeshes = CreatePivot();

	int hasTriggerBox = 0;

	for (i = 0; i <= 3; i++) { // reattempt up to 3 times
		if (f == 0) {
			f = ReadFile(file);
		} else {
			break;
		}
	}
	if (f == 0) RuntimeError("Error reading file " + Chr(34) + file + Chr(34));
	std::string isRMesh = ReadString(f);
	if (isRMesh == "RoomMesh") {
		// Continue
	} else if (isRMesh == "RoomMesh.HasTriggerBox") {
		hasTriggerBox = 1;
	} else {
		RuntimeError(Chr(34) + file + Chr(34) + " is Not RMESH (" + isRMesh + ")");
	}

	file = StripFilename(file);

	int count = 0, count2 = 0;

	// drawn meshes
	int Opaque = 0, Alpha = 0;

	Opaque = CreateMesh();
	Alpha = CreateMesh();

	count = ReadInt(f);
	int childMesh = 0;
	int surf = 0;
	bbVec<int, 3> tex;
	int brush = 0;

	int isAlpha = 0;

	float u = 0.0f, v = 0.0f;

	for (i = 1; i <= count; i++) { // drawn mesh
		childMesh = CreateMesh();

		surf = CreateSurface(childMesh);

		brush = CreateBrush();

		tex[0] = 0;
		tex[1] = 0;

		isAlpha = 0;
		for (j = 0; j <= 1; j++) {
			temp1i = ReadByte(f);
			if (temp1i != 0) {
				temp1s = ReadString(f);
				tex[j] = GetTextureFromCache(temp1s);
				if (tex[j] == 0) { // texture is not in cache
					if (int sel = 1; sel == int(temp1i < 3)) {
						tex[j] = LoadTexture(file + temp1s, 1);
					} else {
						tex[j] = LoadTexture(file + temp1s, 3);
					}

					if (tex[j] != 0) {
						if (temp1i == 1) TextureBlend(tex[j], 5);
						if (Instr(Lower(temp1s), "_lm") != 0) {
							TextureBlend(tex[j], 3);
						}
						AddTextureToCache(tex[j]);
					}

				}
				if (tex[j] != 0) {
					isAlpha = 2;
					if (temp1i == 3) isAlpha = 1;

					TextureCoords(tex[j], 1 - j);
				}
			}
		}

		if (isAlpha == 1) {
			if (tex[1] != 0) {
				TextureBlend(tex[1], 2);
				BrushTexture(brush, tex[1], 0, 0);
			} else {
				BrushTexture(brush, blankTexture, 0, 0);
			}
		} else {
			if (tex[0] != 0 && tex[1] != 0) {
				bumptex = GetBumpFromCache(StripPath(TextureName(tex[1])));
				// If bumptex<>0 Then
				//	DebugLog StripPath(TextureName(bumptex))
				//	Stop
				// EndIf
				for (j = 0; j <= 1; j++) {
					BrushTexture(brush, tex[j], 0, j + 1 + int(bumptex != 0));
				}

				BrushTexture(brush, AmbientLightRoomTex, 0);
				if (bumptex != 0) {
					BrushTexture(brush, bumptex, 0, 1);
				}
			} else {
				for (j = 0; j <= 1; j++) {
					if (tex[j] != 0) {
						BrushTexture(brush, tex[j], 0, j);
					} else {
						BrushTexture(brush, blankTexture, 0, j);
					}
				}
			}
		}

		surf = CreateSurface(childMesh);

		if (isAlpha > 0) PaintSurface(surf, brush);

		FreeBrush(brush);
		brush = 0;

		count2 = ReadInt(f); // vertices

		for (j = 1; j <= count2; j++) {
			// world coords
			x = ReadFloat(f);
			y = ReadFloat(f);
			z = ReadFloat(f);
			vertex = AddVertex(surf, x, y, z);

			// texture coords
			for (k = 0; k <= 1; k++) {
				u = ReadFloat(f);
				v = ReadFloat(f);
				VertexTexCoords(surf, vertex, u, v, 0.0f, k);
			}

			// colors
			temp1i = ReadByte(f);
			temp2i = ReadByte(f);
			temp3i = ReadByte(f);
			VertexColor(surf, vertex, float(temp1i), float(temp2i), float(temp3i), 1.0f);
		}

		count2 = ReadInt(f); // polys
		for (j = 1; j <= count2; j++) {
			temp1i = ReadInt(f);
			temp2i = ReadInt(f);
			temp3i = ReadInt(f);
			AddTriangle(surf, temp1i, temp2i, temp3i);
		}

		if (isAlpha == 1) {
			AddMesh(childMesh, Alpha);
			EntityAlpha(childMesh, 0.0f);
		} else {
			AddMesh(childMesh, Opaque);
			EntityParent(childMesh, collisionMeshes);
			EntityAlpha(childMesh, 0.0f);
			EntityType(childMesh, HIT_MAP);
			EntityPickMode(childMesh, 2);

			// make collision double-sided
			int flipChild = CopyMesh(childMesh);
			FlipMesh(flipChild);
			AddMesh(flipChild, childMesh);
			FreeEntity(flipChild);
		}

	}

	int hiddenMesh = 0;
	hiddenMesh = CreateMesh();

	count = ReadInt(f); // invisible collision mesh
	for (i = 1; i <= count; i++) {
		surf = CreateSurface(hiddenMesh);
		count2 = ReadInt(f); // vertices
		for (j = 1; j <= count2; j++) {
			// world coords
			x = ReadFloat(f);
			y = ReadFloat(f);
			z = ReadFloat(f);
			vertex = AddVertex(surf, x, y, z);
		}

		count2 = ReadInt(f); // polys
		for (j = 1; j <= count2; j++) {
			temp1i = ReadInt(f);
			temp2i = ReadInt(f);
			temp3i = ReadInt(f);
			AddTriangle(surf, temp1i, temp2i, temp3i);
			AddTriangle(surf, temp1i, temp3i, temp2i);
		}
	}

	// trigger boxes
	if (hasTriggerBox) {
		DebugLog("TriggerBoxEnable");
		rt->TempTriggerboxAmount = ReadInt(f);
		for (tb = 0; tb <= rt->TempTriggerboxAmount - 1; tb++) {
			rt->TempTriggerbox[tb] = CreateMesh(rt->obj);
			count = ReadInt(f);
			for (i = 1; i <= count; i++) {
				surf = CreateSurface(rt->TempTriggerbox[tb]);
				count2 = ReadInt(f);
				for (j = 1; j <= count2; j++) {
					x = ReadFloat(f);
					y = ReadFloat(f);
					z = ReadFloat(f);
					vertex = AddVertex(surf, x, y, z);
				}
				count2 = ReadInt(f);
				for (j = 1; j <= count2; j++) {
					temp1i = ReadInt(f);
					temp2i = ReadInt(f);
					temp3i = ReadInt(f);
					AddTriangle(surf, temp1i, temp2i, temp3i);
					AddTriangle(surf, temp1i, temp3i, temp2i);
				}
			}
			rt->TempTriggerboxName[tb] = ReadString(f);
		}
	}

	count = ReadInt(f); // point entities
	for (i = 1; i <= count; i++) {
		temp1s = ReadString(f);
		if (temp1s == "screen") {
			temp1 = ReadFloat(f) * RoomScale;
			temp2 = ReadFloat(f) * RoomScale;
			temp3 = ReadFloat(f) * RoomScale;

			temp2s = ReadString(f);

			if (bbNe(temp1, 0.0f) || bbNe(temp2, 0.0f) || bbNe(temp3, 0.0f)) {
				bbRef<TempScreens> ts = bbNew<TempScreens>();
				ts->x = temp1;
				ts->y = temp2;
				ts->z = temp3;
				ts->imgpath = temp2s;
				ts->roomtemplate = rt;
			}

		} else if (temp1s == "waypoint") {
			temp1 = ReadFloat(f) * RoomScale;
			temp2 = ReadFloat(f) * RoomScale;
			temp3 = ReadFloat(f) * RoomScale;

			bbRef<TempWayPoints> w = bbNew<TempWayPoints>();
			w->roomtemplate = rt;
			w->x = temp1;
			w->y = temp2;
			w->z = temp3;

		} else if (temp1s == "light") {
			temp1 = ReadFloat(f) * RoomScale;
			temp2 = ReadFloat(f) * RoomScale;
			temp3 = ReadFloat(f) * RoomScale;

			if (bbNe(temp1, 0.0f) || bbNe(temp2, 0.0f) || bbNe(temp3, 0.0f)) {
				range = ReadFloat(f) / 2000.0f;
				lcolor = ReadString(f);
				intensity = Min(ReadFloat(f) * 0.8f, 1.0f);
				r = bbInt(float(bbInt(Piece(lcolor, 1, " "))) * intensity);
				g = bbInt(float(bbInt(Piece(lcolor, 2, " "))) * intensity);
				b = bbInt(float(bbInt(Piece(lcolor, 3, " "))) * intensity);

				AddTempLight(rt, temp1, temp2, temp3, 2, range, r, g, b);
			} else {
				ReadFloat(f);
				ReadString(f);
				ReadFloat(f);
			}

		} else if (temp1s == "spotlight") {
			temp1 = ReadFloat(f) * RoomScale;
			temp2 = ReadFloat(f) * RoomScale;
			temp3 = ReadFloat(f) * RoomScale;

			if (bbNe(temp1, 0.0f) || bbNe(temp2, 0.0f) || bbNe(temp3, 0.0f)) {
				range = ReadFloat(f) / 2000.0f;
				lcolor = ReadString(f);
				intensity = Min(ReadFloat(f) * 0.8f, 1.0f);
				r = bbInt(float(bbInt(Piece(lcolor, 1, " "))) * intensity);
				g = bbInt(float(bbInt(Piece(lcolor, 2, " "))) * intensity);
				b = bbInt(float(bbInt(Piece(lcolor, 3, " "))) * intensity);

				bbRef<LightTemplates> lt = AddTempLight(rt, temp1, temp2, temp3, 2, range, r, g, b);
				angles = ReadString(f);
				pitch = bbFloat(Piece(angles, 1, " "));
				yaw = bbFloat(Piece(angles, 2, " "));
				lt->pitch = pitch;
				lt->yaw = yaw;

				lt->innerconeangle = ReadInt(f);
				lt->outerconeangle = float(ReadInt(f));
			} else {
				ReadFloat(f);
				ReadString(f);
				ReadFloat(f);
				ReadString(f);
				ReadInt(f);
				ReadInt(f);
			}

		} else if (temp1s == "soundemitter") {
			temp1i = 0;

			for (j = 0; j <= MaxRoomEmitters - 1; j++) {
				if (rt->TempSoundEmitter[j] == 0) {
					rt->TempSoundEmitterX[j] = ReadFloat(f) * RoomScale;
					rt->TempSoundEmitterY[j] = ReadFloat(f) * RoomScale;
					rt->TempSoundEmitterZ[j] = ReadFloat(f) * RoomScale;
					rt->TempSoundEmitter[j] = ReadInt(f);

					rt->TempSoundEmitterRange[j] = ReadFloat(f);
					temp1i = 1;
					break;
				}
			}

			if (temp1i == 0) {
				ReadFloat(f);
				ReadFloat(f);
				ReadFloat(f);
				ReadInt(f);
				ReadFloat(f);
			}

		} else if (temp1s == "playerstart") {
			temp1 = ReadFloat(f);
			temp2 = ReadFloat(f);
			temp3 = ReadFloat(f);

			angles = ReadString(f);
			pitch = bbFloat(Piece(angles, 1, " "));
			yaw = bbFloat(Piece(angles, 2, " "));
			roll = bbFloat(Piece(angles, 3, " "));
			if (cam) {
				PositionEntity(cam, temp1, temp2, temp3);
				RotateEntity(cam, pitch, yaw, roll);
			}
		} else if (temp1s == "model") {
			file = ReadString(f);
			if (file != "") {
				int model = CreatePropObj("GFX\\Map\\Props\\" + file); // LoadMesh("GFX\Map\Props\"+file)

				temp1 = ReadFloat(f);
				temp2 = ReadFloat(f);
				temp3 = ReadFloat(f);
				PositionEntity(model, temp1, temp2, temp3);

				temp1 = ReadFloat(f);
				temp2 = ReadFloat(f);
				temp3 = ReadFloat(f);
				RotateEntity(model, temp1, temp2, temp3);

				temp1 = ReadFloat(f);
				temp2 = ReadFloat(f);
				temp3 = ReadFloat(f);
				ScaleEntity(model, temp1, temp2, temp3);

				EntityParent(model, Opaque);
				EntityType(model, HIT_MAP);
				EntityPickMode(model, 2);
			} else {
				DebugLog("file = 0");
				temp1 = ReadFloat(f);
				temp2 = ReadFloat(f);
				temp3 = ReadFloat(f);
				DebugLog(bbStr(temp1) + ", " + bbStr(temp2) + ", " + bbStr(temp3));

				// Stop
			}
		}
	}

	int obj = 0;

	temp1i = CopyMesh(Alpha);
	FlipMesh(temp1i);
	AddMesh(temp1i, Alpha);
	FreeEntity(temp1i);

	if (brush != 0) FreeBrush(brush);

	AddMesh(Alpha, Opaque);
	FreeEntity(Alpha);

	EntityFX(Opaque, 3);

	EntityAlpha(hiddenMesh, 0.0f);
	EntityAlpha(Opaque, 1.0f);

	// EntityType Opaque,HIT_MAP
	EntityType(hiddenMesh, HIT_MAP);
	FreeTexture(blankTexture);

	// AddMesh hiddenMesh,BigRoomMesh

	obj = CreatePivot();
	CreatePivot(obj); // skip "meshes" object
	EntityParent(Opaque, obj);
	EntityParent(hiddenMesh, obj);
	CreatePivot(obj); // skip "pointentites" object
	CreatePivot(obj); // skip "solidentites" object
	EntityParent(collisionMeshes, obj);

	CloseFile(f);

	CatchErrors("LoadRMesh");
	return obj;

}

// -----------;;;;

std::string StripPath(const std::string &file) {
	int i = 0;
	std::string mi;
	std::string name = "";
	if (Len(file) > 0) {
		for (i = Len(file); i >= 1; i--) {
			mi = Mid(file, i, 1);
			if (mi == "\\" || mi == "/") return name;

			name = mi + name;
		}

	}

	return name;
}

std::string Piece(std::string s, int entry, const std::string &char_) {
	int n = 0, p = 0;
	std::string a;
	while (Instr(s, char_ + char_)) {
		s = Replace(s, char_ + char_, char_);
	}
	for (n = 1; n <= entry - 1; n++) {
		p = Instr(s, char_);
		s = Right(s, Len(s) - p);
	}
	p = Instr(s, char_);
	if (p < 1) {
		a = s;
	} else {
		a = Left(s, p - 1);
	}
	return a;
}

std::string KeyValue(int entity, std::string key, const std::string &defaultvalue) {
	std::string properties, test, testkey, value;
	int p = 0;
	properties = EntityName(entity);
	properties = Replace(properties, Chr(13), "");
	key = Lower(key);
	for (;;) {
		p = Instr(properties, Chr(10));
		if (p) {
			test = Left(properties, p - 1);
		} else {
			test = properties;
		}
		testkey = Piece(test, 1, "=");
		testkey = Trim(testkey);
		testkey = Replace(testkey, Chr(34), "");
		testkey = Lower(testkey);
		if (testkey == key) {
			value = Piece(test, 2, "=");
			value = Trim(value);
			value = Replace(value, Chr(34), "");
			return value;
		}
		if (!p) return defaultvalue;
		properties = Right(properties, Len(properties) - p);
	}
	return "";
}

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
				} else if (sel == ROOM2 || sel == ROOM2C) {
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

void FillRoom(bbRef<Rooms> r) {
	bbRef<Emitters> em;
	int Glasstex = 0, n = 0, temp = 0, tex = 0, chance_ = 0, temp3 = 0, msh = 0, tempint = 0, sf = 0, b = 0, t = 0, terrain = 0, entity = 0, newlt = 0;
	float x = 0.0f, z = 0.0f, dz = 0.0f, y = 0.0f, angle = 0.0f, scale = 0.0f;
	bbRef<WayPoints> w, w2;
	std::string tempstr, tempstr2, texname;
	bbRef<LightTemplates> lt;
	bbRef<TempScreens> ts;
	bbRef<TempWayPoints> tw;
	CatchErrors("Uncaught (FillRoom)");
	bbRef<Doors> d, d2;
	bbRef<SecurityCams> sc;
	bbRef<Decals> de;
	bbRef<Rooms> r2;
	bbRef<SecurityCams> sc2;
	bbRef<Items> it;
	int i = 0;
	int xtemp = 0, ytemp = 0, ztemp = 0;

	int t1 = 0; // , Bump

	do { // flat else-if chain
		if (r->RoomTemplate->Name == "room860") {
			// [Block]
			// the wooden door
			r->Objects[2] = LoadMesh_Strict("GFX\\map\\forest\\door_frame.b3d");
			PositionEntity(r->Objects[2], r->x + 184.0f * RoomScale, 0.0f, r->z, 1);
			ScaleEntity(r->Objects[2], 45.0f * RoomScale, 45.0f * RoomScale, 80.0f * RoomScale, 1);
			EntityParent(r->Objects[2], r->obj);

			r->Objects[3] = LoadMesh_Strict("GFX\\map\\forest\\door.b3d");
			PositionEntity(r->Objects[3], r->x + 112.0f * RoomScale, 0.0f, r->z + 0.05f, 1);
			EntityType(r->Objects[3], HIT_MAP);

			ScaleEntity(r->Objects[3], 46.0f * RoomScale, 45.0f * RoomScale, 46.0f * RoomScale, 1);
			EntityParent(r->Objects[3], r->obj);

			r->Objects[4] = CopyEntity(r->Objects[3]);
			PositionEntity(r->Objects[4], r->x + 256.0f * RoomScale, 0.0f, r->z - 0.05f, 1);
			RotateEntity(r->Objects[4], 0.0f, 180.0f, 0.0f);
			ScaleEntity(r->Objects[4], 46.0f * RoomScale, 45.0f * RoomScale, 46.0f * RoomScale, 1);
			EntityParent(r->Objects[4], r->obj);

			//			;DrawPortal stuff
			//			Local dp.DrawPortal = CreateDrawPortal(r\x + 184.0 * RoomScale,164.25*RoomScale,r\z,0.0,0.0,0.0,328.5*RoomScale,328.5*RoomScale);,r\x,r\y+5.2,r\z,0.0,0.0,0.0)
			//			r\dp=dp
			//			EntityParent dp\portal,r\obj
			//
			//			CameraClsColor dp\cam,98,133,162
			//			CameraRange dp\cam,RoomScale,8.0
			//			CameraFogRange dp\cam,0.5,8.0
			//			CameraFogColor dp\cam,98,133,162
			//			CameraFogMode dp\cam,1

			// doors to observation booth
			d = CreateDoor(r->zone, r->x + 928.0f * RoomScale, 0.0f, r->z + 640.0f * RoomScale, 0.0f, r, 0, 0, 0, "ABCD");
			d = CreateDoor(r->zone, r->x + 928.0f * RoomScale, 0.0f, r->z - 640.0f * RoomScale, 0.0f, r, 1, 0, 0, "ABCD");
			d->AutoClose = 0;

			// doors to the room itself
			d = CreateDoor(r->zone, r->x + 416.0f * RoomScale, 0.0f, r->z - 640.0f * RoomScale, 0.0f, r, 0, 0, 1);
			d = CreateDoor(r->zone, r->x + 416.0f * RoomScale, 0.0f, r->z + 640.0f * RoomScale, 0.0f, r, 0, 0, 1);

			// the forest
			if (I_Zone->HasCustomForest == 0) {
				bbRef<Forest> fr = bbNew<Forest>();
				r->fr = fr;
				GenForestGrid(fr);
				PlaceForest(fr, r->x, r->y + 30.0f, r->z, r);
			}
			// EntityParent fr\Forest_Pivot,r\obj

			//			PositionEntity dp\cam,EntityX(fr\Door[0],True),r\y+31.0,EntityZ(fr\Door[0],True),True
			//			dp\camyaw=EntityYaw(fr\Door[0],True)
			//			RotateEntity dp\cam, 0, dp\camyaw, 0, True
			//			MoveEntity dp\cam, 0,0,0.5
			//
			//			;place the camera at the door
			//			For xtemp=0 To -1;gridsize-1
			//				If fr\grid[xtemp+((gridsize-1)*gridsize)]=3 Then
			//					PositionEntity dp\cam,r\x+(xtemp*8.0),r\y+30.5,r\z+((gridsize-2)*8.0)+0.2,True
			//					;make the camera point the right way
			//					ytemp=CreatePivot(r\obj)
			//					ztemp=CreatePivot()
			//					PositionEntity ytemp,EntityX(dp\cam,True),EntityY(dp\cam,True),EntityZ(dp\cam,True),True
			//					PositionEntity ztemp,EntityX(dp\cam,True),EntityY(dp\cam,True),EntityZ(dp\cam,True),True
			//					TranslateEntity ztemp,0.0,0.0,-10.0,True
			//					PointEntity ytemp,ztemp
			//					dp\campitch=EntityPitch(ytemp)
			//					dp\camyaw=EntityYaw(ytemp)
			//					r\Objects[4]=ytemp : ytemp = 0
			//					FreeEntity ztemp : ztemp = 0
			//				EndIf
			//			Next
			//
			//			EntityParent dp\cam,fr\Forest_Pivot

			it = CreateItem("Document SCP-860-1", "paper", r->x + 672.0f * RoomScale, r->y + 176.0f * RoomScale, r->z + 335.0f * RoomScale);
			RotateEntity(it->collider, 0.0f, float(r->angle + 10), 0.0f);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Document SCP-860", "paper", r->x + 1152.0f * RoomScale, r->y + 176.0f * RoomScale, r->z - 384.0f * RoomScale);
			RotateEntity(it->collider, 0.0f, float(r->angle + 170), 0.0f);
			EntityParent(it->collider, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "lockroom") {
			// [Block]
			d = CreateDoor(r->zone, r->x - 736.0f * RoomScale, 0.0f, r->z - 104.0f * RoomScale, 0.0f, r, 1);
			d->timer = 70 * 5;
			d->AutoClose = 0;
			d->open = 0;

			EntityParent(d->buttons[0], 0);
			PositionEntity(d->buttons[0], r->x - 288.0f * RoomScale, 0.7f, r->z - 640.0f * RoomScale);
			EntityParent(d->buttons[0], r->obj);

			FreeEntity(d->buttons[1]);
			d->buttons[1] = 0;

			d2 = CreateDoor(r->zone, r->x + 104.0f * RoomScale, 0.0f, r->z + 736.0f * RoomScale, 270.0f, r, 1);
			d2->timer = 70 * 5;
			d2->AutoClose = 0;
			d2->open = 0;
			EntityParent(d2->buttons[0], 0);
			PositionEntity(d2->buttons[0], r->x + 640.0f * RoomScale, 0.7f, r->z + 288.0f * RoomScale);
			RotateEntity(d2->buttons[0], 0.0f, 90.0f, 0.0f);
			EntityParent(d2->buttons[0], r->obj);

			FreeEntity(d2->buttons[1]);
			d2->buttons[1] = 0;

			d->LinkedDoor = d2;
			d2->LinkedDoor = d;

			sc = CreateSecurityCam(r->x - 688.0f * RoomScale, r->y + 384.0f * RoomScale, r->z + 688.0f * RoomScale, r, 1);
			sc->angle = 225.0f;
			sc->turn = 45.0f;
			sc->ScrTexture = 1;
			EntityTexture(sc->ScrObj, ScreenTexs[sc->ScrTexture]);

			TurnEntity(sc->CameraObj, 40.0f, 0.0f, 0.0f);
			EntityParent(sc->obj, r->obj);

			PositionEntity(sc->ScrObj, r->x + 668.0f * RoomScale, 1.1f, r->z - 96.0f * RoomScale);
			TurnEntity(sc->ScrObj, 0.0f, 90.0f, 0.0f);
			EntityParent(sc->ScrObj, r->obj);

			sc = CreateSecurityCam(r->x - 112.0f * RoomScale, r->y + 384.0f * RoomScale, r->z + 112.0f * RoomScale, r, 1);
			sc->angle = 45.0f;
			sc->turn = 45.0f;
			sc->ScrTexture = 1;
			EntityTexture(sc->ScrObj, ScreenTexs[sc->ScrTexture]);

			TurnEntity(sc->CameraObj, 40.0f, 0.0f, 0.0f);
			EntityParent(sc->obj, r->obj);

			PositionEntity(sc->ScrObj, r->x + 96.0f * RoomScale, 1.1f, r->z - 668.0f * RoomScale);
			EntityParent(sc->ScrObj, r->obj);

			em = CreateEmitter(r->x - 175.0f * RoomScale, 370.0f * RoomScale, r->z + 656.0f * RoomScale, 0);
			TurnEntity(em->Obj, 90.0f, 0.0f, 0.0f, 1);
			EntityParent(em->Obj, r->obj);
			em->RandAngle = 20.0f;
			em->Speed = 0.05f;
			em->SizeChange = 0.007f;
			em->Achange = -0.006f;
			em->Gravity = -0.24f;

			em = CreateEmitter(r->x - 655.0f * RoomScale, 370.0f * RoomScale, r->z + 240.0f * RoomScale, 0);
			TurnEntity(em->Obj, 90.0f, 0.0f, 0.0f, 1);
			EntityParent(em->Obj, r->obj);
			em->RandAngle = 20.0f;
			em->Speed = 0.05f;
			em->SizeChange = 0.007f;
			em->Achange = -0.006f;
			em->Gravity = -0.24f;

			// This needs more work
			// dem.DevilEmitters = CreateDevilEmitter(r\x-175.0*RoomScale,r\y+370.0*RoomScale,r\z+656.0*RoomScale,r,2)
			// dem\isDeconGas = True
			// dem.DevilEmitters = CreateDevilEmitter(r\x-655.0*RoomScale,r\y+370.0*RoomScale,r\z+240.0*RoomScale,r,2)
			// dem\isDeconGas = True
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "lockroom2") {
			// [Block]
			for (i = 0; i <= 5; i++) {
				float tmp = Rnd(0.0f, 0.001f);
				float tmp2 = Rnd(-392.0f, 520.0f);
				float tmp3 = Rnd(360.0f);
				float tmp4 = Rnd(-392.0f, 520.0f);
				de = CreateDecal(Rand(2, 3), r->x + tmp4 * RoomScale, 3.0f * RoomScale + tmp, r->z + tmp2 * RoomScale, 90.0f, tmp3, 0.0f);
				de->Size = Rnd(0.3f, 0.6f);
				ScaleSprite(de->obj, de->Size, de->Size);
				float tmp5 = Rnd(0.0f, 0.001f);
				float tmp6 = Rnd(-392.0f, 520.0f);
				float tmp7 = Rnd(360.0f);
				float tmp8 = Rnd(-392.0f, 520.0f);
				de = CreateDecal(Rand(15, 16), r->x + tmp8 * RoomScale, 3.0f * RoomScale + tmp5, r->z + tmp6 * RoomScale, 90.0f, tmp7, 0.0f);
				de->Size = Rnd(0.1f, 0.6f);
				ScaleSprite(de->obj, de->Size, de->Size);
				float tmp9 = Rnd(0.0f, 0.001f);
				float tmp10 = Rnd(-0.5f, 0.5f);
				float tmp11 = Rnd(360.0f);
				float tmp12 = Rnd(-0.5f, 0.5f);
				de = CreateDecal(Rand(15, 16), r->x + tmp12, 3.0f * RoomScale + tmp9, r->z + tmp10, 90.0f, tmp11, 0.0f);
				de->Size = Rnd(0.1f, 0.6f);
				ScaleSprite(de->obj, de->Size, de->Size);
			}

			sc = CreateSecurityCam(r->x + 512.0f * RoomScale, r->y + 384.0f * RoomScale, r->z + 384.0f * RoomScale, r, 1);
			sc->angle = 135.0f;
			sc->turn = 45.0f;
			TurnEntity(sc->CameraObj, 40.0f, 0.0f, 0.0f);
			EntityParent(sc->obj, r->obj);

			PositionEntity(sc->ScrObj, r->x + 668.0f * RoomScale, 1.1f, r->z - 96.0f * RoomScale);
			TurnEntity(sc->ScrObj, 0.0f, 90.0f, 0.0f);
			EntityParent(sc->ScrObj, r->obj);

			sc = CreateSecurityCam(r->x - 384.0f * RoomScale, r->y + 384.0f * RoomScale, r->z - 512.0f * RoomScale, r, 1);
			sc->angle = 315.0f;
			sc->turn = 45.0f;

			TurnEntity(sc->CameraObj, 40.0f, 0.0f, 0.0f);
			EntityParent(sc->obj, r->obj);

			PositionEntity(sc->ScrObj, r->x + 96.0f * RoomScale, 1.1f, r->z - 668.0f * RoomScale);
			EntityParent(sc->ScrObj, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "gatea") {
			// [Block]
			r->RoomDoors[2] = CreateDoor(r->zone, r->x - 4064.0f * RoomScale, r->y - 1280.0f * RoomScale, r->z + 3952.0f * RoomScale, 0.0f, r, 0);
			r->RoomDoors[2]->AutoClose = 0;
			r->RoomDoors[2]->open = 0;

			d2 = CreateDoor(r->zone, r->x, r->y, r->z - 1024.0f * RoomScale, 0.0f, r, 0);
			d2->AutoClose = 0;
			d2->open = 0;
			d2->locked = 1;

			d2 = CreateDoor(r->zone, r->x - 1440.0f * RoomScale, r->y - 480.0f * RoomScale, r->z + 2328.0f * RoomScale, 0.0f, r, 0, 0, 2);
			if (SelectedEnding == "A2") {
				d2->AutoClose = 0;
				d2->open = 1;
				d2->locked = 1;
			} else {
				d2->AutoClose = 0;
				d2->open = 0;
				d2->locked = 0;
			}
			PositionEntity(d2->buttons[0], r->x - 1320.0f * RoomScale, EntityY(d2->buttons[0], 1), r->z + 2288.0f * RoomScale, 1);
			PositionEntity(d2->buttons[1], r->x - 1584.0f * RoomScale, EntityY(d2->buttons[0], 1), r->z + 2488.0f * RoomScale, 1);
			RotateEntity(d2->buttons[1], 0.0f, 90.0f, 0.0f, 1);

			d2 = CreateDoor(r->zone, r->x - 1440.0f * RoomScale, r->y - 480.0f * RoomScale, r->z + 4352.0f * RoomScale, 0.0f, r, 0, 0, 2);
			if (SelectedEnding == "A2") {
				d2->AutoClose = 0;
				d2->open = 1;
				d2->locked = 1;
			} else {
				d2->AutoClose = 0;
				d2->open = 0;
				d2->locked = 0;
			}
			PositionEntity(d2->buttons[0], r->x - 1320.0f * RoomScale, EntityY(d2->buttons[0], 1), r->z + 4384.0f * RoomScale, 1);
			RotateEntity(d2->buttons[0], 0.0f, 180.0f, 0.0f, 1);
			PositionEntity(d2->buttons[1], r->x - 1584.0f * RoomScale, EntityY(d2->buttons[0], 1), r->z + 4232.0f * RoomScale, 1);
			RotateEntity(d2->buttons[1], 0.0f, 90.0f, 0.0f, 1);

			for (r2 = bbFirst<Rooms>(); r2 != nullptr; r2 = bbAfter(r2)) {
				if (r2->RoomTemplate->Name == "exit1") {
					r->Objects[1] = r2->Objects[1];
					r->Objects[2] = r2->Objects[2];
				} else if (r2->RoomTemplate->Name == "gateaentrance") {
					// ylempi hissi
					r->RoomDoors[1] = CreateDoor(0, r->x + 1544.0f * RoomScale, r->y, r->z - 64.0f * RoomScale, 90.0f, r, 0, 3);
					r->RoomDoors[1]->AutoClose = 0;
					r->RoomDoors[1]->open = 0;
					PositionEntity(r->RoomDoors[1]->buttons[0], r->x + 1584.0f * RoomScale, EntityY(r->RoomDoors[1]->buttons[0], 1), r->z + 80.0f * RoomScale, 1);
					PositionEntity(r->RoomDoors[1]->buttons[1], r->x + 1456.0f * RoomScale, EntityY(r->RoomDoors[1]->buttons[1], 1), r->z - 208.0f * RoomScale, 1);
					r2->Objects[1] = CreatePivot();
					PositionEntity(r2->Objects[1], r->x + 1848.0f * RoomScale, r->y + 240.0f * RoomScale, r->z - 64.0f * RoomScale, 1);
					EntityParent(r2->Objects[1], r->obj);
				}
			}

			// 106:n spawnpoint
			r->Objects[3] = CreatePivot();
			PositionEntity(r->Objects[3], r->x + 1216.0f * RoomScale, r->y, r->z + 2112.0f * RoomScale, 1);
			EntityParent(r->Objects[3], r->obj);

			// sillan loppup??
			r->Objects[4] = CreatePivot();
			PositionEntity(r->Objects[4], r->x, r->y + 96.0f * RoomScale, r->z + 6400.0f * RoomScale, 1);
			EntityParent(r->Objects[4], r->obj);

			// vartiotorni 1
			r->Objects[5] = CreatePivot();
			PositionEntity(r->Objects[5], r->x + 1784.0f * RoomScale, r->y + 2124.0f * RoomScale, r->z + 4512.0f * RoomScale, 1);
			EntityParent(r->Objects[5], r->obj);

			// vartiotorni 2
			r->Objects[6] = CreatePivot();
			PositionEntity(r->Objects[6], r->x - 5048.0f * RoomScale, r->y + 1912.0f * RoomScale, r->z + 4656.0f * RoomScale, 1);
			EntityParent(r->Objects[6], r->obj);

			// sillan takareuna
			r->Objects[7] = CreatePivot();
			PositionEntity(r->Objects[7], r->x + 1824.0f * RoomScale, r->y + 224.0f * RoomScale, r->z + 7056.0f * RoomScale, 1);
			EntityParent(r->Objects[7], r->obj);

			// sillan takareuna2
			r->Objects[8] = CreatePivot();
			PositionEntity(r->Objects[8], r->x - 1824.0f * RoomScale, r->y + 224.0f * RoomScale, r->z + 7056.0f * RoomScale, 1);
			EntityParent(r->Objects[8], r->obj);

			// "valopyssy"
			r->Objects[9] = CreatePivot();
			PositionEntity(r->Objects[9], r->x + 2624.0f * RoomScale, r->y + 992.0f * RoomScale, r->z + 6157.0f * RoomScale, 1);
			EntityParent(r->Objects[9], r->obj);
			// objects[10] = valopyssyn yl?osa

			// tunnelin loppu
			r->Objects[11] = CreatePivot();
			PositionEntity(r->Objects[11], r->x - 4064.0f * RoomScale, r->y - 1248.0f * RoomScale, r->z - 1696.0f * RoomScale, 1);
			EntityParent(r->Objects[11], r->obj);

			r->Objects[13] = LoadMesh_Strict("GFX\\map\\gateawall1.b3d", r->obj);
			PositionEntity(r->Objects[13], r->x - 4308.0f * RoomScale, r->y - 1045.0f * RoomScale, r->z + 544.0f * RoomScale, 1);
			EntityColor(r->Objects[13], 25.0f, 25.0f, 25.0f);
			EntityType(r->Objects[13], HIT_MAP);
			// EntityFX(r\Objects[13],1)

			r->Objects[14] = LoadMesh_Strict("GFX\\map\\gateawall2.b3d", r->obj);
			PositionEntity(r->Objects[14], r->x - 3820.0f * RoomScale, r->y - 1045.0f * RoomScale, r->z + 544.0f * RoomScale, 1);
			EntityColor(r->Objects[14], 25.0f, 25.0f, 25.0f);
			EntityType(r->Objects[14], HIT_MAP);
			// EntityFX(r\Objects[14],1)

			r->Objects[15] = CreatePivot(r->obj);
			PositionEntity(r->Objects[15], r->x - 3568.0f * RoomScale, r->y - 1089.0f * RoomScale, r->z + 4944.0f * RoomScale, 1);

			r->Objects[16] = LoadMesh_Strict("GFX\\map\\gatea_hitbox1.b3d", r->obj);
			EntityPickMode(r->Objects[16], 2);
			EntityType(r->Objects[16], HIT_MAP);
			EntityAlpha(r->Objects[16], 0.0f);

			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "gateaentrance") {
			// [Block]
			// alempi hissi
			r->RoomDoors[0] = CreateDoor(0, r->x + 744.0f * RoomScale, 0.0f, r->z + 512.0f * RoomScale, 90.0f, r, 1, 3);
			r->RoomDoors[0]->AutoClose = 0;
			r->RoomDoors[0]->open = 1;
			PositionEntity(r->RoomDoors[0]->buttons[1], r->x + 688.0f * RoomScale, EntityY(r->RoomDoors[0]->buttons[1], 1), r->z + 368.0f * RoomScale, 1);
			PositionEntity(r->RoomDoors[0]->buttons[0], r->x + 784.0f * RoomScale, EntityY(r->RoomDoors[0]->buttons[0], 1), r->z + 656.0f * RoomScale, 1);
			r->Objects[0] = CreatePivot();
			PositionEntity(r->Objects[0], r->x + 1048.0f * RoomScale, 0.0f, r->z + 512.0f * RoomScale, 1);
			EntityParent(r->Objects[0], r->obj);

			r->RoomDoors[1] = CreateDoor(r->zone, r->x, 0.0f, r->z - 360.0f * RoomScale, 0.0f, r, 0, 1, 5);
			r->RoomDoors[1]->dir = 1;
			r->RoomDoors[1]->AutoClose = 0;
			r->RoomDoors[1]->open = 0;
			PositionEntity(r->RoomDoors[1]->buttons[1], r->x + 416.0f * RoomScale, EntityY(r->RoomDoors[0]->buttons[1], 1), r->z - 576.0f * RoomScale, 1);
			RotateEntity(r->RoomDoors[1]->buttons[1], 0.0f, float(r->angle - 90), 0.0f, 1);
			PositionEntity(r->RoomDoors[1]->buttons[0], r->x, 20.0f, r->z, 1);

			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "exit1") {
			// [Block]
			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x + 4356.0f * RoomScale, 9767.0f * RoomScale, r->z + 2588.0f * RoomScale, 1);

			r->RoomDoors[4] = CreateDoor(r->zone, r->x, 0.0f, r->z - 320.0f * RoomScale, 0.0f, r, 0, 1, 5);
			r->RoomDoors[4]->dir = 1;
			r->RoomDoors[4]->AutoClose = 0;
			r->RoomDoors[4]->open = 0;
			PositionEntity(r->RoomDoors[4]->buttons[1], r->x + 352.0f * RoomScale, 0.7f, r->z - 528.0f * RoomScale, 1);
			RotateEntity(r->RoomDoors[4]->buttons[1], 0.0f, float(r->angle - 90), 0.0f, 1);
			PositionEntity(r->RoomDoors[4]->buttons[0], r->x, 7.0f, r->z, 1);

			// k?yt?v?n takaosa
			r->Objects[3] = CreatePivot();
			PositionEntity(r->Objects[3], r->x - 7680.0f * RoomScale, 10992.0f * RoomScale, r->z - 27048.0f * RoomScale, 1);
			EntityParent(r->Objects[3], r->obj);

			// oikean puolen watchpoint 1
			r->Objects[4] = CreatePivot();
			PositionEntity(r->Objects[4], r->x + 5203.36f * RoomScale, 12128.0f * RoomScale, r->z - 1739.19f * RoomScale, 1);
			EntityParent(r->Objects[4], r->obj);
			// oikean puolen watchpoint 2
			r->Objects[5] = CreatePivot();
			PositionEntity(r->Objects[5], r->x + 4363.02f * RoomScale, 10536.0f * RoomScale, r->z + 2766.16f * RoomScale, 1);
			EntityParent(r->Objects[5], r->obj);
			// vasemman puolen watchpoint 1
			r->Objects[6] = CreatePivot();
			PositionEntity(r->Objects[6], r->x + 5192.0f * RoomScale, 12192.0f * RoomScale, r->z - 1760.0f * RoomScale, 1);
			EntityParent(r->Objects[6], r->obj);
			// vasemman puolen watchpoint 2
			r->Objects[7] = CreatePivot();
			PositionEntity(r->Objects[7], r->x + 5192.0f * RoomScale, 12192.0f * RoomScale, r->z - 4352.0f * RoomScale, 1);
			EntityParent(r->Objects[7], r->obj);

			// alempi hissi
			r->RoomDoors[0] = CreateDoor(0, r->x + 720.0f * RoomScale, 0.0f, r->z + 1432.0f * RoomScale, 0.0f, r, 1, 3);
			r->RoomDoors[0]->AutoClose = 0;
			r->RoomDoors[0]->open = 1;
			MoveEntity(r->RoomDoors[0]->buttons[0], 0.0f, 0.0f, 22.0f * RoomScale);
			MoveEntity(r->RoomDoors[0]->buttons[1], 0.0f, 0.0f, 22.0f * RoomScale);
			r->Objects[8] = CreatePivot();
			PositionEntity(r->Objects[8], r->x + 720.0f * RoomScale, 0.0f, r->z + 1744.0f * RoomScale, 1);
			EntityParent(r->Objects[8], r->obj);

			// ylempi hissi
			r->RoomDoors[1] = CreateDoor(0, r->x - 5424.0f * RoomScale, 10784.0f * RoomScale, r->z - 1380.0f * RoomScale, 0.0f, r, 0, 3);
			r->RoomDoors[1]->AutoClose = 0;
			r->RoomDoors[1]->open = 0;
			MoveEntity(r->RoomDoors[1]->buttons[0], 0.0f, 0.0f, 22.0f * RoomScale);
			MoveEntity(r->RoomDoors[1]->buttons[1], 0.0f, 0.0f, 22.0f * RoomScale);
			r->Objects[9] = CreatePivot();
			PositionEntity(r->Objects[9], r->x - 5424.0f * RoomScale, 10784.0f * RoomScale, r->z - 1068.0f * RoomScale, 1);
			EntityParent(r->Objects[9], r->obj);

			r->RoomDoors[2] = CreateDoor(0, r->x + 4352.0f * RoomScale, 10784.0f * RoomScale, r->z - 492.0f * RoomScale, 0.0f, r, 0);
			r->RoomDoors[2]->AutoClose = 0;
			r->RoomDoors[2]->open = 0;

			r->RoomDoors[3] = CreateDoor(0, r->x + 4352.0f * RoomScale, 10784.0f * RoomScale, r->z + 500.0f * RoomScale, 0.0f, r, 0);
			r->RoomDoors[3]->AutoClose = 0;
			r->RoomDoors[3]->open = 0;

			// walkway
			r->Objects[10] = CreatePivot();
			PositionEntity(r->Objects[10], r->x + 4352.0f * RoomScale, 10778.0f * RoomScale, r->z + 1344.0f * RoomScale, 1);
			EntityParent(r->Objects[10], r->obj);

			// "682"
			r->Objects[11] = CreatePivot();
			PositionEntity(r->Objects[11], r->x + 2816.0f * RoomScale, 11024.0f * RoomScale, r->z - 2816.0f * RoomScale, 1);
			EntityParent(r->Objects[11], r->obj);

			// r\Objects[12] = 682:n k?si

			// "valvomon" takaovi
			r->RoomDoors[5] = CreateDoor(0, r->x + 3248.0f * RoomScale, 9856.0f * RoomScale, r->z + 6400.0f * RoomScale, 0.0f, r, 0, 0, 0, "ABCD");
			r->RoomDoors[5]->AutoClose = 0;
			r->RoomDoors[5]->open = 0;

			// "valvomon" etuovi
			d = CreateDoor(0, r->x + 3072.0f * RoomScale, 9856.0f * RoomScale, r->z + 5800.0f * RoomScale, 90.0f, r, 0, 0, 3);
			d->AutoClose = 0;
			d->open = 0;

			r->Objects[14] = CreatePivot();
			PositionEntity(r->Objects[14], r->x + 3536.0f * RoomScale, 10256.0f * RoomScale, r->z + 5512.0f * RoomScale, 1);
			EntityParent(r->Objects[14], r->obj);
			r->Objects[15] = CreatePivot();
			PositionEntity(r->Objects[15], r->x + 3536.0f * RoomScale, 10256.0f * RoomScale, r->z + 5824.0f * RoomScale, 1);
			EntityParent(r->Objects[15], r->obj);
			r->Objects[16] = CreatePivot();
			PositionEntity(r->Objects[16], r->x + 3856.0f * RoomScale, 10256.0f * RoomScale, r->z + 5512.0f * RoomScale, 1);
			EntityParent(r->Objects[16], r->obj);
			r->Objects[17] = CreatePivot();
			PositionEntity(r->Objects[17], r->x + 3856.0f * RoomScale, 10256.0f * RoomScale, r->z + 5824.0f * RoomScale, 1);
			EntityParent(r->Objects[17], r->obj);

			// MTF:n spawnpoint
			r->Objects[18] = CreatePivot();
			// PositionEntity(r\Objects[18], r\x+3727.0*RoomScale, 10066.0*RoomScale, r\z+6623.0*RoomScale, True)
			PositionEntity(r->Objects[18], r->x + 3250.0f * RoomScale, 9896.0f * RoomScale, r->z + 6623.0f * RoomScale, 1);
			EntityParent(r->Objects[18], r->obj);

			// piste johon helikopterit pakenee nukea
			r->Objects[19] = CreatePivot();
			PositionEntity(r->Objects[19], r->x + 3808.0f * RoomScale, 12320.0f * RoomScale, r->z - 13568.0f * RoomScale, 1);
			EntityParent(r->Objects[19], r->obj);

			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "roompj") {
			// [Block]
			it = CreateItem("Document SCP-372", "paper", r->x + 800.0f * RoomScale, r->y + 176.0f * RoomScale, r->z + 1108.0f * RoomScale);
			RotateEntity(it->collider, 0.0f, float(r->angle), 0.0f);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Radio Transceiver", "radio", r->x + 800.0f * RoomScale, r->y + 112.0f * RoomScale, r->z + 944.0f * RoomScale);
			it->state = 80.0f;
			EntityParent(it->collider, r->obj);

			r->Objects[3] = LoadMesh_Strict("GFX\\map\\372_hb.b3d", r->obj);
			EntityPickMode(r->Objects[3], 2);
			EntityType(r->Objects[3], HIT_MAP);
			EntityAlpha(r->Objects[3], 0.0f);

			d = CreateDoor(r->zone, r->x, r->y, r->z - 368.0f * RoomScale, 0.0f, r, 1, 1, 2);
			d->AutoClose = 0;
			PositionEntity(d->buttons[0], r->x - 496.0f * RoomScale, 0.7f, r->z - 272.0f * RoomScale, 1);
			TurnEntity(d->buttons[0], 0.0f, 90.0f, 0.0f);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room079") {
			// [Block]
			d = CreateDoor(r->zone, r->x, -448.0f * RoomScale, r->z + 1136.0f * RoomScale, 0.0f, r, 0, 1, 4);
			d->dir = 1;
			d->AutoClose = 0;
			d->open = 0;
			PositionEntity(d->buttons[1], r->x + 224.0f * RoomScale, -250.0f * RoomScale, r->z + 918.0f * RoomScale, 1);
			// TurnEntity(d\buttons[0],0,-90,0,True)
			PositionEntity(d->buttons[0], r->x - 240.0f * RoomScale, -250.0f * RoomScale, r->z + 1366.0f * RoomScale, 1);
			// TurnEntity(d\buttons[1],0, 90,0,True)

			r->RoomDoors[0] = CreateDoor(r->zone, r->x + 1456.0f * RoomScale, -448.0f * RoomScale, r->z + 976.0f * RoomScale, 0.0f, r, 0, 1, 3);
			r->RoomDoors[0]->dir = 1;
			r->RoomDoors[0]->AutoClose = 0;
			r->RoomDoors[0]->open = 0;
			PositionEntity(r->RoomDoors[0]->buttons[1], r->x + 1760.0f * RoomScale, -250.0f * RoomScale, r->z + 1236.0f * RoomScale, 1);
			TurnEntity(r->RoomDoors[0]->buttons[0], 0.0f, -180.0f, 0.0f, 1);
			PositionEntity(r->RoomDoors[0]->buttons[0], r->x + 1760.0f * RoomScale, -240.0f * RoomScale, r->z + 740.0f * RoomScale, 1);
			TurnEntity(r->RoomDoors[0]->buttons[1], 0.0f, 0.0f, 0.0f, 1);

			CreateDoor(0, r->x + 1144.0f * RoomScale, -448.0f * RoomScale, r->z + 704.0f * RoomScale, 90.0f, r, 0, 0, -1);

			r->Objects[0] = LoadAnimMesh_Strict("GFX\\map\\079.b3d");
			ScaleEntity(r->Objects[0], 1.3f, 1.3f, 1.3f, 1);
			PositionEntity(r->Objects[0], r->x + 1856.0f * RoomScale, -560.0f * RoomScale, r->z - 672.0f * RoomScale, 1);
			EntityParent(r->Objects[0], r->obj);
			TurnEntity(r->Objects[0], 0.0f, 180.0f, 0.0f, 1);

			r->Objects[1] = CreateSprite(r->Objects[0]);
			SpriteViewMode(r->Objects[1], 2);
			PositionEntity(r->Objects[1], 0.082f, 0.119f, 0.01f);
			ScaleSprite(r->Objects[1], 0.18f * 0.5f, 0.145f * 0.5f);
			TurnEntity(r->Objects[1], 0.0f, 13.0f, 0.0f);
			MoveEntity(r->Objects[1], 0.0f, 0.0f, -0.022f);
			EntityTexture(r->Objects[1], OldAiPics(0));

			HideEntity(r->Objects[1]);

			r->Objects[2] = CreatePivot(r->obj);
			PositionEntity(r->Objects[2], r->x + 1184.0f * RoomScale, -448.0f * RoomScale, r->z + 1792.0f * RoomScale, 1);

			de = CreateDecal(3, r->x + 1184.0f * RoomScale, -448.0f * RoomScale + 0.01f, r->z + 1792.0f * RoomScale, 90.0f, Rnd(360.0f), 0.0f);
			de->Size = 0.5f;
			ScaleSprite(de->obj, de->Size, de->Size);
			EntityParent(de->obj, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "checkpoint1") {
			// [Block]
			r->RoomDoors[0] = CreateDoor(0, r->x + 48.0f * RoomScale, 0.0f, r->z - 128.0f * RoomScale, 0.0f, r, 0, 0, 3);
			PositionEntity(r->RoomDoors[0]->buttons[0], r->x - 152.0f * RoomScale, EntityY(r->RoomDoors[0]->buttons[0], 1), r->z - 352.0f * RoomScale, 1);
			PositionEntity(r->RoomDoors[0]->buttons[1], r->x - 152.0f * RoomScale, EntityY(r->RoomDoors[0]->buttons[1], 1), r->z + 96.0f * RoomScale, 1);

			r->RoomDoors[1] = CreateDoor(0, r->x - 352.0f * RoomScale, 0.0f, r->z - 128.0f * RoomScale, 0.0f, r, 0, 0, 3);
			// FreeEntity r\RoomDoors[1]\buttons[0]
			// FreeEntity r\RoomDoors[1]\buttons[1]

			r->RoomDoors[1]->LinkedDoor = r->RoomDoors[0];
			r->RoomDoors[0]->LinkedDoor = r->RoomDoors[1];

			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x + 720.0f * RoomScale, 120.0f * RoomScale, r->z + 333.0f * RoomScale, 1);

			r->RoomDoors[0]->timer = 70 * 5;
			r->RoomDoors[1]->timer = 70 * 5;

			sc = CreateSecurityCam(r->x + 192.0f * RoomScale, r->y + 704.0f * RoomScale, r->z - 960.0f * RoomScale, r);
			sc->angle = 45.0f;
			sc->turn = 0.0f;
			TurnEntity(sc->CameraObj, 20.0f, 0.0f, 0.0f);

			r->Objects[2] = CopyEntity(Monitor2, r->obj);
			ScaleEntity(r->Objects[2], 2.0f, 2.0f, 2.0f);
			PositionEntity(r->Objects[2], r->x - 152.0f * RoomScale, 384.0f * RoomScale, r->z + 124.0f * RoomScale, 1);
			RotateEntity(r->Objects[2], 0.0f, 180.0f, 0.0f);
			EntityFX(r->Objects[2], 1);

			r->Objects[3] = CopyEntity(Monitor2, r->obj);
			ScaleEntity(r->Objects[3], 2.0f, 2.0f, 2.0f);
			PositionEntity(r->Objects[3], r->x - 152.0f * RoomScale, 384.0f * RoomScale, r->z - 380.0f * RoomScale, 1);
			RotateEntity(r->Objects[3], 0.0f, 0.0f, 0.0f);
			EntityFX(r->Objects[3], 1);

			if (MapTemp(bbInt(Floor(r->x / 8.0f)), bbInt(Floor(r->z / 8.0f) - 1.0f)) == 0) {
				CreateDoor(r->zone, r->x, 0.0f, r->z - 4.0f, 0.0f, r, 0, 0, 0, "GEAR");
			}
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "checkpoint2") {
			// [Block]
			r->RoomDoors[0] = CreateDoor(0, r->x - 48.0f * RoomScale, 0.0f, r->z + 128.0f * RoomScale, 0.0f, r, 0, 0, 5);
			PositionEntity(r->RoomDoors[0]->buttons[0], r->x + 152.0f * RoomScale, EntityY(r->RoomDoors[0]->buttons[0], 1), r->z - 96.0f * RoomScale, 1);
			PositionEntity(r->RoomDoors[0]->buttons[1], r->x + 152.0f * RoomScale, EntityY(r->RoomDoors[0]->buttons[1], 1), r->z + 352.0f * RoomScale, 1);

			r->RoomDoors[1] = CreateDoor(0, r->x + 352.0f * RoomScale, 0.0f, r->z + 128.0f * RoomScale, 0.0f, r, 0, 0, 5);
			// FreeEntity r\RoomDoors[1]\buttons[0]
			// FreeEntity r\RoomDoors[1]\buttons[1]

			r->RoomDoors[1]->LinkedDoor = r->RoomDoors[0];
			r->RoomDoors[0]->LinkedDoor = r->RoomDoors[1];

			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x - 720.0f * RoomScale, 120.0f * RoomScale, r->z + 464.0f * RoomScale, 1);

			r->Objects[2] = CopyEntity(Monitor3, r->obj);
			ScaleEntity(r->Objects[2], 2.0f, 2.0f, 2.0f);
			PositionEntity(r->Objects[2], r->x + 152.0f * RoomScale, 384.0f * RoomScale, r->z + 380.0f * RoomScale, 1);
			RotateEntity(r->Objects[2], 0.0f, 180.0f, 0.0f);
			EntityFX(r->Objects[2], 1);

			r->Objects[3] = CopyEntity(Monitor3, r->obj);
			ScaleEntity(r->Objects[3], 2.0f, 2.0f, 2.0f);
			PositionEntity(r->Objects[3], r->x + 152.0f * RoomScale, 384.0f * RoomScale, r->z - 124.0f * RoomScale, 1);
			RotateEntity(r->Objects[3], 0.0f, 0.0f, 0.0f);
			EntityFX(r->Objects[3], 1);

			r->RoomDoors[0]->timer = 70 * 5;
			r->RoomDoors[1]->timer = 70 * 5;

			if (MapTemp(bbInt(Floor(r->x / 8.0f)), bbInt(Floor(r->z / 8.0f) - 1.0f)) == 0) {
				CreateDoor(r->zone, r->x, 0.0f, r->z - 4.0f, 0.0f, r, 0, 0, 0, "GEAR");
			}
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2pit") {
			// [Block]
			i = 0;
			for (xtemp = -1; xtemp <= 1; xtemp += 2) {
				for (ztemp = -1; ztemp <= 1; ztemp++) {
					em = CreateEmitter(r->x + 202.0f * RoomScale * float(xtemp), 8.0f * RoomScale, r->z + 256.0f * RoomScale * float(ztemp), 0);
					em->RandAngle = 30.0f;
					em->Speed = 0.0045f;
					em->SizeChange = 0.007f;
					em->Achange = -0.016f;
					r->Objects[i] = em->Obj;
					if (i < 3) {
						TurnEntity(em->Obj, 0.0f, -90.0f, 0.0f, 1);
					} else {
						TurnEntity(em->Obj, 0.0f, 90.0f, 0.0f, 1);
					}
					TurnEntity(em->Obj, -45.0f, 0.0f, 0.0f, 1);
					EntityParent(em->Obj, r->obj);
					i++;
				}
			}

			r->Objects[6] = CreatePivot();
			PositionEntity(r->Objects[6], r->x + 640.0f * RoomScale, 8.0f * RoomScale, r->z - 896.0f * RoomScale);
			EntityParent(r->Objects[6], r->obj);

			r->Objects[7] = CreatePivot();
			PositionEntity(r->Objects[7], r->x - 864.0f * RoomScale, -400.0f * RoomScale, r->z - 632.0f * RoomScale);
			EntityParent(r->Objects[7], r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2testroom2") {
			// [Block]
			r->Objects[0] = CreatePivot();
			PositionEntity(r->Objects[0], r->x - 640.0f * RoomScale, 0.5f, r->z - 912.0f * RoomScale);
			EntityParent(r->Objects[0], r->obj);

			r->Objects[1] = CreatePivot();
			PositionEntity(r->Objects[1], r->x - 669.0f * RoomScale, 0.5f, r->z - 16.0f * RoomScale); // r\x - 632
			EntityParent(r->Objects[1], r->obj);

			Glasstex = LoadTexture_Strict("GFX\\map\\glass.png", 1 + 2);
			r->Objects[2] = CreateSprite();
			EntityTexture(r->Objects[2], Glasstex);
			SpriteViewMode(r->Objects[2], 2);
			ScaleSprite(r->Objects[2], 182.0f * RoomScale * 0.5f, 192.0f * RoomScale * 0.5f);
			PositionEntity(r->Objects[2], r->x - 632.0f * RoomScale, 224.0f * RoomScale, r->z - 208.0f * RoomScale);
			TurnEntity(r->Objects[2], 0.0f, 180.0f, 0.0f);
			EntityParent(r->Objects[2], r->obj);
			HideEntity(r->Objects[2]);

			FreeTexture(Glasstex);

			r->RoomDoors[0] = CreateDoor(r->zone, r->x - 240.0f * RoomScale, 0.0f, r->z + 640.0f * RoomScale, 90.0f, r, 0, 0, 1);
			r->RoomDoors[0]->AutoClose = 0;
			r->RoomDoors[0]->open = 0;

			d = CreateDoor(r->zone, r->x - 512.0f * RoomScale, 0.0f, r->z + 384.0f * RoomScale, 0.0f, r, 0, 0);
			d->AutoClose = 0;
			d->open = 0;

			// d = CreateDoor(r\zone, r\x - 816.0 * RoomScale, 0.0, r\z - 208.0 * RoomScale, 0, r, False, False)
			// d\AutoClose = False : d\open = False
			// FreeEntity(d\buttons[0]) : d\buttons[0]=0
			// FreeEntity(d\buttons[1]) : d\buttons[1]=0

			it = CreateItem("Level 2 Key Card", "key2", r->x - 914.0f * RoomScale, r->y + 137.0f * RoomScale, r->z + 61.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("S-NAV 300 Navigator", "nav", r->x - 312.0f * RoomScale, r->y + 264.0f * RoomScale, r->z + 176.0f * RoomScale);
			it->state = 20.0f;
			EntityParent(it->collider, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room3tunnel") {
			// [Block]

			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x - 190.0f * RoomScale, 4.0f * RoomScale, r->z + 190.0f * RoomScale, 1);

			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2toilets") {
			// [Block]
			r->Objects[0] = CreatePivot();
			PositionEntity(r->Objects[0], r->x + 1040.0f * RoomScale, 192.0f * RoomScale, r->z);
			EntityParent(r->Objects[0], r->obj);

			r->Objects[1] = CreatePivot();
			// PositionEntity(r\Objects[1], r\x + 1270.0*RoomScale, 0.5, r\z+570.0*RoomScale)
			PositionEntity(r->Objects[1], r->x + 1530.0f * RoomScale, 0.5f, r->z + 512.0f * RoomScale);
			EntityParent(r->Objects[1], r->obj);

			r->Objects[2] = CreatePivot();
			PositionEntity(r->Objects[2], r->x + 1535.0f * RoomScale, r->y + 150.0f * RoomScale, r->z + 512.0f * RoomScale);
			EntityParent(r->Objects[2], r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2storage") {
			// [Block]
			r->RoomDoors[0] = CreateDoor(r->zone, r->x - 1288.0f * RoomScale, 0.0f, r->z, 270.0f, r);
			r->RoomDoors[1] = CreateDoor(r->zone, r->x - 760.0f * RoomScale, 0.0f, r->z, 270.0f, r);
			r->RoomDoors[2] = CreateDoor(r->zone, r->x - 264.0f * RoomScale, 0.0f, r->z, 270.0f, r);
			r->RoomDoors[3] = CreateDoor(r->zone, r->x + 264.0f * RoomScale, 0.0f, r->z, 270.0f, r);
			r->RoomDoors[4] = CreateDoor(r->zone, r->x + 760.0f * RoomScale, 0.0f, r->z, 270.0f, r);
			r->RoomDoors[5] = CreateDoor(r->zone, r->x + 1288.0f * RoomScale, 0.0f, r->z, 270.0f, r);

			for (i = 0; i <= 5; i++) {
				MoveEntity(r->RoomDoors[i]->buttons[0], 0.0f, 0.0f, -8.0f);
				MoveEntity(r->RoomDoors[i]->buttons[1], 0.0f, 0.0f, -8.0f);
				r->RoomDoors[i]->AutoClose = 0;
				r->RoomDoors[i]->open = 0;
			}

			it = CreateItem("Document SCP-939", "paper", r->x + 352.0f * RoomScale, r->y + 176.0f * RoomScale, r->z + 256.0f * RoomScale);
			RotateEntity(it->collider, 0.0f, float(r->angle + 4), 0.0f);
			EntityParent(it->collider, r->obj);

			it = CreateItem("9V Battery", "bat", r->x + 352.0f * RoomScale, r->y + 112.0f * RoomScale, r->z + 448.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Empty Cup", "emptycup", r->x - 672.0f * RoomScale, 240.0f * RoomScale, r->z + 288.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Level 1 Key Card", "key1", r->x - 672.0f * RoomScale, r->y + 240.0f * RoomScale, r->z + 224.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2sroom") {
			// [Block]
			d = CreateDoor(r->zone, r->x + 1440.0f * RoomScale, 224.0f * RoomScale, r->z + 32.0f * RoomScale, 90.0f, r, 0, 0, 4);
			d->AutoClose = 0;
			d->open = 0;

			it = CreateItem("Some SCP-420-J", "420", r->x + 1776.0f * RoomScale, r->y + 400.0f * RoomScale, r->z + 427.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Some SCP-420-J", "420", r->x + 1808.0f * RoomScale, r->y + 400.0f * RoomScale, r->z + 435.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Level 5 Key Card", "key5", r->x + 2232.0f * RoomScale, r->y + 392.0f * RoomScale, r->z + 387.0f * RoomScale);
			RotateEntity(it->collider, 0.0f, float(r->angle), 0.0f, 1);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Nuclear Device Document", "paper", r->x + 2248.0f * RoomScale, r->y + 440.0f * RoomScale, r->z + 372.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Radio Transceiver", "radio", r->x + 2240.0f * RoomScale, r->y + 320.0f * RoomScale, r->z + 128.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2shaft") {
			// [Block]
			d = CreateDoor(r->zone, r->x + 1552.0f * RoomScale, r->y, r->z + 552.0f * RoomScale, 0.0f, r, 0, 0);
			PositionEntity(d->buttons[0], EntityX(d->buttons[0], 1), EntityY(d->buttons[0], 1), r->z + 518.0f * RoomScale, 1);
			PositionEntity(d->buttons[1], EntityX(d->buttons[1], 1), EntityY(d->buttons[1], 1), r->z + 575.0f * RoomScale, 1);
			d->AutoClose = 0;
			d->open = 0;

			d = CreateDoor(r->zone, r->x + 256.0f * RoomScale, r->y, r->z + 744.0f * RoomScale, 90.0f, r, 0, 0, 2);
			d->AutoClose = 0;
			d->open = 0;

			it = CreateItem("Level 3 Key Card", "key3", r->x + 1119.0f * RoomScale, r->y + 233.0f * RoomScale, r->z + 494.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("First Aid Kit", "firstaid", r->x + 1035.0f * RoomScale, r->y + 145.0f * RoomScale, r->z + 56.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			RotateEntity(it->collider, 0.0f, 90.0f, 0.0f);

			it = CreateItem("9V Battery", "bat", r->x + 1930.0f * RoomScale, r->y + 97.0f * RoomScale, r->z + 256.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			it = CreateItem("9V Battery", "bat", r->x + 1061.0f * RoomScale, r->y + 161.0f * RoomScale, r->z + 494.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("ReVision Eyedrops", "eyedrops", r->x + 1930.0f * RoomScale, r->y + 225.0f * RoomScale, r->z + 128.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			// Player's position after leaving the pocket dimension
			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x + 1560.0f * RoomScale, r->y, r->z + 250.0f * RoomScale, 1);

			r->Objects[1] = CreatePivot(r->obj);
			PositionEntity(r->Objects[1], r->x + 1344.0f * RoomScale, -752.0f * RoomScale, r->z - 384.0f * RoomScale, 1);

			de = CreateDecal(3, r->x + 1334.0f * RoomScale, -796.0f * RoomScale + 0.01f, r->z - 220.0f * RoomScale, 90.0f, Rnd(360.0f), 0.0f);
			de->Size = 0.25f;
			ScaleSprite(de->obj, de->Size, de->Size);
			EntityParent(de->obj, r->obj);

			r->Objects[2] = CreateButton(r->x + 1181.0f * RoomScale, r->y + 180.0f * RoomScale, r->z - 512.0f * RoomScale, 0.0f, 270.0f);
			EntityParent(r->Objects[2], r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2poffices") {
			// [Block]
			d = CreateDoor(r->zone, r->x + 240.0f * RoomScale, 0.0f, r->z + 448.0f * RoomScale, 90.0f, r, 0, 0, 0, bbStr(AccessCode));
			PositionEntity(d->buttons[0], r->x + 248.0f * RoomScale, EntityY(d->buttons[0], 1), EntityZ(d->buttons[0], 1), 1);
			PositionEntity(d->buttons[1], r->x + 232.0f * RoomScale, EntityY(d->buttons[1], 1), EntityZ(d->buttons[1], 1), 1);
			d->AutoClose = 0;
			d->open = 0;

			d = CreateDoor(r->zone, r->x - 496.0f * RoomScale, 0.0f, r->z, 90.0f, r, 0, 0, 0, "ABCD");
			PositionEntity(d->buttons[0], r->x - 488.0f * RoomScale, EntityY(d->buttons[0], 1), EntityZ(d->buttons[0], 1), 1);
			PositionEntity(d->buttons[1], r->x - 504.0f * RoomScale, EntityY(d->buttons[1], 1), EntityZ(d->buttons[1], 1), 1);
			d->AutoClose = 0;
			d->open = 0;
			d->locked = 1;

			d = CreateDoor(r->zone, r->x + 240.0f * RoomScale, 0.0f, r->z - 576.0f * RoomScale, 90.0f, r, 0, 0, 0, "7816");
			PositionEntity(d->buttons[0], r->x + 248.0f * RoomScale, EntityY(d->buttons[0], 1), EntityZ(d->buttons[0], 1), 1);
			PositionEntity(d->buttons[1], r->x + 232.0f * RoomScale, EntityY(d->buttons[1], 1), EntityZ(d->buttons[1], 1), 1);
			d->AutoClose = 0;
			d->open = 0;

			it = CreateItem("Mysterious Note", "paper", r->x + 736.0f * RoomScale, r->y + 224.0f * RoomScale, r->z + 544.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			it = CreateItem("Ballistic Vest", "vest", r->x + 608.0f * RoomScale, r->y + 112.0f * RoomScale, r->z + 32.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			RotateEntity(it->collider, 0.0f, 90.0f, 0.0f);

			it = CreateItem("Incident Report SCP-106-0204", "paper", r->x + 704.0f * RoomScale, r->y + 183.0f * RoomScale, r->z - 576.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			it = CreateItem("Journal Page", "paper", r->x + 912.0f * RoomScale, r->y + 176.0f * RoomScale, r->z - 160.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			it = CreateItem("First Aid Kit", "firstaid", r->x + 912.0f * RoomScale, r->y + 112.0f * RoomScale, r->z - 336.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			RotateEntity(it->collider, 0.0f, 90.0f, 0.0f);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2poffices2") {
			// [Block]
			d = CreateDoor(r->zone, r->x + 240.0f * RoomScale, 0.0f, r->z + 48.0f * RoomScale, 270.0f, r, 0, 0, 3);
			PositionEntity(d->buttons[0], r->x + 224.0f * RoomScale, EntityY(d->buttons[0], 1), r->z + 176.0f * RoomScale, 1);
			PositionEntity(d->buttons[1], r->x + 256.0f * RoomScale, EntityY(d->buttons[1], 1), EntityZ(d->buttons[1], 1), 1);
			d->AutoClose = 0;
			d->open = 0;

			r->RoomDoors[0] = CreateDoor(r->zone, r->x - 432.0f * RoomScale, 0.0f, r->z, 90.0f, r, 0, 0, 0, "1234");
			PositionEntity(r->RoomDoors[0]->buttons[0], r->x - 416.0f * RoomScale, EntityY(r->RoomDoors[0]->buttons[0], 1), r->z + 176.0f * RoomScale, 1);
			FreeEntity(r->RoomDoors[0]->buttons[1]);
			r->RoomDoors[0]->buttons[1] = 0;
			r->RoomDoors[0]->AutoClose = 0;
			r->RoomDoors[0]->open = 0;
			r->RoomDoors[0]->locked = 1;

			de = CreateDecal(0, r->x - 808.0f * RoomScale, 0.005f, r->z - 72.0f * RoomScale, 90.0f, float(Rand(360)), 0.0f);
			EntityParent(de->obj, r->obj);
			de = CreateDecal(2, r->x - 808.0f * RoomScale, 0.01f, r->z - 72.0f * RoomScale, 90.0f, float(Rand(360)), 0.0f);
			de->Size = 0.3f;
			ScaleSprite(de->obj, de->Size, de->Size);
			EntityParent(de->obj, r->obj);

			de = CreateDecal(0, r->x - 432.0f * RoomScale, 0.01f, r->z, 90.0f, float(Rand(360)), 0.0f);
			EntityParent(de->obj, r->obj);

			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x - 808.0f * RoomScale, 1.0f, r->z - 72.0f * RoomScale, 1);

			it = CreateItem("Dr. L's Burnt Note", "paper", r->x - 688.0f * RoomScale, 1.0f, r->z - 16.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Dr L's Burnt Note", "paper", r->x - 808.0f * RoomScale, 1.0f, r->z - 72.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("The Modular Site Project", "paper", r->x + 622.0f * RoomScale, r->y + 125.0f * RoomScale, r->z - 73.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2elevator") {
			// [Block]
			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x + 888.0f * RoomScale, 240.0f * RoomScale, r->z, 1);

			r->Objects[1] = CreatePivot(r->obj);
			PositionEntity(r->Objects[1], r->x + 1024.0f * RoomScale - 0.01f, 120.0f * RoomScale, r->z, 1);

			r->RoomDoors[0] = CreateDoor(r->zone, r->x + 448.0f * RoomScale, 0.0f, r->z, 90.0f, r, 0, 3);
			PositionEntity(r->RoomDoors[0]->buttons[1], r->x + 416.0f * RoomScale, EntityY(r->RoomDoors[0]->buttons[1], 1), r->z - 208.0f * RoomScale, 1);
			PositionEntity(r->RoomDoors[0]->buttons[0], r->x + 480.0f * RoomScale, EntityY(r->RoomDoors[0]->buttons[0], 1), r->z + 184.0f * RoomScale, 1);
			r->RoomDoors[0]->AutoClose = 0;
			r->RoomDoors[0]->open = 1;
			r->RoomDoors[0]->locked = 1;
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2cafeteria") {
			// [Block]
			// scp-294
			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x + 1847.0f * RoomScale, -240.0f * RoomScale, r->z - 321.0f * RoomScale, 1);
			// "spawnpoint" for the cups
			r->Objects[1] = CreatePivot(r->obj);
			PositionEntity(r->Objects[1], r->x + 1780.0f * RoomScale, -248.0f * RoomScale, r->z - 276.0f * RoomScale, 1);

			it = CreateItem("cup", "cup", r->x - 508.0f * RoomScale, -187.0f * RoomScale, r->z + 284.0f * RoomScale, 240, 175, 70);
			EntityParent(it->collider, r->obj);
			it->name = "Cup of Orange Juice";

			it = CreateItem("cup", "cup", r->x + 1412.0f * RoomScale, -187.0f * RoomScale, r->z - 716.0f * RoomScale, 87, 62, 45);
			EntityParent(it->collider, r->obj);
			it->name = "Cup of Coffee";

			it = CreateItem("Empty Cup", "emptycup", r->x - 540.0f * RoomScale, -187.0f * RoomScale, r->z + 124.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Quarter", "25ct", r->x - 447.0f * RoomScale, r->y - 334.0f * RoomScale, r->z + 36.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			it = CreateItem("Quarter", "25ct", r->x + 1409.0f * RoomScale, r->y - 334.0f * RoomScale, r->z - 732.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2nuke") {
			// [Block]
			// "tuulikaapin" ovi
			d = CreateDoor(r->zone, r->x + 576.0f * RoomScale, 0.0f, r->z + 152.0f * RoomScale, 90.0f, r, 0, 0, 5);
			d->AutoClose = 0;
			d->open = 0;
			PositionEntity(d->buttons[0], r->x + 602.0f * RoomScale, EntityY(d->buttons[0], 1), r->z + 20.0f * RoomScale, 1);
			PositionEntity(d->buttons[1], r->x + 550.0f * RoomScale, EntityY(d->buttons[1], 1), r->z + 20.0f * RoomScale, 1);
			FreeEntity(d->obj2);
			d->obj2 = 0;

			d = CreateDoor(r->zone, r->x - 544.0f * RoomScale, 1504.0f * RoomScale, r->z + 738.0f * RoomScale, 90.0f, r, 0, 0, 5);
			d->AutoClose = 0;
			d->open = 0;
			PositionEntity(d->buttons[0], EntityX(d->buttons[0], 1), EntityY(d->buttons[0], 1), r->z + 608.0f * RoomScale, 1);
			PositionEntity(d->buttons[1], EntityX(d->buttons[1], 1), EntityY(d->buttons[1], 1), r->z + 608.0f * RoomScale, 1);

			// yl?kerran hissin ovi
			r->RoomDoors[0] = CreateDoor(r->zone, r->x + 1192.0f * RoomScale, 0.0f, r->z, 90.0f, r, 1, 3);
			r->RoomDoors[0]->AutoClose = 0;
			r->RoomDoors[0]->open = 1;
			// yl?kerran hissi
			r->Objects[4] = CreatePivot();
			PositionEntity(r->Objects[4], r->x + 1496.0f * RoomScale, 240.0f * RoomScale, r->z);
			EntityParent(r->Objects[4], r->obj);
			// alakerran hissin ovi
			r->RoomDoors[1] = CreateDoor(r->zone, r->x + 680.0f * RoomScale, 1504.0f * RoomScale, r->z, 90.0f, r, 0, 3);
			r->RoomDoors[1]->AutoClose = 0;
			r->RoomDoors[1]->open = 0;
			// alakerran hissi
			r->Objects[5] = CreatePivot();
			PositionEntity(r->Objects[5], r->x + 984.0f * RoomScale, 1744.0f * RoomScale, r->z);
			EntityParent(r->Objects[5], r->obj);

			for (n = 0; n <= 1; n++) {
				r->Objects[n * 2] = CopyEntity(LeverBaseOBJ);
				r->Objects[n * 2 + 1] = CopyEntity(LeverOBJ);
				r->Levers[n] = r->Objects[n * 2 + 1];

				for (i = 0; i <= 1; i++) {
					ScaleEntity(r->Objects[n * 2 + i], 0.04f, 0.04f, 0.04f);
					PositionEntity(r->Objects[n * 2 + i], r->x - 975.0f * RoomScale, r->y + 1712.0f * RoomScale, r->z - (502.0f - 132.0f * float(n)) * RoomScale, 1);

					EntityParent(r->Objects[n * 2 + i], r->obj);
				}
				RotateEntity(r->Objects[n * 2], 0.0f, -270.0f, 0.0f);
				RotateEntity(r->Objects[n * 2 + 1], 10.0f, -450.0f, 0.0f);

				// EntityPickMode(r\Objects[n * 2 + 1], 2)
				EntityPickMode(r->Objects[n * 2 + 1], 1, 0);
				EntityRadius(r->Objects[n * 2 + 1], 0.1f);
				// makecollbox(r\Objects[n * 2 + 1])
			}

			it = CreateItem("Nuclear Device Document", "paper", r->x - 768.0f * RoomScale, r->y + 1684.0f * RoomScale, r->z - 768.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Ballistic Vest", "vest", r->x - 944.0f * RoomScale, r->y + 1652.0f * RoomScale, r->z - 656.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			RotateEntity(it->collider, 0.0f, -90.0f, 0.0f);

			sc = CreateSecurityCam(r->x + 624.0f * RoomScale, r->y + 1888.0f * RoomScale, r->z - 312.0f * RoomScale, r);
			sc->angle = 90.0f;
			sc->turn = 45.0f;
			TurnEntity(sc->CameraObj, 20.0f, 0.0f, 0.0f);

			r->Objects[6] = CreatePivot();
			PositionEntity(r->Objects[6], r->x + 1110.0f * RoomScale, r->y + 36.0f * RoomScale, r->z - 208.0f * RoomScale);
			EntityParent(r->Objects[6], r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2tunnel") {
			// [Block]
			r->Objects[0] = CreatePivot();
			PositionEntity(r->Objects[0], r->x + 2640.0f * RoomScale, -2496.0f * RoomScale, r->z + 400.0f * RoomScale);
			EntityParent(r->Objects[0], r->obj);

			r->Objects[1] = CreatePivot();
			PositionEntity(r->Objects[1], r->x - 4336.0f * RoomScale, -2496.0f * RoomScale, r->z - 2512.0f * RoomScale);
			EntityParent(r->Objects[1], r->obj);

			r->Objects[2] = CreatePivot();
			RotateEntity(r->Objects[2], 0.0f, 180.0f, 0.0f, 1);
			PositionEntity(r->Objects[2], r->x + 552.0f * RoomScale, 240.0f * RoomScale, r->z + 656.0f * RoomScale);
			EntityParent(r->Objects[2], r->obj);
			//
			r->Objects[4] = CreatePivot();
			PositionEntity(r->Objects[4], r->x - 552.0f * RoomScale, 240.0f * RoomScale, r->z - 656.0f * RoomScale);
			EntityParent(r->Objects[4], r->obj);
			//
			r->RoomDoors[0] = CreateDoor(r->zone, r->x + 264.0f * RoomScale, 0.0f, r->z + 656.0f * RoomScale, 90.0f, r, 1, 3);
			r->RoomDoors[0]->AutoClose = 0;
			r->RoomDoors[0]->open = 1;
			PositionEntity(r->RoomDoors[0]->buttons[1], r->x + 224.0f * RoomScale, 0.7f, r->z + 480.0f * RoomScale, 1);
			PositionEntity(r->RoomDoors[0]->buttons[0], r->x + 304.0f * RoomScale, 0.7f, r->z + 832.0f * RoomScale, 1);

			r->RoomDoors[2] = CreateDoor(r->zone, r->x - 264.0f * RoomScale, 0.0f, r->z - 656.0f * RoomScale, 90.0f, r, 1, 3);
			r->RoomDoors[2]->AutoClose = 0;
			r->RoomDoors[2]->open = 1;
			PositionEntity(r->RoomDoors[2]->buttons[0], r->x - 224.0f * RoomScale, 0.7f, r->z - 480.0f * RoomScale, 1);
			PositionEntity(r->RoomDoors[2]->buttons[1], r->x - 304.0f * RoomScale, 0.7f, r->z - 832.0f * RoomScale, 1);
			//
			temp = AccessCode * 3 % 10000;
			if (temp < 1000) temp += 1000;
			d = CreateDoor(0, r->x, r->y, r->z, 0.0f, r, 0, 1, 0, bbStr(temp));
			PositionEntity(d->buttons[0], r->x + 224.0f * RoomScale, r->y + 0.7f, r->z - 384.0f * RoomScale, 1);
			RotateEntity(d->buttons[0], 0.0f, -90.0f, 0.0f, 1);
			PositionEntity(d->buttons[1], r->x - 224.0f * RoomScale, r->y + 0.7f, r->z + 384.0f * RoomScale, 1);
			RotateEntity(d->buttons[1], 0.0f, 90.0f, 0.0f, 1);

			de = CreateDecal(0, r->x + 64.0f * RoomScale, 0.005f, r->z + 144.0f * RoomScale, 90.0f, float(Rand(360)), 0.0f);
			EntityParent(de->obj, r->obj);
			it = CreateItem("Scorched Note", "paper", r->x + 64.0f * RoomScale, r->y + 144.0f * RoomScale, r->z - 384.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "008") {
			// [Block]
			// the container
			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x + 292.0f * RoomScale, 130.0f * RoomScale, r->z + 516.0f * RoomScale, 1);

			// the lid of the container
			r->Objects[1] = LoadMesh_Strict("GFX\\map\\008_2.b3d");
			ScaleEntity(r->Objects[1], RoomScale, RoomScale, RoomScale);
			PositionEntity(r->Objects[1], r->x + 292.0f * RoomScale, 151.0f * RoomScale, r->z + 576.0f * RoomScale, 0);
			EntityParent(r->Objects[1], r->obj);

			RotateEntity(r->Objects[1], 89.0f, 0.0f, 0.0f, 1);

			r->Levers[0] = r->Objects[1];

			Glasstex = LoadTexture_Strict("GFX\\map\\glass.png", 1 + 2);
			r->Objects[2] = CreateSprite();
			EntityTexture(r->Objects[2], Glasstex);
			SpriteViewMode(r->Objects[2], 2);
			ScaleSprite(r->Objects[2], 256.0f * RoomScale * 0.5f, 194.0f * RoomScale * 0.5f);
			PositionEntity(r->Objects[2], r->x - 176.0f * RoomScale, 224.0f * RoomScale, r->z + 448.0f * RoomScale);
			TurnEntity(r->Objects[2], 0.0f, 90.0f, 0.0f);
			EntityParent(r->Objects[2], r->obj);

			FreeTexture(Glasstex);

			// scp-173 spawnpoint
			r->Objects[3] = CreatePivot(r->obj);
			PositionEntity(r->Objects[3], r->x - 445.0f * RoomScale, 120.0f * RoomScale, r->z + 544.0f * RoomScale, 1);

			// scp-173 attack point
			r->Objects[4] = CreatePivot(r->obj);
			PositionEntity(r->Objects[4], r->x + 67.0f * RoomScale, 120.0f * RoomScale, r->z + 464.0f * RoomScale, 1);

			r->Objects[5] = CreateSprite();
			PositionEntity(r->Objects[5], r->x - 158.0f * RoomScale, 368.0f * RoomScale, r->z + 298.0f * RoomScale);
			ScaleSprite(r->Objects[5], 0.02f, 0.02f);
			EntityTexture(r->Objects[5], LightSpriteTex(1));
			EntityBlend(r->Objects[5], 3);
			EntityParent(r->Objects[5], r->obj);
			HideEntity(r->Objects[5]);

			d = CreateDoor(r->zone, r->x + 296.0f * RoomScale, 0.0f, r->z - 672.0f * RoomScale, 180.0f, r, 1, 0, 4);
			d->AutoClose = 0;
			PositionEntity(d->buttons[1], r->x + 164.0f * RoomScale, EntityY(d->buttons[1], 1), EntityZ(d->buttons[1], 1), 1);
			FreeEntity(d->buttons[0]);
			d->buttons[0] = 0;
			FreeEntity(d->obj2);
			d->obj2 = 0;
			r->RoomDoors[0] = d;

			d2 = CreateDoor(r->zone, r->x + 296.0f * RoomScale, 0.0f, r->z - 144.0f * RoomScale, 0.0f, r, 0);
			d2->AutoClose = 0;
			PositionEntity(d2->buttons[0], r->x + 432.0f * RoomScale, EntityY(d2->buttons[0], 1), r->z - 480.0f * RoomScale, 1);
			RotateEntity(d2->buttons[0], 0.0f, -90.0f, 0.0f, 1);
			PositionEntity(d2->buttons[1], r->x + 164.0f * RoomScale, EntityY(d2->buttons[0], 1), r->z - 128.0f * RoomScale, 1);
			FreeEntity(d2->obj2);
			d2->obj2 = 0;
			r->RoomDoors[1] = d2;

			d->LinkedDoor = d2;
			d2->LinkedDoor = d;

			d = CreateDoor(r->zone, r->x - 384.0f * RoomScale, 0.0f, r->z - 672.0f * RoomScale, 0.0f, r, 0, 0, 4);
			d->AutoClose = 0;
			d->locked = 1;
			r->RoomDoors[2] = d;

			it = CreateItem("Hazmat Suit", "hazmatsuit", r->x - 76.0f * RoomScale, 0.5f, r->z - 396.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			RotateEntity(it->collider, 0.0f, 90.0f, 0.0f);

			it = CreateItem("Document SCP-008", "paper", r->x - 245.0f * RoomScale, r->y + 192.0f * RoomScale, r->z + 368.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			// spawnpoint for the scientist used in the "008 zombie scene"
			r->Objects[6] = CreatePivot(r->obj);
			PositionEntity(r->Objects[6], r->x + 160.0f * RoomScale, 672.0f * RoomScale, r->z - 384.0f * RoomScale, 1);
			// spawnpoint for the player
			r->Objects[7] = CreatePivot(r->obj);
			PositionEntity(r->Objects[7], r->x, 672.0f * RoomScale, r->z + 352.0f * RoomScale, 1);

			sc = CreateSecurityCam(r->x + 578.956f * RoomScale, r->y + 444.956f * RoomScale, r->z + 772.0f * RoomScale, r);
			sc->angle = 135.0f;
			sc->turn = 45.0f;
			TurnEntity(sc->CameraObj, 20.0f, 0.0f, 0.0f);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room035") {
			// [Block]
			d = CreateDoor(r->zone, r->x - 296.0f * RoomScale, 0.0f, r->z - 672.0f * RoomScale, 180.0f, r, 1, 0, 5);
			d->AutoClose = 0;
			d->locked = 1;
			r->RoomDoors[0] = d;
			PositionEntity(d->buttons[1], r->x - 164.0f * RoomScale, EntityY(d->buttons[1], 1), EntityZ(d->buttons[1], 1), 1);
			FreeEntity(d->buttons[0]);
			d->buttons[0] = 0;
			FreeEntity(d->obj2);
			d->obj2 = 0;

			d2 = CreateDoor(r->zone, r->x - 296.0f * RoomScale, 0.0f, r->z - 144.0f * RoomScale, 0.0f, r, 0);
			d2->AutoClose = 0;
			d2->locked = 1;
			r->RoomDoors[1] = d2;
			PositionEntity(d2->buttons[0], r->x - 432.0f * RoomScale, EntityY(d2->buttons[0], 1), r->z - 480.0f * RoomScale, 1);
			RotateEntity(d2->buttons[0], 0.0f, 90.0f, 0.0f, 1);
			FreeEntity(d2->buttons[1]);
			d2->buttons[1] = 0;
			FreeEntity(d2->obj2);
			d2->obj2 = 0;

			// door to the control room
			r->RoomDoors[2] = CreateDoor(r->zone, r->x + 384.0f * RoomScale, 0.0f, r->z - 672.0f * RoomScale, 180.0f, r, 0, 0, 5);
			r->RoomDoors[2]->AutoClose = 0;

			// door to the storage room
			r->RoomDoors[3] = CreateDoor(0, r->x + 768.0f * RoomScale, 0.0f, r->z + 512.0f * RoomScale, 90.0f, r, 0, 0, 0, "5731");
			r->RoomDoors[3]->AutoClose = 0;

			d->LinkedDoor = d2;
			d2->LinkedDoor = d;

			for (i = 0; i <= 1; i++) {
				r->Objects[i * 2] = CopyEntity(LeverBaseOBJ);
				r->Objects[i * 2 + 1] = CopyEntity(LeverOBJ);

				r->Levers[i] = r->Objects[i * 2 + 1];

				for (n = 0; n <= 1; n++) {
					ScaleEntity(r->Objects[i * 2 + n], 0.04f, 0.04f, 0.04f);
					PositionEntity(r->Objects[i * 2 + n], r->x + 210.0f * RoomScale, r->y + 224.0f * RoomScale, r->z - float(208 - i * 76) * RoomScale, 1);

					EntityParent(r->Objects[i * 2 + n], r->obj);
				}

				RotateEntity(r->Objects[i * 2], 0.0f, -270.0f, 0.0f);
				RotateEntity(r->Objects[i * 2 + 1], -80.0f, -90.0f, 0.0f);

				EntityPickMode(r->Objects[i * 2 + 1], 1, 0);
				EntityRadius(r->Objects[i * 2 + 1], 0.1f);
			}

			// the control room
			r->Objects[3] = CreatePivot(r->obj);
			PositionEntity(r->Objects[3], r->x + 456.0f * RoomScale, 0.5f, r->z + 400.0f * RoomScale, 1);

			r->Objects[4] = CreatePivot(r->obj);
			PositionEntity(r->Objects[4], r->x - 576.0f * RoomScale, 0.5f, r->z + 640.0f * RoomScale, 1);

			for (i = 0; i <= 1; i++) {
				em = CreateEmitter(r->x - 272.0f * RoomScale, 10.0f, r->z + (624.0f - float(i * 512)) * RoomScale, 0);
				TurnEntity(em->Obj, 90.0f, 0.0f, 0.0f, 1);
				EntityParent(em->Obj, r->obj);
				em->RandAngle = 15.0f;
				em->Speed = 0.05f;
				em->SizeChange = 0.007f;
				em->Achange = -0.006f;
				em->Gravity = -0.24f;

				r->Objects[5 + i] = em->Obj;
			}

			// the corners of the cont chamber (needed to calculate whether the player is inside the chamber)
			r->Objects[7] = CreatePivot(r->obj);
			PositionEntity(r->Objects[7], r->x - 720.0f * RoomScale, 0.5f, r->z + 880.0f * RoomScale, 1);
			r->Objects[8] = CreatePivot(r->obj);
			PositionEntity(r->Objects[8], r->x + 176.0f * RoomScale, 0.5f, r->z - 144.0f * RoomScale, 1);

			it = CreateItem("SCP-035 Addendum", "paper", r->x + 248.0f * RoomScale, r->y + 220.0f * RoomScale, r->z + 576.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Radio Transceiver", "radio", r->x - 544.0f * RoomScale, 0.5f, r->z + 704.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("SCP-500-01", "scp500", r->x + 1168.0f * RoomScale, 224.0f * RoomScale, r->z + 576.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Metal Panel", "scp148", r->x - 360.0f * RoomScale, 0.5f, r->z + 644.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Document SCP-035", "paper", r->x + 1168.0f * RoomScale, 104.0f * RoomScale, r->z + 608.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room513") {
			// [Block]
			d = CreateDoor(r->zone, r->x - 704.0f * RoomScale, 0.0f, r->z + 304.0f * RoomScale, 0.0f, r, 0, 0, 2);
			d->AutoClose = 0; // : d\buttons[0] = False
			PositionEntity(d->buttons[0], EntityX(d->buttons[0], 1), EntityY(d->buttons[0], 1), r->z + 288.0f * RoomScale, 1);
			PositionEntity(d->buttons[1], EntityX(d->buttons[1], 1), EntityY(d->buttons[1], 1), r->z + 320.0f * RoomScale, 1);

			sc = CreateSecurityCam(r->x - 312.0f * RoomScale, r->y + 414.0f * RoomScale, r->z + 656.0f * RoomScale, r);
			sc->FollowPlayer = 1;

			it = CreateItem("SCP-513", "scp513", r->x - 32.0f * RoomScale, r->y + 196.0f * RoomScale, r->z + 688.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Blood-stained Note", "paper", r->x + 736.0f * RoomScale, 1.0f, r->z + 48.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Document SCP-513", "paper", r->x - 480.0f * RoomScale, 104.0f * RoomScale, r->z - 176.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room966") {
			// [Block]
			d = CreateDoor(r->zone, r->x - 400.0f * RoomScale, 0.0f, r->z, -90.0f, r, 0, 0, 3);
			d = CreateDoor(r->zone, r->x, 0.0f, r->z - 480.0f * RoomScale, 180.0f, r, 0, 0, 3);
			// : d\buttons[0] = False
			// PositionEntity (d\buttons[0], EntityX(d\buttons[0],True), EntityY(d\buttons[0],True), r\z + 288.0 * RoomScale, True)
			// PositionEntity (d\buttons[1], EntityX(d\buttons[1],True), EntityY(d\buttons[1],True), r\z + 320.0 * RoomScale, True)

			sc = CreateSecurityCam(r->x - 312.0f * RoomScale, r->y + 414.0f * RoomScale, r->z + 656.0f * RoomScale, r);
			sc->angle = 225.0f;
			sc->turn = 45.0f;
			TurnEntity(sc->CameraObj, 20.0f, 0.0f, 0.0f);
			// sc\FollowPlayer = True

			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x, 0.5f, r->z + 512.0f * RoomScale, 1);

			r->Objects[1] = CreatePivot(r->obj);
			PositionEntity(r->Objects[1], r->x + 64.0f * RoomScale, 0.5f, r->z - 640.0f * RoomScale, 1);

			r->Objects[2] = CreatePivot(r->obj);
			PositionEntity(r->Objects[2], r->x, 0.5f, r->z, 1);

			r->Objects[3] = CreatePivot(r->obj);
			PositionEntity(r->Objects[3], r->x + 320.0f * RoomScale, 0.5f, r->z + 704.0f * RoomScale, 1);

			it = CreateItem("Night Vision Goggles", "nvgoggles", r->x + 320.0f * RoomScale, 0.5f, r->z + 704.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			it->state = 300.0f;

			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room3storage") {
			// [Block]
			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x, 240.0f * RoomScale, r->z + 752.0f * RoomScale, 1);

			r->Objects[1] = CreatePivot(r->obj);
			PositionEntity(r->Objects[1], r->x + 5840.0f * RoomScale, -5392.0f * RoomScale, r->z + 1360.0f * RoomScale, 1);

			r->Objects[2] = CreatePivot(r->obj);
			PositionEntity(r->Objects[2], r->x + 608.0f * RoomScale, 240.0f * RoomScale, r->z - 624.0f * RoomScale, 1);

			r->Objects[3] = CreatePivot(r->obj);
			// PositionEntity(r\Objects[3], r\x + 720.0 * RoomScale, -5392.0 * RoomScale, r\z + 752.0 * RoomScale, True)
			PositionEntity(r->Objects[3], r->x - 456.0f * RoomScale, -5392.0f * RoomScale, r->z - 1136.0f * RoomScale, 1);

			// "waypoints" # 1
			r->Objects[4] = CreatePivot(r->obj);
			PositionEntity(r->Objects[4], r->x + 2128.0f * RoomScale, -5550.0f * RoomScale, r->z + 2048.0f * RoomScale, 1);

			r->Objects[5] = CreatePivot(r->obj);
			PositionEntity(r->Objects[5], r->x + 2128.0f * RoomScale, -5550.0f * RoomScale, r->z - 1136.0f * RoomScale, 1);

			r->Objects[6] = CreatePivot(r->obj);
			PositionEntity(r->Objects[6], r->x + 3824.0f * RoomScale, -5550.0f * RoomScale, r->z - 1168.0f * RoomScale, 1);

			r->Objects[7] = CreatePivot(r->obj);
			PositionEntity(r->Objects[7], r->x + 3760.0f * RoomScale, -5550.0f * RoomScale, r->z + 2048.0f * RoomScale, 1);

			r->Objects[8] = CreatePivot(r->obj);
			PositionEntity(r->Objects[8], r->x + 4848.0f * RoomScale, -5550.0f * RoomScale, r->z + 112.0f * RoomScale, 1);

			// "waypoints" # 2
			r->Objects[9] = CreatePivot(r->obj);
			PositionEntity(r->Objects[9], r->x + 592.0f * RoomScale, -5550.0f * RoomScale, r->z + 6352.0f * RoomScale, 1);

			r->Objects[10] = CreatePivot(r->obj);
			PositionEntity(r->Objects[10], r->x + 2928.0f * RoomScale, -5550.0f * RoomScale, r->z + 6352.0f * RoomScale, 1);

			r->Objects[11] = CreatePivot(r->obj);
			PositionEntity(r->Objects[11], r->x + 2928.0f * RoomScale, -5550.0f * RoomScale, r->z + 5200.0f * RoomScale, 1);

			r->Objects[12] = CreatePivot(r->obj);
			PositionEntity(r->Objects[12], r->x + 592.0f * RoomScale, -5550.0f * RoomScale, r->z + 5200.0f * RoomScale, 1);

			// "waypoints" # 3
			r->Objects[13] = CreatePivot(r->obj);
			PositionEntity(r->Objects[13], r->x + 1136.0f * RoomScale, -5550.0f * RoomScale, r->z + 2944.0f * RoomScale, 1);

			r->Objects[14] = CreatePivot(r->obj);
			PositionEntity(r->Objects[14], r->x + 1104.0f * RoomScale, -5550.0f * RoomScale, r->z + 1184.0f * RoomScale, 1);

			r->Objects[15] = CreatePivot(r->obj);
			PositionEntity(r->Objects[15], r->x - 464.0f * RoomScale, -5550.0f * RoomScale, r->z + 1216.0f * RoomScale, 1);

			r->Objects[16] = CreatePivot(r->obj);
			PositionEntity(r->Objects[16], r->x - 432.0f * RoomScale, -5550.0f * RoomScale, r->z + 2976.0f * RoomScale, 1);

			r->Objects[20] = LoadMesh_Strict("GFX\\map\\room3storage_hb.b3d", r->obj);
			EntityPickMode(r->Objects[20], 2);
			EntityType(r->Objects[20], HIT_MAP);
			EntityAlpha(r->Objects[20], 0.0f);

			// Doors
			r->RoomDoors[0] = CreateDoor(r->zone, r->x, 0.0f, r->z + 448.0f * RoomScale, 0.0f, r, 1, 3);
			r->RoomDoors[0]->AutoClose = 0;
			r->RoomDoors[0]->open = 1;
			PositionEntity(r->RoomDoors[0]->buttons[1], r->x - 160.0f * RoomScale, 0.7f, r->z + 480.0f * RoomScale, 1);
			PositionEntity(r->RoomDoors[0]->buttons[0], r->x + 160.0f * RoomScale, 0.7f, r->z + 416.0f * RoomScale, 1);

			r->RoomDoors[1] = CreateDoor(r->zone, r->x + 5840.0f * RoomScale, -5632.0f * RoomScale, r->z + 1048.0f * RoomScale, 0.0f, r, 0, 3);
			r->RoomDoors[1]->AutoClose = 0;
			r->RoomDoors[1]->open = 0;
			PositionEntity(r->RoomDoors[1]->buttons[0], r->x + 6000.0f * RoomScale, EntityY(r->RoomDoors[1]->buttons[0], 1), r->z + 1008.0f * RoomScale, 1);
			PositionEntity(r->RoomDoors[1]->buttons[1], r->x + 5680.0f * RoomScale, EntityY(r->RoomDoors[1]->buttons[1], 1), r->z + 1088.0f * RoomScale, 1);

			r->RoomDoors[2] = CreateDoor(r->zone, r->x + 608.0f * RoomScale, 0.0f, r->z - 312.0f * RoomScale, 0.0f, r, 1, 3);
			r->RoomDoors[2]->AutoClose = 0;
			r->RoomDoors[2]->open = 1;
			PositionEntity(r->RoomDoors[2]->buttons[1], r->x + 448.0f * RoomScale, 0.7f, r->z - 272.0f * RoomScale, 1);
			PositionEntity(r->RoomDoors[2]->buttons[0], r->x + 768.0f * RoomScale, 0.7f, r->z - 352.0f * RoomScale, 1);

			// r\RoomDoors[3] = CreateDoor(r\zone, r\x + 720.0 * RoomScale,  -5632.0 * RoomScale, r\z + 1064.0 * RoomScale, 0, r, False)
			// PositionEntity(r\RoomDoors[3]\buttons[0], r\x + 896.0 * RoomScale, EntityY(r\RoomDoors[3]\buttons[0],True), r\z + 1024.0 * RoomScale, True)
			// PositionEntity(r\RoomDoors[3]\buttons[1], r\x + 544.0 * RoomScale, EntityY(r\RoomDoors[3]\buttons[1],True), r\z + 1104.0 * RoomScale, True)
			r->RoomDoors[3] = CreateDoor(r->zone, r->x - 456.0f * RoomScale, -5632.0f * RoomScale, r->z - 824.0f * RoomScale, 0.0f, r, 0, 3);
			r->RoomDoors[3]->AutoClose = 0;
			r->RoomDoors[3]->open = 0;
			// X=+176 | Z=-40
			PositionEntity(r->RoomDoors[3]->buttons[0], r->x - 280.0f * RoomScale, EntityY(r->RoomDoors[3]->buttons[0], 1), r->z - 864.0f * RoomScale, 1);
			// X=-176 | Z=+40
			PositionEntity(r->RoomDoors[3]->buttons[1], r->x - 632.0f * RoomScale, EntityY(r->RoomDoors[3]->buttons[1], 1), r->z - 784.0f * RoomScale, 1);

			em = CreateEmitter(r->x + 5218.0f * RoomScale, -5584.0f * RoomScale, r->z - 600.0f * RoomScale, 0);
			TurnEntity(em->Obj, 20.0f, -100.0f, 0.0f, 1);
			EntityParent(em->Obj, r->obj);
			em->Room = r;
			em->RandAngle = 15.0f;
			em->Speed = 0.03f;
			em->SizeChange = 0.01f;
			em->Achange = -0.006f;
			em->Gravity = -0.2f;

			switch (Rand(3)) {
				case 1: {
					x = 2312.0f;
					z = -952.0f;
					break;
				}
				case 2: {
					x = 3032.0f;
					z = 1288.0f;
					break;
				}
				case 3: {
					x = 2824.0f;
					z = 2808.0f;
					break;
				}
			}

			it = CreateItem("Black Severed Hand", "hand2", r->x + x * RoomScale, -5596.0f * RoomScale + 1.0f, r->z + z * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Night Vision Goggles", "nvgoggles", r->x + 1936.0f * RoomScale, r->y - 5496.0f * RoomScale, r->z - 944.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			it->state = 450.0f;

			de = CreateDecal(3, r->x + x * RoomScale, -5632.0f * RoomScale + 0.01f, r->z + z * RoomScale, 90.0f, Rnd(360.0f), 0.0f);
			de->Size = 0.5f;
			ScaleSprite(de->obj, de->Size, de->Size);
			EntityParent(de->obj, r->obj);

			// Objects [20],[21],[22],[23]
			for (n = 10; n <= 11; n++) {
				r->Objects[n * 2] = CopyEntity(LeverBaseOBJ);
				r->Objects[n * 2 + 1] = CopyEntity(LeverOBJ);

				r->Levers[n - 10] = r->Objects[n * 2 + 1];

				for (i = 0; i <= 1; i++) {
					ScaleEntity(r->Objects[n * 2 + i], 0.04f, 0.04f, 0.04f);
					if (n == 10) {
						// r\z+6578
						PositionEntity(r->Objects[n * 2 + i], r->x + 3101.0f * RoomScale, r->y - 5461.0f * RoomScale, r->z + 6568.0f * RoomScale, 1);
					} else {
						// r\z+3174
						PositionEntity(r->Objects[n * 2 + i], r->x + 1209.0f * RoomScale, r->y - 5461.0f * RoomScale, r->z + 3164.0f * RoomScale, 1);
					}

					EntityParent(r->Objects[n * 2 + i], r->obj);
				}
				RotateEntity(r->Objects[n * 2], 0.0f, 0.0f, 0.0f);
				RotateEntity(r->Objects[n * 2 + 1], -10.0f, -180.0f, 0.0f);

				EntityPickMode(r->Objects[n * 2 + 1], 1, 0);
				EntityRadius(r->Objects[n * 2 + 1], 0.1f);
			}

			r->RoomDoors[4] = CreateDoor(r->zone, r->x + 56.0f * RoomScale, r->y - 5632.0f * RoomScale, r->z + 6344.0f * RoomScale, 90.0f, r, 0, 2);
			r->RoomDoors[4]->AutoClose = 0;
			r->RoomDoors[4]->open = 0;
			for (i = 0; i <= 1; i++) {
				FreeEntity(r->RoomDoors[4]->buttons[i]);
				r->RoomDoors[4]->buttons[i] = 0;
			}

			d = CreateDoor(r->zone, r->x + 1157.0f * RoomScale, r->y - 5632.0f * RoomScale, r->z + 660.0f * RoomScale, 0.0f, r, 0, 2);
			d->locked = 1;
			d->open = 0;
			d->AutoClose = 0;
			for (i = 0; i <= 1; i++) {
				FreeEntity(d->buttons[i]);
				d->buttons[i] = 0;
			}

			d = CreateDoor(r->zone, r->x + 234.0f * RoomScale, r->y - 5632.0f * RoomScale, r->z + 5239.0f * RoomScale, 90.0f, r, 0, 2);
			d->locked = 1;
			d->open = 0;
			d->AutoClose = 0;
			for (i = 0; i <= 1; i++) {
				FreeEntity(d->buttons[i]);
				d->buttons[i] = 0;
			}

			d = CreateDoor(r->zone, r->x + 3446.0f * RoomScale, r->y - 5632.0f * RoomScale, r->z + 6369.0f * RoomScale, 90.0f, r, 0, 2);
			d->locked = 1;
			d->open = 0;
			d->AutoClose = 0;
			for (i = 0; i <= 1; i++) {
				FreeEntity(d->buttons[i]);
				d->buttons[i] = 0;
			}
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room049") {
			// [Block]
			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x + 640.0f * RoomScale, 240.0f * RoomScale, r->z + 656.0f * RoomScale, 1);

			r->Objects[1] = CreatePivot(r->obj);
			PositionEntity(r->Objects[1], r->x + 3211.0f * RoomScale, -3280.0f * RoomScale, r->z + 1824.0f * RoomScale, 1);

			r->Objects[2] = CreatePivot(r->obj);
			PositionEntity(r->Objects[2], r->x - 672.0f * RoomScale, 240.0f * RoomScale, r->z - 93.0f * RoomScale, 1);

			r->Objects[3] = CreatePivot(r->obj);
			PositionEntity(r->Objects[3], r->x - 2766.0f * RoomScale, -3280.0f * RoomScale, r->z - 1277.0f * RoomScale, 1);

			// zombie 1
			r->Objects[4] = CreatePivot(r->obj);
			PositionEntity(r->Objects[4], r->x + 528.0f * RoomScale, -3440.0f * RoomScale, r->z + 96.0f * RoomScale, 1);
			// zombie 2
			r->Objects[5] = CreatePivot(r->obj);
			PositionEntity(r->Objects[5], r->x + 64.0f * RoomScale, -3440.0f * RoomScale, r->z - 1000.0f * RoomScale, 1);

			for (n = 0; n <= 1; n++) {
				r->Objects[n * 2 + 6] = CopyEntity(LeverBaseOBJ);
				r->Objects[n * 2 + 7] = CopyEntity(LeverOBJ);

				r->Levers[n] = r->Objects[n * 2 + 7];

				for (i = 0; i <= 1; i++) {
					ScaleEntity(r->Objects[n * 2 + 6 + i], 0.03f, 0.03f, 0.03f);

					switch (n) {
						case 0: { // power feed
							PositionEntity(r->Objects[n * 2 + 6 + i], r->x + 852.0f * RoomScale, r->y - 3374.0f * RoomScale, r->z - 854.0f * RoomScale, 1);

							break;
						}
						case 1: { // generator
							PositionEntity(r->Objects[n * 2 + 6 + i], r->x - 834.0f * RoomScale, r->y - 3400.0f * RoomScale, r->z + 1093.0f * RoomScale, 1);

							break;
						}
					}

					EntityParent(r->Objects[n * 2 + 6 + i], r->obj);
				}

				RotateEntity(r->Objects[n * 2 + 6], 0.0f, float(180 + 90 * int(!n)), 0.0f);
				RotateEntity(r->Objects[n * 2 + 7], float(81 - 92 * n), float(90 * int(!n)), 0.0f);

				EntityPickMode(r->Objects[n * 2 + 7], 1, 0);
				EntityRadius(r->Objects[n * 2 + 7], 0.1f);
			}

			r->RoomDoors[0] = CreateDoor(r->zone, r->x + 330.0f * RoomScale, 0.0f, r->z + 656.0f * RoomScale, 90.0f, r, 1, 3);
			r->RoomDoors[0]->AutoClose = 0;
			r->RoomDoors[0]->open = 1;
			PositionEntity(r->RoomDoors[0]->buttons[1], r->x + 288.0f * RoomScale, 0.7f, r->z + 512.0f * RoomScale, 1);
			PositionEntity(r->RoomDoors[0]->buttons[0], r->x + 368.0f * RoomScale, 0.7f, r->z + 840.0f * RoomScale, 1);

			r->RoomDoors[1] = CreateDoor(r->zone, r->x + 2898.0f * RoomScale, -3520.0f * RoomScale, r->z + 1824.0f * RoomScale, 90.0f, r, 0, 3);
			r->RoomDoors[1]->AutoClose = 0;
			r->RoomDoors[1]->open = 0;
			PositionEntity(r->RoomDoors[1]->buttons[1], r->x + 2881.0f * RoomScale, EntityY(r->RoomDoors[1]->buttons[1], 1), r->z + 1663.0f * RoomScale, 1);
			PositionEntity(r->RoomDoors[1]->buttons[0], r->x + 2936.0f * RoomScale, EntityY(r->RoomDoors[1]->buttons[0], 1), r->z + 2009.0f * RoomScale, 1);

			r->RoomDoors[2] = CreateDoor(r->zone, r->x - 672.0f * RoomScale, 0.0f, r->z - 408.0f * RoomScale, 0.0f, r, 1, 3);
			r->RoomDoors[2]->AutoClose = 0;
			r->RoomDoors[2]->open = 1;
			PositionEntity(r->RoomDoors[2]->buttons[0], r->x - 487.0f * RoomScale, 0.7f, r->z - 447.0f * RoomScale, 1);
			PositionEntity(r->RoomDoors[2]->buttons[1], r->x - 857.0f * RoomScale, 0.7f, r->z - 369.0f * RoomScale, 1);

			r->RoomDoors[3] = CreateDoor(r->zone, r->x - 2766.0f * RoomScale, -3520.0f * RoomScale, r->z - 1592.0f * RoomScale, 0.0f, r, 0, 3);
			r->RoomDoors[3]->AutoClose = 0;
			r->RoomDoors[3]->open = 0;
			PositionEntity(r->RoomDoors[3]->buttons[0], r->x - 2581.0f * RoomScale, EntityY(r->RoomDoors[3]->buttons[0], 1), r->z - 1631.0f * RoomScale, 1);
			PositionEntity(r->RoomDoors[3]->buttons[1], r->x - 2951.0f * RoomScale, EntityY(r->RoomDoors[3]->buttons[1], 1), r->z - 1553.0f * RoomScale, 1);

			// For i = 0 To 3
			//	If (i Mod 2) = 1
			//		AssignElevatorObj(r\Objects[i],r\RoomDoors[i],2)
			//	Else
			//		AssignElevatorObj(r\Objects[i],r\RoomDoors[i],True)
			//	EndIf
			// Next

			// storage room doors
			r->RoomDoors[4] = CreateDoor(r->zone, r->x + 272.0f * RoomScale, -3552.0f * RoomScale, r->z + 104.0f * RoomScale, 90.0f, r, 0);
			r->RoomDoors[4]->AutoClose = 0;
			r->RoomDoors[4]->open = 1;
			r->RoomDoors[4]->locked = 1;
			r->RoomDoors[5] = CreateDoor(r->zone, r->x + 264.0f * RoomScale, -3520.0f * RoomScale, r->z - 1824.0f * RoomScale, 90.0f, r, 0);
			r->RoomDoors[5]->AutoClose = 0;
			r->RoomDoors[5]->open = 1;
			r->RoomDoors[5]->locked = 1;
			r->RoomDoors[6] = CreateDoor(r->zone, r->x - 264.0f * RoomScale, -3520.0f * RoomScale, r->z + 1824.0f * RoomScale, 90.0f, r, 0);
			r->RoomDoors[6]->AutoClose = 0;
			r->RoomDoors[6]->open = 1;
			r->RoomDoors[6]->locked = 1;

			d = CreateDoor(0, r->x, 0.0f, r->z, 0.0f, r, 0, 2, -2);

			it = CreateItem("Document SCP-049", "paper", r->x - 608.0f * RoomScale, r->y - 3332.0f * RoomScale, r->z + 876.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Level 4 Key Card", "key4", r->x - 512.0f * RoomScale, r->y - 3412.0f * RoomScale, r->z + 864.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("First Aid Kit", "firstaid", r->x + 385.0f * RoomScale, r->y - 3412.0f * RoomScale, r->z + 271.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			d = CreateDoor(r->zone, r->x - 272.0f * RoomScale, r->y - 3552.0f * RoomScale, r->z + 98.0f * RoomScale, 90.0f, r, 1, 1);
			d->AutoClose = 0;
			d->open = 1;
			d->MTFClose = 0;
			d->locked = 1;
			for (i = 0; i <= 1; i++) {
				FreeEntity(d->buttons[i]);
				d->buttons[i] = 0;
			}

			d = CreateDoor(r->zone, r->x - 2990.0f * RoomScale, r->y - 3520.0f * RoomScale, r->z - 1824.0f * RoomScale, 90.0f, r, 0, 2);
			d->locked = 1;
			d->DisableWaypoint = 1;
			d = CreateDoor(r->zone, r->x - 896.0f * RoomScale, r->y, r->z - 640.0f * RoomScale, 90.0f, r, 0, 2);
			d->locked = 1;
			d->DisableWaypoint = 1;

			r->Objects[10] = CreatePivot(r->obj);
			PositionEntity(r->Objects[10], r->x - 832.0f * RoomScale, r->y - 3484.0f * RoomScale, r->z + 1572.0f * RoomScale, 1);

			// Spawnpoint for the map layout document
			r->Objects[11] = CreatePivot(r->obj);
			PositionEntity(r->Objects[11], r->x + 2642.0f * RoomScale, r->y - 3516.0f * RoomScale, r->z + 1822.0f * RoomScale, 1);
			r->Objects[12] = CreatePivot(r->obj);
			PositionEntity(r->Objects[12], r->x - 2666.0f * RoomScale, r->y - 3516.0f * RoomScale, r->z - 1792.0f * RoomScale, 1);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2_2") {
			// [Block]
			for (r2 = bbFirst<Rooms>(); r2 != nullptr; r2 = bbAfter(r2)) {
				if (r2 != r) {
					if (r2->RoomTemplate->Name == "room2_2") {
						r->Objects[0] = CopyEntity(r2->Objects[0]); // don't load the mesh again
						break;
					}
				}
			}
			if (r->Objects[0] == 0) r->Objects[0] = LoadMesh_Strict("GFX\\map\\fan.b3d");
			ScaleEntity(r->Objects[0], RoomScale, RoomScale, RoomScale);
			PositionEntity(r->Objects[0], r->x - 248.0f * RoomScale, 528.0f * RoomScale, r->z, 0);
			EntityParent(r->Objects[0], r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room012") {
			// [Block]
			d = CreateDoor(r->zone, r->x + 264.0f * RoomScale, 0.0f, r->z + 672.0f * RoomScale, 270.0f, r, 0, 0, 3);
			PositionEntity(d->buttons[0], r->x + 224.0f * RoomScale, EntityY(d->buttons[0], 1), r->z + 540.0f * RoomScale, 1);
			PositionEntity(d->buttons[1], r->x + 304.0f * RoomScale, EntityY(d->buttons[1], 1), r->z + 840.0f * RoomScale, 1);
			TurnEntity(d->buttons[1], 0.0f, 0.0f, 0.0f, 1);

			r->RoomDoors[0] = CreateDoor(r->zone, r->x - 512.0f * RoomScale, -768.0f * RoomScale, r->z - 336.0f * RoomScale, 0.0f, r, 0, 0);
			r->RoomDoors[0]->AutoClose = 0;
			r->RoomDoors[0]->open = 0;
			r->RoomDoors[0]->locked = 1;
			PositionEntity(r->RoomDoors[0]->buttons[0], r->x + 176.0f * RoomScale, -512.0f * RoomScale, r->z - 364.0f * RoomScale, 1);
			FreeEntity(r->RoomDoors[0]->buttons[1]);
			r->RoomDoors[0]->buttons[1] = 0;

			r->Objects[0] = CopyEntity(LeverBaseOBJ);
			r->Objects[1] = CopyEntity(LeverOBJ);

			r->Levers[0] = r->Objects[1];

			for (i = 0; i <= 1; i++) {
				ScaleEntity(r->Objects[i], 0.04f, 0.04f, 0.04f);
				PositionEntity(r->Objects[i], r->x + 240.0f * RoomScale, r->y - 512.0f * RoomScale, r->z - 364.0f * RoomScale, 1);

				EntityParent(r->Objects[i], r->obj);
			}
			// RotateEntity(r\Objects[0], 0, 0, 0)
			RotateEntity(r->Objects[1], 10.0f, -180.0f, 0.0f);

			EntityPickMode(r->Objects[1], 1, 0);
			EntityRadius(r->Objects[1], 0.1f);

			r->Objects[2] = LoadMesh_Strict("GFX\\map\\room012_2.b3d");
			ScaleEntity(r->Objects[2], RoomScale, RoomScale, RoomScale);
			PositionEntity(r->Objects[2], r->x - 360.0f * RoomScale, -130.0f * RoomScale, r->z + 456.0f * RoomScale, 0);
			EntityParent(r->Objects[2], r->obj);

			r->Objects[3] = CreateSprite();
			PositionEntity(r->Objects[3], r->x - 43.5f * RoomScale, -574.0f * RoomScale, r->z - 362.0f * RoomScale);
			ScaleSprite(r->Objects[3], 0.015f, 0.015f);
			EntityTexture(r->Objects[3], LightSpriteTex(1));
			EntityBlend(r->Objects[3], 3);
			EntityParent(r->Objects[3], r->obj);
			HideEntity(r->Objects[3]);

			r->Objects[4] = LoadMesh_Strict("GFX\\map\\room012_3.b3d");
			tex = LoadTexture_Strict("GFX\\map\\scp-012_0.jpg");
			EntityTexture(r->Objects[4], tex, 0, 1);
			ScaleEntity(r->Objects[4], RoomScale, RoomScale, RoomScale);
			PositionEntity(r->Objects[4], r->x - 360.0f * RoomScale, -130.0f * RoomScale, r->z + 456.0f * RoomScale, 0);
			EntityParent(r->Objects[4], r->Objects[2]);

			it = CreateItem("Document SCP-012", "paper", r->x - 56.0f * RoomScale, r->y - 576.0f * RoomScale, r->z - 408.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Severed Hand", "hand", r->x - 784.0f * RoomScale, -576.0f * RoomScale + 0.3f, r->z + 640.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			de = CreateDecal(3, r->x - 784.0f * RoomScale, -768.0f * RoomScale + 0.01f, r->z + 640.0f * RoomScale, 90.0f, Rnd(360.0f), 0.0f);
			de->Size = 0.5f;
			ScaleSprite(de->obj, de->Size, de->Size);
			EntityParent(de->obj, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "tunnel2") {
			// [Block]
			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x, 544.0f * RoomScale, r->z + 512.0f * RoomScale, 1);

			r->Objects[1] = CreatePivot(r->obj);
			PositionEntity(r->Objects[1], r->x, 544.0f * RoomScale, r->z - 512.0f * RoomScale, 1);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2pipes") {
			// [Block]
			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x + 368.0f * RoomScale, 0.0f, r->z, 1);

			r->Objects[1] = CreatePivot(r->obj);
			PositionEntity(r->Objects[1], r->x - 368.0f * RoomScale, 0.0f, r->z, 1);

			r->Objects[2] = CreatePivot(r->obj);
			PositionEntity(r->Objects[2], r->x + 224.0f * RoomScale - 0.005f, 192.0f * RoomScale, r->z, 1);

			r->Objects[3] = CreatePivot(r->obj);
			PositionEntity(r->Objects[3], r->x - 224.0f * RoomScale + 0.005f, 192.0f * RoomScale, r->z, 1);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room3pit") {
			// [Block]
			em = CreateEmitter(r->x + 512.0f * RoomScale, -76.0f * RoomScale, r->z - 688.0f * RoomScale, 0);
			TurnEntity(em->Obj, -90.0f, 0.0f, 0.0f);
			EntityParent(em->Obj, r->obj);
			em->RandAngle = 55.0f;
			em->Speed = 0.0005f;
			em->Achange = -0.015f;
			em->SizeChange = 0.007f;

			em = CreateEmitter(r->x - 512.0f * RoomScale, -76.0f * RoomScale, r->z - 688.0f * RoomScale, 0);
			TurnEntity(em->Obj, -90.0f, 0.0f, 0.0f);
			EntityParent(em->Obj, r->obj);
			em->RandAngle = 55.0f;
			em->Speed = 0.0005f;
			em->Achange = -0.015f;
			em->SizeChange = 0.007f;

			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x + 704.0f * RoomScale, 112.0f * RoomScale, r->z - 416.0f * RoomScale, 1);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2servers") {
			// [Block]
			d = CreateDoor(0, r->x, 0.0f, r->z, 0.0f, r, 0, 2, 0);
			d->locked = 1;

			r->RoomDoors[0] = CreateDoor(r->zone, r->x - 208.0f * RoomScale, 0.0f, r->z - 736.0f * RoomScale, 90.0f, r, 1, 0, 0, "", 1);
			r->RoomDoors[0]->AutoClose = 0;
			r->RoomDoors[1] = CreateDoor(r->zone, r->x - 208.0f * RoomScale, 0.0f, r->z + 736.0f * RoomScale, 90.0f, r, 1, 0, 0, "", 1);
			r->RoomDoors[1]->AutoClose = 0;

			r->RoomDoors[2] = CreateDoor(r->zone, r->x - 672.0f * RoomScale, 0.0f, r->z - 1024.0f * RoomScale, 0.0f, r, 0, 0, 0, "GEAR");
			r->RoomDoors[2]->AutoClose = 0;
			r->RoomDoors[2]->DisableWaypoint = 1;
			FreeEntity(r->RoomDoors[2]->buttons[0]);
			r->RoomDoors[2]->buttons[0] = 0;
			FreeEntity(r->RoomDoors[2]->buttons[1]);
			r->RoomDoors[2]->buttons[1] = 0;

			for (n = 0; n <= 2; n++) {
				r->Objects[n * 2] = CopyEntity(LeverBaseOBJ);
				r->Objects[n * 2 + 1] = CopyEntity(LeverOBJ);

				r->Levers[n] = r->Objects[n * 2 + 1];

				for (i = 0; i <= 1; i++) {
					ScaleEntity(r->Objects[n * 2 + i], 0.03f, 0.03f, 0.03f);

					switch (n) {
						case 0: { // power switch
							PositionEntity(r->Objects[n * 2 + i], r->x - 1260.0f * RoomScale, r->y + 234.0f * RoomScale, r->z + 750.0f * RoomScale, 1);
							break;
						}
						case 1: { // generator fuel pump
							PositionEntity(r->Objects[n * 2 + i], r->x - 920.0f * RoomScale, r->y + 164.0f * RoomScale, r->z + 898.0f * RoomScale, 1);
							break;
						}
						case 2: { // generator on/off
							PositionEntity(r->Objects[n * 2 + i], r->x - 837.0f * RoomScale, r->y + 152.0f * RoomScale, r->z + 886.0f * RoomScale, 1);
							break;
						}
					}

					EntityParent(r->Objects[n * 2 + i], r->obj);
				}
				// RotateEntity(r\Objects[n * 2], 0, -90, 0)
				RotateEntity(r->Objects[n * 2 + 1], 81.0f, -180.0f, 0.0f);

				// EntityPickMode(r\Objects[n * 2 + 1], 2)
				EntityPickMode(r->Objects[n * 2 + 1], 1, 0);
				EntityRadius(r->Objects[n * 2 + 1], 0.1f);
				// makecollbox(r\Objects[n * 2 + 1])
			}

			RotateEntity(r->Objects[2 + 1], -81.0f, -180.0f, 0.0f);
			RotateEntity(r->Objects[4 + 1], -81.0f, -180.0f, 0.0f);

			// 096 spawnpoint
			//			r\Objects[6]=CreatePivot(r\obj)
			//			PositionEntity(r\Objects[6], r\x - 848*RoomScale, 0.5, r\z-576*RoomScale, True)
			r->Objects[6] = CreatePivot(r->obj);
			PositionEntity(r->Objects[6], r->x - 320.0f * RoomScale, 0.5f, r->z, 1);
			// guard spawnpoint
			r->Objects[7] = CreatePivot(r->obj);
			PositionEntity(r->Objects[7], r->x - 1328.0f * RoomScale, 0.5f, r->z + 528.0f * RoomScale, 1);
			// the point where the guard walks to
			r->Objects[8] = CreatePivot(r->obj);
			PositionEntity(r->Objects[8], r->x - 1376.0f * RoomScale, 0.5f, r->z + 32.0f * RoomScale, 1);

			r->Objects[9] = CreatePivot(r->obj);
			PositionEntity(r->Objects[9], r->x - 848.0f * RoomScale, 0.5f, r->z + 576.0f * RoomScale, 1);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room3servers") {
			// [Block]
			it = CreateItem("9V Battery", "bat", r->x - 132.0f * RoomScale, r->y - 368.0f * RoomScale, r->z - 648.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			if (Rand(2) == 1) {
				it = CreateItem("9V Battery", "bat", r->x - 76.0f * RoomScale, r->y - 368.0f * RoomScale, r->z - 648.0f * RoomScale);
				EntityParent(it->collider, r->obj);
			}
			if (Rand(2) == 1) {
				it = CreateItem("9V Battery", "bat", r->x - 196.0f * RoomScale, r->y - 368.0f * RoomScale, r->z - 648.0f * RoomScale);
				EntityParent(it->collider, r->obj);
			}

			it = CreateItem("S-NAV 300 Navigator", "nav", r->x + 124.0f * RoomScale, r->y - 368.0f * RoomScale, r->z - 648.0f * RoomScale);
			it->state = 20.0f;
			EntityParent(it->collider, r->obj);

			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x + 736.0f * RoomScale, -512.0f * RoomScale, r->z - 400.0f * RoomScale, 1);
			r->Objects[1] = CreatePivot(r->obj);
			PositionEntity(r->Objects[1], r->x - 552.0f * RoomScale, -512.0f * RoomScale, r->z - 528.0f * RoomScale, 1);
			r->Objects[2] = CreatePivot(r->obj);
			PositionEntity(r->Objects[2], r->x + 736.0f * RoomScale, -512.0f * RoomScale, r->z + 272.0f * RoomScale, 1);

			r->Objects[3] = LoadMesh_Strict("GFX\\npcs\\duck_low_res.b3d");
			ScaleEntity(r->Objects[3], 0.07f, 0.07f, 0.07f);
			tex = LoadTexture_Strict("GFX\\npcs\\duck2.png");
			EntityTexture(r->Objects[3], tex);
			PositionEntity(r->Objects[3], r->x + 928.0f * RoomScale, -640.0f * RoomScale, r->z + 704.0f * RoomScale);

			EntityParent(r->Objects[3], r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room3servers2") {
			// [Block]
			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x - 504.0f * RoomScale, -512.0f * RoomScale, r->z + 271.0f * RoomScale, 1);
			r->Objects[1] = CreatePivot(r->obj);
			PositionEntity(r->Objects[1], r->x + 628.0f * RoomScale, -512.0f * RoomScale, r->z + 271.0f * RoomScale, 1);
			r->Objects[2] = CreatePivot(r->obj);
			PositionEntity(r->Objects[2], r->x - 532.0f * RoomScale, -512.0f * RoomScale, r->z - 877.0f * RoomScale, 1);

			it = CreateItem("Document SCP-970", "paper", r->x + 960.0f * RoomScale, r->y - 448.0f * RoomScale, r->z + 251.0f * RoomScale);
			RotateEntity(it->collider, 0.0f, float(r->angle), 0.0f);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Gas Mask", "gasmask", r->x + 954.0f * RoomScale, r->y - 504.0f * RoomScale, r->z + 235.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "testroom") {
			// [Block]
			for (xtemp = 0; xtemp <= 1; xtemp++) {
				for (ztemp = -1; ztemp <= 1; ztemp++) {
					r->Objects[xtemp * 3 + (ztemp + 1)] = CreatePivot();
					PositionEntity(r->Objects[xtemp * 3 + (ztemp + 1)], r->x + (-236.0f + 280.0f * float(xtemp)) * RoomScale, -700.0f * RoomScale, r->z + 384.0f * float(ztemp) * RoomScale);
					EntityParent(r->Objects[xtemp * 3 + (ztemp + 1)], r->obj);
				}
			}

			r->Objects[6] = CreatePivot();
			PositionEntity(r->Objects[6], r->x + 754.0f * RoomScale, r->y - 1248.0f * RoomScale, r->z);
			EntityParent(r->Objects[6], r->obj);

			sc = CreateSecurityCam(r->x + 744.0f * RoomScale, r->y - 856.0f * RoomScale, r->z + 236.0f * RoomScale, r);
			sc->FollowPlayer = 1;

			CreateDoor(0, r->x + 720.0f * RoomScale, 0.0f, r->z, 0.0f, r, 0, 2, -1);

			CreateDoor(0, r->x - 624.0f * RoomScale, -1280.0f * RoomScale, r->z, 90.0f, r, 1);

			it = CreateItem("Document SCP-682", "paper", r->x + 656.0f * RoomScale, r->y - 1200.0f * RoomScale, r->z - 16.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2closets") {
			// [Block]
			it = CreateItem("Document SCP-1048", "paper", r->x + 736.0f * RoomScale, r->y + 176.0f * RoomScale, r->z + 736.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Gas Mask", "gasmask", r->x + 736.0f * RoomScale, r->y + 176.0f * RoomScale, r->z + 544.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("9V Battery", "bat", r->x + 736.0f * RoomScale, r->y + 176.0f * RoomScale, r->z - 448.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			if (Rand(2) == 1) {
				it = CreateItem("9V Battery", "bat", r->x + 730.0f * RoomScale, r->y + 176.0f * RoomScale, r->z - 496.0f * RoomScale);
				EntityParent(it->collider, r->obj);
			}
			if (Rand(2) == 1) {
				it = CreateItem("9V Battery", "bat", r->x + 740.0f * RoomScale, r->y + 176.0f * RoomScale, r->z - 560.0f * RoomScale);
				EntityParent(it->collider, r->obj);
			}

			it = CreateItem("Level 1 Key Card", "key1", r->x + 736.0f * RoomScale, r->y + 240.0f * RoomScale, r->z + 752.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			bbRef<Items> clipboard = CreateItem("Clipboard", "clipboard", r->x + 736.0f * RoomScale, r->y + 224.0f * RoomScale, r->z - 480.0f * RoomScale);
			EntityParent(clipboard->collider, r->obj);

			it = CreateItem("Incident Report SCP-1048-A", "paper", r->x + 736.0f * RoomScale, r->y + 224.0f * RoomScale, r->z - 480.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			// clipboard\SecondInv[0] = it
			HideEntity(it->collider);

			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x - 1120.0f * RoomScale, -256.0f * RoomScale, r->z + 896.0f * RoomScale, 1);
			r->Objects[1] = CreatePivot(r->obj);
			PositionEntity(r->Objects[1], r->x - 1232.0f * RoomScale, -256.0f * RoomScale, r->z - 160.0f * RoomScale, 1);

			d = CreateDoor(0, r->x - 240.0f * RoomScale, 0.0f, r->z, 90.0f, r, 0);
			PositionEntity(d->buttons[0], r->x - 230.0f * RoomScale, EntityY(d->buttons[0], 1), EntityZ(d->buttons[0], 1), 1);
			PositionEntity(d->buttons[1], r->x - 250.0f * RoomScale, EntityY(d->buttons[1], 1), EntityZ(d->buttons[1], 1), 1);
			d->open = 0;
			d->AutoClose = 0;

			sc = CreateSecurityCam(r->x, r->y + 704.0f * RoomScale, r->z + 863.0f * RoomScale, r);
			sc->angle = 180.0f;
			sc->turn = 45.0f;
			TurnEntity(sc->CameraObj, 20.0f, 0.0f, 0.0f);
			// sc\FollowPlayer = True
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2offices") {
			// [Block]
			it = CreateItem("Document SCP-106", "paper", r->x + 404.0f * RoomScale, r->y + 145.0f * RoomScale, r->z + 559.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Level 2 Key Card", "key2", r->x - 156.0f * RoomScale, r->y + 151.0f * RoomScale, r->z + 72.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("S-NAV 300 Navigator", "nav", r->x + 305.0f * RoomScale, r->y + 153.0f * RoomScale, r->z + 944.0f * RoomScale);
			it->state = 20.0f;
			EntityParent(it->collider, r->obj);

			it = CreateItem("Notification", "paper", r->x - 137.0f * RoomScale, r->y + 153.0f * RoomScale, r->z + 464.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			w = CreateWaypoint(r->x - 32.0f * RoomScale, r->y + 66.0f * RoomScale, r->z + 288.0f * RoomScale, nullptr, r);
			w2 = CreateWaypoint(r->x, r->y + 66.0f * RoomScale, r->z - 448.0f * RoomScale, nullptr, r);
			w->connected[0] = w2;
			w->dist[0] = EntityDistance(w->obj, w2->obj);
			w2->connected[0] = w;
			w2->dist[0] = w->dist[0];
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2offices2") {
			// [Block]
			it = CreateItem("Level 1 Key Card", "key1", r->x - 368.0f * RoomScale, r->y - 48.0f * RoomScale, r->z + 80.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Document SCP-895", "paper", r->x - 800.0f * RoomScale, r->y - 48.0f * RoomScale, r->z + 368.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			if (Rand(2) == 1) {
				it = CreateItem("Document SCP-860", "paper", r->x - 800.0f * RoomScale, r->y - 48.0f * RoomScale, r->z - 464.0f * RoomScale);
			} else {
				it = CreateItem("SCP-093 Recovered Materials", "paper", r->x - 800.0f * RoomScale, r->y - 48.0f * RoomScale, r->z - 464.0f * RoomScale);
			}
			EntityParent(it->collider, r->obj);

			it = CreateItem("S-NAV 300 Navigator", "nav", r->x - 336.0f * RoomScale, r->y - 48.0f * RoomScale, r->z - 480.0f * RoomScale);
			it->state = 28.0f;
			EntityParent(it->collider, r->obj);

			r->Objects[0] = LoadMesh_Strict("GFX\\npcs\\duck_low_res.b3d");
			ScaleEntity(r->Objects[0], 0.07f, 0.07f, 0.07f);

			EntityParent(r->Objects[0], r->obj);

			r->Objects[1] = CreatePivot(r->obj);
			PositionEntity(r->Objects[1], r->x - 808.0f * RoomScale, -72.0f * RoomScale, r->z - 40.0f * RoomScale, 1);
			r->Objects[2] = CreatePivot(r->obj);
			PositionEntity(r->Objects[2], r->x - 488.0f * RoomScale, 160.0f * RoomScale, r->z + 700.0f * RoomScale, 1);
			r->Objects[3] = CreatePivot(r->obj);
			PositionEntity(r->Objects[3], r->x - 488.0f * RoomScale, 160.0f * RoomScale, r->z - 668.0f * RoomScale, 1);
			r->Objects[4] = CreatePivot(r->obj);
			PositionEntity(r->Objects[4], r->x - 572.0f * RoomScale, 350.0f * RoomScale, r->z - 4.0f * RoomScale, 1);

			temp = Rand(1, 4);
			PositionEntity(r->Objects[0], EntityX(r->Objects[temp], 1), EntityY(r->Objects[temp], 1), EntityZ(r->Objects[temp], 1), 1);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2offices3") {
			// [Block]
			if (Rand(2) == 1) {
				it = CreateItem("Mobile Task Forces", "paper", r->x + 744.0f * RoomScale, r->y + 240.0f * RoomScale, r->z + 944.0f * RoomScale);
				EntityParent(it->collider, r->obj);
			} else {
				it = CreateItem("Security Clearance Levels", "paper", r->x + 680.0f * RoomScale, r->y + 240.0f * RoomScale, r->z + 944.0f * RoomScale);
				EntityParent(it->collider, r->obj);
			}

			it = CreateItem("Object Classes", "paper", r->x + 160.0f * RoomScale, r->y + 240.0f * RoomScale, r->z + 568.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Document", "paper", r->x - 1440.0f * RoomScale, r->y + 624.0f * RoomScale, r->z + 152.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Radio Transceiver", "radio", r->x - 1184.0f * RoomScale, r->y + 480.0f * RoomScale, r->z - 800.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			for (i = 0; i <= Rand(0, 1); i++) {
				it = CreateItem("ReVision Eyedrops", "eyedrops", r->x - 1529.0f * RoomScale, r->y + 563.0f * RoomScale, r->z - 572.0f * RoomScale + float(i) * 0.05f);
				EntityParent(it->collider, r->obj);
			}

			it = CreateItem("9V Battery", "bat", r->x - 1545.0f * RoomScale, r->y + 603.0f * RoomScale, r->z - 372.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			if (Rand(2) == 1) {
				it = CreateItem("9V Battery", "bat", r->x - 1540.0f * RoomScale, r->y + 603.0f * RoomScale, r->z - 340.0f * RoomScale);
				EntityParent(it->collider, r->obj);
			}
			if (Rand(2) == 1) {
				it = CreateItem("9V Battery", "bat", r->x - 1529.0f * RoomScale, r->y + 603.0f * RoomScale, r->z - 308.0f * RoomScale);
				EntityParent(it->collider, r->obj);
			}

			r->RoomDoors[0] = CreateDoor(r->zone, r->x - 1056.0f * RoomScale, 384.0f * RoomScale, r->z + 290.0f * RoomScale, 90.0f, r, 1);
			r->RoomDoors[0]->AutoClose = 0;
			r->RoomDoors[0]->open = 1;
			PositionEntity(r->RoomDoors[0]->buttons[0], EntityX(r->RoomDoors[0]->buttons[0], 1), EntityY(r->RoomDoors[0]->buttons[0], 1), r->z + 161.0f * RoomScale, 1);
			PositionEntity(r->RoomDoors[0]->buttons[1], EntityX(r->RoomDoors[0]->buttons[1], 1), EntityY(r->RoomDoors[0]->buttons[1], 1), r->z + 161.0f * RoomScale, 1);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "start") {
			// [Block]
			// the containment doors
			r->RoomDoors[1] = CreateDoor(r->zone, r->x + 4000.0f * RoomScale, 384.0f * RoomScale, r->z + 1696.0f * RoomScale, 90.0f, r, 1, 1);
			r->RoomDoors[1]->locked = 0;
			r->RoomDoors[1]->AutoClose = 0;
			r->RoomDoors[1]->dir = 1;
			r->RoomDoors[1]->open = 1;
			FreeEntity(r->RoomDoors[1]->buttons[0]);
			r->RoomDoors[1]->buttons[0] = 0;
			FreeEntity(r->RoomDoors[1]->buttons[1]);
			r->RoomDoors[1]->buttons[1] = 0;
			r->RoomDoors[1]->MTFClose = 0;

			r->RoomDoors[2] = CreateDoor(r->zone, r->x + 2704.0f * RoomScale, 384.0f * RoomScale, r->z + 624.0f * RoomScale, 90.0f, r, 0);
			r->RoomDoors[2]->AutoClose = 0;
			r->RoomDoors[2]->open = 0;
			FreeEntity(r->RoomDoors[2]->buttons[0]);
			r->RoomDoors[2]->buttons[0] = 0;
			FreeEntity(r->RoomDoors[2]->buttons[1]);
			r->RoomDoors[2]->buttons[1] = 0;
			r->RoomDoors[2]->MTFClose = 0;

			d = CreateDoor(r->zone, r->x + 1392.0f * RoomScale, 384.0f * RoomScale, r->z + 64.0f * RoomScale, 90.0f, r, 1);
			d->AutoClose = 0;
			d->MTFClose = 0;
			d->locked = 1;

			d = CreateDoor(r->zone, r->x - 640.0f * RoomScale, 384.0f * RoomScale, r->z + 64.0f * RoomScale, 90.0f, r, 0);
			d->locked = 1;
			d->AutoClose = 0;

			d = CreateDoor(r->zone, r->x + 1280.0f * RoomScale, 384.0f * RoomScale, r->z + 312.0f * RoomScale, 180.0f, r, 1);
			d->locked = 1;
			d->AutoClose = 0;
			PositionEntity(d->buttons[0], r->x + 1120.0f * RoomScale, EntityY(d->buttons[0], 1), r->z + 328.0f * RoomScale, 1);
			PositionEntity(d->buttons[1], r->x + 1120.0f * RoomScale, EntityY(d->buttons[1], 1), r->z + 296.0f * RoomScale, 1);
			FreeEntity(d->obj2);
			d->obj2 = 0;
			d->MTFClose = 0;

			d = CreateDoor(r->zone, r->x, 0.0f, r->z + 1184.0f * RoomScale, 0.0f, r, 0);
			d->locked = 1;

			r->Objects[0] = LoadMesh_Strict("GFX\\map\\IntroDesk.b3d");
			ScaleEntity(r->Objects[0], RoomScale, RoomScale, RoomScale);
			PositionEntity(r->Objects[0], r->x + 272.0f * RoomScale, 0.0f, r->z + 400.0f * RoomScale);
			EntityParent(r->Objects[0], r->obj);

			de = CreateDecal(0, r->x + 272.0f * RoomScale, 0.005f, r->z + 262.0f * RoomScale, 90.0f, float(Rand(360)), 0.0f);
			EntityParent(de->obj, r->obj);

			r->Objects[1] = LoadMesh_Strict("GFX\\map\\IntroDrawer.b3d");
			ScaleEntity(r->Objects[1], RoomScale, RoomScale, RoomScale);
			PositionEntity(r->Objects[1], r->x + 448.0f * RoomScale, 0.0f, r->z + 192.0f * RoomScale);
			EntityParent(r->Objects[1], r->obj);

			de = CreateDecal(0, r->x + 456.0f * RoomScale, 0.005f, r->z + 135.0f * RoomScale, 90.0f, float(Rand(360)), 0.0f);
			EntityParent(de->obj, r->obj);

			sc = CreateSecurityCam(r->x - 336.0f * RoomScale, r->y + 352.0f * RoomScale, r->z + 48.0f * RoomScale, r, 1);
			sc->angle = 270.0f;
			sc->turn = 45.0f;
			sc->room = r;
			TurnEntity(sc->CameraObj, 20.0f, 0.0f, 0.0f);
			EntityParent(sc->obj, r->obj);

			PositionEntity(sc->ScrObj, r->x + 1456.0f * RoomScale, 608.0f * RoomScale, r->z + 352.0f * RoomScale);
			TurnEntity(sc->ScrObj, 0.0f, 90.0f, 0.0f);
			EntityParent(sc->ScrObj, r->obj);

			r->Objects[2] = CreatePivot();
			PositionEntity(r->Objects[2], EntityX(r->obj) + 40.0f * RoomScale, 460.0f * RoomScale, EntityZ(r->obj) + 1072.0f * RoomScale);
			r->Objects[3] = CreatePivot();
			PositionEntity(r->Objects[3], EntityX(r->obj) - 80.0f * RoomScale, 100.0f * RoomScale, EntityZ(r->obj) + 526.0f * RoomScale);
			r->Objects[4] = CreatePivot();
			PositionEntity(r->Objects[4], EntityX(r->obj) - 128.0f * RoomScale, 100.0f * RoomScale, EntityZ(r->obj) + 320.0f * RoomScale);

			r->Objects[5] = CreatePivot();
			PositionEntity(r->Objects[5], EntityX(r->obj) + 660.0f * RoomScale, 100.0f * RoomScale, EntityZ(r->obj) + 526.0f * RoomScale);
			r->Objects[6] = CreatePivot();
			PositionEntity(r->Objects[6], EntityX(r->obj) + 700.0f * RoomScale, 100.0f * RoomScale, EntityZ(r->obj) + 320.0f * RoomScale);

			r->Objects[7] = CreatePivot();
			PositionEntity(r->Objects[7], EntityX(r->obj) + 1472.0f * RoomScale, 100.0f * RoomScale, EntityZ(r->obj) + 912.0f * RoomScale);

			for (i = 2; i <= 7; i++) {
				EntityParent(r->Objects[i], r->obj);
			}

			// 3384,510,2400
			CreateDevilEmitter(r->x + 3384.0f * RoomScale, r->y + 510.0f * RoomScale, r->z + 2400.0f * RoomScale, r, 1, 4.0f);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2scps") {
			// [Block]
			d = CreateDoor(r->zone, r->x + 264.0f * RoomScale, 0.0f, r->z, 90.0f, r, 1, 0, 3);
			d->AutoClose = 0;
			d->open = 0;
			PositionEntity(d->buttons[0], r->x + 320.0f * RoomScale, EntityY(d->buttons[0], 1), EntityZ(d->buttons[0], 1), 1);
			PositionEntity(d->buttons[1], r->x + 224.0f * RoomScale, EntityY(d->buttons[1], 1), EntityZ(d->buttons[1], 1), 1);

			d = CreateDoor(r->zone, r->x - 264.0f * RoomScale, 0.0f, r->z, 270.0f, r, 1, 0, 3);
			d->AutoClose = 0;
			d->open = 0;
			PositionEntity(d->buttons[0], r->x - 320.0f * RoomScale, EntityY(d->buttons[0], 1), EntityZ(d->buttons[0], 1), 1);
			PositionEntity(d->buttons[1], r->x - 224.0f * RoomScale, EntityY(d->buttons[1], 1), EntityZ(d->buttons[1], 1), 1);

			r->RoomDoors[1] = CreateDoor(r->zone, r->x - 560.0f * RoomScale, 0.0f, r->z - 272.0f * RoomScale, 0.0f, r, 1, 0, 3);
			r->RoomDoors[1]->AutoClose = 0;
			r->RoomDoors[1]->open = 0;

			r->RoomDoors[2] = CreateDoor(r->zone, r->x + 560.0f * RoomScale, 0.0f, r->z - 272.0f * RoomScale, 180.0f, r, 1, 0, 3);
			r->RoomDoors[2]->AutoClose = 0;
			r->RoomDoors[2]->open = 0;

			r->RoomDoors[3] = CreateDoor(r->zone, r->x + 560.0f * RoomScale, 0.0f, r->z + 272.0f * RoomScale, 180.0f, r, 1, 0, 3);
			r->RoomDoors[3]->AutoClose = 0;
			r->RoomDoors[3]->open = 0;

			r->RoomDoors[4] = CreateDoor(r->zone, r->x - 560.0f * RoomScale, 0.0f, r->z + 272.0f * RoomScale, 0.0f, r, 1, 0, 3);
			r->RoomDoors[4]->AutoClose = 0;
			r->RoomDoors[4]->open = 0;

			it = CreateItem("SCP-714", "scp714", r->x - 552.0f * RoomScale, r->y + 220.0f * RoomScale, r->z - 760.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("SCP-1025", "scp1025", r->x + 552.0f * RoomScale, r->y + 224.0f * RoomScale, r->z - 758.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("SCP-860", "scp860", r->x + 568.0f * RoomScale, r->y + 178.0f * RoomScale, r->z + 760.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			sc = CreateSecurityCam(r->x + 560.0f * RoomScale, r->y + 386.0f * RoomScale, r->z - 416.0f * RoomScale, r);
			sc->angle = 180.0f;
			sc->turn = 30.0f;
			TurnEntity(sc->CameraObj, 30.0f, 0.0f, 0.0f);
			EntityParent(sc->obj, r->obj);

			sc = CreateSecurityCam(r->x - 560.0f * RoomScale, r->y + 386.0f * RoomScale, r->z - 416.0f * RoomScale, r);
			sc->angle = 180.0f;
			sc->turn = 30.0f;
			TurnEntity(sc->CameraObj, 30.0f, 0.0f, 0.0f);
			EntityParent(sc->obj, r->obj);

			sc = CreateSecurityCam(r->x + 560.0f * RoomScale, r->y + 386.0f * RoomScale, r->z + 480.0f * RoomScale, r);
			sc->angle = 0.0f;
			sc->turn = 30.0f;
			TurnEntity(sc->CameraObj, 30.0f, 0.0f, 0.0f);
			EntityParent(sc->obj, r->obj);

			sc = CreateSecurityCam(r->x - 560.0f * RoomScale, r->y + 386.0f * RoomScale, r->z + 480.0f * RoomScale, r);
			sc->angle = 0.0f;
			sc->turn = 30.0f;
			TurnEntity(sc->CameraObj, 30.0f, 0.0f, 0.0f);
			EntityParent(sc->obj, r->obj);

			it = CreateItem("Document SCP-714", "paper", r->x - 728.0f * RoomScale, r->y + 288.0f * RoomScale, r->z - 360.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Document SCP-427", "paper", r->x - 608.0f * RoomScale, r->y + 66.0f * RoomScale, r->z + 636.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			float dx = 0.0f, dy = 0.0f;
			for (i = 0; i <= 14; i++) {
				switch (i) {
					case 0: {
						dx = -64.0f;
						dz = -516.0f;
						break;
					}
					case 1: {
						dx = -96.0f;
						dz = -388.0f;
						break;
					}
					case 2: {
						dx = -128.0f;
						dz = -292.0f;
						break;
					}
					case 3: {
						dx = -128.0f;
						dz = -132.0f;
						break;
					}
					case 4: {
						dx = -160.0f;
						dz = -36.0f;
						break;
					}
					case 5: {
						dx = -192.0f;
						dz = 28.0f;
						break;
					}
					case 6: {
						dx = -384.0f;
						dz = 28.0f;
						break;
					}
					case 7: {
						dx = -448.0f;
						dz = 92.0f;
						break;
					}
					case 8: {
						dx = -480.0f;
						dz = 124.0f;
						break;
					}
					case 9: {
						dx = -512.0f;
						dz = 156.0f;
						break;
					}
					case 10: {
						dx = -544.0f;
						dz = 220.0f;
						break;
					}
					case 11: {
						dx = -544.0f;
						dz = 380.0f;
						break;
					}
					case 12: {
						dx = -544.0f;
						dz = 476.0f;
						break;
					}
					case 13: {
						dx = -544.0f;
						dz = 572.0f;
						break;
					}
					case 14: {
						dx = -544.0f;
						dz = 636.0f;
						break;
					}
				}
				int tmp13 = Rand(360);
				de = CreateDecal(Rand(15, 16), r->x + dx * RoomScale, 0.005f, r->z + dz * RoomScale, 90.0f, float(tmp13), 0.0f);
				if (i > 10) {
					de->Size = Rnd(0.2f, 0.25f);
				} else {
					de->Size = Rnd(0.1f, 0.17f);
				}
				EntityAlpha(de->obj, 1.0f);
				ScaleSprite(de->obj, de->Size, de->Size);
				EntityParent(de->obj, r->obj);
			}
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room205") {
			// [Block]
			// d.Doors = CreateDoor(r\zone, r\x + 128.0 * RoomScale, 0, r\z + 640.0 *RoomScale, 90, r, True, False, 3)
			// d\AutoClose = False : d\open = False
			r->RoomDoors[1] = CreateDoor(r->zone, r->x + 128.0f * RoomScale, 0.0f, r->z + 640.0f * RoomScale, 90.0f, r, 1, 0, 3);
			r->RoomDoors[1]->AutoClose = 0;
			r->RoomDoors[1]->open = 0;
			// PositionEntity(d\buttons[0], r\x + 320.0 * RoomScale, EntityY(d\buttons[0],True), EntityZ(d\buttons[0],True), True)
			// PositionEntity(d\buttons[1], r\x + 224.0 * RoomScale, EntityY(d\buttons[1],True), EntityZ(d\buttons[1],True), True)

			r->RoomDoors[0] = CreateDoor(r->zone, r->x - 1392.0f * RoomScale, -128.0f * RoomScale, r->z - 384.0f * RoomScale, 0.0f, r, 1, 0, 3, "", 1);
			r->RoomDoors[0]->AutoClose = 0;
			r->RoomDoors[0]->open = 0;
			FreeEntity(r->RoomDoors[0]->buttons[0]);
			r->RoomDoors[0]->buttons[0] = 0;
			FreeEntity(r->RoomDoors[0]->buttons[1]);
			r->RoomDoors[0]->buttons[1] = 0;

			sc = CreateSecurityCam(r->x - 1152.0f * RoomScale, r->y + 900.0f * RoomScale, r->z + 176.0f * RoomScale, r, 1);
			sc->angle = 90.0f;
			sc->turn = 0.0f;
			EntityParent(sc->obj, r->obj);

			sc->AllowSaving = 0;
			sc->RenderInterval = 0.0f;

			EntityParent(sc->ScrObj, 0);
			PositionEntity(sc->ScrObj, r->x - 1716.0f * RoomScale, r->y + 160.0f * RoomScale, r->z + 176.0f * RoomScale, 1);
			TurnEntity(sc->ScrObj, 0.0f, 90.0f, 0.0f);
			ScaleSprite(sc->ScrObj, 896.0f * 0.5f * RoomScale, 896.0f * 0.5f * RoomScale);

			EntityParent(sc->ScrObj, r->obj);
			// EntityBlend(sc\ScrObj, 2)

			CameraZoom(sc->Cam, 1.5f);

			HideEntity(sc->ScrOverlay);
			HideEntity(sc->MonitorObj);

			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x - 1536.0f * RoomScale, r->y + 730.0f * RoomScale, r->z + 192.0f * RoomScale, 1);
			RotateEntity(r->Objects[0], 0.0f, -90.0f, 0.0f, 1);

			r->Objects[1] = sc->ScrObj;

			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "endroom") {
			// [Block]
			r->RoomDoors[0] = CreateDoor(r->zone, r->x, 0.0f, r->z + 1136.0f * RoomScale, 0.0f, r, 0, 1, 6);
			r->RoomDoors[0]->AutoClose = 0;
			r->RoomDoors[0]->open = 0;
			FreeEntity(r->RoomDoors[0]->buttons[0]);
			r->RoomDoors[0]->buttons[0] = 0;
			FreeEntity(r->RoomDoors[0]->buttons[1]);
			r->RoomDoors[0]->buttons[1] = 0;
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "endroomc") {
			// [Block]
			d = CreateDoor(r->zone, r->x + 1024.0f * RoomScale, 0.0f, r->z, 0.0f, r, 0, 2, 0, "");
			d->open = 0;
			d->AutoClose = 0;
			d->locked = 1;
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "coffin") {
			// [Block]
			d = CreateDoor(r->zone, r->x, 0.0f, r->z - 448.0f * RoomScale, 0.0f, r, 0, 1, 2);
			d->AutoClose = 0;
			d->open = 0;
			PositionEntity(d->buttons[0], r->x - 384.0f * RoomScale, 0.7f, r->z - 280.0f * RoomScale, 1);

			sc = CreateSecurityCam(r->x - 320.0f * RoomScale, r->y + 704.0f * RoomScale, r->z + 288.0f * RoomScale, r, 1);
			sc->angle = 225.0f;
			sc->turn = 45.0f;
			sc->CoffinEffect = 1;
			TurnEntity(sc->CameraObj, 120.0f, 0.0f, 0.0f);
			EntityParent(sc->obj, r->obj);

			CoffinCam = sc;

			PositionEntity(sc->ScrObj, r->x - 800.0f * RoomScale, 288.0f * RoomScale, r->z - 340.0f * RoomScale);
			EntityParent(sc->ScrObj, r->obj);
			TurnEntity(sc->ScrObj, 0.0f, 180.0f, 0.0f);

			r->Objects[2] = CopyEntity(LeverBaseOBJ);
			r->Objects[3] = CopyEntity(LeverOBJ);

			r->Levers[0] = r->Objects[3];

			for (i = 0; i <= 1; i++) {
				ScaleEntity(r->Objects[2 + i], 0.04f, 0.04f, 0.04f);
				PositionEntity(r->Objects[2 + i], r->x - 800.0f * RoomScale, r->y + 180.0f * RoomScale, r->z - 336.0f * RoomScale, 1);

				EntityParent(r->Objects[2 + i], r->obj);
			}
			RotateEntity(r->Objects[2], 0.0f, 180.0f, 0.0f);
			RotateEntity(r->Objects[3], 10.0f, 0.0f, 0.0f);

			EntityPickMode(r->Objects[3], 1, 0);
			EntityRadius(r->Objects[3], 0.1f);

			r->Objects[0] = CreatePivot();
			PositionEntity(r->Objects[0], r->x, -1320.0f * RoomScale, r->z + 2304.0f * RoomScale);
			EntityParent(r->Objects[0], r->obj);

			it = CreateItem("Document SCP-895", "paper", r->x - 688.0f * RoomScale, r->y + 133.0f * RoomScale, r->z - 304.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Level 3 Key Card", "key3", r->x + 240.0f * RoomScale, r->y - 1456.0f * RoomScale, r->z + 2064.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Night Vision Goggles", "nvgoggles", r->x + 280.0f * RoomScale, r->y - 1456.0f * RoomScale, r->z + 2164.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			it->state = 400.0f;

			r->Objects[1] = CreatePivot(r->obj);
			PositionEntity(r->Objects[1], r->x + 96.0f * RoomScale, -1532.0f * RoomScale, r->z + 2016.0f * RoomScale, 1);

			// de.Decals = CreateDecal(0, r\x + 96.0*RoomScale, -1535.0 * RoomScale, r\z + 32.0 * RoomScale, 90, Rand(360), 0)
			// EntityParent de\obj, r\obj
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2tesla" || r->RoomTemplate->Name == "room2tesla_lcz" || r->RoomTemplate->Name == "room2tesla_hcz") {
			// [Block]
			r->Objects[0] = CreatePivot();
			PositionEntity(r->Objects[0], r->x - 114.0f * RoomScale, 0.0f, r->z);
			EntityParent(r->Objects[0], r->obj);

			r->Objects[1] = CreatePivot();
			PositionEntity(r->Objects[1], r->x + 114.0f * RoomScale, 0.0f, r->z);
			EntityParent(r->Objects[1], r->obj);

			r->Objects[2] = CreatePivot();
			PositionEntity(r->Objects[2], r->x, 0.0f, r->z);
			EntityParent(r->Objects[2], r->obj);

			r->Objects[3] = CreateSprite();
			EntityTexture(r->Objects[3], TeslaTexture);
			SpriteViewMode(r->Objects[3], 2);
			// ScaleSprite (r\Objects[3],((512.0 * RoomScale)/2.0),((512.0 * RoomScale)/2.0))
			EntityBlend(r->Objects[3], 3);
			EntityFX(r->Objects[3], 1 + 8 + 16);

			PositionEntity(r->Objects[3], r->x, 0.8f, r->z);

			HideEntity(r->Objects[3]);
			EntityParent(r->Objects[3], r->obj);

			w = CreateWaypoint(r->x, r->y + 66.0f * RoomScale, r->z + 292.0f * RoomScale, nullptr, r);
			w2 = CreateWaypoint(r->x, r->y + 66.0f * RoomScale, r->z - 284.0f * RoomScale, nullptr, r);
			w->connected[0] = w2;
			w->dist[0] = EntityDistance(w->obj, w2->obj);
			w2->connected[0] = w;
			w2->dist[0] = w->dist[0];

			r->Objects[4] = CreateSprite();
			PositionEntity(r->Objects[4], r->x - 32.0f * RoomScale, 568.0f * RoomScale, r->z);
			ScaleSprite(r->Objects[4], 0.03f, 0.03f);
			EntityTexture(r->Objects[4], LightSpriteTex(1));
			EntityBlend(r->Objects[4], 3);
			EntityParent(r->Objects[4], r->obj);
			HideEntity(r->Objects[4]);

			r->Objects[5] = CreatePivot();
			PositionEntity(r->Objects[5], r->x, 0.0f, r->z - 800.0f * RoomScale);
			EntityParent(r->Objects[5], r->obj);

			r->Objects[6] = CreatePivot();
			PositionEntity(r->Objects[6], r->x, 0.0f, r->z + 800.0f * RoomScale);
			EntityParent(r->Objects[6], r->obj);

			for (r2 = bbFirst<Rooms>(); r2 != nullptr; r2 = bbAfter(r2)) {
				if (r2 != r) {
					if (r2->RoomTemplate->Name == "room2tesla" || r2->RoomTemplate->Name == "room2tesla_lcz" || r2->RoomTemplate->Name == "room2tesla_hcz") {
						r->Objects[7] = CopyEntity(r2->Objects[7], r->obj); // don't load the mesh again
						break;
					}
				}
			}
			if (r->Objects[7] == 0) r->Objects[7] = LoadMesh_Strict("GFX\\map\\room2tesla_caution.b3d", r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2doors") {
			// [Block]
			d = CreateDoor(r->zone, r->x, 0.0f, r->z + 528.0f * RoomScale, 0.0f, r, 1);
			d->AutoClose = 0; // : d\buttons[0] = False
			PositionEntity(d->buttons[0], r->x - 832.0f * RoomScale, 0.7f, r->z + 160.0f * RoomScale, 1);
			PositionEntity(d->buttons[1], r->x + 160.0f * RoomScale, 0.7f, r->z + 536.0f * RoomScale, 1);
			// RotateEntity(d\buttons[1], 0, 90, 0, True)

			d2 = CreateDoor(r->zone, r->x, 0.0f, r->z - 528.0f * RoomScale, 180.0f, r, 1);
			d2->AutoClose = 0;
			FreeEntity(d2->buttons[0]);
			d2->buttons[0] = 0;
			PositionEntity(d2->buttons[1], r->x + 160.0f * RoomScale, 0.7f, r->z - 536.0f * RoomScale, 1);
			// RotateEntity(d2\buttons[1], 0, 90, 0, True)

			r->Objects[0] = CreatePivot();
			PositionEntity(r->Objects[0], r->x - 832.0f * RoomScale, 0.5f, r->z);
			EntityParent(r->Objects[0], r->obj);

			d2->LinkedDoor = d;
			d->LinkedDoor = d2;

			d->open = 0;
			d2->open = 1;
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "914") {
			// [Block]
			// d = CreateDoor(r\zone, r\x, 0, r\z - 368.0 * RoomScale, 0, r, False, True, 2)
			// d\dir = 1 : d\AutoClose = False : d\open = False
			// PositionEntity (d\buttons[0], r\x - 496.0 * RoomScale, 0.7, r\z - 272.0 * RoomScale, True)
			// TurnEntity(d\buttons[0], 0, 90, 0)
			r->RoomDoors[2] = CreateDoor(r->zone, r->x, 0.0f, r->z - 368.0f * RoomScale, 0.0f, r, 0, 1, 2);
			r->RoomDoors[2]->dir = 1;
			r->RoomDoors[2]->AutoClose = 0;
			r->RoomDoors[2]->open = 0;
			PositionEntity(r->RoomDoors[2]->buttons[0], r->x - 496.0f * RoomScale, 0.7f, r->z - 272.0f * RoomScale, 1);
			TurnEntity(r->RoomDoors[2]->buttons[0], 0.0f, 90.0f, 0.0f);

			r->Objects[0] = LoadMesh_Strict("GFX\\map\\914key.x");
			r->Objects[1] = LoadMesh_Strict("GFX\\map\\914knob.x");

			for (i = 0; i <= 1; i++) {
				ScaleEntity(r->Objects[i], RoomScale, RoomScale, RoomScale);
				EntityPickMode(r->Objects[i], 2);
			}

			PositionEntity(r->Objects[0], r->x, r->y + 190.0f * RoomScale, r->z + 374.0f * RoomScale);
			PositionEntity(r->Objects[1], r->x, r->y + 230.0f * RoomScale, r->z + 374.0f * RoomScale);
			EntityParent(r->Objects[0], r->obj);
			EntityParent(r->Objects[1], r->obj);

			d = CreateDoor(r->zone, r->x - 624.0f * RoomScale, 0.0f, r->z + 528.0f * RoomScale, 180.0f, r, 1);
			FreeEntity(d->obj2);
			d->obj2 = 0;
			FreeEntity(d->buttons[0]);
			d->buttons[0] = 0;
			FreeEntity(d->buttons[1]);
			d->buttons[1] = 0;
			d->dir = 4;
			r->RoomDoors[0] = d;
			d->AutoClose = 0;

			d = CreateDoor(r->zone, r->x + 816.0f * RoomScale, 0.0f, r->z + 528.0f * RoomScale, 180.0f, r, 1);
			FreeEntity(d->obj2);
			d->obj2 = 0;
			FreeEntity(d->buttons[0]);
			d->buttons[0] = 0;
			FreeEntity(d->buttons[1]);
			d->buttons[1] = 0;
			d->dir = 4;
			r->RoomDoors[1] = d;
			d->AutoClose = 0;

			r->Objects[2] = CreatePivot();
			r->Objects[3] = CreatePivot();
			PositionEntity(r->Objects[2], r->x - 712.0f * RoomScale, 0.5f, r->z + 640.0f * RoomScale);
			PositionEntity(r->Objects[3], r->x + 728.0f * RoomScale, 0.5f, r->z + 640.0f * RoomScale);
			EntityParent(r->Objects[2], r->obj);
			EntityParent(r->Objects[3], r->obj);

			it = CreateItem("Addendum: 5/14 Test Log", "paper", r->x + 954.0f * RoomScale, r->y + 228.0f * RoomScale, r->z + 127.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("First Aid Kit", "firstaid", r->x + 960.0f * RoomScale, r->y + 112.0f * RoomScale, r->z - 40.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			RotateEntity(it->collider, 0.0f, 90.0f, 0.0f);

			it = CreateItem("Dr. L's Note", "paper", r->x - 928.0f * RoomScale, 160.0f * RoomScale, r->z - 160.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "173") {
			// [Block]
			r->Objects[0] = CreatePivot();
			PositionEntity(r->Objects[0], EntityX(r->obj) + 40.0f * RoomScale, 460.0f * RoomScale, EntityZ(r->obj) + 1072.0f * RoomScale);
			r->Objects[1] = CreatePivot();
			PositionEntity(r->Objects[1], EntityX(r->obj) - 80.0f * RoomScale, 100.0f * RoomScale, EntityZ(r->obj) + 526.0f * RoomScale);
			r->Objects[2] = CreatePivot();
			PositionEntity(r->Objects[2], EntityX(r->obj) - 128.0f * RoomScale, 100.0f * RoomScale, EntityZ(r->obj) + 320.0f * RoomScale);

			r->Objects[3] = CreatePivot();
			PositionEntity(r->Objects[3], EntityX(r->obj) + 660.0f * RoomScale, 100.0f * RoomScale, EntityZ(r->obj) + 526.0f * RoomScale);
			r->Objects[4] = CreatePivot();
			PositionEntity(r->Objects[4], EntityX(r->obj) + 700.0f * RoomScale, 100.0f * RoomScale, EntityZ(r->obj) + 320.0f * RoomScale);

			r->Objects[5] = CreatePivot();
			PositionEntity(r->Objects[5], EntityX(r->obj) + 1472.0f * RoomScale, 100.0f * RoomScale, EntityZ(r->obj) + 912.0f * RoomScale);

			for (i = 0; i <= 5; i++) {
				EntityParent(r->Objects[i], r->obj);
			}

			r->RoomDoors[1] = CreateDoor(r->zone, EntityX(r->obj) + 288.0f * RoomScale, 0.0f, EntityZ(r->obj) + 384.0f * RoomScale, 90.0f, r, 0, 1);
			r->RoomDoors[1]->AutoClose = 0; // : r\RoomDoors[1]\locked = True
			r->RoomDoors[1]->dir = 1;
			r->RoomDoors[1]->open = 0;

			FreeEntity(r->RoomDoors[1]->buttons[0]);
			r->RoomDoors[1]->buttons[0] = 0;
			FreeEntity(r->RoomDoors[1]->buttons[1]);
			r->RoomDoors[1]->buttons[1] = 0;

			float tmp14 = Rnd(360.0f);
			de = CreateDecal(Rand(4, 5), EntityX(r->Objects[5], 1), 0.002f, EntityZ(r->Objects[5], 1), 90.0f, tmp14, 0.0f);
			de->Size = 1.2f;
			ScaleSprite(de->obj, de->Size, de->Size);

			for (xtemp = 0; xtemp <= 1; xtemp++) {
				for (ztemp = 0; ztemp <= 1; ztemp++) {
					float tmp15 = Rnd(-0.5f, 0.5f);
					float tmp16 = Rnd(-0.5f, 0.5f);
					float tmp17 = Rnd(360.0f);
					float tmp18 = Rnd(0.001f, 0.0018f);
					de = CreateDecal(Rand(4, 6), r->x + 700.0f * RoomScale + float(xtemp) * 700.0f * RoomScale + tmp15, tmp18, r->z + float(600 * ztemp) * RoomScale + tmp16, 90.0f, tmp17, 0.0f);
					de->Size = Rnd(0.5f, 0.8f);
					de->Alpha = Rnd(0.8f, 1.0f);
					ScaleSprite(de->obj, de->Size, de->Size);
				}
			}

			// AddLight(r, r\x-224.0*RoomScale, r\y+640.0*RoomScale, r\z+128.0*RoomScale,2,2,200,200,200)
			// AddLight(r, r\x-1056.0*RoomScale, r\y+608.0*RoomScale, r\z+416.0*RoomScale,2,2,200,200,200)

			r->RoomDoors[2] = CreateDoor(r->zone, r->x - 1008.0f * RoomScale, 0.0f, r->z - 688.0f * RoomScale, 90.0f, r, 1, 0, 0, "", 1);
			r->RoomDoors[2]->AutoClose = 0;
			r->RoomDoors[2]->open = 0;
			r->RoomDoors[2]->locked = 1;
			FreeEntity(r->RoomDoors[2]->buttons[0]);
			r->RoomDoors[2]->buttons[0] = 0;
			FreeEntity(r->RoomDoors[2]->buttons[1]);
			r->RoomDoors[2]->buttons[1] = 0;

			r->RoomDoors[3] = CreateDoor(r->zone, r->x - 2320.0f * RoomScale, 0.0f, r->z - 1248.0f * RoomScale, 90.0f, r, 1);
			r->RoomDoors[3]->AutoClose = 0;
			r->RoomDoors[3]->open = 1;
			r->RoomDoors[3]->locked = 1;

			r->RoomDoors[4] = CreateDoor(r->zone, r->x - 4352.0f * RoomScale, 0.0f, r->z - 1248.0f * RoomScale, 90.0f, r, 1);
			r->RoomDoors[4]->AutoClose = 0;
			r->RoomDoors[4]->open = 1;
			r->RoomDoors[4]->locked = 1;

			// the door in the office below the walkway
			r->RoomDoors[7] = CreateDoor(r->zone, r->x - 3712.0f * RoomScale, -385.0f * RoomScale, r->z - 128.0f * RoomScale, 0.0f, r, 1);
			r->RoomDoors[7]->AutoClose = 0;
			r->RoomDoors[7]->open = 1;

			d = CreateDoor(r->zone, r->x - 3712.0f * RoomScale, -385.0f * RoomScale, r->z - 2336.0f * RoomScale, 0.0f, r, 0);
			d->locked = 1;
			d->DisableWaypoint = 1;

			// the door from the concrete tunnel to the large hall
			d = CreateDoor(r->zone, r->x - 6864.0f * RoomScale, 0.0f, r->z - 1248.0f * RoomScale, 90.0f, r, 1);
			d->AutoClose = 0;
			d->locked = 1;

			// the locked door to the lower level of the hall
			d = CreateDoor(r->zone, r->x - 5856.0f * RoomScale, 0.0f, r->z - 1504.0f * RoomScale, 0.0f, r, 0);
			d->locked = 1;
			d->DisableWaypoint = 1;

			// the door to the staircase in the office room
			d = CreateDoor(r->zone, r->x - 2432.0f * RoomScale, 0.0f, r->z - 1000.0f * RoomScale, 0.0f, r, 0);
			PositionEntity(d->buttons[0], r->x - 2592.0f * RoomScale, EntityY(d->buttons[0], 1), r->z - 1016.0f * RoomScale, 1);
			PositionEntity(d->buttons[1], r->x - 2592.0f * RoomScale, EntityY(d->buttons[0], 1), r->z - 984.0f * RoomScale, 1);
			d->locked = 1;
			d->DisableWaypoint = 1;

			tex = LoadTexture_Strict("GFX\\map\\Door02.jpg");
			for (ztemp = 0; ztemp <= 1; ztemp++) {
				d = CreateDoor(r->zone, r->x - 5760.0f * RoomScale, 0.0f, r->z + float(320 + 896 * ztemp) * RoomScale, 0.0f, r, 0);
				d->locked = 1;
				d->DisableWaypoint = 1;

				d = CreateDoor(r->zone, r->x - 8288.0f * RoomScale, 0.0f, r->z + float(320 + 896 * ztemp) * RoomScale, 0.0f, r, 0);
				d->locked = 1;
				if (ztemp == 0) {
					d->open = 1;
				} else {
					d->DisableWaypoint = 1;
				}

				for (xtemp = 0; xtemp <= 2; xtemp++) {
					d = CreateDoor(r->zone, r->x - (7424.0f - 512.0f * float(xtemp)) * RoomScale, 0.0f, r->z + (1008.0f - 480.0f * float(ztemp)) * RoomScale, float(180 * int(!ztemp)), r, 0);
					EntityTexture(d->obj, tex);
					d->locked = 1;
					FreeEntity(d->obj2);
					d->obj2 = 0;
					FreeEntity(d->buttons[0]);
					d->buttons[0] = 0;
					FreeEntity(d->buttons[1]);
					d->buttons[1] = 0;
					d->DisableWaypoint = 1;
				}
				for (xtemp = 0; xtemp <= 4; xtemp++) {
					d = CreateDoor(r->zone, r->x - (5120.0f - 512.0f * float(xtemp)) * RoomScale, 0.0f, r->z + (1008.0f - 480.0f * float(ztemp)) * RoomScale, float(180 * int(!ztemp)), r, 0);
					EntityTexture(d->obj, tex);
					d->locked = 1;
					FreeEntity(d->obj2);
					d->obj2 = 0;
					FreeEntity(d->buttons[0]);
					d->buttons[0] = 0;
					FreeEntity(d->buttons[1]);
					d->buttons[1] = 0;
					d->DisableWaypoint = 1;

					if (xtemp == 2 && ztemp == 1) r->RoomDoors[6] = d;
				}
			}

			CreateItem("Class D Orientation Leaflet", "paper", r->x - 3938.0f * RoomScale, 170.0f * RoomScale, r->z + 40.0f * RoomScale);

			sc = CreateSecurityCam(r->x - 4048.0f * RoomScale, r->y - 32.0f * RoomScale, r->z - 1232.0f * RoomScale, r, 1);
			sc->angle = 270.0f;
			sc->turn = 45.0f;
			sc->room = r;
			TurnEntity(sc->CameraObj, 20.0f, 0.0f, 0.0f);
			EntityParent(sc->obj, r->obj);

			PositionEntity(sc->ScrObj, r->x - 2256.0f * RoomScale, 224.0f * RoomScale, r->z - 928.0f * RoomScale);
			TurnEntity(sc->ScrObj, 0.0f, 90.0f, 0.0f);
			EntityParent(sc->ScrObj, r->obj);

			r->Objects[9] = LoadMesh_Strict("GFX\\map\\173_2.b3d", r->obj);
			EntityType(r->Objects[9], HIT_MAP);
			EntityPickMode(r->Objects[9], 2);

			r->Objects[10] = LoadMesh_Strict("GFX\\map\\intro_labels.b3d", r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2ccont") {
			// [Block]
			d = CreateDoor(r->zone, r->x + 64.0f * RoomScale, 0.0f, r->z + 368.0f * RoomScale, 180.0f, r, 0, 0, 2);
			d->AutoClose = 0;
			d->open = 0;

			it = CreateItem("Note from Daniel", "paper", r->x - 400.0f * RoomScale, 1040.0f * RoomScale, r->z + 115.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			for (n = 0; n <= 2; n++) {
				r->Objects[n * 2] = CopyEntity(LeverBaseOBJ);
				r->Objects[n * 2 + 1] = CopyEntity(LeverOBJ);

				r->Levers[n] = r->Objects[n * 2 + 1];

				for (i = 0; i <= 1; i++) {
					ScaleEntity(r->Objects[n * 2 + i], 0.04f, 0.04f, 0.04f);
					PositionEntity(r->Objects[n * 2 + i], r->x - 240.0f * RoomScale, r->y + 1104.0f * RoomScale, r->z + (632.0f - 64.0f * float(n)) * RoomScale, 1);

					EntityParent(r->Objects[n * 2 + i], r->obj);
				}
				RotateEntity(r->Objects[n * 2], 0.0f, -90.0f, 0.0f);
				RotateEntity(r->Objects[n * 2 + 1], 10.0f, -270.0f, 0.0f);

				EntityPickMode(r->Objects[n * 2 + 1], 1, 0);
				EntityRadius(r->Objects[n * 2 + 1], 0.1f);
			}

			sc = CreateSecurityCam(r->x - 265.0f * RoomScale, r->y + 1280.0f * RoomScale, r->z + 105.0f * RoomScale, r);
			sc->angle = 45.0f;
			sc->turn = 45.0f;
			TurnEntity(sc->CameraObj, 20.0f, 0.0f, 0.0f);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room106") {
			// [Block]
			it = CreateItem("Level 5 Key Card", "key5", r->x - 752.0f * RoomScale, r->y - 592.0f * RoomScale, r->z + 3026.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Dr. Allok's Note", "paper", r->x - 416.0f * RoomScale, r->y - 576.0f * RoomScale, r->z + 2492.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Recall Protocol RP-106-N", "paper", r->x + 268.0f * RoomScale, r->y - 576.0f * RoomScale, r->z + 2593.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			d = CreateDoor(r->zone, r->x - 968.0f * RoomScale, -764.0f * RoomScale, r->z + 1392.0f * RoomScale, 0.0f, r, 0, 0, 4);
			d->AutoClose = 0;
			d->open = 0;

			d = CreateDoor(r->zone, r->x, 0.0f, r->z - 464.0f * RoomScale, 0.0f, r, 0, 0, 4);
			d->AutoClose = 0;
			d->open = 0;

			d = CreateDoor(r->zone, r->x - 624.0f * RoomScale, -1280.0f * RoomScale, r->z, 90.0f, r, 0, 0, 4);
			d->AutoClose = 0;
			d->open = 0;

			r->Objects[6] = LoadMesh_Strict("GFX\\map\\room1062.b3d");

			ScaleEntity(r->Objects[6], RoomScale, RoomScale, RoomScale);
			EntityType(r->Objects[6], HIT_MAP);
			EntityPickMode(r->Objects[6], 3);
			PositionEntity(r->Objects[6], r->x + 784.0f * RoomScale, -980.0f * RoomScale, r->z + 720.0f * RoomScale, 1);

			// If BumpEnabled Then
			//
			//	For i = 1 To CountSurfaces(r\Objects[6])
			//		sf = GetSurface(r\Objects[6],i)
			//		b = GetSurfaceBrush( sf )
			//		t = GetBrushTexture(b,1)
			//		texname$ =  StripPath(TextureName(t))
			//
			//		mat.Materials=GetCache(texname)
			//		If mat<>Null Then
			//			If mat\Bump<>0 Then
			//				t1 = GetBrushTexture(b,0)
			//
			//				BrushTexture b, t1, 0, 0
			//				BrushTexture b, mat\Bump, 0, 1
			//				BrushTexture b, t, 0, 2
			//
			//				PaintSurface sf,b
			//
			//				If t1<>0 Then FreeTexture t1 : t1=0
			//			EndIf
			//		EndIf
			//
			//		If t<>0 Then FreeTexture t : t=0
			//		If b<>0 Then FreeBrush b : b=0
			//	Next
			//
			// EndIf

			EntityParent(r->Objects[6], r->obj);

			for (n = 0; n <= 2; n += 2) {
				r->Objects[n] = CopyEntity(LeverBaseOBJ);
				r->Objects[n + 1] = CopyEntity(LeverOBJ);

				r->Levers[n >> 1] = r->Objects[n + 1];

				for (i = 0; i <= 1; i++) {
					ScaleEntity(r->Objects[n + i], 0.04f, 0.04f, 0.04f);
					PositionEntity(r->Objects[n + i], r->x - (555.0f - 81.0f * float(n >> 1)) * RoomScale, r->y - 576.0f * RoomScale, r->z + 3040.0f * RoomScale, 1);

					EntityParent(r->Objects[n + i], r->obj);
				}
				RotateEntity(r->Objects[n], 0.0f, 0.0f, 0.0f);
				RotateEntity(r->Objects[n + 1], 10.0f, -180.0f, 0.0f);

				// EntityPickMode(r\Objects[n * 2 + 1], 2)
				EntityPickMode(r->Objects[n + 1], 1, 0);
				EntityRadius(r->Objects[n + 1], 0.1f);
				// makecollbox(r\Objects[n * 2 + 1])
			}

			RotateEntity(r->Objects[1], 81.0f, -180.0f, 0.0f);
			RotateEntity(r->Objects[3], -81.0f, -180.0f, 0.0f);

			r->Objects[4] = CreateButton(r->x - 146.0f * RoomScale, r->y - 576.0f * RoomScale, r->z + 3045.0f * RoomScale, 0.0f, 0.0f, 0.0f);
			EntityParent(r->Objects[4], r->obj);

			sc = CreateSecurityCam(r->x + 768.0f * RoomScale, r->y + 1392.0f * RoomScale, r->z + 1696.0f * RoomScale, r, 1);
			sc->angle = 315.0f;
			sc->turn = 20.0f;
			TurnEntity(sc->CameraObj, 45.0f, 0.0f, 0.0f);
			EntityParent(sc->obj, r->obj);

			r->Objects[7] = sc->CameraObj;
			r->Objects[8] = sc->obj;

			PositionEntity(sc->ScrObj, r->x - 272.0f * RoomScale, -544.0f * RoomScale, r->z + 3020.0f * RoomScale);
			TurnEntity(sc->ScrObj, 0.0f, -10.0f, 0.0f);
			EntityParent(sc->ScrObj, r->obj);
			sc->CoffinEffect = 0;

			// r\NPC[0] = CreateNPC(NPCtypeD, r\x + 1088.0 * RoomScale, 1096.0 * RoomScale, r\z + 1728.0 * RoomScale)
			r->Objects[5] = CreatePivot();
			TurnEntity(r->Objects[5], 0.0f, 180.0f, 0.0f);
			PositionEntity(r->Objects[5], r->x + 1088.0f * RoomScale, 1104.0f * RoomScale, r->z + 1888.0f * RoomScale);
			EntityParent(r->Objects[5], r->obj);
			// HideEntity r\NPC[0]\obj

			r->Objects[9] = CreatePivot(r->obj);
			PositionEntity(r->Objects[9], r->x - 272.0f * RoomScale, r->y - 672.0f * RoomScale, r->z + 2736.0f * RoomScale, 1);

			r->Objects[10] = CreatePivot(r->obj);
			PositionEntity(r->Objects[10], r->x, r->y, r->z - 720.0f * RoomScale, 1);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room1archive") {
			// [Block]
			for (xtemp = 0; xtemp <= 1; xtemp++) {
				for (ytemp = 0; ytemp <= 2; ytemp++) {
					for (ztemp = 0; ztemp <= 2; ztemp++) {
						tempstr = "9V Battery";
						tempstr2 = "bat";
						chance_ = Rand(-10, 100);
						if (int sel = 1; sel == int(chance_ < 0)) {
							break;
						} else if (sel == int(chance_ < 40)) { // 40% chance for a document
							tempstr = "Document SCP-";
							if (int sel2 = Rand(1, 7); sel2 == 1) {
								tempstr += "1123";
							} else if (sel2 == 2) {
								tempstr += "1048";
							} else if (sel2 == 3) {
								tempstr += "939";
							} else if (sel2 == 4) {
								tempstr += "682";
							} else if (sel2 == 5) {
								tempstr += "079";
							} else if (sel2 == 6) {
								tempstr += "096";
							} else if (sel2 == 7) {
								tempstr += "966";
							}
							tempstr2 = "paper";
						} else if (sel == int(chance_ >= 40 && chance_ < 45)) { // 5% chance for a key card
							temp3 = Rand(1, 2);
							tempstr = "Level " + bbStr(temp3) + " Key Card";
							tempstr2 = "key" + bbStr(temp3);
						} else if (sel == int(chance_ >= 45 && chance_ < 50)) { // 5% chance for a medkit
							tempstr = "First Aid Kit";
							tempstr2 = "firstaid";
						} else if (sel == int(chance_ >= 50 && chance_ < 60)) { // 10% chance for a battery
							tempstr = "9V Battery";
							tempstr2 = "bat";
						} else if (sel == int(chance_ >= 60 && chance_ < 70)) { // 10% chance for an SNAV
							tempstr = "S-NAV 300 Navigator";
							tempstr2 = "nav";
						} else if (sel == int(chance_ >= 70 && chance_ < 85)) { // 15% chance for a radio
							tempstr = "Radio Transceiver";
							tempstr2 = "radio";
						} else if (sel == int(chance_ >= 85 && chance_ < 95)) { // 10% chance for a clipboard
							tempstr = "Clipboard";
							tempstr2 = "clipboard";
						} else if (sel == int(chance_ >= 95 && chance_ <= 100)) { // 5% chance for misc
							temp3 = Rand(1, 3);
							switch (temp3) {
								case 1: { // playing card
									tempstr = "Playing Card";
									break;
								}
								case 2: { // Mastercard
									tempstr = "Mastercard";
									break;
								}
								case 3: { // origami
									tempstr = "Origami";
									break;
								}
							}
							tempstr2 = "misc";
						}

						x = (-672.0f + 864.0f * float(xtemp)) * RoomScale;
						y = (96.0f + 96.0f * float(ytemp)) * RoomScale;
						z = (480.0f - 352.0f * float(ztemp) + Rnd(-96.0f, 96.0f)) * RoomScale;

						it = CreateItem(tempstr, tempstr2, r->x + x, y, r->z + z);
						EntityParent(it->collider, r->obj);
					}
				}
			}

			r->RoomDoors[0] = CreateDoor(r->zone, r->x, r->y, r->z - 528.0f * RoomScale, 0.0f, r, 0, 0, 6);

			sc = CreateSecurityCam(r->x - 256.0f * RoomScale, r->y + 384.0f * RoomScale, r->z + 640.0f * RoomScale, r);
			sc->angle = 180.0f;
			sc->turn = 45.0f;
			TurnEntity(sc->CameraObj, 20.0f, 0.0f, 0.0f);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2test1074") {
			// [Block]
			r->RoomDoors[0] = CreateDoor(r->zone, r->x, r->y, r->z, 0.0f, r, 0, 0, 0, "");
			r->RoomDoors[0]->locked = 1;
			r->RoomDoors[1] = CreateDoor(r->zone, r->x + 336.0f * RoomScale, r->y, r->z + 671.0f * RoomScale, 90.0f, r, 1, 0, 3);
			r->RoomDoors[1]->AutoClose = 0;
			r->RoomDoors[2] = CreateDoor(r->zone, r->x + 336.0f * RoomScale, r->y, r->z - 800.0f * RoomScale, 90.0f, r, 1, 0, 3);
			r->RoomDoors[2]->AutoClose = 0;
			r->RoomDoors[3] = CreateDoor(r->zone, r->x + 672.0f * RoomScale, r->y, r->z, 0.0f, r, 0, 0);

			r->Textures[0] = LoadTexture("GFX\\map\\1074tex0.jpg"); // blank texture (ripped from official article), seen when you put on 714
			r->Textures[1] = LoadTexture("GFX\\map\\1074tex1.jpg"); // texture depicting subject D-9341 (the player)
			TextureBlend(r->Textures[0], 5); // texture
			TextureBlend(r->Textures[1], 5); // blends

			it = CreateItem("Document SCP-1074", "paper", r->x + 300.0f * RoomScale, r->y + 20.0f * RoomScale, r->z + 671.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			r->Objects[0] = CreatePivot(); // painting pivot: the player will be attracted when it sees this.
			PositionEntity(r->Objects[0], r->x + 835.0f * RoomScale, r->y + 165.0f * RoomScale, r->z + 540.0f * RoomScale, 1);
			EntityParent(r->Objects[0], r->obj);
			r->Objects[1] = CreatePivot(); // floor pivot: the player will walk to this point when it sees the painting pivot.
			PositionEntity(r->Objects[1], r->x + 835.0f * RoomScale, r->y + 10.0f * RoomScale, r->z + 300.0f * RoomScale, 1);
			EntityParent(r->Objects[1], r->obj);
			// Local sf,b,t,msh
			msh = GetChild(r->obj, 2); // the second child is the rendered mesh
			r->NonFreeAble[0] = GetSurface(msh, 1); // a failsafe if the correct surface isn't found
			for (tempint = 1; tempint <= CountSurfaces(msh); tempint++) {
				sf = GetSurface(msh, tempint);
				b = GetSurfaceBrush(sf);
				t = GetBrushTexture(b, 1);
				texname = StripPath(TextureName(t));
				DebugLog("texname: " + texname);
				if (Lower(texname) == "1074tex1.jpg") {
					r->NonFreeAble[0] = sf; // the surface holding 1074's texture
					FreeTexture(t);
					FreeBrush(b);
					break;
				}
				if (texname != "") FreeTexture(t);
				FreeBrush(b);
			}
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room1123") {
			// [Block]
			it = CreateItem("Document SCP-1123", "paper", r->x + 511.0f * RoomScale, r->y + 125.0f * RoomScale, r->z - 936.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("SCP-1123", "1123", r->x + 832.0f * RoomScale, r->y + 166.0f * RoomScale, r->z + 784.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Leaflet", "paper", r->x - 816.0f * RoomScale, r->y + 704.0f * RoomScale, r->z + 888.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Gas Mask", "gasmask", r->x + 457.0f * RoomScale, r->y + 150.0f * RoomScale, r->z + 960.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			d = CreateDoor(r->zone, r->x + 832.0f * RoomScale, 0.0f, r->z + 367.0f * RoomScale, 0.0f, r, 0, 0, 3);
			PositionEntity(d->buttons[0], r->x + 956.0f * RoomScale, EntityY(d->buttons[0], 1), r->z + 352.0f * RoomScale, 1);
			PositionEntity(d->buttons[1], r->x + 713.0f * RoomScale, EntityY(d->buttons[1], 1), r->z + 384.0f * RoomScale, 1);
			FreeEntity(d->obj2);
			d->obj2 = 0;
			d = CreateDoor(r->zone, r->x + 280.0f * RoomScale, 0.0f, r->z - 607.0f * RoomScale, 90.0f, r, 0, 0);
			PositionEntity(d->buttons[0], EntityX(d->buttons[0], 1), EntityY(d->buttons[0], 1), EntityZ(d->buttons[0], 1), 1);
			PositionEntity(d->buttons[1], EntityX(d->buttons[1], 1), EntityY(d->buttons[1], 1), EntityZ(d->buttons[1], 1), 1);

			d = CreateDoor(r->zone, r->x + 280.0f * RoomScale, 512.0f * RoomScale, r->z - 607.0f * RoomScale, 90.0f, r, 0, 0);
			PositionEntity(d->buttons[0], EntityX(d->buttons[0], 1), EntityY(d->buttons[0], 1), EntityZ(d->buttons[0], 1), 1);
			FreeEntity(d->buttons[1]);
			d->buttons[1] = 0;
			r->RoomDoors[0] = d;
			// PositionEntity(d\buttons[1], EntityX(d\buttons[1],True), EntityY(d\buttons[1],True), EntityZ(d\buttons[1],True), True)

			r->Objects[3] = CreatePivot(r->obj);
			PositionEntity(r->Objects[3], r->x + 832.0f * RoomScale, r->y + 166.0f * RoomScale, r->z + 784.0f * RoomScale, 1);
			r->Objects[4] = CreatePivot(r->obj);
			PositionEntity(r->Objects[4], r->x - 648.0f * RoomScale, r->y + 592.0f * RoomScale, r->z + 692.0f * RoomScale, 1);
			r->Objects[5] = CreatePivot(r->obj);
			PositionEntity(r->Objects[5], r->x + 828.0f * RoomScale, r->y + 592.0f * RoomScale, r->z + 592.0f * RoomScale, 1);

			r->Objects[6] = CreatePivot(r->obj);
			PositionEntity(r->Objects[6], r->x - 76.0f * RoomScale, r->y + 620.0f * RoomScale, r->z + 744.0f * RoomScale, 1);
			r->Objects[7] = CreatePivot(r->obj);
			PositionEntity(r->Objects[7], r->x - 640.0f * RoomScale, r->y + 620.0f * RoomScale, r->z - 864.0f * RoomScale, 1);

			r->Objects[8] = LoadMesh_Strict("GFX\\map\\forest\\door_frame.b3d");
			PositionEntity(r->Objects[8], r->x - 272.0f * RoomScale, 512.0f * RoomScale, r->z + 288.0f * RoomScale, 1);
			RotateEntity(r->Objects[8], 0.0f, 90.0f, 0.0f, 1);
			ScaleEntity(r->Objects[8], 45.0f * RoomScale, 45.0f * RoomScale, 80.0f * RoomScale, 1);
			EntityParent(r->Objects[8], r->obj);

			r->Objects[9] = LoadMesh_Strict("GFX\\map\\forest\\door.b3d");
			PositionEntity(r->Objects[9], r->x - 272.0f * RoomScale, 512.0f * RoomScale, r->z + (288.0f - 70.0f) * RoomScale, 1);
			RotateEntity(r->Objects[9], 0.0f, 10.0f, 0.0f, 1);
			EntityType(r->Objects[9], HIT_MAP);
			ScaleEntity(r->Objects[9], 46.0f * RoomScale, 45.0f * RoomScale, 46.0f * RoomScale, 1);
			EntityParent(r->Objects[9], r->obj);

			r->Objects[10] = CopyEntity(r->Objects[8]);
			PositionEntity(r->Objects[10], r->x - 272.0f * RoomScale, 512.0f * RoomScale, r->z + 736.0f * RoomScale, 1);
			RotateEntity(r->Objects[10], 0.0f, 90.0f, 0.0f, 1);
			ScaleEntity(r->Objects[10], 45.0f * RoomScale, 45.0f * RoomScale, 80.0f * RoomScale, 1);
			EntityParent(r->Objects[10], r->obj);

			r->Objects[11] = CopyEntity(r->Objects[9]);
			PositionEntity(r->Objects[11], r->x - 272.0f * RoomScale, 512.0f * RoomScale, r->z + (736.0f - 70.0f) * RoomScale, 1);
			RotateEntity(r->Objects[11], 0.0f, 90.0f, 0.0f, 1);
			EntityType(r->Objects[11], HIT_MAP);
			ScaleEntity(r->Objects[11], 46.0f * RoomScale, 45.0f * RoomScale, 46.0f * RoomScale, 1);
			EntityParent(r->Objects[11], r->obj);

			r->Objects[12] = CopyEntity(r->Objects[8]);
			PositionEntity(r->Objects[12], r->x - 592.0f * RoomScale, 512.0f * RoomScale, r->z - 704.0f * RoomScale, 1);
			RotateEntity(r->Objects[12], 0.0f, 0.0f, 0.0f, 1);
			ScaleEntity(r->Objects[12], 45.0f * RoomScale, 45.0f * RoomScale, 80.0f * RoomScale, 1);
			EntityParent(r->Objects[12], r->obj);

			r->Objects[13] = CopyEntity(r->Objects[9]);
			PositionEntity(r->Objects[13], r->x - (592.0f + 70.0f) * RoomScale, 512.0f * RoomScale, r->z - 704.0f * RoomScale, 1);
			RotateEntity(r->Objects[13], 0.0f, 0.0f, 0.0f, 1);
			EntityType(r->Objects[13], HIT_MAP);
			ScaleEntity(r->Objects[13], 46.0f * RoomScale, 45.0f * RoomScale, 46.0f * RoomScale, 1);
			EntityParent(r->Objects[13], r->obj);

			r->Objects[14] = LoadMesh_Strict("GFX\\map\\1123_hb.b3d", r->obj);
			EntityPickMode(r->Objects[14], 2);
			EntityType(r->Objects[14], HIT_MAP);
			EntityAlpha(r->Objects[14], 0.0f);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "pocketdimension") {
			// [Block]
			int hallway = LoadMesh_Strict("GFX\\map\\pocketdimension2.b3d"); // the tunnels in the first room
			r->Objects[8] = LoadMesh_Strict("GFX\\map\\pocketdimension3.b3d"); // the room with the throne, moving pillars etc
			r->Objects[9] = LoadMesh_Strict("GFX\\map\\pocketdimension4.b3d"); // the flying pillar
			r->Objects[10] = CopyEntity(r->Objects[9]);

			r->Objects[11] = LoadMesh_Strict("GFX\\map\\pocketdimension5.b3d"); // the pillar room

			terrain = LoadMesh_Strict("GFX\\map\\pocketdimensionterrain.b3d");
			ScaleEntity(terrain, RoomScale, RoomScale, RoomScale, 1);
			// RotateEntity terrain,0,e\room\angle,0,True
			PositionEntity(terrain, 0.0f, 2944.0f, 0.0f, 1);

			CreateItem("Burnt Note", "paper", EntityX(r->obj), 0.5f, EntityZ(r->obj) + 3.5f);

			for (n = 0; n <= -1; n++) { // 4

				switch (n) {
					case 0: {
						entity = hallway;
						break;
					}
					case 1: {
						entity = r->Objects[8];
						break;
					}
					case 2: {
						entity = r->Objects[9];
						break;
					}
					case 3: {
						entity = r->Objects[10];
						break;
					}
					case 4: {
						entity = r->Objects[11];
						break;
					}
				}

				// If BumpEnabled Then
				//
				//	For i = 1 To CountSurfaces(entity)
				//		sf = GetSurface(entity,i)
				//		b = GetSurfaceBrush( sf )
				//		t = GetBrushTexture(b,1)
				//		texname$ =  StripPath(TextureName(t))
				//		mat.Materials=GetCache(texname)
				//		If mat<>Null Then
				//			If mat\Bump<>0 Then
				//				t1 = GetBrushTexture(b,0)
				//
				//				BrushTexture b, t1, 0, 0
				//				BrushTexture b, mat\Bump, 0, 1
				//				BrushTexture b, t, 0, 2
				//
				//				PaintSurface sf,b
				//
				//				If t1<>0 Then FreeTexture t1 : t1=0
				//			EndIf
				//		EndIf
				//
				//		If t<>0 Then FreeTexture t : t=0
				//		If b<>0 Then FreeBrush b : b=0
				//	Next
				//
				// EndIf

			}

			for (i = 8; i <= 11; i++) {
				ScaleEntity(r->Objects[i], RoomScale, RoomScale, RoomScale);
				EntityType(r->Objects[i], HIT_MAP);
				// EntityPickMode r\Objects[i], 3
				EntityPickMode(r->Objects[i], 2);
				PositionEntity(r->Objects[i], r->x, r->y, r->z + 32.0f, 1);
			}

			ScaleEntity(terrain, RoomScale, RoomScale, RoomScale);
			EntityType(terrain, HIT_MAP);
			EntityPickMode(terrain, 3);
			PositionEntity(terrain, r->x, r->y + 2944.0f * RoomScale, r->z + 32.0f, 1);

			r->RoomDoors[0] = CreateDoor(0, r->x, 2048.0f * RoomScale, r->z + 32.0f - 1024.0f * RoomScale, 0.0f, r, 0);
			r->RoomDoors[1] = CreateDoor(0, r->x, 2048.0f * RoomScale, r->z + 32.0f + 1024.0f * RoomScale, 180.0f, r, 0);

			de = CreateDecal(18, r->x - 1536.0f * RoomScale, 0.02f, r->z + 608.0f * RoomScale + 32.0f, 90.0f, 0.0f, 0.0f);
			EntityParent(de->obj, r->obj);
			de->Size = Rnd(0.8f, 0.8f);
			de->blendmode = 2;
			de->fx = 1 + 8;
			ScaleSprite(de->obj, de->Size, de->Size);
			EntityFX(de->obj, 1 + 8);
			EntityBlend(de->obj, 2);

			ScaleEntity(r->Objects[10], RoomScale * 1.5f, RoomScale * 2.0f, RoomScale * 1.5f, 1);
			PositionEntity(r->Objects[11], r->x, r->y, r->z + 64.0f, 1);

			for (i = 1; i <= 8; i++) {
				r->Objects[i - 1] = CopyEntity(hallway); // CopyMesh
				ScaleEntity(r->Objects[i - 1], RoomScale, RoomScale, RoomScale);
				angle = float(i - 1) * (360.0f / 8.0f);

				EntityType(r->Objects[i - 1], HIT_MAP);
				// EntityPickMode r\Objects[i-1], 3
				EntityPickMode(r->Objects[i - 1], 2);

				RotateEntity(r->Objects[i - 1], 0.0f, angle - 90.0f, 0.0f);
				PositionEntity(r->Objects[i - 1], r->x + Cos(angle) * (512.0f * RoomScale), 0.0f, r->z + Sin(angle) * (512.0f * RoomScale));
				EntityParent(r->Objects[i - 1], r->obj);

				if (i < 6) {
					de = CreateDecal(i + 7, r->x + Cos(angle) * (512.0f * RoomScale) * 3.0f, 0.02f, r->z + Sin(angle) * (512.0f * RoomScale) * 3.0f, 90.0f, angle - 90.0f, 0.0f);
					de->Size = Rnd(0.5f, 0.5f);
					de->blendmode = 2;
					de->fx = 1 + 8;
					ScaleSprite(de->obj, de->Size, de->Size);
					EntityFX(de->obj, 1 + 8);
					EntityBlend(de->obj, 2);
				}
			}

			for (i = 12; i <= 16; i++) {
				r->Objects[i] = CreatePivot(r->Objects[11]);
				switch (i) {
					case 12: {
						PositionEntity(r->Objects[i], r->x, r->y + 200.0f * RoomScale, r->z + 64.0f, 1);
						break;
					}
					case 13: {
						PositionEntity(r->Objects[i], r->x + 390.0f * RoomScale, r->y + 200.0f * RoomScale, r->z + 64.0f + 272.0f * RoomScale, 1);
						break;
					}
					case 14: {
						PositionEntity(r->Objects[i], r->x + 838.0f * RoomScale, r->y + 200.0f * RoomScale, r->z + 64.0f - 551.0f * RoomScale, 1);
						break;
					}
					case 15: {
						PositionEntity(r->Objects[i], r->x - 139.0f * RoomScale, r->y + 200.0f * RoomScale, r->z + 64.0f + 1201.0f * RoomScale, 1);
						break;
					}
					case 16: {
						PositionEntity(r->Objects[i], r->x - 1238.0f * RoomScale, r->y - 1664.0f * RoomScale, r->z + 64.0f + 381.0f * RoomScale, 1);
						break;
					}
				}

			}

			int OldManEyes = LoadTexture_Strict("GFX\\npcs\\oldmaneyes.jpg");
			r->Objects[17] = CreateSprite();
			ScaleSprite(r->Objects[17], 0.03f, 0.03f);
			EntityTexture(r->Objects[17], OldManEyes);
			EntityBlend(r->Objects[17], 3);
			EntityFX(r->Objects[17], 1 + 8);
			SpriteViewMode(r->Objects[17], 2);

			r->Objects[18] = LoadTexture_Strict("GFX\\npcs\\pdplane.png", 1 + 2);
			r->Objects[19] = LoadTexture_Strict("GFX\\npcs\\pdplaneeye.png", 1 + 2);

			r->Objects[20] = CreateSprite();
			ScaleSprite(r->Objects[20], 8.0f, 8.0f);
			EntityTexture(r->Objects[20], r->Objects[18]);
			EntityOrder(r->Objects[20], 100);
			EntityBlend(r->Objects[20], 2);
			EntityFX(r->Objects[20], 1 + 8);
			SpriteViewMode(r->Objects[20], 2);

			FreeTexture(t);
			FreeEntity(hallway);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room3z3") {
			// [Block]
			sc = CreateSecurityCam(r->x - 320.0f * RoomScale, r->y + 384.0f * RoomScale, r->z + 512.25f * RoomScale, r);
			sc->angle = 225.0f;
			sc->turn = 45.0f;
			TurnEntity(sc->CameraObj, 20.0f, 0.0f, 0.0f);
			// sc\FollowPlayer = True
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2_3" || r->RoomTemplate->Name == "room3_3") {
			// [Block]
			w = CreateWaypoint(r->x, r->y + 66.0f * RoomScale, r->z, nullptr, r);
			// [End Block]
			// New rooms (in SCP:CB 1.3) - ENDSHN
			break;
		}
		if (r->RoomTemplate->Name == "room1lifts") {
			// [Block]
			r->Objects[0] = CreateButton(r->x + 96.0f * RoomScale, r->y + 160.0f * RoomScale, r->z + 64.0f * RoomScale, 0.0f, 0.0f, 0.0f);
			EntityParent(r->Objects[0], r->obj);
			r->Objects[1] = CreateButton(r->x - 96.0f * RoomScale, r->y + 160.0f * RoomScale, r->z + 64.0f * RoomScale, 0.0f, 0.0f, 0.0f);
			EntityParent(r->Objects[1], r->obj);

			sc = CreateSecurityCam(r->x + 384.0f * RoomScale, r->y + 384.0f * RoomScale, r->z - 960.0f * RoomScale, r, 1);
			sc->angle = 45.0f;
			sc->turn = 45.0f;
			sc->room = r;
			TurnEntity(sc->CameraObj, 20.0f, 0.0f, 0.0f);
			EntityParent(sc->obj, r->obj);

			w = CreateWaypoint(r->x, r->y + 66.0f * RoomScale, r->z, nullptr, r);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2servers2") {
			// [Block]
			d = CreateDoor(r->zone, r->x + 264.0f * RoomScale, 0.0f, r->z + 672.0f * RoomScale, 270.0f, r, 0, 0, 3);
			PositionEntity(d->buttons[0], r->x + 224.0f * RoomScale, EntityY(d->buttons[0], 1), r->z + 510.0f * RoomScale, 1);
			PositionEntity(d->buttons[1], r->x + 304.0f * RoomScale, EntityY(d->buttons[1], 1), r->z + 840.0f * RoomScale, 1);
			TurnEntity(d->buttons[1], 0.0f, 0.0f, 0.0f, 1);
			d = CreateDoor(r->zone, r->x - 512.0f * RoomScale, -768.0f * RoomScale, r->z - 336.0f * RoomScale, 0.0f, r, 0, 0, 3);
			d = CreateDoor(r->zone, r->x - 509.0f * RoomScale, -768.0f * RoomScale, r->z - 1037.0f * RoomScale, 0.0f, r, 0, 0, 3);
			d->locked = 1;
			d->DisableWaypoint = 1;
			it = CreateItem("Night Vision Goggles", "nvgoggles", r->x + 56.0154f * RoomScale, r->y - 648.0f * RoomScale, r->z + 749.638f * RoomScale);
			it->state = 200.0f;
			RotateEntity(it->collider, 0.0f, float(r->angle + Rand(245)), 0.0f);
			EntityParent(it->collider, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2gw" || r->RoomTemplate->Name == "room2gw_b") {
			// [Block]
			if (r->RoomTemplate->Name == "room2gw_b") {
				r->Objects[2] = CreatePivot(r->obj);
				PositionEntity(r->Objects[2], r->x - 156.825f * RoomScale, -37.3458f * RoomScale, r->z + 121.364f * RoomScale, 1);

				de = CreateDecal(3, r->x - 156.825f * RoomScale, -37.3458f * RoomScale, r->z + 121.364f * RoomScale, 90.0f, Rnd(360.0f), 0.0f);
				de->Size = 0.5f;
				ScaleSprite(de->obj, de->Size, de->Size);
				EntityParent(de->obj, r->obj);

				// 260 300 -350
				// WIP
				r->Objects[0] = CreatePivot();
				PositionEntity(r->Objects[0], r->x + 280.0f * RoomScale, r->y + 345.0f * RoomScale, r->z - 340.0f * RoomScale, 1);
				EntityParent(r->Objects[0], r->obj);
			}

			r->RoomDoors[0] = CreateDoor(r->zone, r->x + 336.0f * RoomScale, 0.0f, r->z - 382.0f * RoomScale, 0.0f, r, 0, 0);
			PositionEntity(r->RoomDoors[0]->buttons[0], r->x + 580.822f * RoomScale, EntityY(r->RoomDoors[0]->buttons[0], 1), r->z - 606.679f * RoomScale, 1);
			PositionEntity(r->RoomDoors[0]->buttons[1], r->x + 580.822f * RoomScale, EntityY(r->RoomDoors[0]->buttons[1], 1), r->z - 606.679f * RoomScale, 1);
			r->RoomDoors[0]->dir = 0;
			r->RoomDoors[0]->AutoClose = 0;
			r->RoomDoors[0]->open = 1;
			r->RoomDoors[0]->locked = 1;
			r->RoomDoors[0]->MTFClose = 0;

			r->RoomDoors[1] = CreateDoor(r->zone, r->x + 336.0f * RoomScale, 0.0f, r->z + 462.0f * RoomScale, 180.0f, r, 0, 0);
			PositionEntity(r->RoomDoors[1]->buttons[0], r->x + 580.822f * RoomScale, EntityY(r->RoomDoors[1]->buttons[0], 1), r->z - 606.679f * RoomScale, 1);
			PositionEntity(r->RoomDoors[1]->buttons[1], r->x + 580.822f * RoomScale, EntityY(r->RoomDoors[1]->buttons[1], 1), r->z - 606.679f * RoomScale, 1);
			r->RoomDoors[1]->dir = 0;
			r->RoomDoors[1]->AutoClose = 0;
			r->RoomDoors[1]->open = 1;
			r->RoomDoors[1]->locked = 1;
			r->RoomDoors[1]->MTFClose = 0;

			for (r2 = bbFirst<Rooms>(); r2 != nullptr; r2 = bbAfter(r2)) {
				if (r2 != r) {
					if (r2->RoomTemplate->Name == "room2gw" || r2->RoomTemplate->Name == "room2gw_b") {
						r->Objects[3] = CopyEntity(r2->Objects[3], r->obj); // don't load the mesh again
						break;
					}
				}
			}
			if (r->Objects[3] == 0) r->Objects[3] = LoadMesh_Strict("GFX\\map\\room2gw_pipes.b3d", r->obj);
			EntityPickMode(r->Objects[3], 2);

			if (r->RoomTemplate->Name == "room2gw") {
				r->Objects[0] = CreatePivot();
				// PositionEntity r\Objects[0],r\x-48.0*RoomScale,128.0*RoomScale,r\z+320.0*RoomScale
				PositionEntity(r->Objects[0], r->x + 344.0f * RoomScale, 128.0f * RoomScale, r->z);
				EntityParent(r->Objects[0], r->obj);

				int bd_temp = 0;
				if (room2gw_brokendoor) {
					if (bbEq(room2gw_x, r->x)) {
						if (bbEq(room2gw_z, r->z)) {
							bd_temp = 1;
						}
					}
				}

				if ((room2gw_brokendoor == 0) & (Rand(1, 2) == 1) || bd_temp) {
					r->Objects[1] = CopyEntity(DoorOBJ);
					ScaleEntity(r->Objects[1], 204.0f * RoomScale / MeshWidth(r->Objects[1]), 312.0f * RoomScale / MeshHeight(r->Objects[1]), 16.0f * RoomScale / MeshDepth(r->Objects[1]));
					EntityType(r->Objects[1], HIT_MAP);
					PositionEntity(r->Objects[1], r->x + 336.0f * RoomScale, 0.0f, r->z + 462.0f * RoomScale);
					RotateEntity(r->Objects[1], 0.0f, 360.0f, 0.0f);
					EntityParent(r->Objects[1], r->obj);
					MoveEntity(r->Objects[1], 120.0f, 0.0f, 5.0f);
					room2gw_brokendoor = 1;
					room2gw_x = r->x;
					room2gw_z = r->z;
					FreeEntity(r->RoomDoors[1]->obj2);
					r->RoomDoors[1]->obj2 = 0;
				}
			}
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room3gw") {
			// [Block]
			d = CreateDoor(r->zone, r->x - 728.0f * RoomScale, 0.0f, r->z - 458.0f * RoomScale, 0.0f, r, 0, 0, 3);
			d->AutoClose = 0;
			d->open = 0;
			d->locked = 0;

			d = CreateDoor(r->zone, r->x - 223.0f * RoomScale, 0.0f, r->z - 736.0f * RoomScale, -90.0f, r, 0, 0, 3);
			d->AutoClose = 0;
			d->open = 0;
			d->locked = 0;

			r->RoomDoors[0] = CreateDoor(r->zone, r->x - 459.0f * RoomScale, 0.0f, r->z + 339.0f * RoomScale, 90.0f, r, 0, 0);
			PositionEntity(r->RoomDoors[0]->buttons[0], r->x + 580.822f * RoomScale, EntityY(r->RoomDoors[0]->buttons[0], 1), r->z - 606.679f * RoomScale, 1);
			PositionEntity(r->RoomDoors[0]->buttons[1], r->x + 580.822f * RoomScale, EntityY(r->RoomDoors[0]->buttons[1], 1), r->z - 606.679f * RoomScale, 1);
			r->RoomDoors[0]->dir = 0;
			r->RoomDoors[0]->AutoClose = 0;
			r->RoomDoors[0]->open = 1;
			r->RoomDoors[0]->locked = 1;
			r->RoomDoors[0]->MTFClose = 0;

			r->RoomDoors[1] = CreateDoor(r->zone, r->x + 385.0f * RoomScale, 0.0f, r->z + 339.0f * RoomScale, 270.0f, r, 0, 0);
			PositionEntity(r->RoomDoors[1]->buttons[0], r->x + 580.822f * RoomScale, EntityY(r->RoomDoors[1]->buttons[0], 1), r->z - 606.679f * RoomScale, 1);
			PositionEntity(r->RoomDoors[1]->buttons[1], r->x + 580.822f * RoomScale, EntityY(r->RoomDoors[1]->buttons[1], 1), r->z - 606.679f * RoomScale, 1);
			r->RoomDoors[1]->dir = 0;
			r->RoomDoors[1]->AutoClose = 0;
			r->RoomDoors[1]->open = 1;
			r->RoomDoors[1]->locked = 1;
			r->RoomDoors[1]->MTFClose = 0;
			FreeEntity(r->RoomDoors[1]->obj2);
			r->RoomDoors[1]->obj2 = 0;

			r->Objects[0] = CreatePivot();
			PositionEntity(r->Objects[0], r->x - 48.0f * RoomScale, 128.0f * RoomScale, r->z + 320.0f * RoomScale);
			EntityParent(r->Objects[0], r->obj);

			for (r2 = bbFirst<Rooms>(); r2 != nullptr; r2 = bbAfter(r2)) {
				if (r2 != r) {
					if (r2->RoomTemplate->Name == "room3gw") {
						r->Objects[3] = CopyEntity(r2->Objects[3], r->obj); // don't load the mesh again
						break;
					}
				}
			}
			if (r->Objects[3] == 0) r->Objects[3] = LoadMesh_Strict("GFX\\map\\room3gw_pipes.b3d", r->obj);
			EntityPickMode(r->Objects[3], 2);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room1162") {
			// [Block]
			d = CreateDoor(r->zone, r->x + 248.0f * RoomScale, 0.0f, r->z - 736.0f * RoomScale, 90.0f, r, 0, 0, 2);
			r->Objects[0] = CreatePivot();
			PositionEntity(r->Objects[0], r->x + 1012.0f * RoomScale, r->y + 128.0f * RoomScale, r->z - 640.0f * RoomScale);
			EntityParent(r->Objects[0], r->obj);
			EntityPickMode(r->Objects[0], 1);
			it = CreateItem("Document SCP-1162", "paper", r->x + 863.227f * RoomScale, r->y + 152.0f * RoomScale, r->z - 953.231f * RoomScale);
			EntityParent(it->collider, r->obj);

			sc = CreateSecurityCam(r->x - 192.0f * RoomScale, r->y + 704.0f * RoomScale, r->z + 192.0f * RoomScale, r);
			sc->angle = 225.0f;
			sc->turn = 45.0f;
			TurnEntity(sc->CameraObj, 20.0f, 0.0f, 0.0f);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2scps2") {
			// [Block]
			r->RoomDoors[0] = CreateDoor(r->zone, r->x + 288.0f * RoomScale, r->y, r->z + 576.0f * RoomScale, 90.0f, r, 0, 0, 3);
			r->RoomDoors[0]->open = 0;
			r->RoomDoors[0]->locked = 1;
			d = CreateDoor(r->zone, r->x + 777.0f * RoomScale, r->y, r->z + 671.0f * RoomScale, 90.0f, r, 0, 0, 4);
			d = CreateDoor(r->zone, r->x + 556.0f * RoomScale, r->y, r->z + 296.0f * RoomScale, 0.0f, r, 0, 0, 3);
			r->Objects[0] = CreatePivot();
			PositionEntity(r->Objects[0], r->x + 576.0f * RoomScale, r->y + 160.0f * RoomScale, r->z + 632.0f * RoomScale);
			EntityParent(r->Objects[0], r->obj);

			it = CreateItem("SCP-1499", "scp1499", r->x + 600.0f * RoomScale, r->y + 176.0f * RoomScale, r->z - 228.0f * RoomScale);
			RotateEntity(it->collider, 0.0f, float(r->angle), 0.0f);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Document SCP-1499", "paper", r->x + 840.0f * RoomScale, r->y + 260.0f * RoomScale, r->z + 224.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Document SCP-500", "paper", r->x + 1152.0f * RoomScale, r->y + 224.0f * RoomScale, r->z + 336.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			it = CreateItem("Emily Ross' Badge", "badge", r->x + 364.0f * RoomScale, r->y + 5.0f * RoomScale, r->z + 716.0f * RoomScale);
			EntityParent(it->collider, r->obj);

			sc = CreateSecurityCam(r->x + 850.0f * RoomScale, r->y + 350.0f * RoomScale, r->z + 876.0f * RoomScale, r);
			sc->angle = 220.0f;
			sc->turn = 30.0f;
			TurnEntity(sc->CameraObj, 30.0f, 0.0f, 0.0f);
			EntityParent(sc->obj, r->obj);

			sc = CreateSecurityCam(r->x + 600.0f * RoomScale, r->y + 514.0f * RoomScale, r->z + 150.0f * RoomScale, r);
			sc->angle = 180.0f;
			sc->turn = 30.0f;
			TurnEntity(sc->CameraObj, 30.0f, 0.0f, 0.0f);
			EntityParent(sc->obj, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room3offices") {
			// [Block]
			d = CreateDoor(r->zone, r->x + 736.0f * RoomScale, 0.0f, r->z + 240.0f * RoomScale, 0.0f, r, 0, 0, 3);
			PositionEntity(d->buttons[0], r->x + 892.0f * RoomScale, EntityY(d->buttons[0], 1), r->z + 224.0f * RoomScale, 1);
			PositionEntity(d->buttons[1], r->x + 892.0f * RoomScale, EntityY(d->buttons[1], 1), r->z + 255.0f * RoomScale, 1);
			FreeEntity(d->obj2);
			d->obj2 = 0;

			r->Objects[0] = LoadMesh_Strict("GFX\\map\\room3offices_hb.b3d", r->obj);
			EntityPickMode(r->Objects[0], 2);
			EntityType(r->Objects[0], HIT_MAP);
			EntityAlpha(r->Objects[0], 0.0f);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2offices4") {
			// [Block]
			d = CreateDoor(0, r->x - 240.0f * RoomScale, 0.0f, r->z, 90.0f, r, 0);
			PositionEntity(d->buttons[0], r->x - 230.0f * RoomScale, EntityY(d->buttons[0], 1), EntityZ(d->buttons[0], 1), 1);
			PositionEntity(d->buttons[1], r->x - 250.0f * RoomScale, EntityY(d->buttons[1], 1), EntityZ(d->buttons[1], 1), 1);
			d->open = 0;
			d->AutoClose = 0;

			it = CreateItem("Sticky Note", "paper", r->x - 991.0f * RoomScale, r->y - 242.0f * RoomScale, r->z + 904.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2sl") {
			// [Block]
			scale = RoomScale * 4.5f * 0.4f;
			int screen = 0;

			r->Textures[0] = LoadAnimTexture("GFX\\SL_monitors_checkpoint.jpg", 1, 512, 512, 0, 4);
			r->Textures[1] = LoadAnimTexture("GFX\\Sl_monitors.jpg", 1, 256, 256, 0, 8);

			// Monitor Objects
			for (i = 0; i <= 14; i++) {
				if (i != 7) {
					r->Objects[i] = CopyEntity(Monitor);
					ScaleEntity(r->Objects[i], scale, scale, scale);
					if (i != 4 && i != 13) {
						screen = CreateSprite();
						EntityFX(screen, 17);
						SpriteViewMode(screen, 2);
						ScaleSprite(screen, MeshWidth(Monitor) * scale * 0.95f * 0.5f, MeshHeight(Monitor) * scale * 0.95f * 0.5f);
						switch (i) {
							case 0: {
								EntityTexture(screen, r->Textures[1], 0);
								break;
							}
							case 2: {
								EntityTexture(screen, r->Textures[1], 2);
								break;
							}
							case 3: {
								EntityTexture(screen, r->Textures[1], 1);
								break;
							}
							case 8: {
								EntityTexture(screen, r->Textures[1], 4);
								break;
							}
							case 9: {
								EntityTexture(screen, r->Textures[1], 5);
								break;
							}
							case 10: {
								EntityTexture(screen, r->Textures[1], 3);
								break;
							}
							case 11: {
								EntityTexture(screen, r->Textures[1], 7);
								break;
							}
							default: {
								EntityTexture(screen, r->Textures[0], 3);
							}
						}
						EntityParent(screen, r->Objects[i]);
					} else if (i == 4) {
						r->Objects[20] = CreateSprite();
						EntityFX(r->Objects[20], 17);
						SpriteViewMode(r->Objects[20], 2);
						ScaleSprite(r->Objects[20], MeshWidth(Monitor) * scale * 0.95f * 0.5f, MeshHeight(Monitor) * scale * 0.95f * 0.5f);
						EntityTexture(r->Objects[20], r->Textures[0], 2);
						EntityParent(r->Objects[20], r->Objects[i]);
					} else {
						r->Objects[21] = CreateSprite();
						EntityFX(r->Objects[21], 17);
						SpriteViewMode(r->Objects[21], 2);
						ScaleSprite(r->Objects[21], MeshWidth(Monitor) * scale * 0.95f * 0.5f, MeshHeight(Monitor) * scale * 0.95f * 0.5f);
						EntityTexture(r->Objects[21], r->Textures[1], 6);
						EntityParent(r->Objects[21], r->Objects[i]);
					}
				}
			}
			for (i = 0; i <= 2; i++) {
				PositionEntity(r->Objects[i], r->x - 207.94f * RoomScale, r->y + (648.0f + float(112 * i)) * RoomScale, r->z - 60.0686f * RoomScale);
				RotateEntity(r->Objects[i], 0.0f, float(105 + r->angle), 0.0f);
				EntityParent(r->Objects[i], r->obj);
				DebugLog(bbStr(i));
			}
			for (i = 3; i <= 5; i++) {
				PositionEntity(r->Objects[i], r->x - 231.489f * RoomScale, r->y + (648.0f + float(112 * (i - 3))) * RoomScale, r->z + 95.7443f * RoomScale);
				RotateEntity(r->Objects[i], 0.0f, float(90 + r->angle), 0.0f);
				EntityParent(r->Objects[i], r->obj);
				DebugLog(bbStr(i));
			}
			for (i = 6; i <= 8; i += 2) {
				PositionEntity(r->Objects[i], r->x - 231.489f * RoomScale, r->y + (648.0f + float(112 * (i - 6))) * RoomScale, r->z + 255.744f * RoomScale);
				RotateEntity(r->Objects[i], 0.0f, float(90 + r->angle), 0.0f);
				EntityParent(r->Objects[i], r->obj);
				DebugLog(bbStr(i));
			}
			for (i = 9; i <= 11; i++) {
				PositionEntity(r->Objects[i], r->x - 231.489f * RoomScale, r->y + (648.0f + float(112 * (i - 9))) * RoomScale, r->z + 415.744f * RoomScale);
				RotateEntity(r->Objects[i], 0.0f, float(90 + r->angle), 0.0f);
				EntityParent(r->Objects[i], r->obj);
				DebugLog(bbStr(i));
			}
			for (i = 12; i <= 14; i++) {
				PositionEntity(r->Objects[i], r->x - 208.138f * RoomScale, r->y + (648.0f + float(112 * (i - 12))) * RoomScale, r->z + 571.583f * RoomScale);
				RotateEntity(r->Objects[i], 0.0f, float(75 + r->angle), 0.0f);
				EntityParent(r->Objects[i], r->obj);
				DebugLog(bbStr(i));
			}

			// Doors for room
			r->RoomDoors[0] = CreateDoor(r->zone, r->x + 480.0f * RoomScale, r->y, r->z - 640.0f * RoomScale, 90.0f, r, 0, 0, 3);
			r->RoomDoors[0]->AutoClose = 0;
			PositionEntity(r->RoomDoors[0]->buttons[0], r->x + 576.0f * RoomScale, EntityY(r->RoomDoors[0]->buttons[0], 1), r->z - 480.0f * RoomScale, 1);
			RotateEntity(r->RoomDoors[0]->buttons[0], 0.0f, 270.0f, 0.0f);
			r->RoomDoors[1] = CreateDoor(r->zone, r->x + 544.0f * RoomScale, r->y + 480.0f * RoomScale, r->z + 256.0f * RoomScale, 270.0f, r, 0, 0, 3);
			r->RoomDoors[1]->AutoClose = 0;
			FreeEntity(r->RoomDoors[1]->obj2);
			r->RoomDoors[1]->obj2 = 0;
			d = CreateDoor(r->zone, r->x + 1504.0f * RoomScale, r->y + 480.0f * RoomScale, r->z + 960.0f * RoomScale, 0.0f, r);
			d->AutoClose = 0;
			d->locked = 1;

			// PathPoint 1 for SCP-049
			r->Objects[7] = CreatePivot();
			PositionEntity(r->Objects[7], r->x, r->y + 100.0f * RoomScale, r->z - 800.0f * RoomScale, 1);
			EntityParent(r->Objects[7], r->obj);

			// PathPoints for SCP-049
			r->Objects[15] = CreatePivot();
			PositionEntity(r->Objects[15], r->x + 700.0f * RoomScale, r->y + 700.0f * RoomScale, r->z + 256.0f * RoomScale, 1);
			EntityParent(r->Objects[15], r->obj);
			r->Objects[16] = CreatePivot();
			PositionEntity(r->Objects[16], r->x - 60.0f * RoomScale, r->y + 700.0f * RoomScale, r->z + 200.0f * RoomScale, 1);
			EntityParent(r->Objects[16], r->obj);
			r->Objects[17] = CreatePivot();
			PositionEntity(r->Objects[17], r->x - 48.0f * RoomScale, r->y + 540.0f * RoomScale, r->z + 656.0f * RoomScale, 1);
			EntityParent(r->Objects[17], r->obj);

			// Faked room409
			// r\Objects[17] = LoadMesh_Strict("GFX\map\room2sl_2.b3d",r\obj)
			// sc.SecurityCams = CreateSecurityCam(r\x-160.0*RoomScale,r\y-22689.1*RoomScale,r\z-288.0*RoomScale,Null)
			// sc\angle = 225
			// TurnEntity sc\CameraObj, 20, 0, 0
			// EntityParent sc\obj,r\obj
			// sc\SpecialCam = True

			// -49.0 689.0 912.0
			// Objects [18],[19]
			r->Objects[9 * 2] = CopyEntity(LeverBaseOBJ);
			r->Objects[9 * 2 + 1] = CopyEntity(LeverOBJ);

			r->Levers[0] = r->Objects[9 * 2 + 1];

			for (i = 0; i <= 1; i++) {
				ScaleEntity(r->Objects[9 * 2 + i], 0.04f, 0.04f, 0.04f);
				PositionEntity(r->Objects[9 * 2 + i], r->x - 49.0f * RoomScale, r->y + 689.0f * RoomScale, r->z + 912.0f * RoomScale, 1);

				EntityParent(r->Objects[9 * 2 + i], r->obj);
			}
			RotateEntity(r->Objects[9 * 2], 0.0f, 0.0f, 0.0f);
			RotateEntity(r->Objects[9 * 2 + 1], 10.0f, -180.0f, 0.0f);

			EntityPickMode(r->Objects[9 * 2 + 1], 1, 0);
			EntityRadius(r->Objects[9 * 2 + 1], 0.1f);

			// Camera in the room itself
			sc = CreateSecurityCam(r->x - 159.0f * RoomScale, r->y + 384.0f * RoomScale, r->z - 929.0f * RoomScale, r, 1);
			sc->angle = 315.0f;
			// sc\turn = 45
			sc->room = r;
			TurnEntity(sc->CameraObj, 20.0f, 0.0f, 0.0f);
			EntityParent(sc->obj, r->obj);

			PositionEntity(sc->ScrObj, r->x - 231.489f * RoomScale, r->y + 760.0f * RoomScale, r->z + 255.744f * RoomScale);
			TurnEntity(sc->ScrObj, 0.0f, 90.0f, 0.0f);
			EntityParent(sc->ScrObj, r->obj);

			//			r\Objects[20] = CopyEntity(LeverBaseOBJ)
			//			r\Objects[21] = CopyEntity(LeverOBJ)
			//
			//			For  i% = 0 To 1
			//				ScaleEntity(r\Objects[20 + i], 0.04, 0.04, 0.04)
			//				PositionEntity r\Objects[20],r\x+82.0*RoomScale, r\y+689.0*RoomScale, r\z+912.0*RoomScale,True
			//				PositionEntity r\Objects[21],r\x+90.9775*RoomScale, r\y+604.347*RoomScale, r\z+890.584*RoomScale,True
			//
			//				EntityParent(r\Objects[20 + i], r\obj)
			//			Next
			//
			//			RotateEntity r\Objects[21],8.6,-150.0,-5.0
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2_4") {
			// [Block]
			r->Objects[6] = CreatePivot();
			PositionEntity(r->Objects[6], r->x + 640.0f * RoomScale, 8.0f * RoomScale, r->z - 896.0f * RoomScale);
			EntityParent(r->Objects[6], r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room3z2") {
			// [Block]
			for (r2 = bbFirst<Rooms>(); r2 != nullptr; r2 = bbAfter(r2)) {
				if (r2->RoomTemplate->Name == r->RoomTemplate->Name && r2 != r) {
					r->Objects[0] = CopyEntity(r2->Objects[0], r->obj);
					break;
				}
			}
			if (r->Objects[0] == 0) r->Objects[0] = LoadMesh_Strict("GFX\\map\\room3z2_hb.b3d", r->obj);
			EntityPickMode(r->Objects[0], 2);
			EntityType(r->Objects[0], HIT_MAP);
			EntityAlpha(r->Objects[0], 0.0f);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "lockroom3") {
			// [Block]
			d = CreateDoor(r->zone, r->x - 736.0f * RoomScale, 0.0f, r->z - 104.0f * RoomScale, 0.0f, r, 1);
			d->timer = 70 * 5;
			d->AutoClose = 0;
			d->open = 0;
			d->locked = 1;

			EntityParent(d->buttons[0], 0);
			PositionEntity(d->buttons[0], r->x - 288.0f * RoomScale, 0.7f, r->z - 640.0f * RoomScale);
			EntityParent(d->buttons[0], r->obj);

			FreeEntity(d->buttons[1]);
			d->buttons[1] = 0;

			d2 = CreateDoor(r->zone, r->x + 104.0f * RoomScale, 0.0f, r->z + 736.0f * RoomScale, 270.0f, r, 1);
			d2->timer = 70 * 5;
			d2->AutoClose = 0;
			d2->open = 0;
			d2->locked = 1;
			EntityParent(d2->buttons[0], 0);
			PositionEntity(d2->buttons[0], r->x + 640.0f * RoomScale, 0.7f, r->z + 288.0f * RoomScale);
			RotateEntity(d2->buttons[0], 0.0f, 90.0f, 0.0f);
			EntityParent(d2->buttons[0], r->obj);

			FreeEntity(d2->buttons[1]);
			d2->buttons[1] = 0;

			d->LinkedDoor = d2;
			d2->LinkedDoor = d;

			scale = RoomScale * 4.5f * 0.4f;

			r->Objects[0] = CopyEntity(Monitor);
			ScaleEntity(r->Objects[0], scale, scale, scale);
			PositionEntity(r->Objects[0], r->x + 668.0f * RoomScale, 1.1f, r->z - 96.0f * RoomScale, 1);
			RotateEntity(r->Objects[0], 0.0f, 90.0f, 0.0f);
			EntityParent(r->Objects[0], r->obj);

			r->Objects[1] = CopyEntity(Monitor);
			ScaleEntity(r->Objects[1], scale, scale, scale);
			PositionEntity(r->Objects[1], r->x + 96.0f * RoomScale, 1.1f, r->z - 668.0f * RoomScale, 1);
			EntityParent(r->Objects[1], r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "medibay") {
			// [Block]
			r->Objects[0] = LoadMesh_Strict("GFX\\map\\medibay_props.b3d", r->obj);
			EntityType(r->Objects[0], HIT_MAP);
			EntityPickMode(r->Objects[0], 2);

			r->Objects[1] = CreatePivot(r->obj);
			PositionEntity(r->Objects[1], r->x - 762.0f * RoomScale, r->y + 0.0f * RoomScale, r->z - 346.0f * RoomScale, 1);
			r->Objects[2] = CreatePivot(r->obj);
			PositionEntity(r->Objects[2], EntityX(r->Objects[1], 1) + 126.0f * RoomScale, EntityY(r->Objects[1], 1), EntityZ(r->Objects[1], 1), 1);
			it = CreateItem("First Aid Kit", "firstaid", r->x - 506.0f * RoomScale, r->y + 192.0f * RoomScale, r->z - 322.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			it = CreateItem("Syringe", "syringe", r->x - 333.0f * RoomScale, r->y + 100.0f * RoomScale, r->z + 97.3f * RoomScale);
			EntityParent(it->collider, r->obj);
			it = CreateItem("Syringe", "syringe", r->x - 340.0f * RoomScale, r->y + 100.0f * RoomScale, r->z + 52.3f * RoomScale);
			EntityParent(it->collider, r->obj);
			r->RoomDoors[0] = CreateDoor(r->zone, r->x - 264.0f * RoomScale, r->y - 0.0f * RoomScale, r->z + 640.0f * RoomScale, 90.0f, r, 0, 0, 3);

			r->Objects[3] = CreatePivot(r->obj);
			// PositionEntity r\Objects[3],r\x-926.891*RoomScale,r\y,r\z-318.399*RoomScale,True
			PositionEntity(r->Objects[3], r->x - 820.0f * RoomScale, r->y, r->z - 318.399f * RoomScale, 1);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "room2cpit") {
			// [Block]
			em = CreateEmitter(r->x + 512.0f * RoomScale, -76.0f * RoomScale, r->z - 688.0f * RoomScale, 0);
			TurnEntity(em->Obj, -90.0f, 0.0f, 0.0f);
			EntityParent(em->Obj, r->obj);
			em->RandAngle = 55.0f;
			em->Speed = 0.0005f;
			em->Achange = -0.015f;
			em->SizeChange = 0.007f;

			d = CreateDoor(r->zone, r->x - 256.0f * RoomScale, 0.0f, r->z - 752.0f * RoomScale, 90.0f, r, 0, 2, 3);
			d->locked = 1;
			d->open = 0;
			d->AutoClose = 0;
			d->MTFClose = 0;
			d->DisableWaypoint = 1;
			PositionEntity(d->buttons[0], r->x - 240.0f * RoomScale, EntityY(d->buttons[0], 1), EntityZ(d->buttons[0], 1), 1);

			it = CreateItem("Dr L's Note", "paper", r->x - 160.0f * RoomScale, 32.0f * RoomScale, r->z - 353.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			// [End Block]
			break;
		}
		if (r->RoomTemplate->Name == "dimension1499") {
			// [Block]
			r->Levers[1] = LoadMesh_Strict("GFX\\map\\dimension1499\\1499object0_cull.b3d", r->obj);
			EntityType(r->Levers[1], HIT_MAP);
			EntityAlpha(r->Levers[1], 0.0f);

			r->Levers[0] = CreatePivot();
			PositionEntity(r->Levers[0], r->x + 205.0f * RoomScale, r->y + 200.0f * RoomScale, r->z + 2287.0f * RoomScale);
			EntityParent(r->Levers[0], r->obj);
			// [End Block]
			break;
		}
	} while (0);

	for (lt = bbFirst<LightTemplates>(); lt != nullptr; lt = bbAfter(lt)) {
		if (lt->roomtemplate == r->RoomTemplate) {
			newlt = AddLight(r, r->x + lt->x, r->y + lt->y, r->z + lt->z, lt->ltype, lt->range, lt->r, lt->g, lt->b);
			if (newlt != 0) {
				if (lt->ltype == 3) {
					LightConeAngles(newlt, float(lt->innerconeangle), lt->outerconeangle);
					RotateEntity(newlt, lt->pitch, lt->yaw, 0.0f);
				}
			}
		}
	}

	for (ts = bbFirst<TempScreens>(); ts != nullptr; ts = bbAfter(ts)) {
		if (ts->roomtemplate == r->RoomTemplate) {
			CreateScreen(r->x + ts->x, r->y + ts->y, r->z + ts->z, ts->imgpath, r);
		}
	}

	for (tw = bbFirst<TempWayPoints>(); tw != nullptr; tw = bbAfter(tw)) {
		if (tw->roomtemplate == r->RoomTemplate) {
			CreateWaypoint(r->x + tw->x, r->y + tw->y, r->z + tw->z, nullptr, r);
		}
	}

	if (r->RoomTemplate->TempTriggerboxAmount > 0) {
		r->TriggerboxAmount = r->RoomTemplate->TempTriggerboxAmount;
		for (i = 0; i <= r->TriggerboxAmount - 1; i++) {
			r->Triggerbox[i] = CopyEntity(r->RoomTemplate->TempTriggerbox[i], r->obj);
			r->TriggerboxName[i] = r->RoomTemplate->TempTriggerboxName[i];
			DebugLog("Triggerbox found: " + bbStr(i));
			DebugLog("Triggerbox " + bbStr(i) + " name: " + r->TriggerboxName[i]);
		}
	}

	for (i = 0; i <= MaxRoomEmitters - 1; i++) {
		if (r->RoomTemplate->TempSoundEmitter[i] != 0) {
			r->SoundEmitterObj[i] = CreatePivot(r->obj);
			PositionEntity(r->SoundEmitterObj[i], r->x + r->RoomTemplate->TempSoundEmitterX[i], r->y + r->RoomTemplate->TempSoundEmitterY[i], r->z + r->RoomTemplate->TempSoundEmitterZ[i], 1);
			EntityParent(r->SoundEmitterObj[i], r->obj);

			r->SoundEmitter[i] = r->RoomTemplate->TempSoundEmitter[i];
			r->SoundEmitterRange[i] = r->RoomTemplate->TempSoundEmitterRange[i];
		}
	}

	CatchErrors("FillRoom (" + r->RoomTemplate->Name + ")");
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

// -------------------------------------------------------------------------------------------------------

float LightVolume, TempLightVolume;
int AddLight(bbRef<Rooms> room, float x, float y, float z, int ltype, float range, int r, int g, int b) {
	int i = 0;

	if (room != nullptr) {
		for (i = 0; i <= MaxRoomLights - 1; i++) {
			if (room->Lights[i] == 0) {
				room->Lights[i] = CreateLight(ltype);
				// room\LightDist[i] = range
				LightRange(room->Lights[i], range);
				LightColor(room->Lights[i], float(r), float(g), float(b));
				PositionEntity(room->Lights[i], x, y, z, 1);
				EntityParent(room->Lights[i], room->obj);

				room->LightIntensity[i] = float(r + g + b) / 255.0f / 3.0f;

				room->LightSprites[i] = CreateSprite();
				PositionEntity(room->LightSprites[i], x, y, z);
				ScaleSprite(room->LightSprites[i], 0.13f, 0.13f);
				EntityTexture(room->LightSprites[i], LightSpriteTex(0));
				EntityBlend(room->LightSprites[i], 3);

				EntityParent(room->LightSprites[i], room->obj);

				room->LightSpritesPivot[i] = CreatePivot();
				EntityRadius(room->LightSpritesPivot[i], 0.05f);
				PositionEntity(room->LightSpritesPivot[i], x, y, z);
				EntityParent(room->LightSpritesPivot[i], room->obj);

				room->LightSprites2[i] = CreateSprite();
				PositionEntity(room->LightSprites2[i], x, y, z);
				ScaleSprite(room->LightSprites2[i], 0.6f, 0.6f);
				EntityTexture(room->LightSprites2[i], LightSpriteTex(2));
				EntityBlend(room->LightSprites2[i], 3);
				EntityOrder(room->LightSprites2[i], -1);
				EntityColor(room->LightSprites2[i], float(r), float(g), float(b));
				EntityParent(room->LightSprites2[i], room->obj);
				EntityFX(room->LightSprites2[i], 1);
				RotateEntity(room->LightSprites2[i], 0.0f, 0.0f, float(Rand(360)));
				SpriteViewMode(room->LightSprites2[i], 1);
				room->LightSpriteHidden[i] = 1;
				HideEntity(room->LightSprites2[i]);
				room->LightFlicker[i] = Rand(1, 10);

				room->LightR[i] = float(r);
				room->LightG[i] = float(g);
				room->LightB[i] = float(b);

				HideEntity(room->Lights[i]);

				room->MaxLights++;

				return room->Lights[i];
			}
		}
	} else {
		int light = 0, sprite = 0;
		light = CreateLight(ltype);
		LightRange(light, range);
		LightColor(light, float(r), float(g), float(b));
		PositionEntity(light, x, y, z, 1);
		sprite = CreateSprite();
		PositionEntity(sprite, x, y, z);
		ScaleSprite(sprite, 0.13f, 0.13f);
		EntityTexture(sprite, LightSpriteTex(0));
		EntityBlend(sprite, 3);
		return light;
	}
	return 0;
}

bbRef<LightTemplates> AddTempLight(bbRef<RoomTemplates> rt, float x, float y, float z, int ltype, float range, int r, int g, int b) {
	bbRef<LightTemplates> lt;
	lt = bbNew<LightTemplates>();
	lt->roomtemplate = rt;
	lt->x = x;
	lt->y = y;
	lt->z = z;
	lt->ltype = ltype;
	lt->range = range;
	lt->r = r;
	lt->g = g;
	lt->b = b;

	return lt;
}

bbRef<WayPoints> CreateWaypoint(float x, float y, float z, bbRef<Doors> door, bbRef<Rooms> room) {
	bbRef<WayPoints> w;

	w = bbNew<WayPoints>();

	if (1) {
		w->obj = CreatePivot();
		PositionEntity(w->obj, x, y, z);
	} else {
		w->obj = CreateSprite();
		PositionEntity(w->obj, x, y, z);
		ScaleSprite(w->obj, 0.15f, 0.15f);
		EntityTexture(w->obj, LightSpriteTex(0));
		EntityBlend(w->obj, 3);
	}

	EntityParent(w->obj, room->obj);

	w->room = room;
	w->door = door;

	return w;
}

void InitWayPoints(int loadingstart) {
	int temper = 0, number = 0, iter = 0, i = 0, n = 0, tline = 0;
	float amount = 0.0f;

	bbRef<Doors> d;
	bbRef<WayPoints> w, w2;
	bbRef<Rooms> r, ClosestRoom;

	float x = 0.0f, y = 0.0f, z = 0.0f;

	temper = MilliSecs();

	float dist = 0.0f, dist2 = 0.0f;

	for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
		if (d->obj != 0) HideEntity(d->obj);
		if (d->obj2 != 0) HideEntity(d->obj2);
		if (d->frameobj != 0) HideEntity(d->frameobj);

		if (d->room == nullptr) {
			ClosestRoom = nullptr;
			dist = 30.0f;
			for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
				x = bbAbs(EntityX(r->obj, 1) - EntityX(d->frameobj, 1));
				if (x < 20.0f) {
					z = bbAbs(EntityZ(r->obj, 1) - EntityZ(d->frameobj, 1));
					if (z < 20.0f) {
						dist2 = x * x + z * z;
						if (dist2 < dist) {
							ClosestRoom = r;
							dist = dist2;
						}
					}
				}
			}
		} else {
			ClosestRoom = d->room;
		}

		if (!d->DisableWaypoint) CreateWaypoint(EntityX(d->frameobj, 1), EntityY(d->frameobj, 1) + 0.18f, EntityZ(d->frameobj, 1), d, ClosestRoom);
	}

	amount = 0.0f;
	for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
		EntityPickMode(w->obj, 1, 1);
		EntityRadius(w->obj, 0.2f);
		amount += 1.0f;
	}

	// pvt = CreatePivot()

	number = 0;
	iter = 0;
	for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
		number++;
		iter++;
		if (iter == 20) {
			DrawLoading(bbInt(float(loadingstart) + Floor(35.0f / amount * float(number))));
			iter = 0;
		}

		w2 = bbAfter(w);

		int canCreateWayPoint = 0;

		while (w2 != nullptr) {
			if (w->room == w2->room || w->door != nullptr || w2->door != nullptr) {
				dist = EntityDistance(w->obj, w2->obj); // ;Sqr(x*x+y*y+z*z)

				if (bbEq(w->room->MaxWayPointY, 0.0f) || bbEq(w2->room->MaxWayPointY, 0.0f)) {
					canCreateWayPoint = 1;
				} else {
					if (bbAbs(EntityY(w->obj) - EntityY(w2->obj)) <= w->room->MaxWayPointY) {
						canCreateWayPoint = 1;
					}
				}

				if (dist < 7.0f) {
					if (canCreateWayPoint) {
						if (EntityVisible(w->obj, w2->obj)) { // e=w2\obj Then
							for (i = 0; i <= 4; i++) {
								if (w->connected[i] == nullptr) {
									w->connected[i] = w2;
									w->dist[i] = dist;
									break;
								}
							}

							for (n = 0; n <= 4; n++) {
								if (w2->connected[n] == nullptr) {
									w2->connected[n] = w;
									w2->dist[n] = dist;
									break;
								}
							}
						}
					}
				}
			}
			w2 = bbAfter(w2);
		}

	}

	// FreeEntity pvt

	for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
		if (d->obj != 0) ShowEntity(d->obj);
		if (d->obj2 != 0) ShowEntity(d->obj2);
		if (d->frameobj != 0) ShowEntity(d->frameobj);
	}

	for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
		EntityPickMode(w->obj, 0, 0);
		EntityRadius(w->obj, 0.0f);

		for (i = 0; i <= 4; i++) {
			if (w->connected[i] != nullptr) {
				tline = CreateLine(EntityX(w->obj, 1), EntityY(w->obj, 1), EntityZ(w->obj, 1), EntityX(w->connected[i]->obj, 1), EntityY(w->connected[i]->obj, 1), EntityZ(w->connected[i]->obj, 1));
				EntityColor(tline, 255.0f, 0.0f, 0.0f);
				EntityParent(tline, w->obj);
			}
		}
	}

	DebugLog("InitWaypoints() - " + bbStr(MilliSecs2() - temper));

}

void RemoveWaypoint(bbRef<WayPoints> w) {
	FreeEntity(w->obj);
	bbDelete(w);
}

bbArray<int> MapF;
bbArray<int> MapG;
bbArray<int> MapH;
bbArray<int> MapState;
bbArray<int> MapParent;
int FindPath(bbRef<NPCs> n, float x, float y, float z) {
	int i = 0;
	bbRef<WayPoints> smallest;
	float gtemp = 0.0f;

	DebugLog("findpath: " + bbStr(n->NPCtype));

	int temp = 0;
	float dist = 0.0f, dist2 = 0.0f;
	float xtemp = 0.0f, ytemp = 0.0f, ztemp = 0.0f;

	bbRef<WayPoints> w, StartPoint, EndPoint;

	int StartX = bbInt(Floor(EntityX(n->Collider, 1) / 8.0f + 0.5f)), StartZ = bbInt(Floor(EntityZ(n->Collider, 1) / 8.0f + 0.5f));

	int EndX = bbInt(Floor(x / 8.0f + 0.5f)), EndZ = bbInt(Floor(z / 8.0f + 0.5f));

	int CurrX = 0, CurrZ = 0;

	// pathstatus = 0, route hasn't been searched for yet
	// pathstatus = 1, route found
	// pathstatus = 2, route not found (target unreachable)

	for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
		w->state = 0;
		w->Fcost = 0.0f;
		w->Gcost = 0.0f;
		w->Hcost = 0.0f;
	}

	n->PathStatus = 0;
	n->PathLocation = 0;
	for (i = 0; i <= 19; i++) {
		n->Path[i] = nullptr;
	}

	int pvt = CreatePivot();
	PositionEntity(pvt, x, y, z, 1);

	temp = CreatePivot();
	PositionEntity(temp, EntityX(n->Collider, 1), EntityY(n->Collider, 1) + 0.15f, EntityZ(n->Collider, 1));

	dist = 350.0f;
	for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
		xtemp = EntityX(w->obj, 1) - EntityX(temp, 1);
		// If xtemp < 8.0 Then
		ztemp = EntityZ(w->obj, 1) - EntityZ(temp, 1);
		// If ztemp < 8.0 Then
		ytemp = EntityY(w->obj, 1) - EntityY(temp, 1);
		// If ytemp < 8.0 Then
		dist2 = xtemp * xtemp + ytemp * ytemp + ztemp * ztemp;
		if (dist2 < dist) {
			// prefer waypoints that are visible
			if (!EntityVisible(w->obj, temp)) dist2 *= 3.0f;
			if (dist2 < dist) {
				dist = dist2;
				StartPoint = w;
			}
		}
		// EndIf
		// EndIf
		// EndIf
	}
	DebugLog("DIST: " + bbStr(dist));

	FreeEntity(temp);

	if (StartPoint == nullptr) return 2;
	StartPoint->state = 1;

	// If EndPoint = Null Then
	EndPoint = nullptr;
	dist = 400.0f;
	for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
		xtemp = EntityX(pvt, 1) - EntityX(w->obj, 1);
		// If xtemp =< 8.0 Then
		ztemp = EntityZ(pvt, 1) - EntityZ(w->obj, 1);
		// If ztemp =< 8 Then
		ytemp = EntityY(pvt, 1) - EntityY(w->obj, 1);
		dist2 = xtemp * xtemp + ytemp * ytemp + ztemp * ztemp;

		if (dist2 < dist) { // And EntityVisible(w\obj, pvt)
			dist = dist2;
			EndPoint = w;
		}
		// EndIf
		// EndIf
	}
	// EndIf

	FreeEntity(pvt);

	if (EndPoint == StartPoint) {
		if (dist < 0.4f) {
			return 0;
		} else {
			n->Path[0] = EndPoint;
			return 1;
		}
	}
	if (EndPoint == nullptr) return 2;

	// aloitus- ja lopetuspisteet l?ydetty, aletaan etsi? reitti?

	do {
		temp = 0;
		smallest = nullptr;
		dist = 10000.0f;
		for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
			if (w->state == 1) {
				temp = 1;
				if (w->Fcost < dist) {
					dist = w->Fcost;
					smallest = w;
				}
			}
		}

		if (smallest != nullptr) {
			w = smallest;
			w->state = 2;

			for (i = 0; i <= 4; i++) {
				if (w->connected[i] != nullptr) {
					if (w->connected[i]->state < 2) {
						if (w->connected[i]->state == 1) { // open list
							gtemp = w->Gcost + w->dist[i];
							if (n->NPCtype == NPCtypeMTF) {
								if (w->connected[i]->door == nullptr) gtemp += 0.5f;
							}
							if (gtemp < w->connected[i]->Gcost) { // parempi reitti -> overwrite
								w->connected[i]->Gcost = gtemp;
								w->connected[i]->Fcost = w->connected[i]->Gcost + w->connected[i]->Hcost;
								w->connected[i]->parent = w;
							}
						} else {
							w->connected[i]->Hcost = bbAbs(EntityX(w->connected[i]->obj, 1) - EntityX(EndPoint->obj, 1)) + bbAbs(EntityZ(w->connected[i]->obj, 1) - EntityZ(EndPoint->obj, 1));
							gtemp = w->Gcost + w->dist[i];
							if (n->NPCtype == NPCtypeMTF) {
								if (w->connected[i]->door == nullptr) gtemp += 0.5f;
							}
							w->connected[i]->Gcost = gtemp;
							w->connected[i]->Fcost = w->Gcost + w->Hcost;
							w->connected[i]->parent = w;
							w->connected[i]->state = 1;
						}
					}

				}
			}
		} else { // open listilt? ei l?ytynyt mit??n
			if (EndPoint->state > 0) {
				StartPoint->parent = nullptr;
				EndPoint->state = 2;
				break;
			}
		}

		if (EndPoint->state > 0) {
			StartPoint->parent = nullptr;
			EndPoint->state = 2;
			break;
		}

	} while (temp != 0);

	if (EndPoint->state > 0) {
		bbRef<WayPoints> currpoint = EndPoint;
		bbRef<WayPoints> twentiethpoint = EndPoint;

		int length = 0;
		do {
			length++;
			currpoint = currpoint->parent;
			if (length > 20) {
				twentiethpoint = twentiethpoint->parent;
			}
		} while (currpoint != nullptr);

		currpoint = EndPoint;
		while (twentiethpoint != nullptr) {
			length = bbInt(Min(float(length - 1), 19.0f));
			twentiethpoint = twentiethpoint->parent;
			n->Path[length] = twentiethpoint;
		}

		return 1;
	} else {
		DebugLog("FUNCTION FindPath() - no route found");
		return 2;
	}

	return 0;
}
int CreateLine(float x1, float y1, float z1, float x2, float y2, float z2, int mesh) {
	int surf = 0, verts = 0;

	if (mesh == 0) {
		mesh = CreateMesh();
		EntityFX(mesh, 16);
		surf = CreateSurface(mesh);
		verts = 0;

		AddVertex(surf, x1, y1, z1, 0.0f, 0.0f);
	} else {
		surf = GetSurface(mesh, 1);
		verts = CountVertices(surf) - 1;
	}

	AddVertex(surf, (x1 + x2) / 2.0f, (y1 + y2) / 2.0f, (z1 + z2) / 2.0f, 0.0f, 0.0f);
	// you could skip creating the above vertex and change the line below to
	// AddTriangle surf,verts,verts+1,verts+0
	// so your line mesh would use less vertices, the drawback is that some videocards (like the matrox g400)
	// aren't able to create a triangle with 2 vertices. so, it's your call :)
	AddVertex(surf, x2, y2, z2, 1.0f, 0.0f);

	AddTriangle(surf, verts, verts + 2, verts + 1);

	return mesh;
}

// -------------------------------------------------------------------------------------------------------

bbRef<Screens> SelectedScreen;

bbRef<Screens> CreateScreen(float x, float y, float z, std::string imgpath, bbRef<Rooms> r) {
	bbRef<Screens> s;
	s = bbNew<Screens>();
	s->obj = CreatePivot();
	EntityPickMode(s->obj, 1);
	EntityRadius(s->obj, 0.1f);

	PositionEntity(s->obj, x, y, z);
	s->imgpath = imgpath;
	s->room = r;
	EntityParent(s->obj, r->obj);

	return s;
}

void UpdateScreens() {
	bbRef<Screens> s;
	if (SelectedScreen != nullptr) return;
	if (SelectedDoor != nullptr) return;

	for (s = bbFirst<Screens>(); s != nullptr; s = bbAfter(s)) {
		if (s->room == PlayerRoom) {
			if (EntityDistance(Collider, s->obj) < 1.2f) {
				EntityPick(Camera, 1.2f);
				if (PickedEntity() == s->obj && s->imgpath != "") {
					DrawHandIcon = 1;
					if (MouseUp1) {
						SelectedScreen = s;
						s->img = LoadImage_Strict("GFX\\screens\\" + s->imgpath);
						s->img = ResizeImage2(s->img, bbInt(float(ImageWidth(s->img)) * MenuScale), bbInt(float(ImageHeight(s->img)) * MenuScale));
						MaskImage(s->img, 255, 0, 255);
						PlaySound_Strict(ButtonSFX);
						MouseUp1 = 0;
					}
				}
			}
		}
	}

}

bbArray<std::string> MapName;
bbArray<int> MapRoomID;
bbArray<std::string> MapRoom;

// -------------------------------------------------------------------------------------------------------

bbArray<int> GorePics;
bbRef<SecurityCams> SelectedMonitor;
bbRef<SecurityCams> CoffinCam;

bbVec<int, 3> ScreenTexs;

int CurrRoom2slRenderCam;
int Room2slCam;

bbRef<SecurityCams> CreateSecurityCam(float x, float y, float z, bbRef<Rooms> r, int screen) {
	bbRef<SecurityCams> sc = bbNew<SecurityCams>();

	sc->obj = CopyEntity(CamBaseOBJ);
	ScaleEntity(sc->obj, 0.0015f, 0.0015f, 0.0015f);
	sc->CameraObj = CopyEntity(CamOBJ);
	ScaleEntity(sc->CameraObj, 0.01f, 0.01f, 0.01f);

	sc->room = r;

	sc->Screen = screen;
	if (screen) {
		sc->AllowSaving = 1;

		sc->RenderInterval = 12.0f;

		float scale = RoomScale * 4.5f * 0.4f;

		sc->ScrObj = CreateSprite();
		EntityFX(sc->ScrObj, 17);
		SpriteViewMode(sc->ScrObj, 2);
		sc->ScrTexture = 0;
		EntityTexture(sc->ScrObj, ScreenTexs[sc->ScrTexture]);
		ScaleSprite(sc->ScrObj, MeshWidth(Monitor) * scale * 0.95f * 0.5f, MeshHeight(Monitor) * scale * 0.95f * 0.5f);

		sc->ScrOverlay = CreateSprite(sc->ScrObj);
		//	scaleSprite(sc\scrOverlay , 0.5, 0.4)
		ScaleSprite(sc->ScrOverlay, MeshWidth(Monitor) * scale * 0.95f * 0.5f, MeshHeight(Monitor) * scale * 0.95f * 0.5f);
		MoveEntity(sc->ScrOverlay, 0.0f, 0.0f, -0.0005f);
		EntityTexture(sc->ScrOverlay, MonitorTexture);
		SpriteViewMode(sc->ScrOverlay, 2);
		EntityBlend(sc->ScrOverlay, 3);

		sc->MonitorObj = CopyEntity(Monitor, sc->ScrObj);

		ScaleEntity(sc->MonitorObj, scale, scale, scale);

		sc->Cam = CreateCamera();
		CameraViewport(sc->Cam, 0, 0, 512, 512);
		CameraRange(sc->Cam, 0.05f, 8.0f); // 6.0
		CameraZoom(sc->Cam, 0.8f);
		HideEntity(sc->Cam);
	}

	PositionEntity(sc->obj, x, y, z);

	if (r != nullptr) EntityParent(sc->obj, r->obj);

	return sc;
}

void UpdateSecurityCams() {
	CatchErrors("Uncaught (UpdateSecurityCams)");
	bbRef<SecurityCams> sc;

	// coffineffect = 0, not affected by 895
	// coffineffect = 1, constantly affected by 895
	// coffineffect = 2, 079 can broadcast 895 feed on this screen
	// coffineffect = 3, 079 broadcasting 895 feed

	for (sc = bbFirst<SecurityCams>(); sc != nullptr; sc = bbAfter(sc)) {
		int close = 0;
		if (sc->room == nullptr) {
			HideEntity(sc->Cam);
		} else {
			if (sc->room->dist < 6.0f || PlayerRoom == sc->room) {
				close = 1;
			} else if (sc->Cam != 0) {
				HideEntity(sc->Cam);
			}

			if (sc->room != nullptr) {
				if (sc->room->RoomTemplate->Name == "room2sl") sc->CoffinEffect = 0;
			}

			if (close || sc == CoffinCam) {
				if (sc->FollowPlayer) {
					if (sc != CoffinCam) {
						if (EntityVisible(sc->CameraObj, Camera)) {
							if (MTF_CameraCheckTimer > 0.0f) {
								MTF_CameraCheckDetected = 1;
							}
						}
					}
					PointEntity(sc->CameraObj, Camera);
					float temp = EntityPitch(sc->CameraObj);
					RotateEntity(sc->obj, 0.0f, CurveAngle(EntityYaw(sc->CameraObj), EntityYaw(sc->obj), 75.0f), 0.0f);

					if (temp < 40.0f) temp = 40.0f;
					if (temp > 70.0f) temp = 70.0f;
					RotateEntity(sc->CameraObj, CurveAngle(temp, EntityPitch(sc->CameraObj), 75.0f), EntityYaw(sc->obj), 0.0f);

					PositionEntity(sc->CameraObj, EntityX(sc->obj, 1), EntityY(sc->obj, 1) - 0.083f, EntityZ(sc->obj, 1));
					RotateEntity(sc->CameraObj, EntityPitch(sc->CameraObj), EntityYaw(sc->obj), 0.0f);
				} else {
					if (sc->turn > 0.0f) {
						if (sc->dir == 0) {
							sc->CurrAngle += 0.2f * FPSfactor;
							if (sc->CurrAngle > sc->turn * 1.3f) sc->dir = 1;
						} else {
							sc->CurrAngle -= 0.2f * FPSfactor;
							if (sc->CurrAngle < -sc->turn * 1.3f) sc->dir = 0;
						}
					}
					RotateEntity(sc->obj, 0.0f, float(sc->room->angle) + sc->angle + Max(Min(sc->CurrAngle, sc->turn), -sc->turn), 0.0f);

					PositionEntity(sc->CameraObj, EntityX(sc->obj, 1), EntityY(sc->obj, 1) - 0.083f, EntityZ(sc->obj, 1));
					RotateEntity(sc->CameraObj, EntityPitch(sc->CameraObj), EntityYaw(sc->obj), 0.0f);

					if (sc->Cam != 0) {
						PositionEntity(sc->Cam, EntityX(sc->CameraObj, 1), EntityY(sc->CameraObj, 1), EntityZ(sc->CameraObj, 1));
						RotateEntity(sc->Cam, EntityPitch(sc->CameraObj), EntityYaw(sc->CameraObj), 0.0f);
						MoveEntity(sc->Cam, 0.0f, 0.0f, 0.1f);
					}

					if (sc != CoffinCam) {
						if (bbAbs(DeltaYaw(sc->CameraObj, Camera)) < 60.0f) {
							if (EntityVisible(sc->CameraObj, Camera)) {
								if (MTF_CameraCheckTimer > 0.0f) {
									MTF_CameraCheckDetected = 1;
								}
							}
						}
					}
				}
			}

			if (close == 1) {
				if (sc->Screen) {
					sc->State += FPSfactor;

					if (int(BlinkTimer > -5.0f) & EntityInView(sc->ScrObj, Camera)) {
						if (EntityVisible(Camera, sc->ScrObj)) {
							if ((sc->CoffinEffect == 1 || sc->CoffinEffect == 3) && !Wearing714 && WearingHazmat < 3 && WearingGasMask < 3) {
								if (BlinkTimer > -5.0f) {
									Sanity -= FPSfactor;
									DebugLog(bbStr(Sanity));
									RestoreSanity = 0;
								}
							}
						}
					}

					if (Sanity < -1000.0f) {
						DeathMSG = Chr(34) + "What we know is that he died of cardiac arrest. My guess is that it was caused by SCP-895, although it has never been observed affecting video equipment from this far before. ";
						DeathMSG = DeathMSG + "Further testing is needed to determine whether SCP-895's " + Chr(34) + "Red Zone" + Chr(34) + " is increasing." + Chr(34);

						if (VomitTimer < -10.0f) {
							Kill();
						}
					}

					if (VomitTimer < 0.0f && Sanity < -800.0f) {
						RestoreSanity = 0;
						Sanity = -1010.0f;
					}

					if (int(BlinkTimer > -5.0f) & EntityInView(sc->ScrObj, Camera) & EntityVisible(Camera, sc->ScrObj)) {
						sc->InSight = 1;
					} else {
						sc->InSight = 0;
					}

					if (sc->State >= sc->RenderInterval) {
						// sc\InSight = False
						if (int(BlinkTimer > -5.0f) & EntityInView(sc->ScrObj, Camera)) {
							if (EntityVisible(Camera, sc->ScrObj)) {
								// sc\InSight = True
								if ((CoffinCam == nullptr) | (Rand(5) == 5) || sc->CoffinEffect != 3) {
									HideEntity(Camera);
									ShowEntity(sc->Cam);
									Cls();

									UpdateRoomLights(sc->Cam);

									SetBuffer(BackBuffer());
									RenderWorld();
									CopyRect(0, 0, 512, 512, 0, 0, BackBuffer(), TextureBuffer(ScreenTexs[sc->ScrTexture]));

									HideEntity(sc->Cam);
									ShowEntity(Camera);
								} else {
									HideEntity(Camera);
									ShowEntity(CoffinCam->room->obj);
									EntityAlpha(GetChild(CoffinCam->room->obj, 2), 1.0f);
									ShowEntity(CoffinCam->Cam);
									Cls();

									UpdateRoomLights(CoffinCam->Cam);

									SetBuffer(BackBuffer());
									RenderWorld();
									CopyRect(0, 0, 512, 512, 0, 0, BackBuffer(), TextureBuffer(ScreenTexs[sc->ScrTexture]));

									HideEntity(CoffinCam->room->obj);
									HideEntity(CoffinCam->Cam);
									ShowEntity(Camera);
								}
							}
						}
						sc->State = 0.0f;
					}

					if ((sc->CoffinEffect == 1 || sc->CoffinEffect == 3) && !Wearing714 && WearingHazmat < 3 && WearingGasMask < 3) {
						if (sc->InSight) {
							int pvt = CreatePivot();
							PositionEntity(pvt, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
							PointEntity(pvt, sc->ScrObj);

							RotateEntity(Collider, EntityPitch(Collider), CurveAngle(EntityYaw(pvt), EntityYaw(Collider), Min(Max(15000.0f / -Sanity, 20.0f), 200.0f)), 0.0f);

							TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
							user_camera_pitch = CurveAngle(EntityPitch(pvt), user_camera_pitch + 90.0f, Min(Max(15000.0f / -Sanity, 20.0f), 200.0f));
							user_camera_pitch -= 90.0f;

							FreeEntity(pvt);
							if ((sc->CoffinEffect == 1 || sc->CoffinEffect == 3) && !Wearing714) {
								if (Sanity < -800.0f) {
									if (Rand(3) == 1) EntityTexture(sc->ScrOverlay, MonitorTexture);
									if (Rand(6) < 5) {
										EntityTexture(sc->ScrOverlay, GorePics(Rand(0, 5)));
										if (sc->PlayerState == 1) PlaySound_Strict(HorrorSFX(1));
										sc->PlayerState = 2;
										if (sc->soundCHN == 0) {
											sc->soundCHN = PlaySound_Strict(HorrorSFX(4));
										} else {
											if (!ChannelPlaying(sc->soundCHN)) sc->soundCHN = PlaySound_Strict(HorrorSFX(4));
										}
										if ((sc->CoffinEffect == 3) & (Rand(200) == 1)) {
											sc->CoffinEffect = 2;
											sc->PlayerState = Rand(10000, 20000);
										}
									}
									BlurTimer = 1000.0f;
									if (bbEq(VomitTimer, 0.0f)) {
										VomitTimer = 1.0f;
									}
								} else if (Sanity < -500.0f) {
									if (Rand(7) == 1) EntityTexture(sc->ScrOverlay, MonitorTexture);
									if (Rand(50) == 1) {
										EntityTexture(sc->ScrOverlay, GorePics(Rand(0, 5)));
										if (sc->PlayerState == 0) PlaySound_Strict(HorrorSFX(0));
										sc->PlayerState = bbInt(Max(float(sc->PlayerState), 1.0f));
										if ((sc->CoffinEffect == 3) & (Rand(100) == 1)) {
											sc->CoffinEffect = 2;
											sc->PlayerState = Rand(10000, 20000);
										}
									}
								} else {
									EntityTexture(sc->ScrOverlay, MonitorTexture);
								}
							}
						}
					} else {
						if (sc->InSight) {
							if (Wearing714 || WearingHazmat == 3 || WearingGasMask == 3) {
								EntityTexture(sc->ScrOverlay, MonitorTexture);
							}
						}
					}

					if (sc->InSight & int(sc->CoffinEffect == 0) || sc->CoffinEffect == 2) {
						if (sc->PlayerState == 0) {
							sc->PlayerState = Rand(60000, 65000);
						}

						if (Rand(500) == 1) {
							EntityTexture(sc->ScrOverlay, OldAiPics(0));
						}

						if (MilliSecs2() % sc->PlayerState >= Rand(600)) {
							EntityTexture(sc->ScrOverlay, MonitorTexture);
						} else {
							if (sc->soundCHN == 0) {
								sc->soundCHN = PlaySound_Strict(LoadTempSound("SFX\\SCP\\079\\Broadcast" + bbStr(Rand(1, 3)) + ".ogg"));
								if (sc->CoffinEffect == 2) {
									sc->CoffinEffect = 3;
									sc->PlayerState = 0;
								}
							} else if (!ChannelPlaying(sc->soundCHN)) {
								sc->soundCHN = PlaySound_Strict(LoadTempSound("SFX\\SCP\\079\\Broadcast" + bbStr(Rand(1, 3)) + ".ogg"));
								if (sc->CoffinEffect == 2) {
									sc->CoffinEffect = 3;
									sc->PlayerState = 0;
								}
							}
							EntityTexture(sc->ScrOverlay, OldAiPics(0));
						}

					}

				} // if screen=true

				if (!sc->InSight) sc->soundCHN = LoopSound2(CameraSFX, sc->soundCHN, Camera, sc->CameraObj, 4.0f);
			} else {
				// If SelectedMonitor=sc Then SelectedMonitor=Null
			}

			if (sc != nullptr) {
				if (sc->room != nullptr) {
					CatchErrors("UpdateSecurityCameras (" + sc->room->RoomTemplate->Name + ")");
				} else {
					CatchErrors("UpdateSecurityCameras (screen has no room)");
				}
			} else {
				CatchErrors("UpdateSecurityCameras (screen doesn't exist anymore)");
			}
		}
	}

	Cls();

}

void UpdateMonitorSaving() {
	bbRef<SecurityCams> sc;
	int close = 0;

	if (SelectedDifficulty->saveType != SAVEONSCREENS) return;

	for (sc = bbFirst<SecurityCams>(); sc != nullptr; sc = bbAfter(sc)) {
		if (sc->AllowSaving & sc->Screen) {
			close = 0;
			if (sc->room->dist < 6.0f || PlayerRoom == sc->room) {
				close = 1;
			}

			if (close & int(GrabbedEntity == 0) & int(ClosestButton == 0)) {
				if (EntityInView(sc->ScrObj, Camera) & int(EntityDistance(sc->ScrObj, Camera) < 1.0f)) {
					if (EntityVisible(sc->ScrObj, Camera)) {
						DrawHandIcon = 1;
						if (MouseHit1) SelectedMonitor = sc;
					} else {
						if (SelectedMonitor == sc) SelectedMonitor = nullptr;
					}
				} else {
					if (SelectedMonitor == sc) SelectedMonitor = nullptr;
				}

				if (SelectedMonitor == sc) {
					if (sc->InSight) {
						int pvt = CreatePivot();
						PositionEntity(pvt, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
						PointEntity(pvt, sc->ScrObj);
						RotateEntity(Collider, EntityPitch(Collider), CurveAngle(EntityYaw(pvt), EntityYaw(Collider), Min(Max(15000.0f / -Sanity, 20.0f), 200.0f)), 0.0f);
						TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
						user_camera_pitch = CurveAngle(EntityPitch(pvt), user_camera_pitch + 90.0f, Min(Max(15000.0f / -Sanity, 20.0f), 200.0f));
						user_camera_pitch -= 90.0f;
						FreeEntity(pvt);
					}
				}
			} else {
				if (SelectedMonitor == sc) SelectedMonitor = nullptr;
			}
		}
	}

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

void UpdateButton(int obj) {
	float dist = EntityDistance(Collider, obj); // entityDistance(collider, d\buttons[i])
	if (dist < 0.8f) {
		int temp = CreatePivot();
		PositionEntity(temp, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
		PointEntity(temp, obj);

		if (EntityPick(temp, 0.65f) == obj) {
			if (ClosestButton == 0) {
				ClosestButton = obj;
			} else {
				if (dist < EntityDistance(Collider, ClosestButton)) ClosestButton = obj;
			}
		}

		FreeEntity(temp);
	}

}

float UpdateElevators(float State, bbRef<Doors> door1, bbRef<Doors> door2, int room1, int room2, bbRef<Events> event, int ignorerotation) {
	float x = 0.0f, z = 0.0f;
	int sound = 0;
	float dist = 0.0f, dir = 0.0f;
	bbRef<NPCs> n;
	bbRef<Items> it;

	door1->IsElevatorDoor = 1;
	door2->IsElevatorDoor = 1;
	if (door1->open == 1 && door2->open == 0 && bbEq(door1->openstate, 180.0f)) {
		State = -1.0f;
		door1->locked = 0;
		if (int(ClosestButton == door2->buttons[0] || ClosestButton == door2->buttons[1]) & MouseHit1) {
			UseDoor(door1, 0);
		}
	} else if (door2->open == 1 && door1->open == 0 && bbEq(door2->openstate, 180.0f)) {
		State = 1.0f;
		door2->locked = 0;
		if (int(ClosestButton == door1->buttons[0] || ClosestButton == door1->buttons[1]) & MouseHit1) {
			UseDoor(door2, 0);
		}
	} else if (bbAbs(door1->openstate - door2->openstate) < 0.2f) {
		door1->IsElevatorDoor = 2;
		door2->IsElevatorDoor = 2;
	}

	door1->locked = 1;
	door2->locked = 1;
	if (door1->open) {
		door1->IsElevatorDoor = 3;
		if (bbAbs(EntityX(Collider) - EntityX(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
			if (bbAbs(EntityZ(Collider) - EntityZ(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
				if (bbAbs(EntityY(Collider) - EntityY(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
					door1->locked = 0;
					door1->IsElevatorDoor = 1;
				}
			}
		}
	}
	if (door2->open) {
		door2->IsElevatorDoor = 3;
		if (bbAbs(EntityX(Collider) - EntityX(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
			if (bbAbs(EntityZ(Collider) - EntityZ(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
				if (bbAbs(EntityY(Collider) - EntityY(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
					door2->locked = 0;
					door2->IsElevatorDoor = 1;
				}
			}
		}
	}

	int inside = 0;

	if (door1->open == 0 && door2->open == 0) {
		door1->locked = 1;
		door2->locked = 1;
		if (bbEq(door1->openstate, 0.0f) && bbEq(door2->openstate, 0.0f)) {
			if (State < 0.0f) {
				State -= FPSfactor;
				if (bbAbs(EntityX(Collider) - EntityX(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
					if (bbAbs(EntityZ(Collider) - EntityZ(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
						if (bbAbs(EntityY(Collider) - EntityY(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
							inside = 1;

							if (event->SoundCHN == 0) {
								event->SoundCHN = PlaySound_Strict(ElevatorMoveSFX);
							} else {
								if (!ChannelPlaying(event->SoundCHN)) event->SoundCHN = PlaySound_Strict(ElevatorMoveSFX);
							}

							CameraShake = Sin(bbAbs(State) / 3.0f) * 0.3f;
						}
					}
				}

				if (State < -500.0f) {
					door1->locked = 1;
					door2->locked = 0;
					State = 0.0f;

					if (inside) {
						if (!ignorerotation) {
							dist = Distance(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(room1, 1), EntityZ(room1, 1));
							dir = point_direction(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(room1, 1), EntityZ(room1, 1));
							dir = dir + EntityYaw(room2, 1) - EntityYaw(room1, 1);
							dir = WrapAngle(dir);
							x = Max(Min(Cos(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
							z = Max(Min(Sin(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
							RotateEntity(Collider, EntityPitch(Collider, 1), EntityYaw(room2, 1) + angleDist(EntityYaw(Collider, 1), EntityYaw(room1, 1)), EntityRoll(Collider, 1), 1);
						} else {
							x = Max(Min(EntityX(Collider) - EntityX(room1, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
							z = Max(Min(EntityZ(Collider) - EntityZ(room1, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
						}

						TeleportEntity(Collider, EntityX(room2, 1) + x, 0.1f * FPSfactor + EntityY(room2, 1) + (EntityY(Collider) - EntityY(room1, 1)), EntityZ(room2, 1) + z, 0.3f, 1);
						UpdateDoorsTimer = 0.0f;
						DropSpeed = 0.0f;
						UpdateDoors();
						UpdateRooms();

						sound = Rand(0, 2);
						door2->SoundCHN = PlaySound_Strict(OpenDoorSFX(3, sound));
					}

					for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
						if (bbAbs(EntityX(n->Collider) - EntityX(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
							if (bbAbs(EntityZ(n->Collider) - EntityZ(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
								if (bbAbs(EntityY(n->Collider) - EntityY(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
									if (!ignorerotation) {
										dist = Distance(EntityX(n->Collider, 1), EntityZ(n->Collider, 1), EntityX(room1, 1), EntityZ(room1, 1));
										dir = point_direction(EntityX(n->Collider, 1), EntityZ(n->Collider, 1), EntityX(room1, 1), EntityZ(room1, 1));
										dir = dir + EntityYaw(room2, 1) - EntityYaw(room1, 1);
										dir = WrapAngle(dir);
										x = Max(Min(Cos(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										z = Max(Min(Sin(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										RotateEntity(n->Collider, EntityPitch(n->Collider, 1), EntityYaw(room2, 1) + angleDist(EntityYaw(n->Collider, 1), EntityYaw(room1, 1)), EntityRoll(n->Collider, 1), 1);
									} else {
										x = Max(Min(EntityX(n->Collider) - EntityX(room1, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										z = Max(Min(EntityZ(n->Collider) - EntityZ(room1, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
									}

									TeleportEntity(n->Collider, EntityX(room2, 1) + x, 0.1f * FPSfactor + EntityY(room2, 1) + (EntityY(n->Collider) - EntityY(room1, 1)), EntityZ(room2, 1) + z, n->CollRadius, 1);
									if (n == Curr173) {
										Curr173->IdleTimer = 10.0f;
									}
								}
							}
						}
					}
					for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
						if (bbAbs(EntityX(it->collider) - EntityX(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
							if (bbAbs(EntityZ(it->collider) - EntityZ(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
								if (bbAbs(EntityY(it->collider) - EntityY(room1, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
									if (!ignorerotation) {
										dist = Distance(EntityX(it->collider, 1), EntityZ(it->collider, 1), EntityX(room1, 1), EntityZ(room1, 1));
										dir = point_direction(EntityX(it->collider, 1), EntityZ(it->collider, 1), EntityX(room1, 1), EntityZ(room1, 1));
										dir = dir + EntityYaw(room2, 1) - EntityYaw(room1, 1);
										dir = WrapAngle(dir);
										x = Max(Min(Cos(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										z = Max(Min(Sin(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										RotateEntity(it->collider, EntityPitch(it->collider, 1), EntityYaw(room2, 1) + angleDist(EntityYaw(it->collider, 1), EntityYaw(room1, 1)), EntityRoll(it->collider, 1), 1);
									} else {
										x = Max(Min(EntityX(it->collider) - EntityX(room1, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										z = Max(Min(EntityZ(it->collider) - EntityZ(room1, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
									}

									TeleportEntity(it->collider, EntityX(room2, 1) + x, 0.1f * FPSfactor + EntityY(room2, 1) + (EntityY(it->collider) - EntityY(room1, 1)), EntityZ(room2, 1) + z, 0.01f, 1);
								}
							}
						}
					}

					UseDoor(door2, 0, !inside);
					door1->open = 0;

					PlaySound2(ElevatorBeepSFX, Camera, room1, 4.0f);
				}
			} else {
				State += FPSfactor;
				if (bbAbs(EntityX(Collider) - EntityX(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
					if (bbAbs(EntityZ(Collider) - EntityZ(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
						if (bbAbs(EntityY(Collider) - EntityY(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
							inside = 1;

							if (event->SoundCHN == 0) {
								event->SoundCHN = PlaySound_Strict(ElevatorMoveSFX);
							} else {
								if (!ChannelPlaying(event->SoundCHN)) event->SoundCHN = PlaySound_Strict(ElevatorMoveSFX);
							}

							CameraShake = Sin(bbAbs(State) / 3.0f) * 0.3f;
						}
					}
				}

				if (State > 500.0f) {
					door1->locked = 0;
					door2->locked = 1;
					State = 0.0f;

					if (inside) {
						if (!ignorerotation) {
							dist = Distance(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(room2, 1), EntityZ(room2, 1));
							dir = point_direction(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(room2, 1), EntityZ(room2, 1));
							dir = dir + EntityYaw(room1, 1) - EntityYaw(room2, 1);
							x = Max(Min(Cos(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
							z = Max(Min(Sin(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
							RotateEntity(Collider, EntityPitch(Collider, 1), EntityYaw(room1, 1) + angleDist(EntityYaw(Collider, 1), EntityYaw(room2, 1)), EntityRoll(Collider, 1), 1);
						} else {
							x = Max(Min(EntityX(Collider) - EntityX(room2, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
							z = Max(Min(EntityZ(Collider) - EntityZ(room2, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
						}

						TeleportEntity(Collider, EntityX(room1, 1) + x, 0.1f * FPSfactor + EntityY(room1, 1) + (EntityY(Collider) - EntityY(room2, 1)), EntityZ(room1, 1) + z, 0.3f, 1);
						UpdateDoorsTimer = 0.0f;
						DropSpeed = 0.0f;
						UpdateDoors();
						UpdateRooms();

						sound = Rand(0, 2);
						door1->SoundCHN = PlaySound_Strict(OpenDoorSFX(3, sound));
					}

					for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
						if (bbAbs(EntityX(n->Collider) - EntityX(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
							if (bbAbs(EntityZ(n->Collider) - EntityZ(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
								if (bbAbs(EntityY(n->Collider) - EntityY(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
									if (!ignorerotation) {
										dist = Distance(EntityX(n->Collider, 1), EntityZ(n->Collider, 1), EntityX(room2, 1), EntityZ(room2, 1));
										dir = point_direction(EntityX(n->Collider, 1), EntityZ(n->Collider, 1), EntityX(room2, 1), EntityZ(room2, 1));
										dir = dir + EntityYaw(room1, 1) - EntityYaw(room2, 1);
										x = Max(Min(Cos(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										z = Max(Min(Sin(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										RotateEntity(n->Collider, EntityPitch(n->Collider, 1), EntityYaw(room1, 1) + angleDist(EntityYaw(n->Collider, 1), EntityYaw(room2, 1)), EntityRoll(n->Collider, 1), 1);
									} else {
										x = Max(Min(EntityX(n->Collider) - EntityX(room2, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										z = Max(Min(EntityZ(n->Collider) - EntityZ(room2, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
									}

									TeleportEntity(n->Collider, EntityX(room1, 1) + x, 0.1f * FPSfactor + EntityY(room1, 1) + (EntityY(n->Collider) - EntityY(room2, 1)), EntityZ(room1, 1) + z, n->CollRadius, 1);
									if (n == Curr173) {
										Curr173->IdleTimer = 10.0f;
									}
								}
							}
						}
					}
					for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
						if (bbAbs(EntityX(it->collider) - EntityX(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
							if (bbAbs(EntityZ(it->collider) - EntityZ(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
								if (bbAbs(EntityY(it->collider) - EntityY(room2, 1)) < 280.0f * RoomScale + 0.015f * FPSfactor) {
									if (!ignorerotation) {
										dist = Distance(EntityX(it->collider, 1), EntityZ(it->collider, 1), EntityX(room2, 1), EntityZ(room2, 1));
										dir = point_direction(EntityX(it->collider, 1), EntityZ(it->collider, 1), EntityX(room2, 1), EntityZ(room2, 1));
										dir = dir + EntityYaw(room1, 1) - EntityYaw(room2, 1);
										x = Max(Min(Cos(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										z = Max(Min(Sin(dir) * dist, 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										RotateEntity(it->collider, EntityPitch(it->collider, 1), EntityYaw(room1, 1) + angleDist(EntityYaw(it->collider, 1), EntityYaw(room2, 1)), EntityRoll(it->collider, 1), 1);
									} else {
										x = Max(Min(EntityX(it->collider) - EntityX(room2, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
										z = Max(Min(EntityZ(it->collider) - EntityZ(room2, 1), 280.0f * RoomScale - 0.22f), -280.0f * RoomScale + 0.22f);
									}

									TeleportEntity(it->collider, EntityX(room1, 1) + x, 0.1f * FPSfactor + EntityY(room1, 1) + (EntityY(it->collider) - EntityY(room2, 1)), EntityZ(room1, 1) + z, 0.01f, 1);
								}
							}
						}
					}

					UseDoor(door1, 0, !inside);
					door2->open = 0;

					PlaySound2(ElevatorBeepSFX, Camera, room2, 4.0f);
				}

			}
		}
	}

	return State;

}

int CreatePropObj(std::string file) {
	bbRef<Props> p;
	for (p = bbFirst<Props>(); p != nullptr; p = bbAfter(p)) {
		if (p->file == file) {
			return CopyEntity(p->obj);
		}
	}

	p = bbNew<Props>();
	p->file = file;
	p->obj = LoadMesh(file);
	return p->obj;
}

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

float UpdateRoomLightsTimer;

void UpdateRoomLights(int cam) {
	bbRef<Rooms> r;
	int i = 0;
	float random = 0.0f, alpha = 0.0f, dist = 0.0f;

	for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
		if (r->dist < HideDistance * 0.7f || r == PlayerRoom) {
			for (i = 0; i <= r->MaxLights; i++) {
				if (r->Lights[i] != 0) {
					if (EnableRoomLights & int(SecondaryLightOn > 0.5f) & int(cam == Camera)) {
						EntityOrder(r->LightSprites2[i], -1);
						if (bbEq(UpdateRoomLightsTimer, 0.0f)) {
							ShowEntity(r->LightSprites[i]);

							if (EntityDistance(cam, r->Lights[i]) < 8.5f) {
								if (r->LightHidden[i]) {
									ShowEntity(r->Lights[i]);
									r->LightHidden[i] = 0;
								}
							} else {
								if (!r->LightHidden[i]) {
									HideEntity(r->Lights[i]);
									r->LightHidden[i] = 1;
								}
							}

							if (EntityDistance(cam, r->LightSprites2[i]) < 8.5f || r->RoomTemplate->UseLightCones) {
								if (EntityVisible(cam, r->LightSpritesPivot[i]) || r->RoomTemplate->UseLightCones) {
									if (r->LightSpriteHidden[i]) {
										ShowEntity(r->LightSprites2[i]);
										r->LightSpriteHidden[i] = 0;
									}
									if (PlayerRoom->RoomTemplate->Name == "173") {
										random = Rnd(0.38f, 0.42f);
									} else {
										if (r->LightFlicker[i] < 5) {
											random = Rnd(0.38f, 0.42f);
										} else if (r->LightFlicker[i] > 4 && r->LightFlicker[i] < 10) {
											random = Rnd(0.35f, 0.45f);
										} else {
											random = Rnd(0.3f, 0.5f);
										}
									}
									ScaleSprite(r->LightSprites2[i], random, random);

									dist = (EntityDistance(cam, r->LightSpritesPivot[i]) + 0.5f) / 7.5f;
									dist = Max(Min(dist, 1.0f), 0.0f);
									alpha = Inverse(dist);

									if (alpha > 0.0f) {
										EntityAlpha(r->LightSprites2[i], Max(float(3 * (Brightness / 255)) * (r->LightIntensity[i] / 2.0f), 1.0f) * alpha);
									} else {
										// Instead of rendering the sprite invisible, just hiding it if the player is far away from it
										if (!r->LightSpriteHidden[i]) {
											HideEntity(r->LightSprites2[i]);
											r->LightSpriteHidden[i] = 1;
										}
									}

									if (r->RoomTemplate->UseLightCones) {
										if ((EntityDistance(cam, r->LightSprites2[i]) >= 8.5f) | !EntityVisible(cam, r->LightSpritesPivot[i])) {
											HideEntity(r->LightSprites2[i]);
											r->LightSpriteHidden[i] = 1;
										}
									}
								} else {
									if (!r->LightSpriteHidden[i]) {
										HideEntity(r->LightSprites2[i]);
										r->LightSpriteHidden[i] = 1;
									}
								}
							} else {
								if (!r->LightSpriteHidden[i]) {
									HideEntity(r->LightSprites2[i]);
									r->LightSpriteHidden[i] = 1;
									if (r->LightCone[i] != 0) HideEntity(r->LightCone[i]);
									if (r->LightConeSpark[i] != 0) HideEntity(r->LightConeSpark[i]);
								}
							}

							if (r->LightCone[i] != 0) ShowEntity(r->LightCone[i]);

							if (r->LightConeSpark[i] != 0) {
								if (r->LightConeSparkTimer[i] > 0.0f && r->LightConeSparkTimer[i] < 10.0f) {
									ShowEntity(r->LightConeSpark[i]);
									r->LightConeSparkTimer[i] += FPSfactor;
								} else {
									HideEntity(r->LightConeSpark[i]);
									r->LightConeSparkTimer[i] = 0.0f;
								}
							}

							if (r->LightCone[i] != 0) {
								ScaleEntity(r->LightCone[i], 0.005f + Max((-0.4f + random) * 0.025f, 0.0f), 0.005f + Max((-0.4f + random) * 0.025f, 0.0f), 0.005f + Max((-0.4f + random) * 0.025f, 0.0f));
								if (r->LightFlicker[i] > 4) {
									if (Rand(400) == 1) {
										SetEmitter(r->LightSpritesPivot[i], ParticleEffect[0]);
										PlaySound2(IntroSFX(Rand(10, 12)), cam, r->LightSpritesPivot[i]);
										ShowEntity(r->LightConeSpark[i]);
										r->LightConeSparkTimer[i] = FPSfactor;
									}
								}
							}
						} else {
							if (EntityDistance(cam, r->LightSprites2[i]) < 8.5f || r->RoomTemplate->UseLightCones) {
								if (PlayerRoom->RoomTemplate->Name == "173") {
									random = Rnd(0.38f, 0.42f);
								} else {
									if (r->LightFlicker[i] < 5) {
										random = Rnd(0.38f, 0.42f);
									} else if (r->LightFlicker[i] > 4 && r->LightFlicker[i] < 10) {
										random = Rnd(0.35f, 0.45f);
									} else {
										random = Rnd(0.3f, 0.5f);
									}
								}

								if (!r->LightSpriteHidden[i]) {
									ScaleSprite(r->LightSprites2[i], random, random);
								}
							}

							if (r->LightCone[i] != 0) {
								ScaleEntity(r->LightCone[i], 0.005f + Max((-0.4f + random) * 0.025f, 0.0f), 0.005f + Max((-0.4f + random) * 0.025f, 0.0f), 0.005f + Max((-0.4f + random) * 0.025f, 0.0f));
							}

							if (r->LightConeSpark[i] != 0) {
								if (r->LightConeSparkTimer[i] > 0.0f && r->LightConeSparkTimer[i] < 10.0f) {
									ShowEntity(r->LightConeSpark[i]);
									r->LightConeSparkTimer[i] += FPSfactor;
								} else {
									HideEntity(r->LightConeSpark[i]);
									r->LightConeSparkTimer[i] = 0.0f;
								}
							}
						}
						UpdateRoomLightsTimer += FPSfactor;
						if (UpdateRoomLightsTimer >= 8.0f) {
							UpdateRoomLightsTimer = 0.0f;
						}
					} else if (cam == Camera) {
						if (SecondaryLightOn <= 0.5f) {
							HideEntity(r->LightSprites[i]);
						} else {
							ShowEntity(r->LightSprites[i]);
						}

						if (!r->LightHidden[i]) {
							HideEntity(r->Lights[i]);
							r->LightHidden[i] = 1;
						}
						if (!r->LightSpriteHidden[i]) {
							HideEntity(r->LightSprites2[i]);
							r->LightSpriteHidden[i] = 1;
						}
						if (r->LightCone[i] != 0) HideEntity(r->LightCone[i]);
						if (r->LightConeSpark[i] != 0) HideEntity(r->LightConeSpark[i]);
					} else {
						// This will make the lightsprites not glitch through the wall when they are rendered by the cameras
						EntityOrder(r->LightSprites2[i], 0);
					}
				}
			}
		}
	}

}

void UpdateCheckpointMonitors(int numb) {
	std::string name;
	int i = 0, sf = 0, b = 0, t1 = 0;
	int entity = 0;

	if (numb == 0) {
		entity = Monitor2;
		UpdateCheckpoint1 = 1;
	} else {
		entity = Monitor3;
		UpdateCheckpoint2 = 1;
	}

	for (i = 2; i <= CountSurfaces(entity); i++) {
		sf = GetSurface(entity, i);
		b = GetSurfaceBrush(sf);
		if (b != 0) {
			t1 = GetBrushTexture(b, 0);
			if (t1 != 0) {
				name = StripPath(TextureName(t1));
				if (Lower(name) != "monitortexture.jpg") {
					if (numb == 0) {
						if (MonitorTimer < 50.0f) {
							BrushTexture(b, MonitorTexture2, 0, 0);
						} else {
							BrushTexture(b, MonitorTexture4, 0, 0);
						}
					} else {
						if (MonitorTimer2 < 50.0f) {
							BrushTexture(b, MonitorTexture2, 0, 0);
						} else {
							BrushTexture(b, MonitorTexture3, 0, 0);
						}
					}
					PaintSurface(sf, b);
				}
				if (name != "") FreeTexture(t1);
			}
			FreeBrush(b);
		}
	}

}

void TurnCheckpointMonitorsOff(int numb) {
	std::string name;
	int i = 0, sf = 0, b = 0, t1 = 0;
	int entity = 0;

	if (numb == 0) {
		entity = Monitor2;
		UpdateCheckpoint1 = 0;
		MonitorTimer = 0.0f;
	} else {
		entity = Monitor3;
		UpdateCheckpoint2 = 0;
		MonitorTimer2 = 0.0f;
	}

	for (i = 2; i <= CountSurfaces(entity); i++) {
		sf = GetSurface(entity, i);
		b = GetSurfaceBrush(sf);
		if (b != 0) {
			t1 = GetBrushTexture(b, 0);
			if (t1 != 0) {
				name = StripPath(TextureName(t1));
				if (Lower(name) != "monitortexture.jpg") {
					BrushTexture(b, MonitorTextureOff, 0, 0);
					PaintSurface(sf, b);
				}
				if (name != "") FreeTexture(t1);
			}
			FreeBrush(b);
		}
	}

}

void TimeCheckpointMonitors() {
	if (UpdateCheckpoint1) {
		if (MonitorTimer < 100.0f) {
			MonitorTimer = Min(MonitorTimer + FPSfactor, 100.0f);
		} else {
			MonitorTimer = 0.0f;
		}
	}
	if (UpdateCheckpoint2) {
		if (MonitorTimer2 < 100.0f) {
			MonitorTimer2 = Min(MonitorTimer2 + FPSfactor, 100.0f);
		} else {
			MonitorTimer2 = 0.0f;
		}
	}

}

void AmbientLightRooms(int value) {
	int mesh = 0, surf = 0, brush = 0, tex0 = 0;

	if (value == AmbientLightRoomVal) return;
	AmbientLightRoomVal = value;

	int oldbuffer = BackBuffer(); // probably shouldn't make assumptions here but who cares, why wouldn't it use the backbuffer ;GetBuffer()

	SetBuffer(TextureBuffer(AmbientLightRoomTex));

	ClsColor(value, value, value);
	Cls();
	ClsColor(0, 0, 0);

	SetBuffer(oldbuffer);
}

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

bbRef<ElevatorObj> AssignElevatorObj(int obj, bbRef<Doors> door, int in_facility) {
	bbRef<ElevatorObj> eo = bbNew<ElevatorObj>();

	eo->obj = obj;
	eo->door = door;
	eo->InFacility = in_facility;

	return eo;
}

void DeleteElevatorObjects() {
	bbDeleteEach<ElevatorObj>();

}

int ValidRoom2slCamRoom(bbRef<Rooms> r) {
	if (r == nullptr) {
		return 0;
	}

	std::string RN = r->RoomTemplate->Name;

	if (RN == "room2closets") return 1;
	if (RN == "room1archive") return 1;
	if (RN == "room3z3") return 1;
	if (RN == "room1lifts") return 1;
	if (RN == "checkpoint1") return 1;
	if (RN == "room2nuke") return 1;
	if (RN == "008") return 1;
	if (RN == "room1162") return 1;
	if (RN == "room966") return 1;
	if (RN == "room2ccont") return 1;

	return 0;

}

void FindAndDeleteFakeMonitor(bbRef<Rooms> r, float x, float y, float z, int Amount) {
	int i = 0;

	for (i = 0; i <= Amount; i++) {
		if (r->Objects[i] != 0) {
			if (bbEq(EntityX(r->Objects[i], 1), x)) {
				if (bbEq(EntityY(r->Objects[i], 1), y)) {
					if (bbEq(EntityZ(r->Objects[i], 1), z)) {
						FreeEntity(r->Objects[i]);
						r->Objects[i] = 0;
						DebugLog("Deleted Fake Monitor: " + bbStr(i));
						break;
					}
				}
			}
		}
	}

}

void AddLightCones(bbRef<Rooms> room) {
	int i = 0;

	for (i = 0; i <= MaxRoomLights - 1; i++) {
		if (room->Lights[i] != 0) {
			room->LightCone[i] = CopyEntity(LightConeModel);
			ScaleEntity(room->LightCone[i], 0.01f, 0.01f, 0.01f);
			EntityColor(room->LightCone[i], room->LightR[i], room->LightG[i], room->LightB[i]);
			EntityAlpha(room->LightCone[i], 0.15f);
			EntityBlend(room->LightCone[i], 3);
			PositionEntity(room->LightCone[i], EntityX(room->LightSpritesPivot[i], 1), EntityY(room->LightSpritesPivot[i], 1), EntityZ(room->LightSpritesPivot[i], 1), 1);
			EntityParent(room->LightCone[i], room->LightSpritesPivot[i]);

			if (room->LightFlicker[i] > 4) {
				room->LightConeSpark[i] = CreateSprite();
				ScaleSprite(room->LightConeSpark[i], 1.0f, 1.0f);
				EntityTexture(room->LightConeSpark[i], ParticleTextures(8));
				SpriteViewMode(room->LightConeSpark[i], 2);
				EntityFX(room->LightConeSpark[i], 1);
				RotateEntity(room->LightConeSpark[i], -90.0f, 0.0f, 0.0f);
				EntityBlend(room->LightConeSpark[i], 3);
				EntityAlpha(room->LightConeSpark[i], 1.0f);
				PositionEntity(room->LightConeSpark[i], EntityX(room->LightSpritesPivot[i], 1), EntityY(room->LightSpritesPivot[i], 1) + 0.05f, EntityZ(room->LightSpritesPivot[i], 1), 1);
				EntityParent(room->LightConeSpark[i], room->LightSpritesPivot[i]);
			}
		}
	}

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

// ~IDEal Editor Parameters:
// ~F#2#A#35#102#111#118#11F#126#13F#147#14F#2F4#304#315#33D#34B#35B#360#36B#413
// ~F#51E#53F#563#57F#58A#5C6#5D6#5FF#63B#643#658#6A7#6B1#136A#13EC#13F8#143D#1448#1459#145E
// ~F#146D#1484#1505#150E#15D0#15ED#15F4#15FA#1608#162B#1650#1683#17CA#1803#1818#190C#19E1#19E6#19F6#1CA3
// ~F#1CC2#1CC9#1D2A#1DA6#1DD1#1DF2#1E05#1E1C#1E2F#1E36#1E6A#1E75#1E9D#1EFA#1F06#1F11#1F17#1F21#1F27#1F3D
// ~F#1F51#1F6F
// ~B#1230
// ~C#Blitz3D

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
