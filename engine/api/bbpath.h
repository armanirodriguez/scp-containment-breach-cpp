#ifndef BBPATH_H
#define BBPATH_H

#include <string>

// Where a game file is really read from. Converts backslashes to slashes and applies the mod
// overlay: for a path inside the game directory the first existing mods/<moddir>/<path> wins
// (mod dirs in alphabetical order), otherwise the path itself is returned.
// Everything that opens a game file for READING goes through this; writes use the plain path.
// Last of all, a file the current directory lacks is taken from the BB_BASEDIR directory when that
// environment variable is set: the game then runs from a folder that holds only options.ini and Saves.
std::string bbResolvePath( const std::string &path );

// BB_BASEDIR with forward slashes and no trailing slash, "" when unset.
const std::string &bbBaseDir();

#endif
