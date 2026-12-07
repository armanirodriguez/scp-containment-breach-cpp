# SCP - Containment Breach (C++)

A C++20 port of [SCP - Containment Breach](https://github.com/Regalis11/scpcb) v1.3.11, the horror game based on the works of the [SCP Foundation](https://scp-wiki.wikidot.com/) community.

The original was written in Blitz3D BASIC and ran on DirectX 7 and FMOD. This version is plain C++ on OpenGL 3.3 through [raylib](https://www.raylib.com/), builds with CMake, and needs neither Blitz3D nor any of its DLLs. The aim is the same game, so it can be modernized and modded from here.

- The game code in `src/game` was machine-translated from the original BASIC sources and is now maintained as C++. It keeps the original's names and comments, so anyone who knows the original code can find a function by its name. The files no longer follow the original's modules: the code is grouped into one directory per module (the table under [Modding](#modding); `docs/ARCHITECTURE.md`, section 3).
- The engine under `engine/` is the open-source Blitz3D runtime (scene graph, model loaders, collision, animation), ported to 64-bit C++20. It runs on a new platform layer for graphics, audio, input and windowing.
- The goal is the shipped game's behaviour, quirks included. The random number generator is the original algorithm, so a map seed should give the same facility as in v1.3.11.

## Status

These were exercised by scripted play and compared with the original code:

- launcher, menus and options
- new game and map generation
- movement and collision, doors and key cards
- items and the inventory
- saving and loading, dying
- the complete intro sequence
- every room of the three zones
- every NPC type the console can spawn, and all item templates
- audio, measured on the mixed output

Not yet verified:

- sound by ear, real fullscreen, and real keyboard and mouse
- most SCP chamber events
- the pocket dimension, the SCP-860-1 forest and the SCP-1499 dimension
- both gates and the endings

Please report anything that differs from the original game.

Differences from the original:

- The update checker and the startup videos are gone.
- A bad engine handle is logged to `error_log_N.txt` and the game carries on, as the shipped runtime did.

## Building

Windows 10 or 11, 64-bit, with:

- Visual Studio 2022 or newer, with the **Desktop development with C++** workload. It provides MSVC, CMake and Ninja.
- An internet connection the first time: CMake downloads raylib 5.5.
- A graphics card with OpenGL 3.3.

```bat
build.bat
```

This configures and builds into `build\`. The game is `build\bin\scpcb.exe`; the build also makes `build\bin\scpcb_example.exe`, the game with the code of the example mod compiled in (see Modding).

To build by hand from a Developer Command Prompt instead:

```bat
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build
```

## Playing

```bat
run.bat
```

The game reads its files relative to the working directory, and `run.bat` starts it from the repository folder.

- Settings are in `options.ini`. The launcher at startup sets the resolution, and the in-game options menu sets the rest.
- Saves go to `Saves\`.
- Command-line argument `-debug` turns on the original runtime's debug checks.

| Key | Action |
|---|---|
| W A S D | Move |
| Mouse, left click | Look; use buttons, doors and items |
| Space | Blink |
| Left Shift | Sprint |
| Left Ctrl | Crouch |
| Tab | Inventory (double-click to use, drag out to drop, drag onto another item to combine) |
| F5 | Save |
| Esc | Pause |
| F3 | Console (enable it in the options first) |

## Modding

A mod is a folder `mods\<id>\`, and a mod never needs the game's code to be edited. It can replace any file the game reads, add to the data files in `Data\`, and bring C++ code that is compiled into the game. `tests\data\mods\example` is an example of each kind. `mods\` is git-ignored, so installed mods stay local.

```
mods\<id>\
  mod.ini        name, version and requirements (optional)
  GFX\ SFX\ ...  files that replace the game's files
  Data\*.ini     merged into the game's data files
  src\*.cpp      C++ code, compiled in on request
```

- The id is the folder name. Folders whose names start with a dot are not mods (`mods\.merged` is the game's own), and folders whose names start with `[` or hold `=` are disabled, because a save could not name them.
- What a mod adds by name (events, rooms, NPC types, item kinds, achievements, console commands) should start with its id and an underscore, such as `example_lab`, so that two mods cannot collide.
- A bad entry of a mod is skipped with a message in the console. Only `items.ini` is strict: a malformed item stops the game with an error, as one in the game's own file does.

**mod.ini:**

```ini
[mod]
name = My Lab
version = 1.2
requires = base, util
```

`requires` names other mods by folder name. A mod whose required mod is missing or disabled is disabled too, and so are mods that require each other in a circle. The game says why in the console at startup.

**Load order:** `mods\load_order.txt` lists mod folder names, one per line, highest priority first. A line `-<id>` disables that mod, and lines that start with `;` are comments. Mods the file does not list follow the listed ones in alphabetical order, and without the file all mods are in that order.

- The mod listed first wins: its files replace those of the others, and its data and code are applied last, so it has the last word.
- A required mod should come after the mods that need it. Otherwise the game warns at every startup, which alphabetical order does whenever the required mod's name sorts first.
- The console command `mods` lists the active mods and the disabled ones with the reason. `help mods` also lists the console commands that mods add.

**Replacing files:** `mods\<id>\<path>` replaces `<path>`, for every file the game reads: textures, models (`.b3d`, `.x`, `.rmesh`), sounds and music, fonts and loading screens. For example, `mods\MyMod\GFX\npcs\173texture.jpg` replaces `GFX\npcs\173texture.jpg`. Folder listings, such as the custom maps under `Map Creator\Maps`, include files that only a mod adds.

**Data files:** a `Data\<file>.ini` of a mod is merged into the game's file instead of replacing it. At startup the game writes the merged copies to `mods\.merged\Data\` and reads those.

- In a section that the game's file has, the keys the mod gives are changed in place, and keys the section lacks are added to it. Everything else stays.
- `remove = 1` in a section deletes that section.
- A new section is appended at the end, so the game's rooms and items keep their numbers in saves.
- Section and key names are matched without regard to case, as the game reads them. Mods are applied lowest priority first.

So a mod can change one NPC's speed without copying the whole file:

```ini
; mods\MyMod\Data\NPCs.ini
[SCP-173]
speed = 40
```

**What data alone can add:**

| Content | File: format |
|---|---|
| Item | `items.ini`: a section `[<name>\|<tempname>]` with the keys the comment at the top of the game's file describes. The tempname decides what the item does, so a new item can reuse a kind: `paper` is a document that shows its `img`, `key1` to `key6` are key cards. |
| Room | `rooms.ini`: a section with the keys of the game's rooms (mesh path, shape, zones, commonness). |
| Things in a room | `rooms.ini`, in a new room or a game's room: `item<n> = name\|tempname\|x\|y\|z`, `door<n> = x\|y\|z\|angle[\|open[\|big[\|keycard[\|code]]]]` (open 0 or 1, big 0 to 3) and `npc<n> = type\|x\|y\|z`, in room units from the room's centre, turned with the room. They come after the room's own fill code. |
| Event placement | `events.ini`: a section `[<event>]` with `spawn = <room>`, and `id = <n>` (the n-th room of that name, or the next one after it, that has no event yet) or `prob = <chance for each room of that name>`. A room that has an event gets no other. These rules run after the game's own placement of a generated map. The event needs code, the game's or a source mod's. |
| NPC type | `NPCs.ini`: a section `[<type>]` with `base = <type>` (`classd`, `guard`, `scp173`, ...). The new type has the model and the behaviour of its base, and `texture = <file>`, `scale = <factor>`, `speed = <speed>` and `consoleNames = <names separated by commas>` for the `spawn` command change it. |
| SCP-914 recipe | `scp914.ini`, a file only mods have: a section `[<item name>]` or `[kind:<tempname>]` with `rough`, `coarse`, `1:1`, `fine` and `very fine`, each `keep`, `remove`, `decal <id> [size]`, `item <name>\|<tempname>` or `npc <type>`. It replaces the game's recipe for that item. |
| Achievement | `achievementstrings.ini`: a section `[<id>_<name>]` with `string1` (the title), `AchvDesc` and `image` (a file in `GFX\menu\achievements`, without `.jpg`). Code gives it with `GiveAchievement("<id>_<name>")`, and the achievements menu lists it after the game's. |
| SCP-294 drinks, materials, room ambience, the chunks of the SCP-1499 dimension | `SCP-294.ini`, `materials.ini`, the section `[room ambience]` of `rooms.ini`, `1499chunks.ini`: merged like the others. (`Loadingscreens\loadingscreens.ini` is not in `Data\`, so a mod replaces it whole.) |

`src\game\mod\mod_manager.h` describes each format in full.

**Source mods:** the C++ files in `mods\<id>\src\` are compiled into the game when CMake is configured with `SCPCB_SOURCE_MODS` on. `SCPCB_MODS_DIR` names another folder of mods than `mods`.

```bat
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DSCPCB_SOURCE_MODS=ON
cmake --build build
```

- The id of a source mod must be a C++ identifier. The mod includes `mod/mod_api.h`, puts its code in a namespace named after its id, and defines `void register_<id>(ModContext &ctx)`.
- That function registers the mod's content into `ctx.reg`, as `src\content` registers the game's: the hooks of events, room fills, NPC types, items and SCP-914, console commands, and `saveHooks` for data the mod keeps in saves. The game calls it once at startup, after its own content and the data of the mods, lowest priority first, and only while the mod is active: installed in `mods\` and not disabled.
- `add` of a key that is taken returns `nullptr` and changes nothing. `ctx.log` writes a line to the debug log and the console.
- Without the option nothing is compiled in, and `scpcb.exe` is the plain game. DLL plugins are not supported.
- The code a mod sees is the game's own, which is still being refactored, so the API is not stable yet.

From the example mod, `tests\data\mods\example\src\example.cpp` (shortened):

```cpp
#include "mod/mod_api.h"

namespace example {
EventFlow updateLab(bbRef<Event> &e, Game &g, EventScratch &) {
	if (e->room == g.world.playerRoom && bbEq(e->EventState, 0.0f)) {
		e->EventState = 1.0f;
		g.hud.msg = "Someone left a note and a janitor here.";
		g.hud.msgTimer = 70.0f * 6.0f;
		GiveAchievement("example_visitor");
	}
	return EventFlow::Next;
}
} // namespace example

void register_example(ModContext &ctx) {
	if (ctx.reg.events.add("example_lab", {.update = example::updateLab}) == nullptr) ctx.log("the event example_lab is taken");
}
```

**The example mod** in `tests\data\mods\example` has one of each: the document Example Note; fill entries that put the note, an open door and a janitor into the room `room2scps`; the event `example_lab`, which a spawn rule places there and `src\example.cpp` codes; the console command `example_hello`; an SCP-914 recipe for the note; the achievement `example_visitor`; and the NPC type `example_janitor`. Every build makes `build\bin\scpcb_example.exe`, the game with the example's code compiled in. To try it, copy the folder to `mods\example` and start that exe from the repository folder. The regression scenario `mods_example` plays it.

**Saves with mods:** `save.txt` keeps the format of v1.3.11. When mods are active, a save also gets a `mods.ini` in its folder, with the active mods and their versions, the NPC types of mods (they use the NPC numbers 128 to 254 in `save.txt`), the unlocked achievements of mods, and the data of each mod's `saveHooks`.

- A save whose mods are not all active shows "Missing mods: <ids>" in the load list and cannot be loaded, and neither can one whose NPC types of mods are gone.
- A save made without mods loads with mods.
- A map seed gives the same map only with the same mods in the same order.

**Changing the game itself:** the code is in `src/game`, one directory per module.

| Directory | Contents |
|---|---|
| `app/` | start-up and the main loop (`App::init` and `App::frame` in `app.cpp`, with the stages of a frame), rendering, and the state of the game: `struct Game` in `game_state.h` holds what were the global variables, and `legacy_globals.h` keeps their old names working |
| `player/` | movement, infection and SCP-427, death |
| `world/` | map generation, room loading, `FillRoom` (`fill_room.cpp`), which runs a room's fill hook and then what all rooms share, the door and button logic, lights and particles |
| `event/` | the event loop (`UpdateEvents` in `update_events.cpp`), which runs each event's update hook, and creating, placing and quick-loading events |
| `npc/` | NPC creation and update, which run the hooks of each NPC kind, and the AI helpers |
| `item/` | item templates (read from `Data\items.ini`), picking up and dropping, SCP-914 and SCP-294 |
| `ui/` | HUD and inventory, console, menus and the launcher |
| `audio/` | sounds and music |
| `save/` | saving and loading, and the `mods.ini` of a save made with mods |
| `mod/` | the mod manager (`mod.ini`, `load_order.txt`, requirements), the merge of the data files of mods, what mods add through data, the registration of source mods, and `mod_api.h`, the header a source mod includes |
| `core/` | math, INI and file-name helpers, and the `_Strict` loaders of images, meshes, textures, brushes and fonts |

What each kind of content does is in `src/content`, one function per branch of the old code, registered under its name the way a mod would register it (`docs/ARCHITECTURE.md`, section 7):

- `console/commands.cpp`: the console commands and their help pages, registered in `registerCommands` and `registerHelp`.
- `npcs/`: what each NPC kind does when it is created, updated, sped up or spawned from the console (`types.cpp`, `update.cpp`), and the MTF unit (`mtf_unit.cpp`).
- `events/`: each event's update, quick-load and new-game code, by zone (`events_lcz.cpp`, `events_hcz.cpp`, `events_ez.cpp`) or in a file of its own for the big ones; `spawn_rules.cpp` places the events in a new map.
- `rooms/`: what each room puts in place when it is filled (`rooms_lcz.cpp`, `rooms_hcz.cpp`, `rooms_ez.cpp`, `rooms_special.cpp`).
- `items/`: what each item does when it is selected, worn, picked up, dropped or combined, and the SCP-914 recipes (`recipes914.cpp`).

To add a room:

1. Add its section to `Data\rooms.ini`: mesh path, shape, zone and commonness.
2. If it needs props, doors or items, give it a fill hook in `src/content/rooms` and register it under the room's name in that file's `registerFills`.
3. If it needs scripted behaviour, give it an event: an update hook in `src/content/events`, registered in that file's `registerUpdates`, and a `CreateEvent` call in `src/content/events/spawn_rules.cpp`.

The code uses the Blitz command names: `LoadTexture`, `PositionEntity`, `PlaySound` and so on. `engine/api/bbapi.h` lists all of them with their C++ signatures, with int handles. `src/game/eng/api.h`, which `tools/genapi.py` generates too (`tools/handle_kinds.txt` says which parameters and results are handles), has the commands that take or return a handle again with typed handles (`eng::Entity`, `eng::Texture`, `eng::Channel` and the others of `src/game/eng/handles.h`). A call with a typed argument picks them by itself; a call that creates a handle for a typed field is written `eng::CreatePivot()`.

## Project layout

| Path | Contents |
|---|---|
| `src/game/` | the game |
| `src/content/` | the game's content, registered the way a mod's would be: the console commands, the NPC kinds, the events, the room fills, the item behaviour and the SCP-914 recipes (`register_base.cpp` registers them all) |
| `engine/blitz3d/`, `engine/bbruntime/`, `engine/stdutil/` | Blitz3D runtime: 3D scene, loaders, collision, animation, and the command implementations |
| `engine/gx/` | platform layer on raylib: OpenGL 3.3 renderer, 2D canvases and fonts, audio mixer, input, window, files |
| `engine/api/` | the command API the game calls: `bbapi.h` and `glue/` are generated from `builtins.txt` by `tools/genapi.py`; also stand-ins for the FMOD and Win32 calls the game made directly, and the mod overlay (`bbpath.cpp`) |
| `engine/lang/bblang.h` | language support for the translated code: Blitz conversions and rounding, Type objects and lists, arrays, `Data` |
| `docs/` | `ARCHITECTURE.md`: how the code is organised and the design it is moving to, including the modding model; `CONVENTIONS.md`: rules for contributors; `MIGRATION.md`: the numbered steps of the refactor and their status |
| `tests/` | engine tests; `tests/game/` holds the unit tests of the game, `tests/scenarios/` the game scenarios of the regression checks, and `tests/data/mods/` the mods of the tests and the example mod |
| `GFX/`, `SFX/`, `Data/`, `Loadingscreens/`, `Map Creator/Maps/` | game assets and data |

## Tests

```bat
tools\vcenv.cmd ctest --test-dir build --output-on-failure
```

Eight tests cover the engine:

- language runtime
- file, bank and string commands
- model loading
- 2D drawing and fonts
- 3D rendering
- audio
- input
- a combined smoke test that also checks the mod overlay

Some of them open a window. They drive it with scripted input and do not take the mouse or keyboard.

Seven more cover the game's code and open no window. The last six are Python scripts and are registered only if CMake finds Python 3:

- `game_tests`: unit tests of the game, in `tests/game/`, linked with the game's objects.
- `lint`: `tools/lint.py`. The number of global variables in `src/` must not grow, and no statement may call `Rand` or `Rnd` twice, because C++ does not fix the order of such calls. `tools/lint_baseline.txt` holds what it tolerates. It also fails when clang-format would change a file in `src/` or `tests/game/`; where clang-format is not installed, it says so and skips that check.
- `tokdiff_test`: the tests of `tools/refactor/tokdiff.py`, which proves that a refactoring commit only reformatted, moved or renamed code.
- `extract_test`: the tests of `tools/refactor/extract.py`, which moves the branches of a dispatch chain (the long `if`/`switch` chains on event, room, NPC, item and command names) into handler functions and proves that each body is unchanged token for token. Its module docstring is the manual; the job files of each extraction are in `tools/refactor/jobs/<step>/`.
- `evalorder_test`: the self-test of `tools/refactor/evalorder.py`, which finds statements whose result depends on the order in which the compiler evaluates their operands. A refactoring step that changes how variables are reached runs it first.
- `range_for_test`: the self-test of `tools/refactor/range_for.py`, which turns the `bbFirst`/`bbAfter` loops over a Type's list into range-for loops over `core::each<T>()` where the loop variable cannot be seen to change (M41).
- `handle_fix_test`: the self-test of `tools/refactor/handle_fix.py`, which reads a build log and fixes the places where the code stores an int into a typed engine handle (M42).

For scripted runs of the game itself:

- Set the environment variable `BB_AUTOMATION` to a script file. It takes commands such as `wait`, `key`, `mousemove`, `mouse`, `text` and `shot <file.png>`; `engine/gx/gxruntime.cpp` has the full list.
- Set `BB_BASEDIR` to the repository folder to run from another working directory with its own `options.ini` and saves.

## Regression checks

`tools/regress.py` tells whether a change altered what the game does. It runs the scripted scenarios in `tests/scenarios/` and compares every frame and every file the game wrote with a golden set recorded earlier:

```bat
python tools\regress.py record            :: before the change: build, then record the golden set
python tools\regress.py check             :: after the change: build, then compare
python tools\regress.py check play intro  :: only some scenarios
python tools\regress.py coverage          :: which keys of the content chains the last runs reached
```

The last line of the output is `REGRESS: PASS n/n` or `REGRESS: FAIL k/n <scenarios>`. The exit code is 0 on a pass and 1 on a fail.

There are 24 scenarios. A full check takes about five minutes and runs four of them at once; `-j <n>` changes that.

- All but the three `fixes_*` scenarios are written by `python tests\scenarios\make.py`. Edit them there, then record again.
- `seeds` starts 30 new games, ten on each of the three difficulties, each with its own map seed.
- `console` types every console command, alias and help page.
- `npc_spawn` types every name the spawn command knows, then watches the NPCs.
- `npc_quickload` reaches SCP-939 and SCP-860-2, which only the quick-loading of events creates.
- `events_small` visits 19 small events that no other scenario runs with the player in their room.
- `events_mid` visits the coffin and 096spawn events.
- `events_pocket_gates` goes through the pocket dimension six times, then to Gate B and Gate A.
- `events_quickload` reaches the quick-loaded events and loads a game from the pause menu in the forest.
- `items_use` picks up and selects one item of each use branch that no other scenario reached.
- `items_420s` smokes the joint with SCP-714 on.
- `items_combine` drags items onto the clipboard, the wallet, the radios, the navigators and the goggles.
- `items_wear` picks up, wears, drops and removes the wearables.
- `items_914_rough` (1:1, coarse, rough) and `items_914_fine` (fine, very fine) refine every item that has a recipe in SCP-914.
- `save_roundtrip` saves, loads, saves, loads, quick-loads and saves again. v1.3.11 does not write the same bytes on such a round trip; the scenario's comment in `make.py` lists the fields that differ.
- `mods_example` plays the example mod with `build\bin\scpcb_example.exe`. `SETUP` in `tools\regress.py` names the exe of such a scenario and the mods that are copied into its run directory.
- `fixes_main`, `fixes_npcs` and `fixes_world` show the bug fixes of `CHANGELOG.md`. Each is written by the script of the same name next to it.

How it works:

- `BB_DETERMINISTIC=1` makes a run repeatable. The clock advances 1/60 s per frame, the date and time are fixed, and sound is mixed on the main thread and not played. Nothing else may depend on the machine or the moment.
- `BB_TRACE=<file>` writes one line per frame: the frame number and hashes of its pixels, its sound and its 2D text. With `BB_TRACE_TEXT=1` the text itself follows each line. `engine/gx/gxtrace.h` has the format.
- `BB_DUMPWORLD=1` makes the game append the world to `worlddump.txt` after every map generation and every load: the rooms, the map grid, the events, the items and the NPCs, one per line. A changed random sequence shows there first. `src/game/world/world_dump.cpp` writes it.
- `BB_COVERAGE=<file>` makes the game count, per kind and key, which branches of its content chains ran (events, events with the player in their room, NPC updates and creations, room fills, the selected item, SCP-914, console commands, quick-loaded events) and write the counts to that file when it ends; `src/game/core/coverage.h` has the details. Each run writes `coverage.txt` in its directory, and `check` does not compare it. `python tools\regress.py coverage` merges the files of the newest run of each scenario and lists per kind the keys that were hit, with counts, and the keys no scenario hit; the full key set is read from the chain's string literals in the source, and from the registration lines of the branches that have moved to `src/content` (the NPC kinds from the `NPCtype` constants that they name). `CHAINS` in regress.py lists the sources of each kind and takes the union: a chain moved in batches keeps its source entry while branches are left in it and gets one entry (handler file, registration function, `None`) per batch, whose registration function holds the lines of that chain only.
- A failed check names the first frame that differs, what differs in it, the script markers around it, and the text of that frame from both runs. It also saves that frame from both builds as PNG.
- Save files, `options.ini` and `worlddump.txt` must match byte for byte. If a save differs, the first differing fields are shown; for the other two, the first differing lines.
- The goldens and runs are kept in `build\regress\`, not in git. Pixel hashes depend on the graphics card and driver, so record and check on the same machine.

## Credits and licence

SCP - Containment Breach was created by Joonas Rikkonen ("Regalis") and contributors; see `Credits.txt` for everyone who made the game and its assets. It is based on the works of the SCP Foundation community.

Like the original, this game, including its source code and assets, is licensed under the Creative Commons Attribution-ShareAlike 3.0 licence: see `LICENSE`.

Other parts:

- The engine code derived from Blitz3D by Blitz Research Ltd is under the zlib licence: see `engine/LICENSE-blitz3d.txt`.
- raylib is under the zlib licence and is downloaded at build time.
- The JPEG decoding reproduces the fast IDCT of libjpeg 6b. This software is based in part on the work of the Independent JPEG Group.
