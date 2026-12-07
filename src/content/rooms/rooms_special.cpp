#include "game.h"
#include "content/register_base.h"

// The fill hooks of the rooms of no one zone: the gates, the checkpoints between the zones, the rooms that several
// zones share (endroom, the tesla gates), the intro room 173, the dimensions, and endroomc and room2test1074, which
// Data/rooms.ini has no section for (docs/ARCHITECTURE.md 7.6). extract.py moves them here from FillRoom
// (world/fill_room.cpp) with the jobs in tools/refactor/jobs/M26 and M27. Each handler is the body of its branch,
// token for token.

static void fillGatea(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> d2;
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

	for (core::Ref<Room> r2 : core::each<Room>()) {
		if (r2->roomTemplate->Name == "exit1") {
			r->Objects[1] = r2->Objects[1];
			r->Objects[2] = r2->Objects[2];
		} else if (r2->roomTemplate->Name == "gateaentrance") {
			// ylempi hissi
			r->RoomDoors[1] = CreateDoor(0, r->x + 1544.0f * RoomScale, r->y, r->z - 64.0f * RoomScale, 90.0f, r, 0, 3);
			r->RoomDoors[1]->AutoClose = 0;
			r->RoomDoors[1]->open = 0;
			PositionEntity(r->RoomDoors[1]->buttons[0], r->x + 1584.0f * RoomScale, EntityY(r->RoomDoors[1]->buttons[0], 1), r->z + 80.0f * RoomScale, 1);
			PositionEntity(r->RoomDoors[1]->buttons[1], r->x + 1456.0f * RoomScale, EntityY(r->RoomDoors[1]->buttons[1], 1), r->z - 208.0f * RoomScale, 1);
			r2->Objects[1] = eng::CreatePivot();
			PositionEntity(r2->Objects[1], r->x + 1848.0f * RoomScale, r->y + 240.0f * RoomScale, r->z - 64.0f * RoomScale, 1);
			EntityParent(r2->Objects[1], r->obj);
		}
	}

	// 106:n spawnpoint
	r->Objects[3] = eng::CreatePivot();
	PositionEntity(r->Objects[3], r->x + 1216.0f * RoomScale, r->y, r->z + 2112.0f * RoomScale, 1);
	EntityParent(r->Objects[3], r->obj);

	// sillan loppup??
	r->Objects[4] = eng::CreatePivot();
	PositionEntity(r->Objects[4], r->x, r->y + 96.0f * RoomScale, r->z + 6400.0f * RoomScale, 1);
	EntityParent(r->Objects[4], r->obj);

	// vartiotorni 1
	r->Objects[5] = eng::CreatePivot();
	PositionEntity(r->Objects[5], r->x + 1784.0f * RoomScale, r->y + 2124.0f * RoomScale, r->z + 4512.0f * RoomScale, 1);
	EntityParent(r->Objects[5], r->obj);

	// vartiotorni 2
	r->Objects[6] = eng::CreatePivot();
	PositionEntity(r->Objects[6], r->x - 5048.0f * RoomScale, r->y + 1912.0f * RoomScale, r->z + 4656.0f * RoomScale, 1);
	EntityParent(r->Objects[6], r->obj);

	// sillan takareuna
	r->Objects[7] = eng::CreatePivot();
	PositionEntity(r->Objects[7], r->x + 1824.0f * RoomScale, r->y + 224.0f * RoomScale, r->z + 7056.0f * RoomScale, 1);
	EntityParent(r->Objects[7], r->obj);

	// sillan takareuna2
	r->Objects[8] = eng::CreatePivot();
	PositionEntity(r->Objects[8], r->x - 1824.0f * RoomScale, r->y + 224.0f * RoomScale, r->z + 7056.0f * RoomScale, 1);
	EntityParent(r->Objects[8], r->obj);

	// "valopyssy"
	r->Objects[9] = eng::CreatePivot();
	PositionEntity(r->Objects[9], r->x + 2624.0f * RoomScale, r->y + 992.0f * RoomScale, r->z + 6157.0f * RoomScale, 1);
	EntityParent(r->Objects[9], r->obj);
	// objects[10] = valopyssyn yl?osa

	// tunnelin loppu
	r->Objects[11] = eng::CreatePivot();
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
}

static void fillCheckpoint1(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<SecurityCam> sc;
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
}

static void fillCheckpoint2(bbRef<Room> &r, Game &g, FillScratch &s) {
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
}

static void fillEndroom(bbRef<Room> &r, Game &g, FillScratch &s) {
	r->RoomDoors[0] = CreateDoor(r->zone, r->x, 0.0f, r->z + 1136.0f * RoomScale, 0.0f, r, 0, 1, 6);
	r->RoomDoors[0]->AutoClose = 0;
	r->RoomDoors[0]->open = 0;
	FreeEntity(r->RoomDoors[0]->buttons[0]);
	r->RoomDoors[0]->buttons[0] = {};
	FreeEntity(r->RoomDoors[0]->buttons[1]);
	r->RoomDoors[0]->buttons[1] = {};
}

static void fillEndroomc(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> d;
	d = CreateDoor(r->zone, r->x + 1024.0f * RoomScale, 0.0f, r->z, 0.0f, r, 0, 2, 0, "");
	d->open = 0;
	d->AutoClose = 0;
	d->locked = 1;
}

static void fillRoom2tesla(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<WayPoint> w;
	bbRef<WayPoint> w2;
	r->Objects[0] = eng::CreatePivot();
	PositionEntity(r->Objects[0], r->x - 114.0f * RoomScale, 0.0f, r->z);
	EntityParent(r->Objects[0], r->obj);

	r->Objects[1] = eng::CreatePivot();
	PositionEntity(r->Objects[1], r->x + 114.0f * RoomScale, 0.0f, r->z);
	EntityParent(r->Objects[1], r->obj);

	r->Objects[2] = eng::CreatePivot();
	PositionEntity(r->Objects[2], r->x, 0.0f, r->z);
	EntityParent(r->Objects[2], r->obj);

	r->Objects[3] = eng::CreateSprite();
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

	r->Objects[4] = eng::CreateSprite();
	PositionEntity(r->Objects[4], r->x - 32.0f * RoomScale, 568.0f * RoomScale, r->z);
	ScaleSprite(r->Objects[4], 0.03f, 0.03f);
	EntityTexture(r->Objects[4], LightSpriteTex(1));
	EntityBlend(r->Objects[4], 3);
	EntityParent(r->Objects[4], r->obj);
	HideEntity(r->Objects[4]);

	r->Objects[5] = eng::CreatePivot();
	PositionEntity(r->Objects[5], r->x, 0.0f, r->z - 800.0f * RoomScale);
	EntityParent(r->Objects[5], r->obj);

	r->Objects[6] = eng::CreatePivot();
	PositionEntity(r->Objects[6], r->x, 0.0f, r->z + 800.0f * RoomScale);
	EntityParent(r->Objects[6], r->obj);

	for (core::Ref<Room> r2 : core::each<Room>()) {
		if (r2 != r) {
			if (r2->roomTemplate->Name == "room2tesla" || r2->roomTemplate->Name == "room2tesla_lcz" || r2->roomTemplate->Name == "room2tesla_hcz") {
				r->Objects[7] = CopyEntity(r2->Objects[7], r->obj); // don't load the mesh again
				break;
			}
		}
	}
	if (r->Objects[7] == 0) r->Objects[7] = LoadMesh_Strict("GFX\\map\\room2tesla_caution.b3d", r->obj);
}

static void fill173(bbRef<Room> &r, Game &g, FillScratch &s) {
	int tex = 0;
	bbRef<Door> d;
	bbRef<SecurityCam> sc;
	bbRef<Decal> de;
	int &i = s.i;
	int xtemp = 0;
	int ztemp = 0;
	r->Objects[0] = eng::CreatePivot();
	PositionEntity(r->Objects[0], EntityX(r->obj) + 40.0f * RoomScale, 460.0f * RoomScale, EntityZ(r->obj) + 1072.0f * RoomScale);
	r->Objects[1] = eng::CreatePivot();
	PositionEntity(r->Objects[1], EntityX(r->obj) - 80.0f * RoomScale, 100.0f * RoomScale, EntityZ(r->obj) + 526.0f * RoomScale);
	r->Objects[2] = eng::CreatePivot();
	PositionEntity(r->Objects[2], EntityX(r->obj) - 128.0f * RoomScale, 100.0f * RoomScale, EntityZ(r->obj) + 320.0f * RoomScale);

	r->Objects[3] = eng::CreatePivot();
	PositionEntity(r->Objects[3], EntityX(r->obj) + 660.0f * RoomScale, 100.0f * RoomScale, EntityZ(r->obj) + 526.0f * RoomScale);
	r->Objects[4] = eng::CreatePivot();
	PositionEntity(r->Objects[4], EntityX(r->obj) + 700.0f * RoomScale, 100.0f * RoomScale, EntityZ(r->obj) + 320.0f * RoomScale);

	r->Objects[5] = eng::CreatePivot();
	PositionEntity(r->Objects[5], EntityX(r->obj) + 1472.0f * RoomScale, 100.0f * RoomScale, EntityZ(r->obj) + 912.0f * RoomScale);

	for (i = 0; i <= 5; i++) {
		EntityParent(r->Objects[i], r->obj);
	}

	r->RoomDoors[1] = CreateDoor(r->zone, EntityX(r->obj) + 288.0f * RoomScale, 0.0f, EntityZ(r->obj) + 384.0f * RoomScale, 90.0f, r, 0, 1);
	r->RoomDoors[1]->AutoClose = 0; // : r\RoomDoors[1]\locked = True
	r->RoomDoors[1]->dir = 1;
	r->RoomDoors[1]->open = 0;

	FreeEntity(r->RoomDoors[1]->buttons[0]);
	r->RoomDoors[1]->buttons[0] = {};
	FreeEntity(r->RoomDoors[1]->buttons[1]);
	r->RoomDoors[1]->buttons[1] = {};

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
	r->RoomDoors[2]->buttons[0] = {};
	FreeEntity(r->RoomDoors[2]->buttons[1]);
	r->RoomDoors[2]->buttons[1] = {};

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
			d->obj2 = {};
			FreeEntity(d->buttons[0]);
			d->buttons[0] = {};
			FreeEntity(d->buttons[1]);
			d->buttons[1] = {};
			d->DisableWaypoint = 1;
		}
		for (xtemp = 0; xtemp <= 4; xtemp++) {
			d = CreateDoor(r->zone, r->x - (5120.0f - 512.0f * float(xtemp)) * RoomScale, 0.0f, r->z + (1008.0f - 480.0f * float(ztemp)) * RoomScale, float(180 * int(!ztemp)), r, 0);
			EntityTexture(d->obj, tex);
			d->locked = 1;
			FreeEntity(d->obj2);
			d->obj2 = {};
			FreeEntity(d->buttons[0]);
			d->buttons[0] = {};
			FreeEntity(d->buttons[1]);
			d->buttons[1] = {};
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
}

static void fillRoom2test1074(bbRef<Room> &r, Game &g, FillScratch &s) {
	int msh = 0;
	int tempint = 0;
	int sf = 0;
	int b = 0;
	int t = 0;
	std::string texname;
	bbRef<Item> it;
	r->RoomDoors[0] = CreateDoor(r->zone, r->x, r->y, r->z, 0.0f, r, 0, 0, 0, "");
	r->RoomDoors[0]->locked = 1;
	r->RoomDoors[1] = CreateDoor(r->zone, r->x + 336.0f * RoomScale, r->y, r->z + 671.0f * RoomScale, 90.0f, r, 1, 0, 3);
	r->RoomDoors[1]->AutoClose = 0;
	r->RoomDoors[2] = CreateDoor(r->zone, r->x + 336.0f * RoomScale, r->y, r->z - 800.0f * RoomScale, 90.0f, r, 1, 0, 3);
	r->RoomDoors[2]->AutoClose = 0;
	r->RoomDoors[3] = CreateDoor(r->zone, r->x + 672.0f * RoomScale, r->y, r->z, 0.0f, r, 0, 0);

	r->Textures[0] = eng::LoadTexture("GFX\\map\\1074tex0.jpg"); // blank texture (ripped from official article), seen when you put on 714
	r->Textures[1] = eng::LoadTexture("GFX\\map\\1074tex1.jpg"); // texture depicting subject D-9341 (the player)
	TextureBlend(r->Textures[0], 5); // texture
	TextureBlend(r->Textures[1], 5); // blends

	it = CreateItem("Document SCP-1074", "paper", r->x + 300.0f * RoomScale, r->y + 20.0f * RoomScale, r->z + 671.0f * RoomScale);
	EntityParent(it->collider, r->obj);

	r->Objects[0] = eng::CreatePivot(); // painting pivot: the player will be attracted when it sees this.
	PositionEntity(r->Objects[0], r->x + 835.0f * RoomScale, r->y + 165.0f * RoomScale, r->z + 540.0f * RoomScale, 1);
	EntityParent(r->Objects[0], r->obj);
	r->Objects[1] = eng::CreatePivot(); // floor pivot: the player will walk to this point when it sees the painting pivot.
	PositionEntity(r->Objects[1], r->x + 835.0f * RoomScale, r->y + 10.0f * RoomScale, r->z + 300.0f * RoomScale, 1);
	EntityParent(r->Objects[1], r->obj);
	// Local sf,b,t,msh
	msh = GetChild(r->obj, 2); // the second child is the rendered mesh
	r->NonFreeAble[0] = eng::Surface(GetSurface(msh, 1)); // a failsafe if the correct surface isn't found
	for (tempint = 1; tempint <= CountSurfaces(msh); tempint++) {
		sf = GetSurface(msh, tempint);
		b = GetSurfaceBrush(sf);
		t = GetBrushTexture(b, 1);
		texname = StripPath(TextureName(t));
		DebugLog("texname: " + texname);
		if (Lower(texname) == "1074tex1.jpg") {
			r->NonFreeAble[0] = eng::Surface(sf); // the surface holding 1074's texture
			FreeTexture(t);
			FreeBrush(b);
			break;
		}
		if (texname != "") FreeTexture(t);
		FreeBrush(b);
	}
}

static void fillPocketdimension(bbRef<Room> &r, Game &g, FillScratch &s) {
	int n = 0;
	int t = 0;
	int terrain = 0;
	int entity = 0;
	float angle = 0.0f;
	bbRef<Decal> de;
	int &i = s.i;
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
		r->Objects[i - 1] = eng::CopyEntity(eng::Entity(hallway)); // CopyMesh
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
	r->Objects[17] = eng::CreateSprite();
	ScaleSprite(r->Objects[17], 0.03f, 0.03f);
	EntityTexture(r->Objects[17], OldManEyes);
	EntityBlend(r->Objects[17], 3);
	EntityFX(r->Objects[17], 1 + 8);
	SpriteViewMode(r->Objects[17], 2);

	r->Objects[18] = eng::Entity(LoadTexture_Strict("GFX\\npcs\\pdplane.png", 1 + 2)); // a texture in an entity slot, as in the original
	r->Objects[19] = eng::Entity(LoadTexture_Strict("GFX\\npcs\\pdplaneeye.png", 1 + 2)); // a texture in an entity slot, as in the original

	r->Objects[20] = eng::CreateSprite();
	ScaleSprite(r->Objects[20], 8.0f, 8.0f);
	EntityTexture(r->Objects[20], r->Objects[18]);
	EntityOrder(r->Objects[20], 100);
	EntityBlend(r->Objects[20], 2);
	EntityFX(r->Objects[20], 1 + 8);
	SpriteViewMode(r->Objects[20], 2);

	FreeTexture(t);
	FreeEntity(hallway);
}

static void fillDimension1499(bbRef<Room> &r, Game &g, FillScratch &s) {
	r->Levers[1] = LoadMesh_Strict("GFX\\map\\dimension1499\\1499object0_cull.b3d", r->obj);
	EntityType(r->Levers[1], HIT_MAP);
	EntityAlpha(r->Levers[1], 0.0f);

	r->Levers[0] = eng::CreatePivot();
	PositionEntity(r->Levers[0], r->x + 205.0f * RoomScale, r->y + 200.0f * RoomScale, r->z + 2287.0f * RoomScale);
	EntityParent(r->Levers[0], r->obj);
}

static void registerFills(core::Registry<RoomType> &reg) {
	content::add(reg, "gatea", {.fill = fillGatea});
	content::add(reg, "checkpoint1", {.fill = fillCheckpoint1});
	content::add(reg, "checkpoint2", {.fill = fillCheckpoint2});
	content::add(reg, "endroom", {.fill = fillEndroom});
	content::add(reg, "endroomc", {.fill = fillEndroomc});
	content::add(reg, "room2tesla", {.fill = fillRoom2tesla});
	content::alias(reg, "room2tesla_lcz", "room2tesla");
	content::alias(reg, "room2tesla_hcz", "room2tesla");
	content::add(reg, "173", {.fill = fill173});
	content::add(reg, "room2test1074", {.fill = fillRoom2test1074});
	content::add(reg, "pocketdimension", {.fill = fillPocketdimension});
	content::add(reg, "dimension1499", {.fill = fillDimension1499});
}

void content::registerRoomsSpecial(Registries &reg) {
	registerFills(reg.rooms);
}
