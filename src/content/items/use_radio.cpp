#include "game.h"
#include "content/register_base.h"

// Item use hooks (docs/ARCHITECTURE.md 7.7): the radios and the battery.
// extract.py moves them here from the selected-item chain of DrawGUI (ui/hud.cpp) with
// tools/refactor/jobs/M29/use_radio.json. Each handler is the body of its branch, token for token.

static void registerRadio(core::Registry<ItemKind> &reg) {
}

void content::registerItemsRadio(Registries &reg) {
	registerRadio(reg.itemKinds);
}
