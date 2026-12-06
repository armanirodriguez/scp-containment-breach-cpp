#include "game.h"

void UpdateLeave1499() {
	bbRef<Rooms> r;
	bbRef<Items> it;
	bbRef<Rooms> r2;
	int i = 0;
	bbRef<Rooms> r1499;

	if (!Wearing1499 && PlayerRoom->RoomTemplate->Name == "dimension1499") {
		for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
			if (r == NTF_1499PrevRoom) {
				BlinkTimer = -1.0f;
				NTF_1499X = EntityX(Collider);
				NTF_1499Y = EntityY(Collider);
				NTF_1499Z = EntityZ(Collider);
				PositionEntity(Collider, NTF_1499PrevX, NTF_1499PrevY + 0.05f, NTF_1499PrevZ);
				ResetEntity(Collider);
				PlayerRoom = r;
				UpdateDoors();
				UpdateRooms();
				if (PlayerRoom->RoomTemplate->Name == "room3storage") {
					if (EntityY(Collider) < -4600.0f * RoomScale) {
						for (i = 0; i <= 2; i++) {
							PlayerRoom->NPC[i]->State = 2.0f;
							PositionEntity(PlayerRoom->NPC[i]->Collider, EntityX(PlayerRoom->Objects[bbInt(PlayerRoom->NPC[i]->State2)], 1), EntityY(PlayerRoom->Objects[bbInt(PlayerRoom->NPC[i]->State2)], 1) + 0.2f, EntityZ(PlayerRoom->Objects[bbInt(PlayerRoom->NPC[i]->State2)], 1));
							ResetEntity(PlayerRoom->NPC[i]->Collider);
							PlayerRoom->NPC[i]->State2 += 1.0f;
							if (PlayerRoom->NPC[i]->State2 > double(PlayerRoom->NPC[i]->PrevState)) PlayerRoom->NPC[i]->State2 = float(PlayerRoom->NPC[i]->PrevState - 3);
						}
					}
				} else if (PlayerRoom->RoomTemplate->Name == "pocketdimension") {
					CameraFogColor(Camera, 0.0f, 0.0f, 0.0f);
					CameraClsColor(Camera, 0.0f, 0.0f, 0.0f);
				}
				for (r2 = bbFirst<Rooms>(); r2 != nullptr; r2 = bbAfter(r2)) {
					if (r2->RoomTemplate->Name == "dimension1499") {
						r1499 = r2;
						break;
					}
				}
				for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
					it->disttimer = 0.0f;
					if (it->itemtemplate->tempname == "scp1499" || it->itemtemplate->tempname == "super1499") {
						if (EntityY(it->collider) >= EntityY(r1499->obj) - 5.0f) {
							PositionEntity(it->collider, NTF_1499PrevX, NTF_1499PrevY + (EntityY(it->collider) - EntityY(r1499->obj)), NTF_1499PrevZ);
							ResetEntity(it->collider);
							break;
						}
					}
				}
				r1499 = nullptr;
				ShouldEntitiesFall = 0;
				PlaySound_Strict(LoadTempSound("SFX\\SCP\\1499\\Exit.ogg"));
				NTF_1499PrevX = 0.0f;
				NTF_1499PrevY = 0.0f;
				NTF_1499PrevZ = 0.0f;
				NTF_1499PrevRoom = nullptr;
				break;
			}
		}
	}
}
