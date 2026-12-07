#include "game.h"
#include "content/register_base.h"

// SCP-914's recipes (docs/ARCHITECTURE.md 7.8): the branches of Use914 (item/scp914.cpp). extract.py moves the
// chain on the template's name with tools/refactor/jobs/M31/refine_by_name.json and the chain on the tempname
// inside its final else (the cup and the paper) with refine_by_kind.json. Each handler is the body of its branch,
// token for token, followed by "return it2;"; a branch of several names is registered under each of them.

static core::Ref<Item> refineGasMask(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.12f;
		ScaleSprite(d->obj, d->Size, d->Size);
		RemoveItem(item);
	} else if (setting == "1:1") {
		PositionEntity(item->collider, x, y, z);
		ResetEntity(item->collider);
	} else if (setting == "fine" || setting == "very fine") {
		it2 = CreateItem("Gas Mask", "supergasmask", x, y, z);
		RemoveItem(item);
	}
	return it2;
}

static core::Ref<Item> refineSCP1499(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Npc> &n = s.n;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.12f;
		ScaleSprite(d->obj, d->Size, d->Size);
		RemoveItem(item);
	} else if (setting == "1:1") {
		it2 = CreateItem("Gas Mask", "gasmask", x, y, z);
		RemoveItem(item);
	} else if (setting == "fine") {
		it2 = CreateItem("SCP-1499", "super1499", x, y, z);
		RemoveItem(item);
	} else if (setting == "very fine") {
		n = CreateNPC(NPCtype1499, x, y, z);
		n->State = 1.0f;
		n->Sound = LoadSound_Strict("SFX\\SCP\\1499\\Triggered.ogg");
		n->SoundChn = PlaySound2(n->Sound, Camera, n->Collider, 20.0f);
		n->State3 = 1.0f;
		RemoveItem(item);
	}
	return it2;
}

static core::Ref<Item> refineBallisticVest(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.12f;
		ScaleSprite(d->obj, d->Size, d->Size);
		RemoveItem(item);
	} else if (setting == "1:1") {
		PositionEntity(item->collider, x, y, z);
		ResetEntity(item->collider);
	} else if (setting == "fine") {
		it2 = CreateItem("Heavy Ballistic Vest", "finevest", x, y, z);
		RemoveItem(item);
	} else if (setting == "very fine") {
		it2 = CreateItem("Bulky Ballistic Vest", "veryfinevest", x, y, z);
		RemoveItem(item);
	}
	return it2;
}

static core::Ref<Item> refineClipboard(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	int &i = s.i;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		d = CreateDecal(7, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.12f;
		ScaleSprite(d->obj, d->Size, d->Size);
		for (i = 0; i <= 19; i++) {
			if (item->SecondInv[i] != nullptr) RemoveItem(item->SecondInv[i]);
			item->SecondInv[i] = nullptr;
		}
		RemoveItem(item);
	} else if (setting == "1:1") {
		PositionEntity(item->collider, x, y, z);
		ResetEntity(item->collider);
	} else if (setting == "fine") {
		item->invSlots = bbInt(Max(item->state2, 15.0f));
		PositionEntity(item->collider, x, y, z);
		ResetEntity(item->collider);
	} else if (setting == "very fine") {
		item->invSlots = bbInt(Max(item->state2, 20.0f));
		PositionEntity(item->collider, x, y, z);
		ResetEntity(item->collider);
	}
	return it2;
}

static core::Ref<Item> refineCowbell(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		d = CreateDecal(0, x, 8.0f * RoomScale + 0.01f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.2f;
		EntityAlpha(d->obj, 0.8f);
		ScaleSprite(d->obj, d->Size, d->Size);
		RemoveItem(item);
	} else if (setting == "1:1" || setting == "fine" || setting == "very fine") {
		PositionEntity(item->collider, x, y, z);
		ResetEntity(item->collider);
	}
	return it2;
}

static core::Ref<Item> refineNightVisionGoggles(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.12f;
		ScaleSprite(d->obj, d->Size, d->Size);
		RemoveItem(item);
	} else if (setting == "1:1") {
		PositionEntity(item->collider, x, y, z);
		ResetEntity(item->collider);
	} else if (setting == "fine") {
		it2 = CreateItem("Night Vision Goggles", "finenvgoggles", x, y, z);
		RemoveItem(item);
	} else if (setting == "very fine") {
		it2 = CreateItem("Night Vision Goggles", "supernv", x, y, z);
		it2->state = 1000.0f;
		RemoveItem(item);
	}
	return it2;
}

static core::Ref<Item> refineMetalPanel(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Item> &it = s.it;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		it2 = CreateItem("SCP-148 Ingot", "scp148ingot", x, y, z);
		RemoveItem(item);
	} else if (setting == "1:1" || setting == "fine" || setting == "very fine") {
		it2 = nullptr;
		for (it = bbFirst<Item>(); it != nullptr; it = bbAfter(it)) {
			if (it != item && it->collider != 0 && it->Picked == 0) {
				if (Distance(EntityX(it->collider, 1), EntityZ(it->collider, 1), EntityX(item->collider, 1), EntityZ(item->collider, 1)) < 180.0f * RoomScale) {
					it2 = it;
					break;
				} else if (Distance(EntityX(it->collider, 1), EntityZ(it->collider, 1), x, z) < 180.0f * RoomScale) {
					it2 = it;
					break;
				}
			}
		}

		if (it2 != nullptr) {
			if (it2->itemtemplate->tempname == "gasmask" || it2->itemtemplate->tempname == "supergasmask") {
				RemoveItem(it2);
				RemoveItem(item);

				it2 = CreateItem("Heavy Gas Mask", "gasmask3", x, y, z);
			} else if (it2->itemtemplate->tempname == "vest") {
				RemoveItem(it2);
				RemoveItem(item);
				it2 = CreateItem("Heavy Ballistic Vest", "finevest", x, y, z);
			} else if (it2->itemtemplate->tempname == "hazmatsuit" || it2->itemtemplate->tempname == "hazmatsuit2") {
				RemoveItem(it2);
				RemoveItem(item);
				it2 = CreateItem("Heavy Hazmat Suit", "hazmatsuit3", x, y, z);
			}
		} else {
			if (item->itemtemplate->name == "SCP-148 Ingot") {
				it2 = CreateItem("Metal Panel", "scp148", x, y, z);
				RemoveItem(item);
			} else {
				PositionEntity(item->collider, x, y, z);
				ResetEntity(item->collider);
			}
		}
	}
	return it2;
}

static core::Ref<Item> refineSeveredHand(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		d = CreateDecal(3, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.12f;
		ScaleSprite(d->obj, d->Size, d->Size);
	} else if (setting == "1:1" || setting == "fine" || setting == "very fine") {
		if (item->itemtemplate->name == "Severed Hand") {
			it2 = CreateItem("Black Severed Hand", "hand2", x, y, z);
		} else {
			it2 = CreateItem("Severed Hand", "hand", x, y, z);
		}
	}
	RemoveItem(item);
	return it2;
}

static core::Ref<Item> refineFirstAidKit(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.12f;
		ScaleSprite(d->obj, d->Size, d->Size);
	} else if (setting == "1:1") {
		if (Rand(2) == 1) {
			it2 = CreateItem("Blue First Aid Kit", "firstaid2", x, y, z);
		} else {
			it2 = CreateItem("First Aid Kit", "firstaid", x, y, z);
		}
	} else if (setting == "fine") {
		it2 = CreateItem("Small First Aid Kit", "finefirstaid", x, y, z);
	} else if (setting == "very fine") {
		it2 = CreateItem("Strange Bottle", "veryfinefirstaid", x, y, z);
	}
	RemoveItem(item);
	return it2;
}

static core::Ref<Item> refineLevel1KeyCard(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	int &i = s.i;
	int &CurrAchvAmount = s.CurrAchvAmount;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.07f;
		ScaleSprite(d->obj, d->Size, d->Size);
	} else if (setting == "1:1") {
		it2 = CreateItem("Playing Card", "misc", x, y, z);
	} else if (setting == "fine") {
		if (item->itemtemplate->name == "Level 1 Key Card") {
			switch (SelectedDifficulty->otherFactors) {
				case EASY: {
					it2 = CreateItem("Level 2 Key Card", "key2", x, y, z);
					break;
				}
				case NORMAL: {
					if (Rand(5) == 1) {
						it2 = CreateItem("Mastercard", "misc", x, y, z);
					} else {
						it2 = CreateItem("Level 2 Key Card", "key2", x, y, z);
					}
					break;
				}
				case HARD: {
					if (Rand(4) == 1) {
						it2 = CreateItem("Mastercard", "misc", x, y, z);
					} else {
						it2 = CreateItem("Level 2 Key Card", "key2", x, y, z);
					}
					break;
				}
			}
		} else if (item->itemtemplate->name == "Level 2 Key Card") {
			switch (SelectedDifficulty->otherFactors) {
				case EASY: {
					it2 = CreateItem("Level 3 Key Card", "key3", x, y, z);
					break;
				}
				case NORMAL: {
					if (Rand(4) == 1) {
						it2 = CreateItem("Mastercard", "misc", x, y, z);
					} else {
						it2 = CreateItem("Level 3 Key Card", "key3", x, y, z);
					}
					break;
				}
				case HARD: {
					if (Rand(3) == 1) {
						it2 = CreateItem("Mastercard", "misc", x, y, z);
					} else {
						it2 = CreateItem("Level 3 Key Card", "key3", x, y, z);
					}
					break;
				}
			}
		} else if (item->itemtemplate->name == "Level 3 Key Card") {
			switch (SelectedDifficulty->otherFactors) {
				case EASY: {
					if (Rand(10) == 1) {
						it2 = CreateItem("Level 4 Key Card", "key4", x, y, z);
					} else {
						it2 = CreateItem("Playing Card", "misc", x, y, z);
					}
					break;
				}
				case NORMAL: {
					if (Rand(15) == 1) {
						it2 = CreateItem("Level 4 Key Card", "key4", x, y, z);
					} else {
						it2 = CreateItem("Playing Card", "misc", x, y, z);
					}
					break;
				}
				case HARD: {
					if (Rand(20) == 1) {
						it2 = CreateItem("Level 4 Key Card", "key4", x, y, z);
					} else {
						it2 = CreateItem("Playing Card", "misc", x, y, z);
					}
					break;
				}
			}
		} else if (item->itemtemplate->name == "Level 4 Key Card") {
			switch (SelectedDifficulty->otherFactors) {
				case EASY: {
					it2 = CreateItem("Level 5 Key Card", "key5", x, y, z);
					break;
				}
				case NORMAL: {
					if (Rand(4) == 1) {
						it2 = CreateItem("Mastercard", "misc", x, y, z);
					} else {
						it2 = CreateItem("Level 5 Key Card", "key5", x, y, z);
					}
					break;
				}
				case HARD: {
					if (Rand(3) == 1) {
						it2 = CreateItem("Mastercard", "misc", x, y, z);
					} else {
						it2 = CreateItem("Level 5 Key Card", "key5", x, y, z);
					}
					break;
				}
			}
		} else if (item->itemtemplate->name == "Level 5 Key Card") {
			CurrAchvAmount = 0;
			for (i = 0; i <= kBaseAchievementCount - 1; i++) {
				if (Achievements(i) == 1) {
					CurrAchvAmount++;
				}
			}

			DebugLog(bbStr(CurrAchvAmount));

			switch (SelectedDifficulty->otherFactors) {
				case EASY: {
					if (Rand(0, (kBaseAchievementCount - 1) * 3 - (CurrAchvAmount - 1) * 3) == 0) {
						it2 = CreateItem("Key Card Omni", "key6", x, y, z);
					} else {
						it2 = CreateItem("Mastercard", "misc", x, y, z);
					}
					break;
				}
				case NORMAL: {
					if (Rand(0, (kBaseAchievementCount - 1) * 4 - (CurrAchvAmount - 1) * 3) == 0) {
						it2 = CreateItem("Key Card Omni", "key6", x, y, z);
					} else {
						it2 = CreateItem("Mastercard", "misc", x, y, z);
					}
					break;
				}
				case HARD: {
					if (Rand(0, (kBaseAchievementCount - 1) * 5 - (CurrAchvAmount - 1) * 3) == 0) {
						it2 = CreateItem("Key Card Omni", "key6", x, y, z);
					} else {
						it2 = CreateItem("Mastercard", "misc", x, y, z);
					}
					break;
				}
			}
		}
	} else if (setting == "very fine") {
		CurrAchvAmount = 0;
		for (i = 0; i <= kBaseAchievementCount - 1; i++) {
			if (Achievements(i) == 1) {
				CurrAchvAmount++;
			}
		}

		DebugLog(bbStr(CurrAchvAmount));

		switch (SelectedDifficulty->otherFactors) {
			case EASY: {
				if (Rand(0, (kBaseAchievementCount - 1) * 3 - (CurrAchvAmount - 1) * 3) == 0) {
					it2 = CreateItem("Key Card Omni", "key6", x, y, z);
				} else {
					it2 = CreateItem("Mastercard", "misc", x, y, z);
				}
				break;
			}
			case NORMAL: {
				if (Rand(0, (kBaseAchievementCount - 1) * 4 - (CurrAchvAmount - 1) * 3) == 0) {
					it2 = CreateItem("Key Card Omni", "key6", x, y, z);
				} else {
					it2 = CreateItem("Mastercard", "misc", x, y, z);
				}
				break;
			}
			case HARD: {
				if (Rand(0, (kBaseAchievementCount - 1) * 5 - (CurrAchvAmount - 1) * 3) == 0) {
					it2 = CreateItem("Key Card Omni", "key6", x, y, z);
				} else {
					it2 = CreateItem("Mastercard", "misc", x, y, z);
				}
				break;
			}
		}
	}

	RemoveItem(item);
	return it2;
}

static core::Ref<Item> refineKeyCardOmni(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.07f;
		ScaleSprite(d->obj, d->Size, d->Size);
	} else if (setting == "1:1") {
		if (Rand(2) == 1) {
			it2 = CreateItem("Mastercard", "misc", x, y, z);
		} else {
			it2 = CreateItem("Playing Card", "misc", x, y, z);
		}
	} else if (setting == "fine" || setting == "very fine") {
		it2 = CreateItem("Key Card Omni", "key6", x, y, z);
	}

	RemoveItem(item);
	return it2;
}

static core::Ref<Item> refinePlayingCard(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.07f;
		ScaleSprite(d->obj, d->Size, d->Size);
	} else if (setting == "1:1") {
		it2 = CreateItem("Level 1 Key Card", "key1", x, y, z);
	} else if (setting == "fine" || setting == "very fine") {
		it2 = CreateItem("Level 2 Key Card", "key2", x, y, z);
	}
	RemoveItem(item);
	return it2;
}

static core::Ref<Item> refineMastercard(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Item> &it3 = s.it3;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough") {
		d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.07f;
		ScaleSprite(d->obj, d->Size, d->Size);
	} else if (setting == "coarse") {
		it2 = CreateItem("Quarter", "25ct", x, y, z);
		bbRef<Item> it4, it5;
		it3 = CreateItem("Quarter", "25ct", x, y, z);
		it4 = CreateItem("Quarter", "25ct", x, y, z);
		it5 = CreateItem("Quarter", "25ct", x, y, z);
		EntityType(it3->collider, HIT_ITEM);
		EntityType(it4->collider, HIT_ITEM);
		EntityType(it5->collider, HIT_ITEM);
	} else if (setting == "1:1") {
		it2 = CreateItem("Level 1 Key Card", "key1", x, y, z);
	} else if (setting == "fine" || setting == "very fine") {
		it2 = CreateItem("Level 2 Key Card", "key2", x, y, z);
	}
	RemoveItem(item);
	return it2;
}

static core::Ref<Item> refineSNAV300Navigator(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		it2 = CreateItem("Electronical components", "misc", x, y, z);
	} else if (setting == "1:1") {
		it2 = CreateItem("S-NAV Navigator", "nav", x, y, z);
		it2->state = 100.0f;
	} else if (setting == "fine") {
		it2 = CreateItem("S-NAV 310 Navigator", "nav", x, y, z);
		it2->state = 100.0f;
	} else if (setting == "very fine") {
		it2 = CreateItem("S-NAV Navigator Ultimate", "nav", x, y, z);
		it2->state = 101.0f;
	}

	RemoveItem(item);
	return it2;
}

static core::Ref<Item> refineRadioTransceiver(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		it2 = CreateItem("Electronical components", "misc", x, y, z);
	} else if (setting == "1:1") {
		it2 = CreateItem("Radio Transceiver", "18vradio", x, y, z);
		it2->state = 100.0f;
	} else if (setting == "fine") {
		it2 = CreateItem("Radio Transceiver", "fineradio", x, y, z);
		it2->state = 101.0f;
	} else if (setting == "very fine") {
		it2 = CreateItem("Radio Transceiver", "veryfineradio", x, y, z);
		it2->state = 101.0f;
	}

	RemoveItem(item);
	return it2;
}

static core::Ref<Item> refineSCP513(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Npc> &n = s.n;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		PlaySound_Strict(LoadTempSound("SFX\\SCP\\513\\914Refine.ogg"));
		for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
			if (n->NPCtype == NPCtype5131) RemoveNPC(n);
		}
		d = CreateDecal(0, x, 8.0f * RoomScale + 0.01f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.2f;
		EntityAlpha(d->obj, 0.8f);
		ScaleSprite(d->obj, d->Size, d->Size);
	} else if (setting == "1:1" || setting == "fine" || setting == "very fine") {
		it2 = CreateItem("SCP-513", "scp513", x, y, z);
	}

	RemoveItem(item);
	return it2;
}

static core::Ref<Item> refineSomeSCP420J(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		d = CreateDecal(0, x, 8.0f * RoomScale + 0.01f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.2f;
		EntityAlpha(d->obj, 0.8f);
		ScaleSprite(d->obj, d->Size, d->Size);
	} else if (setting == "1:1") {
		it2 = CreateItem("Cigarette", "cigarette", x + 1.5f, y + 0.5f, z + 1.0f);
	} else if (setting == "fine") {
		it2 = CreateItem("Joint", "420s", x + 1.5f, y + 0.5f, z + 1.0f);
	} else if (setting == "very fine") {
		it2 = CreateItem("Smelly Joint", "420s", x + 1.5f, y + 0.5f, z + 1.0f);
	}

	RemoveItem(item);
	return it2;
}

static core::Ref<Item> refine9VBattery(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		d = CreateDecal(0, x, 8.0f * RoomScale + 0.01f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.2f;
		EntityAlpha(d->obj, 0.8f);
		ScaleSprite(d->obj, d->Size, d->Size);
	} else if (setting == "1:1") {
		it2 = CreateItem("18V Battery", "18vbat", x, y, z);
	} else if (setting == "fine") {
		it2 = CreateItem("Strange Battery", "killbat", x, y, z);
	} else if (setting == "very fine") {
		it2 = CreateItem("Strange Battery", "killbat", x, y, z);
	}

	RemoveItem(item);
	return it2;
}

static core::Ref<Item> refineReVisionEyedrops(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		d = CreateDecal(0, x, 8.0f * RoomScale + 0.01f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.2f;
		EntityAlpha(d->obj, 0.8f);
		ScaleSprite(d->obj, d->Size, d->Size);
	} else if (setting == "1:1") {
		it2 = CreateItem("RedVision Eyedrops", "eyedrops", x, y, z);
	} else if (setting == "fine") {
		it2 = CreateItem("Eyedrops", "fineeyedrops", x, y, z);
	} else if (setting == "very fine") {
		it2 = CreateItem("Eyedrops", "supereyedrops", x, y, z);
	}

	RemoveItem(item);
	return it2;
}

static core::Ref<Item> refineHazmatSuit(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		d = CreateDecal(0, x, 8.0f * RoomScale + 0.01f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.2f;
		EntityAlpha(d->obj, 0.8f);
		ScaleSprite(d->obj, d->Size, d->Size);
	} else if (setting == "1:1") {
		it2 = CreateItem("Hazmat Suit", "hazmatsuit", x, y, z);
	} else if (setting == "fine") {
		it2 = CreateItem("Hazmat Suit", "hazmatsuit2", x, y, z);
	} else if (setting == "very fine") {
		it2 = CreateItem("Hazmat Suit", "hazmatsuit2", x, y, z);
	}

	RemoveItem(item);

	return it2;
}

static core::Ref<Item> refineSyringe(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Npc> &n = s.n;
	bbRef<Item> &it2 = s.it2;
	if (item->itemtemplate->tempname == "syringe") {
		if (setting == "rough" || setting == "coarse") {
			d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.07f;
			ScaleSprite(d->obj, d->Size, d->Size);
		} else if (setting == "1:1") {
			it2 = CreateItem("Small First Aid Kit", "finefirstaid", x, y, z);
		} else if (setting == "fine") {
			it2 = CreateItem("Syringe", "finesyringe", x, y, z);
		} else if (setting == "very fine") {
			it2 = CreateItem("Syringe", "veryfinesyringe", x, y, z);
		}

	} else if (item->itemtemplate->tempname == "finesyringe") {
		if (setting == "rough") {
			d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.07f;
			ScaleSprite(d->obj, d->Size, d->Size);
		} else if (setting == "coarse") {
			it2 = CreateItem("First Aid Kit", "firstaid", x, y, z);
		} else if (setting == "1:1") {
			it2 = CreateItem("Blue First Aid Kit", "firstaid2", x, y, z);
		} else if (setting == "fine" || setting == "very fine") {
			it2 = CreateItem("Syringe", "veryfinesyringe", x, y, z);
		}

	} else if (item->itemtemplate->tempname == "veryfinesyringe") {
		if (setting == "rough" || setting == "coarse" || setting == "1:1" || setting == "fine") {
			it2 = CreateItem("Electronical components", "misc", x, y, z);
		} else if (setting == "very fine") {
			n = CreateNPC(NPCtype008, x, y, z);
			n->State = 2.0f;
		}
	}

	RemoveItem(item);

	return it2;
}

static core::Ref<Item> refineSCP50001(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Item> &it3 = s.it3;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		d = CreateDecal(0, x, 8.0f * RoomScale + 0.01f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.2f;
		EntityAlpha(d->obj, 0.8f);
		ScaleSprite(d->obj, d->Size, d->Size);
		RemoveItem(item);
	} else if (setting == "1:1") {
		it2 = CreateItem("Pill", "pill", x, y, z);
		RemoveItem(item);
	} else if (setting == "fine") {
		int no427Spawn = 0;
		for (it3 = bbFirst<Item>(); it3 != nullptr; it3 = bbAfter(it3)) {
			if (it3->itemtemplate->tempname == "scp427") {
				no427Spawn = 1;
				break;
			}
		}
		if (!no427Spawn) {
			it2 = CreateItem("SCP-427", "scp427", x, y, z);
		} else {
			it2 = CreateItem("Upgraded pill", "scp500death", x, y, z);
		}
		RemoveItem(item);
	} else if (setting == "very fine") {
		it2 = CreateItem("Upgraded pill", "scp500death", x, y, z);
		RemoveItem(item);
	}

	return it2;
}

static void registerRefineByName(core::Registry<Refine914> &reg) {
	content::add(reg, "Gas Mask", {.refine = refineGasMask});
	content::add(reg, "Heavy Gas Mask", {.refine = refineGasMask});
	content::add(reg, "SCP-1499", {.refine = refineSCP1499});
	content::add(reg, "Ballistic Vest", {.refine = refineBallisticVest});
	content::add(reg, "Clipboard", {.refine = refineClipboard});
	content::add(reg, "Cowbell", {.refine = refineCowbell});
	content::add(reg, "Night Vision Goggles", {.refine = refineNightVisionGoggles});
	content::add(reg, "Metal Panel", {.refine = refineMetalPanel});
	content::add(reg, "SCP-148 Ingot", {.refine = refineMetalPanel});
	content::add(reg, "Severed Hand", {.refine = refineSeveredHand});
	content::add(reg, "Black Severed Hand", {.refine = refineSeveredHand});
	content::add(reg, "First Aid Kit", {.refine = refineFirstAidKit});
	content::add(reg, "Blue First Aid Kit", {.refine = refineFirstAidKit});
	content::add(reg, "Level 1 Key Card", {.refine = refineLevel1KeyCard});
	content::add(reg, "Level 2 Key Card", {.refine = refineLevel1KeyCard});
	content::add(reg, "Level 3 Key Card", {.refine = refineLevel1KeyCard});
	content::add(reg, "Level 4 Key Card", {.refine = refineLevel1KeyCard});
	content::add(reg, "Level 5 Key Card", {.refine = refineLevel1KeyCard});
	content::add(reg, "Key Card", {.refine = refineLevel1KeyCard});
	content::add(reg, "Key Card Omni", {.refine = refineKeyCardOmni});
	content::add(reg, "Playing Card", {.refine = refinePlayingCard});
	content::add(reg, "Coin", {.refine = refinePlayingCard});
	content::add(reg, "Quarter", {.refine = refinePlayingCard});
	content::add(reg, "Mastercard", {.refine = refineMastercard});
	content::add(reg, "S-NAV 300 Navigator", {.refine = refineSNAV300Navigator});
	content::add(reg, "S-NAV 310 Navigator", {.refine = refineSNAV300Navigator});
	content::add(reg, "S-NAV Navigator", {.refine = refineSNAV300Navigator});
	content::add(reg, "S-NAV Navigator Ultimate", {.refine = refineSNAV300Navigator});
	content::add(reg, "Radio Transceiver", {.refine = refineRadioTransceiver});
	content::add(reg, "SCP-513", {.refine = refineSCP513});
	content::add(reg, "Some SCP-420-J", {.refine = refineSomeSCP420J});
	content::add(reg, "Cigarette", {.refine = refineSomeSCP420J});
	content::add(reg, "9V Battery", {.refine = refine9VBattery});
	content::add(reg, "18V Battery", {.refine = refine9VBattery});
	content::add(reg, "Strange Battery", {.refine = refine9VBattery});
	content::add(reg, "ReVision Eyedrops", {.refine = refineReVisionEyedrops});
	content::add(reg, "RedVision Eyedrops", {.refine = refineReVisionEyedrops});
	content::add(reg, "Eyedrops", {.refine = refineReVisionEyedrops});
	content::add(reg, "Hazmat Suit", {.refine = refineHazmatSuit});
	content::add(reg, "Syringe", {.refine = refineSyringe});
	content::add(reg, "SCP-500-01", {.refine = refineSCP50001});
	content::add(reg, "Upgraded pill", {.refine = refineSCP50001});
	content::add(reg, "Pill", {.refine = refineSCP50001});
}

static core::Ref<Item> refineKindCup(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		d = CreateDecal(0, x, 8.0f * RoomScale + 0.01f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.2f;
		EntityAlpha(d->obj, 0.8f);
		ScaleSprite(d->obj, d->Size, d->Size);
	} else if (setting == "1:1") {
		// CreateItem tints the liquid, so the new colour and alpha go in as arguments
		it2 = CreateItem("cup", "cup", x, y, z, 255 - item->r, 255 - item->g, 255 - item->b, item->a);
		it2->name = item->name;
	} else if (setting == "fine") {
		int cr = bbInt(Min(float(item->r) * Rnd(0.9f, 1.1f), 255.0f));
		int cg = bbInt(Min(float(item->g) * Rnd(0.9f, 1.1f), 255.0f));
		int cb = bbInt(Min(float(item->b) * Rnd(0.9f, 1.1f), 255.0f));
		it2 = CreateItem("cup", "cup", x, y, z, cr, cg, cb, item->a);
		it2->name = item->name;
		it2->state = item->state + 1.0f;
	} else if (setting == "very fine") {
		int cr = bbInt(Min(float(item->r) * Rnd(0.5f, 1.5f), 255.0f));
		int cg = bbInt(Min(float(item->g) * Rnd(0.5f, 1.5f), 255.0f));
		int cb = bbInt(Min(float(item->b) * Rnd(0.5f, 1.5f), 255.0f));
		it2 = CreateItem("cup", "cup", x, y, z, cr, cg, cb, item->a);
		it2->name = item->name;
		it2->state = Max(item->state * 2.0f, 2.0f);
		if (Rand(5) == 1) {
			ExplosionTimer = 135.0f;
		}
	}

	RemoveItem(item);
	return it2;
}

static core::Ref<Item> refineKindPaper(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s) {
	bbRef<Decal> &d = s.d;
	bbRef<Item> &it2 = s.it2;
	if (setting == "rough" || setting == "coarse") {
		d = CreateDecal(7, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
		d->Size = 0.12f;
		ScaleSprite(d->obj, d->Size, d->Size);
	} else if (setting == "1:1") {
		switch (Rand(6)) {
			case 1: {
				it2 = CreateItem("Document SCP-106", "paper", x, y, z);
				break;
			}
			case 2: {
				it2 = CreateItem("Document SCP-079", "paper", x, y, z);
				break;
			}
			case 3: {
				it2 = CreateItem("Document SCP-173", "paper", x, y, z);
				break;
			}
			case 4: {
				it2 = CreateItem("Document SCP-895", "paper", x, y, z);
				break;
			}
			case 5: {
				it2 = CreateItem("Document SCP-682", "paper", x, y, z);
				break;
			}
			case 6: {
				it2 = CreateItem("Document SCP-860", "paper", x, y, z);
				break;
			}
		}
	} else if (setting == "fine" || setting == "very fine") {
		it2 = CreateItem("Origami", "misc", x, y, z);
	}

	RemoveItem(item);
	return it2;
}

static void registerRefineByKind(core::Registry<Refine914> &reg) {
	content::add(reg, "cup", {.refine = refineKindCup});
	content::add(reg, "paper", {.refine = refineKindPaper});
}

void content::registerItemsRecipes914(Registries &reg) {
	registerRefineByName(reg.refineByName);
	registerRefineByKind(reg.refineByKind);
}
