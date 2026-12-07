#include "game.h"

bbRef<Event> CreateEvent(std::string eventname, std::string roomname, int id, float prob) {
	// roomname = the name of the room(s) you want the event to be assigned to

	// the id-variable determines which of the rooms the event is assigned to,
	// 0 will assign it to the first generated room, 1 to the second, etc

	// the prob-variable can be used to randomly assign events into some rooms
	// 0.5 means that there's a 50% chance that event is assigned to the rooms
	// 1.0 means that the event is assigned to every room
	// the id-variable is ignored if prob <> 0.0

	int i = 0, temp = 0;
	bbRef<Event> e, e2;
	bbRef<Room> r;

	if (bbEq(prob, 0.0f)) {
		for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
			if (roomname == "" || roomname == r->roomTemplate->Name) {
				temp = 0;
				for (e2 = bbFirst<Event>(); e2 != nullptr; e2 = bbAfter(e2)) {
					if (e2->room == r) {
						temp = 1;
						break;
					}
				}

				i++;
				if (i >= id && temp == 0) {
					e = bbNew<Event>();
					e->EventName = eventname;
					e->room = r;
					return e;
				}
			}
		}
	} else {
		for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
			if (roomname == "" || roomname == r->roomTemplate->Name) {
				temp = 0;
				for (e2 = bbFirst<Event>(); e2 != nullptr; e2 = bbAfter(e2)) {
					if (e2->room == r) {
						temp = 1;
						break;
					}
				}

				if (Rnd(0.0f, 1.0f) < prob && temp == 0) {
					e = bbNew<Event>();
					e->EventName = eventname;
					e->room = r;
				}
			}
		}
	}

	return nullptr;
}

void InitEvents() {
	bbRef<Event> e;

	CreateEvent("173", "173", 0);
	CreateEvent("alarm", "start", 0);

	CreateEvent("pocketdimension", "pocketdimension", 0);

	// there's a 7% chance that 106 appears in the rooms named "tunnel"
	CreateEvent("tunnel106", "tunnel", 0, 0.07f + 0.1f * float(SelectedDifficulty->aggressiveNPCs));

	// the chance for 173 appearing in the first lockroom is about 66%
	// there's a 30% chance that it appears in the later lockrooms
	if (Rand(3) < 3) CreateEvent("lockroom173", "lockroom", 0);
	CreateEvent("lockroom173", "lockroom", 0, 0.3f + 0.5f * float(SelectedDifficulty->aggressiveNPCs));

	CreateEvent("room2trick", "room2", 0, 0.15f);

	CreateEvent("1048a", "room2", 0, 1.0f);

	CreateEvent("room2storage", "room2storage", 0);

	// 096 spawns in the first (and last) lockroom2
	CreateEvent("lockroom096", "lockroom2", 0);

	CreateEvent("endroom106", "endroom", Rand(0, 1));

	CreateEvent("room2poffices2", "room2poffices2", 0);

	CreateEvent("room2fan", "room2_2", 0, 1.0f);

	CreateEvent("room2elevator2", "room2elevator", 0);
	CreateEvent("room2elevator", "room2elevator", Rand(1, 2));

	CreateEvent("room3storage", "room3storage", 0, 0.0f);

	CreateEvent("tunnel2smoke", "tunnel2", 0, 0.2f);
	CreateEvent("tunnel2", "tunnel2", Rand(0, 2), 0.0f);
	CreateEvent("tunnel2", "tunnel2", 0, 0.2f * float(SelectedDifficulty->aggressiveNPCs));

	// 173 appears in half of the "room2doors" -rooms
	CreateEvent("room2doors173", "room2doors", 0, 0.5f + 0.4f * float(SelectedDifficulty->aggressiveNPCs));

	// the anomalous duck in room2offices2-rooms
	CreateEvent("room2offices2", "room2offices2", 0, 0.7f);

	CreateEvent("room2closets", "room2closets", 0);

	CreateEvent("room2cafeteria", "room2cafeteria", 0);

	CreateEvent("room3pitduck", "room3pit", 0);
	CreateEvent("room3pit1048", "room3pit", 1);

	// the event that causes the door to open by itself in room2offices3
	CreateEvent("room2offices3", "room2offices3", 0, 1.0f);

	CreateEvent("room2servers", "room2servers", 0);

	CreateEvent("room3servers", "room3servers", 0);
	CreateEvent("room3servers", "room3servers2", 0);

	// the dead guard
	CreateEvent("room3tunnel", "room3tunnel", 0, 0.08f);

	CreateEvent("room4", "room4", 0);

	if (Rand(5) < 5) {
		switch (Rand(3)) {
			case 1: {
				CreateEvent("682roar", "tunnel", Rand(0, 2), 0.0f);
				break;
			}
			case 2: {
				CreateEvent("682roar", "room3pit", Rand(0, 2), 0.0f);
				break;
			}
			case 3: {
				// CreateEvent("682roar", "room2offices", 0, 0)
				CreateEvent("682roar", "room2z3", 0, 0.0f);
				break;
			}
		}
	}

	CreateEvent("testroom173", "room2testroom2", 0, 1.0f);

	CreateEvent("room2tesla", "room2tesla", 0, 0.9f);

	CreateEvent("room2nuke", "room2nuke", 0, 0.0f);

	if (Rand(5) < 5) {
		CreateEvent("coffin106", "coffin", 0, 0.0f);
	} else {
		CreateEvent("coffin", "coffin", 0, 0.0f);
	}

	CreateEvent("checkpoint", "checkpoint1", 0, 1.0f);
	CreateEvent("checkpoint", "checkpoint2", 0, 1.0f);

	CreateEvent("room3door", "room3", 0, 0.1f);
	CreateEvent("room3door", "room3tunnel", 0, 0.1f);

	if (Rand(2) == 1) {
		CreateEvent("106victim", "room3", Rand(1, 2));
		CreateEvent("106sinkhole", "room3_2", Rand(2, 3));
	} else {
		CreateEvent("106victim", "room3_2", Rand(1, 2));
		CreateEvent("106sinkhole", "room3", Rand(2, 3));
	}
	CreateEvent("106sinkhole", "room4", Rand(1, 2));

	CreateEvent("room079", "room079", 0, 0.0f);

	CreateEvent("room049", "room049", 0, 0.0f);

	CreateEvent("room012", "room012", 0, 0.0f);

	CreateEvent("room035", "room035", 0, 0.0f);

	CreateEvent("008", "008", 0, 0.0f);

	CreateEvent("room106", "room106", 0, 0.0f);

	CreateEvent("pj", "roompj", 0, 0.0f);

	CreateEvent("914", "914", 0, 0.0f);

	CreateEvent("buttghost", "room2toilets", 0, 0.0f);
	CreateEvent("toiletguard", "room2toilets", 1, 0.0f);

	CreateEvent("room2pipes106", "room2pipes", Rand(0, 3));

	CreateEvent("room2pit", "room2pit", 0, 0.4f + 0.4f * float(SelectedDifficulty->aggressiveNPCs));

	CreateEvent("testroom", "testroom", 0);

	CreateEvent("room2tunnel", "room2tunnel", 0);

	CreateEvent("room2ccont", "room2ccont", 0);

	CreateEvent("gateaentrance", "gateaentrance", 0);
	CreateEvent("gatea", "gatea", 0);
	CreateEvent("exit1", "exit1", 0);

	CreateEvent("room205", "room205", 0);

	CreateEvent("room860", "room860", 0);

	CreateEvent("room966", "room966", 0);

	CreateEvent("room1123", "room1123", 0, 0.0f);
	// CreateEvent("room2test1074","room2test1074",0)
	// CreateEvent("room038","room038",0,0)
	// CreateEvent("room009","room009",0,0)
	// CreateEvent("medibay", "medibay", 0)
	// CreateEvent("room409", "room409", 0)
	// CreateEvent("room178", "room178", 0)
	// CreateEvent("room020", "room020", 0)
	CreateEvent("room2tesla", "room2tesla_lcz", 0, 0.9f);
	CreateEvent("room2tesla", "room2tesla_hcz", 0, 0.9f);

	// New Events in SCP:CB Version 1.3 - ENDSHN
	CreateEvent("room4tunnels", "room4tunnels", 0);
	CreateEvent("room_gw", "room2gw", 0, 1.0f);
	CreateEvent("dimension1499", "dimension1499", 0);
	CreateEvent("room1162", "room1162", 0);
	CreateEvent("room2scps2", "room2scps2", 0);
	CreateEvent("room_gw", "room3gw", 0, 1.0f);
	CreateEvent("room2sl", "room2sl", 0);
	CreateEvent("medibay", "medibay", 0);
	CreateEvent("room2shaft", "room2shaft", 0);
	CreateEvent("room1lifts", "room1lifts", 0);

	CreateEvent("room2gw_b", "room2gw_b", Rand(0, 1));

	CreateEvent("096spawn", "room4pit", 0, 0.6f + 0.2f * float(SelectedDifficulty->aggressiveNPCs));
	CreateEvent("096spawn", "room3pit", 0, 0.6f + 0.2f * float(SelectedDifficulty->aggressiveNPCs));
	CreateEvent("096spawn", "room2pipes", 0, 0.4f + 0.2f * float(SelectedDifficulty->aggressiveNPCs));
	CreateEvent("096spawn", "room2pit", 0, 0.5f + 0.2f * float(SelectedDifficulty->aggressiveNPCs));
	CreateEvent("096spawn", "room3tunnel", 0, 0.6f + 0.2f * float(SelectedDifficulty->aggressiveNPCs));
	CreateEvent("096spawn", "room4tunnels", 0, 0.7f + 0.2f * float(SelectedDifficulty->aggressiveNPCs));
	CreateEvent("096spawn", "tunnel", 0, 0.6f + 0.2f * float(SelectedDifficulty->aggressiveNPCs));
	CreateEvent("096spawn", "tunnel2", 0, 0.4f + 0.2f * float(SelectedDifficulty->aggressiveNPCs));
	CreateEvent("096spawn", "room3z2", 0, 0.7f + 0.2f * float(SelectedDifficulty->aggressiveNPCs));

	CreateEvent("room2pit", "room2_4", 0, 0.4f + 0.4f * float(SelectedDifficulty->aggressiveNPCs));

	CreateEvent("room2offices035", "room2offices", 0);

	CreateEvent("room2pit106", "room2pit", 0, 0.07f + 0.1f * float(SelectedDifficulty->aggressiveNPCs));

	CreateEvent("room1archive", "room1archive", 0, 1.0f);
}

void RemoveEvent(bbRef<Event> e) {
	if (e->Sound != 0) FreeSound_Strict(e->Sound);
	if (e->Sound2 != 0) FreeSound_Strict(e->Sound2);
	if (e->img != 0) FreeImage(e->img);
	bbDelete(e);
}

void QuickLoadEvents() {
	Game &g = game(); // what the quick-load handlers receive
	CatchErrors("Uncaught (QuickLoadEvents)");

	if (QuickLoad_CurrEvent == nullptr) {
		QuickLoadPercent = -1;
		return;
	}

	bbRef<Event> e = QuickLoad_CurrEvent;

	bbRef<Room> r;
	bbRef<SecurityCam> sc, sc2;
	float scale = 0.0f;
	int pvt = 0;
	QuickLoadScratch s;
	bbRef<Npc> &n = s.n;
	int tex = 0;
	int &i = s.i;
	float &x = s.x;
	float &z = s.z;

	// might be a good idea to use QuickLoadPercent to determine the "steps" of the loading process
	// instead of magic values in e\eventState and e\eventStr

	if (core::coverage::on() && core::get(e)) core::coverage::hit("quickload", e->EventName);
	if (const EventType *type = g.reg.events.find(e->EventName); type != nullptr && type->quickLoad) type->quickLoad(e, g, s);

	CatchErrors("QuickLoadEvents " + e->EventName);
}
