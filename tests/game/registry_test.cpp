// core::Registry and core::OrderedRules (docs/ARCHITECTURE.md 7.1).
#include "check.h"
#include "core/registry.h"

#include <functional>
#include <string>
#include <vector>

namespace {

struct Def {
	int value = 0;
};

std::vector<int> values(const core::Registry<Def> &reg) {
	std::vector<int> out;
	for (const Def &d : reg) out.push_back(d.value);
	return out;
}

struct Rule {
	std::function<bool(int)> matches;
	int id = 0;
};

} // namespace

void testRegistry() {
	core::Registry<Def> reg;
	Def *b = reg.add("b", {1});
	check(b != nullptr && reg.add("a", {2}) != nullptr && reg.add("c", {3}) != nullptr, "add of new keys succeeds");
	check(values(reg) == std::vector<int>{1, 2, 3}, "iteration is in registration order, not key order");

	check(reg.add("a", {9}) == nullptr, "add of a duplicate key fails");
	check(values(reg) == std::vector<int>{1, 2, 3} && reg.find("a")->value == 2, "a failed add changes nothing");

	for (int i = 0; i < 1000; i++) (void)reg.add("k" + std::to_string(i), {i});
	check(reg.find("b") == b && b->value == 1, "addresses stay valid across later adds");

	Def *r = reg.replace("b", {7});
	check(r == b && reg.find("b")->value == 7, "replace changes the entry in place");
	check(values(reg)[0] == 7, "replace keeps the position");
	check(reg.replace("nope", {1}) == nullptr && reg.find("nope") == nullptr, "replace of an unknown key fails");

	check(reg.alias("bee", "b"), "alias of a known key succeeds");
	check(reg.find("bee") == b, "an alias finds the same entry");
	check(values(reg).size() == 1003, "an alias adds no entry");
	(void)reg.replace("bee", {8});
	check(b->value == 8, "replace through an alias changes the entry");
	check(!reg.alias("x", "nope") && reg.find("x") == nullptr, "alias of an unknown target fails");
	check(!reg.alias("a", "c") && reg.find("a")->value == 2, "alias onto a taken key fails");
	check(reg.add("bee", {1}) == nullptr, "add of a key taken by an alias fails");

	check(reg.find("B") == nullptr, "keys compare exactly");
	check(reg.find("unknown") == nullptr, "find of an unknown key gives nullptr");

	reg.freeze();
	check(reg.add("new", {1}) == nullptr && reg.find("new") == nullptr, "add after freeze fails");
	check(reg.replace("a", {5}) == nullptr && reg.find("a")->value == 2, "replace after freeze fails");
	check(!reg.alias("ay", "a"), "alias after freeze fails");
	check(reg.find("c")->value == 3, "find works after freeze");

	core::OrderedRules<Rule> rules;
	check(rules.first(1) == nullptr, "no rules: no match");
	rules.append({[](int x) { return x > 0; }, 1});
	rules.append({[](int x) { return x > 5; }, 2});
	rules.append({[](int x) { return x < 0; }, 3});
	check(rules.first(10)->id == 1, "the first matching rule wins");
	check(rules.first(-1)->id == 3, "later rules are asked when earlier ones do not match");
	check(rules.first(0) == nullptr, "no matching rule gives nullptr");
	rules.prepend({[](int x) { return x == 10; }, 4});
	check(rules.first(10)->id == 4 && rules.first(3)->id == 1, "a prepended rule takes precedence");
}
