#pragma once

// The console commands of the base game (docs/ARCHITECTURE.md 7.9). game.h includes this header in front of
// app/game_state.h, because Registries holds the console registry by value. The handlers and their registration
// are in content/console/commands.cpp.
#include <functional>

struct Game;

// The locals of UpdateConsole that the run handlers use, bound by reference: they stay declared in UpdateConsole,
// so each handler sees them as its branch did (CONVENTIONS.md 4.15). extract.py writes the members.
struct ConsoleScratch {
	int &c;
	int &sf;
	int &b;
	int &t;
	std::string &texname;
	std::string &args;
	std::string &StrTemp2;
	std::string &StrTemp3;
	bbRef<ItemTemplate> &itt;
	bbRef<Npc> &n;
	bbRef<Sound> &snd;
	bbRef<Event> &e;
	std::string &StrTemp;
	int &temp;
	int &i;
	bbRef<Event> &ev;
	bbRef<Room> &r;
	bbRef<Item> &it;
};

// An entry of the console registry. The key is the lower-case command name, and the other names of a command are
// aliases of its entry. UpdateConsole calls run for a command, and the "help" command calls help for "help
// <name>". Either may be empty: the help pages "1" to "3" are no commands, and most commands have no help page.
struct ConsoleCommand {
	std::function<void(Game &g, ConsoleScratch &s)> run;
	std::function<void(Game &g)> help;
};
