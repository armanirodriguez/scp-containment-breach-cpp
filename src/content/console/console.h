#pragma once

// The console commands of the base game (docs/ARCHITECTURE.md 7.9). game.h includes this header in front of
// app/game_state.h, because Registries holds the console registry by value. The handlers and their registration
// are in content/console/commands.cpp.
#include <functional>

struct Game;

// The locals of UpdateConsole that the run handlers use, bound by reference: they stay declared in UpdateConsole,
// so each handler sees them as its branch did (CONVENTIONS.md 4.15). extract.py writes the members. UpdateConsole runs
// one command per call, so by the rule of docs/ARCHITECTURE.md 7.3 every local that UpdateConsole itself does not use
// and whose declaration has no effect is a local of the run handlers (M32: tools/refactor/extract.py analyse). Only
// StrTemp is left.
struct ConsoleScratch {
	std::string &StrTemp; // carried value read by: nobody (UpdateConsole sets it to the command name; every run handler that binds it writes it before reading it)
};

// An entry of the console registry. The key is the lower-case command name, and the other names of a command are
// aliases of its entry. UpdateConsole calls run for a command, and the "help" command calls help for "help
// <name>". Either may be empty: the help pages "1" to "3" are no commands, and most commands have no help page.
struct ConsoleCommand {
	std::function<void(Game &g, ConsoleScratch &s)> run;
	std::function<void(Game &g)> help;
};
