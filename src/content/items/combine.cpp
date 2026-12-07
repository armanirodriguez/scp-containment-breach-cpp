#include "game.h"
#include "content/register_base.h"

// Combining items in the inventory (docs/ARCHITECTURE.md 7.7): the branches of the chain of DrawGUI (ui/hud.cpp)
// that runs when the held item is dropped onto another one. extract.py moves them here with
// tools/refactor/jobs/M30/combine.json. Each handler is the body of its branch, token for token; the branch's
// condition, a list of tempnames of the held item, becomes one rule per tempname, in the order of the chain.

// The rule for one tempname of a branch: it matches when the held item has that tempname, as the condition of the
// branch compared SelectedItem's (the held item is SelectedItem).
static CombineRule heldIs(const char *tempname, decltype(CombineRule::apply) apply) {
	return {.matches = [tempname](const core::Ref<Item> &held, const core::Ref<Item> &) { return held->itemtemplate->tempname == tempname; },
	    .apply = std::move(apply)};
}

static void registerCombine(core::OrderedRules<CombineRule> &rules) {
}

void content::registerItemsCombine(Registries &reg) {
	registerCombine(reg.combine);
}
