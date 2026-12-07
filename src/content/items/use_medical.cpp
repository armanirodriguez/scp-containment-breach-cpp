#include "game.h"
#include "content/register_base.h"

// Item use hooks (docs/ARCHITECTURE.md 7.7): the first aid kits, eyedrops and syringes.
// extract.py moves them here from the selected-item chain of DrawGUI (ui/hud.cpp) with
// tools/refactor/jobs/M29/use_medical.json. Each handler is the body of its branch, token for token.

static UseResult useVeryfinefirstaid(core::Ref<Item> &item, Game &g, HudScratch &s) {
	bbRef<Room> &r = s.r;
	if (CanUseItem(0, 0, 1)) {
		switch (Rand(5)) {
			case 1: {
				Injuries = 3.5f;
				Msg = "You started bleeding heavily.";
				MsgTimer = 490.0f;
				break;
			}
			case 2: {
				Injuries = 0.0f;
				Bloodloss = 0.0f;
				Msg = "Your wounds are healing up rapidly.";
				MsgTimer = 490.0f;
				break;
			}
			case 3: {
				Injuries = Max(0.0f, Injuries - Rnd(0.5f, 3.5f));
				Bloodloss = Max(0.0f, Bloodloss - Rnd(10.0f, 100.0f));
				Msg = "You feel much better.";
				MsgTimer = 490.0f;
				break;
			}
			case 4: {
				BlurTimer = 10000.0f;
				Bloodloss = 0.0f;
				Msg = "You feel nauseated.";
				MsgTimer = 490.0f;
				break;
			}
			case 5: {
				BlinkTimer = -10.0f;
				std::string roomname = PlayerRoom->roomTemplate->Name;
				if (int(roomname == "dimension1499" || roomname == "gatea") | ((roomname == "exit1") & (EntityY(Collider) > 1040.0f * RoomScale))) {
					Injuries = 2.5f;
					Msg = "You started bleeding heavily.";
					MsgTimer = 490.0f;
				} else {
					for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
						if (r->roomTemplate->Name == "pocketdimension") {
							PositionEntity(Collider, EntityX(r->obj), 0.8f, EntityZ(r->obj));
							ResetEntity(Collider);
							UpdateDoors();
							UpdateRooms();
							PlaySound_Strict(Use914SFX);
							DropSpeed = 0.0f;
							Curr106->State = -2500.0f;
							break;
						}
					}
					Msg = "For some inexplicable reason, you find yourself inside the pocket dimension.";
					MsgTimer = 560.0f;
				}
				break;
			}
		}

		RemoveItem(SelectedItem);
	}
	return UseResult::Next;
}

static UseResult useFirstaid(core::Ref<Item> &item, Game &g, HudScratch &s) {
	int &width = s.width;
	int &height = s.height;
	int &x = s.x;
	int &y = s.y;
	int &i = s.i;
	if (bbEq(Bloodloss, 0.0f) && bbEq(Injuries, 0.0f)) {
		Msg = "You do not need to use a first aid kit right now.";
		MsgTimer = 350.0f;
		SelectedItem = nullptr;
	} else {
		if (CanUseItem(0, 1, 1)) {
			CurrSpeed = CurveValue(0.0f, CurrSpeed, 5.0f);
			Crouch = 1;

			DrawImage(SelectedItem->itemtemplate->invimg, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));

			width = 300;
			height = 20;
			x = (GraphicWidth >> 1) - (width >> 1);
			y = (GraphicHeight >> 1) + 80;
			Rect(x, y, width + 4, height, 0);
			for (i = 1; i <= bbInt(float(width - 2) * (SelectedItem->state / 100.0f) / 10.0f); i++) {
				DrawImage(BlinkMeterIMG, x + 3 + 10 * (i - 1), y + 3);
			}

			SelectedItem->state = Min(SelectedItem->state + FPSfactor / 5.0f, 100.0f);

			if (bbEq(SelectedItem->state, 100.0f)) {
				if (SelectedItem->itemtemplate->tempname == "finefirstaid") {
					Bloodloss = 0.0f;
					Injuries = Max(0.0f, Injuries - 2.0f);
					if (bbEq(Injuries, 0.0f)) {
						Msg = "You bandaged the wounds and took a painkiller. You feel fine.";
					} else if (Injuries > 1.0f) {
						Msg = "You bandaged the wounds and took a painkiller, but you were not able to stop the bleeding.";
					} else {
						Msg = "You bandaged the wounds and took a painkiller, but you still feel sore.";
					}
					MsgTimer = 350.0f;
					RemoveItem(SelectedItem);
				} else {
					Bloodloss = Max(0.0f, Bloodloss - float(Rand(10, 20)));
					if (Injuries >= 2.5f) {
						Msg = "The wounds were way too severe to staunch the bleeding completely.";
						Injuries = Max(2.5f, Injuries - Rnd(0.3f, 0.7f));
					} else if (Injuries > 1.0f) {
						Injuries = Max(0.5f, Injuries - Rnd(0.5f, 1.0f));
						if (Injuries > 1.0f) {
							Msg = "You bandaged the wounds but were unable to staunch the bleeding completely.";
						} else {
							Msg = "You managed to stop the bleeding.";
						}
					} else {
						if (Injuries > 0.5f) {
							Injuries = 0.5f;
							Msg = "You took a painkiller, easing the pain slightly.";
						} else {
							Injuries = 0.5f;
							Msg = "You took a painkiller, but it still hurts to walk.";
						}
					}

					if (SelectedItem->itemtemplate->tempname == "firstaid2") {
						switch (Rand(6)) {
							case 1: {
								SuperMan = 1;
								Msg = "You have becomed overwhelmedwithadrenalineholyshitWOOOOOO~!";
								break;
							}
							case 2: {
								InvertMouse = !InvertMouse;
								Msg = "You suddenly find it very difficult to turn your head.";
								break;
							}
							case 3: {
								BlurTimer = 5000.0f;
								Msg = "You feel nauseated.";
								break;
							}
							case 4: {
								BlinkEffect = 0.6f;
								BlinkEffectTimer = float(Rand(20, 30));
								break;
							}
							case 5: {
								Bloodloss = 0.0f;
								Injuries = 0.0f;
								Msg = "You bandaged the wounds. The bleeding stopped completely and you feel fine.";
								break;
							}
							case 6: {
								Msg = "You bandaged the wounds and blood started pouring heavily through the bandages.";
								Injuries = 3.5f;
								break;
							}
						}
					}

					MsgTimer = 350.0f;
					RemoveItem(SelectedItem);
				}
			}
		}
	}
	return UseResult::Next;
}

static UseResult useEyedrops(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (CanUseItem(0, 0, 0)) {
		if (!(Wearing714 == 1)) { // wtf is this
			BlinkEffect = 0.6f;
			BlinkEffectTimer = float(Rand(20, 30));
			BlurTimer = 200.0f;
		}
		RemoveItem(SelectedItem);
	}
	return UseResult::Next;
}

static UseResult useFineeyedrops(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (CanUseItem(0, 0, 0)) {
		if (!(Wearing714 == 1)) {
			BlinkEffect = 0.4f;
			BlinkEffectTimer = float(Rand(30, 40));
			Bloodloss = Max(Bloodloss - 1.0f, 0.0f);
			BlurTimer = 200.0f;
		}
		RemoveItem(SelectedItem);
	}
	return UseResult::Next;
}

static UseResult useSupereyedrops(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (CanUseItem(0, 0, 0)) {
		if (!(Wearing714 == 1)) {
			BlinkEffect = 0.0f;
			BlinkEffectTimer = 60.0f;
			EyeStuck = 10000.0f;
		}
		BlurTimer = 1000.0f;
		RemoveItem(SelectedItem);
	}
	return UseResult::Next;
}

static UseResult useSyringe(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (CanUseItem(0, 1, 1)) {
		HealTimer = 30.0f;
		StaminaEffect = 0.5f;
		StaminaEffectTimer = 20.0f;

		Msg = "You injected yourself with the syringe and feel a slight adrenaline rush.";
		MsgTimer = 560.0f;

		RemoveItem(SelectedItem);
	}
	return UseResult::Next;
}

static UseResult useFinesyringe(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (CanUseItem(0, 1, 1)) {
		HealTimer = Rnd(20.0f, 40.0f);
		StaminaEffect = Rnd(0.5f, 0.8f);
		StaminaEffectTimer = Rnd(20.0f, 30.0f);

		Msg = "You injected yourself with the syringe and feel an adrenaline rush.";
		MsgTimer = 560.0f;

		RemoveItem(SelectedItem);
	}
	return UseResult::Next;
}

static UseResult useVeryfinesyringe(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (CanUseItem(0, 1, 1)) {
		switch (Rand(3)) {
			case 1: {
				HealTimer = Rnd(40.0f, 60.0f);
				StaminaEffect = 0.1f;
				StaminaEffectTimer = 30.0f;
				Msg = "You injected yourself with the syringe and feel a huge adrenaline rush.";
				break;
			}
			case 2: {
				SuperMan = 1;
				Msg = "You injected yourself with the syringe and feel a humongous adrenaline rush.";
				break;
			}
			case 3: {
				VomitTimer = 30.0f;
				Msg = "You injected yourself with the syringe and feel a pain in your stomach.";
				break;
			}
		}

		MsgTimer = 560.0f;
		RemoveItem(SelectedItem);
	}
	return UseResult::Next;
}

static void registerMedical(core::Registry<ItemKind> &reg) {
	content::add(reg, "veryfinefirstaid", {.use = useVeryfinefirstaid});
	content::add(reg, "firstaid", {.use = useFirstaid});
	content::add(reg, "finefirstaid", {.use = useFirstaid});
	content::add(reg, "firstaid2", {.use = useFirstaid});
	content::add(reg, "eyedrops", {.use = useEyedrops});
	content::add(reg, "fineeyedrops", {.use = useFineeyedrops});
	content::add(reg, "supereyedrops", {.use = useSupereyedrops});
	content::add(reg, "syringe", {.use = useSyringe});
	content::add(reg, "finesyringe", {.use = useFinesyringe});
	content::add(reg, "veryfinesyringe", {.use = useVeryfinesyringe});
}

void content::registerItemsMedical(Registries &reg) {
	registerMedical(reg.itemKinds);
}
