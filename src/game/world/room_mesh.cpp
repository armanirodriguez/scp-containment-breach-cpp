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
