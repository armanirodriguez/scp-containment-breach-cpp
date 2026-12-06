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

void LoadGame(std::string file) {
	int tex = 0, found = 0, level = 0, temp2 = 0, red = 0, green = 0, blue = 0, a = 0, nt = 0, j = 0;
	bbRef<NPCs> n2;
	bbRef<RoomTemplates> rt;
	float lx = 0.0f, ly = 0.0f, lz = 0.0f, dist = 0.0f, dist2 = 0.0f;
	bbRef<Events> e;
	bbRef<ItemTemplates> itt;
	bbRef<Items> ij;
	bbRef<Rooms> closestroom, r2;
	std::string version = "";

	CatchErrors("Uncaught (LoadGame)");
	DebugLog("---------------------------------------------------------------------------");

	DropSpeed = 0.0f;

	DebugHUD = 0;

	GameSaved = 1;

	float x = 0.0f, y = 0.0f, z = 0.0f;
	int i = 0, temp = 0;
	std::string strtemp;
	bbRef<Rooms> r;
	int id = 0;
	bbRef<NPCs> n;
	bbRef<Doors> do_;
	int f = ReadFile(file + "save.txt");

	strtemp = ReadString(f);
	strtemp = ReadString(f);

	PlayTime = ReadInt(f);

	x = ReadFloat(f);
	y = ReadFloat(f);
	z = ReadFloat(f);
	PositionEntity(Collider, x, y + 0.05f, z);
	ResetEntity(Collider);

	x = ReadFloat(f);
	y = ReadFloat(f);
	z = ReadFloat(f);
	PositionEntity(Head, x, y + 0.05f, z);
	ResetEntity(Head);

	AccessCode = bbInt(ReadString(f));

	x = ReadFloat(f);
	y = ReadFloat(f);
	RotateEntity(Collider, x, y, 0.0f, 0);

	strtemp = ReadString(f);
	version = strtemp;

	BlinkTimer = ReadFloat(f);
	BlinkEffect = ReadFloat(f);
	BlinkEffectTimer = ReadFloat(f);

	DeathTimer = float(ReadInt(f));
	BlurTimer = float(ReadInt(f));
	HealTimer = ReadFloat(f);

	Crouch = ReadByte(f);

	Stamina = ReadFloat(f);
	StaminaEffect = ReadFloat(f);
	StaminaEffectTimer = ReadFloat(f);

	EyeStuck = ReadFloat(f);
	EyeIrritation = ReadFloat(f);

	Injuries = ReadFloat(f);
	Bloodloss = ReadFloat(f);

	PrevInjuries = ReadFloat(f);
	PrevBloodloss = ReadFloat(f);

	DeathMSG = ReadString(f);

	for (i = 0; i <= 5; i++) {
		SCP1025state[i] = ReadFloat(f);
	}

	VomitTimer = ReadFloat(f);
	Vomit = ReadByte(f);
	CameraShakeTimer = ReadFloat(f);
	Infect = ReadFloat(f);

	int difficultyIndex = ReadByte(f);
	SelectedDifficulty = difficulties(difficultyIndex);
	if (difficultyIndex == CUSTOM) {
		SelectedDifficulty->aggressiveNPCs = ReadByte(f);
		SelectedDifficulty->permaDeath = ReadByte(f);
		SelectedDifficulty->saveType = ReadByte(f);
		SelectedDifficulty->otherFactors = ReadByte(f);
	}

	MonitorTimer = ReadFloat(f);

	Sanity = ReadFloat(f);

	WearingGasMask = ReadByte(f);
	WearingVest = ReadByte(f);
	WearingHazmat = ReadByte(f);

	WearingNightVision = ReadByte(f);
	Wearing1499 = ReadByte(f);
	NTF_1499PrevX = ReadFloat(f);
	NTF_1499PrevY = ReadFloat(f);
	NTF_1499PrevZ = ReadFloat(f);
	NTF_1499X = ReadFloat(f);
	NTF_1499Y = ReadFloat(f);
	NTF_1499Z = ReadFloat(f);
	float r1499_x = ReadFloat(f);
	float r1499_z = ReadFloat(f);

	SuperMan = ReadByte(f);
	SuperManTimer = ReadFloat(f);
	LightsOn = ReadByte(f);

	RandomSeed = ReadString(f);

	SecondaryLightOn = ReadFloat(f);
	PrevSecondaryLightOn = ReadFloat(f);
	RemoteDoorOn = ReadByte(f);
	SoundTransmission = ReadByte(f);
	Contained106 = ReadByte(f);

	for (i = 0; i <= MAXACHIEVEMENTS - 1; i++) {
		Achievements(i) = ReadByte(f);
	}
	RefinedItems = ReadInt(f);

	MapWidth = ReadInt(f);
	MapHeight = ReadInt(f);
	for (x = 0.0f; x <= float(MapWidth); x += 1.0f) {
		for (y = 0.0f; y <= float(MapHeight); y += 1.0f) {
			MapTemp(bbInt(x), bbInt(y)) = ReadInt(f);
			MapFound(bbInt(x), bbInt(y)) = ReadByte(f);
		}
	}

	if (ReadInt(f) != 113) RuntimeError("Couldn't load the game, save file corrupted (error 2.5)");

	temp = ReadInt(f);
	for (i = 1; i <= temp; i++) {
		int NPCtype = ReadByte(f);
		x = ReadFloat(f);
		y = ReadFloat(f);
		z = ReadFloat(f);

		n = CreateNPC(NPCtype, x, y, z);
		switch (NPCtype) {
			case NPCtype173: {
				Curr173 = n;
				break;
			}
			case NPCtypeOldMan: {
				Curr106 = n;
				break;
			}
			case NPCtype096: {
				Curr096 = n;
				break;
			}
			case NPCtype5131: {
				Curr5131 = n;
				break;
			}
		}

		x = ReadFloat(f);
		y = ReadFloat(f);
		z = ReadFloat(f);
		RotateEntity(n->Collider, x, y, z);

		n->State = ReadFloat(f);
		n->State2 = ReadFloat(f);
		n->State3 = ReadFloat(f);
		n->PrevState = ReadInt(f);

		n->Idle = float(ReadByte(f));
		n->LastDist = ReadFloat(f);
		n->LastSeen = ReadInt(f);
		n->SeenTimer = float(n->LastSeen); // SCP-939's countdown

		n->CurrSpeed = float(ReadInt(f));
		n->Angle = ReadFloat(f);
		n->Reload = ReadFloat(f);

		ForceSetNPCID(n, ReadInt(f));
		n->TargetID = ReadInt(f);

		DebugLog("Loading NPC " + n->NVName + " (ID " + bbStr(n->ID) + ")");

		n->EnemyX = ReadFloat(f);
		n->EnemyY = ReadFloat(f);
		n->EnemyZ = ReadFloat(f);

		n->texture = ReadString(f);
		if (n->texture != "") {
			tex = LoadTexture_Strict(n->texture);
			EntityTexture(n->obj, tex);
		}

		float frame = ReadFloat(f);
		switch (NPCtype) {
			case NPCtypeOldMan:
			case NPCtypeD:
			case NPCtype096:
			case NPCtypeMTF:
			case NPCtypeGuard:
			case NPCtype049:
			case NPCtypeZombie:
			case NPCtypeClerk: {
				SetAnimTime(n->obj, frame);
				break;
			}
		}

		n->Frame = frame;

		n->IsDead = ReadInt(f);
		n->PathX = ReadFloat(f);
		n->PathZ = ReadFloat(f);
		n->HP = ReadInt(f);
		n->Model = ReadString(f);
		n->ModelScaleX = ReadFloat(f);
		n->ModelScaleY = ReadFloat(f);
		n->ModelScaleZ = ReadFloat(f);
		if (n->Model != "") {
			FreeEntity(n->obj);
			n->obj = LoadAnimMesh_Strict(n->Model);
			ScaleEntity(n->obj, n->ModelScaleX, n->ModelScaleY, n->ModelScaleZ);
			SetAnimTime(n->obj, frame);
		}
		n->TextureID = ReadInt(f);
		if (n->TextureID > 0) {
			ChangeNPCTextureID(n, n->TextureID - 1);
			SetAnimTime(n->obj, frame);
		}
	}

	for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
		if (n->TargetID != 0) {
			for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
				if (n2 != n) {
					if (n2->ID == n->TargetID) n->Target = n2;
				}
			}
		}
	}

	MTFtimer = ReadFloat(f);
	for (i = 0; i <= 6; i++) {
		strtemp = ReadString(f);
		if (strtemp != "a") {
			for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
				if (r->RoomTemplate->Name == strtemp) {
					MTFrooms[i] = r;
				}
			}
		}
		MTFroomState[i] = ReadInt(f);
	}

	if (ReadInt(f) != 632) RuntimeError("Couldn't load the game, save file corrupted (error 1)");

	room2gw_brokendoor = ReadInt(f);
	room2gw_x = ReadFloat(f);
	room2gw_z = ReadFloat(f);

	if (version == CompatibleNumber) {
		I_Zone->Transition[0] = ReadByte(f);
		I_Zone->Transition[1] = ReadByte(f);
		I_Zone->HasCustomForest = ReadByte(f);
		I_Zone->HasCustomMT = ReadByte(f);
	}

	temp = ReadInt(f);
	for (i = 1; i <= temp; i++) {
		int roomtemplateID = ReadInt(f);
		int angle = ReadInt(f);
		x = ReadFloat(f);
		y = ReadFloat(f);
		z = ReadFloat(f);

		found = ReadByte(f);

		level = ReadInt(f);

		temp2 = ReadByte(f);

		//		If angle >= 360
		//            angle = angle-360
		//        EndIf
		angle = bbInt(WrapAngle(float(angle)));

		for (rt = bbFirst<RoomTemplates>(); rt != nullptr; rt = bbAfter(rt)) {
			if (rt->id == roomtemplateID) {
				r = CreateRoom(level, rt->Shape, x, y, z, rt->Name);
				TurnEntity(r->obj, 0.0f, float(angle), 0.0f);
				r->angle = angle;
				r->found = found;
				break;
			}
		}

		if (temp2 == 1) PlayerRoom = r;

		for (x = 0.0f; x <= 11.0f; x += 1.0f) {
			id = ReadInt(f);
			if (id > 0) {
				for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
					if (n->ID == id) {
						r->NPC[bbInt(x)] = n;
						break;
					}
				}
			}
		}

		for (x = 0.0f; x <= 11.0f; x += 1.0f) {
			id = ReadByte(f);
			if (id == 2) {
				break;
			} else if (r->RoomTemplate->Name == "dimension1499") {
				// Levers[0] is a sound pivot and Levers[1] the blocker over the praying 1499-1 crowds, not levers:
				// consume the byte, do not tip them
			} else if (id == 1) {
				RotateEntity(r->Levers[bbInt(x)], 78.0f, EntityYaw(r->Levers[bbInt(x)]), 0.0f);
			} else {
				RotateEntity(r->Levers[bbInt(x)], -78.0f, EntityYaw(r->Levers[bbInt(x)]), 0.0f);
			}
		}

		if (ReadByte(f) == 1) { // this room has a grid
			if (r->grid != nullptr) { // remove the old grid content
				for (x = 0.0f; x <= float(gridsz - 1); x += 1.0f) {
					for (y = 0.0f; y <= float(gridsz - 1); y += 1.0f) {
						if (r->grid->Entities[bbInt(x + y * float(gridsz))] != 0) {
							FreeEntity(r->grid->Entities[bbInt(x + y * float(gridsz))]);
							r->grid->Entities[bbInt(x + y * float(gridsz))] = 0;
						}
						if (r->grid->waypoints[bbInt(x + y * float(gridsz))] != nullptr) {
							RemoveWaypoint(r->grid->waypoints[bbInt(x + y * float(gridsz))]);
							r->grid->waypoints[bbInt(x + y * float(gridsz))] = nullptr;
						}
					}
				}
				for (x = 0.0f; x <= 5.0f; x += 1.0f) {
					if (r->grid->Meshes[bbInt(x)] != 0) {
						FreeEntity(r->grid->Meshes[bbInt(x)]);
						r->grid->Meshes[bbInt(x)] = 0;
					}
				}
				bbDelete(r->grid);
			}
			r->grid = bbNew<Grids>();
			for (y = 0.0f; y <= float(gridsz - 1); y += 1.0f) {
				for (x = 0.0f; x <= float(gridsz - 1); x += 1.0f) {
					r->grid->grid[bbInt(x + y * float(gridsz))] = ReadByte(f);
					r->grid->angles[bbInt(x + y * float(gridsz))] = ReadByte(f);
					// get only the necessary data, make the event handle the meshes and waypoints separately
				}
			}
		}

		int hasForest = ReadByte(f);
		if (hasForest > 0) { // this room has a forest
			if (r->fr != nullptr) { // remove the old forest
				DestroyForest(r->fr);
			} else {
				r->fr = bbNew<Forest>();
			}
			for (y = 0.0f; y <= float(gridsize - 1); y += 1.0f) {
				std::string sssss = "";
				for (x = 0.0f; x <= float(gridsize - 1); x += 1.0f) {
					r->fr->grid[bbInt(x + y * float(gridsize))] = ReadByte(f);
					sssss += bbStr(r->fr->grid[bbInt(x + y * float(gridsize))]);
				}
				DebugLog(sssss);
			}
			lx = ReadFloat(f);
			ly = ReadFloat(f);
			lz = ReadFloat(f);
			if (hasForest == 1) {
				PlaceForest(r->fr, lx, ly, lz, r);
			} else {
				PlaceForest_MapCreator(r->fr, lx, ly, lz, r);
			}
		} else if (r->fr != nullptr) { // remove the old forest
			DestroyForest(r->fr);
			bbDelete(r->fr);
		}
	}

	for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
		if (bbEq(r->x, r1499_x) && bbEq(r->z, r1499_z)) {
			NTF_1499PrevRoom = r;
			break;
		}
	}

	if (ReadInt(f) != 954) RuntimeError("Couldn't load the game, save file may be corrupted (error 2)");

	float spacing = 8.0f;
	int zone = 0, shouldSpawnDoor = 0;
	for (y = float(MapHeight); y >= 0.0f; y -= 1.0f) {
		if (y < double(I_Zone->Transition[1] - int(SelectedMap == ""))) {
			zone = 3;
		} else if (y >= double(I_Zone->Transition[1] - int(SelectedMap == "")) && y < double(I_Zone->Transition[0] - int(SelectedMap == ""))) {
			zone = 2;
		} else {
			zone = 1;
		}

		for (x = float(MapWidth); x >= 0.0f; x -= 1.0f) {
			if (MapTemp(bbInt(x), bbInt(y)) > 0) {
				if (zone == 2) {
					temp = 2;
				} else {
					temp = 0;
				}

				for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
					r->angle = bbInt(WrapAngle(float(r->angle)));
					if (bbEq(double(bbInt(r->x / 8.0f)), x) && bbEq(double(bbInt(r->z / 8.0f)), y)) {
						shouldSpawnDoor = 0;
						switch (r->RoomTemplate->Shape) {
							case ROOM1: {
								if (r->angle == 90) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							case ROOM2: {
								if (r->angle == 90 || r->angle == 270) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							case ROOM2C: {
								if (r->angle == 0 || r->angle == 90) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							case ROOM3: {
								if (r->angle == 0 || r->angle == 180 || r->angle == 90) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							default: {
								shouldSpawnDoor = 1;
							}
						}
						if (shouldSpawnDoor) {
							if (x + 1.0f < double(MapWidth + 1)) {
								if (MapTemp(bbInt(x + 1.0f), bbInt(y)) > 0) {
									do_ = CreateDoor(r->zone, x * spacing + spacing / 2.0f, 0.0f, y * spacing, 90.0f, r, bbInt(Max(float(Rand(-3, 1)), 0.0f)), temp);
									r->AdjDoor[0] = do_;
								}
							}
						}

						shouldSpawnDoor = 0;
						switch (r->RoomTemplate->Shape) {
							case ROOM1: {
								if (r->angle == 180) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							case ROOM2: {
								if (r->angle == 0 || r->angle == 180) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							case ROOM2C: {
								if (r->angle == 180 || r->angle == 90) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							case ROOM3: {
								if (r->angle == 180 || r->angle == 90 || r->angle == 270) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							default: {
								shouldSpawnDoor = 1;
							}
						}
						if (shouldSpawnDoor) {
							if (y + 1.0f < double(MapHeight + 1)) {
								if (MapTemp(bbInt(x), bbInt(y + 1.0f)) > 0) {
									do_ = CreateDoor(r->zone, x * spacing, 0.0f, y * spacing + spacing / 2.0f, 0.0f, r, bbInt(Max(float(Rand(-3, 1)), 0.0f)), temp);
									r->AdjDoor[3] = do_;
								}
							}
						}

						break;
					}
				}
			}
		}
	}

	temp = ReadInt(f);

	for (i = 1; i <= temp; i++) {
		x = ReadFloat(f);
		y = ReadFloat(f);
		z = ReadFloat(f);

		int open = ReadByte(f);
		float openstate = ReadFloat(f);
		int locked = ReadByte(f);
		int autoclose = ReadByte(f);

		float objX = ReadFloat(f);
		float objZ = ReadFloat(f);

		float obj2X = ReadFloat(f);
		float obj2Z = ReadFloat(f);

		int timer = bbInt(ReadFloat(f));
		float timerstate = ReadFloat(f);

		int IsElevDoor = ReadByte(f);
		int MTFClose = ReadByte(f);

		for (do_ = bbFirst<Doors>(); do_ != nullptr; do_ = bbAfter(do_)) {
			if (bbEq(EntityX(do_->frameobj, 1), x) & bbEq(EntityY(do_->frameobj, 1), y) & int(bbEq(EntityZ(do_->frameobj, 1), z))) {
				do_->open = open;
				do_->openstate = openstate;
				do_->locked = locked;
				do_->AutoClose = autoclose;
				do_->timer = timer;
				do_->timerstate = timerstate;
				do_->IsElevatorDoor = IsElevDoor;
				do_->MTFClose = MTFClose;

				PositionEntity(do_->obj, objX, y, objZ, 1);
				if (do_->obj2 != 0) PositionEntity(do_->obj2, obj2X, y, obj2Z, 1);
				break;
			}
		}
	}

	InitWayPoints();

	if (ReadInt(f) != 1845) RuntimeError("Couldn't load the game, save file corrupted (error 3)");

	bbRef<Decals> d;
	for (d = bbFirst<Decals>(); d != nullptr; d = bbAfter(d)) {
		FreeEntity(d->obj);
		bbDelete(d);
	}

	temp = ReadInt(f);
	for (i = 1; i <= temp; i++) {
		id = ReadInt(f);
		x = ReadFloat(f);
		y = ReadFloat(f);
		z = ReadFloat(f);
		float pitch = ReadFloat(f);
		float yaw = ReadFloat(f);
		float roll = ReadFloat(f);
		d = CreateDecal(id, x, y, z, pitch, yaw, roll);
		d->blendmode = ReadByte(f);
		d->fx = ReadInt(f);

		d->Size = ReadFloat(f);
		d->Alpha = ReadFloat(f);
		d->AlphaChange = ReadFloat(f);
		d->Timer = ReadFloat(f);
		d->lifetime = ReadFloat(f);

		ScaleSprite(d->obj, d->Size, d->Size);
		EntityBlend(d->obj, d->blendmode);
		EntityFX(d->obj, d->fx);

		DebugLog("Created Decal @" + bbStr(x) + "," + bbStr(y) + "," + bbStr(z));
	}
	UpdateDecals();

	temp = ReadInt(f);
	for (i = 1; i <= temp; i++) {
		e = bbNew<Events>();
		e->EventName = ReadString(f);

		e->EventState = ReadFloat(f);
		e->EventState2 = ReadFloat(f);
		e->EventState3 = ReadFloat(f);
		x = ReadFloat(f);
		z = ReadFloat(f);
		for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
			if (bbEq(EntityX(r->obj), x) & bbEq(EntityZ(r->obj), z)) {
				e->room = r;
				break;
			}
		}
		e->EventStr = ReadString(f);
	}

	for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
		// Reset for the monitor loading and stuff for room2sl
		if (e->EventName == "room2sl") {
			e->EventState = 0.0f;
			e->EventStr = "";
			DebugLog("Reset Eventstate in " + e->EventName);
			// Reset dimension1499
		} else if (e->EventName == "dimension1499") {
			if (e->EventState > 0.0f) {
				e->EventState = 0.0f;
				e->EventStr = "";
				HideChunks();
				DeleteChunks();
				for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
					if (n->NPCtype == NPCtype1499) {
						if (n->InFacility == 0) {
							RemoveNPC(n);
						}
					}
				}
				DebugLog("Reset Eventstate in " + e->EventName);
			}
			// Reset the forest event to make it loading properly
		} else if (e->EventName == "room860") {
			e->EventStr = "";
		} else if (e->EventName == "room205") {
			e->EventStr = "";
		} else if (e->EventName == "room106") {
			if (bbEq(e->EventState2, 0.0f)) {
				PositionEntity(e->room->Objects[6], EntityX(e->room->Objects[6], 1), -1280.0f * RoomScale, EntityZ(e->room->Objects[6], 1), 1);
			}
		}
	}

	bbRef<Items> it;
	for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
		RemoveItem(it);
	}

	temp = ReadInt(f);
	for (i = 1; i <= temp; i++) {
		std::string ittName = ReadString(f);
		std::string tempName = ReadString(f);
		std::string Name = ReadString(f);

		if (tempName == "50ct") {
			ittName = "Quarter";
			tempName = "25ct";
		}

		x = ReadFloat(f);
		y = ReadFloat(f);
		z = ReadFloat(f);

		red = ReadByte(f);
		green = ReadByte(f);
		blue = ReadByte(f);
		float alpha = ReadFloat(f);

		it = CreateItem(ittName, tempName, x, y, z, red, green, blue, alpha);
		it->name = Name;

		EntityType(it->collider, HIT_ITEM);

		x = ReadFloat(f);
		y = ReadFloat(f);
		RotateEntity(it->collider, x, y, 0.0f);

		it->state = ReadFloat(f);
		it->Picked = ReadByte(f);
		if (it->Picked) HideEntity(it->collider);

		nt = ReadByte(f);
		if (nt == 1) SelectedItem = it;

		nt = ReadByte(f);
		if (nt < 66) {
			Inventory(nt) = it;
			ItemAmount++;
		}

		for (itt = bbFirst<ItemTemplates>(); itt != nullptr; itt = bbAfter(itt)) {
			if (itt->tempname == tempName && itt->name == ittName) {
				if (itt->isAnim != 0) {
					SetAnimTime(it->model, ReadFloat(f));
					break;
				}
			}
		}
		it->invSlots = ReadByte(f);
		it->ID = ReadInt(f);

		if (it->ID > LastItemID) LastItemID = it->ID;

		if (ReadByte(f) == 0) {
			it->invimg = it->itemtemplate->invimg;
		} else {
			it->invimg = it->itemtemplate->invimg2;
		}
	}

	int o_i = 0;

	temp = ReadInt(f);
	for (i = 1; i <= temp; i++) {
		// OtherInv
		o_i = ReadInt(f);

		for (ij = bbFirst<Items>(); ij != nullptr; ij = bbAfter(ij)) {
			if (ij->ID == o_i) {
				it = ij;
				break;
			}
		}
		for (j = 0; j <= it->invSlots - 1; j++) {
			o_i = ReadInt(f);
			DebugLog("secondinv " + bbStr(o_i));
			if (o_i != -1) {
				for (ij = bbFirst<Items>(); ij != nullptr; ij = bbAfter(ij)) {
					if (ij->ID == o_i) {
						it->SecondInv[j] = ij;
						break;
					}
				}
			}
		}
		// OtherInv End
	}

	for (itt = bbFirst<ItemTemplates>(); itt != nullptr; itt = bbAfter(itt)) {
		itt->found = ReadByte(f);
	}

	for (do_ = bbFirst<Doors>(); do_ != nullptr; do_ = bbAfter(do_)) {
		if (do_->room != nullptr) {
			dist = 20.0f;
			for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
				dist2 = EntityDistance(r->obj, do_->obj);
				if (dist2 < dist) {
					dist = dist2;
					closestroom = r;
				}
			}
			do_->room = closestroom;
		}
	}

	// If ReadInt(f) <> 994 Then RuntimeError("Couldn't load the game, save file corrupted (error 4)")

	if (ReadInt(f) != 994) {
		UsedConsole = 1;
		DebugLog("Used Console");
	}

	CameraFogFar = ReadFloat(f);
	StoredCameraFogFar = ReadFloat(f);
	if (bbEq(CameraFogFar, 0.0f)) {
		CameraFogFar = 6.0f;
	}
	I_427->Using = ReadByte(f);
	I_427->Timer = ReadFloat(f);

	if (version == "1.3.10") {
		I_Zone->Transition[0] = ReadByte(f);
		I_Zone->Transition[1] = ReadByte(f);
		I_Zone->HasCustomForest = ReadByte(f);
		I_Zone->HasCustomMT = ReadByte(f);
	}

	Wearing714 = ReadByte(f);

	CloseFile(f);

	for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
		r->Adjacent[0] = nullptr;
		r->Adjacent[1] = nullptr;
		r->Adjacent[2] = nullptr;
		r->Adjacent[3] = nullptr;
		for (r2 = bbFirst<Rooms>(); r2 != nullptr; r2 = bbAfter(r2)) {
			if (r != r2) {
				if (bbEq(r2->z, r->z)) {
					if (bbEq(r2->x, r->x + 8.0f)) {
						r->Adjacent[0] = r2;
						if (r->AdjDoor[0] == nullptr) r->AdjDoor[0] = r2->AdjDoor[2];
					} else if (bbEq(r2->x, r->x - 8.0f)) {
						r->Adjacent[2] = r2;
						if (r->AdjDoor[2] == nullptr) r->AdjDoor[2] = r2->AdjDoor[0];
					}
				} else if (bbEq(r2->x, r->x)) {
					if (bbEq(r2->z, r->z - 8.0f)) {
						r->Adjacent[1] = r2;
						if (r->AdjDoor[1] == nullptr) r->AdjDoor[1] = r2->AdjDoor[3];
					} else if (bbEq(r2->z, r->z + 8.0f)) {
						r->Adjacent[3] = r2;
						if (r->AdjDoor[3] == nullptr) r->AdjDoor[3] = r2->AdjDoor[1];
					}
				}
			}
			if (r->Adjacent[0] != nullptr && r->Adjacent[1] != nullptr && r->Adjacent[2] != nullptr && r->Adjacent[3] != nullptr) break;
		}

		for (do_ = bbFirst<Doors>(); do_ != nullptr; do_ = bbAfter(do_)) {
			if (do_->KeyCard == 0 && do_->Code == "") {
				if (bbEq(EntityZ(do_->frameobj, 1), r->z)) {
					if (bbEq(EntityX(do_->frameobj, 1), r->x + 4.0f)) {
						r->AdjDoor[0] = do_;
					} else if (bbEq(EntityX(do_->frameobj, 1), r->x - 4.0f)) {
						r->AdjDoor[2] = do_;
					}
				} else if (bbEq(EntityX(do_->frameobj, 1), r->x)) {
					if (bbEq(EntityZ(do_->frameobj, 1), r->z + 4.0f)) {
						r->AdjDoor[3] = do_;
					} else if (bbEq(EntityZ(do_->frameobj, 1), r->z - 4.0f)) {
						r->AdjDoor[1] = do_;
					}
				}
			}
		}
	}

	if (PlayerRoom->RoomTemplate->Name == "dimension1499") {
		BlinkTimer = -1.0f;
		ShouldEntitiesFall = 0;
		PlayerRoom = NTF_1499PrevRoom;
		UpdateDoors();
		UpdateRooms();
		for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
			it->disttimer = 0.0f;
		}
	}

	if (Collider != 0) {
		if (PlayerRoom != nullptr) {
			ShowEntity(PlayerRoom->obj);
		}
		ShowEntity(Collider);
		TeleportEntity(Collider, EntityX(Collider), EntityY(Collider) + 0.5f, EntityZ(Collider), 0.3f, 1);
		if (PlayerRoom != nullptr) {
			HideEntity(PlayerRoom->obj);
		}
	}

	UpdateDoorsTimer = 0.0f;

	dumpWorld("load");
	CatchErrors("LoadGame");
}

void LoadGameQuick(std::string file) {
	int tex = 0, found = 0, level = 0, temp2 = 0, red = 0, green = 0, blue = 0, a = 0, nt = 0, j = 0;
	bbRef<NPCs> n2;
	float lx = 0.0f, ly = 0.0f, lz = 0.0f, dist = 0.0f, dist2 = 0.0f;
	bbRef<ItemTemplates> itt;
	bbRef<Items> ij;
	bbRef<Rooms> closestroom;
	bbRef<SecurityCams> sc;
	std::string version = "";

	CatchErrors("Uncaught (LoadGameQuick)");
	DebugLog("---------------------------------------------------------------------------");

	DebugHUD = 0;
	GameSaved = 1;
	NoTarget = 0;
	InfiniteStamina = 0;
	IsZombie = 0;
	DeafPlayer = 0;
	DeafTimer = 0.0f;
	UnableToMove = 0;
	Msg = "";
	SelectedEnding = "";

	PositionEntity(Collider, 0.0f, 1000.0f, 0.0f, 1);
	ResetEntity(Collider);

	float x = 0.0f, y = 0.0f, z = 0.0f;
	int i = 0, temp = 0;
	std::string strtemp;
	int id = 0;
	float player_x = 0.0f, player_y = 0.0f, player_z = 0.0f;
	bbRef<Rooms> r;
	bbRef<NPCs> n;
	bbRef<Doors> do_;
	int f = ReadFile(file + "save.txt");

	strtemp = ReadString(f);
	strtemp = ReadString(f);

	DropSpeed = -0.1f;
	HeadDropSpeed = 0.0f;
	Shake = 0.0f;
	CurrSpeed = 0.0f;

	HeartBeatVolume = 0.0f;

	CameraShake = 0.0f;
	Shake = 0.0f;
	LightFlash = 0.0f;
	BlurTimer = 0.0f;

	KillTimer = 0.0f;
	FallTimer = 0.0f;
	MenuOpen = 0;

	GodMode = 0;
	NoClip = 0;

	PlayTime = ReadInt(f);

	// HideEntity Head
	HideEntity(Collider);

	x = ReadFloat(f);
	y = ReadFloat(f);
	z = ReadFloat(f);
	PositionEntity(Collider, x, y + 0.05f, z);
	// ResetEntity(Collider)

	ShowEntity(Collider);

	x = ReadFloat(f);
	y = ReadFloat(f);
	z = ReadFloat(f);
	PositionEntity(Head, x, y + 0.05f, z);
	ResetEntity(Head);

	AccessCode = bbInt(ReadString(f));

	x = ReadFloat(f);
	y = ReadFloat(f);
	RotateEntity(Collider, x, y, 0.0f, 0);

	strtemp = ReadString(f);
	version = strtemp;

	BlinkTimer = ReadFloat(f);
	BlinkEffect = ReadFloat(f);
	BlinkEffectTimer = ReadFloat(f);

	DeathTimer = float(ReadInt(f));
	BlurTimer = float(ReadInt(f));
	HealTimer = ReadFloat(f);

	Crouch = ReadByte(f);

	Stamina = ReadFloat(f);
	StaminaEffect = ReadFloat(f);
	StaminaEffectTimer = ReadFloat(f);

	EyeStuck = ReadFloat(f);
	EyeIrritation = ReadFloat(f);

	Injuries = ReadFloat(f);
	Bloodloss = ReadFloat(f);

	PrevInjuries = ReadFloat(f);
	PrevBloodloss = ReadFloat(f);

	DeathMSG = ReadString(f);

	for (i = 0; i <= 5; i++) {
		SCP1025state[i] = ReadFloat(f);
	}

	VomitTimer = ReadFloat(f);
	Vomit = ReadByte(f);
	CameraShakeTimer = ReadFloat(f);
	Infect = ReadFloat(f);

	int difficultyIndex = ReadByte(f);
	SelectedDifficulty = difficulties(difficultyIndex);
	if (difficultyIndex == CUSTOM) {
		SelectedDifficulty->aggressiveNPCs = ReadByte(f);
		SelectedDifficulty->permaDeath = ReadByte(f);
		SelectedDifficulty->saveType = ReadByte(f);
		SelectedDifficulty->otherFactors = ReadByte(f);
	}

	MonitorTimer = ReadFloat(f);

	Sanity = ReadFloat(f);

	WearingGasMask = ReadByte(f);
	WearingVest = ReadByte(f);
	WearingHazmat = ReadByte(f);

	WearingNightVision = ReadByte(f);
	Wearing1499 = ReadByte(f);
	NTF_1499PrevX = ReadFloat(f);
	NTF_1499PrevY = ReadFloat(f);
	NTF_1499PrevZ = ReadFloat(f);
	NTF_1499X = ReadFloat(f);
	NTF_1499Y = ReadFloat(f);
	NTF_1499Z = ReadFloat(f);
	float r1499_x = ReadFloat(f);
	float r1499_z = ReadFloat(f);

	SuperMan = ReadByte(f);
	SuperManTimer = ReadFloat(f);
	LightsOn = ReadByte(f);

	RandomSeed = ReadString(f);

	SecondaryLightOn = ReadFloat(f);
	PrevSecondaryLightOn = ReadFloat(f);
	RemoteDoorOn = ReadByte(f);
	SoundTransmission = ReadByte(f);
	Contained106 = ReadByte(f);

	for (i = 0; i <= MAXACHIEVEMENTS - 1; i++) {
		Achievements(i) = ReadByte(f);
	}
	RefinedItems = ReadInt(f);

	MapWidth = ReadInt(f);
	MapHeight = ReadInt(f);
	DebugLog(bbStr(MapWidth));
	DebugLog(bbStr(MapHeight));
	for (x = 0.0f; x <= float(MapWidth); x += 1.0f) {
		for (y = 0.0f; y <= float(MapHeight); y += 1.0f) {
			MapTemp(bbInt(x), bbInt(y)) = ReadInt(f);
			MapFound(bbInt(x), bbInt(y)) = ReadByte(f);
		}
	}

	if (ReadInt(f) != 113) RuntimeError("Couldn't load the game, save file corrupted (error 2.5)");

	for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
		RemoveNPC(n);
	}

	temp = ReadInt(f);
	for (i = 1; i <= temp; i++) {
		int NPCtype = ReadByte(f);
		x = ReadFloat(f);
		y = ReadFloat(f);
		z = ReadFloat(f);

		n = CreateNPC(NPCtype, x, y, z);
		switch (NPCtype) {
			case NPCtype173: {
				Curr173 = n;
				break;
			}
			case NPCtypeOldMan: {
				Curr106 = n;
				break;
			}
			case NPCtype096: {
				Curr096 = n;
				break;
			}
			case NPCtype5131: {
				Curr5131 = n;
				break;
			}
		}

		x = ReadFloat(f);
		y = ReadFloat(f);
		z = ReadFloat(f);
		RotateEntity(n->Collider, x, y, z);

		n->State = ReadFloat(f);
		n->State2 = ReadFloat(f);
		n->State3 = ReadFloat(f);
		n->PrevState = ReadInt(f);

		n->Idle = float(ReadByte(f));
		n->LastDist = ReadFloat(f);
		n->LastSeen = ReadInt(f);
		n->SeenTimer = float(n->LastSeen); // SCP-939's countdown

		n->CurrSpeed = float(ReadInt(f));
		n->Angle = ReadFloat(f);
		n->Reload = ReadFloat(f);

		ForceSetNPCID(n, ReadInt(f));
		n->TargetID = ReadInt(f);

		n->EnemyX = ReadFloat(f);
		n->EnemyY = ReadFloat(f);
		n->EnemyZ = ReadFloat(f);

		n->texture = ReadString(f);
		if (n->texture != "") {
			tex = LoadTexture_Strict(n->texture);
			EntityTexture(n->obj, tex);
		}

		float frame = ReadFloat(f);
		switch (NPCtype) {
			case NPCtypeOldMan:
			case NPCtypeD:
			case NPCtype096:
			case NPCtypeMTF:
			case NPCtypeGuard:
			case NPCtype049:
			case NPCtypeZombie:
			case NPCtypeClerk: {
				SetAnimTime(n->obj, frame);
				break;
			}
		}

		n->Frame = frame;

		n->IsDead = ReadInt(f);
		n->PathX = ReadFloat(f);
		n->PathZ = ReadFloat(f);
		n->HP = ReadInt(f);
		n->Model = ReadString(f);
		n->ModelScaleX = ReadFloat(f);
		n->ModelScaleY = ReadFloat(f);
		n->ModelScaleZ = ReadFloat(f);
		if (n->Model != "") {
			FreeEntity(n->obj);
			n->obj = LoadAnimMesh_Strict(n->Model);
			ScaleEntity(n->obj, n->ModelScaleX, n->ModelScaleY, n->ModelScaleZ);
			SetAnimTime(n->obj, frame);
		}
		n->TextureID = ReadInt(f);
		if (n->TextureID > 0) {
			ChangeNPCTextureID(n, n->TextureID - 1);
			SetAnimTime(n->obj, frame);
		}
	}

	for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
		if (n->TargetID != 0) {
			for (n2 = bbFirst<NPCs>(); n2 != nullptr; n2 = bbAfter(n2)) {
				if (n2 != n) {
					if (n2->ID == n->TargetID) n->Target = n2;
				}
			}
		}
	}

	MTFtimer = ReadFloat(f);
	for (i = 0; i <= 6; i++) {
		strtemp = ReadString(f);
		if (strtemp != "a") {
			for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
				if (r->RoomTemplate->Name == strtemp) {
					MTFrooms[i] = r;
				}
			}
		}
		MTFroomState[i] = ReadInt(f);
	}

	if (ReadInt(f) != 632) RuntimeError("Couldn't load the game, save file corrupted (error 1)");

	room2gw_brokendoor = ReadInt(f);
	room2gw_x = ReadFloat(f);
	room2gw_z = ReadFloat(f);

	if (version == CompatibleNumber) {
		I_Zone->Transition[0] = ReadByte(f);
		I_Zone->Transition[1] = ReadByte(f);
		I_Zone->HasCustomForest = ReadByte(f);
		I_Zone->HasCustomMT = ReadByte(f);
	}

	temp = ReadInt(f);
	for (i = 1; i <= temp; i++) {
		int roomtemplateID = ReadInt(f);
		int angle = ReadInt(f);
		x = ReadFloat(f);
		y = ReadFloat(f);
		z = ReadFloat(f);

		found = ReadByte(f);

		level = ReadInt(f);

		temp2 = ReadByte(f);

		if (angle >= 360) {
			angle -= 360;
		}

		for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
			if (bbEq(r->x, x) && bbEq(r->z, z)) {
				break;
			}
		}

		for (x = 0.0f; x <= 11.0f; x += 1.0f) {
			id = ReadInt(f);
			if (id > 0) {
				for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
					if (n->ID == id) {
						r->NPC[bbInt(x)] = n;
						break;
					}
				}
			}
		}

		for (x = 0.0f; x <= 11.0f; x += 1.0f) {
			id = ReadByte(f);
			if (id == 2) {
				break;
			} else if (r->RoomTemplate->Name == "dimension1499") {
				// Levers[0] is a sound pivot and Levers[1] the blocker over the praying 1499-1 crowds, not levers:
				// consume the byte, do not tip them
			} else if (id == 1) {
				RotateEntity(r->Levers[bbInt(x)], 78.0f, EntityYaw(r->Levers[bbInt(x)]), 0.0f);
			} else {
				RotateEntity(r->Levers[bbInt(x)], -78.0f, EntityYaw(r->Levers[bbInt(x)]), 0.0f);
			}
		}

		if (ReadByte(f) == 1) { // this room has a grid
			for (y = 0.0f; y <= float(gridsz - 1); y += 1.0f) {
				for (x = 0.0f; x <= float(gridsz - 1); x += 1.0f) {
					ReadByte(f);
					ReadByte(f);
				}
			}
		} else { // this grid doesn't exist in the save
			if (r->grid != nullptr) {
				for (x = 0.0f; x <= float(gridsz - 1); x += 1.0f) {
					for (y = 0.0f; y <= float(gridsz - 1); y += 1.0f) {
						if (r->grid->Entities[bbInt(x + y * float(gridsz))] != 0) {
							FreeEntity(r->grid->Entities[bbInt(x + y * float(gridsz))]);
							r->grid->Entities[bbInt(x + y * float(gridsz))] = 0;
						}
						if (r->grid->waypoints[bbInt(x + y * float(gridsz))] != nullptr) {
							RemoveWaypoint(r->grid->waypoints[bbInt(x + y * float(gridsz))]);
							r->grid->waypoints[bbInt(x + y * float(gridsz))] = nullptr;
						}
					}
				}
				for (x = 0.0f; x <= 5.0f; x += 1.0f) {
					if (r->grid->Meshes[bbInt(x)] != 0) {
						FreeEntity(r->grid->Meshes[bbInt(x)]);
						r->grid->Meshes[bbInt(x)] = 0;
					}
				}
				bbDelete(r->grid);
				r->grid = nullptr;
			}
		}

		if (ReadByte(f) > 0) { // this room has a forest
			for (y = 0.0f; y <= float(gridsize - 1); y += 1.0f) {
				for (x = 0.0f; x <= float(gridsize - 1); x += 1.0f) {
					ReadByte(f);
				}
			}
			lx = ReadFloat(f);
			ly = ReadFloat(f);
			lz = ReadFloat(f);
		} else if (r->fr != nullptr) { // remove the old forest
			DestroyForest(r->fr);
			bbDelete(r->fr);
		}

		if (temp2 == 1) PlayerRoom = r;
	}

	for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
		if (bbEq(r->x, r1499_x) && bbEq(r->z, r1499_z)) {
			NTF_1499PrevRoom = r;
			break;
		}
	}

	// InitWayPoints()

	if (ReadInt(f) != 954) RuntimeError("Couldn't load the game, save file may be corrupted (error 2)");

	temp = ReadInt(f);

	for (i = 1; i <= temp; i++) {
		x = ReadFloat(f);
		y = ReadFloat(f);
		z = ReadFloat(f);

		int open = ReadByte(f);
		float openstate = ReadFloat(f);
		int locked = ReadByte(f);
		int autoclose = ReadByte(f);

		float objX = ReadFloat(f);
		float objZ = ReadFloat(f);

		float obj2X = ReadFloat(f);
		float obj2Z = ReadFloat(f);

		int timer = bbInt(ReadFloat(f));
		float timerstate = ReadFloat(f);

		int IsElevDoor = ReadByte(f);
		int MTFClose = ReadByte(f);

		for (do_ = bbFirst<Doors>(); do_ != nullptr; do_ = bbAfter(do_)) {
			if (bbEq(EntityX(do_->frameobj, 1), x)) {
				if (bbEq(EntityZ(do_->frameobj, 1), z)) {
					if (bbEq(EntityY(do_->frameobj, 1), y)) {
						do_->open = open;
						do_->openstate = openstate;
						do_->locked = locked;
						do_->AutoClose = autoclose;
						do_->timer = timer;
						do_->timerstate = timerstate;
						do_->IsElevatorDoor = IsElevDoor;
						do_->MTFClose = MTFClose;

						PositionEntity(do_->obj, objX, EntityY(do_->obj), objZ, 1);
						if (do_->obj2 != 0) PositionEntity(do_->obj2, obj2X, EntityY(do_->obj2), obj2Z, 1);

						break;
					}
				}
			}
		}
	}

	if (ReadInt(f) != 1845) RuntimeError("Couldn't load the game, save file corrupted (error 3)");

	bbRef<Decals> d;
	for (d = bbFirst<Decals>(); d != nullptr; d = bbAfter(d)) {
		FreeEntity(d->obj);
		bbDelete(d);
	}

	temp = ReadInt(f);
	for (i = 1; i <= temp; i++) {
		id = ReadInt(f);
		x = ReadFloat(f);
		y = ReadFloat(f);
		z = ReadFloat(f);
		float pitch = ReadFloat(f);
		float yaw = ReadFloat(f);
		float roll = ReadFloat(f);
		d = CreateDecal(id, x, y, z, pitch, yaw, roll);
		d->blendmode = ReadByte(f);
		d->fx = ReadInt(f);

		d->Size = ReadFloat(f);
		d->Alpha = ReadFloat(f);
		d->AlphaChange = ReadFloat(f);
		d->Timer = ReadFloat(f);
		d->lifetime = ReadFloat(f);

		ScaleSprite(d->obj, d->Size, d->Size);
		EntityBlend(d->obj, d->blendmode);
		EntityFX(d->obj, d->fx);

		DebugLog("Created Decal @" + bbStr(x) + "," + bbStr(y) + "," + bbStr(z));
	}
	UpdateDecals();

	bbRef<Events> e;
	for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
		if (e->Sound != 0) FreeSound_Strict(e->Sound);
		bbDelete(e);
	}

	temp = ReadInt(f);
	for (i = 1; i <= temp; i++) {
		e = bbNew<Events>();
		e->EventName = ReadString(f);

		e->EventState = ReadFloat(f);
		e->EventState2 = ReadFloat(f);
		e->EventState3 = ReadFloat(f);
		x = ReadFloat(f);
		z = ReadFloat(f);
		for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
			if (bbEq(EntityX(r->obj), x) & bbEq(EntityZ(r->obj), z)) {
				// If e\EventName = "room2servers" Then Stop
				e->room = r;
				break;
			}
		}
		e->EventStr = ReadString(f);
		if (e->EventName == "alarm") {
			// A hacky fix for the case that the intro objects aren't loaded when they should
			// Altough I'm too lazy to add those objects there because at the time where you can save, those objects are already in the ground anyway - ENDSHN
			if (e->room->Objects[0] == 0) {
				e->room->Objects[0] = CreatePivot();
				e->room->Objects[1] = CreatePivot();
			}
		} else if (e->EventName == "room860") {
			if (bbEq(e->EventState, 1.0f)) {
				ShowEntity(e->room->fr->Forest_Pivot);
			}
		}
	}

	bbRef<Items> it;
	for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
		RemoveItem(it);
	}

	temp = ReadInt(f);
	for (i = 1; i <= temp; i++) {
		std::string ittName = ReadString(f);
		std::string tempName = ReadString(f);
		std::string Name = ReadString(f);

		if (tempName == "50ct") {
			ittName = "Quarter";
			tempName = "25ct";
		}

		x = ReadFloat(f);
		y = ReadFloat(f);
		z = ReadFloat(f);

		red = ReadByte(f);
		green = ReadByte(f);
		blue = ReadByte(f);
		float alpha = ReadFloat(f);

		it = CreateItem(ittName, tempName, x, y, z, red, green, blue, alpha);
		it->name = Name;

		EntityType(it->collider, HIT_ITEM);

		x = ReadFloat(f);
		y = ReadFloat(f);
		RotateEntity(it->collider, x, y, 0.0f);

		it->state = ReadFloat(f);
		it->Picked = ReadByte(f);
		if (it->Picked) HideEntity(it->collider);

		nt = ReadByte(f);
		if (nt == 1) SelectedItem = it;

		nt = ReadByte(f);
		if (nt < 66) {
			Inventory(nt) = it;
			ItemAmount++;
		}

		for (itt = bbFirst<ItemTemplates>(); itt != nullptr; itt = bbAfter(itt)) {
			if (itt->tempname == tempName) {
				if (itt->isAnim != 0) {
					SetAnimTime(it->model, ReadFloat(f));
					break;
				}
			}
		}
		it->invSlots = ReadByte(f);
		it->ID = ReadInt(f);

		if (it->ID > LastItemID) LastItemID = it->ID;

		if (ReadByte(f) == 0) {
			it->invimg = it->itemtemplate->invimg;
		} else {
			it->invimg = it->itemtemplate->invimg2;
		}
	}

	int o_i = 0;

	temp = ReadInt(f);
	for (i = 1; i <= temp; i++) {
		// OtherInv
		o_i = ReadInt(f);

		for (ij = bbFirst<Items>(); ij != nullptr; ij = bbAfter(ij)) {
			if (ij->ID == o_i) {
				it = ij;
				break;
			}
		}
		for (j = 0; j <= it->invSlots - 1; j++) {
			o_i = ReadInt(f);
			if (o_i != -1) {
				for (ij = bbFirst<Items>(); ij != nullptr; ij = bbAfter(ij)) {
					if (ij->ID == o_i) {
						it->SecondInv[j] = ij;
						break;
					}
				}
			}
		}
		// OtherInv End
	}
	for (itt = bbFirst<ItemTemplates>(); itt != nullptr; itt = bbAfter(itt)) {
		itt->found = ReadByte(f);
	}

	for (do_ = bbFirst<Doors>(); do_ != nullptr; do_ = bbAfter(do_)) {
		if (do_->room != nullptr) {
			dist = 20.0f;
			for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
				dist2 = EntityDistance(r->obj, do_->obj);
				if (dist2 < dist) {
					dist = dist2;
					closestroom = r;
				}
			}
			do_->room = closestroom;
		}
	}

	// If ReadInt(f) <> 994 Then RuntimeError("Couldn't load the game, save file corrupted (error 4)")

	if (ReadInt(f) != 994) {
		UsedConsole = 1;
		DebugLog("Used Console");
	}

	if (0) {
		closestroom = nullptr;
		dist = 30.0f;
		for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
			dist2 = EntityDistance(r->obj, Collider);
			if (dist2 < dist) {
				dist = dist2;
				closestroom = r;
			}
		}

		if (closestroom != nullptr) PlayerRoom = closestroom;
	}

	// This will hopefully fix the 895 crash bug after the player died by it's sanity effect and then quickloaded the game - ENDSHN
	for (sc = bbFirst<SecurityCams>(); sc != nullptr; sc = bbAfter(sc)) {
		sc->PlayerState = 0;
	}
	EntityTexture(NVOverlay, NVTexture);
	RestoreSanity = 1;

	CameraFogFar = ReadFloat(f);
	StoredCameraFogFar = ReadFloat(f);
	if (bbEq(CameraFogFar, 0.0f)) {
		CameraFogFar = 6.0f;
	}
	I_427->Using = ReadByte(f);
	I_427->Timer = ReadFloat(f);

	if (version == "1.3.10") {
		I_Zone->Transition[0] = ReadByte(f);
		I_Zone->Transition[1] = ReadByte(f);
		I_Zone->HasCustomForest = ReadByte(f);
		I_Zone->HasCustomMT = ReadByte(f);
	}

	Wearing714 = ReadByte(f);
	CloseFile(f);

	if (Collider != 0) {
		if (PlayerRoom != nullptr) {
			ShowEntity(PlayerRoom->obj);
		}
		ShowEntity(Collider);
		TeleportEntity(Collider, EntityX(Collider), EntityY(Collider) + 0.5f, EntityZ(Collider), 0.3f, 1);
		if (PlayerRoom != nullptr) {
			HideEntity(PlayerRoom->obj);
		}
	}

	UpdateDoorsTimer = 0.0f;

	// Free some entities that could potentially cause memory leaks (for the endings)
	// This is only required for the LoadGameQuick function, as the other one is from the menu where everything is already deleted anyways
	float xtemp = 0.0f, ztemp = 0.0f;
	if (Sky != 0) {
		FreeEntity(Sky);
		Sky = 0;
	}
	for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
		if (r->RoomTemplate->Name == "gatea") {
			if (r->Objects[0] != 0) {
				FreeEntity(r->Objects[0]);
				r->Objects[0] = 0;
				xtemp = EntityX(r->Objects[9], 1);
				ztemp = EntityZ(r->Objects[9], 1);
				FreeEntity(r->Objects[9]);
				r->Objects[9] = 0;
				r->Objects[10] = 0; // r\Objects[10] is already deleted because it is a parent object to r\Objects[9] which is already deleted a line before
				// Readding this object, as it is originally inside the "FillRoom" function but gets deleted when it loads GateA
				r->Objects[9] = CreatePivot();
				PositionEntity(r->Objects[9], xtemp, r->y + 992.0f * RoomScale, ztemp, 1);
				EntityParent(r->Objects[9], r->obj);
				// The GateA wall pieces
				xtemp = EntityX(r->Objects[13], 1);
				ztemp = EntityZ(r->Objects[13], 1);
				FreeEntity(r->Objects[13]);
				r->Objects[13] = LoadMesh_Strict("GFX\\map\\gateawall1.b3d", r->obj);
				PositionEntity(r->Objects[13], xtemp, r->y - 1045.0f * RoomScale, ztemp, 1);
				EntityColor(r->Objects[13], 25.0f, 25.0f, 25.0f);
				EntityType(r->Objects[13], HIT_MAP);
				xtemp = EntityX(r->Objects[14], 1);
				ztemp = EntityZ(r->Objects[14], 1);
				FreeEntity(r->Objects[14]);
				r->Objects[14] = LoadMesh_Strict("GFX\\map\\gateawall2.b3d", r->obj);
				PositionEntity(r->Objects[14], xtemp, r->y - 1045.0f * RoomScale, ztemp, 1);
				EntityColor(r->Objects[14], 25.0f, 25.0f, 25.0f);
				EntityType(r->Objects[14], HIT_MAP);
			}
			if (r->Objects[12] != 0) {
				FreeEntity(r->Objects[12]);
				r->Objects[12] = 0;
				FreeEntity(r->Objects[17]);
				r->Objects[17] = 0;
			}
		} else if (r->RoomTemplate->Name == "exit1") {
			if (r->Objects[0] != 0) {
				xtemp = EntityX(r->Objects[0], 1);
				ztemp = EntityZ(r->Objects[0], 1);
				FreeEntity(r->Objects[0]);
				r->Objects[0] = 0;
				r->Objects[0] = CreatePivot(r->obj);
				PositionEntity(r->Objects[0], xtemp, 9767.0f * RoomScale, ztemp, 1);
			}
		}
	}
	// Resetting some stuff (those get changed when going to the endings)
	CameraFogMode(Camera, 1);
	HideDistance = 15.0f;

	dumpWorld("quick load");
	CatchErrors("LoadGameQuick");
}

void LoadSaveGames() {
	int myDir = 0, i = 0, j = 0;
	std::string file;
	CatchErrors("Uncaught (LoadSaveGames)");
	SaveGameAmount = 0;
	if (FileType(SavePath) == 1) RuntimeError("Can't create dir " + Chr(34) + SavePath + Chr(34));
	if (FileType(SavePath) == 0) CreateDir(SavePath);
	myDir = ReadDir(SavePath);
	for (;;) {
		file = NextFile(myDir);
		if (file == "") break;
		if (FileType(SavePath + "\\" + file) == 2) {
			if (file != "." && file != "..") {
				if (FileType(SavePath + file + "\\save.txt") > 0) {
					SaveGameAmount++;
				}
			}
		}
	}
	CloseDir(myDir);

	SaveGames.dim(SaveGameAmount + 1);

	myDir = ReadDir(SavePath);
	i = 0;
	for (;;) {
		file = NextFile(myDir);
		if (file == "") break;
		if (FileType(SavePath + "\\" + file) == 2) {
			if (file != "." && file != "..") {
				if (FileType(SavePath + file + "\\save.txt") > 0) {
					SaveGames(i) = file;
					i++;
				}
			}
		}
	}
	CloseDir(myDir);

	SaveGameTime.dim(SaveGameAmount + 1);
	SaveGameDate.dim(SaveGameAmount + 1);
	SaveGameVersion.dim(SaveGameAmount + 1);
	for (i = 1; i <= SaveGameAmount; i++) {
		DebugLog(SavePath + SaveGames(i - 1) + "\\save.txt");
		int f = ReadFile(SavePath + SaveGames(i - 1) + "\\save.txt");
		SaveGameTime(i - 1) = ReadString(f);
		SaveGameDate(i - 1) = ReadString(f);
		// Skip all data until the CompatibleVersion number
		ReadInt(f);
		for (j = 0; j <= 5; j++) {
			ReadFloat(f);
		}
		ReadString(f);
		ReadFloat(f);
		ReadFloat(f);
		// End Skip
		SaveGameVersion(i - 1) = ReadString(f);

		CloseFile(f);
	}

	CatchErrors("LoadSaveGames");
}

void LoadSavedMaps() {
	CatchErrors("Uncaught (LoadSavedMaps)");
	int i = 0, Dir = 0;
	std::string file;

	for (i = 0; i <= SavedMapsAmount; i++) {
		SavedMaps(i) = "";
		SavedMapsAuthor(i) = "";
	}
	SavedMapsAmount = 0;

	Dir = ReadDir("Map Creator\\Maps");
	for (;;) {
		file = NextFile(Dir);

		DebugLog(file);

		if (file == "") break;
		DebugLog(CurrentDir() + "Map Creator\\Maps\\" + file);
		if (FileType(CurrentDir() + "Map Creator\\Maps\\" + file) == 1) {
			if (file != "." && file != "..") {
				if ((Right(file, 6) == "cbmap2") | (Right(file, 5) == "cbmap")) {
					SavedMapsAmount++;
				}
			}
		}
	}
	CloseDir(Dir);

	SavedMaps.dim(SavedMapsAmount + 1);
	SavedMapsAuthor.dim(SavedMapsAmount + 1);

	i = 0;
	Dir = ReadDir("Map Creator\\Maps");
	for (;;) {
		file = NextFile(Dir);

		DebugLog(file);

		if (file == "") break;
		DebugLog(CurrentDir() + "Map Creator\\Maps\\" + file);
		if (FileType(CurrentDir() + "Map Creator\\Maps\\" + file) == 1) {
			if (file != "." && file != "..") {
				if ((Right(file, 6) == "cbmap2") | (Right(file, 5) == "cbmap")) {
					SavedMaps(i) = file;
					if (Right(file, 6) == "cbmap2") {
						int f = ReadFile("Map Creator\\Maps\\" + file);
						SavedMapsAuthor(i) = ReadLine(f);
						CloseFile(f);
					} else {
						SavedMapsAuthor(i) = "[Unknown]";
					}
					i++;
				}
			}
		}
	}
	CloseDir(Dir);
	CatchErrors("LoadSavedMaps");
}

void LoadMap(std::string file) {
	bbRef<Forest> fr;
	bbRef<Rooms> r2;
	CatchErrors("Uncaught (LoadMap)");
	int f = 0, x = 0, y = 0;
	std::string name;
	int angle = 0;
	float prob = 0.0f;
	bbRef<Rooms> r;
	bbRef<RoomTemplates> rt;
	bbRef<Events> e;
	int roomamount = 0, forestpieceamount = 0, mtpieceamount = 0, i = 0;

	f = ReadFile(file);
	DebugLog(file);

	MapTemp.dim(MapWidth + 1, MapHeight + 1);
	MapFound.dim(MapWidth + 1, MapHeight + 1);
	CoffinDistance = 100.0f;

	for (x = 0; x <= MapWidth + 1; x++) {
		for (y = 0; y <= MapHeight + 1; y++) {
			MapTemp(x, y) = 0;
			MapFound(x, y) = 0;
		}
	}

	if (Right(file, 6) == "cbmap2") {
		ReadLine(f);
		ReadLine(f);
		I_Zone->Transition[0] = ReadByte(f);
		I_Zone->Transition[1] = ReadByte(f);
		roomamount = ReadInt(f);
		forestpieceamount = ReadInt(f);
		mtpieceamount = ReadInt(f);

		// a map without forest or tunnel pieces gets the generated ones, also after a custom map that had them
		I_Zone->HasCustomForest = int(forestpieceamount > 0);
		I_Zone->HasCustomMT = int(mtpieceamount > 0);

		// Facility rooms
		for (i = 0; i <= roomamount - 1; i++) {
			r = nullptr; // an unknown room name must not attach its event to the previous room
			x = ReadByte(f);
			y = ReadByte(f);
			name = Lower(ReadString(f));

			angle = bbInt(float(ReadByte(f)) * 90.0f);

			DebugLog(bbStr(x) + ", " + bbStr(y) + ": " + name);
			DebugLog("angle: " + bbStr(angle));

			for (rt = bbFirst<RoomTemplates>(); rt != nullptr; rt = bbAfter(rt)) {
				if (Lower(rt->Name) == name) {
					r = CreateRoom(0, rt->Shape, float(MapWidth - x) * 8.0f, 0.0f, float(y) * 8.0f, name);
					DebugLog("createroom");

					r->angle = angle;
					if (r->angle != 90 && r->angle != 270) {
						r->angle += 180;
					}
					r->angle = bbInt(WrapAngle(float(r->angle)));

					TurnEntity(r->obj, 0.0f, float(r->angle), 0.0f);

					MapTemp(MapWidth - x, y) = 1;

					break;
				}
			}

			name = ReadString(f);
			prob = ReadFloat(f);

			if (r != nullptr) {
				if (prob > 0.0f) {
					if (Rnd(0.0f, 1.0f) <= prob) {
						e = bbNew<Events>();
						e->EventName = name;
						e->room = r;
					}
				} else if (bbEq(prob, 0.0f) && name != "") {
					e = bbNew<Events>();
					e->EventName = name;
					e->room = r;
				}
			}
		}

		bbRef<Rooms> ForestRoom;
		for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
			if (r->RoomTemplate->Name == "room860") {
				ForestRoom = r;
				break;
			}
		}

		if (ForestRoom != nullptr && forestpieceamount > 0) {
			fr = bbNew<Forest>();
		}

		// Forest rooms
		for (i = 0; i <= forestpieceamount - 1; i++) {
			x = ReadByte(f);
			y = ReadByte(f);
			name = Lower(ReadString(f));

			angle = ReadByte(f);

			DebugLog(bbStr(x) + ", " + bbStr(y) + ": " + name);
			DebugLog("angle: " + bbStr(angle));

			if (angle != 0 && angle != 2) {
				angle += 2;
			}
			angle++;
			if (angle > 3) {
				angle = angle % 4;
			}

			x = gridsize - 1 - x;

			if (fr != nullptr) {
				// 1,2,3,4 = ROOM1
				// 5,6,7,8 = ROOM2
				// 9,10,11,12 = ROOM2C
				// 13,14,15,16 = ROOM3
				// 17,18,19,20 = ROOM4
				// 21,22,23,24 = DOORROOM
				if (name == "scp-860-1 endroom") {
					fr->grid[y * gridsize + x] = 1 + angle;
				} else if (name == "scp-860-1 path") {
					fr->grid[y * gridsize + x] = 5 + angle;
				} else if (name == "scp-860-1 corner") {
					fr->grid[y * gridsize + x] = 9 + angle;
				} else if (name == "scp-860-1 t-shaped path") {
					fr->grid[y * gridsize + x] = 13 + angle;
				} else if (name == "scp-860-1 4-way path") {
					fr->grid[y * gridsize + x] = 17 + angle;
				} else if (name == "scp-860-1 door") {
					fr->grid[y * gridsize + x] = 21 + angle;
				}
				DebugLog("created forest piece " + Chr(34) + name + Chr(34) + " successfully");
			}
		}

		if (fr != nullptr) {
			ForestRoom->fr = fr;
			PlaceForest_MapCreator(ForestRoom->fr, ForestRoom->x, ForestRoom->y + 30.0f, ForestRoom->z, ForestRoom);
		}

		bbRef<Rooms> MTRoom;
		for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
			if (r->RoomTemplate->Name == "room2tunnel") {
				MTRoom = r;
				break;
			}
		}

		if (MTRoom != nullptr && mtpieceamount > 0) {
			MTRoom->grid = bbNew<Grids>();
		}

		// Maintenance tunnels rooms
		for (i = 0; i <= mtpieceamount - 1; i++) {
			x = ReadByte(f);
			y = ReadByte(f);
			name = Lower(ReadString(f));

			angle = ReadByte(f);

			DebugLog(bbStr(x) + ", " + bbStr(y) + ": " + name);
			DebugLog("angle: " + bbStr(angle));

			if (angle != 1 && angle != 3) {
				angle += 2;
			}
			if (name == "maintenance tunnel corner" || name == "maintenance tunnel t-shaped room") {
				angle += 3;
			}
			if (angle > 3) {
				angle = angle % 4;
			}

			x = gridsz - 1 - x;

			if (MTRoom != nullptr) {
				if (name == "maintenance tunnel endroom") {
					MTRoom->grid->grid[x + y * gridsz] = ROOM1;
				} else if (name == "maintenance tunnel corridor") {
					MTRoom->grid->grid[x + y * gridsz] = ROOM2;
				} else if (name == "maintenance tunnel corner") {
					MTRoom->grid->grid[x + y * gridsz] = ROOM2C;
				} else if (name == "maintenance tunnel t-shaped room") {
					MTRoom->grid->grid[x + y * gridsz] = ROOM3;
				} else if (name == "maintenance tunnel 4-way room") {
					MTRoom->grid->grid[x + y * gridsz] = ROOM4;
				} else if (name == "maintenance tunnel elevator") {
					MTRoom->grid->grid[x + y * gridsz] = ROOM4 + 1;
				} else if (name == "maintenance tunnel generator room") {
					MTRoom->grid->grid[x + y * gridsz] = ROOM4 + 2;
				}
				MTRoom->grid->angles[x + y * gridsz] = angle;
				DebugLog("created mtunnel piece " + Chr(34) + name + Chr(34) + " successfully");
			}
		}

		// If MTRoom<>Null Then
		//	PlaceGrid_MapCreator(MTRoom)
		// EndIf
	} else {
		I_Zone->Transition[0] = 13;
		I_Zone->Transition[1] = 7;
		I_Zone->HasCustomForest = 0;
		I_Zone->HasCustomMT = 0;
		while (!Eof(f)) {
			r = nullptr; // an unknown room name must not attach its event to the previous room
			x = ReadByte(f);
			y = ReadByte(f);
			name = Lower(ReadString(f));

			angle = bbInt(float(ReadByte(f)) * 90.0f);

			DebugLog(bbStr(x) + ", " + bbStr(y) + ": " + name);
			DebugLog("angle: " + bbStr(angle));

			for (rt = bbFirst<RoomTemplates>(); rt != nullptr; rt = bbAfter(rt)) {
				if (Lower(rt->Name) == name) {
					r = CreateRoom(0, rt->Shape, float(MapWidth - x) * 8.0f, 0.0f, float(y) * 8.0f, name);
					DebugLog("createroom");

					r->angle = angle;
					if (r->angle != 90 && r->angle != 270) {
						r->angle += 180;
					}
					r->angle = bbInt(WrapAngle(float(r->angle)));

					TurnEntity(r->obj, 0.0f, float(r->angle), 0.0f);

					MapTemp(MapWidth - x, y) = 1;

					break;
				}
			}

			name = ReadString(f);
			prob = ReadFloat(f);

			if (r != nullptr) {
				if (prob > 0.0f) {
					if (Rnd(0.0f, 1.0f) <= prob) {
						e = bbNew<Events>();
						e->EventName = name;
						e->room = r;
					}
				} else if (bbEq(prob, 0.0f) && name != "") {
					e = bbNew<Events>();
					e->EventName = name;
					e->room = r;
				}
			}
		}
	}

	CloseFile(f);

	int temp = 0, zone = 0;
	float spacing = 8.0f;
	int shouldSpawnDoor = 0;
	bbRef<Doors> d;
	for (y = MapHeight; y >= 0; y--) {
		if (y < I_Zone->Transition[1]) {
			zone = 3;
		} else if (y >= I_Zone->Transition[1] && y < I_Zone->Transition[0]) {
			zone = 2;
		} else {
			zone = 1;
		}

		for (x = MapWidth; x >= 0; x--) {
			if (MapTemp(x, y) > 0) {
				if (zone == 2) {
					temp = 2;
				} else {
					temp = 0;
				}

				for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
					r->angle = bbInt(WrapAngle(float(r->angle)));
					if (bbInt(r->x / 8.0f) == x && bbInt(r->z / 8.0f) == y) {
						shouldSpawnDoor = 0;
						switch (r->RoomTemplate->Shape) {
							case ROOM1: {
								if (r->angle == 90) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							case ROOM2: {
								if (r->angle == 90 || r->angle == 270) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							case ROOM2C: {
								if (r->angle == 0 || r->angle == 90) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							case ROOM3: {
								if (r->angle == 0 || r->angle == 180 || r->angle == 90) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							default: {
								shouldSpawnDoor = 1;
							}
						}
						if (shouldSpawnDoor) {
							if (x + 1 < MapWidth + 1) {
								if (MapTemp(x + 1, y) > 0) {
									d = CreateDoor(r->zone, float(x) * spacing + spacing / 2.0f, 0.0f, float(y) * spacing, 90.0f, r, bbInt(Max(float(Rand(-3, 1)), 0.0f)), temp);
									r->AdjDoor[0] = d;
								}
							}
						}

						shouldSpawnDoor = 0;
						switch (r->RoomTemplate->Shape) {
							case ROOM1: {
								if (r->angle == 180) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							case ROOM2: {
								if (r->angle == 0 || r->angle == 180) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							case ROOM2C: {
								if (r->angle == 180 || r->angle == 90) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							case ROOM3: {
								if (r->angle == 180 || r->angle == 90 || r->angle == 270) {
									shouldSpawnDoor = 1;
								}
								break;
							}
							default: {
								shouldSpawnDoor = 1;
							}
						}
						if (shouldSpawnDoor) {
							if (y + 1 < MapHeight + 1) {
								if (MapTemp(x, y + 1) > 0) {
									d = CreateDoor(r->zone, float(x) * spacing, 0.0f, float(y) * spacing + spacing / 2.0f, 0.0f, r, bbInt(Max(float(Rand(-3, 1)), 0.0f)), temp);
									r->AdjDoor[3] = d;
								}
							}
						}

						break;
					}
				}
			}
		}
	}

	// r = CreateRoom(0, ROOM1, 8, 0, (MapHeight-1) * 8, "173")
	// r = CreateRoom(0, ROOM1, (MapWidth-1) * 8, 0, (MapHeight-1) * 8, "pocketdimension")
	// r = CreateRoom(0, ROOM1, 0, 0, 8, "gatea")
	if (IntroEnabled) r = CreateRoom(0, ROOM1, 8.0f, 0.0f, float((MapHeight + 2) * 8), "173");
	r = CreateRoom(0, ROOM1, float((MapWidth + 2) * 8), 0.0f, float((MapHeight + 2) * 8), "pocketdimension");
	r = CreateRoom(0, ROOM1, 0.0f, 500.0f, -16.0f, "gatea");
	r = CreateRoom(0, ROOM1, -16.0f, 800.0f, 0.0f, "dimension1499");

	CreateEvent("173", "173", 0);
	CreateEvent("pocketdimension", "pocketdimension", 0);
	CreateEvent("gatea", "gatea", 0);
	CreateEvent("dimension1499", "dimension1499", 0);

	for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
		r->Adjacent[0] = nullptr;
		r->Adjacent[1] = nullptr;
		r->Adjacent[2] = nullptr;
		r->Adjacent[3] = nullptr;
		for (r2 = bbFirst<Rooms>(); r2 != nullptr; r2 = bbAfter(r2)) {
			if (r != r2) {
				if (bbEq(r2->z, r->z)) {
					if (bbEq(r2->x, r->x + 8.0f)) {
						r->Adjacent[0] = r2;
						if (r->AdjDoor[0] == nullptr) r->AdjDoor[0] = r2->AdjDoor[2];
					} else if (bbEq(r2->x, r->x - 8.0f)) {
						r->Adjacent[2] = r2;
						if (r->AdjDoor[2] == nullptr) r->AdjDoor[2] = r2->AdjDoor[0];
					}
				} else if (bbEq(r2->x, r->x)) {
					if (bbEq(r2->z, r->z - 8.0f)) {
						r->Adjacent[1] = r2;
						if (r->AdjDoor[1] == nullptr) r->AdjDoor[1] = r2->AdjDoor[3];
					} else if (bbEq(r2->z, r->z + 8.0f)) {
						r->Adjacent[3] = r2;
						if (r->AdjDoor[3] == nullptr) r->AdjDoor[3] = r2->AdjDoor[1];
					}
				}
			}
			if (r->Adjacent[0] != nullptr && r->Adjacent[1] != nullptr && r->Adjacent[2] != nullptr && r->Adjacent[3] != nullptr) break;
		}
	}

	for (x = 0; x <= MapWidth + 1; x++) {
		for (y = 0; y <= MapHeight + 1; y++) {
			if (MapTemp(x, y) > 0) {
				DebugLog("MapTemp(" + bbStr(x) + "," + bbStr(y) + ") = True");
			} else {
				DebugLog("MapTemp(" + bbStr(x) + "," + bbStr(y) + ") = False");
			}
		}
	}

	dumpWorld("LoadMap");
	CatchErrors("LoadMap");
}

// ~IDEal Editor Parameters:
// ~C#Blitz3D
