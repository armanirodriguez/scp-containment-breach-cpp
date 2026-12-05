// Machine-translated from Skybox.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

int sky_CreateSky(const std::string &filename, int parent) {
	int face = 0, s = 0, vert = 0, x = 0, y = 0, z = 0, u = 0, v = 0;
	std::string direction;
	int sky = 0;

	bbRestore(bbData);
	sky = CreateMesh(parent);
	for (face = 1; face <= 6; face++) {
		direction = bbReadStr();
		std::string fname = filename + direction + ".jpg";
		if (FileType(fname) == 1) {
			int b = LoadBrush_Strict(fname, 0b110001);
			s = CreateSurface(sky, b);
			for (vert = 1; vert <= 4; vert++) {
				x = bbReadInt();
				y = bbReadInt();
				z = bbReadInt();
				u = bbReadInt();
				v = bbReadInt();
				AddVertex(s, float(x), float(y), float(z), float(u), float(v));
			}
			AddTriangle(s, 0, 1, 2);
			AddTriangle(s, 0, 2, 3);
			FreeBrush(b);
		}
	}
	FlipMesh(sky);
	EntityFX(sky, 1 + 8);
	EntityOrder(sky, 1000);
	return sky;
}

void UpdateSky() {
	PositionEntity(Sky, EntityX(Camera), EntityY(Camera), EntityZ(Camera), 1);
}

void Update1499Sky() {
	PositionEntity(NTF_1499Sky, EntityX(Camera), EntityY(Camera), EntityZ(Camera), 1);
}
// Data: see bbData in Main.cpp
// ~IDEal Editor Parameters:
// ~F#1#1B#1F
// ~C#Blitz3D

// Top-level statements of Skybox.bb, in program order.
void bbInclude_Skybox() {
	// -----------------------------------------------------------------------
	// Data
	// -----------------------------------------------------------------------

	// .sky_SkyboxData
}
