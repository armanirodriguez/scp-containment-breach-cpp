#pragma once

// The registration of the base game's content (docs/ARCHITECTURE.md 7.2). Include it after game.h.
//
// The content is in src/content/<domain>/, and each domain has one register function, defined in its main file
// and declared here. registerBase calls them in a fixed order; there is no static self-registration. bbMain
// calls registerBase once, right after startMods and before anything uses a registry.
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

namespace content {

void registerBase(Registries &reg);

void registerConsole(Registries &reg); // content/console/commands.cpp
void registerRooms(Registries &reg); // content/rooms/register.cpp
void registerItems(Registries &reg); // content/items/register.cpp
void registerNpcs(Registries &reg); // content/npcs/types.cpp
void registerEvents(Registries &reg); // content/events/register.cpp

// Base registration: a key that is taken, or an alias of a key that is not there, is a bug of the base game and
// ends the program (ARCHITECTURE.md 7.1). The registry itself only reports the failure.
template <class Def>
void add(core::Registry<Def> &reg, const std::string &key, Def def) {
	if (reg.add(key, std::move(def)) == nullptr) RuntimeError("Base content: the key \"" + key + "\" is taken");
}

template <class Def>
void alias(core::Registry<Def> &reg, const std::string &key, std::string_view target) {
	if (!reg.alias(key, target)) RuntimeError("Base content: \"" + key + "\" cannot be an alias of \"" + std::string(target) + "\"");
}

// For an entry that several chains fill, one hook per chain (an NPC kind's create, update and speed): sets the
// member field of the entry of key (also through an alias) and keeps its other members; adds the entry, with only
// that member set, when there is none yet.
template <class Def, class F>
void set(core::Registry<Def> &reg, const std::string &key, F Def::*field, std::type_identity_t<F> value) {
	const Def *have = reg.find(key);
	Def def = have != nullptr ? *have : Def{};
	def.*field = std::move(value);
	if (have == nullptr)
		add(reg, key, std::move(def));
	else if (reg.replace(key, std::move(def)) == nullptr)
		RuntimeError("Base content: \"" + key + "\" cannot be replaced");
}

} // namespace content
