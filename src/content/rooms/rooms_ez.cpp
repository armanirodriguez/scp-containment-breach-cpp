#include "game.h"
#include "content/register_base.h"

// The fill hooks of the rooms of the Entrance Zone (docs/ARCHITECTURE.md 7.6). extract.py moves them here from
// FillRoom (world/fill_room.cpp) with the jobs in tools/refactor/jobs/M26 and M27. Each handler is the body of its
// branch, token for token.

static void fillRoom860(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<Item> &it = s.it;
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
}

static void fillLockroom2(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<SecurityCam> &sc = s.sc;
	bbRef<Decal> &de = s.de;
	int &i = s.i;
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
}

static void fillGateaentrance(bbRef<Room> &r, Game &g, FillScratch &s) {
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
}

static void fillExit1(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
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
}

static void fillRoom2toilets(bbRef<Room> &r, Game &g, FillScratch &s) {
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
}

static void fillRoom2sroom(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<Item> &it = s.it;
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
}

static void fillRoom2poffices(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<Item> &it = s.it;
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
}

static void fillRoom2poffices2(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<Decal> &de = s.de;
	bbRef<Item> &it = s.it;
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
}

static void fillRoom2cafeteria(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Item> &it = s.it;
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
}

static void fillRoom3servers(bbRef<Room> &r, Game &g, FillScratch &s) {
	int &tex = s.tex;
	bbRef<Item> &it = s.it;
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
}

static void fillRoom3servers2(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Item> &it = s.it;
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
}

static void fillRoom2offices(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<WayPoint> &w = s.w;
	bbRef<WayPoint> &w2 = s.w2;
	bbRef<Item> &it = s.it;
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
}

static void fillRoom2offices2(bbRef<Room> &r, Game &g, FillScratch &s) {
	int &temp = s.temp;
	bbRef<Item> &it = s.it;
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
}

static void fillRoom2offices3(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Item> &it = s.it;
	int &i = s.i;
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
}

static void fillRoom2ccont(bbRef<Room> &r, Game &g, FillScratch &s) {
	int &n = s.n;
	bbRef<Door> &d = s.d;
	bbRef<SecurityCam> &sc = s.sc;
	bbRef<Item> &it = s.it;
	int &i = s.i;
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
}

static void fillRoom3z3(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<SecurityCam> &sc = s.sc;
	sc = CreateSecurityCam(r->x - 320.0f * RoomScale, r->y + 384.0f * RoomScale, r->z + 512.25f * RoomScale, r);
	sc->angle = 225.0f;
	sc->turn = 45.0f;
	TurnEntity(sc->CameraObj, 20.0f, 0.0f, 0.0f);
	// sc\FollowPlayer = True
}

static void fillRoom1lifts(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<WayPoint> &w = s.w;
	bbRef<SecurityCam> &sc = s.sc;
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
}

static void fillRoom2servers2(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<Item> &it = s.it;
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
}

static void fillRoom3gw(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<Room> &r2 = s.r2;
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

	for (r2 = bbFirst<Room>(); r2 != nullptr; r2 = bbAfter(r2)) {
		if (r2 != r) {
			if (r2->roomTemplate->Name == "room3gw") {
				r->Objects[3] = CopyEntity(r2->Objects[3], r->obj); // don't load the mesh again
				break;
			}
		}
	}
	if (r->Objects[3] == 0) r->Objects[3] = LoadMesh_Strict("GFX\\map\\room3gw_pipes.b3d", r->obj);
	EntityPickMode(r->Objects[3], 2);
}

static void fillRoom3offices(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	d = CreateDoor(r->zone, r->x + 736.0f * RoomScale, 0.0f, r->z + 240.0f * RoomScale, 0.0f, r, 0, 0, 3);
	PositionEntity(d->buttons[0], r->x + 892.0f * RoomScale, EntityY(d->buttons[0], 1), r->z + 224.0f * RoomScale, 1);
	PositionEntity(d->buttons[1], r->x + 892.0f * RoomScale, EntityY(d->buttons[1], 1), r->z + 255.0f * RoomScale, 1);
	FreeEntity(d->obj2);
	d->obj2 = 0;

	r->Objects[0] = LoadMesh_Strict("GFX\\map\\room3offices_hb.b3d", r->obj);
	EntityPickMode(r->Objects[0], 2);
	EntityType(r->Objects[0], HIT_MAP);
	EntityAlpha(r->Objects[0], 0.0f);
}

static void fillRoom2offices4(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Door> &d = s.d;
	bbRef<Item> &it = s.it;
	d = CreateDoor(0, r->x - 240.0f * RoomScale, 0.0f, r->z, 90.0f, r, 0);
	PositionEntity(d->buttons[0], r->x - 230.0f * RoomScale, EntityY(d->buttons[0], 1), EntityZ(d->buttons[0], 1), 1);
	PositionEntity(d->buttons[1], r->x - 250.0f * RoomScale, EntityY(d->buttons[1], 1), EntityZ(d->buttons[1], 1), 1);
	d->open = 0;
	d->AutoClose = 0;

	it = CreateItem("Sticky Note", "paper", r->x - 991.0f * RoomScale, r->y - 242.0f * RoomScale, r->z + 904.0f * RoomScale);
	EntityParent(it->collider, r->obj);
}

static void fillMedibay(bbRef<Room> &r, Game &g, FillScratch &s) {
	bbRef<Item> &it = s.it;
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
}

static void registerFills(core::Registry<RoomType> &reg) {
	content::add(reg, "room860", {.fill = fillRoom860});
	content::add(reg, "lockroom2", {.fill = fillLockroom2});
	content::add(reg, "gateaentrance", {.fill = fillGateaentrance});
	content::add(reg, "exit1", {.fill = fillExit1});
	content::add(reg, "room2toilets", {.fill = fillRoom2toilets});
	content::add(reg, "room2sroom", {.fill = fillRoom2sroom});
	content::add(reg, "room2poffices", {.fill = fillRoom2poffices});
	content::add(reg, "room2poffices2", {.fill = fillRoom2poffices2});
	content::add(reg, "room2cafeteria", {.fill = fillRoom2cafeteria});
	content::add(reg, "room3servers", {.fill = fillRoom3servers});
	content::add(reg, "room3servers2", {.fill = fillRoom3servers2});
	content::add(reg, "room2offices", {.fill = fillRoom2offices});
	content::add(reg, "room2offices2", {.fill = fillRoom2offices2});
	content::add(reg, "room2offices3", {.fill = fillRoom2offices3});
	content::add(reg, "room2ccont", {.fill = fillRoom2ccont});
	content::add(reg, "room3z3", {.fill = fillRoom3z3});
	content::add(reg, "room1lifts", {.fill = fillRoom1lifts});
	content::add(reg, "room2servers2", {.fill = fillRoom2servers2});
	content::add(reg, "room3gw", {.fill = fillRoom3gw});
	content::add(reg, "room3offices", {.fill = fillRoom3offices});
	content::add(reg, "room2offices4", {.fill = fillRoom2offices4});
	content::add(reg, "medibay", {.fill = fillMedibay});
}

void content::registerRoomsEz(Registries &reg) {
	registerFills(reg.rooms);
}
