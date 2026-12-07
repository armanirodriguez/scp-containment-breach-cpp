#include "game.h"

void FillRoom(bbRef<Room> r) {
	Game &g = game();
	FillScratch s;
	int newlt = 0;
	bbRef<LightTemplate> lt;
	bbRef<TempScreen> ts;
	bbRef<TempWayPoint> tw;
	CatchErrors("Uncaught (FillRoom)");
	bbRef<SecurityCam> sc2;
	int &i = s.i;

	int t1 = 0; // , Bump

	if (core::coverage::on() && core::get(r) && core::get(r->roomTemplate)) core::coverage::hit("room", r->roomTemplate->Name);
	if (const RoomType *type = g.reg.rooms.find(r->roomTemplate->Name); type != nullptr && type->fill) {
		type->fill(r, g, s);
	}
	fillRoomFromData(r, g); // the items and doors that mods give the room in Data/rooms.ini

	for (lt = bbFirst<LightTemplate>(); lt != nullptr; lt = bbAfter(lt)) {
		if (lt->roomtemplate == r->roomTemplate) {
			newlt = AddLight(r, r->x + lt->x, r->y + lt->y, r->z + lt->z, lt->ltype, lt->range, lt->r, lt->g, lt->b);
			if (newlt != 0) {
				if (lt->ltype == 3) {
					LightConeAngles(newlt, float(lt->innerconeangle), lt->outerconeangle);
					RotateEntity(newlt, lt->pitch, lt->yaw, 0.0f);
				}
			}
		}
	}

	for (ts = bbFirst<TempScreen>(); ts != nullptr; ts = bbAfter(ts)) {
		if (ts->roomtemplate == r->roomTemplate) {
			CreateScreen(r->x + ts->x, r->y + ts->y, r->z + ts->z, ts->imgpath, r);
		}
	}

	for (tw = bbFirst<TempWayPoint>(); tw != nullptr; tw = bbAfter(tw)) {
		if (tw->roomtemplate == r->roomTemplate) {
			CreateWaypoint(r->x + tw->x, r->y + tw->y, r->z + tw->z, nullptr, r);
		}
	}

	if (r->roomTemplate->TempTriggerboxAmount > 0) {
		r->TriggerboxAmount = r->roomTemplate->TempTriggerboxAmount;
		for (i = 0; i <= r->TriggerboxAmount - 1; i++) {
			r->Triggerbox[i] = CopyEntity(r->roomTemplate->TempTriggerbox[i], r->obj);
			r->TriggerboxName[i] = r->roomTemplate->TempTriggerboxName[i];
			DebugLog("Triggerbox found: " + bbStr(i));
			DebugLog("Triggerbox " + bbStr(i) + " name: " + r->TriggerboxName[i]);
		}
	}

	for (i = 0; i <= MaxRoomEmitters - 1; i++) {
		if (r->roomTemplate->TempSoundEmitter[i] != 0) {
			r->SoundEmitterObj[i] = CreatePivot(r->obj);
			PositionEntity(r->SoundEmitterObj[i], r->x + r->roomTemplate->TempSoundEmitterX[i], r->y + r->roomTemplate->TempSoundEmitterY[i], r->z + r->roomTemplate->TempSoundEmitterZ[i], 1);
			EntityParent(r->SoundEmitterObj[i], r->obj);

			r->SoundEmitter[i] = r->roomTemplate->TempSoundEmitter[i];
			r->SoundEmitterRange[i] = r->roomTemplate->TempSoundEmitterRange[i];
		}
	}

	CatchErrors("FillRoom (" + r->roomTemplate->Name + ")");
}
