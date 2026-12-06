#include "game.h"

int Graphics3DExt(int width, int height, int depth, int mode) {
	// If FE_InitExtFlag = 1 Then DeInitExt() ;prevent FastExt from breaking itself
	Graphics3D(width, height, depth, mode);
	InitFastResize();
	// InitExt()
	AntiAlias(GetINIInt(OptionFile, "options", "antialias"));
	// TextureAnisotropy% (GetINIInt(OptionFile,"options","anisotropy"),-1)
	return 0;
}

int ResizeImage2(int image, int width, int height) {
	int img = 0, oldWidth = 0, oldHeight = 0;
	img = CreateImage(width, height);

	oldWidth = ImageWidth(image);
	oldHeight = ImageHeight(image);
	CopyRect(0, 0, oldWidth, oldHeight, 1024 - (oldWidth >> 1), 1024 - (oldHeight >> 1), ImageBuffer(image), TextureBuffer(fresize_texture));
	SetBuffer(BackBuffer());
	ScaleRender(0.0f, 0.0f, 2048.0f / float(RealGraphicWidth) * float(width) / float(oldWidth), 2048.0f / float(RealGraphicWidth) * float(height) / float(oldHeight));
	// might want to replace Float(GraphicWidth) with Max(GraphicWidth,GraphicHeight) if portrait sizes cause issues
	// everyone uses landscape so it's probably a non-issue
	CopyRect((RealGraphicWidth >> 1) - (width >> 1), (RealGraphicHeight >> 1) - (height >> 1), width, height, 0, 0, BackBuffer(), ImageBuffer(img));

	FreeImage(image);
	return img;
}

void RenderWorld2() {
	int i = 0, temp = 0, temp2 = 0, k = 0, l = 0;
	bbRef<NPCs> np;
	float dist = 0.0f, yawvalue = 0.0f, xvalue = 0.0f, pitchvalue = 0.0f, yvalue = 0.0f;
	CameraProjMode(ark_blur_cam, 0);
	CameraProjMode(Camera, 1);

	if (WearingNightVision > 0 && WearingNightVision < 3) {
		AmbientLight(Min(float(Brightness * 2), 255.0f), Min(float(Brightness * 2), 255.0f), Min(float(Brightness * 2), 255.0f));
	} else if (WearingNightVision == 3) {
		AmbientLight(255.0f, 255.0f, 255.0f);
	} else if (PlayerRoom != nullptr) {
		if (PlayerRoom->RoomTemplate->Name != "173" && PlayerRoom->RoomTemplate->Name != "exit1" && PlayerRoom->RoomTemplate->Name != "gatea") {
			AmbientLight(float(Brightness), float(Brightness), float(Brightness));
		}
	}

	IsNVGBlinking = 0;
	HideEntity(NVBlink);

	CameraViewport(Camera, 0, 0, GraphicWidth, GraphicHeight);

	int hasBattery = 2;
	int power = 0;
	if (WearingNightVision == 1 || WearingNightVision == 2) {
		for (i = 0; i <= MaxItemAmount - 1; i++) {
			if (Inventory(i) != nullptr) {
				if ((WearingNightVision == 1 && Inventory(i)->itemtemplate->tempname == "nvgoggles") || (WearingNightVision == 2 && Inventory(i)->itemtemplate->tempname == "supernv")) {
					Inventory(i)->state -= FPSfactor * (0.02f * float(WearingNightVision));
					power = bbInt(Inventory(i)->state);
					if (Inventory(i)->state <= 0.0f) { // this nvg can't be used
						hasBattery = 0;
						Msg = "The batteries in these night vision goggles died.";
						BlinkTimer = -1.0f;
						MsgTimer = 350.0f;
						break;
					} else if (Inventory(i)->state <= 100.0f) {
						hasBattery = 1;
					}
				}
			}
		}

		if (hasBattery) {
			RenderWorld();
		}
	} else {
		RenderWorld();
	}

	CurrTrisAmount = TrisRendered();

	if (hasBattery == 0 && WearingNightVision != 3) {
		IsNVGBlinking = 1;
		ShowEntity(NVBlink);
	}

	if (BlinkTimer < -16.0f || BlinkTimer > -6.0f) {
		if (WearingNightVision == 2 && hasBattery != 0) { // show a HUD
			NVTimer -= FPSfactor;

			if (NVTimer <= 0.0f) {
				for (np = bbFirst<NPCs>(); np != nullptr; np = bbAfter(np)) {
					np->NVX = EntityX(np->Collider, 1);
					np->NVY = EntityY(np->Collider, 1);
					np->NVZ = EntityZ(np->Collider, 1);
				}
				IsNVGBlinking = 1;
				ShowEntity(NVBlink);
				if (NVTimer <= -10.0f) {
					NVTimer = 600.0f;
				}
			}

			Color(255, 255, 255);

			AASetFont(Font3);

			int plusY = 0;
			if (hasBattery == 1) plusY = 40;

			AAText(GraphicWidth >> 1, bbInt(float(20 + plusY) * MenuScale), "REFRESHING DATA IN", 1, 0);

			AAText(GraphicWidth >> 1, bbInt(float(60 + plusY) * MenuScale), bbStr(Max(bbFloat(f2s(NVTimer / 60.0f, 1)), 0.0f)), 1, 0);
			AAText(GraphicWidth >> 1, bbInt(float(100 + plusY) * MenuScale), "SECONDS", 1, 0);

			temp = CreatePivot();
			temp2 = CreatePivot();
			PositionEntity(temp, EntityX(Collider), EntityY(Collider), EntityZ(Collider));

			Color(255, 255, 255); // *(NVTimer/600.0)

			for (np = bbFirst<NPCs>(); np != nullptr; np = bbAfter(np)) {
				if (np->NVName != "" && !np->HideFromNVG) { // don't waste your time if the string is empty
					PositionEntity(temp2, np->NVX, np->NVY, np->NVZ);
					dist = EntityDistance(temp2, Collider);
					if (dist < 23.5f) { // don't draw text if the NPC is too far away
						PointEntity(temp, temp2);
						yawvalue = WrapAngle(EntityYaw(Camera) - EntityYaw(temp));
						xvalue = 0.0f;
						if (yawvalue > 90.0f && yawvalue <= 180.0f) {
							xvalue = Sin(90.0f) / 90.0f * yawvalue;
						} else if (yawvalue > 180.0f && yawvalue < 270.0f) {
							xvalue = Sin(270.0f) / yawvalue * 270.0f;
						} else {
							xvalue = Sin(yawvalue);
						}
						pitchvalue = WrapAngle(EntityPitch(Camera) - EntityPitch(temp));
						yvalue = 0.0f;
						if (pitchvalue > 90.0f && pitchvalue <= 180.0f) {
							yvalue = Sin(90.0f) / 90.0f * pitchvalue;
						} else if (pitchvalue > 180.0f && pitchvalue < 270.0f) {
							yvalue = Sin(270.0f) / pitchvalue * 270.0f;
						} else {
							yvalue = Sin(pitchvalue);
						}

						if (!IsNVGBlinking) {
							AAText(bbInt(float(GraphicWidth >> 1) + xvalue * float(GraphicWidth >> 1)), bbInt(float(GraphicHeight >> 1) - yvalue * float(GraphicHeight >> 1)), np->NVName, 1, 1);
							AAText(bbInt(float(GraphicWidth >> 1) + xvalue * float(GraphicWidth >> 1)), bbInt(float(GraphicHeight >> 1) - yvalue * float(GraphicHeight >> 1) + 30.0f * MenuScale), f2s(dist, 1) + " m", 1, 1);
						}
					}
				}
			}

			FreeEntity(temp);
			FreeEntity(temp2);

			Color(0, 0, 55);
			for (k = 0; k <= 10; k++) {
				Rect(45, bbInt(float(GraphicHeight) * 0.5f - float(k * 20)), 54, 10, 1);
			}
			Color(0, 0, 255);
			for (l = 0; l <= bbInt(Floor(float(power + 50) * 0.01f)); l++) {
				Rect(45, bbInt(float(GraphicHeight) * 0.5f - float(l * 20)), 54, 10, 1);
			}
			DrawImage(NVGImages, 40, bbInt(float(GraphicHeight) * 0.5f + 30.0f), 1);

			Color(255, 255, 255);
		} else if (WearingNightVision == 1 && hasBattery != 0) {
			Color(0, 55, 0);
			for (k = 0; k <= 10; k++) {
				Rect(45, bbInt(float(GraphicHeight) * 0.5f - float(k * 20)), 54, 10, 1);
			}
			Color(0, 255, 0);
			for (l = 0; l <= bbInt(Floor(float(power + 50) * 0.01f)); l++) {
				Rect(45, bbInt(float(GraphicHeight) * 0.5f - float(l * 20)), 54, 10, 1);
			}
			DrawImage(NVGImages, 40, bbInt(float(GraphicHeight) * 0.5f + 30.0f), 0);
		}
	}

	// render sprites
	CameraProjMode(ark_blur_cam, 2);
	CameraProjMode(Camera, 0);
	RenderWorld();
	CameraProjMode(ark_blur_cam, 0);

	if (BlinkTimer < -16.0f || BlinkTimer > -6.0f) {
		if (((WearingNightVision == 1 || WearingNightVision == 2) && hasBattery == 1) & (MilliSecs2() % 800 < 400)) {
			Color(255, 0, 0);
			AASetFont(Font3);

			AAText(GraphicWidth >> 1, bbInt(20.0f * MenuScale), "WARNING: LOW BATTERY", 1, 0);
			Color(255, 255, 255);
		}
	}
}

void ScaleRender(float x, float y, float hscale, float vscale) {
	if (Camera != 0) HideEntity(Camera);
	WireFrame(0);
	ShowEntity(fresize_image);
	ScaleEntity(fresize_image, hscale, vscale, 1.0f);
	PositionEntity(fresize_image, x, y, 1.0001f);
	ShowEntity(fresize_cam);
	RenderWorld();
	HideEntity(fresize_cam);
	HideEntity(fresize_image);
	WireFrame(WireframeState);
	if (Camera != 0) ShowEntity(Camera);
}

void InitFastResize() {
	// Create Camera
	int cam = CreateCamera();
	CameraProjMode(cam, 2);
	CameraZoom(cam, 0.1f);
	CameraClsMode(cam, 0, 0);
	CameraRange(cam, 0.1f, 1.5f);
	MoveEntity(cam, 0.0f, 0.0f, -10000.0f);

	fresize_cam = cam;

	// ark_sw = GraphicsWidth()
	// ark_sh = GraphicsHeight()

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
	ScaleEntity(spr, 2048.0f / float(RealGraphicWidth), 2048.0f / float(RealGraphicHeight), 1.0f);
	PositionEntity(spr, 0.0f, 0.0f, 1.0001f);
	EntityOrder(spr, -100001);
	EntityBlend(spr, 1);
	fresize_image = spr;

	// Create texture
	fresize_texture = CreateTexture(2048, 2048, 1 + 256);
	fresize_texture2 = CreateTexture(2048, 2048, 1 + 256);
	TextureBlend(fresize_texture2, 3);
	SetBuffer(TextureBuffer(fresize_texture2));
	ClsColor(0, 0, 0);
	Cls();
	SetBuffer(BackBuffer());
	// TextureAnisotropy(fresize_texture)
	EntityTexture(spr, fresize_texture, 0, 0);
	EntityTexture(spr, fresize_texture2, 0, 1);

	HideEntity(fresize_cam);
}

int Create3DIcon(int width, int height, std::string modelpath, float modelX, float modelY, float modelZ, float modelPitch, float modelYaw, float modelRoll, float modelscaleX, float modelscaleY, float modelscaleZ, int withfog) {
	int img = CreateImage(width, height);
	int cam = CreateCamera();
	int model = 0;

	CameraRange(cam, 0.01f, 16.0f);
	CameraViewport(cam, 0, 0, width, height);
	if (withfog) {
		CameraFogMode(cam, 1);
		CameraFogRange(cam, CameraFogNear, CameraFogFar);
	}

	if (Right(Lower(modelpath), 6) == ".rmesh") {
		model = LoadRMesh(modelpath, nullptr);
	} else {
		model = LoadMesh(modelpath);
	}
	ScaleEntity(model, modelscaleX, modelscaleY, modelscaleZ);
	PositionEntity(model, modelX, modelY, modelZ);
	RotateEntity(model, modelPitch, modelYaw, modelRoll);

	// Cls
	RenderWorld();
	CopyRect(0, 0, width, height, 0, 0, BackBuffer(), ImageBuffer(img));

	FreeEntity(model);
	FreeEntity(cam);
	return img;
}
