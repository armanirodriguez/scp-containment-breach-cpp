// The NPC types of mods (mod/mod_data.cpp): the sections of Data/NPCs.ini with a key base, read from the test mod
// tests/data/mods/m39lab merged into the game's file, and the types they add after the base types.
#include "check.h"
#include "game.h"
#include "content/register_base.h"

#include <algorithm>
#include <fstream>
#include <iterator>

namespace {

std::string read(const std::string &file) {
	std::ifstream in(file, std::ios::binary);
	return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

} // namespace

void testModNpcTypes() {
	std::vector<std::string> log;
	const std::string base = read("Data/NPCs.ini");
	check(!base.empty() && parseModNpcTypes(base, log).empty() && log.empty(), "the game's Data/NPCs.ini has no types of mods");

	const std::string merged = mergeIni(base, {{"m39lab", read("tests/data/mods/m39lab/Data/NPCs.ini")}}, log);
	check(log.empty(), "the test mod merges without problems");
	const std::vector<ModNpcType> parsed = parseModNpcTypes(merged, log);
	check(parsed.size() == 7 && parsed[0].key == "guard", "seven types are well formed, in the order of the sections: the mod's"
	                                                      " [guard] went into the base section [Guard]");
	if (parsed.size() == 7) {
		const ModNpcType &big = parsed[1], &ghost = parsed[2], &statue = parsed[3];
		check(big.key == "m39lab_bigguard" && big.base == "guard" && big.texture == "GFX\\npcs\\body1.jpg" && big.scale == 1.5f &&
		        big.speed == 3.5f,
		    "the key and base in lower case, the texture, the scale and the speed");
		check(big.consoleNames == std::vector<std::string>{"bigguard", "bg", "guard", "big guard", "bg"},
		    "console names split at commas, trimmed, in lower case, the empty one left out");
		check(ghost.base == "m39lab_bigguard" && ghost.consoleNames.empty() && ghost.scale == 1.0f && !ghost.speed &&
		        ghost.texture.empty(),
		    "an empty consoleNames gives none; scale 1, no speed and no texture where left out");
		check(statue.consoleNames == std::vector<std::string>{"m39lab_statue"}, "the key is the console name where left out");
	}
	const std::string bad = " is skipped: base must name an NPC type, scale be a number above 0 and speed a number";
	check(log == std::vector<std::string>{"NPCs.ini [m39lab_badscale]" + bad, "NPCs.ini [m39lab_badspeed]" + bad, "NPCs.ini [m39lab_nobase]" + bad},
	    "each malformed type is logged");

	log.clear();
	Registries reg;
	content::registerNpcs(reg); // without active mods: the base types only
	addModNpcTypes(reg.npcTypes, parsed, log);
	const NpcType *big = reg.npcTypes.find("m39lab_bigguard"), *ghost = reg.npcTypes.find("m39lab_ghost"),
	              *statue = reg.npcTypes.find("m39lab_statue"), *plain = reg.npcTypes.find("m39lab_notexture");
	check(big && ghost && statue && plain && std::distance(reg.npcTypes.begin(), reg.npcTypes.end()) == 25,
	    "four types are added after the 21 base types");
	if (big && ghost && statue && plain) {
		check(big->legacyId == 128 && ghost->legacyId == 129 && statue->legacyId == 130 && plain->legacyId == 131,
		    "NPC bytes from 128 on, in the order of the sections");
		check(findNpcType(reg.npcTypes, NpcKind(129)) == ghost && big->modKey == "m39lab_bigguard" && ghost->modKey == "m39lab_ghost",
		    "findNpcType finds them by byte; modKey is the key");
		check(big->mtfName == "guard" && big->create && big->update && !big->speedChange && big->consoleSpawned,
		    "a type copies its base type's update and speed hooks and mtfName, and has its own create and spawn hooks");
		check(statue->speedChange && ghost->mtfName == "guard" && ghost->update, "a speed hook, and the hooks of a mod's type, are copied");
		check(big->consoleNames == std::vector<std::string>{"bigguard", "bg"} && ghost->consoleNames.empty(),
		    "console names that are taken or not one word are left out");
		check(findNpcConsoleName(reg.npcTypes, "bg") == big && findNpcConsoleName(reg.npcTypes, "m39lab_statue") == statue &&
		        findNpcConsoleName(reg.npcTypes, "guard") == reg.npcTypes.find("guard"),
		    "the spawn command finds them; the base type keeps its name");
	}
	check(reg.npcTypes.find("m39lab_unknown") == nullptr && reg.npcTypes.find("m39lab_plane") == nullptr &&
	        reg.npcTypes.find("guard")->legacyId == 3,
	    "an unknown base, a base without a create hook and a taken key are skipped");
	const std::string head = "NPCs.ini [m39lab_bigguard] consoleNames: ";
	const std::string word = " is skipped: it is not one word, or a type has it";
	check(log == std::vector<std::string>{"NPCs.ini [guard] is skipped: the key is taken", head + "guard" + word, head + "big guard" + word, head + "bg" + word, "NPCs.ini [m39lab_unknown] is skipped: base names no NPC type that can be created", "NPCs.ini [m39lab_plane] is skipped: base names no NPC type that can be created", "NPCs.ini [m39lab_notexture] texture is skipped: there is no file GFX\\npcs\\nosuchfile.jpg"},
	    "each skipped type, name and texture is logged");

	// The bytes run out after 254.
	std::vector<ModNpcType> many;
	for (int i = 0; i < 124; i++) many.push_back({.key = "m39lab_t" + std::to_string(i), .base = "classd"});
	log.clear();
	addModNpcTypes(reg.npcTypes, many, log);
	check(reg.npcTypes.find("m39lab_t122") && reg.npcTypes.find("m39lab_t122")->legacyId == 254 && !reg.npcTypes.find("m39lab_t123"),
	    "the last type gets byte 254");
	check(log == std::vector<std::string>{"NPCs.ini [m39lab_t123] is skipped: no NPC byte is left"}, "the next one is logged");
}
