#include "game.h"

void Kill() {
	if (GodMode) return;

	if (BreathCHN != 0) {
		if (ChannelPlaying(BreathCHN)) StopChannel(BreathCHN);
	}

	if (KillTimer >= 0.0f) {
		KillAnim = Rand(0, 1);
		PlaySound_Strict(DamageSFX(0));
		if (SelectedDifficulty->permaDeath) {
			DeleteFile(CurrentDir() + SavePath + CurrSave + "\\save.txt");
			DeleteFile(CurrentDir() + SavePath + CurrSave + "\\mods.ini"); // the sidecar of a save made with mods
			DeleteDir(SavePath + CurrSave);
			LoadSaveGames();
		}

		KillTimer = Min(-1.0f, KillTimer);
		ShowEntity(Head);
		PositionEntity(Head, EntityX(Camera, 1), EntityY(Camera, 1), EntityZ(Camera, 1), 1);
		ResetEntity(Head);
		RotateEntity(Head, 0.0f, EntityYaw(Camera), 0.0f);
	}
}
