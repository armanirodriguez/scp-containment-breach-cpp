// core::each, make, destroy and get against the bblang semantics (docs/ARCHITECTURE.md 5, CONVENTIONS 4.9).
// A Type of its own: the game's Types need the engine for their entities.
#include "check.h"
#include "core/blitz.h"

#include <vector>

namespace {

struct Thing : bbObj {
	int id = 0;
};

std::vector<int> ids() {
	std::vector<int> out;
	for (core::Ref<Thing> t : core::each<Thing>()) out.push_back(core::get(t)->id);
	return out;
}

core::Ref<Thing> makeThing(int id) {
	core::Ref<Thing> t = core::make<Thing>();
	core::get(t)->id = id;
	return t;
}

} // namespace

void testBlitz() {
	for (int i = 1; i <= 3; i++) makeThing(i);
	check(ids() == std::vector<int>{1, 2, 3}, "each visits objects in creation order");

	std::vector<int> seen;
	for (core::Ref<Thing> t : core::each<Thing>()) {
		seen.push_back(core::get(t)->id);
		if (core::get(t)->id == 2) core::destroy(t);
	}
	check(seen == std::vector<int>{1, 2, 3}, "deleting the current object does not end the iteration");
	check(ids() == std::vector<int>{1, 3}, "the deleted object is gone from the list");

	seen.clear();
	for (core::Ref<Thing> t : core::each<Thing>()) {
		seen.push_back(core::get(t)->id);
		if (core::get(t)->id == 1) makeThing(4);
	}
	check(seen == std::vector<int>{1, 3, 4}, "an object created during iteration is visited");

	seen.clear();
	for (core::Ref<Thing> t : core::each<Thing>()) {
		seen.push_back(core::get(t)->id);
		if (core::get(t)->id == 4) makeThing(6);
	}
	check(seen == std::vector<int>{1, 3, 4, 6}, "an object created while on the last object is visited");

	seen.clear();
	for (core::Ref<Thing> t : core::each<Thing>()) {
		seen.push_back(core::get(t)->id);
		if (core::get(t)->id == 1) core::destroy(bbAfter(t));
	}
	check(seen == std::vector<int>{1, 4, 6}, "an object deleted ahead of the iteration is skipped");

	bool held = false;
	for (core::Ref<Thing> t : core::each<Thing>()) {
		if (core::get(t)->id != 4) continue;
		core::destroy(t);
		held = t.raw()->bb_refs == 2; // t and the iterator
	}
	check(held, "the iterator holds a reference while the body runs");
	check(ids() == std::vector<int>{1, 6}, "the list after the deletions");

	core::Ref<Thing> kept = makeThing(5);
	check(core::get(kept) != nullptr, "get gives a live object");
	core::destroy(kept);
	check(kept == nullptr, "a deleted object equals Null");
	check(core::get(kept) == nullptr, "get gives nullptr for a deleted object");
	check(core::get(core::Ref<Thing>()) == nullptr, "get gives nullptr for Null");

	bbDeleteEach<Thing>();
	check(ids().empty(), "the list is empty again");
}
