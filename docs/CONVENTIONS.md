# Conventions

These rules apply to src/, tests/game/ and tools/. engine/ keeps its own style and is not reformatted. The design these rules serve is described in [ARCHITECTURE.md](ARCHITECTURE.md).

## 1. Naming

| What | Style | Example |
|---|---|---|
| Types, enum classes, enum values | PascalCase | `NpcType`, `EventFlow::StopAll` |
| Functions, variables, parameters, data members | camelCase | `updateEvents`, `fpsFactor` |
| Constants at namespace scope (`constexpr`) | kPascalCase | `kBaseAchievementCount` |
| Private members of classes with invariants | trailing underscore | `defs_` |
| Namespaces | lowercase | `core`, `eng`, `mod`, `content` |
| Files | snake_case | `event_system.cpp` |
| Content keys (strings) | as in the data files | `"room2sl"`, `"scp173"`, `"nvgoggles"` |
| Keys added by a mod | mod id and underscore | `"mylab_flicker"` |

- Translated code keeps its Blitz names until its module's naming pass (M49). That pass records every old name and its new one in tools/refactor/renames.txt, so people who know the original can still find their way. The Types are the exception: M13 gave them singular names (`Rooms` became `Room`), and MIGRATION.md M13 has that map.
- The engine facade keeps the Blitz command names (`PositionEntity`, `LoadTexture`), because they are the documented Blitz3D API.
- No file below src/game has the name of a header that is included by its bare name, which today is `game.h`: a quoted include looks in the directory of the including file first. That is why `struct Game` is in app/game_state.h and not in app/game.h.

## 2. Formatting

- clang-format with the .clang-format at the repository root. Visual Studio 18 ships clang-format 22 in `VC/Tools/Llvm/x64/bin`. engine/ has a .clang-format that disables formatting.
- Indent with tabs, 4 wide. Braces go on the same line. `int *p`, `T &r`.
- There is no column limit: clang-format never re-wraps a line. This keeps translated code diffable. Wrap new code by hand at about 120 columns.
- Short `if` and loop bodies may stay on one line. A `case` label gets its own line.
- The lint checks formatting of src/ and tests/game/. Run `clang-format -i <files>` before committing.
- Commits that only reformat or mass-rename go into .git-blame-ignore-revs. Run `git config blame.ignoreRevsFile .git-blame-ignore-revs` once in your clone, and `git blame` skips them.

## 3. Language

Use:
- C++20 as MSVC supports it.
- `enum class`, with an explicit underlying type when the value is stored or saved.
- `constexpr`, `[[nodiscard]]` on queries and factories, and `const &` for read-only parameters.
- `std::array`, `std::span`, `std::string_view` (parameters and lookups) and `std::optional` (lookups that can fail).
- `std::function` for hooks, designated initialisers for definitions, structured bindings.
- Range-for over `core::each<T>()` where the loop rule allows it (ARCHITECTURE.md 5).
- `std::format`, for log messages only.
- `#pragma once` in new headers.

Avoid:
- New global variables. State lives in `Game` (ARCHITECTURE.md 6).
- Static self-registration (initialiser order across files is unspecified). Register through content::registerBase (register_base.cpp; ARCHITECTURE.md 7.2).
- Macros other than include guards.
- Virtual hierarchies for content, `dynamic_cast` and RTTI dispatch.
- `shared_ptr` for world objects (`Ref<T>` is the object model), and raw `new`/`delete` in game code.
- Exceptions across frame code.
- C++20 modules and coroutines.
- `auto` for numeric expressions, and `double` where Blitz used float.
- Iterating over unordered containers.
- `std::format` or `std::to_string` for text that is shown or saved. Use `bbStr`, which formats like Blitz.
- Changing /fp, /arch or other code-generation flags. /fp:precise is pinned.

## 4. Blitz semantics that must be kept

The game's behaviour depends on these. A refactor commit never changes them. Each change to one is its own reviewed commit, proven by the oracle.

1. **Float to int.** `bbInt(f)` rounds half to even and gives 0x80000000 for NaN and out-of-range values, as the original's `fistp` did. `int(x)` truncates; use it only on values that are already whole and for bool to int.
2. **Float equality.** `bbEq`/`bbNe`, never `==`/`!=` in translated code. In Blitz, `NaN = x` is true, and the game relies on it (WrapAngle).
3. **Int/float comparisons.** `double(i) < f` keeps the int exact, as the x87 did. Leave it.
4. **Evaluation order.** C++ does not fix the order of function arguments or of the operands of most operators; Blitz went left to right. Allow at most one call with side effects per full expression, unless the calls are sequenced by `&&`, `||`, `?:` or the comma operator. Side effects include Rand, Rnd, creating, freeing, playing, logging, consuming input, and any field access that can hit Null. The translator's `tmp`/`tmp2` temporaries and immediately invoked lambdas (`[&]{ ... }()`) pin the original order: never fold them back. MSVC picks the order from the shape of the operands, so a step that changes how a variable is reached without editing the statement (a global that becomes a reference in M14, a member in M44-M48) first runs `python tools/refactor/evalorder.py`, which must find no statement where the order could matter. evalorder.py reads an if's init statement together with its condition, so a lookup with side effects (one that builds a cache at its first use, for example) stands before the if, not in its init statement.
5. **The random sequence.** There is one global stream. The order of every Rand/Rnd call is part of the game: map generation, event placement, AI and HUD jitter all depend on it.
   - Do not add, remove or reorder calls.
   - Do not move code that calls Rand past other code that does.
   - Registration order and lookups must never change which calls run.
   - New content must not call Rand on paths that run without it.
6. **And/Or.** Blitz And/Or are bitwise and do not short-circuit, so they were translated as `&` and `|`. Never turn them into `&&`/`||` mechanically:
   - The right side may have side effects; a field read through Null logs.
   - The values may not be 0 or 1. `KeyHit(28) & int(ConsoleInput != "")` at the console works on a count.

   The change is allowed in its own commit when both sides are bool and the right side has no side effects.
7. **Strings.** The Blitz string functions are 1-based (Mid, Left, Right, Instr); keep them in translated code. Numbers become text through `bbStr`.
8. **Null and deleted objects.** Access through Null logs and works on a blank object, and the log becomes on-screen text. Do not add "safe" null checks to translated code in a refactor commit. Removing a Null access is a bug fix.
9. **Lists.** Iteration is in creation order. Deleting during iteration is safe. Objects created during a loop are visited.
10. **Engine entities.** The order of Create/Load/Copy/Free calls decides the render order of transparent surfaces at equal depth and which object wins a pick tie. Freeing a parent frees its children. Keep the order. Use RAII only for create/free pairs inside one block.
11. **Input.** `KeyHit` and `MouseHit` drain counters: never move, duplicate or reorder them. A click is consumed by zeroing `MouseHit1`.
12. **Time.** Each MilliSecs2 call stays where it is.
13. **Float expressions.** Write float literals with `f`. Do not simplify float expressions or regroup their terms: association and constant folding change results. Parse data floats with `std::from_chars` into float, which rounds once like a literal. `bbFloat` rounds twice.
14. **Arrays.** `bbVec`/`bbArray` hold N+1 elements, as Blitz Dim did. Keep the sizes.
15. **Shared locals.** Locals of the giant dispatch functions can carry values between objects. Extraction keeps them in a scratch struct, and only the rule in ARCHITECTURE.md 7.3 makes one private.

## 5. Ownership and lifetime

- **World objects** belong to their type's list. `Ref<T>` is a counted reference. Each type has one destroy function that frees the engine entities it owns, in the original order.
- **Engine handles** are non-owning values. The object that created a handle frees it in its destroy function. `eng::Scoped*` is only for create/free inside one block.
- **Definitions** (registry entries) are values owned by their registry and are const once the registries are frozen.
- **Game** has exactly one instance. Code borrows references to it and never copies it or its sub-structs.

## 6. Errors and logging

- **A missing core asset** is fatal, as today: the Strict loaders call RuntimeError.
- **Programmer errors** are caught by `assert` in debug builds. Release builds behave as the original did.
- **Mod errors** (a bad manifest, bad data, a duplicate key, a missing requirement) are logged and shown in the console, and the entry or the mod is skipped. They are never fatal.
- **Loaders** return `bool` or `std::optional` and log the reason. No exception crosses the frame loop.
- **core/log.h:** `log::debug/info/warn/error(fmt, args...)` with `std::format`, written to stdout and the debug log.
- **CatchErrors and error_log_N.txt** stay as they are, because they produce on-screen behaviour.

## 7. Comments

- Keep the original BASIC comments. They are documentation.
- Comments explain why. Every surprising behaviour that is kept on purpose gets a short reason, for example `// Blitz And: both sides are evaluated`.
- `// BUG:` marks a bug that was found but is not fixed in this commit. Say what the player would notice.
- `// BUG?:` marks something that might be a bug or might be an intended quirk. It is listed for a human decision.
- The translator markers (`[Block]`, `[End Block]` and the editor trailers) were removed in M06. Do not add new ones.

## 8. Adding content

- Base content goes in src/content and is registered through content::registerBase (ARCHITECTURE.md 7.2). Append new entries; never reorder existing ones.
- Each registration states its key, which must be unique. The registry rejects duplicates.
- Data for base content (items.ini, rooms.ini, ...) keeps its section order. Changing it changes template ids and saves.

## 9. Verification

### 9.1 The standard gate (every commit)

1. All targets build: `cmd /c "tools\vcenv.cmd cmake --build build"`. No new warnings in code the commit touches.
2. `cmd /c "tools\vcenv.cmd ctest --test-dir build --output-on-failure"` passes. This runs the engine tests, game_tests, the lint and the self-tests of the proof tools.
3. `python tools/regress.py check` ends with `REGRESS: PASS`: traces, saves, options.ini and world dumps are identical to the goldens. Each run also writes a coverage file, which is not compared (`regress.py coverage` reads it).
4. Structural steps also have a clean tokdiff or extract.py report, and its summary goes into the commit message. Both tools are in tools/refactor, and the module docstring of each is its manual. extract.py moves the branches of a dispatch chain into handler functions and proves the bodies token-identical (ARCHITECTURE.md 7.3). A function split into helpers is proven as in M33: tools/refactor/jobs/M33/split_check.py inlines the helpers and compares the result with the old function token for token (its FILES list is M33's).

### 9.2 Goldens

- Goldens are per machine, in build/regress/golden. They are not in git, because pixel hashes depend on the GPU and the driver.
- Before starting a step, `regress.py check` must pass on the starting commit. If the goldens are missing or stale, record them from that commit with `python tools/regress.py record`.
- A scenario that needs another exe or mods names them in SETUP in tools/regress.py: an exe beside --exe, and mod folders that are copied into the mods/ of its run directory (mods_example, M40).
- A new scenario goes in tests/scenarios/make.py. Regenerate the scenario files, record them with the build of the commit before the step, and commit the scenario on its own, before the step that needs it.
- Goldens are re-recorded only after a bug-fix commit, once `check` has shown that only the expected scenarios and frames differ.

### 9.3 Scripted runs

- tools/regress.py sets up everything a run needs: a fresh run directory under build/regress, options.ini, Saves/, BB_BASEDIR, BB_AUTOMATION and BB_DETERMINISTIC.
- To run the game from a script by hand:
  - Create a run directory under build/, copy options.ini into it and create Saves/ there.
  - Set BB_BASEDIR to the repository root and BB_AUTOMATION to a script.
  - Never run it with the repository root as the working directory.
- Never run the game or a windowed test without BB_AUTOMATION on a machine someone is using: without it, the game grabs focus, the mouse and the keyboard.

## 10. Commits

- One verified step per commit. Build, ctest and the oracle are green on every commit.
- A refactor commit never changes behaviour. If you find a bug while refactoring, mark it `// BUG:` and carry on. Fix it in its own commit afterwards.
- A bug-fix commit fixes exactly one bug. It:
  - adds an entry to CHANGELOG.md under Unreleased / Fixed that says what changes for the player;
  - where a scripted demonstration is practical, adds a segment to a scenario that shows the change, recorded with the build from before the fix, so that `check` shows the fix at that segment;
  - states in its message which scenarios and frames `regress.py check` reports as different, and why;
  - is followed by re-recording the goldens.
- What counts as a bug: code that contradicts its own evident intent, such as a message that can never show or a wrong array index. The README promises the shipped game's quirks, so behaviour that is odd but intended or known to players stays. When in doubt, mark it `// BUG?:` and leave it.
- Commit messages: a short imperative subject line (at most 72 characters), a blank line, then a plain explanation of what changed, why, and how it was verified. Do not add Co-Authored-By or any other attribution line.
- Never force-push, amend or rebase published commits.
