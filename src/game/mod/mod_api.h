#pragma once

// The one header a source mod includes (docs/ARCHITECTURE.md 15.6).
//
// A source mod is a mod whose folder has C++ files in src/: mods/<id>/src/*.cpp. With the CMake option
// SCPCB_SOURCE_MODS the build compiles the src/*.cpp of every mod in SCPCB_MODS_DIR (mods/ by default) into
// scpcb.exe; the target scpcb_example does so for tests/data/mods/example. <id> is the folder name, and it must be a
// C++ identifier. The mod puts its code in the namespace <id> and defines, outside it,
//
//   void register_<id>(ModContext &ctx);
//
// which registers its content into ctx.reg as content::registerBase registers the base game's. It runs once, at
// startup, after the base content and the data content of mods (registerSourceMods in mod/mod_manager.h), and only
// while the mod is active: installed in mods/ (its data files are there), and not disabled by load_order.txt or a
// missing requirement. add() of a key that is taken and replace() of one that is not there return nullptr and change
// nothing: the mod logs it (ctx.log) and goes on without that entry.
//
// game.h declares the whole game: Game (game()), Registries and the Def types of the content, core::Ref and
// core::each (core/blitz.h), the Blitz commands (bbapi.h) and their typed facade (eng/api.h, with the handle types
// of eng/handles.h), and ModSaveHooks for the mod's data in the sidecar of
// saves (mod/mod_manager.h). The names are today's: the API is unstable until the old global names are gone (M48).
#include "game.h"

#include <string>

struct ModContext {
	const std::string &id; // the mod's id, its folder name
	Registries &reg; // the registries, with the base content and the data content of mods in them
	// A problem, for the debug log and, in orange, the console, as the mod manager reports them: "<id>: <line>".
	void log(const std::string &line) const;
};
