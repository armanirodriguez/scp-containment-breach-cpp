#include "game.h"

void UpdateButton(int obj) {
	float dist = EntityDistance(Collider, obj); // entityDistance(collider, d\buttons[i])
	if (dist < 0.8f) {
		int temp = CreatePivot();
		PositionEntity(temp, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
		PointEntity(temp, obj);

		if (EntityPick(temp, 0.65f) == obj) {
			if (ClosestButton == 0) {
				ClosestButton = obj;
			} else {
				if (dist < EntityDistance(Collider, ClosestButton)) ClosestButton = obj;
			}
		}

		FreeEntity(temp);
	}
}
