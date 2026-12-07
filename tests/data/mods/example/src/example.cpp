// The code of the example mod (README.md, Modding; src/game/mod/mod_api.h): the event example_lab, which the spawn
// rule of Data/events.ini places in room2scps, and the console command example_hello. The rest of the mod is data,
// in Data/. The target scpcb_example is the game with this file compiled in.
#include "mod/mod_api.h"

namespace example {

// The first time the player is in the event's room: a message and the achievement example_visitor of
// Data/achievementstrings.ini. EventState remembers it, and save.txt keeps EventState.
EventFlow updateLab(bbRef<Event> &e, Game &g, EventScratch &) {
	if (e->room == g.world.playerRoom && bbEq(e->EventState, 0.0f)) {
		e->EventState = 1.0f;
		g.hud.msg = "Someone left a note and a janitor here.";
		g.hud.msgTimer = 70.0f * 6.0f;
		GiveAchievement("example_visitor");
	}
	return EventFlow::Next;
}

// example_hello [name]: a greeting in the console, for the name after the command or for the player.
void hello(Game &g, ConsoleScratch &) {
	const std::string &input = g.console.consoleInput;
	const size_t space = input.find(' ');
	const std::string name = space == std::string::npos ? "" : Trim(input.substr(space + 1));
	CreateConsoleMsg("Hello, " + (name.empty() ? std::string("player") : name) + ", from the example mod!", 0, 255, 0);
}

} // namespace example

void register_example(ModContext &ctx) {
	if (ctx.reg.events.add("example_lab", {.update = example::updateLab}) == nullptr) ctx.log("the event example_lab is taken");
	const ConsoleCommand hello{.run = example::hello,
	    .help = helpFromLines({"HELP - example_hello", "******************************", "Says hello to the name you give,",
	        "or to you.", "******************************"}),
	    .usage = "example_hello [name]"};
	if (ctx.reg.console.add("example_hello", hello) == nullptr) ctx.log("the console command example_hello is taken");
}
