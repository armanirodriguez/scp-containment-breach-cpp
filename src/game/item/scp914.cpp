#include "game.h"

// A recipe of a mod's Data/scp914.ini replaces the registered recipe of its key (mod/mod_manager.h).
static const Refine914 *findRecipe(const Game &g, const core::Registry<Refine914> &reg, const std::string &key, bool byKind) {
	const Refine914 *data = modRecipe914(g, key, byKind);
	return data != nullptr ? data : reg.find(key);
}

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
	// The lookups stand outside the ifs: evalorder.py does not split an if's init statement from its condition, and
	// the first lookup of a mod's recipes builds them (modRecipe914).
	const Refine914 *recipe = findRecipe(g, g.reg.refineByName, item->itemtemplate->name, false);
	if (recipe != nullptr && recipe->refine) {
		it2 = recipe->refine(item, setting, x, y, z, g, s);
	} else {
		const Refine914 *kindRecipe = findRecipe(g, g.reg.refineByKind, item->itemtemplate->tempname, true);
		if (kindRecipe != nullptr && kindRecipe->refine) {
			it2 = kindRecipe->refine(item, setting, x, y, z, g, s);
		} else {
			PositionEntity(item->collider, x, y, z);
			ResetEntity(item->collider);
		}
	}

	if (it2 != nullptr) EntityType(it2->collider, HIT_ITEM);
}
