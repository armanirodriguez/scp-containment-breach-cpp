#include "game.h"

std::string CheckTriggers() {
	int i = 0;
	int inside = -1;

	if (PlayerRoom->TriggerboxAmount == 0) {
		return "";
	} else {
		for (i = 0; i <= PlayerRoom->TriggerboxAmount - 1; i++) {
			EntityAlpha(PlayerRoom->Triggerbox[i], 1.0f);
			GetMeshExtents(PlayerRoom->Triggerbox[i]);
			if (DebugHUD) {
				EntityColor(PlayerRoom->Triggerbox[i], 255.0f, 255.0f, 0.0f);
				EntityAlpha(PlayerRoom->Triggerbox[i], 0.2f);
			} else {
				EntityColor(PlayerRoom->Triggerbox[i], 255.0f, 255.0f, 255.0f);
				EntityAlpha(PlayerRoom->Triggerbox[i], 0.0f);
			}
			// test the player in the box's own space, so that the room's turn and scale apply to the box
			TFormPoint(EntityX(Collider), EntityY(Collider), EntityZ(Collider), 0, PlayerRoom->Triggerbox[i]);
			if ((TFormedX() > Mesh_MinX) & (TFormedX() < Mesh_MaxX)) {
				if ((TFormedY() > Mesh_MinY) & (TFormedY() < Mesh_MaxY)) {
					if ((TFormedZ() > Mesh_MinZ) & (TFormedZ() < Mesh_MaxZ)) {
						inside = i;
						break;
					}
				}
			}
		}

		if (inside > -1) return PlayerRoom->TriggerboxName[inside];
	}

	return "";
}

void TeleportEntity(int entity, float x, float y, float z, float customradius, int isglobal, float pickrange, int dir) {
	int pvt = 0, pick = 0;
	// dir = 0 - towards the floor (default)
	// dir = 1 - towrads the ceiling (mostly for PD decal after leaving dimension)

	pvt = CreatePivot();
	PositionEntity(pvt, x, y + 0.05f, z, isglobal);
	if (dir == 0) {
		RotateEntity(pvt, 90.0f, 0.0f, 0.0f);
	} else {
		RotateEntity(pvt, -90.0f, 0.0f, 0.0f);
	}
	pick = EntityPick(pvt, pickrange);
	if (pick != 0) {
		if (dir == 0) {
			PositionEntity(entity, x, PickedY() + customradius + 0.02f, z, isglobal);
		} else {
			PositionEntity(entity, x, PickedY() + customradius - 0.02f, z, isglobal);
		}
		DebugLog("Entity teleported successfully");
	} else {
		PositionEntity(entity, x, y, z, isglobal);
		DebugLog("Warning: no ground found when teleporting an entity");
	}
	FreeEntity(pvt);
	ResetEntity(entity);
	DebugLog("Teleported entity to: " + bbStr(EntityX(entity)) + "/" + bbStr(EntityY(entity)) + "/" + bbStr(EntityZ(entity)));
}
