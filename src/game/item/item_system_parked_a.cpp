#include "game.h"

int IsItemGoodFor1162(bbRef<ItemTemplates> itt) {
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
