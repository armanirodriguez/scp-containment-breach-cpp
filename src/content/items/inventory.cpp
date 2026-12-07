#include "game.h"
#include "content/register_base.h"

// The inventory hooks of the item kinds (docs/ARCHITECTURE.md 7.7): isWorn, which decides the frame that DrawGUI
// (ui/hud.cpp) draws around a worn item in the open inventory, and onPick, onDrop and onRemove, the tempname cases
// of PickItem, DropItem and RemoveItem (item/item_system.cpp). The worn checks are the conditions of their branches,
// moved by hand; extract.py moves the other three with tools/refactor/jobs/M30/pick.json, drop.json and
// remove.json. Each of those handlers is the body of its branch, token for token.

static void registerWorn(core::Registry<ItemKind> &reg) {
}

static void registerPick(core::Registry<ItemKind> &reg) {
}

static void registerDrop(core::Registry<ItemKind> &reg) {
}

static void registerRemove(core::Registry<ItemKind> &reg) {
}

void content::registerItemsInventory(Registries &reg) {
	registerWorn(reg.itemKinds);
	registerPick(reg.itemKinds);
	registerDrop(reg.itemKinds);
	registerRemove(reg.itemKinds);
}
