#include "game.h"
#include "content/register_base.h"

// Item use hooks (docs/ARCHITECTURE.md 7.7): the night vision goggles, hazmat suits, vests and gas masks.
// extract.py moves them here from the selected-item chain of DrawGUI (ui/hud.cpp) with
// tools/refactor/jobs/M29/use_wearables.json. Each handler is the body of its branch, token for token.

static UseResult useNvgoggles(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (Wearing1499 == 0 && WearingHazmat == 0) {
		if (WearingNightVision == 1) {
			Msg = "You removed the goggles.";
			CameraFogFar = StoredCameraFogFar;
		} else {
			Msg = "You put on the goggles.";
			if (WearingNightVision) CameraFogFar = StoredCameraFogFar;
			WearingGasMask = 0;
			WearingNightVision = 0;
			StoredCameraFogFar = CameraFogFar;
			CameraFogFar = 30.0f;
		}

		WearingNightVision = !WearingNightVision;
	} else if (Wearing1499 > 0) {
		Msg = "You need to take off SCP-1499 in order to put on the goggles.";
	} else {
		Msg = "You need to take off the hazmat suit in order to put on the goggles.";
	}
	SelectedItem = nullptr;
	MsgTimer = 350.0f;
	return UseResult::Next;
}

static UseResult useSupernv(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (Wearing1499 == 0 && WearingHazmat == 0) {
		if (WearingNightVision == 2) {
			Msg = "You removed the goggles.";
			CameraFogFar = StoredCameraFogFar;
		} else {
			Msg = "You put on the goggles.";
			if (WearingNightVision) CameraFogFar = StoredCameraFogFar;
			WearingGasMask = 0;
			WearingNightVision = 0;
			StoredCameraFogFar = CameraFogFar;
			CameraFogFar = 30.0f;
		}

		WearingNightVision = int(!WearingNightVision) * 2;
	} else if (Wearing1499 > 0) {
		Msg = "You need to take off SCP-1499 in order to put on the goggles.";
	} else {
		Msg = "You need to take off the hazmat suit in order to put on the goggles.";
	}
	SelectedItem = nullptr;
	MsgTimer = 350.0f;
	return UseResult::Next;
}

static UseResult useFinenvgoggles(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (Wearing1499 == 0 && WearingHazmat == 0) {
		if (WearingNightVision == 3) {
			Msg = "You removed the goggles.";
			CameraFogFar = StoredCameraFogFar;
		} else {
			Msg = "You put on the goggles.";
			if (WearingNightVision) CameraFogFar = StoredCameraFogFar;
			WearingGasMask = 0;
			WearingNightVision = 0;
			StoredCameraFogFar = CameraFogFar;
			CameraFogFar = 30.0f;
		}

		WearingNightVision = int(!WearingNightVision) * 3;
	} else if (Wearing1499 > 0) {
		Msg = "You need to take off SCP-1499 in order to put on the goggles.";
	} else {
		Msg = "You need to take off the hazmat suit in order to put on the goggles.";
	}
	SelectedItem = nullptr;
	MsgTimer = 350.0f;
	return UseResult::Next;
}

static UseResult useHazmatsuit(core::Ref<Item> &item, Game &g, HudScratch &s) {
	int &width = s.width;
	int &height = s.height;
	int &x = s.x;
	int &y = s.y;
	int &i = s.i;
	if (WearingVest == 0) {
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

		SelectedItem->state = Min(SelectedItem->state + FPSfactor / 4.0f, 100.0f);

		if (bbEq(SelectedItem->state, 100.0f)) {
			if (WearingHazmat > 0) {
				Msg = "You removed the hazmat suit.";
				WearingHazmat = 0;
				DropItem(SelectedItem);
			} else {
				if (SelectedItem->itemtemplate->tempname == "hazmatsuit") {
					// Msg = "Hazmat1."
					WearingHazmat = 1;
				} else if (SelectedItem->itemtemplate->tempname == "hazmatsuit2") {
					// Msg = "Hazmat2."
					WearingHazmat = 2;
				} else {
					// Msg = "Hazmat3."
					WearingHazmat = 3;
				}
				if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
				Msg = "You put on the hazmat suit.";
				if (WearingNightVision) CameraFogFar = StoredCameraFogFar;
				WearingGasMask = 0;
				WearingNightVision = 0;
			}
			SelectedItem->state = 0.0f;
			MsgTimer = 350.0f;
			SelectedItem = nullptr;
		}
	}
	return UseResult::Next;
}

static UseResult useVest(core::Ref<Item> &item, Game &g, HudScratch &s) {
	int &width = s.width;
	int &height = s.height;
	int &x = s.x;
	int &y = s.y;
	int &i = s.i;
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

	SelectedItem->state = Min(SelectedItem->state + FPSfactor / (2.0f + 0.5f * float(SelectedItem->itemtemplate->tempname == "finevest")), 100.0f);

	if (bbEq(SelectedItem->state, 100.0f)) {
		if (WearingVest > 0) {
			Msg = "You removed the vest.";
			WearingVest = 0;
			DropItem(SelectedItem);
		} else {
			if (SelectedItem->itemtemplate->tempname == "vest") {
				Msg = "You put on the vest and feel slightly encumbered.";
				WearingVest = 1;
			} else {
				Msg = "You put on the vest and feel heavily encumbered.";
				WearingVest = 2;
			}
			if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
		}
		SelectedItem->state = 0.0f;
		MsgTimer = 350.0f;
		SelectedItem = nullptr;
	}
	return UseResult::Next;
}

static UseResult useGasmask(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (Wearing1499 == 0 && WearingHazmat == 0) {
		if (WearingGasMask) {
			Msg = "You removed the gas mask.";
		} else {
			if (SelectedItem->itemtemplate->tempname == "supergasmask") {
				Msg = "You put on the gas mask and you can breathe easier.";
			} else {
				Msg = "You put on the gas mask.";
			}
			if (WearingNightVision) CameraFogFar = StoredCameraFogFar;
			WearingNightVision = 0;
			WearingGasMask = 0;
		}
		if (SelectedItem->itemtemplate->tempname == "gasmask3") {
			if (WearingGasMask == 0) {
				WearingGasMask = 3;
			} else {
				WearingGasMask = 0;
			}
		} else if (SelectedItem->itemtemplate->tempname == "supergasmask") {
			if (WearingGasMask == 0) {
				WearingGasMask = 2;
			} else {
				WearingGasMask = 0;
			}
		} else {
			WearingGasMask = !WearingGasMask;
		}
	} else if (Wearing1499 > 0) {
		Msg = "You need to take off SCP-1499 in order to put on the gas mask.";
	} else {
		Msg = "You need to take off the hazmat suit in order to put on the gas mask.";
	}
	SelectedItem = nullptr;
	MsgTimer = 350.0f;
	return UseResult::Next;
}

static void registerWearables(core::Registry<ItemKind> &reg) {
	content::add(reg, "nvgoggles", {.use = useNvgoggles});
	content::add(reg, "supernv", {.use = useSupernv});
	content::add(reg, "finenvgoggles", {.use = useFinenvgoggles});
	content::add(reg, "hazmatsuit", {.use = useHazmatsuit});
	content::add(reg, "hazmatsuit2", {.use = useHazmatsuit});
	content::add(reg, "hazmatsuit3", {.use = useHazmatsuit});
	content::add(reg, "vest", {.use = useVest});
	content::add(reg, "finevest", {.use = useVest});
	content::add(reg, "gasmask", {.use = useGasmask});
	content::add(reg, "supergasmask", {.use = useGasmask});
	content::add(reg, "gasmask3", {.use = useGasmask});
}

void content::registerItemsWearables(Registries &reg) {
	registerWearables(reg.itemKinds);
}
