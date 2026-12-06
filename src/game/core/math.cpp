#include "game.h"

std::string f2s(float n, int count) {
	return Left(bbStr(n), Len(bbStr(bbInt(n))) + count + 1);
}

// --------------------------------------- math -------------------------------------------------------

int GenerateSeedNumber(const std::string &seed) {
	int i = 0;
	int temp = 0;
	int shift = 0;
	for (i = 1; i <= Len(seed); i++) {
		temp = temp ^ bbShl(Asc(Mid(seed, i, 1)), shift);
		shift = (shift + 1) % 24;
	}
	return temp;
}

float Distance(float x1, float y1, float x2, float y2) {
	float x = x2 - x1, y = y2 - y1;
	return Sqr(x * x + y * y);
}

float CurveValue(float number, float old, float smooth) {
	if (bbEq(FPSfactor, 0.0f)) return old;

	if (number < old) {
		return Max(old + (number - old) * (1.0f / smooth * FPSfactor), number);
	} else {
		return Min(old + (number - old) * (1.0f / smooth * FPSfactor), number);
	}
	return 0.0f;
}

float CurveAngle(float val, float old, float smooth) {
	if (bbEq(FPSfactor, 0.0f)) return old;

	float diff = WrapAngle(val) - WrapAngle(old);
	if (diff > 180.0f) diff -= 360.0f;
	if (diff < -180.0f) diff += 360.0f;
	return WrapAngle(old + diff * (1.0f / smooth * FPSfactor));
}

float WrapAngle(float angle) {
	if (bbEq(angle, INFINITY_)) return 0.0f;
	while (angle < 0.0f) {
		angle += 360.0f;
	}
	while (angle >= 360.0f) {
		angle -= 360.0f;
	}
	return angle;
}

float GetAngle(float x1, float y1, float x2, float y2) {
	return ATan2(y2 - y1, x2 - x1);
}

int CircleToLineSegIsect(float cx, float cy, float r, float l1x, float l1y, float l2x, float l2y) {
	// Palauttaa:
	//  True (1) kun:
	//      Ympyra [keskipiste = (cx, cy): sade = r]
	//      leikkaa janan, joka kulkee pisteiden (l1x, l1y) & (l2x, l2y) kaitta
	//  False (0) muulloin

	// Ympyran keskipisteen ja (ainakin toisen) janan paatepisteen etaisyys < r
	// -> leikkaus
	if (Distance(cx, cy, l1x, l1y) <= r) {
		return 1;
	}

	if (Distance(cx, cy, l2x, l2y) <= r) {
		return 1;
	}

	// Vektorit (janan vektori ja vektorit janan paatepisteista ympyran keskipisteeseen)
	float SegVecX = l2x - l1x;
	float SegVecY = l2y - l1y;

	float PntVec1X = cx - l1x;
	float PntVec1Y = cy - l1y;

	float PntVec2X = cx - l2x;
	float PntVec2Y = cy - l2y;

	// Em. vektorien pistetulot
	float dp1 = SegVecX * PntVec1X + SegVecY * PntVec1Y;
	float dp2 = -SegVecX * PntVec2X - SegVecY * PntVec2Y;

	// Tarkistaa onko toisen pistetulon arvo 0
	// tai molempien merkki sama
	if (bbEq(dp1, 0.0f) || bbEq(dp2, 0.0f)) {
	} else if ((dp1 > 0.0f && dp2 > 0.0f) || (dp1 < 0.0f && dp2 < 0.0f)) {
	} else {
		// Ei kumpikaan -> ei leikkausta
		return 0;
	}

	// Janan paatepisteiden kautta kulkevan suoran ;yhtalo; (ax + by + c = 0)
	float a = (l2y - l1y) / (l2x - l1x);
	float b = -1.0f;
	float c = -(l2y - l1y) / (l2x - l1x) * l1x + l1y;

	// Ympyran keskipisteen etaisyys suorasta
	float d = bbAbs(a * cx + b * cy + c) / Sqr(a * a + b * b);

	// Ympyra on liian kaukana
	// -> ei leikkausta
	if (d > r) return 0;

	// Local kateetin_pituus# = Cos(angle) * hyp

	// Jos paastaan tanne saakka, ympyra ja jana leikkaavat (tai ovat sisakkain)
	return 1;
}

float Min(float a, float b) {
	if (a < b) {
		return a;
	} else {
		return b;
	}
	return 0.0f;
}

float Max(float a, float b) {
	if (a > b) {
		return a;
	} else {
		return b;
	}
	return 0.0f;
}

float point_direction(float x1, float z1, float x2, float z2) {
	float dx = 0.0f, dz = 0.0f;
	dx = x1 - x2;
	dz = z1 - z2;
	return ATan2(dz, dx);
}

float point_distance(float x1, float z1, float x2, float z2) {
	float dx = 0.0f, dy = 0.0f;
	dx = x1 - x2;
	dy = z1 - z2;
	return Sqr(dx * dx + dy * dy);
}

float angleDist(float a0, float a1) {
	float b = a0 - a1;
	float bb = 0.0f;
	if (b < -180.0f) {
		bb = b + 360.0f;
	} else if (b > 180.0f) {
		bb = b - 360.0f;
	} else {
		bb = b;
	}
	return bb;
}

float Inverse(float number) {
	return 1.0f - number;
}

float Rnd_Array(float numb1, float numb2, float Array1, float Array2) {
	int whatarray = Rand(1, 2);

	if (whatarray == 1) {
		return Rnd(Array1, numb1);
	} else {
		return Rnd(numb2, Array2);
	}

	return 0.0f;
}

// --------------------------------------- MakeCollBox -functions -------------------------------------------------------

// Create a collision box For a mesh entity taking into account entity scale
// (will not work in non-uniform scaled space)
void MakeCollBox(int mesh) {
	float sx = EntityScaleX(mesh, 1);
	float sy = Max(EntityScaleY(mesh, 1), 0.001f);
	float sz = EntityScaleZ(mesh, 1);
	GetMeshExtents(mesh);
	EntityBox(mesh, Mesh_MinX * sx, Mesh_MinY * sy, Mesh_MinZ * sz, Mesh_MagX * sx, Mesh_MagY * sy, Mesh_MagZ * sz);
}

// Find mesh extents
void GetMeshExtents(int Mesh) {
	int s = 0, surf = 0, surfs = 0, v = 0, verts = 0;
	float x = 0.0f, y = 0.0f, z = 0.0f;
	float minx = INFINITY_;
	float miny = INFINITY_;
	float minz = INFINITY_;
	float maxx = -INFINITY_;
	float maxy = -INFINITY_;
	float maxz = -INFINITY_;

	surfs = CountSurfaces(Mesh);

	for (s = 1; s <= surfs; s++) {
		surf = GetSurface(Mesh, s);
		verts = CountVertices(surf);

		for (v = 0; v <= verts - 1; v++) {
			x = VertexX(surf, v);
			y = VertexY(surf, v);
			z = VertexZ(surf, v);

			if (x < minx) minx = x;
			if (x > maxx) maxx = x;
			if (y < miny) miny = y;
			if (y > maxy) maxy = y;
			if (z < minz) minz = z;
			if (z > maxz) maxz = z;
		}
	}

	Mesh_MinX = minx;
	Mesh_MinY = miny;
	Mesh_MinZ = minz;
	Mesh_MaxX = maxx;
	Mesh_MaxY = maxy;
	Mesh_MaxZ = maxz;
	Mesh_MagX = maxx - minx;
	Mesh_MagY = maxy - miny;
	Mesh_MagZ = maxz - minz;
}

float EntityScaleX(int entity, int globl) {
	if (globl) {
		TFormVector(1.0f, 0.0f, 0.0f, entity, 0);
	} else {
		TFormVector(1.0f, 0.0f, 0.0f, entity, GetParent(entity));
	}
	return Sqr(TFormedX() * TFormedX() + TFormedY() * TFormedY() + TFormedZ() * TFormedZ());
}

float EntityScaleY(int entity, int globl) {
	if (globl) {
		TFormVector(0.0f, 1.0f, 0.0f, entity, 0);
	} else {
		TFormVector(0.0f, 1.0f, 0.0f, entity, GetParent(entity));
	}
	return Sqr(TFormedX() * TFormedX() + TFormedY() * TFormedY() + TFormedZ() * TFormedZ());
}

float EntityScaleZ(int entity, int globl) {
	if (globl) {
		TFormVector(0.0f, 0.0f, 1.0f, entity, 0);
	} else {
		TFormVector(0.0f, 0.0f, 1.0f, entity, GetParent(entity));
	}
	return Sqr(TFormedX() * TFormedX() + TFormedY() * TFormedY() + TFormedZ() * TFormedZ());
}

int RotateEntity90DegreeAngles(int entity) {
	int angle = bbInt(WrapAngle(float(entity)));

	if (double(angle) < 45.0f) {
		return 0;
	} else if (double(angle) >= 45.0f && angle < 135) {
		return 90;
	} else if (angle >= 135 && angle < 225) {
		return 180;
	} else {
		return 270;
	}

	return 0;
}

std::string Piece(std::string s, int entry, const std::string &char_) {
	int n = 0, p = 0;
	std::string a;
	while (Instr(s, char_ + char_)) {
		s = Replace(s, char_ + char_, char_);
	}
	for (n = 1; n <= entry - 1; n++) {
		p = Instr(s, char_);
		s = Right(s, Len(s) - p);
	}
	p = Instr(s, char_);
	if (p < 1) {
		a = s;
	} else {
		a = Left(s, p - 1);
	}
	return a;
}
