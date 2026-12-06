#pragma once

// Coverage of the content chains for the replay oracle (docs/ARCHITECTURE.md 14, tools/regress.py coverage).
// With BB_COVERAGE=<file> set, hit() counts per (kind, key), and the counts are written to <file>, sorted, one
// "kind<TAB>key<TAB>count" line each, when the program ends: when bbMain returns, at End, at a RuntimeError and
// when the automation script quits (every way that leaves through main). A crash leaves through _exit in the
// engine (engine/gx/entry.cpp) and writes nothing. Without hits no file is written.
//
// A hit site reads
//     if (core::coverage::on()) core::coverage::hit("event", e->EventName);
// so that nothing else is evaluated when coverage is off. A hit must change nothing: no Rand, no engine call, no
// field access through Null or a deleted object (test the reference with core::get first).
#include <string_view>

namespace core::coverage {
[[nodiscard]] bool on(); // BB_COVERAGE is set; read once
void hit(std::string_view kind, std::string_view key);
} // namespace core::coverage
