#include "game.h"
#include "content/register_base.h"

// The fill hooks of the rooms outside the three zones: the gates, the checkpoints between the zones and the
// dimensions (docs/ARCHITECTURE.md 7.6). extract.py moves them here from FillRoom (world/fill_room.cpp) with the
// jobs in tools/refactor/jobs/M26 and M27. Each handler is the body of its branch, token for token.

static void fillGatea(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d2 = s.d2;
	bbRef<Room> &r2 = s.r2;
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

	for (r2 = bbFirst<Room>(); r2 != nullptr; r2 = bbAfter(r2)) {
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
}

static void fillCheckpoint1(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<SecurityCam> &sc = s.sc;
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

static void registerFills(core::Registry<RoomType> &reg) {
	content::add(reg, "gatea", {.fill = fillGatea});
	content::add(reg, "checkpoint1", {.fill = fillCheckpoint1});
	content::add(reg, "checkpoint2", {.fill = fillCheckpoint2});
}

void content::registerRoomsSpecial(Registries &reg) {
	registerFills(reg.rooms);
}
