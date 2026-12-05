// Machine-translated from DrawPortals.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

bbRef<DrawPortal> CreateDrawPortal(float x, float y, float z, float pitch, float yaw, float roll, float w, float h, float camx, float camy, float camz, float campitch, float camyaw, float camroll, float camZoom, int texw, int texh) {
	int FE_RENDER = 0, FE_ZRENDER = 0, FE_PROJECT = 0, d = 0;
	bbRef<DrawPortal> c;
	bbRef<DrawPortal> ndp = bbNew<DrawPortal>();

	ndp->w = w;
	ndp->h = h;

	ndp->tex = CreateTexture(texw, texh, 1 + 8 + 256 + FE_RENDER + FE_ZRENDER); // make a texture we can render to
	TextureBlend(ndp->tex, FE_PROJECT);
	PositionTexture(ndp->tex, 0.5f, 0.5f);
	ScaleTexture(ndp->tex, float(texw) / float(GraphicWidth) * 2.0f, float(texh) / float(GraphicHeight) * 2.0f);
	// RotateTexture ndp\tex,180
	ndp->texw = texw;
	ndp->texh = texh;
	ndp->cam = CreateCamera(); // create a camera to enable rendering
	CameraRange(ndp->cam, 0.5f, 20.0f);
	PositionEntity(ndp->cam, camx, camy, camz, 1);
	RotateEntity(ndp->cam, campitch, camyaw, camroll, 1);
	CameraZoom(ndp->cam, camZoom);

	ndp->campitch = campitch;
	ndp->camyaw = camyaw;
	ndp->camroll = camroll;

	ndp->camZoom = camZoom;

	ndp->portal = CreateCube(); // you can replace the cube with anything you like
	ScaleMesh(ndp->portal, w / 2.0f, h / 2.0f, float(d) / 2.0f);
	FlipMesh(ndp->portal);
	// ndp\surface = GetSurface(ndp\portal,1)
	EntityTexture(ndp->portal, ndp->tex);

	EntityFX(ndp->portal, 1);
	PositionEntity(ndp->portal, x, y, z, 1);
	RotateEntity(ndp->portal, pitch, yaw, roll, 1);

	CameraProjMode(ndp->cam, 0); // prevent the camera from causing problems with the BackBuffer

	ndp->id = 0;

	int temp = 0;
	temp = 0;
	for (c = bbFirst<DrawPortal>(); c != nullptr; c = bbAfter(c)) {
		//	temp=temp+1
		temp = bbInt(Max(float(c->id), float(temp)));
	}
	ndp->id = temp + 1;

	return ndp;
}

void DestroyDrawPortal(bbRef<DrawPortal> ndp) {
	// If ndp\brush<>0 Then FreeBrush ndp\brush
	// ndp\brush = 0
	if (ndp->tex != 0) FreeTexture(ndp->tex);
	ndp->tex = 0;
	ndp->texw = 0;
	ndp->texh = 0;
	if (ndp->cam != 0) FreeEntity(ndp->cam);
	ndp->cam = 0;
	if (ndp->portal != 0) FreeEntity(ndp->portal);
	ndp->portal = 0;
	bbDelete(ndp);
}

void UpdateDrawPortal(bbRef<DrawPortal> ndp) { // ,passive%=True)
	// ClsColor 255,255,255

	// If (Not passive) Then
	//	PositionEntity ndp\portal,ndp\x,ndp\y,ndp\z,True
	// Else
	//	ndp\x = EntityX(ndp\portal,True)
	//	ndp\y = EntityY(ndp\portal,True)
	//	ndp\z = EntityZ(ndp\portal,True)
	// EndIf

	// PositionEntity ndp\cam,ndp\camx,ndp\camy,ndp\camz,True
	RotateEntity(ndp->cam, ndp->campitch, ndp->camyaw, ndp->camroll, 1);
	CameraZoom(ndp->cam, ndp->camZoom);

	CameraProjMode(ndp->cam, 1); // enable the camera

	SetBuffer(TextureBuffer(ndp->tex));
	CameraViewport(ndp->cam, (ndp->texw >> 1) - (GraphicWidth >> 1), (ndp->texh >> 1) - (GraphicHeight >> 1), GraphicWidth, GraphicHeight); // 0,0,ndp\texw,ndp\texh
	Cls();
	RenderWorld(); // requires FastExt to render to texture
	// RotateTexture ndp\tex,180
	// BrushTexture(ndp\brush,ndp\tex)
	// PaintSurface(ndp\surface,ndp\brush)

	CameraProjMode(ndp->cam, 0); // disable the camera

	SetBuffer(BackBuffer());
	// ClsColor 0,0,0
}
// ~IDEal Editor Parameters:
// ~F#0#E#40#4C
// ~C#Blitz3D
