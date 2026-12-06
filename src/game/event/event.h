#pragma once

// ---- Main.bb

// -------------------------------------  Events --------------------------------------------------------------

struct Events : bbObj {
	std::string EventName;
	bbRef<Rooms> room;

	float EventState = 0.0f, EventState2 = 0.0f, EventState3 = 0.0f;
	int SoundCHN = 0, SoundCHN2 = 0;
	int Sound = 0, Sound2 = 0;
	int SoundCHN_isStream = 0, SoundCHN2_isStream = 0;

	std::string EventStr;

	int img = 0;
};

bbRef<Events> CreateEvent(std::string eventname, std::string roomname, int id, float prob = 0.0f);
void InitEvents();
void UpdateEvents();
void UpdateDimension1499();
void UpdateEndings();
void RemoveEvent(bbRef<Events> e);
void QuickLoadEvents();
