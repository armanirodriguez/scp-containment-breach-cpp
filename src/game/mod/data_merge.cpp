// Merged data files (docs/ARCHITECTURE.md 15.4; mod_manager.h has the rules).
#include "game.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <string.h>

namespace fs = std::filesystem;

namespace {

struct Line {
	std::string text; // without its line break
	std::string eol; // "\r\n", "\n", "\r", or "" for the last line of a file that does not end with a break
};

// The lines of a text, broken as GetINIString's ReadINILine breaks them: at every CR or LF, CR LF counting once.
std::vector<Line> splitLines(std::string_view text) {
	std::vector<Line> lines;
	while (!text.empty()) {
		const size_t end = text.find_first_of("\r\n");
		if (end == std::string_view::npos) {
			lines.push_back({std::string(text), ""});
			break;
		}
		const size_t len = text.substr(end, 2) == "\r\n" ? 2 : 1;
		lines.push_back({std::string(text.substr(0, end)), std::string(text.substr(end, len))});
		text.remove_prefix(end + len);
	}
	return lines;
}

// GetINIString takes a line that starts with [ for a section, named by the text between its first and last
// characters, in lower case: Mid(line, 2, Len(line) - 2).
bool isSection(const std::string &text) {
	return text.starts_with('[');
}
std::string sectionName(const std::string &text) {
	return Lower(text.size() < 2 ? std::string() : text.substr(1, text.size() - 2));
}

// The key of a line as GetINIString compares it, Lower(Trim(<the text before the first =>)), or "" without =.
std::string keyOf(const std::string &text) {
	const size_t eq = text.find('=');
	return eq == std::string::npos ? std::string() : Lower(Trim(text.substr(0, eq)));
}

// The merged text as lines, with the operations of the rules.
class Merge {
public:
	explicit Merge(std::string_view base) : lines_(splitLines(base)) {
		for (const Line &l : lines_) {
			if (!l.eol.empty()) {
				eol_ = l.eol;
				break;
			}
		}
	}

	// The first section of that name (lower case), as GetINIString finds it, or npos.
	[[nodiscard]] size_t find(const std::string &name) const {
		for (size_t i = 0; i < lines_.size(); i++)
			if (isSection(lines_[i].text) && sectionName(lines_[i].text) == name) return i;
		return std::string::npos;
	}
	// The line after the section that starts at header: the next section, or the end.
	[[nodiscard]] size_t end(size_t header) const {
		size_t i = header + 1;
		while (i < lines_.size() && !isSection(lines_[i].text)) i++;
		return i;
	}
	void erase(size_t from, size_t to) { lines_.erase(lines_.begin() + from, lines_.begin() + to); }
	void insert(size_t at, const std::string &text) {
		if (at == lines_.size() && at > 0 && lines_.back().eol.empty()) lines_.back().eol = eol_;
		lines_.insert(lines_.begin() + at, Line{text, eol_});
	}
	void append(const std::string &text) { insert(lines_.size(), text); }

	// Sets key to the value part of modLine (the text after its first =) in the section that starts at header.
	void set(size_t header, const std::string &key, const std::string &modLine) {
		const std::string value = modLine.substr(modLine.find('=') + 1);
		const size_t stop = end(header);
		for (size_t i = header + 1; i < stop; i++) {
			if (keyOf(lines_[i].text) == key) {
				lines_[i].text = lines_[i].text.substr(0, lines_[i].text.find('=') + 1) + value;
				return;
			}
		}
		size_t at = stop; // behind the section's last line that is not blank
		while (at > header + 1 && Trim(lines_[at - 1].text).empty()) at--;
		insert(at, modLine);
	}

	[[nodiscard]] std::string text() const {
		std::string out;
		for (const Line &l : lines_) out += l.text + l.eol;
		return out;
	}

private:
	std::vector<Line> lines_;
	std::string eol_ = "\r\n";
};

void apply(Merge &merge, const std::string &label, std::string_view mod, std::vector<std::string> &log) {
	if (mod.starts_with("\xEF\xBB\xBF")) mod.remove_prefix(3); // the byte order mark some editors write
	const std::vector<Line> lines = splitLines(mod);
	size_t i = 0;
	for (; i < lines.size() && !isSection(lines[i].text); i++) {
		const std::string key = keyOf(lines[i].text);
		if (!key.empty() && key[0] != ';') // a comment's key starts with ;
			log.push_back(label + ": " + Trim(lines[i].text) + " stands before the first section and is ignored");
	}
	while (i < lines.size()) {
		const std::string &header = lines[i].text;
		const std::string name = sectionName(header);
		const size_t first = ++i;
		while (i < lines.size() && !isSection(lines[i].text)) i++;

		bool remove = false; // the first remove line decides, as GetINIString would read it
		for (size_t k = first; k < i; k++) {
			if (keyOf(lines[k].text) == "remove") {
				remove = Trim(lines[k].text.substr(lines[k].text.find('=') + 1)) == "1";
				break;
			}
		}
		if (remove) {
			bool found = false;
			for (size_t h; (h = merge.find(name)) != std::string::npos; found = true) merge.erase(h, merge.end(h));
			if (!found) log.push_back(label + ": there is no section " + header + " to remove");
			continue;
		}

		const size_t h = merge.find(name);
		if (h == std::string::npos) {
			merge.append(header);
			for (size_t k = first; k < i; k++) merge.append(lines[k].text);
			continue;
		}
		for (size_t k = first; k < i; k++) {
			const std::string key = keyOf(lines[k].text);
			if (!key.empty() && key[0] != ';' && key != "remove") merge.set(h, key, lines[k].text);
		}
	}
}

std::string readAll(const fs::path &file, bool &ok) {
	std::ifstream in(file, std::ios::binary);
	ok = bool(in);
	return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

} // namespace

std::string mergeIni(std::string_view base, const std::vector<std::pair<std::string, std::string>> &mods,
    std::vector<std::string> &log) {
	Merge merge(base);
	for (const auto &[label, text] : mods) apply(merge, label, text, log);
	return merge.text();
}

std::vector<IniSection> iniSections(std::string_view text) {
	std::vector<IniSection> sections;
	IniSection *section = nullptr; // where the lines go; nullptr before the first section and in a later one of a name
	for (const auto &l : splitLines(text)) { // auto: out here, Line also names the Blitz command
		if (isSection(l.text)) {
			const std::string name = sectionName(l.text);
			const bool seen = std::ranges::any_of(sections, [&](const IniSection &s) { return s.name == name; });
			section = seen ? nullptr : &sections.emplace_back(IniSection{name, {}});
			continue;
		}
		const std::string key = keyOf(l.text);
		if (section == nullptr || key.empty() || std::ranges::any_of(section->keys, [&](const auto &k) { return k.first == key; }))
			continue;
		section->keys.emplace_back(key, Trim(l.text.substr(l.text.find('=') + 1)));
	}
	return sections;
}

bool mergeDataFiles(const std::string &root, const ModList &mods,
    const std::function<std::string(const std::string &)> &baseFile, std::vector<std::string> &log) {
	// The file name in lower case -> its name and the mods' copies, lowest priority first.
	std::map<std::string, std::pair<std::string, std::vector<fs::path>>> files;
	for (auto m = mods.active.rbegin(); m != mods.active.rend(); ++m) {
		std::error_code ec, ec2;
		const fs::path data = fs::path(root) / m->id / "Data";
		for (fs::directory_iterator it(data, ec), end; !ec && it != end; it.increment(ec)) {
			if (!it->is_regular_file(ec2) || _wcsicmp(it->path().extension().c_str(), L".ini") != 0) continue;
			std::string name;
			try {
				name = it->path().filename().string();
			} catch (const std::system_error &) { // a name the ANSI code page cannot spell, as the engine's listDir skips
				log.push_back(data.generic_string() + ": a file whose name has characters the game cannot use is skipped");
				continue;
			}
			auto &[shown, copies] = files[Lower(name)];
			if (shown.empty()) shown = name;
			copies.push_back(it->path());
		}
	}
	if (files.empty()) return false;

	const fs::path dir = fs::path(root) / ".merged" / "Data";
	std::error_code ec;
	fs::remove_all(dir.parent_path(), ec); // the merge of an earlier start may hold files that no mod ships now
	if (!ec) fs::create_directories(dir, ec);
	if (ec) {
		log.push_back("Cannot rebuild " + dir.parent_path().generic_string() + ", so data files are not merged: " +
		    ec.message());
		return false;
	}
	for (const auto &[lower, entry] : files) {
		const auto &[name, copies] = entry;
		std::vector<std::pair<std::string, std::string>> texts;
		bool ok = false;
		for (const fs::path &copy : copies) {
			std::string text = readAll(copy, ok);
			if (ok)
				texts.emplace_back(copy.generic_string(), std::move(text));
			else
				log.push_back("Cannot read " + copy.generic_string() + ", it is not merged");
		}
		const std::string base = readAll(baseFile("Data/" + name), ok); // a file the game lacks: the mods' alone
		const fs::path out = dir / name;
		std::ofstream file(out, std::ios::binary);
		file << mergeIni(base, texts, log);
		file.close();
		if (!file) {
			log.push_back("Cannot write " + out.generic_string());
			fs::remove(out, ec);
		}
	}
	return true;
}
