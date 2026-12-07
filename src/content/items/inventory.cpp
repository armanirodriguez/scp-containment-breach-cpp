#include "game.h"
#include "content/register_base.h"

// The inventory hooks of the item kinds (docs/ARCHITECTURE.md 7.7): isWorn, which decides the frame that DrawGUI
// (ui/hud.cpp) draws around a worn item in the open inventory, and onPick, onDrop and onRemove, the tempname cases
// of PickItem, DropItem and RemoveItem (item/item_system.cpp). The worn checks are the conditions of their branches,
// moved by hand; extract.py moves the other three with tools/refactor/jobs/M30/pick.json, drop.json and
// remove.json. Each of those handlers is the body of its branch, token for token.

static bool wornGasmask(const core::Ref<Item> &item, const Game &g) {
	return WearingGasMask == 1;
}

static bool wornSupergasmask(const core::Ref<Item> &item, const Game &g) {
	return WearingGasMask == 2;
}

static bool wornGasmask3(const core::Ref<Item> &item, const Game &g) {
	return WearingGasMask == 3;
}

static bool wornHazmatsuit(const core::Ref<Item> &item, const Game &g) {
	return WearingHazmat == 1;
}

static bool wornHazmatsuit2(const core::Ref<Item> &item, const Game &g) {
	return WearingHazmat == 2;
}

static bool wornHazmatsuit3(const core::Ref<Item> &item, const Game &g) {
	return WearingHazmat == 3;
}

static bool wornVest(const core::Ref<Item> &item, const Game &g) {
	return WearingVest == 1;
}

static bool wornFinevest(const core::Ref<Item> &item, const Game &g) {
	return WearingVest == 2;
}

static bool wornScp714(const core::Ref<Item> &item, const Game &g) {
	return Wearing714 == 1;
	// BoH items
	// Case "ring"
	//	If Wearing714=2 Then Rect(x - 3, y - 3, width + 6, height + 6)
	// Case "scp178"
	//	If Wearing178=1 Then Rect(x - 3, y - 3, width + 6, height + 6)
	// Case "glasses"
	//	If Wearing178=2 Then Rect(x - 3, y - 3, width + 6, height + 6)
}

static bool wornNvgoggles(const core::Ref<Item> &item, const Game &g) {
	return WearingNightVision == 1;
}

static bool wornSupernv(const core::Ref<Item> &item, const Game &g) {
	return WearingNightVision == 2;
}

static bool wornScp1499(const core::Ref<Item> &item, const Game &g) {
	return Wearing1499 == 1;
}

static bool wornSuper1499(const core::Ref<Item> &item, const Game &g) {
	return Wearing1499 == 2;
}

static bool wornFinenvgoggles(const core::Ref<Item> &item, const Game &g) {
	return WearingNightVision == 3;
}

static bool wornScp427(const core::Ref<Item> &item, const Game &g) {
	return I_427->Using == 1;
}

static void registerWorn(core::Registry<ItemKind> &reg) {
	content::set(reg, "gasmask", &ItemKind::isWorn, wornGasmask);
	content::set(reg, "supergasmask", &ItemKind::isWorn, wornSupergasmask);
	content::set(reg, "gasmask3", &ItemKind::isWorn, wornGasmask3);
	content::set(reg, "hazmatsuit", &ItemKind::isWorn, wornHazmatsuit);
	content::set(reg, "hazmatsuit2", &ItemKind::isWorn, wornHazmatsuit2);
	content::set(reg, "hazmatsuit3", &ItemKind::isWorn, wornHazmatsuit3);
	content::set(reg, "vest", &ItemKind::isWorn, wornVest);
	content::set(reg, "finevest", &ItemKind::isWorn, wornFinevest);
	content::set(reg, "scp714", &ItemKind::isWorn, wornScp714);
	content::set(reg, "nvgoggles", &ItemKind::isWorn, wornNvgoggles);
	content::set(reg, "supernv", &ItemKind::isWorn, wornSupernv);
	content::set(reg, "scp1499", &ItemKind::isWorn, wornScp1499);
	content::set(reg, "super1499", &ItemKind::isWorn, wornSuper1499);
	content::set(reg, "finenvgoggles", &ItemKind::isWorn, wornFinenvgoggles);
	content::set(reg, "scp427", &ItemKind::isWorn, wornScp427);
}

static PickResult pick1123(core::Ref<Item> &item, Game &g, PickScratch &s) {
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

	return PickResult::EndPick;
}

static PickResult pickKillbat(core::Ref<Item> &item, Game &g, PickScratch &s) {
	ShowEntity(Light);
	LightFlash = 1.0f;
	PlaySound_Strict(IntroSFX(11));
	DeathMSG = "Subject D-9341 found dead inside SCP-914's output booth next to what appears to be an ordinary nine-volt battery. The subject is covered in severe ";
	DeathMSG += "electrical burns, and assumed to be killed via an electrical shock caused by the battery. The battery has been stored for further study.";
	Kill();
	return PickResult::Next;
}

static PickResult pickScp148(core::Ref<Item> &item, Game &g, PickScratch &s) {
	GiveAchievement(Achv::Scp148);
	return PickResult::Next;
}

static PickResult pickScp513(core::Ref<Item> &item, Game &g, PickScratch &s) {
	GiveAchievement(Achv::Scp513);
	return PickResult::Next;
}

static PickResult pickScp860(core::Ref<Item> &item, Game &g, PickScratch &s) {
	GiveAchievement(Achv::Scp860);
	return PickResult::Next;
}

static PickResult pickKey6(core::Ref<Item> &item, Game &g, PickScratch &s) {
	GiveAchievement(Achv::Omni);
	return PickResult::Next;
}

static PickResult pickVeryfinevest(core::Ref<Item> &item, Game &g, PickScratch &s) {
	Msg = "The vest is too heavy to pick up.";
	MsgTimer = 420.0f;
	return PickResult::Leave;
}

static PickResult pickFirstaid(core::Ref<Item> &item, Game &g, PickScratch &s) {
	item->state = 0.0f;
	return PickResult::Next;
}

static PickResult pickNavigator(core::Ref<Item> &item, Game &g, PickScratch &s) {
	if (item->itemtemplate->name == "S-NAV Navigator Ultimate") GiveAchievement(Achv::Snav);
	return PickResult::Next;
}

static PickResult pickHazmatsuit(core::Ref<Item> &item, Game &g, PickScratch &s) {
	int &z = s.z;
	int &canpickitem = s.canpickitem;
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
		return PickResult::EndPick;
	} else if (canpickitem == 2) {
		Msg = "You are not able to wear a vest and a hazmat suit at the same time.";
		MsgTimer = 350.0f;
		return PickResult::EndPick;
	} else {
		// TakeOffStuff(1+16)
		SelectedItem = item;
	}
	return PickResult::Next;
}

static PickResult pickVest(core::Ref<Item> &item, Game &g, PickScratch &s) {
	int &z = s.z;
	int &canpickitem = s.canpickitem;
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
		return PickResult::EndPick;
	} else if (canpickitem == 2) {
		Msg = "You are not able to wear a vest and a hazmat suit at the same time.";
		MsgTimer = 350.0f;
		return PickResult::EndPick;
	} else {
		// TakeOffStuff(2)
		SelectedItem = item;
	}
	return PickResult::Next;
}

static void registerPick(core::Registry<ItemKind> &reg) {
	content::set(reg, "1123", &ItemKind::onPick, pick1123);
	content::set(reg, "killbat", &ItemKind::onPick, pickKillbat);
	content::set(reg, "scp148", &ItemKind::onPick, pickScp148);
	content::set(reg, "scp513", &ItemKind::onPick, pickScp513);
	content::set(reg, "scp860", &ItemKind::onPick, pickScp860);
	content::set(reg, "key6", &ItemKind::onPick, pickKey6);
	content::set(reg, "veryfinevest", &ItemKind::onPick, pickVeryfinevest);
	content::set(reg, "firstaid", &ItemKind::onPick, pickFirstaid);
	content::set(reg, "finefirstaid", &ItemKind::onPick, pickFirstaid);
	content::set(reg, "veryfinefirstaid", &ItemKind::onPick, pickFirstaid);
	content::set(reg, "firstaid2", &ItemKind::onPick, pickFirstaid);
	content::set(reg, "navigator", &ItemKind::onPick, pickNavigator);
	content::set(reg, "nav", &ItemKind::onPick, pickNavigator);
	content::set(reg, "hazmatsuit", &ItemKind::onPick, pickHazmatsuit);
	content::set(reg, "hazmatsuit2", &ItemKind::onPick, pickHazmatsuit);
	content::set(reg, "hazmatsuit3", &ItemKind::onPick, pickHazmatsuit);
	content::set(reg, "vest", &ItemKind::onPick, pickVest);
	content::set(reg, "finevest", &ItemKind::onPick, pickVest);
}

static void dropGasmask(core::Ref<Item> &item, Game &g) {
	WearingGasMask = 0;
}

static void dropHazmatsuit(core::Ref<Item> &item, Game &g) {
	WearingHazmat = 0;
}

static void dropVest(core::Ref<Item> &item, Game &g) {
	WearingVest = 0;
}

static void dropNvgoggles(core::Ref<Item> &item, Game &g) {
	if (WearingNightVision == 1) {
		CameraFogFar = StoredCameraFogFar;
		WearingNightVision = 0;
	}
}

static void dropSupernv(core::Ref<Item> &item, Game &g) {
	if (WearingNightVision == 2) {
		CameraFogFar = StoredCameraFogFar;
		WearingNightVision = 0;
	}
}

static void dropFinenvgoggles(core::Ref<Item> &item, Game &g) {
	if (WearingNightVision == 3) {
		CameraFogFar = StoredCameraFogFar;
		WearingNightVision = 0;
	}
}

static void dropScp714(core::Ref<Item> &item, Game &g) {
	Wearing714 = 0;
}

static void dropScp1499(core::Ref<Item> &item, Game &g) {
	Wearing1499 = 0;
}

static void dropScp427(core::Ref<Item> &item, Game &g) {
	I_427->Using = 0;
}

static void registerDrop(core::Registry<ItemKind> &reg) {
	content::set(reg, "gasmask", &ItemKind::onDrop, dropGasmask);
	content::set(reg, "supergasmask", &ItemKind::onDrop, dropGasmask);
	content::set(reg, "gasmask3", &ItemKind::onDrop, dropGasmask);
	content::set(reg, "hazmatsuit", &ItemKind::onDrop, dropHazmatsuit);
	content::set(reg, "hazmatsuit2", &ItemKind::onDrop, dropHazmatsuit);
	content::set(reg, "hazmatsuit3", &ItemKind::onDrop, dropHazmatsuit);
	content::set(reg, "vest", &ItemKind::onDrop, dropVest);
	content::set(reg, "finevest", &ItemKind::onDrop, dropVest);
	content::set(reg, "nvgoggles", &ItemKind::onDrop, dropNvgoggles);
	content::set(reg, "supernv", &ItemKind::onDrop, dropSupernv);
	content::set(reg, "finenvgoggles", &ItemKind::onDrop, dropFinenvgoggles);
	content::set(reg, "scp714", &ItemKind::onDrop, dropScp714);
	content::set(reg, "scp1499", &ItemKind::onDrop, dropScp1499);
	content::set(reg, "super1499", &ItemKind::onDrop, dropScp1499);
	content::set(reg, "scp427", &ItemKind::onDrop, dropScp427);
}

static void removeNvgoggles(core::Ref<Item> &item, Game &g) {
	WearingNightVision = 0;
}

static void removeGasmask(core::Ref<Item> &item, Game &g) {
	WearingGasMask = 0;
}

static void removeVest(core::Ref<Item> &item, Game &g) {
	WearingVest = 0;
}

static void removeHazmatsuit(core::Ref<Item> &item, Game &g) {
	WearingHazmat = 0;
}

static void removeScp714(core::Ref<Item> &item, Game &g) {
	Wearing714 = 0;
}

static void removeScp1499(core::Ref<Item> &item, Game &g) {
	Wearing1499 = 0;
}

static void removeScp427(core::Ref<Item> &item, Game &g) {
	I_427->Using = 0;
}

static void registerRemove(core::Registry<ItemKind> &reg) {
	content::set(reg, "nvgoggles", &ItemKind::onRemove, removeNvgoggles);
	content::set(reg, "supernv", &ItemKind::onRemove, removeNvgoggles);
	content::set(reg, "gasmask", &ItemKind::onRemove, removeGasmask);
	content::set(reg, "supergasmask", &ItemKind::onRemove, removeGasmask);
	content::set(reg, "gasmask2", &ItemKind::onRemove, removeGasmask);
	content::set(reg, "gasmask3", &ItemKind::onRemove, removeGasmask);
	content::set(reg, "vest", &ItemKind::onRemove, removeVest);
	content::set(reg, "finevest", &ItemKind::onRemove, removeVest);
	content::set(reg, "veryfinevest", &ItemKind::onRemove, removeVest);
	content::set(reg, "hazmatsuit", &ItemKind::onRemove, removeHazmatsuit);
	content::set(reg, "hazmatsuit2", &ItemKind::onRemove, removeHazmatsuit);
	content::set(reg, "hazmatsuit3", &ItemKind::onRemove, removeHazmatsuit);
	content::set(reg, "scp714", &ItemKind::onRemove, removeScp714);
	content::set(reg, "scp1499", &ItemKind::onRemove, removeScp1499);
	content::set(reg, "super1499", &ItemKind::onRemove, removeScp1499);
	content::set(reg, "scp427", &ItemKind::onRemove, removeScp427);
}

void content::registerItemsInventory(Registries &reg) {
	registerWorn(reg.itemKinds);
	registerPick(reg.itemKinds);
	registerDrop(reg.itemKinds);
	registerRemove(reg.itemKinds);
}
