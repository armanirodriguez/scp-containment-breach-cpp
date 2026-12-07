#include "game.h"
#include "content/register_base.h"

// The fill hooks of the rooms of the Light Containment Zone (docs/ARCHITECTURE.md 7.6). extract.py moves them here
// from FillRoom (world/fill_room.cpp) with the jobs in tools/refactor/jobs/M26 and M27. Each handler is the body of
// its branch, token for token.

static void fillLockroom(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Emitter> &em = s.em;
	bbRef<Door> &d = s.d;
	bbRef<Door> &d2 = s.d2;
	bbRef<SecurityCam> &sc = s.sc;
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
}

static void fillRoompj(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<Item> &it = s.it;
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
}

static void fillRoom2testroom2(bbRef<Room> &r, Game &g, FillScratch &s) {
	int &Glasstex = s.Glasstex;
	bbRef<Door> &d = s.d;
	bbRef<Item> &it = s.it;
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
}

static void fillRoom2storage(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Item> &it = s.it;
	int &i = s.i;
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
}

static void fillRoom2elevator(bbRef<Room> &r, Game &g, FillScratch &s) {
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
}

static void fillRoom3storage(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Emitter> &em = s.em;
	int &n = s.n;
	float &x = s.x;
	float &z = s.z;
	bbRef<Door> &d = s.d;
	bbRef<Decal> &de = s.de;
	bbRef<Item> &it = s.it;
	int &i = s.i;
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
	em->room = r;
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
}

static void fillRoom22(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Room> &r2 = s.r2;
	for (r2 = bbFirst<Room>(); r2 != nullptr; r2 = bbAfter(r2)) {
		if (r2 != r) {
			if (r2->roomTemplate->Name == "room2_2") {
				r->Objects[0] = CopyEntity(r2->Objects[0]); // don't load the mesh again
				break;
			}
		}
	}
	if (r->Objects[0] == 0) r->Objects[0] = LoadMesh_Strict("GFX\\map\\fan.b3d");
	ScaleEntity(r->Objects[0], RoomScale, RoomScale, RoomScale);
	PositionEntity(r->Objects[0], r->x - 248.0f * RoomScale, 528.0f * RoomScale, r->z, 0);
	EntityParent(r->Objects[0], r->obj);
}

static void fillRoom012(bbRef<Room> &r, Game &g, FillScratch &s) {
	int &tex = s.tex;
	bbRef<Door> &d = s.d;
	bbRef<Decal> &de = s.de;
	bbRef<Item> &it = s.it;
	int &i = s.i;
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
}

static void registerFills(core::Registry<RoomType> &reg) {
	content::add(reg, "lockroom", {.fill = fillLockroom});
	content::add(reg, "roompj", {.fill = fillRoompj});
	content::add(reg, "room2testroom2", {.fill = fillRoom2testroom2});
	content::add(reg, "room2storage", {.fill = fillRoom2storage});
	content::add(reg, "room2elevator", {.fill = fillRoom2elevator});
	content::add(reg, "room3storage", {.fill = fillRoom3storage});
	content::add(reg, "room2_2", {.fill = fillRoom22});
	content::add(reg, "room012", {.fill = fillRoom012});
}

void content::registerRoomsLcz(Registries &reg) {
	registerFills(reg.rooms);
}
