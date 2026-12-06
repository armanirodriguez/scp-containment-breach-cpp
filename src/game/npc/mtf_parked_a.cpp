#include "game.h"

int UpdateMTF() {
	if (PlayerRoom->RoomTemplate->Name == "gateaentrance") return 0;

	bbRef<Rooms> r;
	bbRef<NPCs> n;
	float dist = 0.0f;
	int i = 0;

	// mtf ei viela spawnannut, spawnataan jos pelaaja menee tarpeeksi lahelle gate b:ta
	if (bbEq(MTFtimer, 0.0f)) {
		if (Rand(30) == 1 && PlayerRoom->RoomTemplate->Name != "dimension1499") {
			bbRef<Rooms> entrance = nullptr;
			for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
				if (Lower(r->RoomTemplate->Name) == "gateaentrance") {
					entrance = r;
					break;
				}
			}

			if (entrance != nullptr) {
				if (bbAbs(EntityZ(entrance->obj) - EntityZ(Collider)) < 30.0f) {
					// If PlayerRoom\RoomTemplate\Name<>"room860" And PlayerRoom\RoomTemplate\Name<>"pocketdimension" Then
					if (PlayerInReachableRoom()) {
						// PlaySound_Strict LoadTempSound("SFX\Character\MTF\Announc.ogg")
						PlayAnnouncement("SFX\\Character\\MTF\\Announc.ogg");
					}

					MTFtimer = FPSfactor;
					bbRef<NPCs> leader;
					for (i = 0; i <= 2; i++) {
						n = CreateNPC(NPCtypeMTF, EntityX(entrance->obj) + 0.3f * float(i - 1), 1.0f, EntityZ(entrance->obj) + 8.0f);

						if (i == 0) {
							leader = n;
						} else {
							n->MTFLeader = leader;
						}

						n->PrevX = float(i);
					}
				}
			}
		}
	} else {
		if (MTFtimer <= 8400.0f) { // 70*120
			MTFtimer += FPSfactor;
		} else if (MTFtimer > 8400.0f && MTFtimer < 10000.0f) {
			if (PlayerInReachableRoom()) {
				PlayAnnouncement("SFX\\Character\\MTF\\AnnouncAfter1.ogg");
			}
			MTFtimer = 10000.0f;
		} else if (MTFtimer >= 10000.0f && MTFtimer <= 18400.0f) { // 70*120
			MTFtimer += FPSfactor;
		} else if (MTFtimer > 18400.0f && MTFtimer < 20000.0f) {
			if (PlayerInReachableRoom()) {
				PlayAnnouncement("SFX\\Character\\MTF\\AnnouncAfter2.ogg");
			}
			MTFtimer = 20000.0f;
		} else if (MTFtimer >= 20000.0f && MTFtimer <= 24200.0f) { // 70*120
			MTFtimer += FPSfactor;
		} else if (MTFtimer > 24200.0f && MTFtimer < 25000.0f) {
			if (PlayerInReachableRoom()) {
				// If the player has an SCP in their inventory play special voice line.
				for (i = 0; i <= MaxItemAmount - 1; i++) {
					if (Inventory(i) != nullptr) {
						if ((Left(Inventory(i)->itemtemplate->name, 4) == "SCP-") & (Left(Inventory(i)->itemtemplate->name, 7) != "SCP-035") & int(Left(Inventory(i)->itemtemplate->name, 7) != "SCP-093")) {
							PlayAnnouncement("SFX\\Character\\MTF\\ThreatAnnouncPossession.ogg");
							MTFtimer = 25000.0f;
							return 0;
							break;
						}
					}
				}

				PlayAnnouncement("SFX\\Character\\MTF\\ThreatAnnounc" + bbStr(Rand(1, 3)) + ".ogg");
			}
			MTFtimer = 25000.0f;

		} else if (MTFtimer >= 25000.0f && MTFtimer <= 29200.0f) { // 70*120
			MTFtimer += FPSfactor;
		} else if (MTFtimer > 29200.0f && MTFtimer < 30000.0f) {
			if (PlayerInReachableRoom()) {
				PlayAnnouncement("SFX\\Character\\MTF\\ThreatAnnouncFinal.ogg");
			}
			MTFtimer = 30000.0f;
		}
	}

	return 0;
}
