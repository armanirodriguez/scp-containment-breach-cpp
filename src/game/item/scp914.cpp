#include "game.h"

void Use914(bbRef<Item> item, std::string setting, float x, float y, float z) {
	Game &g = game(); // what the recipes receive
	bbRef<Decal> d;
	bbRef<Npc> n;
	int i = 0, CurrAchvAmount = 0;
	bbRef<Item> it, it3;

	RefinedItems++;

	bbRef<Item> it2;
	if (core::coverage::on() && core::get(item) && core::get(item->itemtemplate)) core::coverage::hit("914", item->itemtemplate->name + "|" + setting);
	Refine914Scratch s{d, n, i, CurrAchvAmount, it, it3, it2};
	if (const Refine914 *recipe = g.reg.refineByName.find(item->itemtemplate->name); recipe != nullptr && recipe->refine) {
		it2 = recipe->refine(item, setting, x, y, z, g, s);
	} else {
		if (item->itemtemplate->tempname == "cup") {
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
		} else if (item->itemtemplate->tempname == "paper") {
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
		} else {
			PositionEntity(item->collider, x, y, z);
			ResetEntity(item->collider);
		}
	}

	if (it2 != nullptr) EntityType(it2->collider, HIT_ITEM);
}
