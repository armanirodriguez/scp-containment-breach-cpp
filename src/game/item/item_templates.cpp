#include "game.h"

#include "bbpath.h"

#include <algorithm>
#include <charconv>
#include <fstream>
#include <iterator>
#include <set>

bbRef<ItemTemplate> CreateItemTemplate(std::string name, std::string tempname, std::string objpath, std::string invimgpath, std::string imgpath, float scale, std::string texturepath, std::string invimgpath2, int Anim, int texflags) {
	bbRef<ItemTemplate> it2;
	bbRef<ItemTemplate> it = bbNew<ItemTemplate>();
	int n = 0;

	// if another item shares the same object, copy it
	for (it2 = bbFirst<ItemTemplate>(); it2 != nullptr; it2 = bbAfter(it2)) {
		if (it2->objpath == objpath && it2->obj != 0) {
			it->obj = CopyEntity(it2->obj);
			it->parentobjpath = it2->objpath;
			break;
		}
	}

	if (it->obj == 0) { // it\obj = LoadMesh(objpath)
		if (Anim != 0) {
			it->obj = LoadAnimMesh_Strict(objpath);
			it->isAnim = 1;
		} else {
			it->obj = LoadMesh_Strict(objpath);
			it->isAnim = 0;
		}
		it->objpath = objpath;
	}
	it->objpath = objpath;

	int texture = 0;

	if (texturepath != "") {
		for (it2 = bbFirst<ItemTemplate>(); it2 != nullptr; it2 = bbAfter(it2)) {
			if (it2->texpath == texturepath && it2->tex != 0) {
				texture = it2->tex;
				break;
			}
		}
		if (texture == 0) { // : DebugLog texturepath
			texture = LoadTexture_Strict(texturepath, texflags);
			it->texpath = texturepath;
		}
		EntityTexture(it->obj, texture);
		it->tex = texture;
	}

	it->scale = scale;
	ScaleEntity(it->obj, scale, scale, scale, 1);

	// if another item shares the same object, copy it
	for (it2 = bbFirst<ItemTemplate>(); it2 != nullptr; it2 = bbAfter(it2)) {
		if (it2->invimgpath == invimgpath && it2->invimg != 0) {
			it->invimg = it2->invimg; // CopyImage()
			if (it2->invimg2 != 0) {
				it->invimg2 = it2->invimg2; // CopyImage()
			}
			break;
		}
	}
	if (it->invimg == 0) {
		it->invimg = LoadImage_Strict(invimgpath);
		it->invimgpath = invimgpath;
		MaskImage(it->invimg, 255, 0, 255);
	}

	if (invimgpath2 != "") {
		if (it->invimg2 == 0) {
			it->invimg2 = LoadImage_Strict(invimgpath2);
			MaskImage(it->invimg2, 255, 0, 255);
		}
	} else {
		it->invimg2 = 0;
	}

	it->imgpath = imgpath;

	// If imgpath<>"" Then
	//	it\img=LoadImage(imgpath)
	//
	//	;DebugLog imgpath
	//
	//	If it\img<>0 Then ResizeImage(it\img, ImageWidth(it\img) * MenuScale, ImageHeight(it\img) * MenuScale)
	// EndIf

	it->tempname = tempname;
	it->name = name;

	it->sound = 1;

	HideEntity(it->obj);

	return it;
}

void InitItemTemplates() {
	bbRef<ItemTemplate> it, it2;

	// The templates are the sections of Data/items.ini, created in file order with the arguments and the
	// assignments of the CreateItemTemplate calls that stood here until M28.
	std::ifstream file(bbResolvePath("Data\\items.ini"), std::ios::binary);
	if (!file) RuntimeError("Item templates Data\\items.ini not found.");
	const std::string text{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
	std::string error;
	const std::vector<ItemTemplateSpec> specs = parseItemTemplates(text, error);
	if (!error.empty()) RuntimeError("Data\\items.ini, " + error);
	for (const ItemTemplateSpec &s : specs) {
		it = CreateItemTemplate(s.name, s.tempname, s.model, s.invimg, s.img, s.scale, s.tex, s.invimg2, s.anim, s.texflags);
		it->sound = s.sound;
		if (!s.color.empty()) EntityColor(it->obj, s.color[0], s.color[1], s.color[2]);
	}

	for (it = bbFirst<ItemTemplate>(); it != nullptr; it = bbAfter(it)) {
		if (it->tex != 0) {
			if (it->texpath != "") {
				for (it2 = bbFirst<ItemTemplate>(); it2 != nullptr; it2 = bbAfter(it2)) {
					if (it2 != it && it2->tex == it->tex) {
						it2->tex = 0;
					}
				}
			}
			FreeTexture(it->tex);
			it->tex = 0;
		}
	}
}

std::vector<ItemTemplateSpec> parseItemTemplates(std::string_view text, std::string &error) {
	const auto trim = [](std::string_view s) {
		const size_t first = s.find_first_not_of(" \t\r");
		if (first == std::string_view::npos) return std::string_view{};
		return s.substr(first, s.find_last_not_of(" \t\r") - first + 1);
	};
	// The whole value is the number, read as from_chars reads it: a float rounds once, like a literal.
	const auto number = [](std::string_view s, auto &out) {
		const auto [end, ec] = std::from_chars(s.data(), s.data() + s.size(), out);
		return ec == std::errc{} && end == s.data() + s.size();
	};

	std::vector<ItemTemplateSpec> specs;
	std::set<std::string, std::less<>> sections, keys; // keys: those the current section has given
	std::string problem;
	int lineNo = 0, problemLine = 0, sectionLine = 0;
	// The keys without a default; on a problem, problemLine is the section's line.
	const auto complete = [&] {
		for (std::string_view key : {"name", "tempname", "model", "invimg", "scale"}) {
			if (!keys.contains(key)) {
				problem = "the section that starts here has no " + std::string(key);
				problemLine = sectionLine;
				return false;
			}
		}
		return true;
	};

	if (text.starts_with("\xEF\xBB\xBF")) text.remove_prefix(3); // the byte order mark some editors write
	for (size_t pos = 0; pos < text.size() && problem.empty();) {
		const size_t end = std::min(text.find('\n', pos), text.size());
		const std::string_view line = trim(text.substr(pos, end - pos));
		pos = end + 1;
		problemLine = ++lineNo;
		if (line.empty() || line.front() == ';') continue;

		if (line.front() == '[') {
			if (line.back() != ']') {
				problem = "a section name must end with ]";
			} else if (specs.empty() || complete()) {
				if (!sections.emplace(line.substr(1, line.size() - 2)).second) {
					problem = "the section " + std::string(line) + " is there twice";
				} else {
					specs.emplace_back();
					keys.clear();
					sectionLine = lineNo;
				}
			}
			continue;
		}

		const size_t eq = line.find('=');
		if (eq == std::string_view::npos) {
			problem = "a line must be [section], key = value or a ; comment";
			continue;
		}
		if (specs.empty()) {
			problem = "a key before the first section";
			continue;
		}
		const std::string_view key = trim(line.substr(0, eq)), value = trim(line.substr(eq + 1));
		ItemTemplateSpec &s = specs.back();
		bool ok = true;
		if (key == "name")
			s.name = value;
		else if (key == "tempname")
			s.tempname = value;
		else if (key == "model")
			s.model = value;
		else if (key == "invimg")
			s.invimg = value;
		else if (key == "img")
			s.img = value;
		else if (key == "scale")
			ok = number(value, s.scale);
		else if (key == "tex")
			s.tex = value;
		else if (key == "invimg2")
			s.invimg2 = value;
		else if (key == "anim")
			ok = number(value, s.anim);
		else if (key == "texflags")
			ok = number(value, s.texflags);
		else if (key == "sound")
			ok = number(value, s.sound);
		else if (key == "color") { // r, g, b: three numbers with commas between them
			s.color.clear();
			for (std::string_view rest = value; ok;) {
				const size_t comma = rest.find(',');
				ok = number(trim(rest.substr(0, comma)), s.color.emplace_back());
				if (comma == std::string_view::npos) break;
				rest.remove_prefix(comma + 1);
			}
			ok = ok && s.color.size() == 3;
		} else {
			problem = "unknown key " + std::string(key);
			continue;
		}
		if (!ok)
			problem = "the value of " + std::string(key) + " is not " + (key == "color" ? "r, g, b" : "a number");
		else if (!keys.emplace(key).second)
			problem = "the key " + std::string(key) + " is there twice";
	}
	if (problem.empty() && specs.empty()) {
		error = "no item templates"; // else the game would stop later, at the first CreateItem
		return {};
	}
	if (problem.empty()) complete();
	if (problem.empty()) return specs;
	error = "line " + bbStr(problemLine) + ": " + problem;
	return {};
}
