#ifndef BBRUN_H
#define BBRUN_H

#include <string>

// Runs a Blitz program: creates the runtime, calls program() and tears everything down.
// Returns 0 when the program ended normally (ran to its end, End, or window closed), 1 on a runtime error.
// Command line: "-debug" turns on the handle and range checks; everything else becomes CommandLine().
int bbRun( int argc,char **argv,void (*program)() );

// Reports a runtime error through the engine (like RuntimeError) and ends the program.
// Only valid while program() is running.
[[noreturn]] void bbFatal( const std::string &msg );

#endif
