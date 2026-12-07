#include "game.h"
#include "content/register_base.h"

// Item use hooks (docs/ARCHITECTURE.md 7.7): the SCPs and the rest.
// extract.py moves them here from the selected-item chain of DrawGUI (ui/hud.cpp) with
// tools/refactor/jobs/M29/use_scp.json. Each handler is the body of its branch, token for token.

static void registerScp(core::Registry<ItemKind> &reg) {
}

void content::registerItemsScp(Registries &reg) {
	registerScp(reg.itemKinds);
}
