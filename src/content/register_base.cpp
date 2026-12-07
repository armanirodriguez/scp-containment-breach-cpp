#include "game.h"
#include "content/register_base.h"

// One explicit list in a fixed order (docs/ARCHITECTURE.md 7.2). Append new domains; never reorder: the order of
// registration is the order in which a registry lists its entries.
void content::registerBase(Registries &reg) {
	registerConsole(reg);
	registerRooms(reg);
	registerItems(reg);
	registerNpcs(reg);
	registerEvents(reg);
	registerSourceMods(reg, game().mods, sourceMods()); // the code of mods, after the base content (mod/mod_api.h)
}
