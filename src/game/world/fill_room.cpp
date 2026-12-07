#include "game.h"

void FillRoom(bbRef<Room> r) {
	Game &g = game();
	bbRef<Emitter> em;
	int Glasstex = 0, n = 0, temp = 0, tex = 0, chance_ = 0, temp3 = 0, msh = 0, tempint = 0, sf = 0, b = 0, t = 0, terrain = 0, entity = 0, newlt = 0;
	float x = 0.0f, z = 0.0f, dz = 0.0f, y = 0.0f, angle = 0.0f, scale = 0.0f;
	bbRef<WayPoint> w, w2;
	std::string tempstr, tempstr2, texname;
	bbRef<LightTemplate> lt;
	bbRef<TempScreen> ts;
	bbRef<TempWayPoint> tw;
	CatchErrors("Uncaught (FillRoom)");
	bbRef<Door> d, d2;
	bbRef<SecurityCam> sc;
	bbRef<Decal> de;
	bbRef<Room> r2;
	bbRef<SecurityCam> sc2;
	bbRef<Item> it;
	int i = 0;
	int xtemp = 0, ytemp = 0, ztemp = 0;

	int t1 = 0; // , Bump

	if (core::coverage::on() && core::get(r) && core::get(r->roomTemplate)) core::coverage::hit("room", r->roomTemplate->Name);
	do { // flat else-if chain
		if (r->roomTemplate->Name == "room860") {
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
			break;
		}
		if (r->roomTemplate->Name == "lockroom") {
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
			break;
		}
		if (r->roomTemplate->Name == "lockroom2") {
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
			break;
		}
		if (r->roomTemplate->Name == "gatea") {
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

			break;
		}
		if (r->roomTemplate->Name == "gateaentrance") {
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

			break;
		}
		if (r->roomTemplate->Name == "exit1") {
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

			break;
		}
		if (r->roomTemplate->Name == "roompj") {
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
			break;
		}
		if (r->roomTemplate->Name == "room079") {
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
			break;
		}
		if (r->roomTemplate->Name == "checkpoint1") {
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
			break;
		}
		if (r->roomTemplate->Name == "checkpoint2") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2pit") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2testroom2") {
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
			break;
		}
		if (r->roomTemplate->Name == "room3tunnel") {

			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x - 190.0f * RoomScale, 4.0f * RoomScale, r->z + 190.0f * RoomScale, 1);

			break;
		}
		if (r->roomTemplate->Name == "room2toilets") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2storage") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2sroom") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2shaft") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2poffices") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2poffices2") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2elevator") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2cafeteria") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2nuke") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2tunnel") {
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
			break;
		}
		if (r->roomTemplate->Name == "008") {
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
			break;
		}
		if (r->roomTemplate->Name == "room035") {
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
			break;
		}
		if (r->roomTemplate->Name == "room513") {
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
			break;
		}
		if (r->roomTemplate->Name == "room966") {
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

			break;
		}
		if (r->roomTemplate->Name == "room3storage") {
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
			break;
		}
		if (r->roomTemplate->Name == "room049") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2_2") {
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
			break;
		}
		if (r->roomTemplate->Name == "room012") {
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
			break;
		}
		if (r->roomTemplate->Name == "tunnel2") {
			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x, 544.0f * RoomScale, r->z + 512.0f * RoomScale, 1);

			r->Objects[1] = CreatePivot(r->obj);
			PositionEntity(r->Objects[1], r->x, 544.0f * RoomScale, r->z - 512.0f * RoomScale, 1);
			break;
		}
		if (r->roomTemplate->Name == "room2pipes") {
			r->Objects[0] = CreatePivot(r->obj);
			PositionEntity(r->Objects[0], r->x + 368.0f * RoomScale, 0.0f, r->z, 1);

			r->Objects[1] = CreatePivot(r->obj);
			PositionEntity(r->Objects[1], r->x - 368.0f * RoomScale, 0.0f, r->z, 1);

			r->Objects[2] = CreatePivot(r->obj);
			PositionEntity(r->Objects[2], r->x + 224.0f * RoomScale - 0.005f, 192.0f * RoomScale, r->z, 1);

			r->Objects[3] = CreatePivot(r->obj);
			PositionEntity(r->Objects[3], r->x - 224.0f * RoomScale + 0.005f, 192.0f * RoomScale, r->z, 1);
			break;
		}
		if (r->roomTemplate->Name == "room3pit") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2servers") {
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
			break;
		}
		if (r->roomTemplate->Name == "room3servers") {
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
			break;
		}
		if (r->roomTemplate->Name == "room3servers2") {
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
			break;
		}
		if (r->roomTemplate->Name == "testroom") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2closets") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2offices") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2offices2") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2offices3") {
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
			break;
		}
		if (r->roomTemplate->Name == "start") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2scps") {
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
			break;
		}
		if (r->roomTemplate->Name == "room205") {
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
		if (r->roomTemplate->Name == "room2doors") {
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
			break;
		}
		if (r->roomTemplate->Name == "914") {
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
		if (r->roomTemplate->Name == "room2ccont") {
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
		if (r->roomTemplate->Name == "room1archive") {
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
		if (r->roomTemplate->Name == "room1123") {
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
		if (r->roomTemplate->Name == "room3z3") {
			sc = CreateSecurityCam(r->x - 320.0f * RoomScale, r->y + 384.0f * RoomScale, r->z + 512.25f * RoomScale, r);
			sc->angle = 225.0f;
			sc->turn = 45.0f;
			TurnEntity(sc->CameraObj, 20.0f, 0.0f, 0.0f);
			// sc\FollowPlayer = True
			break;
		}
		if (r->roomTemplate->Name == "room2_3" || r->roomTemplate->Name == "room3_3") {
			w = CreateWaypoint(r->x, r->y + 66.0f * RoomScale, r->z, nullptr, r);
			// New rooms (in SCP:CB 1.3) - ENDSHN
			break;
		}
		if (r->roomTemplate->Name == "room1lifts") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2servers2") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2gw" || r->roomTemplate->Name == "room2gw_b") {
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
			break;
		}
		if (r->roomTemplate->Name == "room3gw") {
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
			break;
		}
		if (r->roomTemplate->Name == "room1162") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2scps2") {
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
			break;
		}
		if (r->roomTemplate->Name == "room3offices") {
			d = CreateDoor(r->zone, r->x + 736.0f * RoomScale, 0.0f, r->z + 240.0f * RoomScale, 0.0f, r, 0, 0, 3);
			PositionEntity(d->buttons[0], r->x + 892.0f * RoomScale, EntityY(d->buttons[0], 1), r->z + 224.0f * RoomScale, 1);
			PositionEntity(d->buttons[1], r->x + 892.0f * RoomScale, EntityY(d->buttons[1], 1), r->z + 255.0f * RoomScale, 1);
			FreeEntity(d->obj2);
			d->obj2 = 0;

			r->Objects[0] = LoadMesh_Strict("GFX\\map\\room3offices_hb.b3d", r->obj);
			EntityPickMode(r->Objects[0], 2);
			EntityType(r->Objects[0], HIT_MAP);
			EntityAlpha(r->Objects[0], 0.0f);
			break;
		}
		if (r->roomTemplate->Name == "room2offices4") {
			d = CreateDoor(0, r->x - 240.0f * RoomScale, 0.0f, r->z, 90.0f, r, 0);
			PositionEntity(d->buttons[0], r->x - 230.0f * RoomScale, EntityY(d->buttons[0], 1), EntityZ(d->buttons[0], 1), 1);
			PositionEntity(d->buttons[1], r->x - 250.0f * RoomScale, EntityY(d->buttons[1], 1), EntityZ(d->buttons[1], 1), 1);
			d->open = 0;
			d->AutoClose = 0;

			it = CreateItem("Sticky Note", "paper", r->x - 991.0f * RoomScale, r->y - 242.0f * RoomScale, r->z + 904.0f * RoomScale);
			EntityParent(it->collider, r->obj);
			break;
		}
		if (r->roomTemplate->Name == "room2sl") {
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
			break;
		}
		if (r->roomTemplate->Name == "room2_4") {
			r->Objects[6] = CreatePivot();
			PositionEntity(r->Objects[6], r->x + 640.0f * RoomScale, 8.0f * RoomScale, r->z - 896.0f * RoomScale);
			EntityParent(r->Objects[6], r->obj);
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
		if (r->roomTemplate->Name == "lockroom3") {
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
			break;
		}
		if (r->roomTemplate->Name == "medibay") {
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
