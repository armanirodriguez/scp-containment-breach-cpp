#include "game.h"
#include "content/register_base.h"

// One line per handler file, in a fixed order (docs/ARCHITECTURE.md 7.2). Append new files; never reorder: the
// order of registration is the order in which the registry lists its entries.
void content::registerItems(Registries &reg) {
	registerItemsWearables(reg);
	registerItemsMedical(reg);
	registerItemsDocuments(reg);
	registerItemsRadio(reg);
	registerItemsNavigator(reg);
	registerItemsScp(reg);
	registerItemsInventory(reg);
	registerItemsCombine(reg);
	registerItemsRecipes914(reg);
}
