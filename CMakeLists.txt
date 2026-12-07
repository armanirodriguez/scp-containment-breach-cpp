cmake_minimum_required(VERSION 3.24)

# raylib 5.5 still declares an old minimum CMake version; CMake 4 needs this to accept it.
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "" FORCE)
endif()

project(scpcb LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# ---- raylib 5.5 (window, input, OpenGL 3.3 through rlgl, audio) ----
# Private build dirs reuse the sources fetched by the shared configure:
#   cmake -S . -B build/<id> -G Ninja -DFETCHCONTENT_SOURCE_DIR_RAYLIB=<repo>/build/_deps/raylib-src
include(FetchContent)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(OPENGL_VERSION "3.3" CACHE STRING "" FORCE)
FetchContent_Declare(raylib
  GIT_REPOSITORY https://github.com/raysan5/raylib.git
  GIT_TAG 5.5
  GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(raylib)

# ---- compile settings for our own code (not applied to raylib) ----
add_library(bbconfig INTERFACE)
target_compile_definitions(bbconfig INTERFACE _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_WARNINGS NOMINMAX)
if(MSVC)
  target_compile_options(bbconfig INTERFACE /utf-8 /W3 /bigobj
    /fp:precise                       # MSVC's default, pinned: the game's float results depend on it
    /wd4244 /wd4267 /wd4305 /wd4018   # int/float/size_t narrowing and sign compares: everywhere in the 2001 engine code
    /we4302 /we4311 /we4312)          # pointer <-> int truncation is always a 64-bit bug
endif()

# ---- bbengine: vendored Blitz3D core + gx backend + game-facing API ----
file(GLOB BBENGINE_SOURCES CONFIGURE_DEPENDS
  engine/blitz3d/*.cpp engine/blitz3d/*.h
  engine/bbruntime/*.cpp engine/bbruntime/*.h
  engine/gx/*.cpp engine/gx/*.h
  engine/api/*.cpp engine/api/*.h engine/api/glue/*.inc
  engine/stdutil/*.cpp engine/stdutil/*.h)
add_library(bbengine STATIC ${BBENGINE_SOURCES})
target_include_directories(bbengine PUBLIC engine/api)
target_link_libraries(bbengine PUBLIC bbconfig PRIVATE raylib opengl32 winmm)

# ---- the game: scpcb_game and scpcb.exe ----
# src/game is the game and src/content its content; engine/lang/bblang.h is the Blitz language support it is
# written against. src is on the include path for "content/<domain>/<file>.h"; a subdirectory of src/game never is,
# so that "game.h" can only name the umbrella header.
# Everything but the entry point is the OBJECT library scpcb_game, which scpcb.exe and game_tests link.
# An OBJECT library, not a static one: the linker takes every object, so it can never drop a file that
# nothing refers to by name. scpcb.rc gives the exe and its window the game's icon.
file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS src/game/*.cpp src/content/*.cpp)
list(FILTER GAME_SOURCES EXCLUDE REGEX "/src/game/app/main\\.cpp$")
add_library(scpcb_game OBJECT ${GAME_SOURCES})
target_include_directories(scpcb_game PUBLIC engine/lang src/game src)
target_link_libraries(scpcb_game PUBLIC bbengine)

add_executable(scpcb src/game/app/main.cpp src/scpcb.rc)
target_link_libraries(scpcb PRIVATE scpcb_game)

# ---- tests: one executable per tests/*.cpp, run from the repo root ----
# All of them:  ctest --test-dir build --output-on-failure   (one at a time: they share the window and mods/)
enable_testing()
file(GLOB TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp)
foreach(src ${TEST_SOURCES})
  get_filename_component(name ${src} NAME_WE)
  add_executable(${name} ${src})
  target_link_libraries(${name} PRIVATE bbengine)
  add_test(NAME ${name} COMMAND ${name} WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
  # A run that ends early can still exit 0, so the test's last line decides, not the exit code.
  set_tests_properties(${name} PROPERTIES RUN_SERIAL TRUE
    PASS_REGULAR_EXPRESSION "${name}: (PASS|all checks passed)")
endforeach()

# ---- game_tests: unit tests of the game, tests/game/*.cpp linked with the game's objects ----
file(GLOB GAME_TEST_SOURCES CONFIGURE_DEPENDS tests/game/*.cpp)
add_executable(game_tests ${GAME_TEST_SOURCES})
target_link_libraries(game_tests PRIVATE scpcb_game)
add_test(NAME game_tests COMMAND game_tests WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
set_tests_properties(game_tests PROPERTIES RUN_SERIAL TRUE PASS_REGULAR_EXPRESSION "game_tests: PASS")

# ---- Python tests: the lint of the game sources, and the tests of the refactor's proof tools. ----
# Without Python they are not registered. The lint first tests itself, then checks src/. evalorder_test is
# the self-test of evalorder.py alone: its check of src/ is the preflight of M44-M48, not part of the gate.
find_package(Python3 COMPONENTS Interpreter)
if(Python3_FOUND)
  add_test(NAME lint COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tools/lint.py --selftest)
  set_tests_properties(lint PROPERTIES PASS_REGULAR_EXPRESSION "lint: PASS")
  add_test(NAME tokdiff_test COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tools/refactor/test_tokdiff.py)
  set_tests_properties(tokdiff_test PROPERTIES PASS_REGULAR_EXPRESSION "tokdiff_test: PASS")
  add_test(NAME extract_test COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tools/refactor/test_extract.py)
  set_tests_properties(extract_test PROPERTIES PASS_REGULAR_EXPRESSION "extract_test: PASS")
  add_test(NAME evalorder_test COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tools/refactor/evalorder.py --selftest)
  set_tests_properties(evalorder_test PROPERTIES PASS_REGULAR_EXPRESSION "evalorder_test: PASS")
  add_test(NAME range_for_test COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tools/refactor/range_for.py --selftest)
  set_tests_properties(range_for_test PROPERTIES PASS_REGULAR_EXPRESSION "range_for_test: PASS")
  add_test(NAME handle_fix_test COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tools/refactor/handle_fix.py --selftest)
  set_tests_properties(handle_fix_test PROPERTIES PASS_REGULAR_EXPRESSION "handle_fix_test: PASS")
endif()

# ---- source mods (docs/ARCHITECTURE.md 15.6, src/game/mod/mod_api.h) ----
# scpcb_source_mods(<target> <mod folder>...) compiles the src/*.cpp of each mod folder into the target and generates
# <target>_mods_register.cpp, the table sourceMods() of the target: {id, &register_<id>} per mod, the id being the
# folder name. Every exe that links scpcb_game needs one. scpcb has the mods of SCPCB_MODS_DIR that have a src
# folder when SCPCB_SOURCE_MODS is on, and none otherwise; game_tests has none. scpcb_example is the game with the
# example mod of tests/data/mods/example compiled in, the exe of the scenario mods_example (tools/regress.py).
option(SCPCB_SOURCE_MODS "Compile the src/*.cpp of the mods in SCPCB_MODS_DIR into scpcb" OFF)
set(SCPCB_MODS_DIR "${CMAKE_SOURCE_DIR}/mods" CACHE PATH "The folder of the mods that SCPCB_SOURCE_MODS compiles in")

function(scpcb_source_mods target)
  set(decls "")
  set(rows "")
  foreach(dir ${ARGN})
    get_filename_component(id "${dir}" NAME)
    if(NOT id MATCHES "^[A-Za-z_][A-Za-z0-9_]*$")
      message(FATAL_ERROR "The source mod ${dir} needs a folder name that is a C++ identifier")
    endif()
    file(GLOB sources CONFIGURE_DEPENDS "${dir}/src/*.cpp")
    target_sources(${target} PRIVATE ${sources})
    string(APPEND decls "void register_${id}(ModContext &ctx);\n")
    string(APPEND rows "\t    {\"${id}\", &register_${id}},\n")
  endforeach()
  if(rows)
    string(APPEND decls "\n")
    set(body "\tstatic const SourceMod mods[] = {\n${rows}\t};\n\treturn mods;")
  else()
    set(body "\treturn {};")
  endif()
  set(out "${CMAKE_BINARY_DIR}/${target}_mods_register.cpp")
  file(CONFIGURE OUTPUT "${out}" @ONLY CONTENT
    "// Generated by CMakeLists.txt (scpcb_source_mods): the source mods of ${target}.\n#include \"mod/mod_api.h\"\n\n${decls}std::span<const SourceMod> sourceMods() {\n${body}\n}\n")
  target_sources(${target} PRIVATE "${out}")
endfunction()

set(scpcb_mods "")
if(SCPCB_SOURCE_MODS)
  file(GLOB mod_dirs CONFIGURE_DEPENDS LIST_DIRECTORIES true "${SCPCB_MODS_DIR}/*")
  foreach(dir ${mod_dirs})
    get_filename_component(id "${dir}" NAME)
    if(IS_DIRECTORY "${dir}/src" AND NOT id MATCHES "^\\.")
      list(APPEND scpcb_mods "${dir}")
    endif()
  endforeach()
endif()
scpcb_source_mods(scpcb ${scpcb_mods})
scpcb_source_mods(game_tests)

add_executable(scpcb_example src/game/app/main.cpp src/scpcb.rc)
target_link_libraries(scpcb_example PRIVATE scpcb_game)
scpcb_source_mods(scpcb_example "${CMAKE_SOURCE_DIR}/tests/data/mods/example")
