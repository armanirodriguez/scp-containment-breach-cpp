// Machine-translated from Dreamfilter.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

int ark_blur_image, ark_blur_texture, ark_sw, ark_sh;
int ark_blur_cam;

void CreateBlurImage() {
	// Create blur Camera
	int cam = CreateCamera();
	CameraProjMode(cam, 2);
	CameraZoom(cam, 0.1f);
	CameraClsMode(cam, 0, 0);
	CameraRange(cam, 0.1f, 1.5f);
	MoveEntity(cam, 0.0f, 0.0f, 10000.0f);
	ark_blur_cam = cam;

	ark_sw = GraphicWidth; // GraphicsWidth()
	ark_sh = GraphicHeight; // GraphicsHeight()
	CameraViewport(cam, 0, 0, ark_sw, ark_sh);

	// Create sprite
	int spr = CreateMesh(cam);
	int sf = CreateSurface(spr);
	AddVertex(sf, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
	AddVertex(sf, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f);
	AddVertex(sf, -1.0f, -1.0f, 0.0f, 0.0f, 1.0f);
	AddVertex(sf, 1.0f, -1.0f, 0.0f, 1.0f, 1.0f);
	AddTriangle(sf, 0, 1, 2);
	AddTriangle(sf, 3, 2, 1);
	EntityFX(spr, 17);
	ScaleEntity(spr, 2048.0f / float(ark_sw), 2048.0f / float(ark_sw), 1.0f);
	PositionEntity(spr, 0.0f, 0.0f, 1.0001f);
	EntityOrder(spr, -100000);
	EntityBlend(spr, 1);
	ark_blur_image = spr;

	// Create blur texture
	ark_blur_texture = CreateTexture(2048, 2048, 256);
	EntityTexture(spr, ark_blur_texture);
}

void UpdateBlur(float power) {
	EntityAlpha(ark_blur_image, power);

	// CopyRect ark_sw / 2 - 1024, ark_sh / 2 - 1024, 2048, 2048, 0, 0, BackBuffer(), TextureBuffer(ark_blur_texture)
	CopyRect(0, 0, GraphicWidth, GraphicHeight, bbInt(1024.0f - float(GraphicWidth >> 1)), bbInt(1024.0f - float(GraphicHeight >> 1)), BackBuffer(), TextureBuffer(ark_blur_texture));

}

// ~IDEal Editor Parameters:
// ~F#3#26
// ~C#Blitz3D
