#include "game.h"
#include "content/register_base.h"

// Item use hooks (docs/ARCHITECTURE.md 7.7): the SCPs and the rest.
// extract.py moves them here from the selected-item chain of DrawGUI (ui/hud.cpp) with
// tools/refactor/jobs/M29/use_scp.json. Each handler is the body of its branch, token for token.

static UseResult useRing(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (Wearing714 == 2) {
		Msg = "You removed the ring.";
		Wearing714 = 0;
	} else {
		// Achievements(Achv714)=True
		Msg = "You put on the ring.";
		Wearing714 = 2;
	}
	MsgTimer = 350.0f;
	SelectedItem = nullptr;
	return UseResult::Next;
}

static UseResult use1123(core::Ref<Item> &item, Game &g, HudScratch &s) {
	bbRef<Event> &e = s.e;
	if (!(Wearing714 == 1)) {
		if (PlayerRoom->roomTemplate->Name != "room1123") {
			ShowEntity(Light);
			LightFlash = 7.0f;
			PlaySound_Strict(LoadTempSound("SFX\\SCP\\1123\\Touch.ogg"));
			DeathMSG = "Subject D-9341 was shot dead after attempting to attack a member of Nine-Tailed Fox. Surveillance tapes show that the subject had been ";
			DeathMSG = DeathMSG + "wandering around the site approximately 9 minutes prior, shouting the phrase " + Chr(34) + "get rid of the four pests" + Chr(34);
			DeathMSG += " in chinese. SCP-1123 was found in [REDACTED] nearby, suggesting the subject had come into physical contact with it. How ";
			DeathMSG += "exactly SCP-1123 was removed from its containment chamber is still unknown.";
			Kill();
			return UseResult::EndHud;
		}
		for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
			if (e->EventName == "room1123") {
				if (bbEq(e->EventState, 0.0f)) {
					ShowEntity(Light);
					LightFlash = 3.0f;
					PlaySound_Strict(LoadTempSound("SFX\\SCP\\1123\\Touch.ogg"));
				}
				e->EventState = Max(1.0f, e->EventState);
				break;
			}
		}
	}
	return UseResult::Next;
}

static UseResult useScp513(core::Ref<Item> &item, Game &g, HudScratch &s) {
	PlaySound_Strict(LoadTempSound("SFX\\SCP\\513\\Bell1.ogg"));

	if (Curr5131 == nullptr) {
		Curr5131 = CreateNPC(NPCtype5131, 0.0f, 0.0f, 0.0f);
	}
	SelectedItem = nullptr;
	return UseResult::Next;
}

static UseResult useScp500(core::Ref<Item> &item, Game &g, HudScratch &s) {
	int &i = s.i;
	if (CanUseItem(0, 0, 1)) {
		GiveAchievement(Achv::Scp500);

		if (Infect > 0.0f) {
			Msg = "You swallowed the pill. Your nausea is fading.";
		} else {
			Msg = "You swallowed the pill.";
		}
		MsgTimer = 490.0f;

		DeathTimer = 0.0f;
		Infect = 0.0f;
		Stamina = 100.0f;
		for (i = 0; i <= 5; i++) {
			SCP1025state[i] = 0.0f;
		}
		if (StaminaEffect > 1.0f) {
			StaminaEffect = 1.0f;
			StaminaEffectTimer = 0.0f;
		}

		RemoveItem(SelectedItem);
		SelectedItem = nullptr;
	}
	return UseResult::Next;
}

static UseResult useScp1025(core::Ref<Item> &item, Game &g, HudScratch &s) {
	GiveAchievement(Achv::Scp1025);
	if (SelectedItem->itemtemplate->img == 0) {
		SelectedItem->state = float(Rand(0, 5));
		SelectedItem->itemtemplate->img = LoadImage_Strict("GFX\\items\\1025\\1025_" + bbStr(bbInt(SelectedItem->state)) + ".jpg");
		SelectedItem->itemtemplate->img = ResizeImage2(SelectedItem->itemtemplate->img, bbInt(float(ImageWidth(SelectedItem->itemtemplate->img)) * MenuScale), bbInt(float(ImageHeight(SelectedItem->itemtemplate->img)) * MenuScale));

		MaskImage(SelectedItem->itemtemplate->img, 255, 0, 255);
	}

	if (!Wearing714) SCP1025state[bbInt(SelectedItem->state)] = Max(1.0f, SCP1025state[bbInt(SelectedItem->state)]);

	DrawImage(SelectedItem->itemtemplate->img, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->img) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->img) >> 1));
	return UseResult::Next;
}

static UseResult useCup(core::Ref<Item> &item, Game &g, HudScratch &s) {
	int &i = s.i;
	float &x2 = s.x2;
	std::string &strtemp = s.strtemp;
	bbRef<Item> &it = s.it;
	if (CanUseItem(0, 0, 1)) {
		SelectedItem->name = Trim(Lower(SelectedItem->name));
		if (Left(SelectedItem->name, bbInt(Min(6.0f, float(Len(SelectedItem->name))))) == "cup of") {
			SelectedItem->name = Right(SelectedItem->name, Len(SelectedItem->name) - 7);
		} else if (Left(SelectedItem->name, bbInt(Min(8.0f, float(Len(SelectedItem->name))))) == "a cup of") {
			SelectedItem->name = Right(SelectedItem->name, Len(SelectedItem->name) - 9);
		}

		// the state of refined items is more than 1.0 (fine setting increases it by 1, very fine doubles it)
		x2 = SelectedItem->state + 1.0f;

		std::string iniStr = "DATA\\SCP-294.ini";

		int loc = GetINISectionLocation(iniStr, SelectedItem->name);

		// Stop

		strtemp = GetINIString2(iniStr, loc, "message");
		if (strtemp != "") {
			Msg = strtemp;
			MsgTimer = 420.0f;
		}

		int tmp3 = GetINIInt2(iniStr, loc, "lethal");
		if (tmp3 | GetINIInt2(iniStr, loc, "deathtimer")) {
			DeathMSG = GetINIString2(iniStr, loc, "deathmessage");
			if (GetINIInt2(iniStr, loc, "lethal")) Kill();
		}
		BlurTimer = float(GetINIInt2(iniStr, loc, "blur") * 70); // *temp
		if (bbEq(VomitTimer, 0.0f)) VomitTimer = float(GetINIInt2(iniStr, loc, "vomit"));
		CameraShakeTimer = bbFloat(GetINIString2(iniStr, loc, "camerashake"));
		Injuries = Max(Injuries + bbFloat(GetINIString2(iniStr, loc, "damage")), 0.0f); // *temp
		Bloodloss = Max(Bloodloss + float(GetINIInt2(iniStr, loc, "blood loss")), 0.0f); // *temp
		strtemp = GetINIString2(iniStr, loc, "sound");
		if (strtemp != "") {
			PlaySound_Strict(LoadTempSound(strtemp));
		}
		if (GetINIInt2(iniStr, loc, "stomachache")) SCP1025state[3] = 1.0f;

		DeathTimer = float(GetINIInt2(iniStr, loc, "deathtimer") * 70);

		BlinkEffect = bbFloat(GetINIString2(iniStr, loc, "blink effect", "1.0")) * x2;
		BlinkEffectTimer = bbFloat(GetINIString2(iniStr, loc, "blink effect timer", "1.0")) * x2;

		StaminaEffect = bbFloat(GetINIString2(iniStr, loc, "stamina effect", "1.0")) * x2;
		StaminaEffectTimer = bbFloat(GetINIString2(iniStr, loc, "stamina effect timer", "1.0")) * x2;

		strtemp = GetINIString2(iniStr, loc, "refusemessage");
		if (strtemp != "") {
			Msg = strtemp;
			MsgTimer = 420.0f;
		} else {
			it = CreateItem("Empty Cup", "emptycup", 0.0f, 0.0f, 0.0f);
			it->Picked = 1;
			for (i = 0; i <= MaxItemAmount - 1; i++) {
				if (Inventory(i) == SelectedItem) {
					Inventory(i) = it;
					break;
				}
			}
			EntityType(it->collider, HIT_ITEM);

			RemoveItem(SelectedItem);
		}

		SelectedItem = nullptr;
	}
	return UseResult::Next;
}

static UseResult useCigarette(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (CanUseItem(0, 0, 1)) {
		if (bbEq(SelectedItem->state, 0.0f)) {
			SelectedItem->state = 1.0f; // before the switch: cases 3 and 6 delete the item
			switch (Rand(6)) {
				case 1: {
					Msg = Chr(34) + "I don't have anything to light it with. Umm, what about that... Nevermind." + Chr(34);
					break;
				}
				case 2: {
					Msg = "You are unable to get lit.";
					break;
				}
				case 3: {
					Msg = Chr(34) + "I quit that a long time ago." + Chr(34);
					RemoveItem(SelectedItem);
					break;
				}
				case 4: {
					Msg = Chr(34) + "Even if I wanted one, I have nothing to light it with." + Chr(34);
					break;
				}
				case 5: {
					Msg = Chr(34) + "Could really go for one now... Wish I had a lighter." + Chr(34);
					break;
				}
				case 6: {
					Msg = Chr(34) + "Don't plan on starting, even at a time like this." + Chr(34);
					RemoveItem(SelectedItem);
					break;
				}
			}
		} else {
			Msg = "You are unable to get lit.";
		}

		MsgTimer = 350.0f;
	}
	return UseResult::Next;
}

static UseResult use420(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (CanUseItem(0, 0, 1)) {
		if (Wearing714 == 1) {
			Msg = Chr(34) + "DUDE WTF THIS SHIT DOESN'T EVEN WORK" + Chr(34);
		} else {
			Msg = Chr(34) + "MAN DATS SUM GOOD ASS SHIT" + Chr(34);
			Injuries = Max(Injuries - 0.5f, 0.0f);
			BlurTimer = 500.0f;
			GiveAchievement(Achv::Scp420);
			PlaySound_Strict(LoadTempSound("SFX\\Music\\420J.ogg"));
		}
		MsgTimer = 350.0f;
		RemoveItem(SelectedItem);
	}
	return UseResult::Next;
}

static UseResult use420s(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (CanUseItem(0, 0, 1)) {
		if (Wearing714 == 1) {
			Msg = Chr(34) + "DUDE WTF THIS SHIT DOESN'T EVEN WORK" + Chr(34);
		} else {
			DeathMSG = "Subject D-9341 found in a comatose state in [DATA REDACTED]. The subject was holding what appears to be a cigarette while smiling widely. ";
			DeathMSG += "Chemical analysis of the cigarette has been inconclusive, although it seems to contain a high concentration of an unidentified chemical ";
			DeathMSG += "whose molecular structure is remarkably similar to that of tetrahydrocannabinol.";
			Msg = Chr(34) + "UH WHERE... WHAT WAS I DOING AGAIN... MAN I NEED TO TAKE A NAP..." + Chr(34);
			KillTimer = -1.0f;
		}
		MsgTimer = 420.0f;
		RemoveItem(SelectedItem);
	}
	return UseResult::Next;
}

static UseResult useScp714(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (Wearing714 == 1) {
		Msg = "You removed the ring.";
		Wearing714 = 0;
	} else {
		GiveAchievement(Achv::Scp714);
		Msg = "You put on the ring.";
		Wearing714 = 1;
	}
	MsgTimer = 350.0f;
	SelectedItem = nullptr;
	return UseResult::Next;
}

static UseResult useScp1499(core::Ref<Item> &item, Game &g, HudScratch &s) {
	int &width = s.width;
	int &height = s.height;
	bbRef<Room> &r = s.r;
	int &x = s.x;
	int &y = s.y;
	int &i = s.i;
	bbRef<Event> &e = s.e;
	bbRef<Item> &it = s.it;
	if (WearingHazmat > 0) {
		Msg = "You are not able to wear SCP-1499 and a hazmat suit at the same time.";
		MsgTimer = 350.0f;
		SelectedItem = nullptr;
		return UseResult::EndHud;
	}

	CurrSpeed = CurveValue(0.0f, CurrSpeed, 5.0f);

	DrawImage(SelectedItem->itemtemplate->invimg, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));

	width = 300;
	height = 20;
	x = (GraphicWidth >> 1) - (width >> 1);
	y = (GraphicHeight >> 1) + 80;
	Rect(x, y, width + 4, height, 0);
	for (i = 1; i <= bbInt(float(width - 2) * (SelectedItem->state / 100.0f) / 10.0f); i++) {
		DrawImage(BlinkMeterIMG, x + 3 + 10 * (i - 1), y + 3);
	}

	SelectedItem->state = Min(SelectedItem->state + FPSfactor, 100.0f);

	if (bbEq(SelectedItem->state, 100.0f)) {
		if (Wearing1499 > 0) {
			// Msg = "1499remove."
			Wearing1499 = 0;
			// DropItem(SelectedItem)
			if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
		} else {
			if (SelectedItem->itemtemplate->tempname == "scp1499") {
				// Msg = "scp1499."
				Wearing1499 = 1;
			} else {
				// Msg = "super1499."
				Wearing1499 = 2;
			}
			if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
			GiveAchievement(Achv::Scp1499);
			if (WearingNightVision) CameraFogFar = StoredCameraFogFar;
			WearingGasMask = 0;
			WearingNightVision = 0;
			for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
				if (r->roomTemplate->Name == "dimension1499") {
					BlinkTimer = -1.0f;
					NTF_1499PrevRoom = PlayerRoom;
					NTF_1499PrevX = EntityX(Collider);
					NTF_1499PrevY = EntityY(Collider);
					NTF_1499PrevZ = EntityZ(Collider);

					if (bbEq(NTF_1499X, 0.0f) && bbEq(NTF_1499Y, 0.0f) && bbEq(NTF_1499Z, 0.0f)) {
						PositionEntity(Collider, r->x + 6086.0f * RoomScale, r->y + 304.0f * RoomScale, r->z + 2292.5f * RoomScale);
						RotateEntity(Collider, 0.0f, 90.0f, 0.0f, 1);
					} else {
						PositionEntity(Collider, NTF_1499X, NTF_1499Y + 0.05f, NTF_1499Z);
					}
					ResetEntity(Collider);
					UpdateDoors();
					UpdateRooms();
					for (it = bbFirst<Item>(); it != nullptr; it = bbAfter(it)) {
						it->disttimer = 0.0f;
					}
					PlayerRoom = r;
					PlaySound_Strict(LoadTempSound("SFX\\SCP\\1499\\Enter.ogg"));
					NTF_1499X = 0.0f;
					NTF_1499Y = 0.0f;
					NTF_1499Z = 0.0f;
					if (Curr096 != nullptr) {
						if (Curr096->SoundChn != 0) {
							SetStreamVolume_Strict(Curr096->SoundChn, 0.0f);
						}
					}
					for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
						if (e->EventName == "dimension1499") {
							if (EntityDistance(e->room->obj, Collider) > 8300.0f * RoomScale) {
								if (e->EventState2 < 5.0f) {
									e->EventState2 += 1.0f;
								}
							}
							break;
						}
					}
					break;
				}
			}
		}
		SelectedItem->state = 0.0f;
		// MsgTimer = 70 * 5
		SelectedItem = nullptr;
	}
	return UseResult::Next;
}

static UseResult useKey(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (bbEq(SelectedItem->state, 0.0f)) {
		PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\NostalgiaCancer" + bbStr(Rand(6, 10)) + ".ogg"));

		Msg = Chr(34) + "Isn't this the key to that old shack? The one where I... No, it can't be." + Chr(34);
		MsgTimer = 700.0f;
	}

	SelectedItem->state = 1.0f;
	SelectedItem = nullptr;
	return UseResult::Next;
}

static UseResult useCoin(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (bbEq(SelectedItem->state, 0.0f)) {
		PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\NostalgiaCancer" + bbStr(Rand(1, 5)) + ".ogg"));
	}

	Msg = "";

	SelectedItem->state = 1.0f;
	DrawImage(SelectedItem->itemtemplate->invimg, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));
	return UseResult::Next;
}

static UseResult useScp427(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (I_427->Using == 1) {
		Msg = "You closed the locket.";
		I_427->Using = 0;
	} else {
		GiveAchievement(Achv::Scp427);
		Msg = "You opened the locket.";
		I_427->Using = 1;
	}
	MsgTimer = 350.0f;
	SelectedItem = nullptr;
	return UseResult::Next;
}

static UseResult usePill(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (CanUseItem(0, 0, 1)) {
		Msg = "You swallowed the pill.";
		MsgTimer = 490.0f;

		RemoveItem(SelectedItem);
		SelectedItem = nullptr;
	}
	return UseResult::Next;
}

static UseResult useScp500death(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (CanUseItem(0, 0, 1)) {
		Msg = "You swallowed the pill.";
		MsgTimer = 490.0f;

		if (I_427->Timer < 25200.0f) {
			I_427->Timer = 25200.0f;
		}

		RemoveItem(SelectedItem);
		SelectedItem = nullptr;
	}
	return UseResult::Next;
}

static void registerScp(core::Registry<ItemKind> &reg) {
	content::add(reg, "ring", {.use = useRing});
	content::add(reg, "1123", {.use = use1123});
	content::add(reg, "scp513", {.use = useScp513});
	content::add(reg, "scp500", {.use = useScp500});
	content::add(reg, "scp1025", {.use = useScp1025});
	content::add(reg, "cup", {.use = useCup});
	content::add(reg, "cigarette", {.use = useCigarette});
	content::add(reg, "420", {.use = use420});
	content::add(reg, "420s", {.use = use420s});
	content::add(reg, "scp714", {.use = useScp714});
	content::add(reg, "scp1499", {.use = useScp1499});
	content::add(reg, "super1499", {.use = useScp1499});
	content::add(reg, "key", {.use = useKey});
	content::add(reg, "coin", {.use = useCoin});
	content::add(reg, "scp427", {.use = useScp427});
	content::add(reg, "pill", {.use = usePill});
	content::add(reg, "scp500death", {.use = useScp500death});
}

void content::registerItemsScp(Registries &reg) {
	registerScp(reg.itemKinds);
}
