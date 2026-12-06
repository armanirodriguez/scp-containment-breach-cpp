#pragma once

#include "bblang.h"
#include "bbapi.h"
#include "userlibs.h"

#include <string_view>

// Warnings that are noise for translated Blitz code: unused parameters / locals / functions,
// unreachable code after Return, locals hiding globals, constant conditions, Select with only Default.
#ifdef _MSC_VER
#pragma warning(disable : 4100 4101 4189 4505 4702 4456 4457 4458 4459 4127 4065)
#endif
