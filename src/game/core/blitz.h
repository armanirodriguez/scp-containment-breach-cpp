#pragma once

#include "bblang.h"
#include "bbapi.h"
#include "userlibs.h"

#include <iterator>
#include <string_view>
#include <utility>

// Warnings that are noise for translated Blitz code: unused parameters / locals / functions,
// unreachable code after Return, locals hiding globals, constant conditions, Select with only Default.
#ifdef _MSC_VER
#pragma warning(disable : 4100 4101 4189 4505 4702 4456 4457 4458 4459 4127 4065)
#endif

// Modern spellings of the Blitz object model of bblang.h (docs/ARCHITECTURE.md 5). They change none of its
// semantics: lists in creation order, deleting during iteration is safe, a deleted object equals Null.
namespace core {
template <class T>
using Ref = bbRef<T>; // counted reference; a dead object == Null

template <class T>
class Each { // for (Ref<Npc> n : each<Npc>())  is  For n.NPCs = Each NPCs
	struct It {
		Ref<T> cur; // holds a reference, so the body may delete *cur
		Ref<T> operator*() const { return cur; }
		It &operator++() {
			cur = bbAfter(cur);
			return *this;
		}
		bool operator==(std::default_sentinel_t) const { return cur == nullptr; }
	};

public:
	It begin() const { return {bbFirst<T>()}; }
	std::default_sentinel_t end() const { return {}; }
};
template <class T>
Each<T> each() {
	return {};
}
template <class T>
[[nodiscard]] Ref<T> make() {
	return bbNew<T>();
}
template <class T>
void destroy(Ref<T> r) {
	bbDelete(std::move(r));
}
template <class T>
T *get(const Ref<T> &r) { // for new code: an explicit null check, no log
	return static_cast<T *>(r.live());
}
} // namespace core
