// Data/items.ini against the CreateItemTemplate calls it replaced, and the parser of the file (M28).
#include "check.h"
#include "game.h"

#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <optional>
#include <string>
#include <string_view>

namespace {

// One CreateItemTemplate call of the original InitItemTemplates and what the code did right after it.
struct GoldenTemplate {
	std::string_view name, tempname, model, invimg, img;
	float scale;
	std::string_view tex, invimg2;
	int anim, texflags;
	std::optional<int> sound; // it->sound = sound
	std::optional<std::array<float, 3>> color; // EntityColor(it->obj, r, g, b)
};

const GoldenTemplate kGolden[] = {
#include "item_templates_golden.inc"
};

bool sameFloat(float a, float b) {
	return std::bit_cast<std::uint32_t>(a) == std::bit_cast<std::uint32_t>(b);
}

void testBaseFile() {
	// game_tests runs in the repository root, so the base data file is found as the game finds it.
	std::ifstream file("Data/items.ini", std::ios::binary);
	const std::string text{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
	std::string error;
	const std::vector<ItemTemplateSpec> specs = parseItemTemplates(text, error);
	check(!text.empty() && error.empty(), "Data/items.ini is there and parses");
	check(specs.size() == std::size(kGolden), "one section per CreateItemTemplate call, 131");

	for (size_t i = 0; i < specs.size() && i < std::size(kGolden); i++) {
		const ItemTemplateSpec &s = specs[i];
		const GoldenTemplate &g = kGolden[i];
		const bool names = s.name == g.name && s.tempname == g.tempname;
		const bool paths =
		    s.model == g.model && s.invimg == g.invimg && s.img == g.img && s.tex == g.tex && s.invimg2 == g.invimg2;
		const bool numbers = sameFloat(s.scale, g.scale) && s.anim == g.anim && s.texflags == g.texflags;
		const bool sound = s.sound == g.sound.value_or(1); // without an assignment it stays CreateItemTemplate's 1
		bool color = s.color.size() == (g.color ? 3u : 0u);
		for (size_t c = 0; color && c < s.color.size(); c++) color = sameFloat(s.color[c], (*g.color)[c]);
		check(names, "name and tempname, in call order");
		check(paths, "model, invimg, img, tex and invimg2 are the strings the call passed");
		check(numbers, "scale has the bits of the original argument; anim and texflags are the same");
		check(sound, "sound is what InitItemTemplates assigned");
		check(color, "color is what EntityColor got, with the same bits");
		if (!(names && paths && numbers && sound && color))
			std::printf("  in section %zu, [%s|%s]\n", i + 1, s.name.c_str(), s.tempname.c_str());
	}
}

constexpr std::string_view kRequired = "name = n\ntempname = t\nmodel = m\ninvimg = i\nscale = 1\n";

// True if parsing fails and the reason starts with "line <line>:".
bool failsAt(const std::string &text, int line) {
	std::string error;
	const std::vector<ItemTemplateSpec> specs = parseItemTemplates(text, error);
	return specs.empty() && error.starts_with("line " + std::to_string(line) + ":");
}

constexpr std::string_view kTwoSections = "; a comment\n"
                                          "\n"
                                          "[First|paper]\r\n"
                                          "  name =  Two  Words \t\r\n"
                                          "tempname=paper\n"
                                          "model = GFX\\items\\paper.x\n"
                                          "invimg = GFX\\items\\INVpaper.jpg\n"
                                          "\t; an indented comment\n"
                                          "scale = 0.003\n"
                                          "[Second|misc]\n"
                                          "name = Second\ntempname = misc\nmodel = m.b3d\ninvimg = inv.jpg\n"
                                          "img = a=b.jpg\nscale = 1.02\ntex = t.png\ninvimg2 = inv2.jpg\nanim = 1\n"
                                          "texflags = 11\nsound = 66\ncolor = 255, 0 ,12.5"; // no line end at the end

void testParser() {
	std::string error;
	const std::vector<ItemTemplateSpec> specs = parseItemTemplates(kTwoSections, error);
	check(error.empty() && specs.size() == 2, "comments, blank lines and CR LF line ends are accepted");
	if (specs.size() == 2) {
		const ItemTemplateSpec &a = specs[0], &b = specs[1];
		check(a.name == "Two  Words" && a.tempname == "paper", "blanks around a value go, blanks inside stay");
		check(a.model == "GFX\\items\\paper.x", "a path keeps its backslashes");
		check(sameFloat(a.scale, 0.003f), "scale is read as the float literal 0.003f");
		check(a.img.empty() && a.tex.empty() && a.invimg2.empty() && a.anim == 0 && a.texflags == 9,
		    "keys left out have CreateItemTemplate's defaults");
		check(a.sound == 1 && a.color.empty(), "no sound key: 1, no color key: no EntityColor");
		check(b.img == "a=b.jpg", "a value may contain =");
		check(sameFloat(b.scale, 1.02f) && b.anim == 1 && b.texflags == 11 && b.sound == 66,
		    "the numbers of the second section");
		check(b.tex == "t.png" && b.invimg2 == "inv2.jpg", "tex and invimg2");
		check(b.color.size() == 3 && sameFloat(b.color[0], 255.0f) && sameFloat(b.color[1], 0.0f) &&
		        sameFloat(b.color[2], 12.5f),
		    "color is three floats, blanks around the commas allowed");
	}

	const std::string section = "[a|b]\n" + std::string(kRequired); // lines 1-6
	check(failsAt(section + "this is no key\n", 7), "a line that is no section, key or comment is an error");
	check(failsAt(section + "colour = 1, 2, 3\n", 7), "an unknown key is an error");
	check(failsAt(section + "scale = 2\n", 7), "a key twice in a section is an error");
	check(failsAt(section + "anim = 1.5\n", 7), "an int must be a whole number");
	check(failsAt(section + "texflags = \n", 7), "an empty number is an error");
	check(failsAt("[a|b]\nscale = 0.5x\n", 2), "a float must be the whole value");
	check(failsAt(section + "color = 1, 2\n", 7), "color needs three numbers");
	check(failsAt(section + "color = 1, 2, 3, 4\n", 7), "color takes no more than three numbers");
	check(failsAt(section + "[a|b\n", 7), "a section name ends with ]");
	check(failsAt(section + "[a|b]\n" + std::string(kRequired), 7), "a section name is unique");
	check(failsAt("name = n\n" + section, 1), "a key before the first section is an error");
	check(failsAt(section + "[c|d]\nname = n\n[e|f]\n" + std::string(kRequired), 7),
	    "a section without its required keys is an error, reported at the section");
	check(failsAt(section + "\n[c|d]\nname = n\n", 8), "also the last section");

	const std::string bom = "\xEF\xBB\xBF";
	std::string bomError;
	const std::vector<ItemTemplateSpec> withBom = parseItemTemplates(bom + "; saved by Notepad\n" + section, bomError);
	check(bomError.empty() && withBom.size() == 1 && withBom[0].name == "n", "a leading byte order mark is skipped");
	check(failsAt(bom + section + "this is no key\n", 7), "after a byte order mark the lines keep their numbers");

	const auto noTemplates = [](const std::string &text) {
		std::string error;
		return parseItemTemplates(text, error).empty() && error == "no item templates";
	};
	check(noTemplates(""), "an empty file is an error");
	check(noTemplates("; a comment\n\n  \r\n"), "a file of comments and blank lines is an error");
	check(noTemplates(bom), "a byte order mark alone is an error");
}

} // namespace

void testItemTemplates() {
	testBaseFile();
	testParser();
}
