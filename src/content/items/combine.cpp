#include "game.h"
#include "content/register_base.h"

// Combining items in the inventory (docs/ARCHITECTURE.md 7.7): the branches of the chain of DrawGUI (ui/hud.cpp)
// that runs when the held item is dropped onto another one. extract.py moves them here with
// tools/refactor/jobs/M30/combine.json. Each handler is the body of its branch, token for token; the branch's
// condition, a list of tempnames of the held item, becomes one rule per tempname, in the order of the chain.

// The rule for one tempname of a branch: it matches when the held item has that tempname, as the condition of the
// branch compared SelectedItem's (the held item is SelectedItem).
static CombineRule heldIs(const char *tempname, decltype(CombineRule::apply) apply) {
	return {.matches = [tempname](const core::Ref<Item> &held, const core::Ref<Item> &) { return held->itemtemplate->tempname == tempname; },
	    .apply = std::move(apply)};
}

static UseResult combinePaper(core::Ref<Item> &held, core::Ref<Item> &target, Game &g, CombineScratch &s) {
	int &c = s.c;
	int &ri = s.ri;
	bbRef<Item> &added = s.added;
	std::string &b = s.b;
	std::string &b2 = s.b2;
	int &MouseSlot = s.MouseSlot;
	if (Inventory(MouseSlot)->itemtemplate->tempname == "clipboard") {
		// Add an item to clipboard
		added = nullptr;
		b = SelectedItem->itemtemplate->tempname;
		b2 = SelectedItem->itemtemplate->name;
		if ((b != "misc" && b != "25ct" && b != "coin" && b != "key" && b != "scp860" && b != "scp714") || (b2 == "Playing Card" || b2 == "Mastercard")) {
			for (c = 0; c <= Inventory(MouseSlot)->invSlots - 1; c++) {
				if (Inventory(MouseSlot)->SecondInv[c] == nullptr) {
					if (SelectedItem != nullptr) {
						Inventory(MouseSlot)->SecondInv[c] = SelectedItem;
						Inventory(MouseSlot)->state = 1.0f;
						SetAnimTime(Inventory(MouseSlot)->model, 0.0f);
						Inventory(MouseSlot)->invimg = Inventory(MouseSlot)->itemtemplate->invimg;

						for (ri = 0; ri <= MaxItemAmount - 1; ri++) {
							if (Inventory(ri) == SelectedItem) {
								Inventory(ri) = nullptr;
								PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
							}
						}
						added = SelectedItem;
						SelectedItem = nullptr;
						break;
					}
				}
			}
			if (SelectedItem != nullptr) {
				Msg = "The paperclip is not strong enough to hold any more items.";
			} else {
				if (added->itemtemplate->tempname == "paper" || added->itemtemplate->tempname == "oldpaper") {
					Msg = "This document was added to the clipboard.";
				} else if (added->itemtemplate->tempname == "badge") {
					Msg = added->itemtemplate->name + " was added to the clipboard.";
				} else {
					Msg = "The " + added->itemtemplate->name + " was added to the clipboard.";
				}
			}
			MsgTimer = 350.0f;
		} else {
			Msg = "You cannot combine these two items.";
			MsgTimer = 350.0f;
		}
	} else if (Inventory(MouseSlot)->itemtemplate->tempname == "wallet") {
		// Add an item to clipboard
		added = nullptr;
		b = SelectedItem->itemtemplate->tempname;
		b2 = SelectedItem->itemtemplate->name;
		if ((b != "misc" && b != "paper" && b != "oldpaper") || (b2 == "Playing Card" || b2 == "Mastercard")) {
			for (c = 0; c <= Inventory(MouseSlot)->invSlots - 1; c++) {
				if (Inventory(MouseSlot)->SecondInv[c] == nullptr) {
					if (SelectedItem != nullptr) {
						Inventory(MouseSlot)->SecondInv[c] = SelectedItem;
						Inventory(MouseSlot)->state = 1.0f;
						if (b != "25ct" && b != "coin" && b != "key" && b != "scp860") {
							SetAnimTime(Inventory(MouseSlot)->model, 3.0f);
						}
						Inventory(MouseSlot)->invimg = Inventory(MouseSlot)->itemtemplate->invimg;

						for (ri = 0; ri <= MaxItemAmount - 1; ri++) {
							if (Inventory(ri) == SelectedItem) {
								Inventory(ri) = nullptr;
								PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
							}
						}
						added = SelectedItem;
						SelectedItem = nullptr;
						break;
					}
				}
			}
			if (SelectedItem != nullptr) {
				Msg = "The wallet is full.";
			} else {
				Msg = "You put " + added->itemtemplate->name + " into the wallet.";
			}

			MsgTimer = 350.0f;
		} else {
			Msg = "You cannot combine these two items.";
			MsgTimer = 350.0f;
		}
	} else {
		Msg = "You cannot combine these two items.";
		MsgTimer = 350.0f;
	}
	SelectedItem = nullptr;

	return UseResult::Next;
}

static UseResult combineBattery(core::Ref<Item> &held, core::Ref<Item> &target, Game &g, CombineScratch &s) {
	int &MouseSlot = s.MouseSlot;
	if (std::string sel2 = Inventory(MouseSlot)->itemtemplate->name; sel2 == "S-NAV Navigator" || sel2 == "S-NAV 300 Navigator" || sel2 == "S-NAV 310 Navigator") {
		if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
		RemoveItem(SelectedItem);
		SelectedItem = nullptr;
		Inventory(MouseSlot)->state = 100.0f;
		Msg = "You replaced the navigator's battery.";
		MsgTimer = 350.0f;
	} else if (sel2 == "S-NAV Navigator Ultimate") {
		Msg = "There seems to be no place for batteries in this navigator.";
		MsgTimer = 350.0f;
	} else if (sel2 == "Radio Transceiver") {
		if (std::string sel3 = Inventory(MouseSlot)->itemtemplate->tempname; sel3 == "fineradio" || sel3 == "veryfineradio") {
			Msg = "There seems to be no place for batteries in this radio.";
			MsgTimer = 350.0f;
		} else if (sel3 == "18vradio") {
			Msg = "The battery does not fit inside this radio.";
			MsgTimer = 350.0f;
		} else if (sel3 == "radio") {
			if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
			RemoveItem(SelectedItem);
			SelectedItem = nullptr;
			Inventory(MouseSlot)->state = 100.0f;
			Msg = "You replaced the radio's battery.";
			MsgTimer = 350.0f;
		}
	} else if (sel2 == "Night Vision Goggles") {
		std::string nvname = Inventory(MouseSlot)->itemtemplate->tempname;
		if (nvname == "nvgoggles" || nvname == "supernv") {
			if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
			RemoveItem(SelectedItem);
			SelectedItem = nullptr;
			Inventory(MouseSlot)->state = 1000.0f;
			Msg = "You replaced the goggles' battery.";
			MsgTimer = 350.0f;
		} else {
			Msg = "There seems to be no place for batteries in these night vision goggles.";
			MsgTimer = 350.0f;
		}
	} else {
		Msg = "You cannot combine these two items.";
		MsgTimer = 350.0f;
	}
	return UseResult::Next;
}

static UseResult combine18vbat(core::Ref<Item> &held, core::Ref<Item> &target, Game &g, CombineScratch &s) {
	int &MouseSlot = s.MouseSlot;
	if (std::string sel4 = Inventory(MouseSlot)->itemtemplate->name; sel4 == "S-NAV Navigator" || sel4 == "S-NAV 300 Navigator" || sel4 == "S-NAV 310 Navigator") {
		Msg = "The battery does not fit inside this navigator.";
		MsgTimer = 350.0f;
	} else if (sel4 == "S-NAV Navigator Ultimate") {
		Msg = "There seems to be no place for batteries in this navigator.";
		MsgTimer = 350.0f;
	} else if (sel4 == "Radio Transceiver") {
		if (std::string sel5 = Inventory(MouseSlot)->itemtemplate->tempname; sel5 == "fineradio" || sel5 == "veryfineradio") {
			Msg = "There seems to be no place for batteries in this radio.";
			MsgTimer = 350.0f;
		} else if (sel5 == "18vradio") {
			if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
			RemoveItem(SelectedItem);
			SelectedItem = nullptr;
			Inventory(MouseSlot)->state = 100.0f;
			Msg = "You replaced the radio's battery.";
			MsgTimer = 350.0f;
		}
	} else {
		Msg = "You cannot combine these two items.";
		MsgTimer = 350.0f;
	}
	return UseResult::Next;
}

static void registerCombine(core::OrderedRules<CombineRule> &rules) {
	rules.append(heldIs("paper", combinePaper));
	rules.append(heldIs("key1", combinePaper));
	rules.append(heldIs("key2", combinePaper));
	rules.append(heldIs("key3", combinePaper));
	rules.append(heldIs("key4", combinePaper));
	rules.append(heldIs("key5", combinePaper));
	rules.append(heldIs("key6", combinePaper));
	rules.append(heldIs("misc", combinePaper));
	rules.append(heldIs("oldpaper", combinePaper));
	rules.append(heldIs("badge", combinePaper));
	rules.append(heldIs("ticket", combinePaper));
	rules.append(heldIs("25ct", combinePaper));
	rules.append(heldIs("coin", combinePaper));
	rules.append(heldIs("key", combinePaper));
	rules.append(heldIs("scp860", combinePaper));
	rules.append(heldIs("battery", combineBattery));
	rules.append(heldIs("bat", combineBattery));
	rules.append(heldIs("18vbat", combine18vbat));
}

void content::registerItemsCombine(Registries &reg) {
	registerCombine(reg.combine);
}
