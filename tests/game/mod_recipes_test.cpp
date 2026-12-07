// The SCP-914 recipes of mods (mod/mod_data.cpp): the sections of Data/scp914.ini, a file only mods have, read from
// the test mod tests/data/mods/m39lab merged into the game's (missing) file.
#include "check.h"
#include "game.h"

#include <fstream>
#include <iterator>

namespace {

std::string read(const std::string &file) {
	std::ifstream in(file, std::ios::binary);
	return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

} // namespace

void testModRecipes914() {
	using Kind = Recipe914Step::Kind;
	std::vector<std::string> log;
	check(read("Data/scp914.ini").empty(), "the game has no Data/scp914.ini");
	const std::string merged = mergeIni("", {{"m39lab", read("tests/data/mods/m39lab/Data/scp914.ini")}}, log);
	check(log.empty(), "the test mod merges without problems");

	const std::vector<ModRecipe914> recipes = parseRecipes914(merged, log);
	check(recipes.size() == 3, "three recipes: [kind:] names no item");
	if (recipes.size() == 3) {
		const ModRecipe914 &mask = recipes[0], &key = recipes[1], &bad = recipes[2];
		check(mask.key == "gas mask" && !mask.byKind && mask.steps.size() == 5, "a recipe by item name, in lower case, with five steps");
		if (mask.steps.size() == 5) {
			const Recipe914Step &rough = mask.steps.at("rough"), &coarse = mask.steps.at("coarse"), &same = mask.steps.at("1:1"),
			                    &fine = mask.steps.at("fine"), &veryFine = mask.steps.at("very fine");
			check(rough.kind == Kind::Remove && same.kind == Kind::Keep, "remove and keep");
			check(coarse.kind == Kind::Decal && coarse.decal == 0 && coarse.size == 0.12f, "a decal, its size 0.12 where left out");
			check(fine.kind == Kind::Item && fine.name == "Ballistic Vest" && fine.tempname == "vest", "an item by name and tempname");
			check(veryFine.kind == Kind::Npc && veryFine.name == "classd", "an NPC by the key of its type, in lower case");
		}
		check(key.key == "key1" && key.byKind && key.steps.size() == 2, "a recipe by tempname; settings in lower case");
		if (key.steps.size() == 2) {
			const Recipe914Step &same = key.steps.at("1:1"), &fine = key.steps.at("fine");
			check(same.kind == Kind::Decal && same.decal == 7 && same.size == 0.5f, "a decal with a size");
			check(fine.kind == Kind::Item && fine.name == "Level 2 Key Card" && fine.tempname == "key2", "the item's fields are trimmed");
		}
		check(bad.key == "bad steps" && bad.steps.empty(), "malformed steps are left out: the item is kept on those settings");
	}
	const std::string must = " is skipped: it must be keep, remove, decal <id 0 to 20> [size], item <name>|<tempname> or npc <type>";
	check(log == std::vector<std::string>{"scp914.ini [kind:key1] nonsense is skipped: the settings are rough, coarse, 1:1, fine and very fine", "scp914.ini [kind:] is skipped: it names no item", "scp914.ini [bad steps] rough = keep me" + must, "scp914.ini [bad steps] coarse = decal 21" + must, "scp914.ini [bad steps] 1:1 = decal 0 -1" + must, "scp914.ini [bad steps] fine = item onlyname" + must, "scp914.ini [bad steps] very fine = npc" + must},
	    "each malformed recipe and step is logged");
}
