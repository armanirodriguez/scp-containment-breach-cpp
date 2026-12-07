#include "game.h"

void LoadEntities() {
	int sf = 0, b = 0, t1 = 0, test = 0, tex = 0;
	std::string name, file;
	CatchErrors("Uncaught (LoadEntities)");
	DrawLoading(0);

	int i = 0;

	for (i = 0; i <= 9; i++) {
		TempSounds[i] = 0;
	}

	PauseMenuIMG = LoadImage_Strict("GFX\\menu\\pausemenu.jpg");
	MaskImage(PauseMenuIMG, 255, 255, 0);
	ScaleImage(PauseMenuIMG, MenuScale, MenuScale);

	SprintIcon = LoadImage_Strict("GFX\\sprinticon.png");
	BlinkIcon = LoadImage_Strict("GFX\\blinkicon.png");
	CrouchIcon = LoadImage_Strict("GFX\\sneakicon.png");
	HandIcon = LoadImage_Strict("GFX\\handsymbol.png");
	HandIcon2 = LoadImage_Strict("GFX\\handsymbol2.png");

	StaminaMeterIMG = LoadImage_Strict("GFX\\staminameter.jpg");

	KeypadHUD = LoadImage_Strict("GFX\\keypadhud.jpg");
	MaskImage(KeypadHUD, 255, 0, 255);

	Panel294 = LoadImage_Strict("GFX\\294panel.jpg");
	MaskImage(Panel294, 255, 0, 255);

	Brightness = bbInt(GetINIFloat("options.ini", "options", "brightness"));
	CameraFogNear = GetINIFloat("options.ini", "options", "camera fog near");
	CameraFogFar = GetINIFloat("options.ini", "options", "camera fog far");
	StoredCameraFogFar = CameraFogFar;

	// TextureLodBias

	AmbientLightRoomTex = CreateTexture(2, 2, 257);
	TextureBlend(AmbientLightRoomTex, 5);
	SetBuffer(TextureBuffer(AmbientLightRoomTex));
	ClsColor(0, 0, 0);
	Cls();
	SetBuffer(BackBuffer());
	AmbientLightRoomVal = 0;

	SoundEmitter = CreatePivot();

	Camera = CreateCamera();
	CameraViewport(Camera, 0, 0, GraphicWidth, GraphicHeight);
	CameraRange(Camera, 0.05f, CameraFogFar);
	CameraFogMode(Camera, 1);
	CameraFogRange(Camera, CameraFogNear, CameraFogFar);
	int tmp = GetINIInt("options.ini", "options", "fog g");
	int tmp2 = GetINIInt("options.ini", "options", "fog b");
	CameraFogColor(Camera, float(GetINIInt("options.ini", "options", "fog r")), float(tmp), float(tmp2));
	AmbientLight(float(Brightness), float(Brightness), float(Brightness));

	ScreenTexs[0] = CreateTexture(512, 512, 1 + 256);
	ScreenTexs[1] = CreateTexture(512, 512, 1 + 256);

	CreateBlurImage();
	CameraProjMode(ark_blur_cam, 0);
	// Listener = CreateListener(Camera)

	FogTexture = LoadTexture_Strict("GFX\\fog.jpg", 1);

	Fog = CreateSprite(ark_blur_cam);
	ScaleSprite(Fog, Max(float(GraphicWidth) / 1240.0f, 1.0f), Max(float(GraphicHeight) / 960.0f * 0.8f, 0.8f));
	EntityTexture(Fog, FogTexture);
	EntityBlend(Fog, 2);
	EntityOrder(Fog, -1000);
	MoveEntity(Fog, 0.0f, 0.0f, 1.0f);

	GasMaskTexture = LoadTexture_Strict("GFX\\GasmaskOverlay.jpg", 1);
	GasMaskOverlay = CreateSprite(ark_blur_cam);
	ScaleSprite(GasMaskOverlay, Max(float(GraphicWidth) / 1024.0f, 1.0f), Max(float(GraphicHeight) / 1024.0f * 0.8f, 0.8f));
	EntityTexture(GasMaskOverlay, GasMaskTexture);
	EntityBlend(GasMaskOverlay, 2);
	EntityFX(GasMaskOverlay, 1);
	EntityOrder(GasMaskOverlay, -1003);
	MoveEntity(GasMaskOverlay, 0.0f, 0.0f, 1.0f);
	HideEntity(GasMaskOverlay);

	InfectTexture = LoadTexture_Strict("GFX\\InfectOverlay.jpg", 1);
	InfectOverlay = CreateSprite(ark_blur_cam);
	ScaleSprite(InfectOverlay, Max(float(GraphicWidth) / 1024.0f, 1.0f), Max(float(GraphicHeight) / 1024.0f * 0.8f, 0.8f));
	EntityTexture(InfectOverlay, InfectTexture);
	EntityBlend(InfectOverlay, 3);
	EntityFX(InfectOverlay, 1);
	EntityOrder(InfectOverlay, -1003);
	MoveEntity(InfectOverlay, 0.0f, 0.0f, 1.0f);
	// EntityAlpha (InfectOverlay, 255.0)
	HideEntity(InfectOverlay);

	NVTexture = LoadTexture_Strict("GFX\\NightVisionOverlay.jpg", 1);
	NVOverlay = CreateSprite(ark_blur_cam);
	ScaleSprite(NVOverlay, Max(float(GraphicWidth) / 1024.0f, 1.0f), Max(float(GraphicHeight) / 1024.0f * 0.8f, 0.8f));
	EntityTexture(NVOverlay, NVTexture);
	EntityBlend(NVOverlay, 2);
	EntityFX(NVOverlay, 1);
	EntityOrder(NVOverlay, -1003);
	MoveEntity(NVOverlay, 0.0f, 0.0f, 1.0f);
	HideEntity(NVOverlay);
	NVBlink = CreateSprite(ark_blur_cam);
	ScaleSprite(NVBlink, Max(float(GraphicWidth) / 1024.0f, 1.0f), Max(float(GraphicHeight) / 1024.0f * 0.8f, 0.8f));
	EntityColor(NVBlink, 0.0f, 0.0f, 0.0f);
	EntityFX(NVBlink, 1);
	EntityOrder(NVBlink, -1005);
	MoveEntity(NVBlink, 0.0f, 0.0f, 1.0f);
	HideEntity(NVBlink);

	FogNVTexture = LoadTexture_Strict("GFX\\fogNV.jpg", 1);

	DrawLoading(5);

	DarkTexture = CreateTexture(1024, 1024, 1 + 2);
	SetBuffer(TextureBuffer(DarkTexture));
	Cls();
	SetBuffer(BackBuffer());

	Dark = CreateSprite(Camera);
	ScaleSprite(Dark, Max(float(GraphicWidth) / 1240.0f, 1.0f), Max(float(GraphicHeight) / 960.0f * 0.8f, 0.8f));
	EntityTexture(Dark, DarkTexture);
	EntityBlend(Dark, 1);
	EntityOrder(Dark, -1002);
	MoveEntity(Dark, 0.0f, 0.0f, 1.0f);
	EntityAlpha(Dark, 0.0f);

	LightTexture = CreateTexture(1024, 1024, 1 + 2 + 256);
	SetBuffer(TextureBuffer(LightTexture));
	ClsColor(255, 255, 255);
	Cls();
	ClsColor(0, 0, 0);
	SetBuffer(BackBuffer());

	TeslaTexture = LoadTexture_Strict("GFX\\map\\tesla.jpg", 1 + 2);

	Light = CreateSprite(Camera);
	ScaleSprite(Light, Max(float(GraphicWidth) / 1240.0f, 1.0f), Max(float(GraphicHeight) / 960.0f * 0.8f, 0.8f));
	EntityTexture(Light, LightTexture);
	EntityBlend(Light, 1);
	EntityOrder(Light, -1002);
	MoveEntity(Light, 0.0f, 0.0f, 1.0f);
	HideEntity(Light);

	Collider = CreatePivot();
	EntityRadius(Collider, 0.15f, 0.3f);
	EntityPickMode(Collider, 1);
	EntityType(Collider, HIT_PLAYER);

	Head = CreatePivot();
	EntityRadius(Head, 0.15f);
	EntityType(Head, HIT_PLAYER);

	LiquidObj = LoadMesh_Strict("GFX\\items\\cupliquid.x"); // optimized the cups dispensed by 294
	HideEntity(LiquidObj);

	MTFObj = LoadAnimMesh_Strict("GFX\\npcs\\MTF2.b3d"); // optimized MTFs
	GuardObj = LoadAnimMesh_Strict("GFX\\npcs\\guard.b3d"); // optimized Guards
	// GuardTex = LoadTexture_Strict("GFX\npcs\body.jpg") ;optimized the guards even more

	// If BumpEnabled Then
	//	bump1 = LoadTexture_Strict("GFX\npcs\mtf_newnormal01.png")
	//	;TextureBlend bump1, FE_BUMP ;USE DOT3
	//
	//	For i = 2 To CountSurfaces(MTFObj)
	//		sf = GetSurface(MTFObj,i)
	//		b = GetSurfaceBrush( sf )
	//		t1 = GetBrushTexture(b,0)
	//
	//		Select Lower(StripPath(TextureName(t1)))
	//			Case "MTF_newdiffuse02.png"
	//
	//				BrushTexture b, bump1, 0, 0
	//				BrushTexture b, t1, 0, 1
	//				PaintSurface sf,b
	//		End Select
	//		FreeBrush b
	//		FreeTexture t1
	//	Next
	//	FreeTexture bump1
	// EndIf

	ClassDObj = LoadAnimMesh_Strict("GFX\\npcs\\classd.b3d"); // optimized Class-D's and scientists/researchers
	ApacheObj = LoadAnimMesh_Strict("GFX\\apache.b3d"); // optimized Apaches (helicopters)
	ApacheRotorObj = LoadAnimMesh_Strict("GFX\\apacherotor.b3d"); // optimized the Apaches even more

	HideEntity(MTFObj);
	HideEntity(GuardObj);
	HideEntity(ClassDObj);
	HideEntity(ApacheObj);
	HideEntity(ApacheRotorObj);

	// Other NPCs pre-loaded
	NPC049OBJ = LoadAnimMesh_Strict("GFX\\npcs\\scp-049.b3d");
	HideEntity(NPC049OBJ);
	NPC0492OBJ = LoadAnimMesh_Strict("GFX\\npcs\\zombie1.b3d");
	HideEntity(NPC0492OBJ);
	ClerkOBJ = LoadAnimMesh_Strict("GFX\\npcs\\clerk.b3d");
	HideEntity(ClerkOBJ);

	//	For i=0 To 4
	//		Select True
	//			Case i=2
	//				tempStr="2c"
	//			Case i>2
	//				tempStr=Str(i)
	//			Default
	//				tempStr=Str(i+1)
	//		End Select
	//		OBJTunnel(i)=LoadRMesh("GFX\map\mt"+tempStr+".rmesh",Null)
	//		HideEntity OBJTunnel(i)
	//	Next

	//	OBJTunnel(0)=LoadRMesh("GFX\map\mt1.rmesh",Null)
	//	HideEntity OBJTunnel(0)
	//	OBJTunnel(1)=LoadRMesh("GFX\map\mt2.rmesh",Null)
	//	HideEntity OBJTunnel(1)
	//	OBJTunnel(2)=LoadRMesh("GFX\map\mt2c.rmesh",Null)
	//	HideEntity OBJTunnel(2)
	//	OBJTunnel(3)=LoadRMesh("GFX\map\mt3.rmesh",Null)
	//	HideEntity OBJTunnel(3)
	//	OBJTunnel(4)=LoadRMesh("GFX\map\mt4.rmesh",Null)
	//	HideEntity OBJTunnel(4)
	//	OBJTunnel(5)=LoadRMesh("GFX\map\mt_elevator.rmesh",Null)
	//	HideEntity OBJTunnel(5)
	//	OBJTunnel(6)=LoadRMesh("GFX\map\mt_generator.rmesh",Null)
	//	HideEntity OBJTunnel(6)

	LightSpriteTex(0) = LoadTexture_Strict("GFX\\light1.jpg", 1);
	LightSpriteTex(1) = LoadTexture_Strict("GFX\\light2.jpg", 1);
	LightSpriteTex(2) = LoadTexture_Strict("GFX\\lightsprite.jpg", 1);

	DrawLoading(10);

	DoorOBJ = LoadMesh_Strict("GFX\\map\\door01.x");
	HideEntity(DoorOBJ);
	DoorFrameOBJ = LoadMesh_Strict("GFX\\map\\doorframe.x");
	HideEntity(DoorFrameOBJ);

	HeavyDoorObj(0) = LoadMesh_Strict("GFX\\map\\heavydoor1.x");
	HideEntity(HeavyDoorObj(0));
	HeavyDoorObj(1) = LoadMesh_Strict("GFX\\map\\heavydoor2.x");
	HideEntity(HeavyDoorObj(1));

	DoorColl = LoadMesh_Strict("GFX\\map\\doorcoll.x");
	HideEntity(DoorColl);

	ButtonOBJ = LoadMesh_Strict("GFX\\map\\Button.x");
	HideEntity(ButtonOBJ);
	ButtonKeyOBJ = LoadMesh_Strict("GFX\\map\\ButtonKeycard.x");
	HideEntity(ButtonKeyOBJ);
	ButtonCodeOBJ = LoadMesh_Strict("GFX\\map\\ButtonCode.x");
	HideEntity(ButtonCodeOBJ);
	ButtonScannerOBJ = LoadMesh_Strict("GFX\\map\\ButtonScanner.x");
	HideEntity(ButtonScannerOBJ);

	BigDoorOBJ(0) = LoadMesh_Strict("GFX\\map\\ContDoorLeft.x");
	HideEntity(BigDoorOBJ(0));
	BigDoorOBJ(1) = LoadMesh_Strict("GFX\\map\\ContDoorRight.x");
	HideEntity(BigDoorOBJ(1));

	LeverBaseOBJ = LoadMesh_Strict("GFX\\map\\leverbase.x");
	HideEntity(LeverBaseOBJ);
	LeverOBJ = LoadMesh_Strict("GFX\\map\\leverhandle.x");
	HideEntity(LeverOBJ);

	// For i = 0 To 1
	//	HideEntity BigDoorOBJ(i)
	//	;If BumpEnabled And 0 Then
	//	If BumpEnabled
	//
	//		Local bumptex = LoadTexture_Strict("GFX\map\containmentdoorsbump.jpg")
	//		;TextureBlend bumptex, FE_BUMP
	//		Local tex = LoadTexture_Strict("GFX\map\containment_doors.jpg")
	//		EntityTexture BigDoorOBJ(i), bumptex, 0, 0
	//		EntityTexture BigDoorOBJ(i), tex, 0, 1
	//
	//		;FreeEntity tex
	//		;FreeEntity bumptex
	//		FreeTexture tex
	//		FreeTexture bumptex
	//	EndIf
	// Next

	DrawLoading(15);

	for (i = 0; i <= 5; i++) {
		GorePics(i) = LoadTexture_Strict("GFX\\895pics\\pic" + bbStr(i + 1) + ".jpg");
	}

	OldAiPics(0) = LoadTexture_Strict("GFX\\AIface.jpg");
	OldAiPics(1) = LoadTexture_Strict("GFX\\AIface2.jpg");

	DrawLoading(20);

	for (i = 0; i <= 6; i++) {
		DecalTextures(i) = LoadTexture_Strict("GFX\\decal" + bbStr(i + 1) + ".png", 1 + 2);
	}
	DecalTextures(7) = LoadTexture_Strict("GFX\\items\\INVpaperstrips.jpg", 1 + 2);
	for (i = 8; i <= 12; i++) {
		DecalTextures(i) = LoadTexture_Strict("GFX\\decalpd" + bbStr(i - 7) + ".jpg", 1 + 2);
	}
	for (i = 13; i <= 14; i++) {
		DecalTextures(i) = LoadTexture_Strict("GFX\\bullethole" + bbStr(i - 12) + ".jpg", 1 + 2);
	}
	for (i = 15; i <= 16; i++) {
		DecalTextures(i) = LoadTexture_Strict("GFX\\blooddrop" + bbStr(i - 14) + ".png", 1 + 2);
	}
	DecalTextures(17) = LoadTexture_Strict("GFX\\decal8.png", 1 + 2);
	DecalTextures(18) = LoadTexture_Strict("GFX\\decalpd6.dc", 1 + 2);
	DecalTextures(19) = LoadTexture_Strict("GFX\\decal19.png", 1 + 2);
	DecalTextures(20) = LoadTexture_Strict("GFX\\decal427.png", 1 + 2);

	DrawLoading(25);

	Monitor = LoadMesh_Strict("GFX\\map\\monitor.b3d");
	HideEntity(Monitor);
	MonitorTexture = LoadTexture_Strict("GFX\\monitortexture.jpg");

	CamBaseOBJ = LoadMesh_Strict("GFX\\map\\cambase.x");
	HideEntity(CamBaseOBJ);
	CamOBJ = LoadMesh_Strict("GFX\\map\\CamHead.b3d");
	HideEntity(CamOBJ);

	Monitor2 = LoadMesh_Strict("GFX\\map\\monitor_checkpoint.b3d");
	HideEntity(Monitor2);
	Monitor3 = LoadMesh_Strict("GFX\\map\\monitor_checkpoint.b3d");
	HideEntity(Monitor3);
	MonitorTexture2 = LoadTexture_Strict("GFX\\map\\LockdownScreen2.jpg");
	MonitorTexture3 = LoadTexture_Strict("GFX\\map\\LockdownScreen.jpg");
	MonitorTexture4 = LoadTexture_Strict("GFX\\map\\LockdownScreen3.jpg");
	MonitorTextureOff = CreateTexture(1, 1);
	SetBuffer(TextureBuffer(MonitorTextureOff));
	ClsColor(0, 0, 0);
	Cls();
	SetBuffer(BackBuffer());
	LightConeModel = LoadMesh_Strict("GFX\\lightcone.b3d");
	HideEntity(LightConeModel);

	for (i = 2; i <= CountSurfaces(Monitor2); i++) {
		sf = GetSurface(Monitor2, i);
		b = GetSurfaceBrush(sf);
		if (b != 0) {
			t1 = GetBrushTexture(b, 0);
			if (t1 != 0) {
				name = StripPath(TextureName(t1));
				if (Lower(name) != "monitortexture.jpg") {
					BrushTexture(b, MonitorTextureOff, 0, 0);
					PaintSurface(sf, b);
				}
				if (name != "") FreeTexture(t1);
			}
			FreeBrush(b);
		}
	}
	for (i = 2; i <= CountSurfaces(Monitor3); i++) {
		sf = GetSurface(Monitor3, i);
		b = GetSurfaceBrush(sf);
		if (b != 0) {
			t1 = GetBrushTexture(b, 0);
			if (t1 != 0) {
				name = StripPath(TextureName(t1));
				if (Lower(name) != "monitortexture.jpg") {
					BrushTexture(b, MonitorTextureOff, 0, 0);
					PaintSurface(sf, b);
				}
				if (name != "") FreeTexture(t1);
			}
			FreeBrush(b);
		}
	}

	UserTrackMusicAmount = 0;
	if (EnableUserTracks) {
		std::string dirPath = "SFX\\Radio\\UserTracks\\";
		if (FileType(dirPath) != 2) {
			CreateDir(dirPath);
		}

		int Dir = ReadDir("SFX\\Radio\\UserTracks\\");
		for (;;) {
			file = NextFile(Dir);
			if (file == "") break;
			if (FileType("SFX\\Radio\\UserTracks\\" + file) == 1) {
				test = LoadSound("SFX\\Radio\\UserTracks\\" + file);
				if (test != 0) {
					UserTrackName(UserTrackMusicAmount) = file;
					UserTrackMusicAmount++;
				}
				FreeSound(test);
			}
		}
		CloseDir(Dir);
	}
	if (EnableUserTracks) DebugLog("User Tracks found: " + bbStr(UserTrackMusicAmount));

	InitItemTemplates();

	ParticleTextures(0) = LoadTexture_Strict("GFX\\smoke.png", 1 + 2);
	ParticleTextures(1) = LoadTexture_Strict("GFX\\flash.jpg", 1 + 2);
	ParticleTextures(2) = LoadTexture_Strict("GFX\\dust.jpg", 1 + 2);
	ParticleTextures(3) = LoadTexture_Strict("GFX\\npcs\\hg.pt", 1 + 2);
	ParticleTextures(4) = LoadTexture_Strict("GFX\\map\\sun.jpg", 1 + 2);
	ParticleTextures(5) = LoadTexture_Strict("GFX\\bloodsprite.png", 1 + 2);
	ParticleTextures(6) = LoadTexture_Strict("GFX\\smoke2.png", 1 + 2);
	ParticleTextures(7) = LoadTexture_Strict("GFX\\spark.jpg", 1 + 2);
	ParticleTextures(8) = LoadTexture_Strict("GFX\\particle.png", 1 + 2);

	SetChunkDataValues();

	// NPCtypeD - different models with different textures (loaded using "CopyEntity") - ENDSHN
	for (i = 1; i <= MaxDTextures; i++) {
		DTextures[i] = CopyEntity(ClassDObj);
		HideEntity(DTextures[i]);
	}
	// Gonzales
	tex = LoadTexture_Strict("GFX\\npcs\\gonzales.jpg");
	EntityTexture(DTextures[1], tex);
	FreeTexture(tex);
	// SCP-970 corpse
	tex = LoadTexture_Strict("GFX\\npcs\\corpse.jpg");
	EntityTexture(DTextures[2], tex);
	FreeTexture(tex);
	// scientist 1
	tex = LoadTexture_Strict("GFX\\npcs\\scientist.jpg");
	EntityTexture(DTextures[3], tex);
	FreeTexture(tex);
	// scientist 2
	tex = LoadTexture_Strict("GFX\\npcs\\scientist2.jpg");
	EntityTexture(DTextures[4], tex);
	FreeTexture(tex);
	// janitor
	tex = LoadTexture_Strict("GFX\\npcs\\janitor.jpg");
	EntityTexture(DTextures[5], tex);
	FreeTexture(tex);
	// 106 Victim
	tex = LoadTexture_Strict("GFX\\npcs\\106victim.jpg");
	EntityTexture(DTextures[6], tex);
	FreeTexture(tex);
	// 2nd ClassD
	tex = LoadTexture_Strict("GFX\\npcs\\classd2.jpg");
	EntityTexture(DTextures[7], tex);
	FreeTexture(tex);
	// 035 victim
	tex = LoadTexture_Strict("GFX\\npcs\\035victim.jpg");
	EntityTexture(DTextures[8], tex);
	FreeTexture(tex);


	LoadMaterials("DATA\\materials.ini");

	OBJTunnel(0) = LoadRMesh("GFX\\map\\mt1.rmesh", nullptr);
	HideEntity(OBJTunnel(0));
	OBJTunnel(1) = LoadRMesh("GFX\\map\\mt2.rmesh", nullptr);
	HideEntity(OBJTunnel(1));
	OBJTunnel(2) = LoadRMesh("GFX\\map\\mt2c.rmesh", nullptr);
	HideEntity(OBJTunnel(2));
	OBJTunnel(3) = LoadRMesh("GFX\\map\\mt3.rmesh", nullptr);
	HideEntity(OBJTunnel(3));
	OBJTunnel(4) = LoadRMesh("GFX\\map\\mt4.rmesh", nullptr);
	HideEntity(OBJTunnel(4));
	OBJTunnel(5) = LoadRMesh("GFX\\map\\mt_elevator.rmesh", nullptr);
	HideEntity(OBJTunnel(5));
	OBJTunnel(6) = LoadRMesh("GFX\\map\\mt_generator.rmesh", nullptr);
	HideEntity(OBJTunnel(6));

	// TextureLodBias TextureBias
	TextureLodBias(TextureFloat);
	// Devil Particle System
	// ParticleEffect[] numbers:
	//	0 - electric spark
	//	1 - smoke effect

	int t0 = 0;

	InitParticles(Camera);

	// Spark Effect (short)
	ParticleEffect[0] = CreateTemplate();
	SetTemplateEmitterBlend(ParticleEffect[0], 3);
	SetTemplateInterval(ParticleEffect[0], 1);
	SetTemplateParticlesPerInterval(ParticleEffect[0], 6);
	SetTemplateEmitterLifeTime(ParticleEffect[0], 6);
	SetTemplateParticleLifeTime(ParticleEffect[0], 20, 30);
	SetTemplateTexture(ParticleEffect[0], "GFX\\Spark.png", 2, 3);
	SetTemplateOffset(ParticleEffect[0], -0.1f, 0.1f, -0.1f, 0.1f, -0.1f, 0.1f);
	SetTemplateVelocity(ParticleEffect[0], -0.0375f, 0.0375f, -0.0375f, 0.0375f, -0.0375f, 0.0375f);
	SetTemplateAlignToFall(ParticleEffect[0], 1, 45);
	SetTemplateGravity(ParticleEffect[0], 0.001f);
	SetTemplateAlphaVel(ParticleEffect[0], 1);
	// SetTemplateSize(ParticleEffect[0], 0.0625, 0.125, 0.7, 1)
	SetTemplateSize(ParticleEffect[0], 0.03125f, 0.0625f, 0.7f, 1.0f);
	SetTemplateColors(ParticleEffect[0], 0x0000FF, 0x6565FF);
	SetTemplateFloor(ParticleEffect[0], 0.0f, 0.5f);

	// Smoke effect (for some vents)
	ParticleEffect[1] = CreateTemplate();
	SetTemplateEmitterBlend(ParticleEffect[1], 1);
	SetTemplateInterval(ParticleEffect[1], 1);
	SetTemplateEmitterLifeTime(ParticleEffect[1], 3);
	SetTemplateParticleLifeTime(ParticleEffect[1], 30, 45);
	SetTemplateTexture(ParticleEffect[1], "GFX\\smoke2.png", 2, 1);
	// SetTemplateOffset(ParticleEffect[1], -.3, .3, -.3, .3, -.3, .3)
	SetTemplateOffset(ParticleEffect[1], 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
	// SetTemplateVelocity(ParticleEffect[1], -.04, .04, .1, .2, -.04, .04)
	SetTemplateVelocity(ParticleEffect[1], 0.0f, 0.0f, 0.02f, 0.025f, 0.0f, 0.0f);
	SetTemplateAlphaVel(ParticleEffect[1], 1);
	// SetTemplateSize(ParticleEffect[1], 3, 3, .5, 1.5)
	SetTemplateSize(ParticleEffect[1], 0.4f, 0.4f, 0.5f, 1.5f);
	SetTemplateSizeVel(ParticleEffect[1], 0.01f, 1.01f);

	// Smoke effect (for decontamination gas)
	ParticleEffect[2] = CreateTemplate();
	SetTemplateEmitterBlend(ParticleEffect[2], 1);
	SetTemplateInterval(ParticleEffect[2], 1);
	SetTemplateEmitterLifeTime(ParticleEffect[2], 3);
	SetTemplateParticleLifeTime(ParticleEffect[2], 30, 45);
	SetTemplateTexture(ParticleEffect[2], "GFX\\smoke.png", 2, 1);
	SetTemplateOffset(ParticleEffect[2], -0.1f, 0.1f, -0.1f, 0.1f, -0.1f, 0.1f);
	SetTemplateVelocity(ParticleEffect[2], -0.005f, 0.005f, 0.0f, -0.03f, -0.005f, 0.005f);
	SetTemplateAlphaVel(ParticleEffect[2], 1);
	SetTemplateSize(ParticleEffect[2], 0.4f, 0.4f, 0.5f, 1.5f);
	SetTemplateSizeVel(ParticleEffect[2], 0.01f, 1.01f);
	SetTemplateGravity(ParticleEffect[2], 0.005f);
	t0 = CreateTemplate();
	SetTemplateEmitterBlend(t0, 1);
	SetTemplateInterval(t0, 1);
	SetTemplateEmitterLifeTime(t0, 3);
	SetTemplateParticleLifeTime(t0, 30, 45);
	SetTemplateTexture(t0, "GFX\\smoke2.png", 2, 1);
	SetTemplateOffset(t0, -0.1f, 0.1f, -0.1f, 0.1f, -0.1f, 0.1f);
	SetTemplateVelocity(t0, -0.005f, 0.005f, 0.0f, -0.03f, -0.005f, 0.005f);
	SetTemplateAlphaVel(t0, 1);
	SetTemplateSize(t0, 0.4f, 0.4f, 0.5f, 1.5f);
	SetTemplateSizeVel(t0, 0.01f, 1.01f);
	SetTemplateGravity(ParticleEffect[2], 0.005f);
	SetTemplateSubTemplate(ParticleEffect[2], t0);

	Room2slCam = CreateCamera();
	CameraViewport(Room2slCam, 0, 0, 128, 128);
	CameraRange(Room2slCam, 0.05f, 6.0f);
	CameraZoom(Room2slCam, 0.8f);
	HideEntity(Room2slCam);

	DrawLoading(30);

	// LoadRoomMeshes()

	CatchErrors("LoadEntities");
}

void InitNewGame() {
	Game &g = game(); // what the onNewGame handlers of the events receive
	CatchErrors("Uncaught (InitNewGame)");
	int i = 0;
	bbRef<Decal> de;
	bbRef<Door> d;
	bbRef<Item> it;
	bbRef<Room> r;
	bbRef<SecurityCam> sc;
	bbRef<Event> e;

	DrawLoading(45);

	HideDistance = 15.0f;

	HeartBeatRate = 70.0f;

	AccessCode = 0;
	for (i = 0; i <= 3; i++) {
		AccessCode = bbInt(float(AccessCode) + float(Rand(1, 9)) * bbPow(10.0f, float(i)));
	}

	if (SelectedMap == "") {
		CreateMap();
	} else {
		LoadMap("Map Creator\\Maps\\" + SelectedMap);
	}
	InitWayPoints();

	DrawLoading(79);

	Curr173 = CreateNPC(NPCtype173, 0.0f, -30.0f, 0.0f);
	Curr106 = CreateNPC(NPCtypeOldMan, 0.0f, -30.0f, 0.0f);
	Curr106->State = float(70 * 60 * Rand(12, 17));

	for (d = bbFirst<Door>(); d != nullptr; d = bbAfter(d)) {
		EntityParent(d->obj, 0);
		if (d->obj2 != 0) EntityParent(d->obj2, 0);
		if (d->frameobj != 0) EntityParent(d->frameobj, 0);
		if (d->buttons[0] != 0) EntityParent(d->buttons[0], 0);
		if (d->buttons[1] != 0) EntityParent(d->buttons[1], 0);

		if (d->obj2 != 0 && d->dir == 0) {
			MoveEntity(d->obj, 0.0f, 0.0f, 8.0f * RoomScale);
			MoveEntity(d->obj2, 0.0f, 0.0f, 8.0f * RoomScale);
		}
	}

	for (it = bbFirst<Item>(); it != nullptr; it = bbAfter(it)) {
		EntityType(it->collider, HIT_ITEM);
		EntityParent(it->collider, 0);
	}

	DrawLoading(80);
	for (sc = bbFirst<SecurityCam>(); sc != nullptr; sc = bbAfter(sc)) {
		sc->angle = EntityYaw(sc->obj) + sc->angle;
		EntityParent(sc->obj, 0);
	}

	for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
		for (i = 0; i <= MaxRoomLights; i++) {
			if (r->Lights[i] != 0) EntityParent(r->Lights[i], 0);
		}

		if (!r->roomTemplate->DisableDecals) {
			if (Rand(4) == 1) {
				float tmp = Rnd(-2.0f, 2.0f);
				float tmp2 = Rnd(-2.0f, 2.0f);
				int tmp3 = Rand(360);
				de = CreateDecal(Rand(2, 3), EntityX(r->obj) + tmp, 0.003f, EntityZ(r->obj) + tmp2, 90.0f, float(tmp3), 0.0f);
				de->Size = Rnd(0.1f, 0.4f);
				ScaleSprite(de->obj, de->Size, de->Size);
				EntityAlpha(de->obj, Rnd(0.85f, 0.95f));
			}

			if (Rand(4) == 1) {
				float tmp4 = Rnd(-2.0f, 2.0f);
				float tmp5 = Rnd(-2.0f, 2.0f);
				de = CreateDecal(0, EntityX(r->obj) + tmp4, 0.003f, EntityZ(r->obj) + tmp5, 90.0f, float(Rand(360)), 0.0f);
				de->Size = Rnd(0.5f, 0.7f);
				EntityAlpha(de->obj, 0.7f);
				de->ID = 1;
				ScaleSprite(de->obj, de->Size, de->Size);
				EntityAlpha(de->obj, Rnd(0.7f, 0.85f));
			}
		}

		if (r->roomTemplate->Name == "start" && IntroEnabled == 0) {
			PositionEntity(Collider, EntityX(r->obj) + 3584.0f * RoomScale, 704.0f * RoomScale, EntityZ(r->obj) + 1024.0f * RoomScale);
			PlayerRoom = r;
			it = CreateItem("Class D Orientation Leaflet", "paper", 1.0f, 1.0f, 1.0f);
			it->Picked = 1;
			it->Dropped = -1;
			it->itemtemplate->found = 1;
			Inventory(0) = it;
			HideEntity(it->collider);
			EntityType(it->collider, HIT_ITEM);
			EntityParent(it->collider, 0);
			ItemAmount++;
			it = CreateItem("Document SCP-173", "paper", 1.0f, 1.0f, 1.0f);
			it->Picked = 1;
			it->Dropped = -1;
			it->itemtemplate->found = 1;
			Inventory(1) = it;
			HideEntity(it->collider);
			EntityType(it->collider, HIT_ITEM);
			EntityParent(it->collider, 0);
			ItemAmount++;
		} else if (int(r->roomTemplate->Name == "173") & IntroEnabled) {
			PositionEntity(Collider, EntityX(r->obj), 1.0f, EntityZ(r->obj));
			PlayerRoom = r;
		}
	}

	bbRef<RoomTemplate> rt;
	for (rt = bbFirst<RoomTemplate>(); rt != nullptr; rt = bbAfter(rt)) {
		FreeEntity(rt->obj);
	}

	bbRef<TempWayPoint> tw;
	for (tw = bbFirst<TempWayPoint>(); tw != nullptr; tw = bbAfter(tw)) {
		bbDelete(tw);
	}

	TurnEntity(Collider, 0.0f, float(Rand(160, 200)), 0.0f);

	ResetEntity(Collider);

	if (SelectedMap == "") InitEvents();

	for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
		if (e->EventName == "room2nuke") {
			e->EventState = 1.0f;
			DebugLog("room2nuke");
		}
		if (e->EventName == "room106") {
			e->EventState2 = 1.0f;
			DebugLog("room106");
		}
		if (e->EventName == "room2sl") {
			e->EventState3 = 1.0f;
			DebugLog("room2sl");
		}
	}

	MoveMouse(viewport_center_x, viewport_center_y); // 320, 240

	AASetFont(Font1);

	HidePointer();

	BlinkTimer = -10.0f;
	BlurTimer = 100.0f;
	Stamina = 100.0f;

	for (i = 0; i <= 70; i++) {
		FPSfactor = 1.0f;
		FlushKeys();
		MovePlayer();
		UpdateDoors();
		UpdateNPCs();
		UpdateWorld();
		// Cls
		if (bbInt(float(i) * 0.27f) != bbInt(float(i - 1) * 0.27f)) {
			DrawLoading(80 + bbInt(float(i) * 0.27f));
		}
	}

	FreeTextureCache();
	DrawLoading(100);

	FlushKeys();
	FlushMouse();

	DropSpeed = 0.0f;

	PrevTime = MilliSecs();
	dumpWorld("new game");
	CatchErrors("InitNewGame");
}

void InitLoadGame() {
	int i = 0;
	float x = 0.0f, z = 0.0f;
	bbRef<Chunk> ch;
	CatchErrors("Uncaught (InitLoadGame)");
	bbRef<Door> d;
	bbRef<SecurityCam> sc;
	bbRef<RoomTemplate> rt;
	bbRef<Event> e;

	DrawLoading(80);

	for (d = bbFirst<Door>(); d != nullptr; d = bbAfter(d)) {
		EntityParent(d->obj, 0);
		if (d->obj2 != 0) EntityParent(d->obj2, 0);
		if (d->frameobj != 0) EntityParent(d->frameobj, 0);
		if (d->buttons[0] != 0) EntityParent(d->buttons[0], 0);
		if (d->buttons[1] != 0) EntityParent(d->buttons[1], 0);
	}

	for (sc = bbFirst<SecurityCam>(); sc != nullptr; sc = bbAfter(sc)) {
		sc->angle = EntityYaw(sc->obj) + sc->angle;
		EntityParent(sc->obj, 0);
	}

	ResetEntity(Collider);

	// InitEvents()

	DrawLoading(90);

	MoveMouse(viewport_center_x, viewport_center_y);

	AASetFont(Font1);

	HidePointer();

	BlinkTimer = BLINKFREQ;
	Stamina = 100.0f;

	for (rt = bbFirst<RoomTemplate>(); rt != nullptr; rt = bbAfter(rt)) {
		if (rt->obj != 0) {
			FreeEntity(rt->obj);
			rt->obj = 0;
		}
	}

	DropSpeed = 0.0f;

	for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
		// Loading the necessary stuff for dimension1499, but this will only be done if the player is in this dimension already
		if (e->EventName == "dimension1499") {
			if (bbEq(e->EventState, 2.0f)) {
				DrawLoading(91);
				e->room->Objects[0] = CreatePlane();
				int planetex = LoadTexture_Strict("GFX\\map\\dimension1499\\grit3.jpg");
				EntityTexture(e->room->Objects[0], planetex);
				FreeTexture(planetex);
				PositionEntity(e->room->Objects[0], 0.0f, EntityY(e->room->obj), 0.0f);
				EntityType(e->room->Objects[0], HIT_MAP);
				// EntityParent e\room\Objects[0],e\room\obj
				DrawLoading(92);
				NTF_1499Sky = sky_CreateSky("GFX\\map\\sky\\1499sky");
				DrawLoading(93);
				for (i = 1; i <= 15; i++) {
					e->room->Objects[i] = LoadMesh_Strict("GFX\\map\\dimension1499\\1499object" + bbStr(i) + ".b3d");
					HideEntity(e->room->Objects[i]);
				}
				DrawLoading(96);
				CreateChunkParts(e->room);
				DrawLoading(97);
				x = EntityX(e->room->obj);
				z = EntityZ(e->room->obj);
				for (i = -2; i <= 2; i += 2) {
					ch = CreateChunk(-1, x * (float(i) * 2.5f), EntityY(e->room->obj), z);
				}
				DrawLoading(98);
				UpdateChunks(e->room, 15, 0);
				// MoveEntity Collider,0,10,0
				// ResetEntity Collider

				DebugLog("Loaded dimension1499 successful");

				break;
			}
		}
	}

	FreeTextureCache();

	CatchErrors("InitLoadGame");
	DrawLoading(100);

	PrevTime = MilliSecs();
	FPSfactor = 0.0f;
	ResetInput();
}
