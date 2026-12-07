#include "game.h"

void FillRoom(bbRef<Room> r) {
	Game &g = game();
	FillScratch s;
	bbRef<Emitter> &em = s.em;
	int &Glasstex = s.Glasstex;
	int &n = s.n;
	int &temp = s.temp;
	int &tex = s.tex;
	int &chance_ = s.chance_;
	int &temp3 = s.temp3;
	int &msh = s.msh;
	int &tempint = s.tempint;
	int &sf = s.sf;
	int &b = s.b;
	int &t = s.t;
	int &terrain = s.terrain;
	int &entity = s.entity;
	int newlt = 0;
	float &x = s.x;
	float &z = s.z;
	float &dz = s.dz;
	float &y = s.y;
	float &angle = s.angle;
	float &scale = s.scale;
	bbRef<WayPoint> &w = s.w;
	bbRef<WayPoint> &w2 = s.w2;
	std::string &tempstr = s.tempstr;
	std::string &tempstr2 = s.tempstr2;
	std::string &texname = s.texname;
	bbRef<LightTemplate> lt;
	bbRef<TempScreen> ts;
	bbRef<TempWayPoint> tw;
	CatchErrors("Uncaught (FillRoom)");
	bbRef<Door> &d = s.d;
	bbRef<Door> &d2 = s.d2;
	bbRef<SecurityCam> &sc = s.sc;
	bbRef<Decal> &de = s.de;
	bbRef<Room> &r2 = s.r2;
	bbRef<SecurityCam> sc2;
	bbRef<Item> &it = s.it;
	int &i = s.i;
	int &xtemp = s.xtemp;
	int &ytemp = s.ytemp;
	int &ztemp = s.ztemp;

	int t1 = 0; // , Bump

	if (core::coverage::on() && core::get(r) && core::get(r->roomTemplate)) core::coverage::hit("room", r->roomTemplate->Name);
	do { // flat else-if chain
		if (const RoomType *type = g.reg.rooms.find(r->roomTemplate->Name); type != nullptr && type->fill) {
			type->fill(r, g, s);
			break;
		}
		if (r->roomTemplate->Name == "endroom") {
			r->RoomDoors[0] = CreateDoor(r->zone, r->x, 0.0f, r->z + 1136.0f * RoomScale, 0.0f, r, 0, 1, 6);
			r->RoomDoors[0]->AutoClose = 0;
			r->RoomDoors[0]->open = 0;
			FreeEntity(r->RoomDoors[0]->buttons[0]);
			r->RoomDoors[0]->buttons[0] = 0;
			FreeEntity(r->RoomDoors[0]->buttons[1]);
			r->RoomDoors[0]->buttons[1] = 0;
			break;
		}
		if (r->roomTemplate->Name == "endroomc") {
			d = CreateDoor(r->zone, r->x + 1024.0f * RoomScale, 0.0f, r->z, 0.0f, r, 0, 2, 0, "");
			d->open = 0;
			d->AutoClose = 0;
			d->locked = 1;
			break;
		}
		if (r->roomTemplate->Name == "coffin") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2tesla" || r->roomTemplate->Name == "room2tesla_lcz" || r->roomTemplate->Name == "room2tesla_hcz") {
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

			for (r2 = bbFirst<Room>(); r2 != nullptr; r2 = bbAfter(r2)) {
				if (r2 != r) {
					if (r2->roomTemplate->Name == "room2tesla" || r2->roomTemplate->Name == "room2tesla_lcz" || r2->roomTemplate->Name == "room2tesla_hcz") {
						r->Objects[7] = CopyEntity(r2->Objects[7], r->obj); // don't load the mesh again
						break;
					}
				}
			}
			if (r->Objects[7] == 0) r->Objects[7] = LoadMesh_Strict("GFX\\map\\room2tesla_caution.b3d", r->obj);
			break;
		}
		if (r->roomTemplate->Name == "173") {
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
			break;
		}
		if (r->roomTemplate->Name == "room106") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2test1074") {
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
			break;
		}
		if (r->roomTemplate->Name == "pocketdimension") {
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
			break;
		}
		if (r->roomTemplate->Name == "room3z2") {
			for (r2 = bbFirst<Room>(); r2 != nullptr; r2 = bbAfter(r2)) {
				if (r2->roomTemplate->Name == r->roomTemplate->Name && r2 != r) {
					r->Objects[0] = CopyEntity(r2->Objects[0], r->obj);
					break;
				}
			}
			if (r->Objects[0] == 0) r->Objects[0] = LoadMesh_Strict("GFX\\map\\room3z2_hb.b3d", r->obj);
			EntityPickMode(r->Objects[0], 2);
			EntityType(r->Objects[0], HIT_MAP);
			EntityAlpha(r->Objects[0], 0.0f);
			break;
		}
		if (r->roomTemplate->Name == "room2cpit") {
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
			break;
		}
		if (r->roomTemplate->Name == "dimension1499") {
			r->Levers[1] = LoadMesh_Strict("GFX\\map\\dimension1499\\1499object0_cull.b3d", r->obj);
			EntityType(r->Levers[1], HIT_MAP);
			EntityAlpha(r->Levers[1], 0.0f);

			r->Levers[0] = CreatePivot();
			PositionEntity(r->Levers[0], r->x + 205.0f * RoomScale, r->y + 200.0f * RoomScale, r->z + 2287.0f * RoomScale);
			EntityParent(r->Levers[0], r->obj);
			break;
		}
	} while (0);

	for (lt = bbFirst<LightTemplate>(); lt != nullptr; lt = bbAfter(lt)) {
		if (lt->roomtemplate == r->roomTemplate) {
			newlt = AddLight(r, r->x + lt->x, r->y + lt->y, r->z + lt->z, lt->ltype, lt->range, lt->r, lt->g, lt->b);
			if (newlt != 0) {
				if (lt->ltype == 3) {
					LightConeAngles(newlt, float(lt->innerconeangle), lt->outerconeangle);
					RotateEntity(newlt, lt->pitch, lt->yaw, 0.0f);
				}
			}
		}
	}

	for (ts = bbFirst<TempScreen>(); ts != nullptr; ts = bbAfter(ts)) {
		if (ts->roomtemplate == r->roomTemplate) {
			CreateScreen(r->x + ts->x, r->y + ts->y, r->z + ts->z, ts->imgpath, r);
		}
	}

	for (tw = bbFirst<TempWayPoint>(); tw != nullptr; tw = bbAfter(tw)) {
		if (tw->roomtemplate == r->roomTemplate) {
			CreateWaypoint(r->x + tw->x, r->y + tw->y, r->z + tw->z, nullptr, r);
		}
	}

	if (r->roomTemplate->TempTriggerboxAmount > 0) {
		r->TriggerboxAmount = r->roomTemplate->TempTriggerboxAmount;
		for (i = 0; i <= r->TriggerboxAmount - 1; i++) {
			r->Triggerbox[i] = CopyEntity(r->roomTemplate->TempTriggerbox[i], r->obj);
			r->TriggerboxName[i] = r->roomTemplate->TempTriggerboxName[i];
			DebugLog("Triggerbox found: " + bbStr(i));
			DebugLog("Triggerbox " + bbStr(i) + " name: " + r->TriggerboxName[i]);
		}
	}

	for (i = 0; i <= MaxRoomEmitters - 1; i++) {
		if (r->roomTemplate->TempSoundEmitter[i] != 0) {
			r->SoundEmitterObj[i] = CreatePivot(r->obj);
			PositionEntity(r->SoundEmitterObj[i], r->x + r->roomTemplate->TempSoundEmitterX[i], r->y + r->roomTemplate->TempSoundEmitterY[i], r->z + r->roomTemplate->TempSoundEmitterZ[i], 1);
			EntityParent(r->SoundEmitterObj[i], r->obj);

			r->SoundEmitter[i] = r->roomTemplate->TempSoundEmitter[i];
			r->SoundEmitterRange[i] = r->roomTemplate->TempSoundEmitterRange[i];
		}
	}

	CatchErrors("FillRoom (" + r->roomTemplate->Name + ")");
}
