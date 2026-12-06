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

static void helpPage1(Game &g) {
	CreateConsoleMsg("LIST OF COMMANDS - PAGE 1/3");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("- asd");
	CreateConsoleMsg("- status");
	CreateConsoleMsg("- camerapick");
	CreateConsoleMsg("- ending");
	CreateConsoleMsg("- noclipspeed");
	CreateConsoleMsg("- noclip");
	CreateConsoleMsg("- injure [value]");
	CreateConsoleMsg("- infect [value]");
	CreateConsoleMsg("- heal");
	CreateConsoleMsg("- teleport [room name]");
	CreateConsoleMsg("- spawnitem [item name]");
	CreateConsoleMsg("- wireframe");
	CreateConsoleMsg("- 173speed");
	CreateConsoleMsg("- 106speed");
	CreateConsoleMsg("- 173state");
	CreateConsoleMsg("- 106state");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Use " + Chr(34) + "help 2/3" + Chr(34) + " to find more commands.");
	CreateConsoleMsg("Use " + Chr(34) + "help [command name]" + Chr(34) + " to get more information about a command.");
	CreateConsoleMsg("******************************");
}

static void helpPage2(Game &g) {
	CreateConsoleMsg("LIST OF COMMANDS - PAGE 2/3");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("- spawn [npc type] [state]");
	CreateConsoleMsg("- reset096");
	CreateConsoleMsg("- disable173");
	CreateConsoleMsg("- enable173");
	CreateConsoleMsg("- disable106");
	CreateConsoleMsg("- enable106");
	CreateConsoleMsg("- halloween");
	CreateConsoleMsg("- sanic");
	CreateConsoleMsg("- scp-420-j");
	CreateConsoleMsg("- godmode");
	CreateConsoleMsg("- revive");
	CreateConsoleMsg("- noclip");
	CreateConsoleMsg("- showfps");
	CreateConsoleMsg("- 096state");
	CreateConsoleMsg("- debughud");
	CreateConsoleMsg("- camerafog [near] [far]");
	CreateConsoleMsg("- gamma [value]");
	CreateConsoleMsg("- infinitestamina");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Use " + Chr(34) + "help [command name]" + Chr(34) + " to get more information about a command.");
	CreateConsoleMsg("******************************");
}

static void helpPage3(Game &g) {
	CreateConsoleMsg("- playmusic [clip + .wav/.ogg]");
	CreateConsoleMsg("- notarget");
	CreateConsoleMsg("- unlockexits");
}

static void helpAsd(Game &g) {
	CreateConsoleMsg("HELP - asd");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Actives godmode, noclip, wireframe and");
	CreateConsoleMsg("sets fog distance to 20 near, 30 far");
	CreateConsoleMsg("******************************");
}

static void helpCamerafog(Game &g) {
	CreateConsoleMsg("HELP - camerafog");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Sets the draw distance of the fog.");
	CreateConsoleMsg("The fog begins generating at 'CameraFogNear' units");
	CreateConsoleMsg("away from the camera and becomes completely opaque");
	CreateConsoleMsg("at 'CameraFogFar' units away from the camera.");
	CreateConsoleMsg("Example: camerafog 20 40");
	CreateConsoleMsg("******************************");
}

static void helpGamma(Game &g) {
	CreateConsoleMsg("HELP - gamma");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Sets the gamma correction.");
	CreateConsoleMsg("Should be set to a value between 0.0 and 2.0.");
	CreateConsoleMsg("Default is 1.0.");
	CreateConsoleMsg("******************************");
}

static void helpNoclip(Game &g) {
	CreateConsoleMsg("HELP - noclip");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Toggles noclip, unless a valid parameter");
	CreateConsoleMsg("is specified (on/off).");
	CreateConsoleMsg("Allows the camera to move in any direction while");
	CreateConsoleMsg("bypassing collision.");
	CreateConsoleMsg("******************************");
}

static void helpGodmode(Game &g) {
	CreateConsoleMsg("HELP - godmode");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Toggles godmode, unless a valid parameter");
	CreateConsoleMsg("is specified (on/off).");
	CreateConsoleMsg("Prevents player death under normal circumstances.");
	CreateConsoleMsg("******************************");
}

static void helpWireframe(Game &g) {
	CreateConsoleMsg("HELP - wireframe");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Toggles wireframe, unless a valid parameter");
	CreateConsoleMsg("is specified (on/off).");
	CreateConsoleMsg("Allows only the edges of geometry to be rendered,");
	CreateConsoleMsg("making everything else transparent.");
	CreateConsoleMsg("******************************");
}

static void helpSpawnitem(Game &g) {
	CreateConsoleMsg("HELP - spawnitem");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Spawns an item at the player's location.");
	CreateConsoleMsg("Any name that can appear in your inventory");
	CreateConsoleMsg("is a valid parameter.");
	CreateConsoleMsg("Example: spawnitem Key Card Omni");
	CreateConsoleMsg("******************************");
}

static void helpSpawn(Game &g) {
	CreateConsoleMsg("HELP - spawn");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Spawns an NPC at the player's location.");
	CreateConsoleMsg("Valid parameters are:");
	CreateConsoleMsg("008zombie / 049 / 049-2 / 066 / 096 / 106 / 173");
	CreateConsoleMsg("/ 178-1 / 372 / 513-1 / 966 / 1499-1 / class-d");
	CreateConsoleMsg("/ guard / mtf / apache / tentacle");
	CreateConsoleMsg("******************************");
}

static void helpRevive(Game &g) {
	CreateConsoleMsg("HELP - revive");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Resets the player's death timer after the dying");
	CreateConsoleMsg("animation triggers.");
	CreateConsoleMsg("Does not affect injury, blood loss");
	CreateConsoleMsg("or 008 infection values.");
	CreateConsoleMsg("******************************");
}

static void helpTeleport(Game &g) {
	CreateConsoleMsg("HELP - teleport");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Teleports the player to the first instance");
	CreateConsoleMsg("of the specified room. Any room that appears");
	CreateConsoleMsg("in rooms.ini is a valid parameter.");
	CreateConsoleMsg("******************************");
}

static void helpStopsound(Game &g) {
	CreateConsoleMsg("HELP - stopsound");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Stops all currently playing sounds.");
	CreateConsoleMsg("******************************");
}

static void helpCamerapick(Game &g) {
	CreateConsoleMsg("HELP - camerapick");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Prints the texture name and coordinates of");
	CreateConsoleMsg("the model the camera is pointing at.");
	CreateConsoleMsg("******************************");
}

static void helpStatus(Game &g) {
	CreateConsoleMsg("HELP - status");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Prints player, camera, and room information.");
	CreateConsoleMsg("******************************");
}

static void helpWeed(Game &g) {
	CreateConsoleMsg("HELP - 420");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Generates dank memes.");
	CreateConsoleMsg("******************************");
}

static void helpPlaymusic(Game &g) {
	CreateConsoleMsg("HELP - playmusic");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Will play tracks in .ogg/.wav format");
	CreateConsoleMsg("from " + Chr(34) + "SFX\\Music\\Custom\\" + Chr(34) + ".");
	CreateConsoleMsg("******************************");
}

static void registerHelp(core::Registry<ConsoleCommand> &reg) {
	setHelp(reg, "1", helpPage1);
	setHelp(reg, "", helpPage1);
	setHelp(reg, "2", helpPage2);
	setHelp(reg, "3", helpPage3);
	setHelp(reg, "asd", helpAsd);
	setHelp(reg, "camerafog", helpCamerafog);
	setHelp(reg, "gamma", helpGamma);
	setHelp(reg, "noclip", helpNoclip);
	setHelp(reg, "fly", helpNoclip);
	setHelp(reg, "godmode", helpGodmode);
	setHelp(reg, "god", helpGodmode);
	setHelp(reg, "wireframe", helpWireframe);
	setHelp(reg, "spawnitem", helpSpawnitem);
	setHelp(reg, "spawn", helpSpawn);
	setHelp(reg, "revive", helpRevive);
	setHelp(reg, "undead", helpRevive);
	setHelp(reg, "resurrect", helpRevive);
	setHelp(reg, "teleport", helpTeleport);
	setHelp(reg, "stopsound", helpStopsound);
	setHelp(reg, "stfu", helpStopsound);
	setHelp(reg, "camerapick", helpCamerapick);
	setHelp(reg, "status", helpStatus);
	setHelp(reg, "weed", helpWeed);
	setHelp(reg, "scp-420-j", helpWeed);
	setHelp(reg, "420", helpWeed);
	setHelp(reg, "playmusic", helpPlaymusic);
}

static void registerCommands(core::Registry<ConsoleCommand> &reg) {
}

void content::registerConsole(Registries &reg) {
	registerCommands(reg.console);
	registerHelp(reg.console); // after the commands: a help page goes on the entry of its command
}
