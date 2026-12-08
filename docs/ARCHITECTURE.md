# Architecture

This document describes how the game code is organised and the design it is moving to. It is for contributors and modders. The rules for writing code are in [CONVENTIONS.md](CONVENTIONS.md).

> **Status.** The refactor runs as numbered steps, M01 to M51, named in the commit messages and listed in [MIGRATION.md](MIGRATION.md). Section 16 shows which steps each part of the design waits for. The bugs found while planning were fixed before the structural steps began (CHANGELOG.md). Each section below says what exists today and what the target is. A step that changes a section updates that section's status line in the same commit. If this document and the code disagree, the code is right and this document is out of date.

## 1. Where the code starts from

- `src/game` (about 51,000 lines) is a mechanical translation of the Blitz3D sources of SCP - Containment Breach v1.3.11. The translation had one `.cpp` per original `.bb` module, and M09-M12 moved their code, unchanged, into the module directories of section 3:
  - Main.cpp, 12.9k lines
  - UpdateEvents.cpp, 10.6k
  - MapSystem.cpp, 9.3k
  - NPCs.cpp, 7.8k
  - Menu.cpp, 2.8k
  - Save.cpp, 2.7k
  - Items.cpp and small modules
- `game.h` declares everything that is shared: 554 global variables, 41 structs (the Blitz Types), constants and prototypes.
- Long chains inside huge functions decide what each kind of content does:
  - `UpdateEvents`: a `do { if (e->EventName == "...") { ...; break; } ... } while (0)` chain over 73 event names.
  - `FillRoom`: the same pattern over 75 room names.
  - `CreateNPC` and `UpdateNPCs`: switches on `NPCtype`.
  - `DrawGUI`: item use, keyed on the item's tempname (ui/hud.cpp:1097-2569).
  - `Use914`: keyed on the template name (item/scp914.cpp).
  - `UpdateConsole`: a `sel == "..."` chain.
- The code is written against `engine/lang/bblang.h` (Blitz language semantics) and calls the engine through `engine/api/bbapi.h`, which is the Blitz3D command set with int handles.
- Modding is file replacement only: `mods/<name>/<path>` replaces any game file (engine/api/bbpath.cpp).

## 2. Ground rules

1. **The game stays the same.** A refactor commit changes structure, never behaviour.
   - The proof is the replay oracle (section 14). Every scenario must give identical per-frame picture, sound and text hashes, identical saved files and identical world dumps.
   - Structural steps are also proven at the token level (tools/refactor/tokdiff.py and extract.py), so the proof does not depend on what the scenarios happen to cover.
2. **Bugs are fixed on purpose, one per commit.** Each fix comes with a CHANGELOG entry and a scenario that shows it. A refactor commit never contains a fix.
3. **Observable Blitz semantics are kept:** rounding, float comparisons, evaluation order and the random number sequence, Null access, list order, and the order in which engine entities are created and freed. CONVENTIONS.md lists them.
4. **The base game is content like any mod.** It registers its NPC types, events, rooms, items, recipes, commands and achievements through the same registries and data files that a mod uses.
5. **Boring code.** There is no event bus, no scripting layer, no plugin ABI and no framework. Each is added only when a real need shows up.

## 3. Source layout (target)

```
engine/                  Blitz3D runtime on raylib; the refactor leaves it alone except for the mod-order setter (M36)
  api/bbapi.h            the Blitz command set with int handles, generated from builtins.txt by tools/genapi.py
  api/bbpath.cpp         file resolution and the mod overlay
  lang/bblang.h          Blitz language semantics: bbRef lists, bbInt, bbEq, Dim arrays, Data, string functions
src/game/                game systems; built as the OBJECT library scpcb_game
  core/                  blitz.h (Ref, each, make, destroy, get), forward.h, registry.h, coverage.h, log.h, ini.h/.cpp,
                         math.h/.cpp, util.h/.cpp (bank and file-name helpers), strict_load.h/.cpp (the Strict
                         loaders of images, meshes, textures, brushes and fonts)
  eng/                   handles.h, api.h (generated typed facade), scoped.h
  app/                   main.cpp (entry: main() alone), game_state.h/.cpp (struct Game and gGame), legacy_globals.h
                         (the old names of the globals; transition only), app.cpp (bbMain, App::init, App::frame and
                         the frame stages), options.cpp, session.cpp (resetSession), startup.cpp (LoadEntities,
                         startNewGame, startLoadedGame), render.cpp (RenderWorld2, resize), dreamfilter.cpp (blur),
                         errors.cpp (CatchErrors), difficulty.cpp, fullscreen_window_fix.cpp
  player/                movement.cpp (MovePlayer, MouseLook), status.cpp (blink, stamina, injuries, infection, SCP-427),
                         death.cpp (Kill)
  world/                 map_gen.cpp, room.h/.cpp, room_mesh.cpp, fill_room.cpp (dispatcher and shared tail), door.cpp,
                         waypoint.cpp, screens.cpp, security_cam.cpp, checkpoint_monitors.cpp, elevator.cpp, forest.cpp,
                         chunks1499.cpp, decal.cpp, particles.cpp, devil_particles.cpp, skybox.cpp, draw_portals.cpp,
                         lights.cpp, world_dump.cpp (the oracle's world dump)
  npc/                   npc.h, npc_system.cpp (CreateNPC and UpdateNPCs dispatchers, gravity tail, RemoveNPC), ai.cpp
  event/                 event.h, event_system.cpp (CreateEvent, InitEvents, which calls content::baseSpawnRules,
                         RemoveEvent, update loop and explosion tail, quick-load dispatcher)
  item/                  item.h, item_system.cpp, item_templates.cpp (Data/items.ini), inventory.cpp, scp914.cpp, scp294.cpp
  audio/                 sound.cpp (the sound part of StrictLoads, PlaySound2, LoopSound2, UpdateSoundOrigin,
                         streams), sfx.cpp (LoadAllSounds), music.cpp, ambient.cpp, fmod.cpp (FSOUND_Init)
  ui/                    widgets.cpp, aatext.cpp, hud.cpp (DrawGUI), pause_menu.cpp, main_menu.cpp, launcher.cpp,
                         loading_screen.cpp, ending.cpp, console.cpp, achievements.cpp, key_name.cpp
  save/                  save_io.h, save_game.cpp, load_game.cpp, save_list.cpp, map_file.cpp, sidecar.cpp
  mod/                   mod_manager.cpp, data_merge.cpp, mod_data.cpp (what mods add through data), mod_api.h
  game.h                 umbrella header that includes all of the above (transition only; removed in M50)
src/content/             the base game's content, registered like a mod
  register_base.h/.cpp   registerBase (one explicit list in a fixed order, one line per domain), the declarations of
                         the domains' register functions, and add, alias and set for base registration
  <domain>/<domain>.h    the Def types and scratch structs of a domain: console/console.h, npcs/npcs.h ...
  npcs/                  types.cpp (the create, speedChange and consoleSpawned hooks, the MTF names, registerNpcs),
                         update.cpp (the update hooks), mtf_unit.cpp (the MTF unit)
  events/                <name>.cpp for events over about 300 lines; events_lcz.cpp, events_hcz.cpp and events_ez.cpp
                         for the small ones; quick_load.cpp; new_game.cpp; spawn_rules.cpp (InitEvents); dimension1499.cpp;
                         endings.cpp; register.cpp (registerEvents)
  rooms/                 rooms_lcz.cpp, rooms_hcz.cpp, rooms_ez.cpp, rooms_special.cpp; register.cpp (registerRooms);
                         <room>.h for object slots that a room and its event share
  items/                 use_*.cpp (six files), inventory.cpp (isWorn, pick, drop and remove), combine.cpp, recipes914.cpp;
                         register.cpp (registerItems)
  console/commands.cpp   the run and help handlers of the commands, and registerConsole
tests/                   engine tests (tests/*.cpp), game unit tests (tests/game/), oracle scenarios (tests/scenarios/),
                         fixtures and the example mod (tests/data/mods/example)
tools/                   genapi.py and handle_kinds.txt, regress.py, lint.py, vcenv.cmd; refactor/tokdiff.py, evalorder.py,
                         extract.py, range_for.py, handle_fix.py, rewrite_uses.py
docs/                    ARCHITECTURE.md, CONVENTIONS.md, MIGRATION.md
```

Namespaces:
- Game modules stay in the global namespace. Adding namespaces would touch every call site for little gain.
- Infrastructure uses `core`, `eng` and `mod`.
- Base content uses `content` for what other files call: registerBase, the register functions of the domains and of the handler files of a domain with several (7.2), and the helpers add, alias and set. The handlers are `static` functions at file level, because extract.py writes them there (it refuses a namespace block); their names are file-local, so they never clash with another file.
- A source mod uses a namespace named after its id.

File names: no file below src/game has the name of a header that is included by its bare name, which today is game.h. A quoted include looks in the directory of the including file first, so `#include "game.h"` in a .cpp under app/ would find a header app/game.h instead of the umbrella header. That is why struct Game is in app/game_state.h.

*Status: M09-M12 moved the code into these directories (moves only: every function and global is as it was), so game.h is the only file left at the top of src/game. Since M07 it is the umbrella header, and what it declared is in headers under core/, app/, player/, world/, npc/, item/, event/, audio/, ui/ and save/; game.h lists them and explains their order. The listing is the target, and today's tree differs from it in these points. app/main.cpp holds only main() and is the one game file outside scpcb_game. bbMain is in app/app.cpp with bbData and MilliSecs2. Since M35 it calls App::init once and App::frame in its loop, and the stages of a frame are static functions of app.cpp (section 9), the gamma code in endFrame; only updatePlayerStatus, the blink, sanity and status block, is in player/status.cpp. Since M14 the global variables are members of struct Game in app/game_state.h (section 6), and app/legacy_globals.h keeps their old names alive; app/globals.h and .cpp, which held the globals of Main.cpp in between, are gone. core/registry.h and coverage.h exist since M15. Since M36, mod/ has mod_manager.h and .cpp (ModInfo, ModList, scanMods and startMods), and M37-M40 added data_merge.cpp (the merge of the Data/*.ini files of mods), mod_data.cpp (the rooms, events, NPC types, SCP-914 recipes and achievements that mods add through data) and mod_api.h (the header of source mods, which defines ModContext); mod_manager.h declares what data_merge.cpp and mod_data.cpp define. They are in the global namespace, not in `mod`, so that the member of Game reads `ModList mods;`, and game.h includes mod/mod_manager.h in front of app/game_state.h for it. save/save_io.h exists since M33 (game.h includes it last) and save/sidecar.cpp since M37. eng/ exists since M42 (section 8). Not there yet: core/log.h, item/inventory.cpp and audio/ambient.cpp. src/content exists since M15, with register_base.h and .cpp and the console domain; scpcb_game and game_tests build its .cpp files like those of src/game, and src is on the include path, so that `#include "content/console/console.h"` works (no subdirectory of src/game is on it). The npcs (M17-M20), events (M21-M25), rooms (M26-M27) and items (M29-M31) domains followed, each in a lane of its own; the lanes were merged into main in the order rooms, items, npcs, events. Where the content files differ from the listing: no <room>.h exists yet (7.6), and UpdateEvents is still in event/update_events.cpp, alone there since M24 (7.5). tests/data/mods holds the fixtures of the mod tests (m38lab, m39lab) and the example mod (M38-M40).*

## 4. Build targets

| Target | What | Status |
|---|---|---|
| `bbengine` | static library: the engine | exists |
| `scpcb_game` | OBJECT library: src/game and src/content, without app/main.cpp. It is an OBJECT library so the linker can never drop registration code. | exists (M05): src/game without app/main.cpp, the entry file (bbentry.cpp until M10); src/content since M15 |
| `scpcb` | the game: app/main.cpp, scpcb_game and bbengine | exists (M05): app/main.cpp, scpcb_game, bbengine and scpcb.rc |
| `game_tests` | ctest: tests/game/*.cpp linked with scpcb_game. Unit tests need no window; tests that need the engine run inside `bbRun` under BB_AUTOMATION. | exists (M05): the harness (check.h, main.cpp) and a first test of the math helpers |
| engine tests | one exe per tests/*.cpp, as today | exists |
| `lint` | ctest running tools/lint.py | exists (M05); its format check is on since M06 |
| `tokdiff_test` | ctest running tools/refactor/test_tokdiff.py, the tests of the proof tool | exists (M06) |
| `extract_test` | ctest running tools/refactor/test_extract.py, the tests of extract.py (section 7.3); without an argument, so the part that needs a checkout of 0f84260 is skipped | exists (M15) |
| `evalorder_test` | ctest running the self-test of tools/refactor/evalorder.py (section 6.3); its check of src/ is a preflight, not part of the gate | exists (M14) |
| `range_for_test` | ctest running the self-test of tools/refactor/range_for.py, the tool that converts the list loops (section 5) | exists (M41) |
| `handle_fix_test` | ctest running the self-test of tools/refactor/handle_fix.py, which fixes the places where a build stores an int into a typed handle (section 8) | exists (M42) |
| source mods | the `SCPCB_SOURCE_MODS` option compiles mod sources into the exe (section 15.6) | exists (M40): the options SCPCB_SOURCE_MODS (OFF) and SCPCB_MODS_DIR (mods/); scpcb_source_mods(<target> <mod folder>...) adds the src/*.cpp of each folder to the target and generates <target>_mods_register.cpp, the target's table sourceMods(); scpcb has the mods of SCPCB_MODS_DIR that have a src folder when the option is on, game_tests none |
| `scpcb_example` | the game with the example mod (tests/data/mods/example) compiled in, the exe of the scenario mods_example | exists (M40) |

## 5. Object model: Blitz types and lists

World objects (rooms, doors, NPCs, items, events, decals, particles and the rest) keep the Blitz object model from bblang.h, because the game depends on its exact semantics:
- Each type has one list in creation order, and `New` appends to it.
- Deleting an object while iterating is safe. A deleted object compares equal to Null, and its fields are reset.
- Reading or writing a field through Null or through a deleted object logs "Field reference: Object does not exist" and works on a blank object. CatchErrors turns logged errors into the on-screen "Blitz3D Error!" message, so the oracle sees this behaviour.

core/blitz.h gives this model modern spellings without changing it:

```cpp
namespace core {
template<class T> using Ref = bbRef<T>;            // counted reference; a dead object == Null

template<class T> class Each {                     // for (Ref<Npc> n : each<Npc>())  is  For n.NPCs = Each NPCs
	struct It {
		Ref<T> cur;                                // holds a reference, so the body may delete *cur
		Ref<T> operator*() const { return cur; }
		It &operator++() { cur = bbAfter(cur); return *this; }
		bool operator==(std::default_sentinel_t) const { return cur == nullptr; }
	};
public:
	It begin() const { return {bbFirst<T>()}; }
	std::default_sentinel_t end() const { return {}; }
};
template<class T> Each<T> each() { return {}; }
template<class T> [[nodiscard]] Ref<T> make() { return bbNew<T>(); }
template<class T> void destroy(Ref<T> r) { bbDelete(std::move(r)); }
template<class T> T *get(const Ref<T> &r) { return static_cast<T *>(r.live()); }   // for new code: an explicit null check, no log
}
```

Rules:
- A loop becomes a range-for only if its body does not assign the loop variable and the variable is not read after the loop (M41). All other loops keep the `bbFirst`/`bbAfter` form. tools/refactor/range_for.py decides it from the tokens (its docstring has the full rule: also no alias of the variable, and no hook handler that could assign it) and converts what it can prove.
- `operator->` keeps its log-and-blank behaviour. New code that may meet Null uses `core::get()` and checks the result.
- Hooks receive `Ref<T> &`, never `T &`. A handler that deletes its own object and then keeps using it must still land on the logged blank object.
- Each type has one destroy function that frees the engine entities it owns (RemoveNPC, RemoveItem, RemoveDoor, RemoveEvent and so on). The struct's comment lists the handles it owns.
- The lists stay process-global, because there is only ever one world.

*Status: the bblang semantics exist. Since M13 the Types have singular names (`Npc`, `Room`, `Item`; MIGRATION.md M13 has the map). core/blitz.h exists since M07; Ref, each, make, destroy and get exist since M15 (tested in game_tests); the hooks of content/npcs and content/items take `core::Ref` (since M17 and M29), `core::get` guards the coverage hits of the dispatchers (since M15), and since M41 290 of the 382 list loops are `for (core::Ref<T> x : core::each<T>())`. The other 92 keep the `bbFirst`/`bbAfter` form: their variable is a reference to a scratch member (76), a parameter (3), may be aliased or assigned by another mention (9), or may be read after the loop (4). make and destroy are unused yet.*

## 6. Game state

### 6.1 struct Game

Until M14 the state of the game was 558 global variables. It is one aggregate now, grouped by owner (app/game_state.h):

```cpp
struct Game {
	Options options;        // options.ini values and key binds; Options::load / Options::save (M34)
	Clock clock;            // CurTime, PrevTime, LoopDelay, FPSfactor, FPSfactor2, PrevFPSFactor, the FPS counter
	InputState input;       // MouseHit1, MouseDown1, MouseUp1, MouseHit2, DoubleClick, LastMouseHit1, GrabbedEntity, Input_ResetTime, mouse-look limits
	Player player;          // Collider, Head, Camera, blink/stamina/injury/infection stats, Wearing*, inventory, SelectedItem, cheat flags
	Hud hud;                // Msg, MsgTimer, DeathMSG, open-state flags (MenuOpen, InvOpen ...), MenuScale, keypad, ErrorFile
	WorldState world;       // PlayerRoom, RoomScale, map grids, Curr173/106/096/5131, MTF and 1499 state, lights, sky, id counters, fog, difficulty
	Assets assets;          // meshes, textures, images and fonts loaded by LoadEntities
	Sfx sfx;                // sound handles loaded by LoadAllSounds, effect channels
	MusicState music;       // NowPlaying, ShouldPlay, music and ambient channels, streams, user tracks
	ConsoleState console;
	MenuState menu;         // main menu, launcher, loading screens, save list
	SaveState saves;        // current save, save messages, quick-load state
	Display display;        // window and viewport metrics, blur and fast-resize handles, state of the AA text renderer
	Registries reg;         // content registries (section 7); frozen once loading is done (M15)
	ModList mods;           // active mods in priority order, disabled ones with the reason (section 15) (M36)
};
extern Game gGame;          // defined in app/game_state.cpp
inline Game &game() { return gGame; }
```

Names that are not what one would pick first:
- The file is app/game_state.h, not app/game.h, because of the umbrella header game.h (section 3, file names).
- `InputState`: `Input` is a Blitz command (engine/api/bbapi.h), which would hide a struct of that name.
- `MusicState`: `Music` is a global of the game, and its alias (6.3) would hide a struct of that name in every file.
- `WorldState`: the engine has a `class World` in the global namespace (engine/blitz3d/world.h). Game code never sees that header, so nothing would warn, but two classes `::World` in one program break the one-definition rule.
- `Display` is a sub-struct that the first plan did not have. It holds the 28 globals that are neither options.ini values nor assets of LoadEntities and that app/render and ui/aatext use most: the window and viewport metrics of fullscreen_window_fix, the handles of the blur and of the fast resize, the state of the AA text renderer, RealGraphicWidth and RealGraphicHeight, AspectRatioRatio, CurrTrisAmount and WireframeState.

How each of the 558 globals got its owner (M14), in this order:
1. The anchors: what a comment above names, alone or as a family. "options.ini values" are what SaveOptionsINI writes or start-up reads from options.ini, and "loaded by" is what that function writes.
2. Hand decisions for families that a later step treats together, where the vote below is empty, tied or would split the family: the player's condition, movement and cheat flags (Player), the mouse-look limits (InputState), the other sound handles and the effect channels (Sfx), the music, ambience and user-track players (MusicState), the difficulty and the door code (WorldState), ErrorFile (Hud). One hand decision goes against an anchor: CameraFogNear, CameraFogFar and StoredCameraFogFar are options.ini values and still are in WorldState, because they are the fog of the running game: SaveGame writes them, and the night-vision items and the console change them.
3. The vote: the sub-struct whose modules have the most functions that mention the global. The ten functions that touch nearly everything (bbMain, NullGame, InitNewGame, InitLoadGame, LoadEntities, SaveGame, LoadGame, LoadGameQuick, UpdateConsole, SaveOptionsINI) do not vote, and a near tie goes to the functions that write the global.

Members:
- Same type as the global had. `int` and `float` members start at 0; the other types (std::string, bbRef, bbVec, bbArray) are empty, as the globals were. No global had an initialiser: every Blitz `Global x = v` is an assignment in bbMain or a bbInclude_ function.
- Each member's comment names its old global: `float fpsFactor = 0.0f; // was FPSfactor`. These comments are the map from old names to new ones.
- The member names are camelCase forms of the old names (`KEY_RIGHT` is `keyRight`, `NTF_1499PrevX` is `ntf1499PrevX`), and 22 are hand-picked where the rule gives something unreadable, taken or marked by the old code (`m` is `memoryStatus`, `SaveMSG` is `saveToDelete`, `Music` is `trackNames`, `G_viewport_x` is `viewportX`, `I_427` is `scp427`).
- A member name is unique in the whole of Game, not only in its sub-struct, so that a search or a rename can never confuse two members.

### 6.2 Access rules

- Registered hooks receive `Game &g` as a parameter.
- Any other function that needs state takes `Game &g = game();` once, at its top. Leaf functions may take narrower parts instead (`Player &`, `const Clock &`); that is welcome but not required.
- No new globals. Mutable state at namespace scope is allowed only for caches such as the texture cache and the INI cache, and the lint counts it. Since M14 the lint counts one variable, `gGame`: the caches are Type lists today.
- No namespace-scope initialiser may read game state.

### 6.3 Moving the globals without a flag day

M14 moved each global's storage into its sub-struct, with the same type and a zero initial value, and kept the old name as a reference:

```cpp
// app/legacy_globals.h: transition only; deleted group by group in M44-M48
inline constinit float &FPSfactor = gGame.clock.fpsFactor;
inline constinit bbRef<Room> &PlayerRoom = gGame.world.playerRoom;
```

- **No start-up code.** A reference bound to a member of a static object is constant-initialised, and `constinit` makes the compiler refuse anything else. So gGame's constructor is the only start-up code of game state, and nothing touches that state before main: the engine reaches game code only through the bbMain pointer. (`constinit Game gGame;` does not compile, because the constructors of bbVec and bbArray are not constexpr.)
- **Use sites stay untouched.** All 558 aliases are in app/legacy_globals.h, one per line and grouped by sub-struct. game.h includes app/game_state.h and app/legacy_globals.h right behind core/forward.h, in front of every other header: the members need only declared Types, because every Type in a global stands inside a bbRef.
- **Name lookup and shadowing do not change,** with one exception that changes nothing. Six globals had no extern declaration (the file statics CheckFPS, ElapsedLoops, FPS, ElapsedTime and ErrorFileInd, and MenuStrTimer), and their aliases make the names visible in every file. A local, parameter or field of such a name hides it as before.
- **The order of evaluation.** cl chooses the order of unsequenced operands per expression from their shape, and a global read by name, read through a reference and read as `g.clock.fpsFactor` are three shapes: `X + bump()`, where bump() adds to X, gave another result through a reference. The tokens are the same, so tokdiff cannot see it. The statement need not mention a global itself: cl also made the two calls of a statement of locals and calls in another order when the globals in the statements before it changed shape. So tools/refactor/evalorder.py searches every statement for two unsequenced operands of which one writes what the other reads or writes. The tree before M14 moved the globals had none, and the script must pass again before each of M44-M48, which change the shape once more. A hit is pinned with a temporary in a commit of its own first. The script's docstring says what it does not cover.

M44-M48 then delete the aliases one group at a time, using tools/refactor/rewrite_uses.py:
1. The tool marks an alias `[[deprecated]]`.
2. It builds with `/diagnostics:column` and collects the C4996 warnings. cl reports one warning per statement and name, not one per use: `X = X + 2;` and `return X * X;` give one each, at the first mention.
3. So it rewrites every free mention of the name in a reported statement to `g.clock.fpsFactor`, not only the reported position, or it repeats until no warning is left.

A local that shadows a global is never reported, so it is never touched.

### 6.4 Session lifetime

NullGame resets only some of the state, to specific values. Some values deliberately survive into the next game in the same process, for example HeartBeatRate and PlayerZone. NullGame therefore stays a literal function, in app/session.cpp since M10; M35 renamed it `resetSession`. A sub-struct is reset with `x = {}` only where NullGame provably resets every one of its members to zero.

*Status: Game, its 13 sub-structs, gGame, game() and the 558 aliases exist since M14 (app/game_state.h, app/game_state.cpp, app/legacy_globals.h), and every use site still goes through an alias. 556 aliases are left since M16, which replaced AchievementStrings and AchievementDescs by the achievements registry. Before that, M08 and M14 made the main program's own variables locals: the file statics of bbMain, the global `i`, and `loc2` and `image` of bbInclude_Achievements. Registries is a member of Game since M16, with the achievements registry alone. Since M34, Options::load (app/options.cpp) holds the options.ini reads of start-up, which App::init (bbMain until M35) calls before the launcher, and Options::save is what SaveOptionsINI did (SaveOptionsINI stays as a forwarder); the values derived from those reads (TextureFloat, CurrFrameLimit, PrevMusicVolume, PrevSFXVolume, StoredCameraFogFar, EnableSFXRelease_Prev) are still set in App::init, and the later re-reads (LoadEntities, map size, launcher, menus, AA text, achievements) are unchanged. Since M36, `ModList mods` is a member of Game (mod/mod_manager.h): startMods fills it first thing in App::init, and the console command `mods` reads it. Since M35 the session functions have their new names: resetSession (app/session.cpp; since M39 it also empties ModList::achievements), startNewGame and startLoadedGame (app/startup.cpp); the strings they pass to CatchErrors keep the old names, because those reach error_log_N.txt and the screen. Still to come: M44-M48, which rewrite the uses and remove the aliases.*

## 7. Content registries

### 7.1 Registry and OrderedRules

```cpp
namespace core {
template<class Def> class Registry {        // string key -> Def; iterates in registration order
public:
	Def *add(std::string key, Def def);                    // duplicate key: nullptr; fatal for base content, disables a mod
	Def *replace(std::string_view key, Def def);           // a mod overrides an entry; position kept; the caller logs; unknown key: nullptr
	bool alias(std::string key, std::string_view target);  // a second key for the same entry (coffin and coffin106); false on failure
	[[nodiscard]] const Def *find(std::string_view key) const;
	auto begin() const; auto end() const;
	void freeze();                                         // after loading; add, replace and alias fail after this
private:
	std::deque<Def> defs_;                                 // addresses stay stable
	std::map<std::string, Def *, std::less<>> byKey_;
	bool frozen_ = false;
};

template<class Rule> class OrderedRules {   // the image of an else-if chain whose conditions are not plain keys: first match wins
public:
	void append(Rule r);                    // base rules in chain order, or a mod fallback
	void prepend(Rule r);                   // a mod rule that takes precedence
	template<class... A> [[nodiscard]] const Rule *first(const A &...args) const;   // the first r with r.matches(args...)
};
}
```

- A failure is returned, never fatal inside the registry: add() of a taken key and replace() of an unknown key give nullptr, alias() of a taken key or an unknown target gives false, and so do all three after freeze(). Nothing changes when they fail. Base registration treats a failure as fatal; the mod manager disables the mod (CONVENTIONS 6).

- Keys compare exactly, as the chains did. Where a chain normalised its input first (the console lower-cases it), the dispatcher does the same.
- Lookups happen at dispatch time: per event per frame, per room when it is filled, and so on. Objects do not cache definition pointers, so there is no invariant to maintain when names are assigned or loaded. The cost is a few thousand map lookups per second.

*Status: core/registry.h exists since M15, tested in game_tests; the achievements registry uses it since M16.*

### 7.2 Registration and loading order

```cpp
struct Registries {
	core::Registry<NpcType> npcTypes;          // key "scp173"; also indexed by the save byte
	core::Registry<EventType> events;          // key = event name
	core::Registry<RoomType> rooms;            // key = room template name (rooms.ini section)
	core::Registry<ItemKind> itemKinds;        // key = item tempname
	core::OrderedRules<CombineRule> combine;
	core::Registry<Refine914> refineByName;    // key = item template name
	core::Registry<Refine914> refineByKind;    // key = tempname; asked when no name matches
	core::Registry<ConsoleCommand> console;    // key = command name; aliases through alias()
	core::Registry<AchievementDef> achievements;
	Hooks hooks;
};
struct Hooks {      // called after the base code, at fixed points; empty in the base game
	std::vector<std::function<void(Game &)>> onNewGame, onGameLoaded, onFrameEnd;
	std::vector<std::function<void(Game &, Sidecar &)>> onSave, onLoad;
};
```

At startup, before the first game file is read:
1. The mod manager reads the manifests and the load order, gives the engine the overlay order, and merges the Data/*.ini files (section 15).
2. `content::registerBase(reg)` runs. It is src/content/register_base.cpp: one explicit list in a fixed order. New entries are appended; existing ones are never reordered.
3. Each enabled source mod's register function runs, lowest priority first.
4. The registries are frozen.

There is no static self-registration, because the order of static initialisers across translation units is unspecified.

```cpp
// src/content/npcs/scp173.cpp (the shape of a handler file; src/content/console/commands.cpp is the real one)
static void createScp173(Ref<Npc> &n, Game &g) { /* the CreateNPC case, moved by extract.py */ }
static void updateScp173(Ref<Npc> &n, Game &g, NpcScratch &s) { /* the UpdateNPCs case */ }

static void registerHooks(core::Registry<NpcType> &reg) { // empty at first; each job appends its lines
	content::set(reg, "scp173", &NpcType::create, createScp173);
	content::set(reg, "scp173", &NpcType::update, updateScp173);
}

void content::registerNpcsScp173(Registries &reg) { // written by hand, declared in npcs/npcs.h
	registerHooks(reg.npcTypes);
}
```

How a domain is laid out (M15 set this up with the console; M17-M31 follow it):
- Its files are in src/content/<domain>/, the domains being console, npcs, events, rooms and items. Its Def types and scratch structs are in <domain>/<domain>.h, which game.h includes right behind mod/mod_manager.h, in front of app/game_state.h, because Game holds the registries by value.
- It has one register function, `content::registerConsole`, `registerNpcs`, `registerEvents`, `registerRooms` or `registerItems`, declared in content/register_base.h and defined in the domain's register.cpp or its main file. registerBase calls each with one line, in a fixed order: console, rooms, items, npcs, events, the order in which their steps were merged. Each domain registers only into its own registries, so the order between the domains changes nothing.
- Handlers are `static` functions at file level, named by what they are: run and help (console), create, update and speed (NPCs), update, quickLoad and onNewGame (events), fill (rooms), use, pick, drop and remove (items), refine (914). A job's handlers and its registration function are in one file: extract.py appends the job's registration lines to a static function of the handler file, because only that file sees the handlers. So handler.files, which spreads the handlers of one job over several files, cannot be used with static handlers; a chain whose handlers go to several files is extracted in batches, one per file (branches: the keys of that file; replacement_placed from the second batch on). Base registration lines use `content::add` and `content::alias`, and `content::set(reg, "KEY", &Def::member, NAME)` where several chains fill one entry (an NPC kind's create, update and speed come from three jobs): set adds the entry at its first call and sets one member of it at each later one. All three end the program on a failure. The job files are committed in tools/refactor/jobs/<step>/. `regress.py coverage` reads the keys of a moved chain from the registration functions that its CHAINS entry lists, one per batch, beside the source chain while branches are left in it: so a job of a chain that coverage counts by name (events, quick-loaded events, rooms, items, 914) fills a registration function that holds the lines of that chain only.
- A domain of one file (console) calls its static registration functions from the domain's register function. In a domain of several files each handler file also has a register function of its own, `void content::register<Domain><File>(Registries &reg)` (registerNpcsScp173, registerEventsLcz), written by hand and declared in <domain>/<domain>.h, which calls the static registration functions of its file (the example above); the domain's register function calls these, one line per file, in a fixed order.
- What extract.py cannot write comes first, in a commit of its own: the registry, the Def type, the empty scratch struct, the handler files with their empty registration functions and their register functions, the domain's register function, and `Game &g = game();` at the top of the dispatcher, which the handlers receive. Then each job is one commit, which `extract.py verify` proves against its parent.

*Status: Registries is a member of Game since M16; it is defined in app/game_state.h, and the headers of the definitions it holds come before that header in game.h. It holds `achievements` and, since M15, `console`, followed by the registries of the content steps in the order their lanes were merged: `rooms` (M26), `itemKinds`, `combine`, `refineByName` and `refineByKind` (M29-M31), `npcTypes` (M17) and `events` (M21), and then `saveHooks` (M37), a core::Registry<ModSaveHooks> keyed by mod id (mod/mod_manager.h) that takes the place of onSave and onLoad in Hooks. content::registerBase (src/content/register_base.cpp) exists since M15, and App::init (bbMain until M35) calls it right after startMods. Step 1 exists since M36 and M37: startMods (mod/mod_manager.cpp), the first statement of App::init, reads the manifests and the load order, merges the Data/*.ini files of the active mods into mods/.merged (only when one ships such a file) and calls bbSetModOrder with .merged first. Step 3 exists since M40: registerSourceMods is the last line of content::registerBase, so the source mods register after the base content and after the NPC types that mods give through data (registerModNpcTypes, at the end of registerNpcs). There is no freeze yet (step 4); it goes after content::registerBase, so that the source mods register before it. The other hooks of Hooks are not there yet.*

### 7.3 Dispatchers, extraction and scratch

Each chain becomes a dispatcher. The dispatcher keeps the code shared by all branches (the loop, the prologue, the tail and the CatchErrors calls) and calls the registered hook.

tools/refactor/extract.py moves the branch bodies into src/content verbatim. It checks that every key appears in exactly one branch and that each condition is a pure key comparison. It also proves that each body is token-identical to the original, apart from these listed substitutions:
- A branch-level `break` becomes `return EventFlow::Next;` (or `return;` in void hooks). A `break` the tool misses fails to compile.
- `goto bb_exit1` becomes `return EventFlow::StopAll;`.
- A `return;` that ends DrawGUI from inside an item branch (SCP-1123 and SCP-1499) becomes `return UseResult::EndHud;`.
- The three unreachable `return;` statements that directly follow a `break;` in UpdateEvents (event/update_events.cpp:2323, 2365 and 2475) are dropped.
- A Use914 body gets `return it2;` appended. Use914 has no early returns.

The giant functions declare their locals once per call (event/update_events.cpp:5-31, npc/npc_system.cpp:608-625, world/fill_room.cpp:4-22, DrawGUI, UpdateConsole). In the loops, a value can flow from one object's branch into the next object's.

To keep that exact, each dispatcher declares a scratch struct where the locals were declared, zero-initialised once per call as before, and passes it by reference. An extracted handler binds the names it uses, so the body text stays identical:

```cpp
EventFlow updateRoom2Sl(Ref<Event> &e, Game &g, EventScratch &s) {
	int &i = s.i; float &dist = s.dist; Ref<Door> &d = s.d;
	// ... the original body ...
	return EventFlow::Next;
}
```

M32 then makes a local private wherever that is provably safe. The decision is made per variable, across all branches:
- **Loop dispatchers (events, NPCs).** A local is private if every branch that mentions it first writes it unconditionally, either by a plain assignment at the branch's top level or in a for-init, and no code outside the branches reads it.
- **Single-branch dispatchers (FillRoom per room, Use914, item use, console).** A local is also private if the prologue never writes it and the tail never reads it, because the handler then starts from the same zero value.

The rule is textual on purpose. Compiler warnings about uninitialised reads (C4700, C4701, /analyze C6001) cannot see class-type locals such as bbRef, std::string and bbVec, which are always constructed.

Whatever stays in a scratch struct is genuine carry-over. Each such member gets a comment naming who reads it, and any that looks unintended goes to the bug track. Hook types keep a scratch parameter only where base handlers still need one after M32. Mod handlers ignore it.

*Status: tools/refactor/extract.py exists since M15; its module docstring is the manual, and the ctest extract_test runs its tests. It writes the handlers as `static` functions at file level (7.2). It has moved the two chains of UpdateConsole (7.9), with ConsoleScratch in mode "refs": the locals stay declared in UpdateConsole, because their initialisers are not all literals, and the struct holds references to them. M17-M31 moved every other chain. Mode "refs" is also used by HudScratch (the use chain of DrawGUI), CombineScratch (the combining), PickScratch (PickItem, until M32) and Refine914Scratch (Use914). Mode "own", a struct of values declared where the locals were, is used by NpcCreateScratch (CreateNPC, until M32), NpcScratch (UpdateNPCs), FillScratch (FillRoom), QuickLoadScratch (QuickLoadEvents, a single-branch dispatcher, until M32) and EventScratch (UpdateEvents), which M21 wrote by hand with the old types and initialisers. Two of the listed substitutions were made by hand, not by a job: the three unreachable `return;` of UpdateEvents were dropped by the split of M21 (proven by tools/refactor/jobs/M21/split_check.py), and the label bb_exit1 was deleted in M23 once its last goto had moved (an unreferenced label warns, C4102). The early returns of PickItem became PickResult (7.7). M32 is done: `extract.py analyse ROOT FILE FUNCTION STRUCT [--write]` (ANALYSE in its docstring) applies the rule above to loop and single-branch dispatchers, a single-branch dispatcher being recognised from its text, in modes own and refs; --write turns the binding lines of the private members into handler locals, and it removes a struct that ends up empty with its scratch object, its argument and the parameter of its hook type and handlers. The tool is stricter than the rule in one point: a member that the dispatcher mentions at all is kept, even if the prologue only reads it or the tail writes it first (FillScratch i). Private were EventScratch 0 of 61 (nearly every handler starts with an if, so no first write is at its top level), NpcScratch 1 of 30 (RN, now a local of updateScp372), FillScratch 34 of 35, NpcCreateScratch 6 of 6, QuickLoadScratch 4 of 4, Refine914Scratch 6 of 7, HudScratch 11 of 22, CombineScratch 5 of 6, PickScratch 3 of 3 and ConsoleScratch 17 of 18. NpcCreateScratch, QuickLoadScratch and PickScratch are gone, with the scratch parameters of NpcType::create, EventType::quickLoad and ItemKind::onPick. What is left: EventScratch (61), NpcScratch (29), FillScratch (i), HudScratch (11), CombineScratch (MouseSlot), Refine914Scratch (it2) and ConsoleScratch (StrTemp). Every kept member has a comment that names who reads the value it carries in; a flow pass (definite assignment), which serves only the report, names the handlers that may read it, and the real carry-overs are marked `// BUG?:` (MIGRATION.md M32 lists them).*

### 7.4 NPC types

```cpp
enum class NpcKind : std::uint8_t { Scp173 = 1, Scp106 = 2, Guard = 3, ClassD = 4, Scp372 = 6, /* ... */ Clerk = 22 };  // = the NPCtype constants = save bytes
struct NpcType {    // key: the NpcKind name in lower case ("scp173", "classd", "pdplane")
	int legacyId = 0;                                       // NPCtype byte in saves: 1..22 base, 128..254 assigned to mod types
	std::vector<std::string> consoleNames;                  // names the spawn command accepts, in Console_SpawnNPC's order
	std::string mtfName;                                    // what UpdateMTFUnit's error message calls it
	std::function<void(Ref<Npc> &n, Game &g)> create;                                    // the CreateNPC case
	std::function<void(Ref<Npc> &n, Game &g, NpcScratch &s)> update;                     // the UpdateNPCs case; empty = nothing (PdPlane); M18
	std::function<void(Ref<Npc> &n)> speedChange;                                        // the NPCSpeedChange case
	std::function<void(Ref<Npc> &n, Game &g, std::string &consoleMSG)> consoleSpawned;   // the whole Console_SpawnNPC branch
	std::string modKey;                                     // a mod type's key, which the sidecar of a save names; "" for base types
};
using BaseNpcTypes = std::array<NpcType, int(NpcKind::Clerk) + 1>;   // the base types by number while their hooks are registered
const NpcType *findNpcType(const core::Registry<NpcType> &types, NpcKind kind);                  // by legacyId (npc/npc.h)
const NpcType *findNpcConsoleName(const core::Registry<NpcType> &types, std::string_view name);  // by any of its console names
```

- CreateNPC keeps the shared prologue and epilogue: position, ResetEntity, the id and NPCSpeedChange.
- UpdateNPCs keeps the loop, `InFacility`, the gravity tail, the per-NPC CatchErrors and the MTF camera tail.
- The dispatchers find the type by `NpcKind(NPCtype)` (findNpcType) or by the console input (findNpcConsoleName).
- content::registerNpcs (content/npcs/types.cpp) registers in three phases. The chains on the NPCtype number (create, speedChange, mtfName) put their hooks into a BaseNpcTypes by number (`base[NPCtype173].create = createScp173;`): their keys are int constants, and content::set takes the string key, which would need a second table from number to key. Then the 21 types are added under their keys with their legacyId, in the order of their numbers. Then the console chain sets consoleSpawned and the console names on the entries by key (`setConsoleSpawned(reg, "173", "scp173", spawnScp173);`).
- consoleSpawned is the whole branch: it creates the NPC, each kind at its own height, and sets the console message; the hooks of 860-2, 939 and 1048-a say that they cannot be spawned. Console_SpawnNPC keeps the state argument and the message.

*Status: M17-M20 done. NpcKind, NpcType, NpcScratch and BaseNpcTypes are in content/npcs/npcs.h (NpcCreateScratch was too, until M32), the lookups in npc/npc.h. The hooks of the four M17 chains are in one file, content/npcs/types.cpp, not in files per kind as first planned: extract.py writes the static handlers of a job into one file, so files per kind would take a batch per kind and chain. The update hooks are in one file too, content/npcs/update.cpp. Its register function content::registerNpcsUpdate(BaseNpcTypes &), declared in npcs.h, puts them into the BaseNpcTypes by number (`base[NPCtype173].update = updateScp173;`), and registerNpcs calls it after registerMtfNames and before addTypes; that is why it takes BaseNpcTypes and not the `Registries &` of 7.2. Every kind except PdPlane has an update hook (20 of the 21); Class-D and the clerk share updateClassD, registered on both numbers. The switch is gone: UpdateNPCs calls the lookup as a plain if, and PdPlane, with no hook, still does nothing. NpcScratch (mode own) had 30 members, every local that a case of the former switch used, and has 29 since M32, which made RN a local of updateScp372; it is declared where the locals were, in UpdateNPCs (not at npc/npc_system.cpp:608-625 as 7.3 says); UpdateNPCs binds all 29, but only e, r and i are used there now, by the gravity tail. The NPCtype constants and the int Npc::NPCtype stay with all their uses until M49, so the save byte needs no cast yet. create took NpcCreateScratch (r, tex, BLEND_ADD, n2, temp, i) until M32 made all six locals of the create hooks. mtfName is the string that the moved realType case wrote. The MTF unit (UpdateMTFUnit, TeleportMTFGroup, PlayMTFSound, UpdateMTF) is in content/npcs/mtf_unit.cpp since M20, unchanged. Since M39, registerModNpcTypes (mod/mod_data.cpp), called at the end of content::registerNpcs, adds the types of the `base =` sections of NPCs.ini (15.5) as copies of their base type, with modKey = their key and a legacyId from 128 to 254 (the first is max(128, highest + 1)); the sidecar of a save maps those bytes to the keys (13). A source mod's NpcType must set both the same way.*

### 7.5 Events

```cpp
enum class EventFlow { Next, StopAll };  // StopAll = Blitz Exit out of the event loop: skips this event's CatchErrors, still runs the explosion tail
struct EventType {
	std::function<EventFlow(Ref<Event> &e, Game &g, EventScratch &s)> update;
	std::function<void(Ref<Event> &e, Game &g)> quickLoad;   // the QuickLoadEvents case
	std::function<void(Ref<Event> &e, Game &g)> onNewGame;   // per-name presets in startNewGame
};

void UpdateEvents() {                         // event/event_system.cpp
	Game &g = game();
	EventScratch s;                           // the former function locals, zeroed once per call
	CatchErrors("Uncaught (UpdateEvents)");
	CurrStepSFX = 0;
	UpdateRooms();
	for (Ref<Event> e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
		if (const EventType *t = g.reg.events.find(e->EventName); t && t->update)
			if (t->update(e, g, s) == EventFlow::StopAll) break;
		CatchErrors(e != nullptr ? Chr(34) + e->EventName + Chr(34) + " event" : "Deleted event");
	}
	explosionTail(g);                         // the ExplosionTimer code after the loop
}
```

- An event's state stays in EventState, EventState2, EventState3 and EventStr, because those are what the save holds.
- Placement: InitEvents stays code, as `baseSpawnRules()` in content/events/spawn_rules.cpp, because Rand calls sit between its CreateEvent calls. Mod spawn rules from Data/events.ini run after it (section 15).
- UpdateDimension1499 and UpdateEndings move to content/events and are still called from the same points of the frame.

*Status: since M21, UpdateEvents is the dispatcher above, still in event/update_events.cpp (alone there since M24), with these differences: the hooks take `bbRef<Event> &e`, and the explosion tail is still inline after the loop, not explosionTail(g). A name without an update hook does nothing (gatea, roompj): the fallback legacy_update_event that held the remaining chain during M21-M23 was deleted in M24. EventScratch (content/events/events.h) holds the 61 former locals that the chain used, with their old types and initialisers; none of them is private by the rule of 7.3, and since M32 each has a comment naming who reads the value it carries in. All 73 branches are update handlers in content/events/events_lcz.cpp (29), events_hcz.cpp (20) and events_ez.cpp (17), and alarm.cpp, 173.cpp, room2tunnel.cpp, pocketdimension.cpp, room2servers.cpp, room035.cpp and room2sl.cpp (one each), which content::registerEvents (content/events/register.cpp) registers: the 48 blocks under 100 lines since M21, the 18 of 100-300 lines since M22 (coffin also under the alias coffin106), and the seven over 300 lines since M23 and M24. The three unreachable `return;` that 7.3 lists were dropped by the hand-made split of M21 (proven by tools/refactor/jobs/M21/split_check.py), not by extract.py; `goto bb_exit1` became `return EventFlow::StopAll;` as 7.3 says (tunnel2, room106 and 173: all five), and the label bb_exit1, unreferenced since M23, is gone. UpdateDimension1499 and UpdateEndings are in content/events/dimension1499.cpp and endings.cpp since M24, declared in event/event.h and called from the same points of the frame. Since M25, QuickLoadEvents (event/event_system.cpp) keeps the cursor QuickLoad_CurrEvent, the percentage, the coverage count and CatchErrors and calls the quickLoad hook of the event's name; its eight branches are the handlers of content/events/quick_load.cpp, and QuickLoadScratch (events.h) held the four locals they use, until M32 made them locals of the handlers and removed it with the parameter of quickLoad. The new-game presets of InitNewGame (startNewGame since M35; room2nuke, room106, room2sl) are onNewGame handlers in content/events/new_game.cpp, called for each event once the events are placed. Both files add their hooks to the entries of the update handlers with content::set. No per-name block of LoadGame and LoadGameQuick moved: only room860 has one in both, and the two differ, so all seven stay in place and there is no afterLoad. InitEvents calls content::baseSpawnRules() (content/events/spawn_rules.cpp, the old body unchanged), and since M38 then spawnModEvents (the spawn rules of mods in Data/events.ini) and spawnRoomNpcs (the NPC fill entries of rooms.ini, 7.6), both in mod/mod_data.cpp, which do nothing without mods.*

### 7.6 Rooms

```cpp
struct RoomType { std::function<void(bbRef<Room> &r, Game &g, FillScratch &s)> fill; };   // one FillRoom branch
```

FillRoom (world/fill_room.cpp) works in this order:
1. It looks the room up by template name and runs its fill hook.
2. It runs the data fill entries from rooms.ini, if a mod added any (section 15).
3. It runs the shared tail: lights, screens, waypoints, trigger boxes and sound emitters.

When an object slot (`r->Objects[n]`) is shared by a room's fill and its event, the slot gets a named constant in content/rooms/<room>.h the next time either is touched.

*Status: M26 and M27 are done. Registries holds the room registry `rooms` (key: the room template name), and content/rooms/rooms.h has RoomType and FillScratch, which held the 35 locals of FillRoom that its branches use; since M32 it holds only i, which FillRoom's tail uses, and the other 34 are locals of the fill hooks. All 75 FillRoom blocks are fill hooks in content/rooms, under 79 keys (4 of them aliases: room3_3, room2gw_b, room2tesla_lcz, room2tesla_hcz): rooms_ez.cpp has 22, rooms_lcz.cpp 23, rooms_hcz.cpp 20 and rooms_special.cpp 10, and content::registerRooms in rooms/register.cpp registers them. A room is in the file of the zone CreateMap places it in, or of zone1 in Data/rooms.ini for a room it picks by commonness. rooms_special.cpp holds the gates, the checkpoints, the rooms that several zones share (endroom, the tesla gates), the intro room 173, the dimensions, and endroomc and room2test1074, which rooms.ini has no section for. FillRoom does step 1 as a plain if between its prologue and the shared tail; its chain is gone. Step 2 exists since M38: FillRoom then calls fillRoomFromData (mod/mod_data.cpp), which creates the items and doors of the fill entries that mods give the room in rooms.ini (15.5), placed and parented as the fill code does it. The NPC entries are not created in FillRoom: it runs before the room is turned, an NPC is not parented to its room, and LoadGame runs FillRoom again to rebuild the rooms of a save. spawnRoomNpcs creates them once every room is turned, at the end of InitEvents for a generated map and before the world dump of LoadMap for a custom one. No named constants for shared object slots exist yet. The hooks take `bbRef<Room> &`, not `Ref<Room> &`, because Ref is core::Ref and game code is in the global namespace.*

### 7.7 Items

**Templates** live in Data/items.ini: one section `[<name>|<tempname>]` per template, in the original order. The keys are name, tempname, model, invimg, img, scale, tex, invimg2, anim, texflags and sound (the arguments of CreateItemTemplate and the it->sound set after some calls), plus color (r, g, b for the EntityColor set after three calls). name, tempname, model, invimg and scale are required; the others default to the defaults of CreateItemTemplate (sound to 1). The section name only identifies a section and must be unique. Order matters, because CreateItem, the SCP-1162 pick and the found flags in saves all walk the templates in list order. Floats are parsed with `std::from_chars` into float, which rounds once, exactly like the C++ literals they replace.

**Behaviour** is keyed by tempname:

```cpp
enum class UseResult { Next, EndHud };     // EndHud: the branch ended DrawGUI early
enum class PickResult { Next, Leave, EndPick };   // Leave: out of PickItem's slot loop; EndPick: PickItem returns
struct ItemKind {
	std::function<UseResult(Ref<Item> &item, Game &g, HudScratch &s)> use;   // every frame while selected (DrawGUI)
	std::function<bool(const Ref<Item> &item, const Game &g)> isWorn;       // draws the frame around it in the inventory
	std::function<PickResult(Ref<Item> &item, Game &g)> onPick;   // the tempname case of PickItem
	std::function<void(Ref<Item> &item, Game &g)> onDrop, onRemove;  // the tempname cases of DropItem, RemoveItem
};
struct CombineRule {                       // dragging one item onto another; first match wins
	std::function<bool(const Ref<Item> &held, const Ref<Item> &target)> matches;
	std::function<UseResult(Ref<Item> &held, Ref<Item> &target, Game &g, CombineScratch &s)> apply;
};
```

- Item use is a pure equality chain on tempname with a final else, so a keyed lookup selects the same branch. A branch that lists several tempnames registers under each of them.
- Combining stays as ordered rules, because its conditions are nested and use negative lists.
- Use hooks keep their drawing and their logic interleaved, because DrawGUI consumes Rand between draw calls.

*Status: the templates are data since M28. InitItemTemplates (item/item_templates.cpp) reads `bbResolvePath("Data\\items.ini")` with std::ifstream, parses it with parseItemTemplates (item/item.h; no engine calls) and calls CreateItemTemplate for each section, followed by the unchanged post-processing. Until M37 a mod replaced the file as a whole through the overlay; since then its sections are merged into the game's file (15.4), and the reader sees the merged file. A malformed file stops the game with a RuntimeError that names the line, and a file without any section with one that says "no item templates"; a leading UTF-8 byte order mark is skipped, as the mod manager skips it. That is right for the base file, and M37 kept it for the merged file: a malformed item of a mod stops the game too, the one exception to 15.9 (the README says so). The use hooks are done since M29: `Registries::itemKinds` is filled by content::registerItems (src/content/items/register.cpp), which calls the register function of each of the six handler files use_wearables, use_medical, use_documents, use_radio, use_navigator and use_scp.cpp; extract.py moved every branch, with the jobs in tools/refactor/jobs/M29. Each tempname is an entry of its own (no alias), so that M30 can set further members with content::set. The parameter of `use` is `core::Ref<Item> &item`, because Ref is in core; it is SelectedItem, which the bodies keep using by its global name. DrawGUI binds its locals into a HudScratch (22; 11 since M32, which made the others locals of the use hooks), looks up the selected item's tempname and calls `use` where the entry has one; EndHud returns from DrawGUI where the SCP-1123 and SCP-1499 branches returned, and any other tempname takes the final else, which stays in DrawGUI. The lookup reads the tempname once where the chain read it in every test; that is the same because an item always has a template (CreateItem stops with a RuntimeError without one). The other hooks and the combining are done since M30. src/content/items/inventory.cpp (registerItemsInventory) sets isWorn, onPick, onDrop and onRemove per tempname with content::set; extract.py moved the pick, drop and remove chains with the jobs in tools/refactor/jobs/M30. The worn frames were moved by hand, proven token for token by tools/refactor/jobs/M30/worn_check.py: isWorn returns the condition of its branch, and the Rect stays in DrawGUI behind the lookup. The hooks have the signatures of the sketch above (with core::Ref); onRemove gets the removed item, which is SelectedItem there. For onPick, PickScratch bound the locals e, z and canpickitem of PickItem until M32 made them locals of the handlers and removed it, and PickResult { Next, Leave, EndPick } tells PickItem to go on, to leave its slot loop (the `break` of the "veryfinevest" branch) or to return (the "1123" branch and the refused hazmat suit and vest). `Registries::combine` is a core::OrderedRules<CombineRule>, filled by src/content/items/combine.cpp (registerItemsCombine), whose three handlers extract.py moved from DrawGUI. Because the outer conditions are pure lists of the held item's tempnames, there is one rule per tempname, `heldIs("KEY", handler)`, 18 in chain order, instead of one predicate per branch; the first match is the same, because the keys are distinct. CombineRule::apply takes a CombineScratch (c, ri, added, b, b2 and MouseSlot; MouseSlot alone since M32) instead of HudScratch, whose object stands in another block of DrawGUI. When no rule matches, DrawGUI takes the final else, which stays there. Like the use lookup, the lookups of PickItem, DropItem and RemoveItem read the tempname once.*

### 7.8 SCP-914

```cpp
struct Refine914 {   // returns the refined item (it2), or Null
	std::function<Ref<Item>(Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s)> refine;
};
```

- The lookup goes refineByName, then refineByKind, then the default branch, which leaves the item as it is. That is exactly the chain: the name branches, then the cup and paper tempname branches inside the else, then the final else.
- The setting stays the original string ("rough", "coarse", "1:1", "fine", "very fine"), because the base bodies compare it.
- The shared prologue (`RefinedItems++`) and epilogue (the collision type of the result) stay in item/scp914.cpp.
- Base recipes stay code. Mods add recipes through data or code (section 15).

*Status: done in M31. src/content/items/recipes914.cpp (registerItemsRecipes914, which content::registerItems calls last) fills `Registries::refineByName`, keyed by the template's name, with 22 refine handlers under 43 names, and `Registries::refineByKind`, keyed by tempname, with the cup and the paper; extract.py moved both chains of Use914 (item/scp914.cpp), with the jobs in tools/refactor/jobs/M31. Each name and tempname is an entry of its own (content::add, no alias). refine has the signature of the sketch with `core::Ref<Item>`, because Ref is in core; each body ends in an appended `return it2;`, and Use914 assigns the result to it2. Refine914Scratch is in mode refs: d, n, i, CurrAchvAmount, it, it3 and it2 stayed declared in Use914, and the struct held references to them; since M32 it holds only it2, the result, and the other six are locals of the recipes. Use914 keeps RefinedItems++, the coverage line, the lookup and the collision type of the result. The lookup goes refineByName, then refineByKind, then the final else, which stays in Use914 and puts the item at (x, y, z) with PositionEntity and ResetEntity, as before. It reads the name and the tempname once where the chain read them in every test; that is the same because an item always has a template. The scenarios items_914_rough and items_914_fine refine every recipe name that a template has on all five settings, and the cup, a document and the origami; "Cowbell" and "Key Card" have recipes but no template in Data/items.ini, so they are proven by token identity only. Since M39 each lookup goes through findRecipe (item/scp914.cpp), which takes a recipe of a mod's Data/scp914.ini (modRecipe914 in mod/mod_data.cpp: keys in lower case, the file read at the first refinement) before the registry's; the data recipes are not put into the registries, whose keys compare exactly.*

### 7.9 Console commands

```cpp
struct ConsoleCommand {
	std::function<void(Game &g, ConsoleScratch &s)> run;   // the command; base bodies parse ConsoleInput as before
	std::function<void(Game &g)> help;                     // the page that "help <name>" prints
	std::string usage;                                     // what "help mods" lists for a command of a mod
};
```

- Keys are the lower-case command names, and aliases point at the same entry.
- UpdateConsole keeps the window, scrolling, input and history. It looks the command up and calls run; the unknown-command branch stays its fallback, also for an entry without run.
- help is a function, not a list of lines. The help pages were a chain of their own inside the help command, and extract.py proves code that moved, not code that became data. The help command looks the name up and calls help, or prints "There is no help available for that command." The pages "1" to "3" (and "" for page 1) are entries with help only, so code that lists the commands (M38) skips the entries without run. A mod command whose help is a list of lines gets a help function that prints them (M38).
- Help pages 1-3 stay verbatim. Mod commands are listed by `help mods`.

*Status: done in M15. src/content/console/commands.cpp has 57 run handlers under 67 names and 18 help handlers under 26 names, all moved by extract.py with the jobs in tools/refactor/jobs/M15; registerConsole registers the commands first and puts the help pages on their entries (setHelp). The plan's run parameter `args` is not there: it would capture the local of that name, which five commands use. Since M32 ConsoleScratch holds only StrTemp, and the other 17 members are locals of the run handlers. `help mods` exists since M38: it is the help page of the command mods (modsHelpPage in console.h), which lists the commands that have a run and a usage, a member appended to ConsoleCommand for it; helpFromLines (console.h) makes the help function of a mod command whose help is a list of lines.*

### 7.10 Achievements

```cpp
enum class Achv : int { Scp008 = 0, Scp012 = 1, Scp035 = 2, /* ... */ };   // the 37 legacy indexes
struct AchievementDef { std::string key; int index = -1; std::string title, description, image; };
void GiveAchievement(Achv a);                 // base achievements
void GiveAchievement(std::string_view key);   // mod achievements, "<modid>_<name>"
```

- Texts come from Data/achievementstrings.ini, in index order.
- Base achievements keep their 37 bytes in save.txt. Everything that counts achievements uses the base count of 37 (kBaseAchievementCount): the keycard odds in Use914, the end screen and the menu pages.
- Mod achievements are stored in the save sidecar and listed on extra menu pages after the base ones.

*Status: the base registry exists since M16 (ui/achievements.h and .cpp). bbInclude_Achievements registers the 37 base entries under the keys "s0" to "s36" (their ini sections), in index order, with the same ini reads and image loads as before; baseAchievement(index) returns the entry of a legacy index. GiveAchievement takes Achv and an optional showMessage, and still reads the title from the ini for its message, as the original did. The unlocked flags stay player state (the save bytes) and the image handles stay in Hud (AchvIMG). Since M39 the sections [<modid>_<name>] of Data/achievementstrings.ini, for an active mod's id, are registered after the base ones with the indexes 37 on and their slots in AchvIMG; GiveAchievement(std::string_view key) unlocks them in ModList::achievements, which the sidecar of a save keeps and resetSession empties, and drawModAchievementPages (ui/achievements.h) adds the menu pages after the four base pages. Only bbInclude_Achievements sizes AchvIMG (37 plus the data achievements), so an achievement that code registers needs a slot of its own.*

## 8. Engine facade

`engine/api/bbapi.h` is the Blitz3D command set with int handles. `src/game/eng` adds types to those handles without changing a single call:

```cpp
namespace eng {
template<class Tag> struct Handle {
	int id = 0;
	constexpr Handle() = default;
	constexpr explicit Handle(int h) : id(h) {}
	constexpr operator int() const { return id; }               // transition only; removed at the end of M43
	constexpr explicit operator bool() const { return id != 0; }
	friend constexpr bool operator==(Handle, Handle) = default;
};
struct Entity : Handle<struct EntityTag> { using Handle::Handle; };
struct Camera : Entity { using Entity::Entity; };
struct Light : Entity { using Entity::Entity; };
using Texture = Handle<struct TextureTag>;  using Brush = Handle<struct BrushTag>;  using Surface = Handle<struct SurfaceTag>;
using Image = Handle<struct ImageTag>;      using Font = Handle<struct FontTag>;    using Sound = Handle<struct SoundTag>;
using Channel = Handle<struct ChannelTag>;  using Bank = Handle<struct BankTag>;    using File = Handle<struct FileTag>;

// api.h, generated by tools/genapi.py from builtins.txt and tools/handle_kinds.txt:
// same names and parameter order as bbapi.h; handle parameters and results typed
inline void PositionEntity(Entity entity, float x, float y, float z, int global = 0) { ::PositionEntity(entity.id, x, y, z, global); }
inline Entity CreatePivot(Entity parent = {}) { return Entity(::CreatePivot(parent.id)); }

class ScopedPivot;   // create in the constructor, free in the destructor; not copyable
}
```

- The wrappers keep the Blitz command names. These are the documented Blitz3D API, which modders know.
- Argument-dependent lookup picks the typed overload whenever an argument is an `eng` handle, so most call sites do not change at all. The compiler lists the rest: mainly calls that create handles, which need `eng::` in front.
- Every wrapper is an inline forward. The same calls happen with the same ints in the same order.
- The handles StrictLoads hands out are Blitz object handles, not engine handles, so they get their own type (`audio::SoundId`).
- RAII is used only for a create/free pair inside one block with no early exit in between (the `temp = CreatePivot() ... FreeEntity(temp)` pattern). Entities that belong to objects keep explicit destroy functions that free them in today's order. Two reasons:
  - FreeEntity on a parent frees its children (rooms parent everything to `r->obj`), so a destructor could free an entity a second time.
  - Creation order decides the render order of transparent surfaces at equal depth, and which object wins a pick tie.
- Handle ids never repeat once the oracle work's `bbapi::forget()` is in: a freed object's id turns into null, and a new object at the same address gets a new id. Before that change, the handle table in engine/api/bbcall.cpp reused an address's id.

*Status: M42 done. tools/genapi.py writes src/game/eng/api.h from builtins.txt and tools/handle_kinds.txt: 256 wrappers, one for every command with a handle parameter or result; handle_kinds.txt names the kind of a parameter by its name and the result kind of the Create*, Load*, Copy* and *Pick commands and of PlaySound. eng/handles.h is the code above, with audio::SoundId (the handles of LoadSound_Strict) beside it; eng/scoped.h has ScopedPivot, which nothing uses yet: the block-local pivots are locals, which M43 converts. game.h includes the three after core/blitz.h. Typed are the handle fields of Door, Room, RoomTemplate, Item, ItemTemplate, Npc and Event and the handle members of Assets and Sfx (with their old names in legacy_globals.h), the results of the Strict loaders and their parent parameter, and the results of the game functions that make what those fields hold (PlaySound_Strict, LoadSound_Strict, PlaySound2, LoopSound2, LoadEventSound, CreateButton, LoadRMesh, LoadWorld, ResizeImage2). Not typed: members that hold no engine handle (Font1-Font5 and ConsoleFont hold AAFont handles, ParticleEffect DevilParticleSystem template handles, SoundEmitter and ItemTemplate sound indexes), and the locals, parameters and other Types, which M43 converts. Where the code stores an int that has no type yet into a typed field, an explicit constructor says so (eng::Entity(tempInt2)); where it stores a handle of another kind, a comment says so too: two textures in Room::Objects (pocketdimension) and the stream handles that the channel fields of Npc and Event hold beside their isStream flags. The two places that compare a handle with a number by size (events_ez.cpp and update.cpp) write `int(h) > 0` with a comment; the other comparisons with an int are equality tests, which compile through operator int until M43. tools/refactor/handle_fix.py made the mechanical changes from the build errors: "x = 0" to "x = {}", eng:: in front of a creating command, and eng::K(...) around an int argument of such a call or the value of a retyped return. evalorder.py reads eng/api.h as the engine, so a wrapper call counts as its command. M43 converts the call sites and removes the int conversion.*

## 9. Frame loop and time

bbMain (app/app.cpp) calls `App::init(game())` once, the start-up statements in their order, and then `App::frame(game())` in its loop. `App::frame` keeps the order of the old main loop as a sequence of named calls, with no scheduler:

```cpp
void App::frame(Game &g) {
	beginFrame(g);      // Cls, the clock and FPSfactor, the frame limit, the FPS counter, the mouse buttons
	UpdateMusic();
	if (EnableSFXRelease) AutoReleaseSounds();
	if (MainMenuOpen) mainMenuFrame(g);   // the breath after an ending, UpdateMainMenu; may start or load a game
	else gameFrame(g);
	endFrame(g);        // borderless scaling, gamma, CatchErrors, Flip
}

static void gameFrame(Game &g) {
	bbRef<Event> e;     // locals of the old loop that two stages use; each stage assigns them before it reads them
	std::string RN;
	updateAmbience(g, e, RN);   // streams, security cameras, the ambient sounds, SCP-079's broadcasts
	updateGameplay(g);          // while nothing is open: fog, MouseLook, MovePlayer, then by area the world (doors,
	                            // events, screens, checkpoints, 294, lights), decals, MTF, NPCs, items, particles, 427
	renderScene(g);             // infinite stamina, UpdateWorld, RenderWorld2, blur
	updatePlayerStatus(g);      // player/status.cpp: the blink, sanity and status block and the light flash
	handleGameKeys(g, RN);      // the inventory, quick-save and console keys
	drawGameHud(g, e);          // HUD, pause menu or end screen, console, messages, FPS, quick-load bar, popups
}
```

Time:
- The step stays variable. `Clock` computes FPSfactor once per frame with today's arithmetic, including setting it to 0 while a menu, the inventory, the console, a keypad or SCP-294 is open.
- Each MilliSecs2 call stays exactly where it is.
- Under BB_DETERMINISTIC the engine's clock is virtual (60 frames per second) and CurrentDate and CurrentTime are fixed, so runs repeat exactly.

*Status: done in M35. The stages are static functions of app/app.cpp, apart from updatePlayerStatus (player/status.cpp, declared in player/player.h). They take `Game &g` for the later steps and do not use it yet. UpdateMusic and AutoReleaseSounds are called inline, as before, without wrappers. The other locals of bbMain went to the stage that uses them. App::init begins with startMods and content::registerBase, as bbMain did.*

## 10. Input

- Input is sampled once per frame into `g.input`.
- Code consumes a click by zeroing `MouseHit1`, as now.
- `KeyHit` and `MouseHit` drain counters, so their calls are never moved, duplicated or reordered.
- Key binds live in `Options`.

## 11. Audio

- The StrictLoads semantics stay: sounds load lazily, unused ones are released automatically, and streams go through the stream table.
- `Sfx` is a struct of named handles and arrays with the same dimensions as today.
- The music state machine (NowPlaying and ShouldPlay) and the ambience player move out of the main loop into functions called at the same point.
- Every call stays immediate. A deferred audio queue would change channel allocation order, so there is none.

## 12. UI

- The UI stays immediate-mode. Widgets (DrawButton, InputBox, sliders) draw and return what was clicked.
- Each screen is a function plus a state struct: main menu, launcher, pause menu, HUD, console, loading screen, ending and credits.
- Update and draw stay interleaved:
  - DrawGUI calls Rand between draw calls.
  - RenderWorld2 drains the night vision batteries and sets messages.
- Logic found in UI code moves to the module that owns it, but it is still called from the same point.

## 13. Saving and loading

- save.txt keeps the v1.3.11 format, byte for byte.
- `SaveWriter` and `SaveReader` (save/save_io.h) are thin wrappers that encode exactly like WriteInt, WriteFloat, WriteByte and WriteString.
- SaveGame becomes section functions called in today's order, with the same markers: 113, 632, 954, 1845 and 994.
- LoadGame and LoadGameQuick share, as functions, only the regions that are token-identical. The regions where they differ stay in each loader.
- Mod data goes to a sidecar file, `Saves/<name>/mods.ini`, which is written only when mods are active (section 15.7). Saves from the original v1.3.11 keep loading.

*Status: done. M33: save/save_io.h has SaveWriter and SaveReader, with overloads named after the engine commands (WriteInt(SaveWriter &, int) and so on), so moved code keeps its tokens; the caller closes the file with CloseFile(f.file). SaveGame calls 15 static sections of save/save_game.cpp in today's order (the 13 listed in MIGRATION.md M33, plus status and progress), and the markers stay in SaveGame between the calls. LoadGame and LoadGameQuick share 14 static readers in save/load_game.cpp; the marker checks and the code that differs stay in each loader. tools/refactor/jobs/M33/split_check.py proves such a split: the target with its helpers inlined equals the old one token for token, and the locals of a helper are private. The round trip of v1.3.11 is not byte-identical, and nothing was changed for it: the scenario save_roundtrip (its comment in make.py) and MIGRATION.md M33 list the fields that differ. Later steps add a field only inside its section and reader, in the write order. M37: Saves/<name>/mods.ini (save/sidecar.cpp, format in save/save.h) holds [mods] with `<id>=<version>` and `[mod:<id>]` with the pairs of each mod's ModSaveHooks (Registries::saveHooks), which loadSidecar gives back at the end of LoadGame and LoadGameQuick; without mods SaveGame writes no sidecar and deletes one that an older save of the same name left. M39 added `[npcs]` with `<byte>=<key>` (npcKindMap gives the loaders the bytes those keys have now) and `[achievements]` with `<key>=1`. A save whose mods are not all active shows "Missing mods: <ids>" in place of its version in the load list, one whose mod NPC types are gone "Missing NPC types: <keys>", and the menu greys out its Load button.*

## 14. Testing

1. **The replay oracle**, tools/regress.py:
   - Each scenario in tests/scenarios (generated by make.py) is a BB_AUTOMATION script plus an options.ini.
   - It runs in a fresh directory under build/regress with BB_DETERMINISTIC=1: a virtual clock, fixed date and time, and mixed sound without a device.
   - `regress.py check` compares the traces frame by frame (hashes of pixels, sound and 2D text, plus the text itself), then options.ini, everything under Saves/, and worlddump.txt.
   - Goldens are recorded per machine in build/regress/golden and are not in git, because pixel hashes depend on the GPU and the driver.
   - There are 24 scenarios today. make.py writes menus, intro, play, mapgen, seeds, extras and console (every console command, alias and help page), and the scenarios that the content steps added for code no scenario reached: npc_spawn and npc_quickload (M17), events_small (M21), events_mid (M22), events_pocket_gates (M24), events_quickload (M25), items_use and items_420s (M29), items_combine and items_wear (M30), items_914_rough and items_914_fine (M31), save_roundtrip (M33) and mods_example (M40). fixes_main, fixes_npcs and fixes_world show the bug fixes of CHANGELOG.md. Steps add scenarios before they touch code that no scenario reaches.
   - It runs four scenarios at once, the slowest first. A full check takes about five minutes.
   - A scenario of SETUP in regress.py runs its own exe, which lies beside --exe, with mod folders copied into the mods/ of its run directory (M40): mods_example runs scpcb_example.exe with tests/data/mods/example.
2. **The world dump** (done in M02, src/game/world/world_dump.cpp). With BB_DUMPWORLD set, the game appends the rooms, the MapTemp grid, events, items and NPCs to worlddump.txt after every map generation and every load. The `seeds` scenario generates 30 maps, ten seeds on each of the three difficulties, which makes it the fastest detector of a changed random sequence.
3. **Coverage** (since M15, src/game/core/coverage.h). With BB_COVERAGE=<file>, the heads of the chains count hits per kind and key, and the counts are written to the file when the program ends:
   - `event` for every event update, and `event_inroom` while the player is in the event's room;
   - `npc` (updates) and `npc_create` per NPC kind;
   - `room` per room fill;
   - `item` per frame with an item selected in DrawGUI;
   - `914` per refinement (item name and setting);
   - `console` per command;
   - `quickload` per quick-loaded event.

   regress.py sets BB_COVERAGE in every run; check does not compare the files.

   `regress.py coverage` lists the keys that no scenario reaches. A step that moves content either adds a scenario that reaches it (with the teleport, spawn, spawnitem and seteventstate commands) or names the unreached keys in its commit message as proven by token identity only.
4. **Token proofs.** tools/refactor/tokdiff.py proves a commit identical as a token stream, as a multiset of top-level declarations (for moves), or modulo a rename map. extract.py proves extracted handlers identical modulo its listed substitutions. The report goes into the commit message.
5. **game_tests** (no window):
   - Registry and OrderedRules
   - core::each against bblang semantics
   - the items.ini loader against the original literals, compared bit for bit (M28)
   - save encoders and the save round trip
   - mod order and requirements, and the overlay once the order is set (M36, on temporary directories)
   - INI merging, the sidecar, the data mod features (fixtures in tests/data/mods), the source mods and the example mod: testSaveIo (M33), testDataMerge and testSidecar (M37), testModData and testModsHelp (M38), testModNpcTypes, testModRecipes914 and testModAchievements (M39), testSourceMods and testExampleMod (M40), and testStartMods inside testModManager
6. **lint** (ctest, done in M05; tools/lint_baseline.txt holds what it tolerates):
   - the count of mutable namespace-scope variables may only fall;
   - no new statement with two or more Rand/Rnd calls (it counts calls and does not try to prove sequencing);
   - clang-format is clean in src/ and tests/game/ (on since M06).
7. **The example mod** (M40) has its own scenario, mods_example, and goldens.

## 15. Modding

### 15.1 What a mod is

```
mods/<id>/
  mod.ini          [mod] name=..., version=..., requires=<id>,<id>
  GFX/ SFX/ Map Creator/ Loadingscreens/ ...   files that replace game files (the overlay)
  Data/*.ini       merged into the game's data files (15.4)
  src/*.cpp        optional C++ code, compiled into the game (15.6)
```

The base game uses the same formats and the same registries. A mod never needs to edit core code.

### 15.2 Load order and precedence

- `mods/load_order.txt` lists mod ids in priority order, one per line. **The first listed mod wins**, which is today's rule.
- A line `-<id>` disables a mod.
- Mods that are not listed follow the listed ones, in alphabetical order. Without the file, all mods are in alphabetical order, exactly as bbpath.cpp resolves them today.
- Everything is applied from the lowest priority up, so the mod listed first has the last word. This holds for data merges and for registry overrides from code.
- `requires` names mods that must be present and enabled. If one is missing, the mod is disabled and the reason goes to the log and the console. A required mod should have lower priority than the mod that requires it, otherwise a warning is logged.
- The `mods` console command lists the active mods, plus the disabled ones and why.

### 15.3 File overlay

`mods/<id>/<path>` replaces `<path>` for every file the game reads. Once the game has told the engine the order (`bbSetModOrder`, called first thing at startup), the engine stops scanning mods/ on every file open. Programs that never call it, such as the engine tests, keep today's behaviour.

*Status (15.1-15.3): done in M36; mod/mod_manager.h describes the formats. load_order.txt also takes blank lines and `;` comments, an id in it that names no installed mod is ignored with a log line, and `-<id>` disables the mod wherever the line stands. Ids compare without regard to case, and the alphabetical order is the engine's (_stricmp). A requirement cycle disables every mod in it, and a disabled requirement disables its users in turn. Folders whose names start with a dot are not mods, for the manager and for the engine's scan. startMods writes every log line, the priority warning included, to the debug log and in orange to the console; with no load_order.txt that warning appears whenever a mod requires one whose name sorts first. The `mods` command prints `<id>: <name> <version>` per active mod and `<id> is disabled: <reason>` per disabled one, or "No mods are installed."; `help mods` exists since M38 (7.9). Since M37 a Data/*.ini of a mod is merged (15.4), not used in place of the game's file, a folder whose name starts with [ or holds = is disabled, because the sidecar's `<id>=<version>` lines cannot hold it, and a file or folder name that the ANSI code page cannot spell is skipped with a log line.*

### 15.4 Merged data files

For every Data/*.ini that an enabled mod ships, the mod manager writes a merged copy to `mods/.merged/Data/<file>` at startup. The overlay puts that copy first.
- The base text is kept line for line.
- Mods are then applied, lowest priority first:
  - A section that already exists has only the keys the mod gives replaced, in place.
  - `remove = 1` deletes the section.
  - New sections are appended at the end.
- Every reader of the file sees the merged version, so the game's INI code does not change.
- Appending keeps base room template ids, and with them base saves, stable.
- Without mods nothing is written.

Before M37 the overlay replaced a Data/*.ini as a whole. The merge is deliberate: a mod can change one room's commonness or one NPC's speed without copying the whole file.

*Status: done in M37 (mod/data_merge.cpp; mod/mod_manager.h has the rules). Sections and keys are matched exactly as GetINIString matches them: only a line that starts with [ starts a section, and its name is Lower(Mid(line, 2, Len - 2)), so "[x] " is another name; a key is Lower(Trim(<text before =>)); only the first section of a name and the first line of a key are changed. A changed line keeps the base's text up to its = and takes the mod's text after it, a key the section lacks goes after its last line that is not blank, `remove = 1` deletes every section of that name, and SCP-294.ini sections ([A|B|C]) are matched on the whole header. mods/.merged is written only when an active mod ships a Data/*.ini, and then cleared and rebuilt at every start.*

### 15.5 What a mod can add

| Content | Data only | With code (15.6) |
|---|---|---|
| Any asset | replace the file through the overlay | - |
| Item | a section in Data/items.ini. A new item that reuses an existing tempname gets its behaviour for free: `paper` documents, `key1`-`key6` keycards, `battery`, `misc`. | `ItemKind` (use, isWorn, onPick, onDrop, onRemove); `CombineRule` |
| NPC | stats in Data/NPCs.ini. `base = <kind>` creates a new type that reuses a base kind's AI, with `texture`, `scale`, `speed` and `consoleNames`. A different mesh needs code, because the AI uses mesh-specific animation frames. | `NpcType` with create, update, speedChange |
| Room | a rooms.ini section (mesh, shape, zones, commonness, large). Data fill entries: `item<n> = name\|tempname\|x\|y\|z`, `door<n> = x\|y\|z\|angle\|...`, `npc<n> = kind\|x\|y\|z`, in room units, turned with the room. Entries a mod adds to a base room also run, after its code fill. | `RoomType::fill` |
| Event | a spawn rule in Data/events.ini: a section with `spawn = <room>`, plus `id` and `prob` as CreateEvent takes them. Rules run after the base placement. An event does something only if code (base or mod) is registered under its name. | `EventType` (update, quickLoad, onNewGame) |
| SCP-914 recipe | Data/scp914.ini: `[<item name>]` or `[kind:<tempname>]` with `rough`, `coarse`, `1:1`, `fine` and `very fine` set to `keep`, `remove`, `decal <id> [size]`, `item <name>\|<tempname>` or `npc <kind>`. A data recipe replaces the base recipe for that key. | `Refine914` |
| SCP-294 drink, loading screen, material, ambience | the existing ini files, now merged | - |
| Achievement | a section `[<modid>_<name>]` in achievementstrings.ini (string1, AchvDesc, image) | `GiveAchievement("<modid>_<name>")` grants it |
| Console command | - | `ConsoleCommand`, listed by `help mods` |
| Mod state in saves | - | `ModSaveHooks` (onSave, onLoad) in `Registries::saveHooks`, with the sidecar |

Mod keys (events, rooms, item tempnames, NPC kinds, achievements) start with the mod id and an underscore. A key that collides with an existing one disables the mod.

*Status: done in M38 (the fill entries of rooms.ini, the spawn rules of events.ini, `help mods`) and M39 (NPC types, SCP-914 recipes, achievements). mod/mod_manager.h describes each format, and mod/mod_data.cpp reads them from the merged files, only while a mod is active. Door entries are `x|y|z|angle[|open[|big[|keycard[|code]]]]` (open 0 or 1, big 0 to 3), an NPC kind is an NpcType key, and the event of a spawn rule is its section name in lower case. Mod spawn rules run only on generated maps, as the base rules do. Unlike the sentence above, a data entry that is malformed, names something that does not exist or takes a key that is taken is skipped with a log line, and the mod stays enabled; only achievement keys must start with the mod id.*

### 15.6 Source mods

```cpp
// mods/mylab/src/mylab.cpp
#include "mod/mod_api.h"           // the one header a mod includes

namespace mylab {
EventFlow flicker(Ref<Event> &e, Game &g, EventScratch &) {
	if (e->room != PlayerRoom) return EventFlow::Next;
	if (bbEq(e->EventState, 0.0f)) { ShowMessage(g, "The lights flicker."); e->EventState = 1.0f; }
	return EventFlow::Next;
}
}

void register_mylab(ModContext &ctx) {   // ctx.id, ctx.reg
	ctx.reg.events.add("mylab_flicker", {.update = mylab::flicker});
}
```

- With the CMake option `SCPCB_SOURCE_MODS=ON` (and `SCPCB_MODS_DIR`, which defaults to mods/), the build compiles `<dir>/*/src/*.cpp` into the game. It also generates a table of `{id, register_<id>}`, which the mod manager calls after the base registration, lowest priority first.
- A compiled-in mod that load_order.txt disables is not registered.
- The API is unstable until the global aliases are gone (M48). Names in examples are today's.
- DLL plugins are deliberately not supported. A C++ ABI across DLLs (std::string, std::function) ties every mod to one exact compiler version.

*Status: done in M40. CMakeLists.txt has the options and scpcb_source_mods() (section 4). registerSourceMods (mod/mod_manager.h) is the last line of content::registerBase, so the mods register after the base content and the data content of mods; there is no freeze yet. mod/mod_api.h includes game.h (with the typed engine facade since M42) and defines ModContext {id, reg, log()}; log writes "<id>: <line>" to the debug log and in orange to the console, as core/log.h does not exist yet. Ids compare without regard to case. A taken key makes add() return nullptr, and the mod logs it and goes on: it is not disabled, because the registries cannot take back what it registered before. tests/data/mods/example is the example mod, and scpcb_example the game with its code.*

### 15.7 Saves with mods

- save.txt keeps the v1.3.11 layout. Mod content takes free values inside it: NPC kinds of mods use bytes 128-254, and mod rooms take template ids after the base ones.
- `Saves/<name>/mods.ini` records:
  - the active mods and their versions;
  - the NPC kind byte map;
  - mod achievements;
  - each mod's key/value data.

  It is written only when mods are active.
- Loading a save whose mods are not all active is refused, with a message that lists them.
- A save made without mods loads with mods.

*Status: done in M37 and M39 (section 13 has the format).*

### 15.8 Determinism

A map seed reproduces only with the same mods in the same order. Added rooms change the weighted pick in map generation, and added items join the SCP-1162 pool. Base content never consumes random numbers on account of a mod: mod rules and hooks run after the base code.

### 15.9 Trust boundary

Mod files are untrusted input. A parse error, an unknown key or a missing file produces a log and console message, and the entry or the mod is skipped. A broken mod never crashes a game without that mod, and base content goes away only through an explicit `remove = 1`.

### 15.10 Prepared for later, not built

- **Scripting.** Lua 5.4 (MIT) with sol2 (MIT, header-only bindings) is the expected choice. Every hook is already a `std::function`, so a script hook is just another callable. The real work is exposing a curated API, and that should wait until the state work (M48) is done.
- **Hot reload of data files.**
- **A mod data map per object,** for when a mod needs NPC or item state beyond State/State2/State3.
- **A sound alias table,** for when mods need to swap named sounds without replacing files.
- **Mandatory room placement and base event placement as data.** Both are code today because their Rand calls must keep their order.
- **Mesh replacement for `base =` NPC types.**

## 16. Status by section

| Section | Today | Steps |
|---|---|---|
| 3 Layout | the code and its headers are in the module directories of src/game; game.h is the umbrella header; mod/ has the mod manager; src/content has register_base and the console (M15), npcs (M17-M20), events (M21-M25), rooms (M26-M27) and items (M29-M31) domains; app.cpp has App::init and App::frame (M35); save/ has save_io.h and sidecar.cpp (M33, M37); mod/ has the merge, the data content of mods and mod_api.h (M37-M40); eng/ has the typed engine facade (M42) | M07-M12 (done), M36 (done), M15 (done), M17-M27 and M29-M31 (done), M33, M35 and M37-M40 (done), M42 (done) |
| 4 Build targets | scpcb_game, scpcb, game_tests, lint, tokdiff_test, extract_test, evalorder_test, range_for_test and handle_fix_test exist; the source mods option and scpcb_example (M40) | M05 (done), M15 (done), M40 (done), M41 (done), M42 (done) |
| 5 Object model helpers | bblang, plus Ref, each, make, destroy and get in core/blitz.h (core::Ref in the NPC and item hooks, core::get in the coverage hits, core::Ref and core::each in 290 list loops since M41, make and destroy unused yet); the Types have their singular names | M13 (done), M15 (done), M41 (done) |
| 6 Game state | struct Game holds the former globals in 13 sub-structs (556 since M16) and the registries; Options::load and Options::save hold the start-up reads and the writes of options.ini; every use goes through an alias reference of its old name; `ModList mods` is a member; the session functions are resetSession, startNewGame and startLoadedGame (M35) | M14 (done), M34 (done), M36 (done), M35 (done), M44-M48 |
| 7 Registries and content | the content chains are dispatchers over registries, with coverage hits at their heads; core/registry.h and extract.py exist; Registries in Game holds the achievements registry (M16), the console registry, whose commands and help pages are handlers in src/content/console (M15), and the registries of the NPC types (M17-M20), events (M21-M25), rooms (M26-M27), item kinds, combine rules and SCP-914 recipes (M29-M31), whose hooks are in src/content; the MTF unit is in content/npcs (M20); the item templates come from Data/items.ini (M28); M32 made the provably private scratch members handler locals and removed NpcCreateScratch, QuickLoadScratch and PickScratch; mods add fill entries, spawn rules, NPC types, SCP-914 recipes, achievements and console commands (M38-M40) | M15 (done), M17-M31 (done), M32 (done), M38-M40 (done) |
| 8 Engine facade | eng/handles.h, the generated eng/api.h and eng/scoped.h; typed handle fields of Door, Room, RoomTemplate, Item, ItemTemplate, Npc and Event, typed members of Assets and Sfx, typed results of the Strict loaders and of the game functions that make those handles (M42); locals, parameters and the other Types hold ints | M42 (done), M43 |
| 9 Frame loop | App::init and App::frame with named stages (app/app.cpp) | M35 (done) |
| 13 Saving | SaveWriter and SaveReader; SaveGame in 15 sections, 14 readers shared by LoadGame and LoadGameQuick; the sidecar of saves made with mods | M33 (done), M37 (done), M39 (done) |
| 14 Oracle and world dump | regress.py with 24 scenarios, world dumps, the seeds scenario, coverage, and an exe and mods per scenario (SETUP) | M02 (done), M15 (coverage), M40 (SETUP), then per step |
| 15 Modding | file overlay, first wins; manager and load order (M36): mod.ini, load_order.txt, requirements, the `mods` command, bbSetModOrder; merged data files and the sidecar (M37); fill entries, spawn rules and `help mods` (M38); NPC types, SCP-914 recipes and achievements (M39); source mods, mod_api.h and the example mod (M40) | M36-M40 (done) |
