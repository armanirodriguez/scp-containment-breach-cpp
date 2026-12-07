#include "game.h"
#include "content/register_base.h"

// Item use hooks (docs/ARCHITECTURE.md 7.7): the documents, key cards and badges, which the player looks at.
// extract.py moves them here from the selected-item chain of DrawGUI (ui/hud.cpp) with
// tools/refactor/jobs/M29/use_documents.json. Each handler is the body of its branch, token for token.

static void registerDocuments(core::Registry<ItemKind> &reg) {
}

void content::registerItemsDocuments(Registries &reg) {
	registerDocuments(reg.itemKinds);
}
