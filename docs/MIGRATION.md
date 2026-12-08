# Migration plan

The refactor described in [ARCHITECTURE.md](ARCHITECTURE.md) runs as the numbered steps below. Each step is one or a few commits whose messages start with the step number, and each must pass the standard gate of [CONVENTIONS.md](CONVENTIONS.md) section 9.1: build, ctest and `python tools/regress.py check`.

- **Changes** says what the step does, **Keeps** why the game stays the same, and **Accept** what must hold before it is committed.
- File and line references in M01-M12 are from the time of planning (before the bug fixes of CHANGELOG.md), when the code was in Main.cpp, MapSystem.cpp, NPCs.cpp and the other translated files. The later steps name the files and lines that M09-M12 left. Either way, find the code by name.
- A step updates its own status line here, and the status line of the ARCHITECTURE.md section it changes, in the same commit.

## M01 Add the architecture and conventions docs and the format config

*Size: S (documents only). Risk: Low. Depends on: none.*

**Status:** done (762a989).

**Changes.** Add docs/ARCHITECTURE.md and docs/CONVENTIONS.md (the texts from this plan), .clang-format at the repository root (the file from this plan), and engine/.clang-format with `DisableFormat: true` and `SortIncludes: Never`. Do not apply formatting yet. No code changes.

**Keeps.** No code is touched.

**Accept.** Build and ctest are green. `clang-format --dry-run src/game/Items.cpp` runs with the config and reports no errors. On a scratch copy of the game sources the config reformats only whitespace (proven in planning: about 450 lines change).

## M02 Gate: world dump and seed sweep in the oracle

*Size: M (about 200 lines of game code plus the scenario). Risk: Low. If two runs differ, the nondeterminism must be fixed in the oracle or the engine first. Depends on: M01.*

**Status:** done (971f412). The dump reads item and NPC positions with EntityX/Y/Z, as SaveGame does, because they live in the engine. regress.py also runs four scenarios at once, the slowest first.

**Changes.** Game: when BB_DUMPWORLD is set, append to worlddump.txt in the working directory after map generation (the end of InitNewGame, after InitEvents), after LoadGame and LoadGameQuick, and after LoadMap. Dump:
- each room: template name, x, z, angle, zone
- the MapTemp grid
- each event: name, room index, EventState/2/3, EventStr
- each item: name, tempname, position
- each NPC: NPCtype, position, State
Write floats as round-trip std::format text. The dump code reads only live objects and calls no Rand and no entity functions. tools/regress.py: set BB_DUMPWORLD=1 for every scenario and add worlddump.txt to written_files(). tests/scenarios/make.py: new scenario `seeds` that starts new games for about 10 fixed seeds on each of the 3 difficulties through the menu (the new_game helper), returning to the menu in between. Keep its runtime to a few minutes. Record twice from clean directories, then run check.

**Keeps.** The dump runs only when the environment variable is set, and it only reads state.

**Accept.** Two `regress.py record` runs give identical traces and dumps, and `check` passes. The dumps differ between seeds (sanity check). Build and ctest are green.

## M03 Fix: the SCP-966 exhaustion messages never show

*Size: S. Risk: Low. Depends on: M02.*

**Status:** done in the bug-fix pass (e373d0e); the demonstration is in the `fixes_npcs` scenario.

**Changes.** Commit 1: scenario `scp966`. Start a new game, teleport to a quiet room, run `spawn 966` close to the player with no goggles, and wait about 20 s. Record it with the current build. Commit 2, the fix: in the SCP-966 update (NPCs.cpp:4294-4321), StaminaEffect is set to 2.0f on the line right before `if (MsgTimer <= 0.0f && StaminaEffect < 1.5f)`, so the four messages can never fire (upstream NPCs.bb:4182-4185 has the same bug). Capture `const bool wasRested = StaminaEffect < 1.5f;` before the assignment and test `MsgTimer <= 0.0f && wasRested`. Add a CHANGELOG entry under Unreleased/Fixed. Re-record the goldens after check.

**Keeps.** Changes behaviour on purpose. A message now shows on first exposure, and again after the effect wears off. Rand(4) is consumed when it fires, so in 966 scenarios the random stream diverges from that frame on.

**Accept.** `check` differs only in scp966, starting at the first exposure frame. The trace text of that frame contains one of the four messages. Every other scenario passes. Goldens are then re-recorded.

## M04 Fix: SaveGame writes the first MTF room into all seven slots

*Size: S. Risk: Low. Depends on: M02.*

**Status:** not fixed. Nothing but saving and loading reads the MTF room slots, so the slip is harmless; it is marked `// BUG:` in SaveGame (4a16e06).

**Changes.** Commit 1: a scenario that saves while MTFrooms are set. Find a reachable way, for example spawning or triggering the MTF, or teleporting into the zone where UpdateMTF assigns the rooms. If none is reachable within reason, say so in the commit and verify with the decoded save fields of a constructed case. Commit 2, the fix: Save.cpp:207-215 tests and writes MTFrooms[0] for every i (upstream Save.bb:202-203 has the same bug); use MTFrooms[i]. Add a CHANGELOG entry. Re-record the goldens.

**Keeps.** Changes behaviour on purpose: the seven room names in saves. The loader already reads one name per slot (Save.cpp:743), so old saves still load.

**Accept.** Only saves written while MTF rooms are set differ, and they now show per-slot names (regress.py decodes the save fields). Loading such a save restores the rooms per slot. Everything else passes.

## M05 Build the game as an OBJECT library; add game_tests and the lint

*Size: M (about 400 lines). Risk: Low. Depends on: M02.*

**Status:** done (9feed04 for the build split and game_tests, 15b304d for the lint). The harness is a `check()` function, not a macro. The lint reads C++ with the tokenizer and chunker of tokdiff.py, which therefore came first (1a344fe). Its baseline is 571 globals and no statement with two Rand/Rnd calls: the translator already gave each call its own statement. The lint counts neither constants nor references (49911d4, dcf0caf): a reference holds no state, so the legacy aliases of M14 are not globals to it. M14 therefore lowers the baseline to `gGame` and the caches, and M44-M48 leave it there. `python tools/lint.py --globals` lists the names it counts.

**Changes.** CMakeLists.txt:
- scpcb_game: an OBJECT library from src/game (recursive glob, later also src/content) minus bbentry.cpp.
- scpcb: bbentry.cpp plus those objects.
- game_tests: built from tests/game/*.cpp, the objects and bbengine, with a CHECK harness of about 30 lines that prints `game_tests: PASS`, which matches the existing PASS_REGULAR_EXPRESSION.
- /fp:precise pinned in bbconfig.
tools/lint.py, registered as a ctest, with three checks:
1. Mutable namespace-scope variables in src/ must not exceed the count in tools/lint_baseline.txt.
2. No statement with two or more unsequenced Rand/Rnd calls beyond a baseline list. The list is keyed by a hash of the statement text, not line numbers, so moves do not break it.
3. clang-format clean in src/ and tests/game/. Switched off until M06.

**Keeps.** The exe links exactly the same objects. /fp:precise is MSVC's default.

**Accept.** Standard gate. The lint passes on today's code, and game_tests runs a trivial check.

## M06 tokdiff and the formatting baseline

*Size: M (about 400 lines of tool; mechanical churn). Risk: Low. Depends on: M05.*

**Status:** done (1a344fe for tokdiff and its tests, the ctest `tokdiff_test`; 1609ed4 for the formatting; 5e71326 for the markers and the lint's format check; 3bd4584 for .git-blame-ignore-revs). The docstring of tokdiff.py lists its commands, which are more than the modes below. The marker commit also deleted eight `// [End block]` lines, the same marker with a small b; its message has the five regular expressions. The lint's format check is always on: `FORMAT_CHECK` and `--format` are gone from tools/lint.py.

**Changes.** tools/refactor/tokdiff.py: a C++ tokenizer that handles strings, character literals, raw strings, comments and preprocessor lines. Modes:
- `same`: identical token streams, with comments optionally ignored.
- `moves`: the same multiset of top-level declarations across two trees.
- `rename MAP`: identical modulo identifier renames.
- a `rename` command that rewrites identifier tokens by a map, outside strings and comments.
Then three commits:
1. clang-format over src/game.
2. Delete the translator markers (`// [Block]`, `// [End Block]`, the IDEal editor trailers); list the exact patterns in the message.
3. .git-blame-ignore-revs with the two hashes.
Switch on the lint's format check.

**Keeps.** Only whitespace and translator comments change, proven with `tokdiff same` (comments ignored for the marker commit).

**Accept.** tokdiff reports identical; standard gate.

## M07 Split game.h into domain headers

*Size: M (about 1.8k lines moved). Risk: Low. Depends on: M06.*

**Status:** done (0fad195; e6363bd adds the comment at the top of game.h). game.h keeps its include guard, because tokdiff counts a guard macro that goes away as a difference, and included 25 headers in a fixed order that its comment explains: core/{blitz,forward,math,ini,util}.h, app/{app,render,difficulty,globals}.h, player/player.h, world/{types,room,door,particles}.h, npc/npc.h, item/item.h, event/event.h, audio/{types,sound}.h, ui/{aatext,achievements,console,menu,hud}.h and save/save.h. Since then core/strict_load.h joined them (65a5a99), and M14 replaced app/globals.h by app/game_state.h and app/legacy_globals.h, which makes 27. core/blitz.h also has `#include <string_view>`, and core/forward.h has the forward declarations of all Types. The globals that Main.cpp defines stay together in app/globals.h until M14 gives each an owner. audio and world have their Types in a types.h, apart from their functions: `tokdiff moves` wants every Type complete at the same places as before, so these Types must stand before event/event.h and the functions behind it.

**Changes.** Move the types, externs and prototypes from game.h into src/game/{core,app,player,world,npc,item,event,audio,ui,save}/*.h. Group them by the module that defines them and keep their relative order. core/blitz.h takes the includes (bblang.h, bbapi.h, userlibs.h) and the warning pragmas. game.h becomes an umbrella header that includes everything. No .cpp file changes.

**Keeps.** Only declarations move, and every translation unit sees the same declarations.

**Accept.** `tokdiff moves`: the multiset of declarations is identical and no .cpp file is touched. Standard gate.

## M08 Make bbMain's file statics and the global i local

*Size: S. Risk: Low. Depends on: M07.*

**Status:** done (651246e). Besides bbMain, three functions used the global `i`: bbInclude_KeyName, bbInclude_Achievements and bbInclude_Menu. Each has its own local now. The lint baseline fell from 571 to 560 globals.

**Changes.** The file statics just above bbMain (samefound, n, WaitingTime, prevmousedown1, e, RN, darkA, W, V, temp, Main.cpp:11839-11848) become locals of bbMain with zero initialisers. The global `i` becomes a local in bbMain and in each bbInclude_* function that uses it. Proof: delete each definition and build. Only those functions may fail to compile. For `i`, also check that bbMain never reads it after a bbInclude_* call without assigning it first. Lower the lint baseline.

**Keeps.** bbMain contains the main loop and runs for the whole program, so lifetime and initial values are unchanged. Only visibility changes.

**Accept.** Only the expected functions fail when the definitions are deleted. Standard gate.

## M09 Move Main.cpp, part 1 (moves only)

*Size: L (about 5k lines moved). Risk: Low. Depends on: M08.*

**Status:** done (7752db5, merged in cc34501; 2b6c939 first renames StrictLoads.cpp to audio/sound.cpp with git mv, so that its history follows). The header that declares a function decided its file: ResizeImage2 and Create3DIcon went to app/render.cpp too, and f2s, GenerateSeedNumber, the mesh helpers (MakeCollBox, GetMeshExtents, EntityScaleX/Y/Z) and RotateEntity90DegreeAngles to core/math.cpp; blur is in app/dreamfilter.cpp (M12) and the gamma code is part of bbMain (M10). The step left Main.cpp its global variable definitions and its file statics, whose only user is bbMain, for M10; the CMake glob was recursive already. Piece and UpdateButton were in MapSystem.cpp, which M11 split in another worktree, and came to core/math.cpp and world/door.cpp after the merges (f09c34e). The six Strict loaders that load no sound (LoadImage_Strict, LoadMesh_Strict, LoadAnimMesh_Strict, LoadTexture_Strict, LoadBrush_Strict and LoadFont_Strict) came to audio/sound.cpp with the rest of StrictLoads.cpp, as the list below says; the review of the integration moved them to core/strict_load.cpp, with their prototypes in core/strict_load.h (65a5a99).

**Changes.** Move whole functions, unchanged, into new files:
- core/math.cpp: CurveValue, WrapAngle, Piece and the other helpers
- core/ini.cpp: GetINI*, PutINI*
- audio/sound.cpp: absorbs StrictLoads.cpp, PlaySound2 through UpdateStreamSounds
- audio/music.cpp
- world/door.cpp: the door and button logic
- world/decal.cpp
- event/event_system.cpp: CreateEvent, InitEvents, RemoveEvent, QuickLoadEvents
- app/render.cpp: RenderWorld2, ScaleRender, InitFastResize, Graphics3DExt, blur, gamma
- ui/console.cpp: UpdateConsole
File statics move with their only user. The game's CMake glob becomes recursive.

**Keeps.** Pure moves. Game globals have no initialisers (checked: none are defined with one), so moving definitions between translation units cannot change initialisation order.

**Accept.** `tokdiff moves` identical; standard gate.

## M10 Move Main.cpp, part 2 (moves only)

*Size: L (about 7k lines moved). Risk: Low. Depends on: M09.*

**Status:** done (747ca58, merged in cc34501; 8463660 first renames bbentry.cpp to app/main.cpp with git mv). Where the step text and ARCHITECTURE 3 differ, the files follow ARCHITECTURE: Kill is in player/death.cpp, the ending and credits screens are in ui/ending.cpp, SaveOptionsINI is in app/options.cpp, and app/main.cpp holds only main() (game_tests links every object of scpcb_game and has a main of its own), so bbMain, bbData, MilliSecs2 and the file statics are in app/app.cpp. The global variable definitions stay together in app/globals.cpp until M14. Update294 was in Items.cpp, which M12 split in another worktree, and came to item/scp294.cpp after the merges (3c51b95). Eleven functions of Main.cpp belong in files that M11 and M12 created, and went there after the merges (7fd3090 and 3505dca).

**Changes.** Move whole functions, unchanged:
- player/movement.cpp: MovePlayer, MouseLook, Kill
- player/status.cpp: UpdateInfect, Use427 and the related helpers
- player/death.cpp: death and ending screens
- item/scp914.cpp: Use914
- item/scp294.cpp: Use294, plus Update294 from Items.cpp
- app/startup.cpp: LoadEntities, InitNewGame, InitLoadGame
- app/session.cpp: NullGame
- ui/hud.cpp: DrawGUI
- ui/pause_menu.cpp: DrawMenu
- app/errors.cpp: CatchErrors
- app/main.cpp: bbMain, bbData, MilliSecs2 and main() from bbentry.cpp
Main.cpp is gone after this.

**Keeps.** Pure moves.

**Accept.** `tokdiff moves` identical; standard gate.

## M11 Move MapSystem.cpp (moves only)

*Size: L (about 9k lines moved). Risk: Low. Depends on: M10 (it can run in parallel with M09-M10 in a separate worktree; the only conflicts are CMake and the umbrella header).*

**Status:** done (1b731cb, merged in c25dbb7). The checkpoint monitors are in world/checkpoint_monitors.cpp, the functions the list does not name went to the file of their callers or their subject (CreatePropObj to room_mesh.cpp, load_terrain to forest.cpp, CreateLine to waypoint.cpp, UpdateLever and bbInclude_MapSystem to room.cpp), and each block of globals went with the functions next to it (MapName, MapRoomID and MapRoom with CreateMap, their user). The step ran in its own worktree beside M09-M10, so two moves followed the merges: Piece and UpdateButton went to core/math.cpp and world/door.cpp (f09c34e), and UpdateLeave1499, CheckTriggers, TeleportEntity and Update096ElevatorEvent came from Main.cpp to world/chunks1499.cpp, world/room.cpp and world/elevator.cpp (7fd3090).

**Changes.** Split into:
- world/room_mesh.cpp: LoadMaterials through LoadRMesh, the texture cache
- world/forest.cpp
- world/room.cpp: room templates, CreateRoom, UpdateRooms, extents
- world/fill_room.cpp: FillRoom alone
- world/waypoint.cpp: InitWayPoints, FindPath
- world/screens.cpp and world/security_cam.cpp
- world/elevator.cpp: plus Update096ElevatorEvent
- world/map_gen.cpp: CreateMap, SetRoom, GetZone
- world/lights.cpp
- world/chunks1499.cpp
- the checkpoint monitors

**Keeps.** Pure moves.

**Accept.** `tokdiff moves` identical; standard gate.

## M12 Move NPCs, Menu, Save, Items and the small modules (moves only)

*Size: L (about 15k lines moved, in 2 commits if needed). Risk: Low. Depends on: M11.*

**Status:** done (dda104a for NPCs.cpp, a3e2271 for Menu.cpp, d99d683 for Save.cpp and Items.cpp, c33d5a0 for UpdateEvents.cpp and the small modules; merged in a55045e). Beyond the list below: npc/mtf.cpp holds TeleportMTFGroup, UpdateMTFUnit and PlayMTFSound, and Shoot is in npc/ai.cpp because UpdateNPCs calls it too; the quick-load display (DrawQuickLoading and its globals) is in ui/loading_screen.cpp and DrawOptionsTooltip in ui/main_menu.cpp; Blitz_Basic_Bank.cpp and Blitz_File_FileName.cpp became core/util.cpp, and the other small files moved whole to world/draw_portals.cpp, world/world_dump.cpp, ui/key_name.cpp, audio/fmod.cpp, audio/sfx.cpp (LoadAllSounds), app/difficulty.cpp, app/dreamfilter.cpp and app/fullscreen_window_fix.cpp. The step ran in its own worktree beside M09-M10, so two moves followed the merges: Update294 went to item/scp294.cpp (3c51b95), and AnimateNPC, SetNPCFrame, Animate2, UpdateMTF, IsItemGoodFor1162, CanUseItem and MouseOn came from Main.cpp to npc/npc_system.cpp, npc/mtf.cpp, item/item_system.cpp and ui/widgets.cpp (3505dca).

**Changes.** Move into:
- npc/npc_system.cpp: CreateNPC, UpdateNPCs, RemoveNPC
- npc/mtf.cpp: UpdateMTFUnit and its helpers
- npc/ai.cpp: TeleportCloser through ChangeNPCTextureID
- ui/widgets.cpp, ui/main_menu.cpp, ui/launcher.cpp, ui/loading_screen.cpp
- save/save_game.cpp, save/load_game.cpp, save/save_list.cpp, save/map_file.cpp (LoadMap)
- item/item_system.cpp, item/item_templates.cpp
- world/particles.cpp, world/devil_particles.cpp, world/skybox.cpp
- ui/aatext.cpp, ui/achievements.cpp
- audio/: the FMOD stand-ins
- event/update_events.cpp: UpdateEvents, UpdateDimension1499 and UpdateEndings, until extraction
Only game.h remains at the top of src/game.

**Keeps.** Pure moves.

**Accept.** `tokdiff moves` identical; standard gate.

## M13 Rename the Blitz type names

*Size: M (about 3k lines touched). Risk: Low. Depends on: M12.*

**Status:** done (99029d2). 25 of the 41 Types changed. The 16 whose names are singular already keep them until M49: Sound, Stream, AAFont, AchievementMsg, Difficulty, ConsoleMsg, DrawPortal, Forest, ChunkPart, Chunk, Dummy1499, ElevatorObj, MEMORYSTATUS, SCP427, CreditsLine and INIFile. The whole map: NPCs to Npc, Rooms to Room, RoomTemplates to RoomTemplate, Items to Item, ItemTemplates to ItemTemplate, Doors to Door, Events to Event, WayPoints to WayPoint, TempWayPoints to TempWayPoint, SecurityCams to SecurityCam, Screens to Screen, TempScreens to TempScreen, Decals to Decal, Grids to Grid, LightTemplates to LightTemplate, Props to Prop, Materials to Material, LoadingScreens to LoadingScreen, MapZones to MapZone, DevilEmitters to DevilEmitter, Particles to Particle and Emitters to Emitter. The two particle systems clashed: the Types of Particles.bb took the plain names, so the Template, Emitter and Particle of the Devil Particle System became DpsTemplate, DpsEmitter and DpsParticle. Four fields had the spelling of a new Type name and got a lower-case first letter: Room::roomTemplate, Emitter::room, Forest::door and SecurityCam::screen. No variable, parameter, function or macro clashed. Strings and comments keep the old words. The examples in the docstrings of tools/lint.py and tokdiff.py and the fixtures of test_tokdiff.py follow the map (289f7e5).

**Changes.** Run `tokdiff rename` with a map covering all 41 structs: plural Blitz names become singular PascalCase (NPCs to Npc, Rooms to Room, RoomTemplates to RoomTemplate, Items to Item, ItemTemplates to ItemTemplate, Doors to Door, Events to Event, WayPoints to WayPoint, SecurityCams to SecurityCam, Screens to Screen, Decals to Decal, Particles to Particle, Emitters to Emitter, and so on). Also rename the field Room::RoomTemplate to roomTemplate, only where it follows -> or `.`, because it would clash with the new type name. Only identifier tokens are renamed; strings such as the NPCs.ini path stay. First check the map against existing identifiers (functions or variables already named Item, Room, Event, Door, Screen ...).

**Keeps.** Identifier renames only.

**Accept.** `tokdiff rename` reports identical; standard gate.

## M14 Introduce struct Game with legacy alias references

*Size: L (about 1.5k lines). Risk: Low. Depends on: M13.*

**Status:** done (3f98ce1 for the move; 76f3435 before it for the two locals, 077603b after it for game(), 258caf5 for tools/refactor/evalorder.py, corrected after the review by 6988ba2 and 38629b9). The text below says what was done. The first plan had one commit, a header app/game.h, twelve sub-structs with Input, World and Music among them, and `tokdiff same` as the proof. Decided on the way:
- Files and type names: app/game_state.h and .cpp, and InputState, MusicState and WorldState, for the reasons in ARCHITECTURE.md 6.1. app/globals.h and .cpp are gone.
- Display is a 13th sub-struct. The members per sub-struct: options 53, clock 10, input 18, player 76, hud 39, world 97, assets 80, sfx 68, music 22, console 10, menu 45, saves 12, display 28.
- Owners: 323 globals by the anchors of ARCHITECTURE.md 6.1, 131 by hand, 94 by the vote of the functions that mention the global and 10, on a near tie, by the functions that write it. By hand against the vote: the cheat flags and the player's condition are in Player, the three fog values and the difficulty in WorldState, ErrorFile and ErrorFileInd in Hud, the effect channels in Sfx. Five globals that no function mentions moved like the others: InvSelect, UpdaterFont, TempSoundCHN, NuclearSirenSFX and CurrRoom2slRenderCam.
- Member names: 22 are hand-picked, ten of them because the mechanical name would keep a marker of the old code: appHandle, desktopScreenWidth, desktopScreenHeight, viewportX, viewportY, viewportWidth and viewportHeight (the G_ globals), mapZones (I_Zone), scp427 (I_427) and antiAlias (Opt_AntiAlias). The message of 3f98ce1 lists all 22, and the `// was` comments of app/game_state.h are the whole map from old names to members.
- The aliases are `inline constinit`, and all 558 are in app/legacy_globals.h, also those of the six globals that had no extern declaration.
- The lint baseline is 1, `gGame`: no cache is a namespace-scope variable today.
- The order of evaluation is a risk that the first plan did not see (ARCHITECTURE.md 6.3). evalorder.py passed before the move, when it judged the statements that mention a global. It is in tools/refactor for M44-M48 and judges every statement now: cl also reorders the calls of a statement of locals and calls when the globals in the statements before it change shape. The tree before the move passes that check too. Its self-test is the ctest `evalorder_test`, which makes 12 tests.
- The scripts that chose owners and names and rewrote the files ran once and are not in the repository; the commit messages say what they did.

**Changes.** Three commits:
1. `loc2` and `image`, the two scratch file statics of bbInclude_Achievements, become its locals, as M08 did for bbMain. They are not game state, and ARCHITECTURE.md 6.2 allows state at namespace scope only for caches. The lint baseline falls to 558.
2. The move. app/game_state.h: the sub-structs Options, Clock, InputState, Player, Hud, WorldState, Assets, Sfx, MusicState, ConsoleState, MenuState, SaveState and Display, and `struct Game` with one member of each. They hold every global with the same type and a camelCase member name that is unique in the whole of Game. Each global goes to the sub-struct that ARCHITECTURE.md 6.1 names for it and otherwise to the one of its main user, following the cross-file usage table, and each member's comment names its old global. Also `extern Game gGame;`, defined in app/game_state.cpp. File statics that are game state (CheckFPS, ElapsedLoops, FPS, ElapsedTime, ErrorFileInd) move in as well. app/legacy_globals.h adds one line per global: `inline constinit T &OldName = gGame.sub.member;`. game.h includes both headers right behind core/forward.h. Delete the old definitions and externs and the files they leave empty. Lower the lint baseline to `gGame` and the remaining caches: the lint does not count the alias references.
3. `game()` is added to app/game_state.h.

**Keeps.** Same types, dimensions and zero values. The references are constant-initialised, and name lookup and shadowing are unchanged. No use site is edited. cl orders unsequenced operands by their shape, and a global behind a reference is another shape, so before the move evalorder.py must find no statement in which two unsequenced operands have effects that meet.

**Accept.** Standard gate for each commit, and `tokdiff functions` against the tree of the commit before:
1. IDENTICAL with `--expect-changed bbInclude_Achievements`: 352 functions identical and 1 changed, the one that gained the two locals.
2. IDENTICAL: 353 identical, 0 changed, 0 only in OLD, 0 only in NEW. Every function has the same tokens, so only declarations changed.
3. DIFFERENT with exactly one difference, `ONLY IN NEW: function game`. tokdiff counts an added function, which is why game() is a commit of its own.

## M15 Registries, extract.py, coverage, and console commands as the pilot

*Size: L (about 1.5k lines moved plus about 600 lines of tool). Risk: Medium: the first use of extract.py. Depends on: M14.*

**Status:** done. Part 1 (7e12bac scenario, 6226e0d blitz.h with 100bfcc for its each() tests, 127b39b registry.h, e833930 coverage, 1246088 docs): the console coverage is a scenario of its own, `console`, not an extension of extras; Registry reports a failure to the caller (add and replace return nullptr, alias returns false, also after freeze) instead of ending the program, so 7.1 now shows `Def *add`, `Def *replace` and `bool alias`; OrderedRules asks `rule.matches(args...)`; coverage kinds are event, event_inroom, npc, npc_create, room, item, 914 (name|setting), console and quickload, written at the end of main (not on a crash); `regress.py coverage` reads the key sets from the chains' string literals with the tokdiff tokenizer and the NPCtype constants; after part 1 every console command and alias is hit. Part 2 (54ec4eb extract.py and the ctest extract_test, ebbd49f the console registry and content::registerBase, 107fd7b the help pages, 35bf221 the commands, and the docs; then 1289609 content::set and a correction of the docs for domains of several files): Registries in Game was added by M16, and M15 added the console registry to it. Decided on the way:
- Layout: src/content/<domain>/, the Def types and scratch struct in <domain>/<domain>.h (included by game.h in front of app/game_state.h), one register function per domain declared in content/register_base.h and called by one line of content::registerBase, which bbMain calls right after startMods. ARCHITECTURE.md 7.2 describes it for M17-M31. The job files are in tools/refactor/jobs/M15, and test_extract.py keeps its own example jobs in tools/refactor/test_extract_jobs.
- extract.py writes handlers and registration functions only at file level, outside any namespace block, and refuses a qualified registration function. So the handlers are `static` functions at file level, each job fills a static registration function (registerCommands, registerHelp), and content::registerConsole calls them. Only registerBase, the register functions and the helpers content::add, content::alias and content::set (base registration ends the program on a failure) are in namespace content. set puts one hook on an entry that several chains fill, and setHelp calls it. A static registration function sees only the handlers of its own file, so a job's handlers and its registration function share one file, and in a domain of several files each handler file gets a hand-written register function in namespace content that the domain's calls (ARCHITECTURE.md 7.2).
- ConsoleCommand::help is a function, not a list of lines: the help pages were a chain of their own (on sel2, inside the help command), and extract.py proves moved code, not code turned into data. The pages are registered after the commands, on their entries (setHelp); "1", "2", "3" and "" get entries without run, which UpdateConsole treats as unknown commands, as the chain did.
- run is `void(Game &g, ConsoleScratch &s)`: a parameter `args` would capture the local of that name, which five commands use, and the base bodies read ConsoleInput anyway. UpdateConsole takes `Game &g = game();` at its top (ebbd49f) and passes it on.
- ConsoleScratch is in mode refs: the 18 locals of UpdateConsole that the commands use stay declared there, and the struct holds references to them (their initialisers are not all literals). No value carries from one command to another: one command runs per call.
- `regress.py coverage` reads the console keys from the registration lines of registerCommands (the first string literal of each line) and still reports 67 of 67.

**Changes.** Add:
- core/blitz.h: Ref, each, make, destroy, get.
- core/registry.h: Registry, OrderedRules.
- core/coverage.h: when BB_COVERAGE=<file> is set, counts per (kind, key), dumped at exit. Each hit is guarded by `if (coverage::on())`, so nothing is evaluated otherwise.
- Registries in Game, and content/register_base.cpp.
- tools/refactor/extract.py: moves chain branches into handler functions in a target file. It verifies that keys are unique and that conditions are pure key comparisons, applies the substitutions of ARCHITECTURE.md 7.3, binds every dispatcher local the body mentions to a scratch struct, and writes a report proving token identity modulo the substitutions.
- regress.py `coverage`: merges the coverage files of all scenarios and lists the keys no scenario hit.
- Coverage hits at the head of every not-yet-extracted chain (events with the in-room flag, NPC kinds, room fills, item use, 914, console), so later steps can measure before they extract.
Pilot extraction: the `sel ==` chain of UpdateConsole becomes content/console/commands.cpp, with one function per command, registered with its names and aliases. ConsoleScratch holds UpdateConsole's locals. The unknown-command branch stays as the fallback in ui/console.cpp. First commit: extend the console scenario (extras) so it runs every command and help page, recorded with the pre-step build. game_tests:
- Registry: order, duplicates, replace, alias, freeze.
- OrderedRules: first match, prepend.
- each: creation order, deleting during iteration, objects created during iteration are visited, deleted equals Null.

**Keeps.** Command names are unique (the tool checks), so the lookup picks the branch the chain picked. Bodies are identical modulo the substitutions. Scratch members bound by reference have the same storage and lifetime as the old locals. Coverage hits evaluate nothing unless enabled.

**Accept.** extract.py report clean. Coverage shows every command run. game_tests pass. Standard gate.

## M16 Achievement registry

*Size: M (about 400 lines). Risk: Low. Depends on: M15.*

**Status:** done (589744d). This step added struct Registries and the member `Registries reg` of Game (app/game_state.h), with the achievements registry only; ui/achievements.h, which defines AchievementDef, and core/registry.h are now included by game.h in front of app/game_state.h. Nothing is in src/content: bbInclude_Achievements loads the definitions where it filled the arrays, through readAchievementDef(index) (the same three ini reads), and registers each one after its image load under the key "s<index>", its ini section; a failed add() is a RuntimeError. baseAchievement(index) returns the entry of a legacy index (the base entries come first, in index order). AchievementStrings and AchievementDescs and their Hud members are gone; Achievements stays in Player and AchvIMG and AchvLocked stay in Hud. MAXACHIEVEMENTS is renamed kBaseAchievementCount. The enum values are Scp<number> and Maynard, Harp, Snav, Omni, Console, Tesla, Pd and Keter; indexes that are computed (menu pages, ending, save bytes, 914 odds, console) stay int and cast with int(Achv::...). GiveAchievement still reads the title from the ini for its message. Two odd calls are kept: GiveAchievement(Achv1074) passes a local that is always 0 (marked BUG: SCP-1074 unlocks SCP-008; a later bug fix removed both calls, see CHANGELOG.md) and `GiveAchievement(Achv008 == 1)` became GiveAchievement(Achv::Scp008), the call the Blitz statement made. No freeze yet. game_tests check the enum against the old values at compile time and readAchievementDef against Data/achievementstrings.ini.

**Changes.** The Achv* constants (ui/achievements.h:6 on) become enum class Achv with the same values. Add an AchievementDef registry loaded from achievementstrings.ini in index order. GiveAchievement takes Achv; call sites are fixed as the compiler reports them. The arrays Achievements, AchievementStrings, AchievementDescs and AchvIMG move into the registry and the player state. MAXACHIEVEMENTS stays 37 (kBaseAchievementCount) for every base use: the keycard odds in Use914, the end screen, the menu pages and the save bytes.

**Keeps.** Same indexes, the same ini reads and image loads in the same order, and the same 37 save bytes.

**Accept.** Standard gate, with saves byte-identical.

## M17 NPC types: create, speed change, console spawn, MTF names

*Size: M (about 1.5k lines). Risk: Low-medium. Depends on: M16.*

**Status:** done (5d8612d the scenario npc_spawn, 12a3c74 the registry, then one extract.py job each: 166c756 create, bbd4a05 speedChange, 28a1f07 consoleSpawned, 6aa5102 mtfName; the jobs are in tools/refactor/jobs/M17; 950e10b carries the commit message of 166c756, which went in with a placeholder; ec4ad37 keys the types by their NpcKind name; then the scenario npc_quickload). ec4ad37 rewrote the registration lines of registerConsoleSpawn by hand, so the job npc_console_spawn.json proves 28a1f07 only and its register lines are not a pattern for later steps. The hooks of all four chains are in one file, src/content/npcs/types.cpp, not one file per kind: extract.py writes the handlers of a job into one file, so files per kind would have taken a job per kind and chain. NpcKind (content/npcs/npcs.h) has the values of the NPCtype constants, which stay with all their uses until M49; Npc::NPCtype stays int, so the save byte needs no cast yet, and the casts are in the lookups that replaced the switches (NpcKind(NPCtype)). The key of a type is the name of its NpcKind in lower case ("scp173", "classd", "pdplane"), as ARCHITECTURE 7.2 has it; the registration lines of the console chain name the key beside the first name of their branch (12a3c74 and 28a1f07 keyed the types by that first name, "173", until ec4ad37). findNpcType (by NpcKind, a scan of the entries) and findNpcConsoleName are declared in npc/npc.h. The chains on the NPCtype number register into a BaseNpcTypes array indexed by the number (registerCreate, registerSpeed, registerMtfNames) before registerNpcs adds the 21 types in the order of their numbers; registerConsoleSpawn comes after, on the entries by key (setConsoleSpawned, addConsoleName). create takes NpcCreateScratch &s (mode own: r, tex, BLEND_ADD, n2, temp, i) until M32. consoleSpawned is the whole branch: it creates the NPC (each at its own height) and sets the message it gets as std::string &consoleMSG; the hooks of 860-2, 939 and 1048-a say that they cannot be spawned. mtfName is a string: registerMtfNames stores what each moved handler writes into realType (mtfNameOf). Coverage: npc_create 19 of 20 and npc 19 of 20 (regress.py reads the NPCtype constants a function names; PdPlane has a case in neither chain); 860-2 and 939 are created only by QuickLoadEvents, which the scenario npc_quickload reaches for both (room3storage below y -4600 * RoomScale, room860 with event state 1), and 1048-A by nothing, so it is proven by token identity only. The lane of M17-M20 was merged into main in 683254d.

**Changes.** Add the NpcType registry, indexed by key and by save byte. The NPCtype constants become enum class NpcKind : std::uint8_t with the same values, with explicit casts at the save/load byte and at switch sites. Using extract.py in switch mode:
- the CreateNPC cases become create hooks in content/npcs/<kind>.cpp;
- the NPCSpeedChange cases become speedChange hooks;
- the name table of Console_SpawnNPC becomes consoleNames, plus a consoleSpawned hook for per-kind tweaks such as Curr173 and Curr096;
- the realType switch in UpdateMTFUnit becomes mtfName.
CreateNPC keeps its shared prologue and epilogue. First commit: extend the NPC spawn tour so it spawns every console-spawnable kind.

**Keeps.** Each save byte equals the old constant. Bodies are verbatim, so entity creation order and INI reads are unchanged.

**Accept.** extract.py report clean. Coverage shows every kind created. Standard gate.

## M18 NPC update handlers, part 1

*Size: L (about 2.1k lines). Risk: Medium; contained by the token proof and the oracle. Depends on: M17.*

**Status:** done (e9fbc36 the update hook, the empty NpcScratch and the handler file, then the extract.py job tools/refactor/jobs/M18/npc_update.json, which moved the six cases). No scenario was added: coverage shows all six kinds updated, and npc_spawn spawns each of them next to the player. The update hooks of all kinds go into one file, src/content/npcs/update.cpp, not one file per kind (as in M17); its register function content::registerNpcsUpdate(BaseNpcTypes &), declared in content/npcs/npcs.h, runs in content::registerNpcs after registerMtfNames and before addTypes, with lines `base[NPCtype173].update = updateScp173;`. The lookup is the `default:` at the top of the switch, so the cases that stay keep their labels (M19 extracts more with replacement_placed), and PdPlane, with neither a case nor a hook, still does nothing. NpcScratch (mode own) has 30 members, every local that a case of the switch uses (also the cases that stay), and stands where the locals were; MaxX, MinX, MaxZ, MinZ, y, eo, eo2 and the loop variable n stay locals, and e, r and i, which the gravity tail uses too, are bound in UpdateNPCs. regress.py counts the npc kinds from UpdateNPCs and registerUpdate: 19 of 20 before and after (1048-A is not hit). The lane of M17-M20 was merged into main in 683254d.

**Changes.** The UpdateNPCs cases for 173, 106, 096, 049, 049-2 and Guard (about 2.1k lines) become update hooks in their content/npcs files. NpcScratch is declared in UpdateNPCs where the locals were (npc/npc_system.cpp:608-625). The dispatcher keeps InFacility, the gravity tail, the per-NPC CatchErrors and the MTF camera tail. Before extracting, use coverage to find kinds that no scenario updates near the player, and add spawn scenarios for them.

**Keeps.** A case-level break becomes a return; breaks of nested switches are untouched. There is no return or goto inside the loop (checked). The handler receives the loop variable itself as Ref<Npc>&.

**Accept.** extract.py report clean; coverage summary in the message; standard gate, including seeds.

## M19 NPC update handlers, part 2

*Size: L (about 2.6k lines). Risk: Medium. Depends on: M18.*

**Status:** done (8a39594 the extract.py job tools/refactor/jobs/M19/npc_update.json, which moved the last 13 cases into update hooks in src/content/npcs/update.cpp, Class-D and clerk one hook updateClassD with a register alias line; then a hand-written commit that removed the switch, so UpdateNPCs calls the lookup directly). No scenario was added: npc_quickload (M17) updates SCP-860-2 in the forest and SCP-939 in room3storage, fixes_world updates SCP-1499-1 in its dimension, and npc_spawn spawns the other kinds next to the player; 1048-A is never created (the console refuses it, no CreateNPC call names it), so its hook is proven by token identity only. NpcScratch needed no new member. regress.py counts the npc kinds from registerUpdate alone: 19 of 20 before and after, the same counts. The lane of M17-M20 was merged into main in 683254d.

**Changes.** The remaining UpdateNPCs cases (about 2.6k lines) become update hooks: MTF, Class-D and clerk, 513-1, 372, Apache, tentacle, 860-2, 939, 066, 966, 1048-A, 1499-1 and 008. Same technique as M18. Add scenarios first for the forest, 939 and 1499 kinds where they can be reached.

**Keeps.** As M18.

**Accept.** As M18.

## M20 Move the MTF unit logic into content

*Size: M (about 1.8k lines moved). Risk: Low. Depends on: M19.*

**Status:** done (30ea3de moved npc/mtf.cpp, which held exactly these four functions, unchanged to src/content/npcs/mtf_unit.cpp: tokdiff moves identical; then a comment commit). The functions keep their names and their declarations in npc/npc.h. No scenario was added: fixes_npcs and play both update MTF units (NPCtypeMTF 13674 and 19086 times). The lane of M17-M20 was merged into main in 683254d.

**Changes.** Move UpdateMTFUnit, TeleportMTFGroup, PlayMTFSound and UpdateMTF into content/npcs/mtf_unit.cpp. Moves only: the realType names already come from NpcType::mtfName (M17).

**Keeps.** Pure moves.

**Accept.** `tokdiff moves` identical. An MTF scenario exists (added here if missing). Standard gate.

## M21 Event dispatcher and the small events

*Size: L (about 2.3k lines). Risk: Medium. Depends on: M16.*

**Status:** done (59f5d41 the scenario events_small, 76a22b1 the events registry and the empty handler files, 87961c1 the dispatcher with legacy_update_event, aa7acdf and 29c4166 the LCZ and HCZ jobs, then the EZ job and this line). Decided on the way: legacy_update_event(bbRef<Event> &e, Game &g, EventScratch &s) is a static function in front of UpdateEvents in event/update_events.cpp; UpdateEvents (still in that file) calls the update hook of the name or, when there is none, legacy_update_event, and leaves its loop with break on EventFlow::StopAll (an if/else, not ?:, which evalorder.py would count as unsequenced). The 61 locals the chain uses are members of EventScratch (content/events/events.h), written by hand with the types and initialisers of the old locals; legacy_update_event binds them all at its top, UpdateEvents binds i and p (the explosion tail) and keeps the four unused locals and e. tools/refactor/jobs/M21/split_check.py proves that move token for token. goto bb_exit1 stays in the chain: its label is at the end of legacy_update_event and returns StopAll, and the jobs substitute "return EventFlow::StopAll;" (tunnel2 so far). The three unreachable "return;" of pocketdimension were dropped by the split (they cannot stand in a function that returns EventFlow), so M24 needs no subst.drop. The jobs (tools/refactor/jobs/M21, scratch mode "own" with the scratch object as a parameter: they add no members) have no replacement, because the lookup stands in UpdateEvents in front of the whole chain and every branch compares nothing but its key; M22-M24 can do the same, and their register.alias line already gives coffin106 a content::alias. The 48 blocks under 100 lines (1730 lines) are in events_lcz.cpp (17), events_hcz.cpp (16) and events_ez.cpp (15), by the zone section of Data/rooms.ini that lists the event's room (dimension1499 is listed with the EZ rooms); each file has a static registerUpdates, which regress.py CHAINS reads, and content::registerEventsLcz, Hcz and Ez, which content::registerEvents (content/events/register.cpp) calls. room3storage, exactly 100 lines, is left to M22 (its 18 blocks). 43 of the 48 events ran with the player in their room; room3tunnel (it removes itself on its first update), room2pit106, room2trick, toiletguard and dimension1499 are proven by token identity only. The lane of M21-M25 was merged into main in 466c8e2.

**Changes.** Add EventType, EventFlow {Next, StopAll} and EventScratch. UpdateEvents becomes the dispatcher of ARCHITECTURE.md 7.5. While batches are pending, a temporary legacy_update_event() holding the remaining chain runs for names with no registry entry. Extract the blocks under about 100 lines (about 48 blocks, about 1.8k lines) into content/events/events_lcz.cpp, events_hcz.cpp and events_ez.cpp. Branches with several names (coffin and coffin106) register once and add an alias. First commit: scenarios (teleport, seteventstate) for the batch's events that coverage shows never running with the player in the room, where they can be reached, recorded with the pre-step build.

**Keeps.** Event names are unique (the tool checks), so the lookup picks the branch the chain picked. The loop and the per-event CatchErrors are unchanged. StopAll does what `goto bb_exit1` did: it skips this event's CatchErrors and runs the explosion tail. The legacy chain covers every name not yet moved.

**Accept.** extract.py report clean. The commit message lists the events exercised in their room and those proven by token identity only. Standard gate.

## M22 Events: the mid-size blocks

*Size: L (about 3.3k lines). Risk: Medium. Depends on: M21.*

**Status:** done (6f3ed97 the scenario events_mid, f511e41, 2ea43f9 and 675f6fd the LCZ, HCZ and EZ jobs, then the heads of the three handler files and this line). Decided on the way: the 18 blocks of 100-300 lines (3243 lines; room3storage, exactly 100, is one of them) went by zone into the M21 files, appended to their registerUpdates, so no <name>.cpp and no regress.py change was needed (no block of this size is over 300 lines: alarm, 302, is M23's). The jobs (tools/refactor/jobs/M22) are the M21 ones with other branches. An event with rooms in several zones goes by the room of its first CreateEvent in InitEvents: checkpoint (checkpoint1) and room_gw (room2gw) to events_lcz.cpp, room2tesla (room2tesla) to events_ez.cpp; 1048a (room2) is LCZ, 096spawn (nine HCZ rooms) HCZ, and room2test1074, whose room rooms.ini does not list, went with the LCZ events. events_lcz.cpp got 12 handlers, events_hcz.cpp 4 (coffin with the alias coffin106; room106's two goto bb_exit1 became StopAll), events_ez.cpp 2. 7 branches are left in legacy_update_event: alarm, 173 and room2tunnel (M23), pocketdimension, room2servers, room035 and room2sl (M24). The scenario events_mid (keter8) runs coffin and 096spawn with the player in their room; all 18 blocks but room2test1074 ran in their room, and room2test1074, which InitEvents never creates, is proven by token identity only. The lane of M21-M25 was merged into main in 466c8e2.

**Changes.** The about 18 blocks of 100-300 lines (about 3.3k lines) move to content/events. Blocks over about 300 lines get their own <name>.cpp. Two commits if needed. Add scenarios first, as in M21.

**Keeps.** As M21.

**Accept.** As M21.

## M23 Events: 173, alarm, room2tunnel

*Size: L (about 2.2k lines). Risk: Medium. Depends on: M22.*

**Status:** done (c77f210 the empty handler files, d3ceb9a, ca15f31 and 4f79b7a the alarm, 173 and room2tunnel jobs, then this line). No scenario was added: all three events ran with the player in their room already (alarm in every scenario but menus, 173 in intro and fixes_world, room2tunnel in fixes_world). Decided on the way: each event has a file of its own, named by the event, content/events/alarm.cpp, 173.cpp and room2tunnel.cpp, with a static registerUpdates and content::registerEventsAlarm, registerEvents173 and registerEventsRoom2tunnel (declared in events.h, called by content::registerEvents after registerEventsEz); regress.py CHAINS lists the three files for event and event_inroom. The jobs (tools/refactor/jobs/M23) are the M22 ones with another branch and file; the handlers are updateAlarm, update173 and updateRoom2tunnel. 173 held the last two goto bb_exit1 of legacy_update_event; they became StopAll, and its label, now unreferenced (MSVC C4102 at /W3), was deleted by hand in the same commit, proven by tokdiff functions against the formatted job result (verify of the parent against that commit fails proof 2 because of it). M24 therefore has no goto bb_exit1 and no label left to remove. 4 branches are left in legacy_update_event: pocketdimension, room2servers, room035 and room2sl. The lane of M21-M25 was merged into main in 466c8e2.

**Changes.** Extract the event blocks 173 (about 1.1k lines), alarm and room2tunnel (about 830 lines) into their own files. The `goto bb_exit1` sites in these blocks become StopAll.

**Keeps.** As M21.

**Accept.** As M21. The intro scenario covers 173 and alarm.

## M24 Events: the remaining blocks; remove the chain

*Size: L (about 1.75k lines extracted plus about 1.4k moved). Risk: Medium. Depends on: M23.*

**Status:** done (fd9c948 the scenario events_pocket_gates, 998645d the empty handler files, 77d2794, 8fc9fb1, 2e94fce and d82337a the pocketdimension, room2servers, room035 and room2sl jobs, bd6352c the deletion of legacy_update_event, fe7cea7 the move of UpdateDimension1499 and UpdateEndings, then this line). Decided on the way: each of the four events has a file of its own, as in M23: content/events/pocketdimension.cpp, room2servers.cpp, room035.cpp and room2sl.cpp, with a static registerUpdates and content::registerEventsPocketdimension, registerEventsRoom2servers, registerEventsRoom035 and registerEventsRoom2sl (declared in events.h, called by content::registerEvents after registerEventsRoom2tunnel); the handlers are updatePocketdimension, updateRoom2servers, updateRoom035 and updateRoom2sl. The jobs (tools/refactor/jobs/M24) are the M23 ones with another branch and file and have no subst.drop: the three unreachable "return;" of pocketdimension were gone since the M21 split, and survey showed no unreachable statement. After the last job legacy_update_event held only its bindings and an empty chain; it was deleted by hand with the else branch in UpdateEvents, whose flow now starts as EventFlow::Next (a name with no update hook, gatea or roompj, does nothing, as before), proven by tokdiff functions. regress.py CHAINS lists only the registration functions of the ten handler files for event and event_inroom. UpdateDimension1499 and UpdateEndings moved unchanged to content/events/dimension1499.cpp and endings.cpp (tokdiff moves); their declarations stay in event/event.h, and the two files include game.h only, since they register nothing. event/update_events.cpp holds UpdateEvents alone. The scenario events_pocket_gates (seed path1) runs the pocket dimension (six random exits from its starting room) and both gates (UpdateEndings), each gate in a game of its own; at Gate B the MTF must spawn before the gate sets itself up (MTF that spawned afterwards crashed the game until UpdateMTF stopped spawning them while SCP-173 is gone). It raised event_inroom from 67 to 68 of 74 keys; room2servers, room035 and room2sl ran in their rooms in play already. UpdateDimension1499 runs in no scenario (the dimension needs SCP-1499 worn) and is proven by token identity only. The lane of M21-M25 was merged into main in 466c8e2.

**Changes.** Extract pocketdimension, room035, room2servers and room2sl (about 1.75k lines). Delete legacy_update_event(), whose last remaining sites are among the 5 `goto bb_exit1` and the three unreachable `return;` (dropped). Move UpdateDimension1499 and UpdateEndings to content/events/dimension1499.cpp and endings.cpp (moves only); they are still called from the same points of the frame. Add pocket dimension and gate scenarios first, where they can be reached.

**Keeps.** As M21; moves for 1499 and the endings.

**Accept.** extract.py and tokdiff reports clean; standard gate.

## M25 Event lifecycle hooks and spawn rules

*Size: M (about 1k lines). Risk: Low-medium. Depends on: M24.*

**Status:** done (a8883b3 the scenario events_quickload, 7f6c86a the hooks and the empty handler files, 93cac8b the QuickLoadEvents job, 4a209fc the InitNewGame job, 07daf52 the move of InitEvents, then this line). Decided on the way: EventType has update, quickLoad and onNewGame, and no afterLoad: of the per-name blocks of LoadGame (room2sl, dimension1499, room860, room205, room106) and LoadGameQuick (alarm, room860) only room860 is in both, and its two blocks differ (LoadGame clears EventStr, LoadGameQuick shows the forest), so all seven stay in place and nothing would set or call an afterLoad hook. quickLoad takes a third parameter, QuickLoadScratch &s (content/events/events.h): extract.py hands the handlers a scratch object, and the four locals the branches use (n, i, x, z) are its members (mode "own"; M32 can make them handler locals, since one branch runs per call). The eight quick-load handlers (quickLoadRoom2sl ... quickLoadDimension1499) are in content/events/quick_load.cpp and the three presets (onNewGameRoom2nuke, onNewGameRoom106, onNewGameRoom2sl) in content/events/new_game.cpp, one job each (tools/refactor/jobs/M25), with a static registration function that adds the hook to the entry of the update handler with content::set; content::registerEventsQuickLoad and registerEventsNewGame are called by content::registerEvents after the update files. QuickLoadEvents and InitNewGame each look the hook up with one if; QuickLoadEvents keeps its unused locals and binding lines as extract.py left them. regress.py CHAINS reads the kind quickload from registerQuickLoads. InitEvents stays in event/event_system.cpp, called by InitNewGame as before, and calls content::baseSpawnRules() (content/events/spawn_rules.cpp, the old body unchanged, proven by tokdiff) followed by a comment that marks where mod spawn rules will run. The scenario events_quickload (seed path1) quick-loads room3storage and room049 on their lower levels and room860 in its forest, then saves there and loads from the pause menu (LoadGameQuick); it raised quickload from 5 to 8 of 8 keys and npc and npc_create from 17 to 19 of 21 (SCP-939, SCP-860-2). The lane of M21-M25 was merged into main in 466c8e2.

**Changes.** - The per-name blocks of QuickLoadEvents become EventType::quickLoad. The dispatcher keeps the quick-load cursor, the percentage logic and CatchErrors.
- The per-name blocks in LoadGame and LoadGameQuick become afterLoad, but only where both loaders' blocks are token-identical for a name. Otherwise they stay in place.
- The per-name presets in InitNewGame become onNewGame.
- InitEvents moves verbatim to content/events/spawn_rules.cpp as baseSpawnRules(), followed by an empty point where mod rules will run.
First commit: a quick-load scenario (load from the pause menu) in rooms that have quick-load code, where they can be reached.

**Keeps.** Each of these loops walks the events in list order and matches at most one name per event, so dispatching per event is equivalent. InitEvents is unchanged code, so its Rand order is kept.

**Accept.** extract.py report clean; standard gate, including the load scenarios and seeds.

## M26 Room fill hooks, part 1

*Size: L (about 2k lines). Risk: Medium-low. Depends on: M15 (independent of the NPC and event steps).*

**Status:** done (0d360a9 the room registry, RoomType, FillScratch and the four handler files with registerRooms in content/rooms/register.cpp; then one extract.py job per handler file, in tools/refactor/jobs/M26: fdc0aa9 rooms_ez, 0c581dc rooms_lcz, 81ee938 rooms_hcz, and rooms_special with this line). The first half is the first 38 of the 75 blocks in chain order (room860 to testroom, about 1.8k lines). Handlers are static, so each file is a batch of its own: the first (Entrance Zone) put the lookup at the top of the chain, in room860's place, and gave FillScratch (mode own) all 35 locals that any branch uses; the other three have replacement_placed and add no member. A room goes to the file of the zone CreateMap places it in, which for room860 (no zone in rooms.ini) and room079 (zone1=3) is not the one rooms.ini names; rooms_special.cpp has gatea and the two checkpoints. RoomType::fill takes `bbRef<Room> &`, because Ref is core::Ref and game code is in the global namespace. The final break of each branch is dropped (subst.end is empty). The remaining 37 blocks are the legacy chain behind the lookup. Coverage: room 77 of 79 keys hit before and after; every moved room is filled by the scenarios, and the two keys no scenario fills (endroomc, room2test1074) are in the remaining half. The lane of M26-M27 was merged into main in b7de107.

**Changes.** Add RoomType and FillScratch, declared where FillRoom's locals were (world/fill_room.cpp:4-22). The first half of the FillRoom chain (75 blocks in total) becomes fill hooks in content/rooms/rooms_lcz.cpp, rooms_hcz.cpp, rooms_ez.cpp and rooms_special.cpp. A legacy chain covers the rest. world/fill_room.cpp keeps the prologue, the shared tail (lights, screens, waypoints, trigger boxes, emitters) and CatchErrors.

**Keeps.** Room names are unique keys, and a branch break becomes a return. Each body is verbatim, so Rand order and entity creation order are kept, and so is the map for every seed.

**Accept.** extract.py report clean. Coverage shows every room type of the batch filled, by the seeds scenario or a Map Creator map. Standard gate, including seeds.

## M27 Room fill hooks, part 2; remove the chain

*Size: L (about 2k lines). Risk: Medium-low. Depends on: M26.*

**Status:** done (one extract.py job per handler file, in tools/refactor/jobs/M27, each with replacement_placed and the settings of M26: 5d713ed rooms_ez 11 branches, 48fd38d rooms_lcz 15, afa1e5b rooms_hcz 4, 51c9bb9 rooms_special 7; then the removal of the empty chain with this line). The 37 blocks that M26 left go to the zone files by M26's rule (the zone CreateMap places the room in, or zone1 of rooms.ini for a room it picks by commonness; start is the first room1 of zone 1). rooms_special.cpp also gets the rooms of no one zone: endroom (zone1=1 and zone3=3), the room2tesla branch (all three zones), 173 (the intro, created outside the grid), pocketdimension, dimension1499, and endroomc and room2test1074, which Data/rooms.ini has no section for. A further key of a branch is an alias (content::alias, register.alias of the job): room3_3 of room2_3, room2gw_b of room2gw, room2tesla_lcz and room2tesla_hcz of room2tesla. The two nested one-branch chains on room2gw_b and room2gw are inside fillRoom2gw. Now that all 75 blocks are fill hooks, FillRoom runs the lookup as a plain if, without the do-while(0) and its break, and then the shared tail; CHAINS in tools/regress.py finds the room keys in the four registerFills functions only. The named constants for shared object slots were not added. Coverage: room 77 of 79 keys hit before and after; endroomc and room2test1074 cannot be reached by any scenario or map (no room template has their names), so their move is proven by token identity only. The lane of M26-M27 was merged into main in b7de107.

**Changes.** Extract the rest of FillRoom and delete the legacy chain. Where a room's fill and its event share object slots, add named constants in content/rooms/<room>.h, but only where the code is touched anyway.

**Keeps.** As M26.

**Accept.** As M26.

## M28 Item templates from Data/items.ini

*Size: M (about 700 lines plus the data file). Risk: Medium-low. Depends on: M15.*

**Status:** done (3ecef8a for Data/items.ini, parseItemTemplates and the golden test, cb8f6bc for the switch; merged into main in 3224267). There are 131 calls: the 133 counted two that are commented out, which stay in the file as `;` comments. No two calls share name and tempname. Besides sound, a section has `color` (the EntityColor of SCP-500-01, Upgraded pill and Pill). A key is written only where the call passed a value other than the default, so the `""`/`0` placeholders are gone. RoomScale, the scale of Metal Panel and SCP-148 Ingot, is written as 0.00390625 (the same bits; it is set once at startup). `it->img = BurntNote` after Burnt Note was dropped: BurntNote is never assigned, so it wrote 0 over 0. The reader is `parseItemTemplates(text, error)` into `ItemTemplateSpec` (item/item.h); a malformed line is a RuntimeError.

**Changes.** A one-off script generates Data/items.ini from InitItemTemplates: 133 CreateItemTemplate calls plus the assignments that follow them, such as it->sound. Each template becomes one section `[<name>|<tempname>]`, in the original order. item/item_templates.cpp reads the file, parses floats with std::from_chars into float, and calls CreateItemTemplate in file order with identical arguments, followed by the unchanged post-processing code. game_tests: a golden table of the original argument lists, created before InitItemTemplates is deleted, compared field by field, with floats compared through std::bit_cast.

**Keeps.** The same call sequence with the same values keeps the asset load order, the CreateItem lookup (the last matching template wins, item/item_system.cpp:23-36), the SCP-1162 pool and the order of found flags in saves.

**Accept.** The golden test passes. Standard gate; the play scenario spawns every template.

## M29 Item use registry

*Size: L (about 1.5k lines). Risk: Medium. Depends on: M28.*

**Status:** done (ce6f5ac the `items_use` scenario, 28d28da the registry and the empty handler files, then one extract.py job per handler file, in tools/refactor/jobs/M29: 40703d7 wearables, which also put in the lookup, b1973a1 medical, 05163b1 documents, 7f755da radio, 08a8e5f navigator, and the SCP items in the commit that records this line). ItemKind has only `use` so far; its `core::Ref<Item> &item` is SelectedItem, which the bodies keep using by its global name. Every tempname is an entry of its own (content::add, no alias), so that M30 can set further members per tempname with content::set. The lookup calls `use` only where the entry has one; any other tempname takes the final else, which stays in DrawGUI. The "battery" branch (only a comment) is in use_radio.cpp; "ring", "key", "coin" and "cigarette" are in use_scp.cpp. Coverage: "item: 12 of 63 keys hit" before, 33 of 63 with `items_use`, 33 of 60 once CHAINS reads only the registration functions (18vbat, bat and misc belong to other chains of DrawGUI), and 34 of 60 with the `items_420s` scenario of a later repair commit, which smokes the joint ("420s") with SCP-714 on, so that it only shows a message (without the ring it kills even in godmode). Not reachable: "1123" (PickItem returns before the item enters the inventory, so no scenario can select it and reach its branch or its EndHud return), the EndHud return of "scp1499" (it needs a hazmat suit on, which blocks selecting an item), and "ring", "battery", "keyomni" and "navigator", which no template has. The lane of M29-M31 was merged into main in 21f7a0c.

**Changes.** Add the ItemKind registry keyed by tempname. The selected-item chain of DrawGUI (ui/hud.cpp:1097-2569) becomes use hooks in content/items/use_*.cpp: wearables, medical, documents, radio, navigator and SCP items. A branch that lists several tempnames registers under each; the tool checks that every tempname appears in exactly one branch. The final else stays in the dispatcher. The early returns (SCP-1123, SCP-1499) become UseResult::EndHud. HudScratch holds DrawGUI's locals. First commit: a scenario that selects and uses every usable kind (spawnitem).

**Keeps.** Called from the same point of DrawGUI, with verbatim bodies, so Rand and draw order are unchanged.

**Accept.** extract.py report clean; coverage shows every kind used; standard gate.

## M30 Item combining, worn markers, pick/drop/remove hooks

*Size: L (about 1.2k lines). Risk: Medium. Depends on: M29.*

**Status:** done (bee17f7 the `items_combine` and `items_wear` scenarios, 5259d69 the hooks, the rules and the empty handler files, 2ce0f9b the worn frames, then one extract.py job per chain, in tools/refactor/jobs/M30: 87ab148 drop (its message is only its subject line, by mistake; the empty commit 6b4e875 carries the full one), 79e81fb remove, 47d19fa pick and 163a1e4 the combining). The worn frames are a hand move: the hook is a bool, so each body `if (COND) Rect(...);` became a handler `return COND;` and the Rect stays in DrawGUI behind the lookup; tools/refactor/jobs/M30/worn_check.py proves it token for token. The handlers of isWorn, onPick, onDrop and onRemove are in src/content/items/inventory.cpp, set per tempname with content::set; onPick returns PickResult { Next, Leave, EndPick } and takes a PickScratch (e, z, canpickitem), because its branches break out of the slot loop or return from PickItem; onRemove gets the removed item. The combining rules are in src/content/items/combine.cpp: the outer conditions are pure tempname lists of the held item, so extract.py moved the three branches and wrote one rule per tempname in chain order (heldIs), not one per branch with its `||` condition; first match is the same. apply takes a CombineScratch (c, ri, added, b, b2, MouseSlot), not HudScratch, whose object stands in another block of DrawGUI. Not reached by any scenario: the remove hooks, the hazmat suit drop hook and the two-hazmat-suit pick, the light flash of SCP-1123, and the full clipboard and wallet. The lane of M29-M31 was merged into main in 21f7a0c.

**Changes.** - Drag-to-combine in the inventory (around ui/hud.cpp:885-1083) becomes OrderedRules<CombineRule> in content/items/combine.cpp. The outer conditions are copied verbatim, in chain order, as predicates; the nested target checks stay inside apply.
- The worn-frame chain (around ui/hud.cpp:783-821) becomes ItemKind::isWorn.
- The tempname cases of PickItem, DropItem and RemoveItem become onPick, onDrop and onRemove.
First commit: a combine-matrix scenario (each battery or document onto each device, wallet and clipboard) and picking up and dropping wearables.

**Keeps.** First match in chain order; verbatim bodies called from the same points.

**Accept.** extract.py report clean; standard gate.

## M31 SCP-914 recipe registry

*Size: M (about 900 lines). Risk: Medium-low. Depends on: M28.*

**Status:** done (a0aab6d the `items_914_rough` and `items_914_fine` scenarios, 61121fa the registries and the empty handler file, then one extract.py job per chain, in tools/refactor/jobs/M31: 23d33c3 the chain on the name, and the tempname chain in the commit that records this line). The handlers are in src/content/items/recipes914.cpp: 22 refine handlers under 43 names in `refineByName` and the cup and the paper in `refineByKind`, each name or tempname an entry of its own (content::add, no alias). refine is `core::Ref<Item>(core::Ref<Item> &item, const std::string &setting, float x, float y, float z, Game &g, Refine914Scratch &s)`, as ARCHITECTURE.md 7.8 has it; each body ends in the appended `return it2;`, and Use914 assigns the result to it2. Refine914Scratch is in mode refs (d, n, i, CurrAchvAmount, it, it3, it2 stay declared in Use914). Use914 keeps RefinedItems++, the coverage line, the default (the item left at the output) and the collision type of the result. The scenario is split by setting because the console types a character a frame: `items_914_rough` runs 1:1, coarse and rough, `items_914_fine` fine and very fine, each with one item of all 52 templates whose name has a recipe, the cup, a document and the origami (the default). Coverage: "914: 1 of 43 keys hit" before, 41 of 43 with the scenarios; not reachable: "Key Card" and "Cowbell", which no template has. The coverage counts names only, so the cup and the paper are checked by the frames of the scenarios, not by a count. The lane of M29-M31 was merged into main in 21f7a0c.

**Changes.** Use914 becomes content/items/recipes914.cpp. The name branches go into refineByName; a branch with several names registers under each. The tempname branches inside the else (cup, paper) go into refineByKind. The final else becomes the default in item/scp914.cpp. Each body gets `return it2;` appended; Use914 has no early returns. The prologue (RefinedItems++) and the epilogue stay. First commit: a 914-matrix scenario that puts every template through all 5 settings, split by setting if it runs too long.

**Keeps.** The lookup order equals the chain order, and the bodies are verbatim.

**Accept.** extract.py report clean; coverage shows every recipe key hit; standard gate.

## M32 Make provably private scratch locals real locals

*Size: L in total (about 2k lines), M per commit. Risk: Low-medium. Depends on: M15, M20, M25, M27, M30, M31.*

**Status:** done, in two parts. M32a, the analysis and the loop dispatchers: 02dfd1d `extract.py analyse ROOT FILE FUNCTION STRUCT [--write]` (the rule of ARCHITECTURE.md 7.3 for loop dispatchers, mode "own" only; the report also names, from a flow pass that serves only the report, the handlers that may read the value they are given; --write turns the binding lines of the private members into handler locals and deletes the members; t_analyse in test_extract.py), fc3007e EventScratch (0 of 61 members private: each is bound by at least one update handler that does not write it first at its top level), and d709303 NpcScratch (RN became a local of updateScp372; 29 kept, each for the same reason). Every kept member has a one-line comment naming who reads the value it carries in; the real carry-overs are marked `// BUG?:` (EventScratch x, y and z, read by update173 on the first frame of the intro; oldSeed, which the branch of updateRoom2tunnel for a loaded grid passes to SeedRnd unset; lastX and firstY, never reset by updateRoom2tunnel, whose failure test misses a generation in which no cell qualifies; NpcScratch pvt, read by updateGuard in state 4; SoundVol, read by updateScp173 when HideDistance is above 18.75). M32b, the single-branch dispatchers and mode "refs": 87d2a4d extends analyse (a dispatcher that runs one handler per scratch object, decided from its text, makes every member private that it does not mention itself; mode "refs" also keeps a local whose declaration cannot move into the handlers; a struct that ends up empty goes with its scratch object, its argument and the parameter of its hook type and handlers; t_analyse_single), then one commit per dispatcher: 31f3ddc FillScratch (34 of 35 private; i kept, FillRoom's tail uses it), 449f12d NpcCreateScratch (6 of 6: the struct and the parameter of NpcType::create are gone), d4349ec QuickLoadScratch (4 of 4: gone, with the parameter of EventType::quickLoad), b93cac4 Refine914Scratch (6 of 7; it2, the result, kept), b974fe8 HudScratch (11 of 22; the 11 kept are locals the rest of DrawGUI uses too), efb9060 CombineScratch (5 of 6; MouseSlot kept), c4a6912 PickScratch (3 of 3: gone, with the parameter of ItemKind::onPick; its call in PickItem's slot loop runs once, because the block around it ends in break) and 3cbe24a ConsoleScratch (17 of 18; StrTemp kept). No new carry-over was found: each kept member of M32b says "carried value read by" whom. The textual rule is stricter than 7.3 on one point: a member that the dispatcher mentions at all is kept, even if the prologue only reads it or the tail writes it first (FillScratch i). Merged into main in 8fe7852, after the app lane (M35); the mods lane, merged after it, had written the create hook of mod NPC types against NpcCreateScratch, and 1418b35 gives it the new signature.

**Changes.** extract.py gets an analysis mode for the per-variable textual rule of ARCHITECTURE.md 7.3. Run it on each dispatcher: events, NPCs, room fills, item use, combine, 914 and console, one commit per dispatcher. A private local becomes a handler local with the same initial value. Every remaining scratch member gets a comment naming who reads the value it carries. A scratch parameter that ends up empty is removed from the hook type. A carry-over that looks unintended gets `// BUG?:` and goes on the list for the bug track.

**Keeps.** A local becomes private only when no read can see a value written by another branch or a previous iteration. The rule is textual and conservative, and it also covers class-type locals.

**Accept.** The analysis report goes in each commit message. Standard gate per commit.

## M33 Save structure

*Size: L (about 2.5k lines). Risk: Medium. Depends on: M25, M30.*

**Status:** done (2a313f2 the `save_roundtrip` scenario, 8638a94 SaveWriter and SaveReader with testSaveIo, f280c65 the sections of SaveGame, d30abb7 the shared readers of the loaders, and the round-trip notes corrected in the commit after it). save/save_io.h wraps the stream in SaveWriter and SaveReader, with overloads of WriteInt, WriteFloat, WriteByte, WriteString and their Read counterparts that call the engine commands, so the translated code keeps its tokens; testSaveIo compares their bytes with the engine calls. SaveGame calls 15 static sections in its old order (player, difficulty, status, progress, map, NPCs, MTF, rooms, doors, decals, events, items, inventory, templates, misc), with the markers 113, 632, 954, 1845 and 994 (100 after the console) left in SaveGame between them; status (the monitor timer, sanity, the worn gear, the positions of SCP-1499 and its room) and progress (SuperMan, the lights, the seed, the remote doors, the transmission, Contained106, the achievements, RefinedItems) are sections the plan did not list, and "inventory" is the second inventories. LoadGame and LoadGameQuick share 14 readers, each a region the two loaders have token for token (player, difficulty, status, progress, map grid, NPC targets, MTF, the rooms header, the room of SCP-1499, decals, templates, door rooms, misc, the collider teleport); the rest, the marker checks included, stays in each loader. tools/refactor/jobs/M33/split_check.py proves each split: a target with its helpers inlined equals the old target token for token, and the locals a helper declares are copies of the target's that are written before they are read, in the helper and in the target after it, or that the target leaves untouched before the region. The round trip of v1.3.11 is not byte-identical, and nothing was changed for it: the scenario saves, loads, saves, loads, quick-loads and saves (S1, S2, S3, all 42405 bytes); each load raises the head 0.05 and the alarm event's EventState3 by one, timers and NPC animations go on in the frames between, NPC angles come back as their equivalents (-0 for 0, -180 for 180), a door's x and z and an item's yaw differ in the last bits, floor decals (pitch 90) lose their turn in the floor plane on every load, by up to 180 degrees (at pitch 90 the matrix holds only a combination of yaw and roll, and EntityYaw and EntityRoll compute them from rounding residues), and door175 gets none of its saved state at the first load: its frame reads back at z 103.99999 instead of 104, LoadGame finds a door by an exact comparison of the frame's position, and so its panels stay at the frame's centre instead of 1/32 to each side; the scenario's comment lists the fields. The scenario itself gives identical bytes on every run. Merged into main with M37-M40 (the mods lane) in c6a24c6, after M35 and M32; the conflict in Use914 kept M32's `Refine914Scratch s{it2}` and M39's findRecipe lookups.

**Changes.** - save/save_io.h: SaveWriter and SaveReader, encoding exactly like WriteInt, WriteFloat, WriteByte and WriteString.
- SaveGame splits into section functions (player, difficulty, map, NPCs, MTF, rooms, doors, decals, events, items, inventory, templates, misc), called in today's order with the markers 113, 632, 954, 1845 and 994.
- LoadGame and LoadGameQuick: regions that tokdiff proves token-identical become shared reader functions; differing regions stay in each loader.
- game_tests for the encoders.
- A scenario that saves, loads and saves again.

**Keeps.** The same writes, in the same order, with the same encodings.

**Accept.** Saves are byte-identical in every scenario, and the round-trip scenario gives identical bytes. Standard gate.

## M34 Options

*Size: M (about 800 lines). Risk: Low. Depends on: M14.*

**Status:** done (602462d, merged into main in 1c05eb6 after M15 part 1 and M16, with no conflict). Options::load holds the 43 options.ini reads of bbMain, verbatim and in their order, and bbMain calls it where the first of them stood. The reads were spread over bbMain, between the launcher, the window set-up and the first loading screens, so they now run earlier than they did; this is safe because GetINI fills its cache at the first read, which is still the first, and never refreshes it, and because no code in between names a variable they assign before its old read. The statements that derive values from them (EnableSFXRelease_Prev, TextureFloat, CurrFrameLimit, StoredCameraFogFar, PrevMusicVolume, PrevSFXVolume) stay in bbMain. Options::save holds the body of SaveOptionsINI, which stays as a one-line forwarder for its three callers. The later re-reads (LoadEntities, map generation, launcher, menus, AA text, achievements) are unchanged and got no helpers. The key binds were members of Options already since M14, so nothing moved for them.

**Changes.** Options::load takes over the options.ini reads at startup, with the same keys, defaults and order. Options::save takes over SaveOptionsINI, with the same key order. Later re-reads, such as brightness and fog in LoadEntities and the map size during map generation, stay at their own moments and read through Options helpers. Key binds move into Options.

**Keeps.** The same GetINI calls, in the same order, at the same moments. The INI cache is the only state involved.

**Accept.** options.ini as written by the game is byte-identical (regress compares it). Standard gate.

## M35 App and the frame stages

*Size: M (about 1.2k lines). Risk: Low. Depends on: M34, M25.*

**Status:** done (86afdd0 renames NullGame, InitNewGame and InitLoadGame to resetSession, startNewGame and startLoadedGame, literally: the strings passed to CatchErrors keep the old names, because they reach error_log_N.txt and the screen; the split in the commit that records this line). bbMain (app/app.cpp) calls `App::init(game())`, then `App::frame(game())` in its endless loop, followed by the unreachable `CreditsTimer = 0.0f;` as before. App (app/app.h) is a struct with the two static functions. App::init holds the start-up statements in their order. App::frame calls beginFrame (Cls, the clock and FPSfactor, the frame limit, the FPS counter, the mouse buttons), then UpdateMusic and AutoReleaseSounds as before, then mainMenuFrame or gameFrame, then endFrame (borderless scaling, gamma, CatchErrors, Flip). gameFrame calls updateAmbience, updateGameplay (everything that runs while nothing is open), renderScene (infinite stamina, UpdateWorld, RenderWorld2, blur), updatePlayerStatus, handleGameKeys (inventory, save and console keys) and drawGameHud. The stages are static functions of app/app.cpp; updatePlayerStatus is in player/status.cpp (declared in player/player.h) and holds the blink, sanity and status block together with the light flash that followed it. The locals of bbMain went to the stage that uses them; `e` and `RN`, which two stages use and each assigns before it reads them, are locals of gameFrame passed by reference, and `i` is a local of App::init and of updateAmbience. Every stage takes `Game &g` for the later steps and does not use it yet. Proven by a scratch script on tokdiff.lex: with every stage call expanded to its body, bbMain has the 5901 tokens of the old one. Merged into main in 0fe35a2, the first lane of phase E; the line that the mods lane added to NullGame is in resetSession after the merge c6a24c6, and 1418b35 renames NullGame in that lane's comment in mod/mod_manager.h.

**Changes.** bbMain becomes App::init (the remaining top-level statements, in the same order) plus a loop calling App::frame. The frame is split into named stage functions in today's order (ARCHITECTURE.md 9). The blink, sanity and status block of the main loop moves to player/status.cpp, called at the same point. NullGame is renamed resetSession (a literal rename) in app/session.cpp. InitNewGame and InitLoadGame become startNewGame and startLoadedGame.

**Keeps.** Extract-method only: the same calls in the same order.

**Accept.** tokdiff: the concatenated stage bodies equal the old loop body, apart from the call lines. Standard gate.

## M36 Mod manager, load order and the engine order setter

*Size: M (about 600 lines). Risk: Low-medium. Depends on: M35.*

**Status:** done (d4ec364 adds the `mods` segment at the end of the console scenario; 8dc7ef9 the manager, the setter and the command; 485a394 re-records the console scenario), before M35, in a lane of its own, merged into main in 34111b2 after M28, with one conflict: both lanes registered a test in tests/game/main.cpp, and testModManager stays last because it leaves the process-global mod order set. src/game/mod/mod_manager.h documents the formats: mod.ini `[mod]` name, version and `requires` (ids separated by commas); load_order.txt with `-id`, blank lines and `;` comments. Ids compare case-insensitively and the alphabetical order uses _stricmp, as the engine's scan. `scanMods(root)` returns a `ModList` (the active mods in priority order, the disabled ones with their reasons, and the log lines); `startMods(Game &)`, called first thing in bbMain, scans "mods", stores the list in `Game::mods`, calls `bbSetModOrder` and writes each log line to DebugLog and to the console. A requirement cycle disables every mod in it, a missing or disabled requirement disables the mod transitively, an unknown id in load_order.txt is ignored with a log line, and a required mod of higher priority than its user gives a warning. Both the manager and the engine's per-call scan skip directories whose names start with a dot. The `mods` command prints "No mods are installed." when there are none; help pages 1-3 are unchanged.

**Changes.** mod/mod_manager.cpp:
- scans mods/<id>/ and reads mod.ini ([mod] name, version, requires);
- reads mods/load_order.txt: priority order, first wins; `-id` disables; unlisted mods follow the listed ones alphabetically; without the file, everything is alphabetical, as today;
- checks requirements: a missing or disabled requirement disables the mod, with a log and console message;
- adds the `mods` console command.
Engine, engine/api/bbpath.cpp: `void bbSetModOrder(const std::vector<std::string> &)`. Once it has been called, bbResolvePath uses that list instead of scanning mods/ on every call. Until then the behaviour is today's: audio_test.cpp:417, canvas_test.cpp:268, engine_smoke.cpp:101-397 and link_check.cpp:346 create mods/ while running and need the per-call scan. Directories starting with a dot are skipped. App::init calls the setter first thing, before options.ini is read.

**Keeps.** With no mods directory, the list is empty and lookups are as today. With mods but no load_order.txt, the order is alphabetical and the first match wins, as today.

**Accept.** game_tests (temporary directories) cover order, disabling and requirements. The engine tests are unchanged and pass. Standard gate, without mods.

## M37 Merged data files and the save sidecar

*Size: L (about 1.2k lines). Risk: Medium. Depends on: M36, M33.*

**Status:** done (88235d8 the merged data files, 6cb846a the sidecar of saves, then two corrections: ece1bc7 skips a file in a mod's Data or a folder in mods whose name the ANSI code page cannot spell, with a log line, instead of ending the game, and the commit that records this status disables a mod whose folder name starts with [ or holds =, which the sidecar's `<id>=<version>` lines cannot hold). mod/mod_manager.h documents the merge: startMods writes mods/.merged/Data/<file> for each Data/*.ini that an active mod ships and puts .merged first in the order it gives the engine; when no active mod ships one, mods/.merged is neither written nor used, and when one does, it is cleared and rebuilt. Sections and keys are found as GetINIString finds them: a section starts only at a line that starts with [ and is named by Lower(Mid(line, 2, Len - 2)), so "[room1] " is another name and " [room1]" belongs to the section above; a key is Lower(Trim(<text before =>)), so ";speed" is a key of its own; the first section of a name and its first line of a key are the ones changed. A changed line keeps the base's text up to its = and takes the mod's text after it, a key the section lacks goes after its last line that is not blank, `remove = 1` deletes every section of the name, a new section is appended as the mod wrote it, and lines without =, keys that start with ; and lines before the first section are not applied. The sidecar, Saves/<name>/mods.ini (format in save/save.h), holds [mods] with `<id>=<version>` per active mod and `[mod:<id>]` with the pairs of the mod's ModSaveHooks (Registries::saveHooks, key = mod id), which loadSidecar gives back at the end of LoadGame and LoadGameQuick. Without mods SaveGame writes no sidecar and deletes one that an older save of the same name left. A save whose mods are not all active shows "Missing mods: <ids>" where the load menu shows its version, and the menu greys out its Load button as for a save of another version; main_menu.cpp is unchanged. The NPC kind byte map and the mod achievements of the sidecar are left to M39, which adds them. The menu's Delete and a death with permadeath (Kill) removed save.txt and then the folder, so the folder of a deleted save with mods stayed, with its mods.ini, and the save was no longer listed, until 99c19d7 (Delete) and the fix after it (Kill) deleted mods.ini first. Merged into main in c6a24c6.

**Changes.** mod/data_merge.cpp: for every Data/*.ini that an enabled mod ships, write a merged copy to mods/.merged/Data/<file>:
- the base text is kept line for line;
- mods are applied lowest priority first: an existing section has only the given keys replaced in place, `remove = 1` drops the section, new sections are appended;
- section and key matching mirrors GetINIString (case, whitespace, comments), and tests check it;
- the overlay order puts .merged first.
save/sidecar.cpp: Saves/<name>/mods.ini is written only when mods are active. It holds the mod list with versions, the NPC kind byte map (mod kinds get bytes 128-254 in registration order), mod achievements, and per-mod key/values through Hooks::onSave and onLoad. A save whose mods are not all active is refused, with a message listing them. A vanilla save loads with mods.

**Keeps.** Without mods nothing runs: no merged directory, no sidecar, and base saves are byte-identical.

**Accept.** game_tests: the merge rules (patch, remove, append, priority), GetINIString results on merged files, and a sidecar round trip. Standard gate.

## M38 Data-driven rooms and events for mods

*Size: M (about 700 lines). Risk: Medium-low. Depends on: M37, M25, M27.*

**Status:** done (79688b5 the fill entries of rooms.ini, 88a1fa5 the spawn rules of events.ini, and `help mods` in the commit that records this status). mod/mod_manager.h documents the formats and mod/mod_data.cpp reads them from the merged data files, and only while a mod is active, so without mods nothing of it runs; the base Data/rooms.ini and Data/events.ini have none of the keys, which testModData checks. Sections and keys are read as GetINIString reads them (iniSections, data_merge.cpp: the first section of a name, the first line of a key, values trimmed). Fill entries: `item<n> = name|tempname|x|y|z`, `door<n> = x|y|z|angle[|open[|big[|keycard[|code]]]]` (open 0 or 1, big 0 to 3) and `npc<n> = kind|x|y|z` (kind = an NpcType key), fields trimmed, floats by std::from_chars and finite, in room units, run in the order of their lines. FillRoom calls fillRoomFromData after the fill hook and before the shared tail; it creates the items and doors where the fill code does, at r->x + x * RoomScale, the items parented to the room and the doors given it, so the turn after FillRoom turns them. The NPCs are not created in FillRoom, unlike the plan: FillRoom runs before the room is turned and an NPC is not parented to its room, and LoadGame runs it again to rebuild the rooms of a save, which brings back its NPCs. spawnRoomNpcs creates them once every room is turned, at the end of InitEvents for a generated map and before the world dump of LoadMap for a custom one, at TFormPoint(x, y, z, r->obj, 0) as events place their NPCs. The entries are read once, at the first use; a malformed entry and one whose item template (CreateItem ends the game on an unknown one) or NPC type does not exist are skipped with a log line in the console. Spawn rules: a section of events.ini with `spawn = <room>` and `id` and `prob` as CreateEvent takes them; the event is the section's name and the room is put in lower case; spawnModEvents runs them in InitEvents right after baseSpawnRules, so on generated maps only, as the base rules, and skips a malformed rule, one whose event has no registered code and one whose room does not exist, with a log line. `help mods` is the help page of the command mods: what it does, then the commands that mods add, listed by ConsoleCommand::usage (a member appended for this; the base commands leave it empty), or "No mod adds console commands."; helpFromLines makes the help function of a mod command whose help is a list of lines. The fixtures are tests/data/mods/m38lab (Data/rooms.ini, Data/events.ini), which .gitignore now keeps tracking; game_tests has testModData and testModsHelp. Ad-hoc runs of save_roundtrip with a test mod placed the items, doors and NPCs at the same turned offsets in a room turned 270 degrees, kept them through two loads and a quick load without a second NPC, placed a spawn rule's event and logged every bad entry. Merged into main in c6a24c6.

**Changes.** - rooms.ini data fill entries for any room: `item<n> = name|tempname|x|y|z`, `door<n> = x|y|z|angle|...`, `npc<n> = kind|x|y|z`. Coordinates are in room units, transformed by the room's position and angle. They run after the code fill and before the shared tail.
- Data/events.ini spawn rules: a section with `spawn = <room>`, plus `id` and `prob` as CreateEvent takes them, creates the event after baseSpawnRules().
- The `help mods` console page. A mod command whose help is a list of lines gets a help function that prints them (ConsoleCommand::help is a function since M15).
Fixtures go in tests/data/mods.

**Keeps.** The base data files contain none of these keys, so the game without mods is unchanged.

**Accept.** game_tests per feature; standard gate, without mods.

## M39 Data-driven NPC types, 914 recipes and achievements for mods

*Size: M (about 800 lines). Risk: Medium-low. Depends on: M38, M31, M17, M16.*

**Status:** done (1a86743 the NPC types and the [npcs] part of the sidecar, d203697 the SCP-914 recipes, c612454 the achievements with their part of the sidecar, then two corrections: f23a45c lets one click of > turn one page of achievements, not two, as drawModAchievementPages now decides its > on the page from before the base buttons, and 0668d5c refuses in the save list a save whose mod NPC types are gone). mod/mod_manager.h documents the formats and mod/mod_data.cpp reads them from the merged data files, and only while a mod is active, so without mods nothing of it runs; the base Data files have none of the keys, which the tests check. NPC types: a section of NPCs.ini with a key `base` (an NpcType key that has a create hook, a base type or one of an earlier section) is added by registerModNpcTypes at the end of content::registerNpcs, as a copy of the base type with legacyId = the first free byte from 128 on (the first is max(128, highest + 1)), modKey = its key (a member appended to NpcType) and a create hook that runs the base create with NPCtype set to the base's byte, so the base hook counts and copies only its own kind, and then sets the type's byte, gives the mesh the `texture` (a file through the overlay, checked when the type is added), multiplies its scale by `scale` (read back from the entity's matrix, so it works on whatever scale the base set) and sets `speed` / 100 as the base types read speed. `consoleNames` (comma-separated; the key where left out, none where empty) are spawn names; a name with a space or one a type has already is skipped. The mesh is the base's: the AI uses the frames of its mesh. A type past byte 254, with a taken key or with a base that has no create hook is skipped with a log line. The sidecar has `[npcs]` with `<byte>=<key>` for each mod type, and npcKindMap gives LoadGame and LoadGameQuick the bytes the keys have now, so a save keeps its NPCs when the mods add types in another order. A save whose [npcs] names a key that no type has now is refused as missingMods refuses one: missingNpcTypes lists those keys, and the save list shows "Missing NPC types: <keys>" in red in place of the version and greys out its Load button; when mods are missing too, only "Missing mods: <ids>" is shown. SCP-914: Data/scp914.ini, a file only mods have; Use914 asks findRecipe, which asks modRecipe914 and then the registry, for the item's name and then for its tempname, so a data recipe replaces the base recipe of its key. The recipes are not put in the registries because their keys compare exactly and INI sections in any case; modRecipe914 reads the file at the first refinement and looks keys up in lower case. A step whose template or NPC type does not exist when it runs keeps the item with a log line (CreateItem ends the game on an unknown template). Achievements: a section [<modid>_<name>] of Data/achievementstrings.ini, for an active mod's id in any case, with string1, AchvDesc and image; bbInclude_Achievements registers them after the base ones with the indexes 37 on, their slots in AchvIMG, and skips one whose image does not load. GiveAchievement(std::string_view key) unlocks one in ModList::achievements (a base key gives the base achievement, an unknown key only logs), the sidecar's `[achievements]` holds `<key>=1` lines, loadSidecar (now given the Registries) restores the registered ones, NullGame (app/session.cpp, one line) empties the set, and drawModAchievementPages(page, x, y, achvXImg, separation, scale), called once in pause_menu.cpp with page = AchievementsMenu as it was before the base buttons ran (the local achievementsPage of DrawMenu), adds the menu pages after the four base pages. Everything that counts base achievements still uses kBaseAchievementCount (37): Achievements(), the save bytes, the end screen and the keycard odds of SCP-914. The fixtures are tests/data/mods/m39lab (Data/NPCs.ini, Data/scp914.ini, Data/achievementstrings.ini); game_tests has testModNpcTypes, testModRecipes914 and testModAchievements, and testSidecar checks both new sections. Ad-hoc runs with a test mod spawned the mod NPC types (a guard twice as big with the Class-D texture), kept their bytes through a load after a type was inserted before them, refined six items on 1:1 into a vest, a mod NPC, a decal and nothing, kept the two whose step named a missing template or type, and showed an unlocked mod achievement from a sidecar on page 5 of the menu. Merged into main in c6a24c6, after M32 and M35: 1418b35 gives the create hook of a mod NPC type the signature that M32 left, (n, g), and the line added to NullGame is in resetSession.

**Changes.** - NPCs.ini `base = <kind>` creates a mod NPC type that reuses the base kind's create and update hooks, with `texture`, `scale`, `speed` and `consoleNames` overrides. Mesh replacement is left to source mods, because the AI uses mesh-specific animation frames.
- Data/scp914.ini recipes: `[<item name>]` or `[kind:<tempname>]`, with rough, coarse, `1:1`, fine and `very fine` set to keep, remove, `decal <id> [size]`, `item <name>|<tempname>` or `npc <kind>`. A data recipe replaces the base entry for its key.
- Mod achievements: `[<modid>_<name>]` sections, `GiveAchievement(std::string_view)`, storage in the sidecar, and extra menu pages after the base ones.

**Keeps.** Without mods the game is unchanged. Everything that counts base achievements still uses 37.

**Accept.** game_tests per feature; standard gate, without mods.

## M40 Source mods, ModApi and the example mod

*Size: L (about 1k lines). Risk: Low-medium. Depends on: M39.*

**Status:** done (68642e4 the registration of source mods, 83329eb the example mod and the target scpcb_example, a81f1a8 the SETUP of regress.py, 5f24d12 the `mods_example` scenario, and the README's modding section in the commit that records this status). CMakeLists.txt appends the options SCPCB_SOURCE_MODS (OFF) and SCPCB_MODS_DIR (mods/) and scpcb_source_mods(<target> <mod folder>...), which adds the src/*.cpp of each folder to the target and generates <target>_mods_register.cpp with sourceMods(), the table of {id, &register_<id>} (the folder name, which must be a C++ identifier; a dot folder such as .merged is never one). scpcb gets the mods of SCPCB_MODS_DIR that have a src folder when the option is on and an empty table otherwise, game_tests an empty table, and scpcb_example (app/main.cpp, scpcb_game and tests/data/mods/example) is the only extra exe. registerSourceMods (mod/mod_manager.h, .cpp) calls the register function of each active mod in the table, lowest priority first, ids compared without regard to case; a disabled or uninstalled mod is not registered. Where the plan has the mod manager call the mods after registerBase, the call is the last line of content::registerBase, because bbMain belongs to the app lane (M35); it comes after the base content and the data content of mods (registerModNpcTypes at the end of registerNpcs), and there is no freeze yet. mod/mod_api.h includes game.h (Game, Registries, the Def types, core::Ref and core::each, ModSaveHooks) and defines ModContext {id, reg, log()}; log writes "<id>: <line>" to the debug log and in orange to the console, as there is no core/log.h, and the eng facade comes with M42. A taken key makes add() return nullptr and the mod logs it and goes on: a source mod is not disabled for it, as the registries cannot take back what it registered before (the data content of M39 skips with a log line too). The example mod has the document Example Note (items.ini), fill entries for room2scps (the note, an open door, the janitor), the spawn rule of the event example_lab, whose code in src/example.cpp shows a message and gives the achievement example_visitor the first time the player is in the room, the console command example_hello [name] with a usage and a help page, a 914 recipe for the note on every setting, the achievement and the NPC type example_janitor (base classd, the janitor's texture, scale 1.1). tools/regress.py has SETUP: name -> (an exe beside --exe, mod folders copied into the run directory's mods/), used by record, check and the frame re-runs, and it stops with a message when a needed exe is missing; the other scenarios run as before. The scenario is named `mods_example` (the lane's prefix), not `example_mod`: it types the mod's commands, visits room2scps, spawns the janitor, refines the note on 1:1 into a key card, saves (save.txt and the sidecar with [mods], [npcs] and [achievements]) and loads the save. game_tests has testSourceMods and testExampleMod (the example's data merged and parsed without a skipped entry). Merged into main in c6a24c6; the golden of mods_example was copied from the lane, and the whole check passed (24/24).

**Changes.** - CMake options SCPCB_SOURCE_MODS (default OFF) and SCPCB_MODS_DIR: compile <dir>/*/src/*.cpp into the game and generate mods_register.cpp with a table of {id, &register_<id>}. ModManager calls the enabled mods lowest priority first, after registerBase and before freeze.
- src/game/mod/mod_api.h: the one header a mod includes (Game, Registries, Ref and each, the log, the sidecar, the eng facade once it exists).
- tests/data/mods/example: a data item, a room with data fill entries and a code event, a console command, a 914 data recipe, an achievement and a `base =` NPC type.
- Target scpcb_example: the game with the example compiled in.
- regress.py: per-scenario exe and mods to copy into the run directory, and an `example_mod` scenario.
- Rewrite the README's modding section.

**Keeps.** With the option off the exe is unchanged, and vanilla scenarios are unaffected.

**Accept.** The example scenario is recorded and passes check. Standard gate for vanilla.

## M41 Range-for over object lists

*Size: L (about 2k lines over several commits). Risk: Low-medium. Depends on: M32.*

**Status:** done (5a15a0a tools/refactor/range_for.py, its check tools/refactor/jobs/M41/hunk_check.py and the ctest range_for_test; the loops of game/world in bcde1ae, game/save in 1414ef7, app, core, player and mod in e666869, ui, audio, npc, item and event in f0853b3, src/content in 9e58415; after the review four holes of the tool were closed, none of which changes a decision on the tree: 81bf62a keeps a loop whose variable a lambda assigns, b7210a0 gives up on case labels nested in a block of their switch, be59f2e treats a type the tool does not know (an alias, a template parameter, `struct Game &`) as any type, 4d0165a keeps a member call named like a hook when a member function of that name may be the callee instead). 290 of the 382 list loops are now `for (core::Ref<T> x : core::each<T>())` (written with the namespace, as game code outside core does), and 193 declarations that nothing mentioned any more are gone; a run of the tool over src now converts nothing. core::Each was checked against bblang.h first (the game/world commit says how): it calls bbFirst, tests, runs the body and calls bbAfter in the old order, and holds a Ref, so deleting the current object behaves as before. range_for.py converts only what it can prove from the tokens: x is a local Ref/bbRef of the same T declared in the function (or in the loop head: the three loops of mod_data.cpp), not a parameter, reference, static or Game member; the body has no goto and never assigns x, takes its address, binds a reference to it or passes it to a non-const reference parameter that may assign it; nothing else in the function aliases x; and a structured liveness pass (break and continue included) shows x is not read after the loop before it is assigned. Hooks that take Ref<T> & count only after every function or lambda that could be a handler is shown not to assign it: 74 handlers of EventType::update (the example mod's included) and 19 of NpcType::update, so UpdateEvents and UpdateNPCs are converted. The 92 kept loops: 76 whose variable is a reference to a scratch member, 3 whose variable is a parameter, 7 in load_game.cpp whose r is also passed to loadMtf, which assigns it, 2 in hud.cpp whose variable is bound into the HudScratch, and 4 where the variable may be read after the loop (commands.cpp, chunks1499.cpp and two in load_game.cpp). The C4101/C4189 check was done per group with a temporary pragma, but cl does not warn about an unused bbRef (a class with a destructor), so clang-tidy's bugprone-unused-local-non-trivial-variable checked the bbRef locals too: no outer declaration was left unused (the outer `n` of UpdateEndings in content/events/endings.cpp is now only assigned, by the two CreateNPC calls, whose stores were already dead before M41); what it reports beyond the older unused locals is the loop variable of counting loops such as `temp++` over every Room, which their bodies never used. Where a converted loop keeps an outer declaration that other code still uses (46 loops), the loop variable now shadows it (C4456, off by the blanket pragma until M50). Every commit passed the gate (regress.py check 24/24).

**Changes.** A tool converts `for (x = bbFirst<T>(); x != nullptr; x = bbAfter(x))` into `for (Ref<T> x : each<T>())`, but only where the body never assigns x and x is not read after the loop before being assigned again. Temporarily enabling C4101/C4189 confirms that the outer declaration became unused. Handlers that receive the loop variable keep working, because none assigns it. One commit per directory group.

**Keeps.** The traversal and deletion semantics are the same (the iterator holds a Ref, and ++ is bbAfter). Loop conditions are evaluated in the same order.

**Accept.** Standard gate per commit.

## M42 Typed engine handles: facade and fields

*Size: L (about 1.5k lines). Risk: Low-medium. Depends on: M35.*

**Status:** done (f455538 the facade: genapi.py writes eng/api.h from builtins.txt and the new tools/handle_kinds.txt, eng/handles.h and eng/scoped.h, and evalorder.py reads the facade as the engine; 7411b8a the Strict loaders and the members of Assets and Sfx, with tools/refactor/handle_fix.py and its ctest handle_fix_test; 8e47e56 Door, Room and RoomTemplate; fdd16db Item, ItemTemplate, Npc and Event, and the parent parameter of the Strict mesh loaders; 5a6369b the docs; after the review, 8e05989 the two relational comparisons with a number, and the docs in the commit that records this status). api.h has 256 wrappers, inline functions in namespace eng with the names, parameters and defaults of bbapi.h that pass .id on; besides the Create*, Load*, Copy* and *Pick commands, PlaySound has a typed result, which EndBreathCHN needs. ScopedPivot is there, as src has about 90 block-local create/free pairs, but has no user: those pivots are locals, and converting them is M43's (where the free stays at the same point). 139 members of Assets and Sfx and 46 fields of the seven Types are typed, decided by what the code stores in them; not typed are Font1-Font5 and ConsoleFont (AAFont handles; the launcher puts an engine font into Font1 first), ParticleEffect (DevilParticleSystem templates), the sound indexes, the flags and numbers, and Room AlarmRotor and AlarmRotorLight, which nothing uses. Not in the plan: the game functions whose results go into typed fields return the type too (PlaySound_Strict, LoadSound_Strict, PlaySound2, LoopSound2, LoadEventSound, CreateButton, LoadRMesh, LoadWorld, ResizeImage2), with each return wrapping the int it returned; their parameters and the Strict loaders' locals stay int for M43. handle_fix.py made the mechanical changes from the build log (199 "x = 0" to "x = {}", 145 creating calls with eng:: in front, 9 int arguments of such calls wrapped, 19 returns wrapped); by hand, 28 places store a value that is not typed or of another kind, with an explicit constructor: locals, fields of other Types and an untyped result (tempInt2, TempSound, texture, sf, em->Obj, sc->CameraObj, sc->obj, sc->ScrObj, GetSurface), two textures in Room::Objects of pocketdimension and the 11 stream handles in the channel fields of Npc and Event, the last two with a comment. Every other use compiled unchanged: a typed handle converts to int (until M43), and argument-dependent lookup picks the wrapper when an argument is typed. Two places compare a typed handle with a number by size, as the original does: `int(e->room->Objects[3]) > 0` (events_ez.cpp) and `int(n->Sound) > 0` (update.cpp), each with an explicit int and a comment (8e05989). A probe copy of src whose Handle also had a deleted operator float and an operator==(Handle, int), checked with cl /Zs on every TU of the build, found no other handle in a float, in arithmetic, in bbStr, in a relational comparison or compared with another kind. What M43 finds: 398 equality comparisons with an int on 393 lines (377 null tests h == 0 / h != 0, and 16 lines that compare a typed handle with an untyped one: ClosestButton, GrabbedEntity, PickedEntity(), EntityPick(), a local of mtf_unit.cpp), and the explicit constructors above. handle_fix.py reads the 'T' of a cl message as int, and MSVC names an element of a typed bbVec 'T' too, so a return it wraps may convert across kinds: check each wrapped return by hand when M43 reuses it. Outside the game, the "Blitz array index out of bounds (reported once)" line of bblang.h, on stdout only, is now reported once per element type. Re-running genapi gives no diff, evalorder passed before and after each commit, and every commit passed the gate (regress.py check 24/24).

**Changes.** tools/genapi.py, together with tools/handle_kinds.txt (parameter name to handle kind; the result kind of the Create*, Load*, Copy* and *Pick functions), generates src/game/eng/api.h: wrappers with the Blitz names in namespace eng that take typed handles and forward `.id`; overloads are found by argument-dependent lookup. Add eng/handles.h, and eng/scoped.h with ScopedPivot and similar, only for block-local create/free. Retype the handle fields of Door, Room, RoomTemplate, Item, ItemTemplate, Npc, Event, Assets and Sfx, and the game's Strict loaders. The compiler lists the creating calls that need `eng::`. StrictLoads handles become audio::SoundId.

**Keeps.** The same ints are passed to the same calls in the same order, and nothing is freed at a different moment.

**Accept.** Re-running genapi gives no diff. Standard gate.

## M43 Typed handles at call sites; remove the int conversion

*Size: L (5-7 commits of 1-3k lines). Risk: Low-medium. Depends on: M42.*

**Status:** pending.

**Changes.** One commit per directory: world; npc with content/npcs; event with content/events; item with content/items; ui; audio; app, player and save. Locals and parameters get typed handles. The last commit removes the implicit operator int and fixes what is left. Handles stored in floats or used in arithmetic get explicit, reviewed treatment.

**Keeps.** The wrappers forward the same values. RAII is used only where the free happens at the same point as before.

**Accept.** Standard gate per commit.

## M44 rewrite_uses.py; remove the Clock and Input aliases

*Size: M (about 300 lines of tool plus mechanical rewrites). Risk: Low. Depends on: M43.*

**Status:** pending.

**Changes.** tools/refactor/rewrite_uses.py:
1. marks the named declarations [[deprecated]];
2. builds with /diagnostics:column and collects the C4996 positions, de-duplicated across translation units;
3. rewrites every free mention of the name in the statement at each position to `g.<sub>.<member>`, inserting `Game &g = game();` at the top of the enclosing function when it has none;
4. reports for manual handling the cases it cannot rewrite: a local named g, namespace-scope lambdas, default arguments;
5. deletes the aliases.
cl reports C4996 once per statement and name, at the first mention, and not once per use (measured for M14: six uses in four statements gave four warnings, with columns). So a warning names a statement: the tool rewrites all free mentions of the name in it, or it repeats until no warning is left. If neither works, fall back to deleting the alias and looping over error positions (C1003 stops a translation unit after 100 errors). Apply it to the Clock and InputState aliases.

The rewrite changes the shape of every use, as M14 did, and cl orders unsequenced operands by their shape (ARCHITECTURE.md 6.3). So M14's preflight comes first, here and in each of M45-M48: `python tools/refactor/evalorder.py` must end with `EVALORDER: PASS` on the tree that is about to be rewritten. A hit is pinned with a temporary, in a commit of its own, before the rewrite.

**Keeps.** Only uses that the compiler attributes to the alias are rewritten. Locals that shadow a global are never touched. No statement has unsequenced operands whose effects meet, so the new shape of a use cannot change what its statement or one near it does.

**Accept.** evalorder.py passes before the rewrite. Standard gate.

## M45 Remove the Hud, Console, Menu and Save state aliases

*Size: L (about 3k lines). Risk: Low. Depends on: M44.*

**Status:** pending.

**Changes.** Run rewrite_uses.py on the Hud, ConsoleState, MenuState and SaveState aliases.

**Keeps.** As M44.

**Accept.** Standard gate.

## M46 Remove the Player aliases

*Size: L (about 4k lines). Risk: Low. Depends on: M45.*

**Status:** pending.

**Changes.** Run rewrite_uses.py on the Player aliases: Collider, Head, Camera, the stats, Wearing*, inventory and SelectedItem.

**Keeps.** As M44.

**Accept.** Standard gate.

## M47 Remove the World aliases

*Size: L (about 4k lines). Risk: Low. Depends on: M46.*

**Status:** pending.

**Changes.** Run rewrite_uses.py on the WorldState aliases: PlayerRoom, RoomScale (about 2.4k uses), the map grids, Curr*, MTF, 1499 and lights.

**Keeps.** As M44.

**Accept.** Standard gate.

## M48 Remove the Assets, Sfx, Music and Options aliases; delete legacy_globals.h

*Size: L (about 3k lines). Risk: Low. Depends on: M47.*

**Status:** pending.

**Changes.** Run rewrite_uses.py on the remaining aliases and delete app/legacy_globals.h. The remaining ones are those of Assets, Sfx, MusicState and Options, and those of Display, the sub-struct that M14 added. The lint baseline has been at `gGame` and the caches since M14, because the lint does not count the aliases. Mark the ModApi as stable in ARCHITECTURE.md.

**Keeps.** As M44.

**Accept.** Standard gate. The lint shows no mutable globals except `gGame` and the listed caches (`python tools/lint.py --globals`).

## M49 Naming pass and enums

*Size: L (several commits of 2-4k lines). Risk: Low. Depends on: M48.*

**Status:** pending.

**Changes.** Per module, one commit each:
- functions become camelCase;
- members of the legacy structs get conventional names (State becomes state, and so on);
- magic ints become enum class with their legacy values: HIT_* (CollisionType), room shapes, zones, difficulty factors, and the Wearing* levels where comparisons stay readable.
Use rewrite_uses.py (driven by [[deprecated]]) or `tokdiff rename` for unique names. Record every rename in tools/refactor/renames.txt.

**Keeps.** Renames only. Enum values equal the old numbers wherever they are saved or compared.

**Accept.** Standard gate per commit.

## M50 Warnings and the umbrella header

*Size: L (several commits). Risk: Low. Depends on: M49.*

**Status:** pending.

**Changes.** Directory by directory: drop game.h's blanket warning pragma and re-enable C4456-C4459, C4101, C4189, C4702 and C4127. Fix what they report, reviewing each fix on its own: removing a dead store must not remove a call with side effects. Use /W4 for core, eng, mod and app. Each .cpp includes only the headers it needs, and game.h is deleted. Add a clang-tidy profile (bugprone-*, readability-identifier-naming) only if clang-tidy works on this MSVC setup.

**Keeps.** Each fix is checked by the compiler and reviewed.

**Accept.** The build is warning-free at the chosen levels. Standard gate.

## M51 Documentation refresh

*Size: S. Risk: Low. Depends on: M50.*

**Status:** pending.

**Changes.** Update the README's project layout, modding and tests sections. Turn ARCHITECTURE.md's status lines into 'exists'. Fold the lessons learned into CONVENTIONS.md.

**Keeps.** Documentation only.

**Accept.** Build and ctest green.
