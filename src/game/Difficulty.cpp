// Machine-translated from Difficulty.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

bbArray<bbRef<Difficulty>> difficulties;

bbRef<Difficulty> SelectedDifficulty;
// ~IDEal Editor Parameters:
// ~F#0
// ~C#Blitz3D

// Top-level statements of Difficulty.bb, in program order.
void bbInclude_Difficulty() {
	difficulties.dim(4);

	difficulties(SAFE) = bbNew<Difficulty>();
	difficulties(SAFE)->name = "Safe";
	difficulties(SAFE)->description = "The game can be saved any time. However, as in the case of SCP Objects, a Safe classification does not mean that handling it does not pose a threat.";
	difficulties(SAFE)->permaDeath = 0;
	difficulties(SAFE)->aggressiveNPCs = 0;
	difficulties(SAFE)->saveType = SAVEANYWHERE;
	difficulties(SAFE)->otherFactors = EASY;
	difficulties(SAFE)->r = 120;
	difficulties(SAFE)->g = 150;
	difficulties(SAFE)->b = 50;

	difficulties(EUCLID) = bbNew<Difficulty>();
	difficulties(EUCLID)->name = "Euclid";
	difficulties(EUCLID)->description = "In Euclid difficulty, saving is only allowed at specific locations marked by lit up computer screens. ";
	difficulties(EUCLID)->description += "Euclid-class objects are inherently unpredictable, so that reliable containment is not always possible.";
	difficulties(EUCLID)->permaDeath = 0;
	difficulties(EUCLID)->aggressiveNPCs = 0;
	difficulties(EUCLID)->saveType = SAVEONSCREENS;
	difficulties(EUCLID)->otherFactors = NORMAL;
	difficulties(EUCLID)->r = 200;
	difficulties(EUCLID)->g = 200;
	difficulties(EUCLID)->b = 0;

	difficulties(KETER) = bbNew<Difficulty>();
	difficulties(KETER)->name = "Keter";
	difficulties(KETER)->description = "Keter-class objects are considered the most dangerous ones in Foundation containment. ";
	difficulties(KETER)->description += "The same can be said for this difficulty level: the SCPs are more aggressive, and you have only one life - when you die, the game is over. ";
	difficulties(KETER)->permaDeath = 1;
	difficulties(KETER)->aggressiveNPCs = 1;
	difficulties(KETER)->saveType = SAVEONQUIT;
	difficulties(KETER)->otherFactors = HARD;
	difficulties(KETER)->r = 200;
	difficulties(KETER)->g = 0;
	difficulties(KETER)->b = 0;

	difficulties(CUSTOM) = bbNew<Difficulty>();
	difficulties(CUSTOM)->name = "Custom";
	difficulties(CUSTOM)->permaDeath = 0;
	difficulties(CUSTOM)->aggressiveNPCs = 1;
	difficulties(CUSTOM)->saveType = SAVEANYWHERE;
	difficulties(CUSTOM)->customizable = 1;
	difficulties(CUSTOM)->otherFactors = EASY;
	difficulties(CUSTOM)->r = 255;
	difficulties(CUSTOM)->g = 255;
	difficulties(CUSTOM)->b = 255;

	SelectedDifficulty = difficulties(SAFE);
}
