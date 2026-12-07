#pragma once

// The item kinds of the base game (docs/ARCHITECTURE.md 7.7), keyed by tempname. game.h includes this header in
// front of app/game_state.h, because Registries holds the item kind registry by value. The use handlers and their
// registration are in content/items/use_*.cpp, one file per group of items; content/items/register.cpp has
// content::registerItems.
#include <functional>

struct Game;
struct Registries;

// The locals of DrawGUI that the use handlers use, bound by reference: they stay declared in DrawGUI, so each
// handler sees them as its branch did (CONVENTIONS.md 4.15). extract.py writes the members.
struct HudScratch {
	int &width;
	int &height;
	int &x1;
	int &y1;
	int &x3;
	int &y3;
	bbRef<Npc> &np;
	float &dist;
	bbRef<Room> &r;
	int &temp;
	int &x;
	int &y;
	int &i;
	float &yawvalue;
	float &x2;
	float &y2;
	float &z2;
	int &xtemp;
	int &ytemp;
	std::string &strtemp;
	bbRef<Event> &e;
	bbRef<Item> &it;
};

// What a use handler tells DrawGUI. Next: DrawGUI goes on after its selected-item chain, as after any branch.
// EndHud: DrawGUI returns at once, as the "return;" of the SCP-1123 and SCP-1499 branches did.
enum class UseResult {
	Next,
	EndHud
};

// An entry of the item kind registry. DrawGUI calls use every frame while an item of that tempname is selected,
// where its selected-item chain stood; a tempname without an entry or without use takes the final else of that
// chain, which stays in DrawGUI. A branch of several tempnames has one entry for each.
struct ItemKind {
	std::function<UseResult(core::Ref<Item> &item, Game &g, HudScratch &s)> use;
};

namespace content {

// The register functions of the handler files, which content::registerItems calls in this order.
void registerItemsWearables(Registries &reg); // content/items/use_wearables.cpp
void registerItemsMedical(Registries &reg); // content/items/use_medical.cpp
void registerItemsDocuments(Registries &reg); // content/items/use_documents.cpp
void registerItemsRadio(Registries &reg); // content/items/use_radio.cpp
void registerItemsNavigator(Registries &reg); // content/items/use_navigator.cpp
void registerItemsScp(Registries &reg); // content/items/use_scp.cpp

} // namespace content
