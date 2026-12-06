#include "game.h"

void UpdateCheckpointMonitors(int numb) {
	std::string name;
	int i = 0, sf = 0, b = 0, t1 = 0;
	int entity = 0;

	if (numb == 0) {
		entity = Monitor2;
		UpdateCheckpoint1 = 1;
	} else {
		entity = Monitor3;
		UpdateCheckpoint2 = 1;
	}

	for (i = 2; i <= CountSurfaces(entity); i++) {
		sf = GetSurface(entity, i);
		b = GetSurfaceBrush(sf);
		if (b != 0) {
			t1 = GetBrushTexture(b, 0);
			if (t1 != 0) {
				name = StripPath(TextureName(t1));
				if (Lower(name) != "monitortexture.jpg") {
					if (numb == 0) {
						if (MonitorTimer < 50.0f) {
							BrushTexture(b, MonitorTexture2, 0, 0);
						} else {
							BrushTexture(b, MonitorTexture4, 0, 0);
						}
					} else {
						if (MonitorTimer2 < 50.0f) {
							BrushTexture(b, MonitorTexture2, 0, 0);
						} else {
							BrushTexture(b, MonitorTexture3, 0, 0);
						}
					}
					PaintSurface(sf, b);
				}
				if (name != "") FreeTexture(t1);
			}
			FreeBrush(b);
		}
	}
}

void TurnCheckpointMonitorsOff(int numb) {
	std::string name;
	int i = 0, sf = 0, b = 0, t1 = 0;
	int entity = 0;

	if (numb == 0) {
		entity = Monitor2;
		UpdateCheckpoint1 = 0;
		MonitorTimer = 0.0f;
	} else {
		entity = Monitor3;
		UpdateCheckpoint2 = 0;
		MonitorTimer2 = 0.0f;
	}

	for (i = 2; i <= CountSurfaces(entity); i++) {
		sf = GetSurface(entity, i);
		b = GetSurfaceBrush(sf);
		if (b != 0) {
			t1 = GetBrushTexture(b, 0);
			if (t1 != 0) {
				name = StripPath(TextureName(t1));
				if (Lower(name) != "monitortexture.jpg") {
					BrushTexture(b, MonitorTextureOff, 0, 0);
					PaintSurface(sf, b);
				}
				if (name != "") FreeTexture(t1);
			}
			FreeBrush(b);
		}
	}
}

void TimeCheckpointMonitors() {
	if (UpdateCheckpoint1) {
		if (MonitorTimer < 100.0f) {
			MonitorTimer = Min(MonitorTimer + FPSfactor, 100.0f);
		} else {
			MonitorTimer = 0.0f;
		}
	}
	if (UpdateCheckpoint2) {
		if (MonitorTimer2 < 100.0f) {
			MonitorTimer2 = Min(MonitorTimer2 + FPSfactor, 100.0f);
		} else {
			MonitorTimer2 = 0.0f;
		}
	}
}
