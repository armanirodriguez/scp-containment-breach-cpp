#pragma once

// The content registries of docs/ARCHITECTURE.md 7.1.
//
// Registry: string key -> Def, iterated in registration order. Keys compare exactly. The entries live in a deque,
// so the address of an entry stays the same while later ones are added.
//
// What fails, and how the caller learns of it (nothing is logged here, and nothing ends the program):
// - add() of a key that is already taken (as a key or an alias) returns nullptr and changes nothing.
//   Base registration (register_base.cpp) treats that as fatal; the mod manager disables the mod.
// - replace() of an unknown key returns nullptr and adds nothing. A replaced entry keeps its position and its
//   address, and its aliases see the new definition. Logging the override is the caller's job.
// - alias() returns false and changes nothing when the new key is taken or the target is unknown.
// - After freeze(), add(), replace() and alias() fail as above. Calling them then is a bug of the caller.
//
// OrderedRules: the image of an else-if chain whose conditions are not plain keys. first(args...) returns the
// first rule r, in order, for which r.matches(args...) is true, or nullptr. Rule has a member "matches" that can
// be called with the arguments (a member function or a std::function).
#include <deque>
#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <utility>

namespace core {

template <class Def>
class Registry {
public:
	Registry() = default;
	Registry(const Registry &) = delete; // byKey_ points into defs_
	Registry &operator=(const Registry &) = delete;

	[[nodiscard]] Def *add(std::string key, Def def) {
		if (frozen_ || byKey_.contains(key)) return nullptr;
		Def &d = defs_.emplace_back(std::move(def));
		byKey_.emplace(std::move(key), &d);
		return &d;
	}
	[[nodiscard]] Def *replace(std::string_view key, Def def) {
		auto it = byKey_.find(key);
		if (frozen_ || it == byKey_.end()) return nullptr;
		*it->second = std::move(def);
		return it->second;
	}
	[[nodiscard]] bool alias(std::string key, std::string_view target) {
		auto it = byKey_.find(target);
		if (frozen_ || it == byKey_.end() || byKey_.contains(key)) return false;
		byKey_.emplace(std::move(key), it->second);
		return true;
	}
	[[nodiscard]] const Def *find(std::string_view key) const {
		auto it = byKey_.find(key);
		return it == byKey_.end() ? nullptr : it->second;
	}
	auto begin() const { return defs_.begin(); }
	auto end() const { return defs_.end(); }
	void freeze() { frozen_ = true; }

private:
	std::deque<Def> defs_; // addresses stay stable
	std::map<std::string, Def *, std::less<>> byKey_;
	bool frozen_ = false;
};

template <class Rule>
class OrderedRules {
public:
	void append(Rule r) { rules_.push_back(std::move(r)); } // base rules in chain order, or a mod fallback
	void prepend(Rule r) { rules_.push_front(std::move(r)); } // a mod rule that takes precedence
	template <class... A>
	[[nodiscard]] const Rule *first(const A &...args) const {
		for (const Rule &r : rules_)
			if (r.matches(args...)) return &r;
		return nullptr;
	}

private:
	std::deque<Rule> rules_;
};

} // namespace core
