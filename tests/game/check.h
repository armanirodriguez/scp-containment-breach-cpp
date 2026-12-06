// The harness of game_tests. A test is a function that calls check(); main.cpp runs the tests in a fixed list.
#pragma once

#include <source_location>

// Counts a failed check and prints its place and its claim. The run goes on, so one run shows every failure.
void check(bool ok, const char *claim, std::source_location at = std::source_location::current());
