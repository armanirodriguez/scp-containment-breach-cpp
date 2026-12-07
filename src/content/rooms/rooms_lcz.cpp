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

static void fillRoom2closets(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<SecurityCam> &sc = s.sc;
	bbRef<Item> &it = s.it;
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

	bbRef<Item> clipboard = CreateItem("Clipboard", "clipboard", r->x + 736.0f * RoomScale, r->y + 224.0f * RoomScale, r->z - 480.0f * RoomScale);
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
}

static void fillStart(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<SecurityCam> &sc = s.sc;
	bbRef<Decal> &de = s.de;
	int &i = s.i;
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
}

static void fillRoom2scps(bbRef<Room> &r, Game &g, FillScratch &s) {
	float &dz = s.dz;
	bbRef<Door> &d = s.d;
	bbRef<SecurityCam> &sc = s.sc;
	bbRef<Decal> &de = s.de;
	bbRef<Item> &it = s.it;
	int &i = s.i;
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
}

static void fillRoom205(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<SecurityCam> &sc = s.sc;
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
}

static void fillRoom2doors(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<Door> &d2 = s.d2;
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
}

static void fill914(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<Item> &it = s.it;
	int &i = s.i;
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
}

static void fillRoom1archive(bbRef<Room> &r, Game &g, FillScratch &s) {
	int &chance_ = s.chance_;
	int &temp3 = s.temp3;
	float &x = s.x;
	float &z = s.z;
	float &y = s.y;
	std::string &tempstr = s.tempstr;
	std::string &tempstr2 = s.tempstr2;
	bbRef<SecurityCam> &sc = s.sc;
	bbRef<Item> &it = s.it;
	int &xtemp = s.xtemp;
	int &ytemp = s.ytemp;
	int &ztemp = s.ztemp;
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
}

static void fillRoom1123(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<Item> &it = s.it;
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
}

static void fillRoom23(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<WayPoint> &w = s.w;
	w = CreateWaypoint(r->x, r->y + 66.0f * RoomScale, r->z, nullptr, r);
	// New rooms (in SCP:CB 1.3) - ENDSHN
}

static void fillRoom2gw(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Decal> &de = s.de;
	bbRef<Room> &r2 = s.r2;
	if (r->roomTemplate->Name == "room2gw_b") {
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

	for (r2 = bbFirst<Room>(); r2 != nullptr; r2 = bbAfter(r2)) {
		if (r2 != r) {
			if (r2->roomTemplate->Name == "room2gw" || r2->roomTemplate->Name == "room2gw_b") {
				r->Objects[3] = CopyEntity(r2->Objects[3], r->obj); // don't load the mesh again
				break;
			}
		}
	}
	if (r->Objects[3] == 0) r->Objects[3] = LoadMesh_Strict("GFX\\map\\room2gw_pipes.b3d", r->obj);
	EntityPickMode(r->Objects[3], 2);

	if (r->roomTemplate->Name == "room2gw") {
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
}

static void fillRoom1162(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<SecurityCam> &sc = s.sc;
	bbRef<Item> &it = s.it;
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
}

static void fillRoom2scps2(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<SecurityCam> &sc = s.sc;
	bbRef<Item> &it = s.it;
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
}

static void fillRoom2sl(bbRef<Room> &r, Game &g, FillScratch &s) {
	float &scale = s.scale;
	bbRef<Door> &d = s.d;
	bbRef<SecurityCam> &sc = s.sc;
	int &i = s.i;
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
}

static void fillRoom24(bbRef<Room> &r, Game &g, FillScratch &s) {
	r->Objects[6] = CreatePivot();
	PositionEntity(r->Objects[6], r->x + 640.0f * RoomScale, 8.0f * RoomScale, r->z - 896.0f * RoomScale);
	EntityParent(r->Objects[6], r->obj);
}

static void fillLockroom3(bbRef<Room> &r, Game &g, FillScratch &s) {
	float &scale = s.scale;
	bbRef<Door> &d = s.d;
	bbRef<Door> &d2 = s.d2;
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
	content::add(reg, "room2closets", {.fill = fillRoom2closets});
	content::add(reg, "start", {.fill = fillStart});
	content::add(reg, "room2scps", {.fill = fillRoom2scps});
	content::add(reg, "room205", {.fill = fillRoom205});
	content::add(reg, "room2doors", {.fill = fillRoom2doors});
	content::add(reg, "914", {.fill = fill914});
	content::add(reg, "room1archive", {.fill = fillRoom1archive});
	content::add(reg, "room1123", {.fill = fillRoom1123});
	content::add(reg, "room2_3", {.fill = fillRoom23});
	content::alias(reg, "room3_3", "room2_3");
	content::add(reg, "room2gw", {.fill = fillRoom2gw});
	content::alias(reg, "room2gw_b", "room2gw");
	content::add(reg, "room1162", {.fill = fillRoom1162});
	content::add(reg, "room2scps2", {.fill = fillRoom2scps2});
	content::add(reg, "room2sl", {.fill = fillRoom2sl});
	content::add(reg, "room2_4", {.fill = fillRoom24});
	content::add(reg, "lockroom3", {.fill = fillLockroom3});
}

void content::registerRoomsLcz(Registries &reg) {
	registerFills(reg.rooms);
}
