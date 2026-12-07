#include "game.h"

void LoadSaveGames() {
	int myDir = 0, i = 0, j = 0;
	std::string file;
	CatchErrors("Uncaught (LoadSaveGames)");
	SaveGameAmount = 0;
	if (FileType(SavePath) == 1) RuntimeError("Can't create dir " + Chr(34) + SavePath + Chr(34));
	if (FileType(SavePath) == 0) CreateDir(SavePath);
	myDir = ReadDir(SavePath);
	for (;;) {
		file = NextFile(myDir);
		if (file == "") break;
		if (FileType(SavePath + "\\" + file) == 2) {
			if (file != "." && file != "..") {
				if (FileType(SavePath + file + "\\save.txt") > 0) {
					SaveGameAmount++;
				}
			}
		}
	}
	CloseDir(myDir);

	SaveGames.dim(SaveGameAmount + 1);

	myDir = ReadDir(SavePath);
	i = 0;
	for (;;) {
		file = NextFile(myDir);
		if (file == "") break;
		if (FileType(SavePath + "\\" + file) == 2) {
			if (file != "." && file != "..") {
				if (FileType(SavePath + file + "\\save.txt") > 0) {
					SaveGames(i) = file;
					i++;
				}
			}
		}
	}
	CloseDir(myDir);

	SaveGameTime.dim(SaveGameAmount + 1);
	SaveGameDate.dim(SaveGameAmount + 1);
	SaveGameVersion.dim(SaveGameAmount + 1);
	for (i = 1; i <= SaveGameAmount; i++) {
		DebugLog(SavePath + SaveGames(i - 1) + "\\save.txt");
		int f = ReadFile(SavePath + SaveGames(i - 1) + "\\save.txt");
		SaveGameTime(i - 1) = ReadString(f);
		SaveGameDate(i - 1) = ReadString(f);
		// Skip all data until the CompatibleVersion number
		ReadInt(f);
		for (j = 0; j <= 5; j++) {
			ReadFloat(f);
		}
		ReadString(f);
		ReadFloat(f);
		ReadFloat(f);
		// End Skip
		SaveGameVersion(i - 1) = ReadString(f);

		CloseFile(f);

		// The menu greys out the Load button of a save from another version and shows its version in red; a save
		// whose mods are not all active gets that treatment, and the list of the missing mods for its version; so does
		// one whose NPC types of mods are not all there now, with their keys.
		if (std::string missing = missingMods(SavePath + SaveGames(i - 1) + "\\", game().mods); !missing.empty()) {
			SaveGameVersion(i - 1) = "Missing mods: " + missing;
		} else if (std::string types = missingNpcTypes(SavePath + SaveGames(i - 1) + "\\", game().mods, game().reg.npcTypes);
		    !types.empty()) {
			SaveGameVersion(i - 1) = "Missing NPC types: " + types;
		}
	}

	CatchErrors("LoadSaveGames");
}

void LoadSavedMaps() {
	CatchErrors("Uncaught (LoadSavedMaps)");
	int i = 0, Dir = 0;
	std::string file;

	for (i = 0; i <= SavedMapsAmount; i++) {
		SavedMaps(i) = "";
		SavedMapsAuthor(i) = "";
	}
	SavedMapsAmount = 0;

	Dir = ReadDir("Map Creator\\Maps");
	for (;;) {
		file = NextFile(Dir);

		DebugLog(file);

		if (file == "") break;
		DebugLog(CurrentDir() + "Map Creator\\Maps\\" + file);
		if (FileType(CurrentDir() + "Map Creator\\Maps\\" + file) == 1) {
			if (file != "." && file != "..") {
				if ((Right(file, 6) == "cbmap2") | (Right(file, 5) == "cbmap")) {
					SavedMapsAmount++;
				}
			}
		}
	}
	CloseDir(Dir);

	SavedMaps.dim(SavedMapsAmount + 1);
	SavedMapsAuthor.dim(SavedMapsAmount + 1);

	i = 0;
	Dir = ReadDir("Map Creator\\Maps");
	for (;;) {
		file = NextFile(Dir);

		DebugLog(file);

		if (file == "") break;
		DebugLog(CurrentDir() + "Map Creator\\Maps\\" + file);
		if (FileType(CurrentDir() + "Map Creator\\Maps\\" + file) == 1) {
			if (file != "." && file != "..") {
				if ((Right(file, 6) == "cbmap2") | (Right(file, 5) == "cbmap")) {
					SavedMaps(i) = file;
					if (Right(file, 6) == "cbmap2") {
						int f = ReadFile("Map Creator\\Maps\\" + file);
						SavedMapsAuthor(i) = ReadLine(f);
						CloseFile(f);
					} else {
						SavedMapsAuthor(i) = "[Unknown]";
					}
					i++;
				}
			}
		}
	}
	CloseDir(Dir);
	CatchErrors("LoadSavedMaps");
}
