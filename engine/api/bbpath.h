#ifndef BBPATH_H
#define BBPATH_H

#include <string>
#include <vector>

// Where a game file is really read from. Converts backslashes to slashes and applies the mod
// overlay: for a path inside the game directory the first existing mods/<moddir>/<path> wins,
// otherwise the path itself is returned. The mod dirs are the list given to bbSetModOrder or,
// until that is called, every directory in mods/ whose name does not start with a dot, scanned
// on every call and sorted alphabetically.
// Everything that opens a game file for READING goes through this; writes use the plain path.
// Last of all, a file the current directory lacks is taken from the BB_BASEDIR directory when that
// environment variable is set: the game then runs from a folder that holds only options.ini and Saves.
std::string bbResolvePath( const std::string &path );

// The mod dirs to overlay, highest priority first (the game's mod manager). Once this is called,
// bbResolvePath walks this list instead of scanning mods/; an empty list means no mods at all.
// Programs that never call it, such as the engine tests, keep the scan.
void bbSetModOrder( const std::vector<std::string> &ids );

// BB_BASEDIR with forward slashes and no trailing slash, "" when unset.
const std::string &bbBaseDir();

#endif
