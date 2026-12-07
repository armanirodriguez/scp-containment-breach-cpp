#include "game.h"
#include "content/register_base.h"

// The fill hooks of the rooms of the Heavy Containment Zone (docs/ARCHITECTURE.md 7.6). extract.py moves them here
// from FillRoom (world/fill_room.cpp) with the jobs in tools/refactor/jobs/M26 and M27. Each handler is the body of
// its branch, token for token.

static void fillRoom079(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<Decal> &de = s.de;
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
}

static void fillRoom2pit(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Emitter> &em = s.em;
	int &i = s.i;
	int &xtemp = s.xtemp;
	int &ztemp = s.ztemp;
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
}

static void fillRoom3tunnel(bbRef<Room> &r, Game &g, FillScratch &s) {

	r->Objects[0] = CreatePivot(r->obj);
	PositionEntity(r->Objects[0], r->x - 190.0f * RoomScale, 4.0f * RoomScale, r->z + 190.0f * RoomScale, 1);
}

static void fillRoom2shaft(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<Decal> &de = s.de;
	bbRef<Item> &it = s.it;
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
}

static void fillRoom2nuke(bbRef<Room> &r, Game &g, FillScratch &s) {
	int &n = s.n;
	bbRef<Door> &d = s.d;
	bbRef<SecurityCam> &sc = s.sc;
	bbRef<Item> &it = s.it;
	int &i = s.i;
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
}

static void fillRoom2tunnel(bbRef<Room> &r, Game &g, FillScratch &s) {
	int &temp = s.temp;
	bbRef<Door> &d = s.d;
	bbRef<Decal> &de = s.de;
	bbRef<Item> &it = s.it;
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
}

static void fill008(bbRef<Room> &r, Game &g, FillScratch &s) {
	int &Glasstex = s.Glasstex;
	bbRef<Door> &d = s.d;
	bbRef<Door> &d2 = s.d2;
	bbRef<SecurityCam> &sc = s.sc;
	bbRef<Item> &it = s.it;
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
}

static void fillRoom035(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Emitter> &em = s.em;
	int &n = s.n;
	bbRef<Door> &d = s.d;
	bbRef<Door> &d2 = s.d2;
	bbRef<Item> &it = s.it;
	int &i = s.i;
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
}

static void fillRoom513(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<SecurityCam> &sc = s.sc;
	bbRef<Item> &it = s.it;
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
}

static void fillRoom966(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<SecurityCam> &sc = s.sc;
	bbRef<Item> &it = s.it;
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
}

static void fillRoom049(bbRef<Room> &r, Game &g, FillScratch &s) {
	int &n = s.n;
	bbRef<Door> &d = s.d;
	bbRef<Item> &it = s.it;
	int &i = s.i;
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
}

static void fillTunnel2(bbRef<Room> &r, Game &g, FillScratch &s) {
	r->Objects[0] = CreatePivot(r->obj);
	PositionEntity(r->Objects[0], r->x, 544.0f * RoomScale, r->z + 512.0f * RoomScale, 1);

	r->Objects[1] = CreatePivot(r->obj);
	PositionEntity(r->Objects[1], r->x, 544.0f * RoomScale, r->z - 512.0f * RoomScale, 1);
}

static void fillRoom2pipes(bbRef<Room> &r, Game &g, FillScratch &s) {
	r->Objects[0] = CreatePivot(r->obj);
	PositionEntity(r->Objects[0], r->x + 368.0f * RoomScale, 0.0f, r->z, 1);

	r->Objects[1] = CreatePivot(r->obj);
	PositionEntity(r->Objects[1], r->x - 368.0f * RoomScale, 0.0f, r->z, 1);

	r->Objects[2] = CreatePivot(r->obj);
	PositionEntity(r->Objects[2], r->x + 224.0f * RoomScale - 0.005f, 192.0f * RoomScale, r->z, 1);

	r->Objects[3] = CreatePivot(r->obj);
	PositionEntity(r->Objects[3], r->x - 224.0f * RoomScale + 0.005f, 192.0f * RoomScale, r->z, 1);
}

static void fillRoom3pit(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Emitter> &em = s.em;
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
}

static void fillRoom2servers(bbRef<Room> &r, Game &g, FillScratch &s) {
	int &n = s.n;
	bbRef<Door> &d = s.d;
	int &i = s.i;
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
}

static void fillTestroom(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<SecurityCam> &sc = s.sc;
	bbRef<Item> &it = s.it;
	int &xtemp = s.xtemp;
	int &ztemp = s.ztemp;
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
}

static void fillCoffin(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<SecurityCam> &sc = s.sc;
	bbRef<Item> &it = s.it;
	int &i = s.i;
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
}

static void fillRoom106(bbRef<Room> &r, Game &g, FillScratch &s) {
	int &n = s.n;
	bbRef<Door> &d = s.d;
	bbRef<SecurityCam> &sc = s.sc;
	bbRef<Item> &it = s.it;
	int &i = s.i;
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
}

static void fillRoom3z2(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Room> &r2 = s.r2;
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
}

static void fillRoom2cpit(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Emitter> &em = s.em;
	bbRef<Door> &d = s.d;
	bbRef<Item> &it = s.it;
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
}

static void registerFills(core::Registry<RoomType> &reg) {
	content::add(reg, "room079", {.fill = fillRoom079});
	content::add(reg, "room2pit", {.fill = fillRoom2pit});
	content::add(reg, "room3tunnel", {.fill = fillRoom3tunnel});
	content::add(reg, "room2shaft", {.fill = fillRoom2shaft});
	content::add(reg, "room2nuke", {.fill = fillRoom2nuke});
	content::add(reg, "room2tunnel", {.fill = fillRoom2tunnel});
	content::add(reg, "008", {.fill = fill008});
	content::add(reg, "room035", {.fill = fillRoom035});
	content::add(reg, "room513", {.fill = fillRoom513});
	content::add(reg, "room966", {.fill = fillRoom966});
	content::add(reg, "room049", {.fill = fillRoom049});
	content::add(reg, "tunnel2", {.fill = fillTunnel2});
	content::add(reg, "room2pipes", {.fill = fillRoom2pipes});
	content::add(reg, "room3pit", {.fill = fillRoom3pit});
	content::add(reg, "room2servers", {.fill = fillRoom2servers});
	content::add(reg, "testroom", {.fill = fillTestroom});
	content::add(reg, "coffin", {.fill = fillCoffin});
	content::add(reg, "room106", {.fill = fillRoom106});
	content::add(reg, "room3z2", {.fill = fillRoom3z2});
	content::add(reg, "room2cpit", {.fill = fillRoom2cpit});
}

void content::registerRoomsHcz(Registries &reg) {
	registerFills(reg.rooms);
}
