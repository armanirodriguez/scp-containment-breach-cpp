#include "game.h"
#include "content/register_base.h"

// Item use hooks (docs/ARCHITECTURE.md 7.7): the first aid kits, eyedrops and syringes.
// extract.py moves them here from the selected-item chain of DrawGUI (ui/hud.cpp) with
// tools/refactor/jobs/M29/use_medical.json. Each handler is the body of its branch, token for token.

static void registerMedical(core::Registry<ItemKind> &reg) {
}

void content::registerItemsMedical(Registries &reg) {
	registerMedical(reg.itemKinds);
}
