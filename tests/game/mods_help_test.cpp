// The console page "help mods" and help pages made of lines (content/console/commands.cpp, docs/ARCHITECTURE.md 7.9).
#include "check.h"
#include "game.h"
#include "content/register_base.h"

void testModsHelp() {
	Registries reg;
	content::registerConsole(reg);
	const ConsoleCommand *mods = reg.console.find("mods");
	check(mods != nullptr && mods->run && mods->help, "the command mods has a help page");

	const std::string line = "******************************";
	const std::vector<std::string> head{"HELP - mods", line, "Lists the active mods and their versions,", "then the disabled mods and why."};
	std::vector<std::string> page = head;
	page.insert(page.end(), {"No mod adds console commands.", line});
	check(modsHelpPage(reg.console) == page, "the base game's commands are not listed");

	const auto run = [](Game &, ConsoleScratch &) {};
	check(reg.console.add("m38lab_scan", {.run = run, .help = helpFromLines({"HELP - m38lab_scan", "Scans."}), .usage = "m38lab_scan [range]"}) &&
	        reg.console.alias("m38lab_s", "m38lab_scan") && reg.console.add("m38lab_page", {.help = helpFromLines({"x"}), .usage = "m38lab_page"}) &&
	        reg.console.add("m38lab_quiet", {.run = run}),
	    "mod commands for the next checks");
	page = head;
	page.insert(page.end(), {"Commands that mods add:", "- m38lab_scan [range]", line});
	check(modsHelpPage(reg.console) == page, "a command with a run and a usage is listed once; one without either is not");

	reg.console.find("m38lab_s")->help(game());
	const bbRef<ConsoleMsg> last = bbFirst<ConsoleMsg>(); // CreateConsoleMsg puts a message in front of the list
	const bbRef<ConsoleMsg> first = last != nullptr ? bbAfter(last) : nullptr;
	check(first != nullptr && first->txt == "HELP - m38lab_scan" && last->txt == "Scans.", "a help page of lines prints them in order");
	for (bbRef<ConsoleMsg> m : {last, first})
		if (m != nullptr) bbDelete(m);
}
