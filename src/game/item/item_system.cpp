// Machine-translated from Items.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

bbRef<Item> CreateItem(std::string name, std::string tempname, float x, float y, float z, int r, int g, int b, float a, int invSlots) {
	CatchErrors("Uncaught (CreateItem)");

	bbRef<Item> i = bbNew<Item>();
	bbRef<ItemTemplate> it;

	name = Lower(name);
	tempname = Lower(tempname);

	for (it = bbFirst<ItemTemplate>(); it != nullptr; it = bbAfter(it)) {
		if (Lower(it->name) == name) {
			if (Lower(it->tempname) == tempname) {
				i->itemtemplate = it;
				i->collider = CreatePivot();
				EntityRadius(i->collider, 0.01f);
				EntityPickMode(i->collider, 1, 0);
				i->model = CopyEntity(it->obj, i->collider);
				i->name = it->name;
				ShowEntity(i->collider);
				ShowEntity(i->model);
			}
		}
	}

	i->WontColl = 0;

	if (i->itemtemplate == nullptr) RuntimeError("Item template not found (" + name + ", " + tempname + ")");

	ResetEntity(i->collider);
	PositionEntity(i->collider, x, y, z, 1);
	RotateEntity(i->collider, 0.0f, float(Rand(360)), 0.0f);
	i->dist = EntityDistance(Collider, i->collider);
	i->DropSpeed = 0.0f;

	if (tempname == "cup") {
		i->r = r;
		i->g = g;
		i->b = b;
		i->a = a;

		int liquid = CopyEntity(LiquidObj);
		ScaleEntity(liquid, i->itemtemplate->scale, i->itemtemplate->scale, i->itemtemplate->scale, 1);
		PositionEntity(liquid, EntityX(i->collider, 1), EntityY(i->collider, 1), EntityZ(i->collider, 1));
		EntityParent(liquid, i->model);
		EntityColor(liquid, float(r), float(g), float(b));

		if (a < 0.0f) {
			EntityFX(liquid, 1);
			EntityAlpha(liquid, bbAbs(a));
		} else {
			EntityAlpha(liquid, bbAbs(a));
		}

		EntityShininess(liquid, 1.0f);
	}

	i->invimg = i->itemtemplate->invimg;
	if (tempname == "clipboard" && invSlots == 0) {
		invSlots = 10;
		SetAnimTime(i->model, 17.0f);
		i->invimg = i->itemtemplate->invimg2;
	} else if (tempname == "wallet" && invSlots == 0) {
		invSlots = 10;
		SetAnimTime(i->model, 0.0f);
	}

	i->invSlots = invSlots;

	i->ID = LastItemID + 1;
	LastItemID = i->ID;

	CatchErrors("CreateItem");
	return i;
}

void RemoveItem(bbRef<Item> i) {
	Game &g = game(); // what the remove handlers receive
	CatchErrors("Uncaught (RemoveItem)");
	int n = 0;
	FreeEntity(i->model);
	FreeEntity(i->collider);
	i->collider = 0;

	for (n = 0; n <= MaxItemAmount - 1; n++) {
		if (Inventory(n) == i) {
			DebugLog("Removed " + i->itemtemplate->name + " from slot " + bbStr(n));
			Inventory(n) = nullptr;
			ItemAmount--;
			break;
		}
	}
	if (SelectedItem == i) {
		if (SelectedItem->itemtemplate->tempname == "nvgoggles" || SelectedItem->itemtemplate->tempname == "supernv") {
			WearingNightVision = 0;
		} else if (SelectedItem->itemtemplate->tempname == "gasmask" || SelectedItem->itemtemplate->tempname == "supergasmask" || SelectedItem->itemtemplate->tempname == "gasmask2" || SelectedItem->itemtemplate->tempname == "gasmask3") {
			WearingGasMask = 0;
		} else if (SelectedItem->itemtemplate->tempname == "vest" || SelectedItem->itemtemplate->tempname == "finevest" || SelectedItem->itemtemplate->tempname == "veryfinevest") {
			WearingVest = 0;
		} else if (SelectedItem->itemtemplate->tempname == "hazmatsuit" || SelectedItem->itemtemplate->tempname == "hazmatsuit2" || SelectedItem->itemtemplate->tempname == "hazmatsuit3") {
			WearingHazmat = 0;
		} else if (SelectedItem->itemtemplate->tempname == "scp714") {
			Wearing714 = 0;
		} else if (SelectedItem->itemtemplate->tempname == "scp1499" || SelectedItem->itemtemplate->tempname == "super1499") {
			Wearing1499 = 0;
		} else if (SelectedItem->itemtemplate->tempname == "scp427") {
			I_427->Using = 0;
		}

		SelectedItem = nullptr;
	}
	if (i->itemtemplate->img != 0) {
		FreeImage(i->itemtemplate->img);
		i->itemtemplate->img = 0;
	}
	bbDelete(i);

	CatchErrors("RemoveItem");
}

// Ends the effect of a worn item that left the inventory without being dropped (SCP-1162 and SCP-970 take a random
// slot; RemoveItem only resets the selected item, and a worn one never is), unless one of its kind is still carried.
// Not part of RemoveItem: the save loaders remove every item after reading the Wearing flags.
void UnwearMissingItems() {
	auto carried = [](const std::string &tempname) {
		for (int n = 0; n <= MaxItemAmount - 1; n++) {
			if (Inventory(n) != nullptr && Inventory(n)->itemtemplate->tempname == tempname) return true;
		}
		return false;
	};
	const char *gasMask[] = {"", "gasmask", "supergasmask", "gasmask3"};
	const char *hazmat[] = {"", "hazmatsuit", "hazmatsuit2", "hazmatsuit3"};
	const char *vest[] = {"", "vest", "finevest"};
	const char *nvg[] = {"", "nvgoggles", "supernv", "finenvgoggles"};
	const char *scp1499[] = {"", "scp1499", "super1499"};
	if (WearingGasMask >= 1 && WearingGasMask <= 3 && !carried(gasMask[WearingGasMask])) WearingGasMask = 0;
	if (WearingHazmat >= 1 && WearingHazmat <= 3 && !carried(hazmat[WearingHazmat])) WearingHazmat = 0;
	if (WearingVest >= 1 && WearingVest <= 2 && !carried(vest[WearingVest])) WearingVest = 0;
	if (WearingNightVision >= 1 && WearingNightVision <= 3 && !carried(nvg[WearingNightVision])) {
		CameraFogFar = StoredCameraFogFar;
		WearingNightVision = 0;
	}
	if (Wearing1499 >= 1 && Wearing1499 <= 2 && !carried(scp1499[Wearing1499])) Wearing1499 = 0;
	if (Wearing714 == 1 && !carried("scp714")) Wearing714 = 0;
	if (I_427->Using == 1 && !carried("scp427")) I_427->Using = 0;
}

void UpdateItems() {
	float ed = 0.0f;
	CatchErrors("Uncaught (UpdateItems)");
	int n = 0;
	bbRef<Item> i, i2;
	float xtemp = 0.0f, ytemp = 0.0f, ztemp = 0.0f;
	int temp = 0;
	bbRef<Npc> np;
	int pick = 0;

	int HideDist = bbInt(HideDistance * 0.5f);
	int deletedItem = 0;

	ClosestItem = nullptr;
	for (i = bbFirst<Item>(); i != nullptr; i = bbAfter(i)) {
		i->Dropped = 0;

		if (!i->Picked) {
			if (i->disttimer < double(MilliSecs2())) {
				i->dist = EntityDistance(Camera, i->collider);
				i->disttimer = float(MilliSecs2() + 700);
				if (i->dist < double(HideDist)) ShowEntity(i->collider);
			}

			if (i->dist < double(HideDist)) {
				ShowEntity(i->collider);

				if (i->dist < 1.2f) {
					if (ClosestItem == nullptr) {
						if (EntityInView(i->model, Camera)) {
							if (EntityVisible(i->collider, Camera)) {
								ClosestItem = i;
							}
						}
					} else if ((ClosestItem == i) | (i->dist < EntityDistance(Camera, ClosestItem->collider))) {
						if (EntityInView(i->model, Camera)) {
							if (EntityVisible(i->collider, Camera)) {
								ClosestItem = i;
							}
						}
					}
				}

				if (EntityCollided(i->collider, HIT_MAP)) {
					i->DropSpeed = 0.0f;
					i->xspeed = 0.0f;
					i->zspeed = 0.0f;
				} else {
					if (ShouldEntitiesFall) {
						pick = LinePick(EntityX(i->collider), EntityY(i->collider), EntityZ(i->collider), 0.0f, -10.0f, 0.0f);
						if (pick) {
							i->DropSpeed -= 0.0004f * FPSfactor;
							TranslateEntity(i->collider, i->xspeed * FPSfactor, i->DropSpeed * FPSfactor, i->zspeed * FPSfactor);
							if (i->WontColl) ResetEntity(i->collider);
						} else {
							i->DropSpeed = 0.0f;
							i->xspeed = 0.0f;
							i->zspeed = 0.0f;
						}
					} else {
						i->DropSpeed = 0.0f;
						i->xspeed = 0.0f;
						i->zspeed = 0.0f;
					}
				}

				if (i->dist < float(HideDist) * 0.2f) {
					for (i2 = bbFirst<Item>(); i2 != nullptr; i2 = bbAfter(i2)) {
						if (i != i2 && !i2->Picked && i2->dist < float(HideDist) * 0.2f) {
							xtemp = EntityX(i2->collider, 1) - EntityX(i->collider, 1);
							ytemp = EntityY(i2->collider, 1) - EntityY(i->collider, 1);
							ztemp = EntityZ(i2->collider, 1) - EntityZ(i->collider, 1);

							ed = xtemp * xtemp + ztemp * ztemp;
							if (ed < 0.07f && bbAbs(ytemp) < 0.25f) {
								// items are too close together, push away
								if (PlayerRoom->roomTemplate->Name != "room2storage") {
									xtemp *= 0.07f - ed;
									ztemp *= 0.07f - ed;

									while (bbAbs(xtemp) + bbAbs(ztemp) < 0.001f) {
										xtemp += Rnd(-0.002f, 0.002f);
										ztemp += Rnd(-0.002f, 0.002f);
									}

									TranslateEntity(i2->collider, xtemp, 0.0f, ztemp);
									TranslateEntity(i->collider, -xtemp, 0.0f, -ztemp);
								}
							}
						}
					}
				}

				if (EntityY(i->collider) < -35.0f) {
					DebugLog("remove: " + i->itemtemplate->name);
					RemoveItem(i);
					deletedItem = 1;
				}
			} else {
				HideEntity(i->collider);
			}
		} else {
			i->DropSpeed = 0.0f;
			i->xspeed = 0.0f;
			i->zspeed = 0.0f;
		}

		if (!deletedItem) {
			CatchErrors(Chr(34) + i->itemtemplate->name + Chr(34) + " item");
		}
		deletedItem = 0;
	}

	if (ClosestItem != nullptr) {
		// DrawHandIcon = True

		if (MouseHit1) PickItem(ClosestItem);
	}
}

void PickItem(bbRef<Item> item) {
	Game &g = game(); // what the pick handlers receive
	bbRef<Event> e;
	int z = 0;
	int n = 0;
	int canpickitem = 1;
	int fullINV = 1;

	for (n = 0; n <= MaxItemAmount - 1; n++) {
		if (Inventory(n) == nullptr) {
			fullINV = 0;
			break;
		}
	}

	if (WearingHazmat > 0) {
		Msg = "You cannot pick up any items while wearing a hazmat suit.";
		MsgTimer = 350.0f;
		return;
	}

	CatchErrors("Uncaught (PickItem)");
	if (!fullINV) {
		for (n = 0; n <= MaxItemAmount - 1; n++) {
			if (Inventory(n) == nullptr) {
				if (item->itemtemplate->tempname == "1123") {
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

					return;
				} else if (item->itemtemplate->tempname == "killbat") {
					ShowEntity(Light);
					LightFlash = 1.0f;
					PlaySound_Strict(IntroSFX(11));
					DeathMSG = "Subject D-9341 found dead inside SCP-914's output booth next to what appears to be an ordinary nine-volt battery. The subject is covered in severe ";
					DeathMSG += "electrical burns, and assumed to be killed via an electrical shock caused by the battery. The battery has been stored for further study.";
					Kill();
				} else if (item->itemtemplate->tempname == "scp148") {
					GiveAchievement(Achv::Scp148);
				} else if (item->itemtemplate->tempname == "scp513") {
					GiveAchievement(Achv::Scp513);
				} else if (item->itemtemplate->tempname == "scp860") {
					GiveAchievement(Achv::Scp860);
				} else if (item->itemtemplate->tempname == "key6") {
					GiveAchievement(Achv::Omni);
				} else if (item->itemtemplate->tempname == "veryfinevest") {
					Msg = "The vest is too heavy to pick up.";
					MsgTimer = 420.0f;
					break;
				} else if (item->itemtemplate->tempname == "firstaid" || item->itemtemplate->tempname == "finefirstaid" || item->itemtemplate->tempname == "veryfinefirstaid" || item->itemtemplate->tempname == "firstaid2") {
					item->state = 0.0f;
				} else if (item->itemtemplate->tempname == "navigator" || item->itemtemplate->tempname == "nav") {
					if (item->itemtemplate->name == "S-NAV Navigator Ultimate") GiveAchievement(Achv::Snav);
				} else if (item->itemtemplate->tempname == "hazmatsuit" || item->itemtemplate->tempname == "hazmatsuit2" || item->itemtemplate->tempname == "hazmatsuit3") {
					canpickitem = 1;
					for (z = 0; z <= MaxItemAmount - 1; z++) {
						if (Inventory(z) != nullptr) {
							if (Inventory(z)->itemtemplate->tempname == "hazmatsuit" || Inventory(z)->itemtemplate->tempname == "hazmatsuit2" || Inventory(z)->itemtemplate->tempname == "hazmatsuit3") {
								canpickitem = 0;
								break;
							} else if (Inventory(z)->itemtemplate->tempname == "vest" || Inventory(z)->itemtemplate->tempname == "finevest") {
								canpickitem = 2;
								break;
							}
						}
					}

					if (canpickitem == 0) {
						Msg = "You are not able to wear two hazmat suits at the same time.";
						MsgTimer = 350.0f;
						return;
					} else if (canpickitem == 2) {
						Msg = "You are not able to wear a vest and a hazmat suit at the same time.";
						MsgTimer = 350.0f;
						return;
					} else {
						// TakeOffStuff(1+16)
						SelectedItem = item;
					}
				} else if (item->itemtemplate->tempname == "vest" || item->itemtemplate->tempname == "finevest") {
					canpickitem = 1;
					for (z = 0; z <= MaxItemAmount - 1; z++) {
						if (Inventory(z) != nullptr) {
							if (Inventory(z)->itemtemplate->tempname == "vest" || Inventory(z)->itemtemplate->tempname == "finevest") {
								canpickitem = 0;
								break;
							} else if (Inventory(z)->itemtemplate->tempname == "hazmatsuit" || Inventory(z)->itemtemplate->tempname == "hazmatsuit2" || Inventory(z)->itemtemplate->tempname == "hazmatsuit3") {
								canpickitem = 2;
								break;
							}
						}
					}

					if (canpickitem == 0) {
						Msg = "You are not able to wear two vests at the same time.";
						MsgTimer = 350.0f;
						return;
					} else if (canpickitem == 2) {
						Msg = "You are not able to wear a vest and a hazmat suit at the same time.";
						MsgTimer = 350.0f;
						return;
					} else {
						// TakeOffStuff(2)
						SelectedItem = item;
					}
				}

				if (item->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(item->itemtemplate->sound));
				item->Picked = 1;
				item->Dropped = -1;

				item->itemtemplate->found = 1;
				ItemAmount++;

				Inventory(n) = item;
				HideEntity(item->collider);
				break;
			}
		}
	} else {
		Msg = "You cannot carry any more items.";
		MsgTimer = 350.0f;
	}
	CatchErrors("PickItem");
}

void DropItem(bbRef<Item> item, int playdropsound) {
	Game &g = game(); // what the drop handlers receive
	int z = 0;
	if (WearingHazmat > 0) {
		Msg = "You cannot drop any items while wearing a hazmat suit.";
		MsgTimer = 350.0f;
		return;
	}

	CatchErrors("Uncaught (DropItem)");
	if (playdropsound) {
		if (item->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(item->itemtemplate->sound));
	}

	item->Dropped = 1;

	ShowEntity(item->collider);
	PositionEntity(item->collider, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
	RotateEntity(item->collider, EntityPitch(Camera), EntityYaw(Camera) + Rnd(-20.0f, 20.0f), 0.0f);
	MoveEntity(item->collider, 0.0f, -0.1f, 0.1f);
	RotateEntity(item->collider, 0.0f, EntityYaw(Camera) + Rnd(-110.0f, 110.0f), 0.0f);

	ResetEntity(item->collider);

	item->Picked = 0;
	for (z = 0; z <= MaxItemAmount - 1; z++) {
		if (Inventory(z) == item) Inventory(z) = nullptr;
	}
	if (item->itemtemplate->tempname == "gasmask" || item->itemtemplate->tempname == "supergasmask" || item->itemtemplate->tempname == "gasmask3") {
		WearingGasMask = 0;
	} else if (item->itemtemplate->tempname == "hazmatsuit" || item->itemtemplate->tempname == "hazmatsuit2" || item->itemtemplate->tempname == "hazmatsuit3") {
		WearingHazmat = 0;
	} else if (item->itemtemplate->tempname == "vest" || item->itemtemplate->tempname == "finevest") {
		WearingVest = 0;
	} else if (item->itemtemplate->tempname == "nvgoggles") {
		if (WearingNightVision == 1) {
			CameraFogFar = StoredCameraFogFar;
			WearingNightVision = 0;
		}
	} else if (item->itemtemplate->tempname == "supernv") {
		if (WearingNightVision == 2) {
			CameraFogFar = StoredCameraFogFar;
			WearingNightVision = 0;
		}
	} else if (item->itemtemplate->tempname == "finenvgoggles") {
		if (WearingNightVision == 3) {
			CameraFogFar = StoredCameraFogFar;
			WearingNightVision = 0;
		}
	} else if (item->itemtemplate->tempname == "scp714") {
		Wearing714 = 0;
	} else if (item->itemtemplate->tempname == "scp1499" || item->itemtemplate->tempname == "super1499") {
		Wearing1499 = 0;
	} else if (item->itemtemplate->tempname == "scp427") {
		I_427->Using = 0;
	}

	CatchErrors("DropItem");
}


// Top-level statements of Items.bb, in program order.
void bbInclude_Items() {
	Inventory.dim(MaxItemAmount + 1);
}

int IsItemGoodFor1162(bbRef<ItemTemplate> itt) {
	std::string IN = itt->tempname;

	if (itt->tempname == "key1" || itt->tempname == "key2" || itt->tempname == "key3") {
		return 1;
	} else if (itt->tempname == "misc" || itt->tempname == "420" || itt->tempname == "cigarette") {
		return 1;
	} else if (itt->tempname == "vest" || itt->tempname == "finevest" || itt->tempname == "gasmask") {
		return 1;
	} else if (itt->tempname == "radio" || itt->tempname == "18vradio") {
		return 1;
	} else if (itt->tempname == "clipboard" || itt->tempname == "eyedrops" || itt->tempname == "nvgoggles") {
		return 1;
	} else {
		if (itt->tempname != "paper") {
			return 0;
		} else if (Instr(itt->name, "Leaflet")) {
			return 0;
		} else {
			// if the item is a paper, only allow spawning it if the name contains the word "note" or "log"
			// (because those are items created recently, which D-9341 has most likely never seen)
			return !Instr(itt->name, "Note") & !Instr(itt->name, "Log");
		}
	}
	return 0;
}

int CanUseItem(int canUseWithHazmat, int canUseWithGasMask, int canUseWithEyewear) {
	if (int(canUseWithHazmat == 0) & int(WearingHazmat != 0)) { // the flags can be 2 or 3
		Msg = "You can't use that item while wearing a hazmat suit.";
		MsgTimer = 350.0f;
		return 0;
	} else if (int(canUseWithGasMask == 0) & int((WearingGasMask | Wearing1499) != 0)) {
		Msg = "You can't use that item while wearing a gas mask.";
		MsgTimer = 350.0f;
		return 0;
	} else if (int(canUseWithEyewear == 0) & int(WearingNightVision != 0)) {
		Msg = "You can't use that item while wearing headgear.";
		MsgTimer = 350.0f;
		return 0;
	}

	return 1;
}
