#include "core/coverage.h"

#include <cstdlib>
#include <fstream>
#include <map>
#include <string>
#include <utility>

namespace core::coverage {

namespace {

// The counts, written by the destructor: a function-local static is destroyed when the program leaves main.
struct Counts {
	std::map<std::pair<std::string, std::string>, long long> hits;
	~Counts() {
		const char *file = std::getenv("BB_COVERAGE");
		if (!file) return;
		std::ofstream out(file, std::ios::binary);
		for (const auto &[k, n] : hits) out << k.first << '\t' << k.second << '\t' << n << '\n';
	}
};

} // namespace

bool on() {
	static const bool enabled = std::getenv("BB_COVERAGE") != nullptr;
	return enabled;
}

void hit(std::string_view kind, std::string_view key) {
	static Counts counts;
	++counts.hits[{std::string(kind), std::string(key)}];
}

} // namespace core::coverage
