// Shared declarations of the transpiled game: constants, Types, globals and function prototypes.
// Machine-translated from Main.bb of SCP - Containment Breach v1.3.11 and its includes, now maintained as C++.
//
// This is the umbrella header of the transition; M50 removes it. The declarations are in the headers below,
// grouped by the module that owns them. During the transition those headers include nothing themselves and
// are only included through this file, in an order that keeps every declaration in front of its first use
// and every Type complete, or only declared, at the same places as before the split (the tokdiff proof of
// M07 rests on that):
// - core/blitz.h (the engine and the warning settings) and core/forward.h (every Type, declared) come first,
//   with the typed engine facade between them (eng/handles.h, eng/api.h and eng/scoped.h since M42), so that
//   members of Game and fields of the Types can have handle types.
// - core/registry.h and the headers of the definitions that struct Registries holds (ui/achievements.h since
//   M16) come before app/game_state.h, because Game holds the registries by value. mod/mod_manager.h (since
//   M36) comes there too, because Game holds a ModList by value. The headers of src/content that define what a
//   registry holds (content/console/console.h since M15, then content/rooms/rooms.h, content/items/items.h,
//   content/npcs/npcs.h and content/events/events.h, in the order their steps were merged) come right behind
//   it, for the same reason.
// - app/game_state.h (struct Game, which holds every global variable since M14) and app/legacy_globals.h (the
//   old names of the globals, as references to its members, until M44-M48 remove them) come next: the members
//   need only declared Types, and every header behind them may use an old name.
// - audio/types.h and world/types.h come before npc, event and player, whose Types are defined behind theirs.
// - event/event.h comes before audio/sound.h and world/room.h: they have prototypes with default arguments
//   that take an Event.
// audio and world keep their Types in a types.h of their own for that reason: the Types must stand before
// event/event.h and the functions behind it. Elsewhere a header has the Types of its module too.
#ifndef GAME_H
#define GAME_H

#include "core/blitz.h"
#include "eng/handles.h"
#include "eng/api.h"
#include "eng/scoped.h"
#include "core/forward.h"
#include "core/registry.h"
#include "ui/achievements.h"
#include "mod/mod_manager.h"
#include "content/console/console.h"
#include "content/rooms/rooms.h"
#include "content/items/items.h"
#include "content/npcs/npcs.h"
#include "content/events/events.h"

#include "app/game_state.h"
#include "app/legacy_globals.h"

#include "core/math.h"
#include "core/ini.h"
#include "core/util.h"
#include "core/strict_load.h"
#include "core/coverage.h"

#include "audio/types.h"
#include "world/types.h"

#include "npc/npc.h"
#include "event/event.h"
#include "item/item.h"
#include "player/player.h"

#include "world/room.h"
#include "world/door.h"
#include "world/particles.h"
#include "audio/sound.h"

#include "ui/aatext.h"
#include "ui/console.h"
#include "ui/menu.h"
#include "ui/hud.h"
#include "save/save.h"

#include "app/difficulty.h"
#include "app/render.h"
#include "app/app.h"
#include "save/save_io.h"

#endif
