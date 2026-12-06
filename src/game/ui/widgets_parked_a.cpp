#include "game.h"

int MouseOn(int x, int y, int width, int height) {
	if ((ScaledMouseX() > x) & (ScaledMouseX() < x + width)) {
		if ((ScaledMouseY() > y) & (ScaledMouseY() < y + height)) {
			return 1;
		}
	}
	return 0;
}
