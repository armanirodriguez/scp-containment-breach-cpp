#include "game.h"
#include "content/register_base.h"

// The console commands of the base game (docs/ARCHITECTURE.md 7.9). extract.py moves them here from the two
// chains of UpdateConsole (ui/console.cpp) with the jobs in tools/refactor/jobs/M15: first the help pages of the
// "help" command, then the commands. Each handler is the body of its branch, token for token.

// Puts a help page on the entry of key, or on a new entry when no command has that name (the pages "1" to "3").
static void setHelp(core::Registry<ConsoleCommand> &reg, const std::string &key, std::function<void(Game &g)> help) {
	if (const ConsoleCommand *have = reg.find(key)) {
		ConsoleCommand c = *have;
		c.help = std::move(help);
		if (reg.replace(key, std::move(c)) == nullptr) RuntimeError("Base content: the console registry is frozen");
	} else {
		content::add(reg, key, ConsoleCommand{.help = std::move(help)});
	}
}

static void registerHelp(core::Registry<ConsoleCommand> &reg) {
}

static void registerCommands(core::Registry<ConsoleCommand> &reg) {
}

void content::registerConsole(Registries &reg) {
	registerCommands(reg.console);
	registerHelp(reg.console); // after the commands: a help page goes on the entry of its command
}
