#include "game.h"
#include "content/register_base.h"

// Item use hooks (docs/ARCHITECTURE.md 7.7): the S-NAV navigators.
// extract.py moves them here from the selected-item chain of DrawGUI (ui/hud.cpp) with
// tools/refactor/jobs/M29/use_navigator.json. Each handler is the body of its branch, token for token.

static void registerNavigator(core::Registry<ItemKind> &reg) {
}

void content::registerItemsNavigator(Registries &reg) {
	registerNavigator(reg.itemKinds);
}
