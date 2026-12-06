#pragma once

struct CreditsLine : bbObj {
	std::string txt;
	int id = 0;
	int stay = 0;
};

void DrawEnding();
void InitCredits();
void DrawCredits();
void DrawGUI();
void DrawMenu();
