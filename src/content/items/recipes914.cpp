#include "game.h"
#include "content/register_base.h"

// SCP-914's recipes (docs/ARCHITECTURE.md 7.8): the branches of Use914 (item/scp914.cpp). extract.py moves the
// chain on the template's name with tools/refactor/jobs/M31/refine_by_name.json and the chain on the tempname
// inside its final else (the cup and the paper) with refine_by_kind.json. Each handler is the body of its branch,
// token for token, followed by "return it2;"; a branch of several names is registered under each of them.

static void registerRefineByName(core::Registry<Refine914> &reg) {
}

static void registerRefineByKind(core::Registry<Refine914> &reg) {
}

void content::registerItemsRecipes914(Registries &reg) {
	registerRefineByName(reg.refineByName);
	registerRefineByKind(reg.refineByKind);
}
