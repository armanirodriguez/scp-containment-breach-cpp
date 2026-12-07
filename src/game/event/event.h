#pragma once

// ---- Main.bb

// -------------------------------------  Events --------------------------------------------------------------

struct Event : bbObj {
	std::string EventName;
	bbRef<Room> room;

	float EventState = 0.0f, EventState2 = 0.0f, EventState3 = 0.0f;
	eng::Channel SoundCHN, SoundCHN2;
	audio::SoundId Sound, Sound2;
	int SoundCHN_isStream = 0, SoundCHN2_isStream = 0;

	std::string EventStr;

	eng::Image img;
};

bbRef<Event> CreateEvent(std::string eventname, std::string roomname, int id, float prob = 0.0f);
void InitEvents();
void UpdateEvents();
void UpdateDimension1499();
void UpdateEndings();
void RemoveEvent(bbRef<Event> e);
void QuickLoadEvents();
