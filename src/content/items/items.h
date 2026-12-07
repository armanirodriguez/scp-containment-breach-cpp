#pragma once

// The item kinds of the base game (docs/ARCHITECTURE.md 7.7), keyed by tempname, the rules for combining two items
// and SCP-914's recipes (7.8). game.h includes this header in front of app/game_state.h, because Registries holds
// the item kind registry, the combining rules and the recipe registries by value. The use handlers and their
// registration are in content/items/use_*.cpp, one file per group of items; the worn checks and the pick, drop and
// remove handlers in content/items/inventory.cpp; the combining rules in content/items/combine.cpp; the recipes in
// content/items/recipes914.cpp; content/items/register.cpp has content::registerItems.
#include <functional>

struct Game;
struct Registries;

// The locals of DrawGUI that the use handlers use, bound by reference: they stay declared in DrawGUI, so each
// handler sees them as its branch did (CONVENTIONS.md 4.15). extract.py writes the members. DrawGUI runs one use
// handler per call, so by the rule of docs/ARCHITECTURE.md 7.3 every local that DrawGUI itself does not use and
// whose declaration has no effect is a local of the handlers (M32: tools/refactor/extract.py analyse). The members
// left are locals that the rest of DrawGUI uses too. None carries a value from one to the other: every use handler
// that binds one writes it before reading it, and after the use chain DrawGUI reads only i and it, which it writes
// first.
struct HudScratch {
	int &width; // carried value read by: nobody
	int &height; // carried value read by: nobody
	int &temp; // carried value read by: nobody
	int &x; // carried value read by: nobody
	int &y; // carried value read by: nobody
	int &i; // carried value read by: nobody
	float &yawvalue; // carried value read by: nobody
	int &xtemp; // carried value read by: nobody
	int &ytemp; // carried value read by: nobody
	bbRef<Event> &e; // carried value read by: nobody
	bbRef<Item> &it; // carried value read by: nobody
};

// What a use handler tells DrawGUI. Next: DrawGUI goes on after its selected-item chain, as after any branch.
// EndHud: DrawGUI returns at once, as the "return;" of the SCP-1123 and SCP-1499 branches did.
enum class UseResult {
	Next,
	EndHud
};

// The locals of PickItem that the pick handlers use, bound by reference, as HudScratch. extract.py writes the
// members.
struct PickScratch {
	bbRef<Event> &e;
	int &z;
	int &canpickitem;
};

// What a pick handler tells PickItem. Next: PickItem goes on after its tempname chain and puts the item into the
// free slot, as after any branch. Leave: PickItem leaves its slot loop without taking the item and still runs its
// closing CatchErrors, as the "break;" of the "veryfinevest" branch did. EndPick: PickItem returns at once, as the
// "return;" of the "1123" branch and of the refused hazmat suit and vest did.
enum class PickResult {
	Next,
	Leave,
	EndPick
};

// An entry of the item kind registry. DrawGUI calls use every frame while an item of that tempname is selected,
// where its selected-item chain stood; a tempname without an entry or without use takes the final else of that
// chain, which stays in DrawGUI. A branch of several tempnames has one entry for each. The other members stand
// where the other tempname chains stood: DrawGUI draws a frame around an item of the open inventory if isWorn says
// so; PickItem calls onPick when the item is about to go into a free slot; DropItem calls onDrop at its end;
// RemoveItem calls onRemove when the removed item is the selected one. A tempname without that member does
// nothing there, as a tempname that no branch named.
struct ItemKind {
	std::function<UseResult(core::Ref<Item> &item, Game &g, HudScratch &s)> use;
	std::function<bool(const core::Ref<Item> &item, const Game &g)> isWorn;
	std::function<PickResult(core::Ref<Item> &item, Game &g, PickScratch &s)> onPick;
	std::function<void(core::Ref<Item> &item, Game &g)> onDrop, onRemove;
};

// The locals of DrawGUI that the combining rules use, bound by reference, as HudScratch (a struct of its own: the
// HudScratch object stands in another block of DrawGUI). extract.py writes the members. DrawGUI applies one rule per
// call, so by the rule of docs/ARCHITECTURE.md 7.3 every local that DrawGUI itself does not use and whose
// declaration has no effect is a local of the rules (M32: tools/refactor/extract.py analyse). Only MouseSlot is left.
struct CombineScratch {
	int &MouseSlot; // carried value read by: every combining rule (the inventory slot the held item is dropped on, which DrawGUI sets)
};

// A rule for dragging the held item (SelectedItem) onto the target (the item in the slot it is dropped on) in the
// inventory. DrawGUI applies the first rule that matches, where its combining chain stood; when none matches, it
// says "You cannot combine these two items.", as the final else of that chain did.
struct CombineRule {
	std::function<bool(const core::Ref<Item> &held, const core::Ref<Item> &target)> matches;
	std::function<UseResult(core::Ref<Item> &held, core::Ref<Item> &target, Game &g, CombineScratch &s)> apply;
};

// The locals of Use914 that the recipes use, bound by reference, as HudScratch. extract.py writes the members.
// Use914 runs one recipe per call, so by the rule of docs/ARCHITECTURE.md 7.3 every local that Use914 itself does
// not use and whose declaration has no effect is a local of the recipes (M32: tools/refactor/extract.py analyse).
// Only it2, the result, is left.
struct Refine914Scratch {
	bbRef<Item> &it2; // carried value read by: the recipes that return it on a path that does not set it (Null then: Use914 declares it right before the lookup); Use914 assigns the result to it
};

// A recipe of SCP-914: refine works on the item in the intake booth with the knob at setting ("rough", "coarse",
// "1:1", "fine" or "very fine"), puts what comes out at (x, y, z) in the output booth and returns the new item, or
// Null. Use914 looks the item up in refineByName by its template's name, where its chain on the name stood; if
// that gives no entry with refine, in refineByKind by its tempname; if that gives none either, it leaves the item
// at (x, y, z), as the final else of the tempname chain did. A branch of several names has one entry for each.
struct Refine914 {
	std::function<core::Ref<Item>(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s)> refine;
};

namespace content {

// The register functions of the handler files, which content::registerItems calls in this order.
void registerItemsWearables(Registries &reg); // content/items/use_wearables.cpp
void registerItemsMedical(Registries &reg); // content/items/use_medical.cpp
void registerItemsDocuments(Registries &reg); // content/items/use_documents.cpp
void registerItemsRadio(Registries &reg); // content/items/use_radio.cpp
void registerItemsNavigator(Registries &reg); // content/items/use_navigator.cpp
void registerItemsScp(Registries &reg); // content/items/use_scp.cpp
void registerItemsInventory(Registries &reg); // content/items/inventory.cpp
void registerItemsCombine(Registries &reg); // content/items/combine.cpp
void registerItemsRecipes914(Registries &reg); // content/items/recipes914.cpp

} // namespace content
