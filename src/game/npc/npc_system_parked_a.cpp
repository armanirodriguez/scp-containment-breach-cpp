#include "game.h"

void AnimateNPC(bbRef<NPCs> n, float start, float quit, float speed, int loop) {
	int temp = 0;
	float newTime = 0.0f;

	if (speed > 0.0f) {
		newTime = Max(Min(n->Frame + speed * FPSfactor, quit), start);

		if (loop & int(newTime >= quit)) {
			newTime = start;
		}
	} else {
		if (start < quit) {
			temp = bbInt(start);
			start = quit;
			quit = float(temp);
		}

		if (loop) {
			newTime = n->Frame + speed * FPSfactor;

			if (newTime < quit) {
				newTime = start;
			} else if (newTime > start) {
				newTime = quit;
			}
		} else {
			newTime = Max(Min(n->Frame + speed * FPSfactor, start), quit);
		}
	}
	SetNPCFrame(n, newTime);
}

void SetNPCFrame(bbRef<NPCs> n, float frame) {
	if (bbAbs(n->Frame - frame) < 0.001f) return;

	SetAnimTime(n->obj, frame);

	n->Frame = frame;
}

float Animate2(int entity, float curr, int start, int quit, float speed, int loop) {
	int temp = 0;

	float newTime = 0.0f;

	if (speed > 0.0f) {
		newTime = Max(Min(curr + speed * FPSfactor, float(quit)), float(start));

		if (loop) {
			if (newTime >= double(quit)) {
				// SetAnimTime entity, start
				newTime = float(start);
			} else {
				// SetAnimTime entity, newTime
			}
		} else {
			// SetAnimTime entity, newTime
		}
	} else {
		if (start < quit) {
			temp = start;
			start = quit;
			quit = temp;
		}

		if (loop) {
			newTime = curr + speed * FPSfactor;

			if (newTime < double(quit)) newTime = float(start);
			if (newTime > double(start)) newTime = float(quit);

			// SetAnimTime entity, newTime
		} else {
			// SetAnimTime (entity, Max(Min(curr + speed * FPSfactor,start),quit))
			newTime = Max(Min(curr + speed * FPSfactor, float(start)), float(quit));
		}
	}

	SetAnimTime(entity, newTime);
	return newTime;
}
