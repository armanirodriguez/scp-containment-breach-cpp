// content::set, the base registration of one hook of an entry (docs/ARCHITECTURE.md 7.2).
#include "check.h"
#include "game.h"
#include "content/register_base.h"

#include <functional>
#include <iterator>

namespace {

struct TwoHooks {
	std::function<int()> first, second;
};

} // namespace

void testRegisterBase() {
	core::Registry<TwoHooks> reg;
	content::set(reg, "a", &TwoHooks::second, [] { return 2; });
	const TwoHooks *a = reg.find("a");
	check(a != nullptr && !a->first && a->second() == 2, "set of a new key adds an entry with only that member");

	content::set(reg, "a", &TwoHooks::first, [] { return 1; });
	check(reg.find("a") == a && a->first() == 1 && a->second() == 2, "set of another member keeps the first, in place");

	check(reg.alias("b", "a"), "alias for the next check");
	content::set(reg, "b", &TwoHooks::second, [] { return 3; });
	check(a->first() == 1 && a->second() == 3, "set through an alias changes the entry");
	check(std::distance(reg.begin(), reg.end()) == 1, "set of a known key or alias adds no entry");
}
