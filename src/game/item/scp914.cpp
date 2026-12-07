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
		if (const Refine914 *kindRecipe = g.reg.refineByKind.find(item->itemtemplate->tempname); kindRecipe != nullptr && kindRecipe->refine) {
			it2 = kindRecipe->refine(item, setting, x, y, z, g, s);
		} else {
			PositionEntity(item->collider, x, y, z);
			ResetEntity(item->collider);
		}
	}

	if (it2 != nullptr) EntityType(it2->collider, HIT_ITEM);
}
