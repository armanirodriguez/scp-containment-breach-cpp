#include "game.h"

bbRef<WayPoints> CreateWaypoint(float x, float y, float z, bbRef<Doors> door, bbRef<Rooms> room) {
	bbRef<WayPoints> w;

	w = bbNew<WayPoints>();

	if (1) {
		w->obj = CreatePivot();
		PositionEntity(w->obj, x, y, z);
	} else {
		w->obj = CreateSprite();
		PositionEntity(w->obj, x, y, z);
		ScaleSprite(w->obj, 0.15f, 0.15f);
		EntityTexture(w->obj, LightSpriteTex(0));
		EntityBlend(w->obj, 3);
	}

	EntityParent(w->obj, room->obj);

	w->room = room;
	w->door = door;

	return w;
}

void InitWayPoints(int loadingstart) {
	int temper = 0, number = 0, iter = 0, i = 0, n = 0, tline = 0;
	float amount = 0.0f;

	bbRef<Doors> d;
	bbRef<WayPoints> w, w2;
	bbRef<Rooms> r, ClosestRoom;

	float x = 0.0f, y = 0.0f, z = 0.0f;

	temper = MilliSecs();

	float dist = 0.0f, dist2 = 0.0f;

	for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
		if (d->obj != 0) HideEntity(d->obj);
		if (d->obj2 != 0) HideEntity(d->obj2);
		if (d->frameobj != 0) HideEntity(d->frameobj);

		if (d->room == nullptr) {
			ClosestRoom = nullptr;
			dist = 30.0f;
			for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
				x = bbAbs(EntityX(r->obj, 1) - EntityX(d->frameobj, 1));
				if (x < 20.0f) {
					z = bbAbs(EntityZ(r->obj, 1) - EntityZ(d->frameobj, 1));
					if (z < 20.0f) {
						dist2 = x * x + z * z;
						if (dist2 < dist) {
							ClosestRoom = r;
							dist = dist2;
						}
					}
				}
			}
		} else {
			ClosestRoom = d->room;
		}

		if (!d->DisableWaypoint) CreateWaypoint(EntityX(d->frameobj, 1), EntityY(d->frameobj, 1) + 0.18f, EntityZ(d->frameobj, 1), d, ClosestRoom);
	}

	amount = 0.0f;
	for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
		EntityPickMode(w->obj, 1, 1);
		EntityRadius(w->obj, 0.2f);
		amount += 1.0f;
	}

	// pvt = CreatePivot()

	number = 0;
	iter = 0;
	for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
		number++;
		iter++;
		if (iter == 20) {
			DrawLoading(bbInt(float(loadingstart) + Floor(35.0f / amount * float(number))));
			iter = 0;
		}

		w2 = bbAfter(w);

		int canCreateWayPoint = 0;

		while (w2 != nullptr) {
			if (w->room == w2->room || w->door != nullptr || w2->door != nullptr) {
				dist = EntityDistance(w->obj, w2->obj); // ;Sqr(x*x+y*y+z*z)

				if (bbEq(w->room->MaxWayPointY, 0.0f) || bbEq(w2->room->MaxWayPointY, 0.0f)) {
					canCreateWayPoint = 1;
				} else {
					if (bbAbs(EntityY(w->obj) - EntityY(w2->obj)) <= w->room->MaxWayPointY) {
						canCreateWayPoint = 1;
					}
				}

				if (dist < 7.0f) {
					if (canCreateWayPoint) {
						if (EntityVisible(w->obj, w2->obj)) { // e=w2\obj Then
							for (i = 0; i <= 4; i++) {
								if (w->connected[i] == nullptr) {
									w->connected[i] = w2;
									w->dist[i] = dist;
									break;
								}
							}

							for (n = 0; n <= 4; n++) {
								if (w2->connected[n] == nullptr) {
									w2->connected[n] = w;
									w2->dist[n] = dist;
									break;
								}
							}
						}
					}
				}
			}
			w2 = bbAfter(w2);
		}
	}

	// FreeEntity pvt

	for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
		if (d->obj != 0) ShowEntity(d->obj);
		if (d->obj2 != 0) ShowEntity(d->obj2);
		if (d->frameobj != 0) ShowEntity(d->frameobj);
	}

	for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
		EntityPickMode(w->obj, 0, 0);
		EntityRadius(w->obj, 0.0f);

		for (i = 0; i <= 4; i++) {
			if (w->connected[i] != nullptr) {
				tline = CreateLine(EntityX(w->obj, 1), EntityY(w->obj, 1), EntityZ(w->obj, 1), EntityX(w->connected[i]->obj, 1), EntityY(w->connected[i]->obj, 1), EntityZ(w->connected[i]->obj, 1));
				EntityColor(tline, 255.0f, 0.0f, 0.0f);
				EntityParent(tline, w->obj);
			}
		}
	}

	DebugLog("InitWaypoints() - " + bbStr(MilliSecs2() - temper));
}

void RemoveWaypoint(bbRef<WayPoints> w) {
	FreeEntity(w->obj);
	bbDelete(w);
}

bbArray<int> MapF;
bbArray<int> MapG;
bbArray<int> MapH;
bbArray<int> MapState;
bbArray<int> MapParent;
int FindPath(bbRef<NPCs> n, float x, float y, float z) {
	int i = 0;
	bbRef<WayPoints> smallest;
	float gtemp = 0.0f;

	DebugLog("findpath: " + bbStr(n->NPCtype));

	int temp = 0;
	float dist = 0.0f, dist2 = 0.0f;
	float xtemp = 0.0f, ytemp = 0.0f, ztemp = 0.0f;

	bbRef<WayPoints> w, StartPoint, EndPoint;

	int StartX = bbInt(Floor(EntityX(n->Collider, 1) / 8.0f + 0.5f)), StartZ = bbInt(Floor(EntityZ(n->Collider, 1) / 8.0f + 0.5f));

	int EndX = bbInt(Floor(x / 8.0f + 0.5f)), EndZ = bbInt(Floor(z / 8.0f + 0.5f));

	int CurrX = 0, CurrZ = 0;

	// pathstatus = 0, route hasn't been searched for yet
	// pathstatus = 1, route found
	// pathstatus = 2, route not found (target unreachable)

	for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
		w->state = 0;
		w->Fcost = 0.0f;
		w->Gcost = 0.0f;
		w->Hcost = 0.0f;
	}

	n->PathStatus = 0;
	n->PathLocation = 0;
	for (i = 0; i <= 19; i++) {
		n->Path[i] = nullptr;
	}

	int pvt = CreatePivot();
	PositionEntity(pvt, x, y, z, 1);

	temp = CreatePivot();
	PositionEntity(temp, EntityX(n->Collider, 1), EntityY(n->Collider, 1) + 0.15f, EntityZ(n->Collider, 1));

	dist = 350.0f;
	for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
		xtemp = EntityX(w->obj, 1) - EntityX(temp, 1);
		// If xtemp < 8.0 Then
		ztemp = EntityZ(w->obj, 1) - EntityZ(temp, 1);
		// If ztemp < 8.0 Then
		ytemp = EntityY(w->obj, 1) - EntityY(temp, 1);
		// If ytemp < 8.0 Then
		dist2 = xtemp * xtemp + ytemp * ytemp + ztemp * ztemp;
		if (dist2 < dist) {
			// prefer waypoints that are visible
			if (!EntityVisible(w->obj, temp)) dist2 *= 3.0f;
			if (dist2 < dist) {
				dist = dist2;
				StartPoint = w;
			}
		}
		// EndIf
		// EndIf
		// EndIf
	}
	DebugLog("DIST: " + bbStr(dist));

	FreeEntity(temp);

	if (StartPoint == nullptr) return 2;
	StartPoint->state = 1;

	// If EndPoint = Null Then
	EndPoint = nullptr;
	dist = 400.0f;
	for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
		xtemp = EntityX(pvt, 1) - EntityX(w->obj, 1);
		// If xtemp =< 8.0 Then
		ztemp = EntityZ(pvt, 1) - EntityZ(w->obj, 1);
		// If ztemp =< 8 Then
		ytemp = EntityY(pvt, 1) - EntityY(w->obj, 1);
		dist2 = xtemp * xtemp + ytemp * ytemp + ztemp * ztemp;

		if (dist2 < dist) { // And EntityVisible(w\obj, pvt)
			dist = dist2;
			EndPoint = w;
		}
		// EndIf
		// EndIf
	}
	// EndIf

	FreeEntity(pvt);

	if (EndPoint == StartPoint) {
		if (dist < 0.4f) {
			return 0;
		} else {
			n->Path[0] = EndPoint;
			return 1;
		}
	}
	if (EndPoint == nullptr) return 2;

	// aloitus- ja lopetuspisteet l?ydetty, aletaan etsi? reitti?

	do {
		temp = 0;
		smallest = nullptr;
		dist = 10000.0f;
		for (w = bbFirst<WayPoints>(); w != nullptr; w = bbAfter(w)) {
			if (w->state == 1) {
				temp = 1;
				if (w->Fcost < dist) {
					dist = w->Fcost;
					smallest = w;
				}
			}
		}

		if (smallest != nullptr) {
			w = smallest;
			w->state = 2;

			for (i = 0; i <= 4; i++) {
				if (w->connected[i] != nullptr) {
					if (w->connected[i]->state < 2) {
						if (w->connected[i]->state == 1) { // open list
							gtemp = w->Gcost + w->dist[i];
							if (n->NPCtype == NPCtypeMTF) {
								if (w->connected[i]->door == nullptr) gtemp += 0.5f;
							}
							if (gtemp < w->connected[i]->Gcost) { // parempi reitti -> overwrite
								w->connected[i]->Gcost = gtemp;
								w->connected[i]->Fcost = w->connected[i]->Gcost + w->connected[i]->Hcost;
								w->connected[i]->parent = w;
							}
						} else {
							w->connected[i]->Hcost = bbAbs(EntityX(w->connected[i]->obj, 1) - EntityX(EndPoint->obj, 1)) + bbAbs(EntityZ(w->connected[i]->obj, 1) - EntityZ(EndPoint->obj, 1));
							gtemp = w->Gcost + w->dist[i];
							if (n->NPCtype == NPCtypeMTF) {
								if (w->connected[i]->door == nullptr) gtemp += 0.5f;
							}
							w->connected[i]->Gcost = gtemp;
							w->connected[i]->Fcost = w->Gcost + w->Hcost;
							w->connected[i]->parent = w;
							w->connected[i]->state = 1;
						}
					}
				}
			}
		} else { // open listilt? ei l?ytynyt mit??n
			if (EndPoint->state > 0) {
				StartPoint->parent = nullptr;
				EndPoint->state = 2;
				break;
			}
		}

		if (EndPoint->state > 0) {
			StartPoint->parent = nullptr;
			EndPoint->state = 2;
			break;
		}

	} while (temp != 0);

	if (EndPoint->state > 0) {
		bbRef<WayPoints> currpoint = EndPoint;
		bbRef<WayPoints> twentiethpoint = EndPoint;

		int length = 0;
		do {
			length++;
			currpoint = currpoint->parent;
			if (length > 20) {
				twentiethpoint = twentiethpoint->parent;
			}
		} while (currpoint != nullptr);

		currpoint = EndPoint;
		while (twentiethpoint != nullptr) {
			length = bbInt(Min(float(length - 1), 19.0f));
			twentiethpoint = twentiethpoint->parent;
			n->Path[length] = twentiethpoint;
		}

		return 1;
	} else {
		DebugLog("FUNCTION FindPath() - no route found");
		return 2;
	}

	return 0;
}
int CreateLine(float x1, float y1, float z1, float x2, float y2, float z2, int mesh) {
	int surf = 0, verts = 0;

	if (mesh == 0) {
		mesh = CreateMesh();
		EntityFX(mesh, 16);
		surf = CreateSurface(mesh);
		verts = 0;

		AddVertex(surf, x1, y1, z1, 0.0f, 0.0f);
	} else {
		surf = GetSurface(mesh, 1);
		verts = CountVertices(surf) - 1;
	}

	AddVertex(surf, (x1 + x2) / 2.0f, (y1 + y2) / 2.0f, (z1 + z2) / 2.0f, 0.0f, 0.0f);
	// you could skip creating the above vertex and change the line below to
	// AddTriangle surf,verts,verts+1,verts+0
	// so your line mesh would use less vertices, the drawback is that some videocards (like the matrox g400)
	// aren't able to create a triangle with 2 vertices. so, it's your call :)
	AddVertex(surf, x2, y2, z2, 1.0f, 0.0f);

	AddTriangle(surf, verts, verts + 2, verts + 1);

	return mesh;
}
