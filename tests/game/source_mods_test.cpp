// Source mods: registerSourceMods and ModContext::log (mod/mod_manager.cpp, docs/ARCHITECTURE.md 15.6).
#include "check.h"
#include "game.h"
#include "mod/mod_api.h"

#include <iterator>
#include <vector>

void testSourceMods() {
	check(sourceMods().empty(), "game_tests has no source mods");

	// Each test mod adds a console command under its ctx.id, so the registry lists the calls in their order.
	const auto add = [](ModContext &ctx) { (void)ctx.reg.console.add(ctx.id, {.usage = ctx.id}); };
	const SourceMod table[] = {{"a", add}, {"b", add}, {"c", add}, {"d", add}};
	ModList mods;
	mods.active = {{.id = "B"}, {.id = "a"}}; // B has the higher priority
	mods.disabled = {{.id = "c", .disabledReason = "load_order.txt disables it"}};
	Registries reg;
	registerSourceMods(reg, mods, table);
	std::vector<std::string> calls;
	for (const ConsoleCommand &c : reg.console) calls.push_back(c.usage);
	check(calls == std::vector<std::string>{"a", "B"},
	    "the active mods are registered lowest priority first, matched without regard to case, under the folder name; a "
	    "disabled mod and one that is not installed are not");

	registerSourceMods(reg, {}, table);
	check(std::distance(reg.console.begin(), reg.console.end()) == 2, "without active mods nothing is registered");

	const std::string id = "a";
	ModContext{id, reg}.log("the key x is taken");
	const bbRef<ConsoleMsg> msg = bbFirst<ConsoleMsg>(); // CreateConsoleMsg puts a message in front of the list
	check(msg != nullptr && msg->txt == "a: the key x is taken" && msg->r == 255 && msg->g == 150 && msg->b == 0,
	    "log writes the line after the id, in orange, to the console");
	if (msg != nullptr) bbDelete(msg);
}
