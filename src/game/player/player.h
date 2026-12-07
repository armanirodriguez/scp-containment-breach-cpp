#pragma once

struct SCP427 : bbObj {
	int Using = 0;
	float Timer = 0.0f;
	bbVec<int, 2> Sound;
	bbVec<int, 2> SoundCHN;
};

void Kill();
void MovePlayer();
void MouseLook();
void Use427();
void UpdateInfect();
int CheckForPlayerInFacility();
void updatePlayerStatus(Game &g);
