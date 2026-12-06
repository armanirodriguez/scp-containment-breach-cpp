#pragma once

// ---- Main.bb

struct ConsoleMsg : bbObj {
	std::string txt;
	int isCommand = 0;
	int r = 0, g = 0, b = 0;
};

void CreateConsoleMsg(std::string txt, int r = -1, int g = -1, int b = -1, int isCommand = 0);
void UpdateConsole();
