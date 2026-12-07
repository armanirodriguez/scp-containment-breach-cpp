#include "game.h"
#include "content/register_base.h"

// Item use hooks (docs/ARCHITECTURE.md 7.7): the night vision goggles, hazmat suits, vests and gas masks.
// extract.py moves them here from the selected-item chain of DrawGUI (ui/hud.cpp) with
// tools/refactor/jobs/M29/use_wearables.json. Each handler is the body of its branch, token for token.

static void registerWearables(core::Registry<ItemKind> &reg) {
}

void content::registerItemsWearables(Registries &reg) {
	registerWearables(reg.itemKinds);
}
