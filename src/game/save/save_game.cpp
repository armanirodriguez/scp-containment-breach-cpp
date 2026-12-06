// Machine-translated from Save.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

void SaveGame(std::string file) {
	int lvl = 0;
	bbRef<Items> it;
	bbRef<ItemTemplates> itt;
	CatchErrors("Uncaught (SaveGame)");

	if (!Playable) return; // don't save if the player can't move at all

	if (DropSpeed > 0.02f * FPSfactor || DropSpeed < -0.02f * FPSfactor) return;

	if (KillTimer < 0.0f) return;

	GameSaved = 1;

	int x = 0, y = 0, i = 0, temp = 0;
	bbRef<NPCs> n;
	bbRef<Rooms> r;
	bbRef<Doors> do_;

	CreateDir(file);

	int f = WriteFile(file + "save.txt");

	WriteString(f, CurrentTime());
	WriteString(f, CurrentDate());

	WriteInt(f, PlayTime);
	WriteFloat(f, EntityX(Collider));
	WriteFloat(f, EntityY(Collider));
	WriteFloat(f, EntityZ(Collider));

	WriteFloat(f, EntityX(Head));
	WriteFloat(f, EntityY(Head));
	WriteFloat(f, EntityZ(Head));

	WriteString(f, bbStr(AccessCode));

	WriteFloat(f, EntityPitch(Collider));
	WriteFloat(f, EntityYaw(Collider));

	// WriteString f, VersionNumber
	WriteString(f, CompatibleNumber);

	WriteFloat(f, BlinkTimer);
	WriteFloat(f, BlinkEffect);
	WriteFloat(f, BlinkEffectTimer);

	WriteInt(f, bbInt(DeathTimer));
	WriteInt(f, bbInt(BlurTimer));
	WriteFloat(f, HealTimer);

	WriteByte(f, Crouch);

	WriteFloat(f, Stamina);
	WriteFloat(f, StaminaEffect);
	WriteFloat(f, StaminaEffectTimer);

	WriteFloat(f, EyeStuck);
	WriteFloat(f, EyeIrritation);

	WriteFloat(f, Injuries);
	WriteFloat(f, Bloodloss);

	WriteFloat(f, PrevInjuries);
	WriteFloat(f, PrevBloodloss);

	WriteString(f, DeathMSG);

	for (i = 0; i <= 5; i++) {
		WriteFloat(f, SCP1025state[i]);
	}

	WriteFloat(f, VomitTimer);
	WriteByte(f, Vomit);
	WriteFloat(f, CameraShakeTimer);
	WriteFloat(f, Infect);

	for (i = 0; i <= CUSTOM; i++) {
		if (SelectedDifficulty == difficulties(i)) {
			WriteByte(f, i);

			if (i == CUSTOM) {
				WriteByte(f, SelectedDifficulty->aggressiveNPCs);
				WriteByte(f, SelectedDifficulty->permaDeath);
				WriteByte(f, SelectedDifficulty->saveType);
				WriteByte(f, SelectedDifficulty->otherFactors);
			}
		}
	}

	WriteFloat(f, MonitorTimer);

	WriteFloat(f, Sanity);

	WriteByte(f, WearingGasMask);
	WriteByte(f, WearingVest);
	WriteByte(f, WearingHazmat);

	WriteByte(f, WearingNightVision);
	WriteByte(f, Wearing1499);
	WriteFloat(f, NTF_1499PrevX);
	WriteFloat(f, NTF_1499PrevY);
	WriteFloat(f, NTF_1499PrevZ);
	WriteFloat(f, NTF_1499X);
	WriteFloat(f, NTF_1499Y);
	WriteFloat(f, NTF_1499Z);
	if (NTF_1499PrevRoom != nullptr) {
		WriteFloat(f, NTF_1499PrevRoom->x);
		WriteFloat(f, NTF_1499PrevRoom->z);
	} else {
		WriteFloat(f, 0.0f);
		WriteFloat(f, 0.0f);
	}

	WriteByte(f, SuperMan);
	WriteFloat(f, SuperManTimer);
	WriteByte(f, LightsOn);

	WriteString(f, RandomSeed);

	WriteFloat(f, SecondaryLightOn);
	WriteFloat(f, PrevSecondaryLightOn);
	WriteByte(f, RemoteDoorOn);
	WriteByte(f, SoundTransmission);
	WriteByte(f, Contained106);

	for (i = 0; i <= MAXACHIEVEMENTS - 1; i++) {
		WriteByte(f, Achievements(i));
	}
	WriteInt(f, RefinedItems);

	WriteInt(f, MapWidth);
	WriteInt(f, MapHeight);
	for (lvl = 0; lvl <= 0; lvl++) {
		for (x = 0; x <= MapWidth; x++) {
			for (y = 0; y <= MapHeight; y++) {
				WriteInt(f, MapTemp(x, y));
				WriteByte(f, MapFound(x, y));
			}
		}
	}

	WriteInt(f, 113);

	temp = 0;
	for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
		temp++;
	}

	WriteInt(f, temp);
	for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
		DebugLog("Saving NPC " + n->NVName + " (ID " + bbStr(n->ID) + ")");

		WriteByte(f, n->NPCtype);
		WriteFloat(f, EntityX(n->Collider, 1));
		WriteFloat(f, EntityY(n->Collider, 1));
		WriteFloat(f, EntityZ(n->Collider, 1));

		WriteFloat(f, EntityPitch(n->Collider));
		WriteFloat(f, EntityYaw(n->Collider));
		WriteFloat(f, EntityRoll(n->Collider));

		WriteFloat(f, n->State);
		WriteFloat(f, n->State2);
		WriteFloat(f, n->State3);
		WriteInt(f, n->PrevState);

		WriteByte(f, bbInt(n->Idle));
		WriteFloat(f, n->LastDist);
		WriteInt(f, n->LastSeen);

		WriteInt(f, bbInt(n->CurrSpeed));

		WriteFloat(f, n->Angle);

		WriteFloat(f, n->Reload);

		WriteInt(f, n->ID);
		if (n->Target != nullptr) {
			WriteInt(f, n->Target->ID);
		} else {
			WriteInt(f, 0);
		}

		WriteFloat(f, n->EnemyX);
		WriteFloat(f, n->EnemyY);
		WriteFloat(f, n->EnemyZ);

		WriteString(f, n->texture);

		WriteFloat(f, AnimTime(n->obj));

		WriteInt(f, n->IsDead);
		WriteFloat(f, n->PathX);
		WriteFloat(f, n->PathZ);
		WriteInt(f, n->HP);
		WriteString(f, n->Model);
		WriteFloat(f, n->ModelScaleX);
		WriteFloat(f, n->ModelScaleY);
		WriteFloat(f, n->ModelScaleZ);
		WriteInt(f, n->TextureID);
	}

	WriteFloat(f, MTFtimer);
	for (i = 0; i <= 6; i++) {
		// BUG: writes MTFrooms[0] into all seven slots (also in v1.3.11); harmless, as only save/load reads them
		if (MTFrooms[0] != nullptr) {
			WriteString(f, MTFrooms[0]->RoomTemplate->Name);
		} else {
			WriteString(f, "a");
		}
		WriteInt(f, MTFroomState[i]);
	}

	WriteInt(f, 632);

	WriteInt(f, room2gw_brokendoor);
	WriteFloat(f, room2gw_x);
	WriteFloat(f, room2gw_z);

	WriteByte(f, I_Zone->Transition[0]);
	WriteByte(f, I_Zone->Transition[1]);
	WriteByte(f, I_Zone->HasCustomForest);
	WriteByte(f, I_Zone->HasCustomMT);

	temp = 0;
	for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
		temp++;
	}
	WriteInt(f, temp);
	for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
		WriteInt(f, r->RoomTemplate->id);
		WriteInt(f, r->angle);
		WriteFloat(f, r->x);
		WriteFloat(f, r->y);
		WriteFloat(f, r->z);

		WriteByte(f, r->found);

		WriteInt(f, r->zone);

		if (PlayerRoom == r) {
			WriteByte(f, 1);
		} else {
			WriteByte(f, 0);
		}

		for (i = 0; i <= 11; i++) {
			if (r->NPC[i] == nullptr) {
				WriteInt(f, 0);
			} else {
				WriteInt(f, r->NPC[i]->ID);
			}
		}

		for (i = 0; i <= 10; i++) {
			if (r->Levers[i] != 0) {
				if (EntityPitch(r->Levers[i], 1) > 0.0f) { // p??????ll???
					WriteByte(f, 1);
				} else {
					WriteByte(f, 0);
				}
			}
		}
		WriteByte(f, 2);

		if (r->grid == nullptr) { // this room doesn't have a grid
			WriteByte(f, 0);
		} else { // this room has a grid
			WriteByte(f, 1);
			for (y = 0; y <= gridsz - 1; y++) {
				for (x = 0; x <= gridsz - 1; x++) {
					WriteByte(f, r->grid->grid[x + y * gridsz]);
					WriteByte(f, r->grid->angles[x + y * gridsz]);
				}
			}
		}

		if (r->fr == nullptr) { // this room doesn't have a forest
			WriteByte(f, 0);
		} else { // this room has a forest
			if (!I_Zone->HasCustomForest) {
				WriteByte(f, 1);
			} else {
				WriteByte(f, 2);
			}
			for (y = 0; y <= gridsize - 1; y++) {
				for (x = 0; x <= gridsize - 1; x++) {
					WriteByte(f, r->fr->grid[x + y * gridsize]);
				}
			}
			WriteFloat(f, EntityX(r->fr->Forest_Pivot, 1));
			WriteFloat(f, EntityY(r->fr->Forest_Pivot, 1));
			WriteFloat(f, EntityZ(r->fr->Forest_Pivot, 1));
		}
	}

	WriteInt(f, 954);

	temp = 0;
	for (do_ = bbFirst<Doors>(); do_ != nullptr; do_ = bbAfter(do_)) {
		temp++;
	}
	WriteInt(f, temp);
	for (do_ = bbFirst<Doors>(); do_ != nullptr; do_ = bbAfter(do_)) {
		WriteFloat(f, EntityX(do_->frameobj, 1));
		WriteFloat(f, EntityY(do_->frameobj, 1));
		WriteFloat(f, EntityZ(do_->frameobj, 1));
		WriteByte(f, do_->open);
		WriteFloat(f, do_->openstate);
		WriteByte(f, do_->locked);
		WriteByte(f, do_->AutoClose);

		WriteFloat(f, EntityX(do_->obj, 1));
		WriteFloat(f, EntityZ(do_->obj, 1));

		if (do_->obj2 != 0) {
			WriteFloat(f, EntityX(do_->obj2, 1));
			WriteFloat(f, EntityZ(do_->obj2, 1));
		} else {
			WriteFloat(f, 0.0f);
			WriteFloat(f, 0.0f);
		}

		WriteFloat(f, float(do_->timer));
		WriteFloat(f, do_->timerstate);

		WriteByte(f, do_->IsElevatorDoor);
		WriteByte(f, do_->MTFClose);
	}

	WriteInt(f, 1845);
	DebugLog("1845");

	bbRef<Decals> d;
	temp = 0;
	for (d = bbFirst<Decals>(); d != nullptr; d = bbAfter(d)) {
		temp++;
	}
	WriteInt(f, temp);
	for (d = bbFirst<Decals>(); d != nullptr; d = bbAfter(d)) {
		WriteInt(f, d->ID);

		WriteFloat(f, EntityX(d->obj, 1));
		WriteFloat(f, EntityY(d->obj, 1));
		WriteFloat(f, EntityZ(d->obj, 1));

		WriteFloat(f, EntityPitch(d->obj, 1));
		WriteFloat(f, EntityYaw(d->obj, 1));
		WriteFloat(f, EntityRoll(d->obj, 1));

		WriteByte(f, d->blendmode);
		WriteInt(f, d->fx);

		WriteFloat(f, d->Size);
		WriteFloat(f, d->Alpha);
		WriteFloat(f, d->AlphaChange);
		WriteFloat(f, d->Timer);
		WriteFloat(f, d->lifetime);
	}

	bbRef<Events> e;
	temp = 0;
	for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
		temp++;
	}
	WriteInt(f, temp);
	for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
		WriteString(f, e->EventName);
		WriteFloat(f, e->EventState);
		WriteFloat(f, e->EventState2);
		WriteFloat(f, e->EventState3);
		WriteFloat(f, EntityX(e->room->obj));
		WriteFloat(f, EntityZ(e->room->obj));
		WriteString(f, e->EventStr);
	}

	temp = 0;
	for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
		temp++;
	}
	WriteInt(f, temp);
	for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
		WriteString(f, it->itemtemplate->name);
		WriteString(f, it->itemtemplate->tempname);

		WriteString(f, it->name);

		WriteFloat(f, EntityX(it->collider, 1));
		WriteFloat(f, EntityY(it->collider, 1));
		WriteFloat(f, EntityZ(it->collider, 1));

		WriteByte(f, it->r);
		WriteByte(f, it->g);
		WriteByte(f, it->b);
		WriteFloat(f, it->a);

		WriteFloat(f, EntityPitch(it->collider));
		WriteFloat(f, EntityYaw(it->collider));

		WriteFloat(f, it->state);
		WriteByte(f, it->Picked);

		if (SelectedItem == it) {
			WriteByte(f, 1);
		} else {
			WriteByte(f, 0);
		}
		int ItemFound = 0;
		for (i = 0; i <= MaxItemAmount - 1; i++) {
			if (Inventory(i) == it) {
				ItemFound = 1;
				break;
			}
		}
		if (ItemFound) {
			WriteByte(f, i);
		} else {
			WriteByte(f, 66);
		}

		if (it->itemtemplate->isAnim != 0) {
			WriteFloat(f, AnimTime(it->model));
		}
		WriteByte(f, it->invSlots);
		WriteInt(f, it->ID);
		if (it->itemtemplate->invimg == it->invimg) {
			WriteByte(f, 0);
		} else {
			WriteByte(f, 1);
		}
	}

	temp = 0;
	for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
		if (it->invSlots > 0) temp++;
	}

	WriteInt(f, temp);

	for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
		// OtherInv
		if (it->invSlots > 0) {
			WriteInt(f, it->ID);
			for (i = 0; i <= it->invSlots - 1; i++) {
				if (it->SecondInv[i] != nullptr) {
					WriteInt(f, it->SecondInv[i]->ID);
				} else {
					WriteInt(f, -1);
				}
			}
		}
		// OtherInv End
	}

	for (itt = bbFirst<ItemTemplates>(); itt != nullptr; itt = bbAfter(itt)) {
		WriteByte(f, itt->found);
	}

	if (UsedConsole) {
		WriteInt(f, 100);
		DebugLog("Used Console");
	} else {
		WriteInt(f, 994);
	}
	WriteFloat(f, CameraFogFar);
	WriteFloat(f, StoredCameraFogFar);
	WriteByte(f, I_427->Using);
	WriteFloat(f, I_427->Timer);

	WriteByte(f, Wearing714);
	CloseFile(f);

	if (!MenuOpen) {
		if (SelectedDifficulty->saveType == SAVEONSCREENS) {
			PlaySound_Strict(LoadTempSound("SFX\\General\\Save2.ogg"));
		} else {
			PlaySound_Strict(LoadTempSound("SFX\\General\\Save1.ogg"));
		}

		Msg = "Game progress saved.";
		MsgTimer = 280.0f;
		// SetSaveMSG("Game progress saved.")
	}

	CatchErrors("SaveGame");
}
