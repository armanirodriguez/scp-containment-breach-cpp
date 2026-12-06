// Machine-translated from Main.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

// SCP - Containment Breach

//    The game is based on the works of the SCP Foundation community (http://www.scp-wiki.net/).

//    The source code is licensed under Creative Commons Attribution-ShareAlike 3.0 License.
//    http://creativecommons.org/licenses/by-sa/3.0/

//    See Credits.txt for a list of contributors

// [C++ port] Local InitErrorStr$ = ""
// If FileSize("bb_fmod.dll")=0 Then InitErrorStr=InitErrorStr+ "bb_fmod.dll"+Chr(13)+Chr(10)
// [C++ port] If FileSize("fmod.dll")=0 Then InitErrorStr=InitErrorStr+ "fmod.dll"+Chr(13)+Chr(10)
// [C++ port] If FileSize("zlibwapi.dll")=0 Then InitErrorStr=InitErrorStr+ "zlibwapi.dll"+Chr(13)+Chr(10)

// [C++ port] If Len(InitErrorStr)>0 Then
// [C++ port] RuntimeError "The following DLLs were not found in the game directory:"+Chr(13)+Chr(10)+Chr(13)+Chr(10)+InitErrorStr
// [C++ port] EndIf

static int ErrorFileInd;
static int CheckFPS, ElapsedLoops, FPS;
static float ElapsedTime;

int MilliSecs2() {
	int retVal = MilliSecs();
	if (retVal < 0) retVal += (-2147483647 - 1);
	return retVal;
}
// --------------------------------------- random -------------------------------------------------------

// --------------------------------------- Some new 1.3 -functions -------------------------------------------------------

int ScaledMouseX() {
	return bbInt((float(MouseX()) - float(RealGraphicWidth) * 0.5f * (1.0f - AspectRatioRatio)) * float(GraphicWidth) / (float(RealGraphicWidth) * AspectRatioRatio));
}

int ScaledMouseY() {
	return bbInt(float(MouseY()) * float(GraphicHeight) / float(RealGraphicHeight));
}

void PlayStartupVideos() {
	if (GetINIInt("options.ini", "options", "play startup video") == 0) return;

	int Cam = CreateCamera();
	CameraClsMode(Cam, 0, 1);
	int Quad = CreateQuad();
	int Texture = CreateTexture(2048, 2048, 256 | 16 | 32);
	EntityTexture(Quad, Texture);
	EntityFX(Quad, 1);
	CameraRange(Cam, 0.01f, 100.0f);
	TranslateEntity(Cam, 1.0f / 2048.0f, -1.0f / 2048.0f, -1.0f);
	EntityParent(Quad, Cam, 1);

	int ScaledGraphicHeight = 0;
	float Ratio = float(RealGraphicWidth) / float(RealGraphicHeight);
	if (Ratio > 1.76f && Ratio < 1.78f) {
		ScaledGraphicHeight = RealGraphicHeight;
		DebugLog("Not Scaled");
	} else {
		ScaledGraphicHeight = bbInt(float(RealGraphicWidth) / (16.0f / 9.0f));
		DebugLog("Scaled: " + bbStr(ScaledGraphicHeight));
	}

	std::string moviefile = "GFX\\menu\\startup_Undertow";
	BlitzMovie_Open(moviefile + ".avi"); // Get movie size
	int moview = BlitzMovie_GetWidth();
	int movieh = BlitzMovie_GetHeight();
	BlitzMovie_Close();
	int image = CreateImage(moview, movieh);
	int SplashScreenVideo = BlitzMovie_OpenDecodeToImage(moviefile + ".avi", image, 0);
	SplashScreenVideo = BlitzMovie_Play();
	int SplashScreenAudio = StreamSound_Strict(moviefile + ".ogg", SFXVolume, 0);
	do {
		Cls();
		ProjectImage(image, float(RealGraphicWidth), float(ScaledGraphicHeight), Quad, Texture);
		Flip();
	} while ([&] { int tmp = GetKey(); return !(tmp | int(!IsStreamPlaying_Strict(SplashScreenAudio))); }());
	StopStream_Strict(SplashScreenAudio);
	BlitzMovie_Stop();
	BlitzMovie_Close();
	FreeImage(image);

	Cls();
	Flip();

	moviefile = "GFX\\menu\\startup_TSS";
	BlitzMovie_Open(moviefile + ".avi"); // Get movie size
	moview = BlitzMovie_GetWidth();
	movieh = BlitzMovie_GetHeight();
	BlitzMovie_Close();
	image = CreateImage(moview, movieh);
	SplashScreenVideo = BlitzMovie_OpenDecodeToImage(moviefile + ".avi", image, 0);
	SplashScreenVideo = BlitzMovie_Play();
	SplashScreenAudio = StreamSound_Strict(moviefile + ".ogg", SFXVolume, 0);
	do {
		Cls();
		ProjectImage(image, float(RealGraphicWidth), float(ScaledGraphicHeight), Quad, Texture);
		Flip();
	} while ([&] { int tmp2 = GetKey(); return !(tmp2 | int(!IsStreamPlaying_Strict(SplashScreenAudio))); }());
	StopStream_Strict(SplashScreenAudio);
	BlitzMovie_Stop();
	BlitzMovie_Close();

	FreeTexture(Texture);
	FreeEntity(Quad);
	FreeEntity(Cam);
	FreeImage(image);
	Cls();
	Flip();
}

void ProjectImage(int img, float w, float h, int Quad, int Texture) {
	float img_w = float(ImageWidth(img));
	float img_h = float(ImageHeight(img));
	if (img_w > 2048.0f) img_w = 2048.0f;
	if (img_h > 2048.0f) img_h = 2048.0f;
	if (img_w < 1.0f) img_w = 1.0f;
	if (img_h < 1.0f) img_h = 1.0f;

	if (w > 2048.0f) w = 2048.0f;
	if (h > 2048.0f) h = 2048.0f;
	if (w < 1.0f) w = 1.0f;
	if (h < 1.0f) h = 1.0f;

	float w_rel = w / img_w;
	float h_rel = h / img_h;
	float g_rel = 2048.0f / float(RealGraphicWidth);
	int dst_x = bbInt(1024.0f - img_w / 2.0f);
	int dst_y = bbInt(1024.0f - img_h / 2.0f);
	CopyRect(0, 0, bbInt(img_w), bbInt(img_h), dst_x, dst_y, ImageBuffer(img), TextureBuffer(Texture));
	ScaleEntity(Quad, w_rel * g_rel, h_rel * g_rel, 0.0001f);
	RenderWorld();
}

int CreateQuad() {
	int mesh = 0, surf = 0, v0 = 0, v1 = 0, v2 = 0, v3 = 0;

	mesh = CreateMesh();
	surf = CreateSurface(mesh);
	v0 = AddVertex(surf, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
	v1 = AddVertex(surf, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f);
	v2 = AddVertex(surf, 1.0f, -1.0f, 0.0f, 1.0f, 1.0f);
	v3 = AddVertex(surf, -1.0f, -1.0f, 0.0f, 0.0f, 1.0f);
	AddTriangle(surf, v0, v1, v2);
	AddTriangle(surf, v0, v2, v3);
	UpdateNormals(mesh);
	return mesh;
}

void ResetInput() {
	FlushKeys();
	FlushMouse();
	MouseHit1 = 0;
	MouseHit2 = 0;
	MouseDown1 = 0;
	MouseUp1 = 0;
	MouseHit(1);
	MouseHit(2);
	MouseDown(1);
	GrabbedEntity = 0;
	Input_ResetTime = 10.0f;
}


// Data statements of the whole program, in source order
const bbDataItem bbData[] = {
    // .sky_skyboxdata
    "_back",
    -1,
    1,
    -1,
    0,
    0,
    1,
    1,
    -1,
    1,
    0,
    1,
    -1,
    -1,
    1,
    1,
    -1,
    -1,
    -1,
    0,
    1,
    "_left",
    1,
    1,
    -1,
    0,
    0,
    1,
    1,
    1,
    1,
    0,
    1,
    -1,
    1,
    1,
    1,
    1,
    -1,
    -1,
    0,
    1,
    "_front",
    1,
    1,
    1,
    0,
    0,
    -1,
    1,
    1,
    1,
    0,
    -1,
    -1,
    1,
    1,
    1,
    1,
    -1,
    1,
    0,
    1,
    "_right",
    -1,
    1,
    1,
    0,
    0,
    -1,
    1,
    -1,
    1,
    0,
    -1,
    -1,
    -1,
    1,
    1,
    -1,
    -1,
    1,
    0,
    1,
    "_up",
    -1,
    1,
    1,
    0,
    0,
    1,
    1,
    1,
    1,
    0,
    1,
    1,
    -1,
    1,
    1,
    -1,
    1,
    -1,
    0,
    1,
    "_down",
    -1,
    -1,
    -1,
    1,
    0,
    1,
    -1,
    -1,
    1,
    1,
    1,
    -1,
    1,
    0,
    1,
    -1,
    -1,
    1,
    0,
    0,
    bbDataItem()};

// Top-level statements of Main.bb, in program order.
void bbMain() {
	// main-program variables declared by use or inside a block
	int samefound = 0;
	int n = 0;
	int WaitingTime = 0;
	int prevmousedown1 = 0;
	bbRef<Events> e;
	std::string RN;
	float darkA = 0.0f;
	std::string W;
	float V = 0.0f;
	int temp = 0;
	int i = 0;

	bbRestore(bbData);
	bbInclude_FMod();

	// Include "StrictLoads.bb": declarations only
	bbInclude_fullscreen_window_fix();
	bbInclude_KeyName();
	OptionFile = "options.ini";

	// Include "Blitz_Basic_Bank.bb": declarations only
	// Include "Blitz_File_FileName.bb": declarations only
	// [C++ port] Include "Blitz_File_ZipApi.bb"
	// [C++ port] Include "Update.bb"

	// Include "DevilParticleSystem.bb": declarations only
	ErrorFile = "error_log_";
	ErrorFileInd = 0;
	while (FileType(ErrorFile + bbStr(ErrorFileInd) + ".txt") != 0) {
		ErrorFileInd++;
	}
	ErrorFile = ErrorFile + bbStr(ErrorFileInd) + ".txt";
	VersionNumber = "1.3.11";
	CompatibleNumber = "1.3.11";
	EnableSFXRelease = GetINIInt(OptionFile, "audio", "sfx release");
	EnableSFXRelease_Prev = EnableSFXRelease;
	CanOpenConsole = GetINIInt(OptionFile, "console", "enabled");
	ArrowIMG.dim(4);
	LauncherWidth = bbInt(Min(float(GetINIInt(OptionFile, "launcher", "launcher width")), 1024.0f));
	LauncherHeight = bbInt(Min(float(GetINIInt(OptionFile, "launcher", "launcher height")), 768.0f));
	LauncherEnabled = GetINIInt(OptionFile, "launcher", "launcher enabled");
	GraphicWidth = GetINIInt(OptionFile, "options", "width");
	GraphicHeight = GetINIInt(OptionFile, "options", "height");
	Depth = 0;
	Fullscreen = GetINIInt(OptionFile, "options", "fullscreen");
	SelectedGFXDriver = bbInt(Max(float(GetINIInt(OptionFile, "options", "gfx driver")), 1.0f));
	ShowFPS = GetINIInt(OptionFile, "options", "show FPS");
	TotalGFXModes = CountGfxModes3D();
	GfxModeWidths.dim(TotalGFXModes);
	GfxModeHeights.dim(TotalGFXModes);
	BorderlessWindowed = GetINIInt(OptionFile, "options", "borderless windowed");
	EnableRoomLights = GetINIInt(OptionFile, "options", "room lights enabled");
	TextureDetails = GetINIInt(OptionFile, "options", "texture details");
	switch (TextureDetails) {
		case 0: {
			TextureFloat = 0.8f;
			break;
		}
		case 1: {
			TextureFloat = 0.4f;
			break;
		}
		case 2: {
			TextureFloat = 0.0f;
			break;
		}
		case 3: {
			TextureFloat = -0.4f;
			break;
		}
		case 4: {
			TextureFloat = -0.8f;
			break;
		}
	}
	ConsoleOpening = GetINIInt(OptionFile, "console", "auto opening");
	SFXVolume = GetINIFloat(OptionFile, "audio", "sound volume");
	Bit16Mode = GetINIInt(OptionFile, "options", "16bit");

	bbInclude_AAText();

	if (LauncherEnabled) {
		AspectRatioRatio = 1.0f;
		UpdateLauncher();

		// New "fake fullscreen" - ENDSHN Psst, it's called borderless windowed mode --Love Mark,
		if (BorderlessWindowed) {
			DebugLog("Using Borderless Windowed Mode");
			Graphics3DExt(G_viewport_width, G_viewport_height, 0, 2);

			// -- Change the window style to 'WS_POPUP' and then set the window position to force the style to update.
			api_SetWindowLong(G_app_handle, C_GWL_STYLE, C_WS_POPUP);
			api_SetWindowPos(G_app_handle, C_HWND_TOP, G_viewport_x, G_viewport_y, G_viewport_width, G_viewport_height, C_SWP_SHOWWINDOW);

			RealGraphicWidth = G_viewport_width;
			RealGraphicHeight = G_viewport_height;

			AspectRatioRatio = float(GraphicWidth) / float(GraphicHeight) / (float(RealGraphicWidth) / float(RealGraphicHeight));

			Fullscreen = 0;
		} else {
			AspectRatioRatio = 1.0f;
			RealGraphicWidth = GraphicWidth;
			RealGraphicHeight = GraphicHeight;
			if (Fullscreen) {
				Graphics3DExt(GraphicWidth, GraphicHeight, 16 * Bit16Mode, 1);
			} else {
				Graphics3DExt(GraphicWidth, GraphicHeight, 0, 2);
			}
		}

	} else {
		for (i = 1; i <= TotalGFXModes; i++) {
			samefound = 0;
			for (n = 0; n <= TotalGFXModes - 1; n++) {
				if ((GfxModeWidths(n) == GfxModeWidth(i)) & (GfxModeHeights(n) == GfxModeHeight(i))) {
					samefound = 1;
					break;
				}
			}
			if (samefound == 0) {
				if ((GraphicWidth == GfxModeWidth(i)) & (GraphicHeight == GfxModeHeight(i))) SelectedGFXMode = GFXModes;
				GfxModeWidths(GFXModes) = GfxModeWidth(i);
				GfxModeHeights(GFXModes) = GfxModeHeight(i);
				GFXModes++;
			}
		}

		GraphicWidth = GfxModeWidths(SelectedGFXMode);
		GraphicHeight = GfxModeHeights(SelectedGFXMode);

		// New "fake fullscreen" - ENDSHN Psst, it's called borderless windowed mode --Love Mark,
		if (BorderlessWindowed) {
			DebugLog("Using Faked Fullscreen");
			Graphics3DExt(G_viewport_width, G_viewport_height, 0, 2);

			// -- Change the window style to 'WS_POPUP' and then set the window position to force the style to update.
			api_SetWindowLong(G_app_handle, C_GWL_STYLE, C_WS_POPUP);
			api_SetWindowPos(G_app_handle, C_HWND_TOP, G_viewport_x, G_viewport_y, G_viewport_width, G_viewport_height, C_SWP_SHOWWINDOW);

			RealGraphicWidth = G_viewport_width;
			RealGraphicHeight = G_viewport_height;

			AspectRatioRatio = float(GraphicWidth) / float(GraphicHeight) / (float(RealGraphicWidth) / float(RealGraphicHeight));

			Fullscreen = 0;
		} else {
			AspectRatioRatio = 1.0f;
			RealGraphicWidth = GraphicWidth;
			RealGraphicHeight = GraphicHeight;
			if (Fullscreen) {
				Graphics3DExt(GraphicWidth, GraphicHeight, 16 * Bit16Mode, 1);
			} else {
				Graphics3DExt(GraphicWidth, GraphicHeight, 0, 2);
			}
		}
	}
	MenuScale = float(GraphicHeight) / 1024.0f;

	SetBuffer(BackBuffer());
	Framelimit = GetINIInt(OptionFile, "options", "framelimit");
	Vsync = GetINIInt(OptionFile, "options", "vsync");
	Opt_AntiAlias = GetINIInt(OptionFile, "options", "antialias");
	CurrFrameLimit = float(Framelimit - 19) / 100.0f;
	ScreenGamma = GetINIFloat(OptionFile, "options", "screengamma");
	SeedRnd(MilliSecs());
	CanSave = 1;

	AppTitle("SCP - Containment Breach v" + VersionNumber);

	PlayStartupVideos();
	CursorIMG = LoadImage_Strict("GFX\\cursor.png");
	LoadingBack = LoadImage_Strict("Loadingscreens\\loadingback.jpg");
	InitLoadingScreens("Loadingscreens\\loadingscreens.ini");

	InitAAFont();
	// For some reason, Blitz3D doesn't load fonts that have filenames that
	// don't match their "internal name" (i.e. their display name in applications
	// like Word and such). As a workaround, I moved the files and renamed them so they
	// can load without FastText.
	Font1 = AALoadFont("GFX\\font\\cour\\Courier New.ttf", bbInt(19.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);
	Font2 = AALoadFont("GFX\\font\\courbd\\Courier New.ttf", bbInt(58.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);
	Font3 = AALoadFont("GFX\\font\\DS-DIGI\\DS-Digital.ttf", bbInt(22.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);
	Font4 = AALoadFont("GFX\\font\\DS-DIGI\\DS-Digital.ttf", bbInt(60.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);
	Font5 = AALoadFont("GFX\\font\\Journal\\Journal.ttf", bbInt(58.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);

	ConsoleFont = AALoadFont("Blitz", bbInt(20.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0, 1);

	AASetFont(Font2);
	BlinkMeterIMG = LoadImage_Strict("GFX\\blinkmeter.jpg");

	DrawLoading(0, 1);
	viewport_center_x = GraphicWidth >> 1;
	viewport_center_y = GraphicHeight >> 1;
	mouselook_x_inc = 0.3f;
	mouselook_y_inc = 0.3f;
	mouse_left_limit = 250;
	mouse_right_limit = GraphicsWidth() - 250;
	mouse_top_limit = 150;
	mouse_bottom_limit = GraphicsHeight() - 150;
	KEY_RIGHT = GetINIInt(OptionFile, "binds", "Right key");
	KEY_LEFT = GetINIInt(OptionFile, "binds", "Left key");
	KEY_UP = GetINIInt(OptionFile, "binds", "Up key");
	KEY_DOWN = GetINIInt(OptionFile, "binds", "Down key");
	KEY_BLINK = GetINIInt(OptionFile, "binds", "Blink key");
	KEY_SPRINT = GetINIInt(OptionFile, "binds", "Sprint key");
	KEY_INV = GetINIInt(OptionFile, "binds", "Inventory key");
	KEY_CROUCH = GetINIInt(OptionFile, "binds", "Crouch key");
	KEY_SAVE = GetINIInt(OptionFile, "binds", "Save key");
	KEY_CONSOLE = GetINIInt(OptionFile, "binds", "Console key");
	MouseSmooth = GetINIFloat(OptionFile, "options", "mouse smoothing", 1.0f);
	Playable = 1;
	BlinkEffect = 1.0f;
	StaminaEffect = 1.0f;

	bbInclude_Achievements();
	InvertMouse = GetINIInt(OptionFile, "options", "invert mouse y");
	NoClipSpeed = 2.0f;
	CoffinDistance = 100.0f;
	LightsOn = 1;
	OtherOpen = nullptr;
	DrawArrowIcon.dim(4);

	// misc ---------------------------------------------------------------------------------------------------------------

	bbInclude_Difficulty();
	RadioState.dim(10);
	RadioState3.dim(10);
	RadioState4.dim(9);
	RadioCHN.dim(8);
	OldAiPics.dim(5);
	ConsoleFlushSnd = 0;
	ConsoleMusFlush = 0;
	ConsoleMusPlay = 0;
	InfiniteStamina = 0;
	IsNVGBlinking = 0;
	ConsoleReissue = nullptr;
	ConsoleR = 255;
	ConsoleG = 255;
	ConsoleB = 255;

	ConsoleR = 0;
	ConsoleG = 255;
	ConsoleB = 255;
	CreateConsoleMsg("Console commands: ");
	CreateConsoleMsg("  - teleport [room name]");
	CreateConsoleMsg("  - godmode [on/off]");
	CreateConsoleMsg("  - noclip [on/off]");
	CreateConsoleMsg("  - noclipspeed [x] (default = 2.0)");
	CreateConsoleMsg("  - wireframe [on/off]");
	CreateConsoleMsg("  - debughud [on/off]");
	CreateConsoleMsg("  - camerafog [near] [far]");
	CreateConsoleMsg(" ");
	CreateConsoleMsg("  - status");
	CreateConsoleMsg("  - heal");
	CreateConsoleMsg(" ");
	CreateConsoleMsg("  - spawnitem [item name]");
	CreateConsoleMsg(" ");
	CreateConsoleMsg("  - 173speed [x] (default = 35)");
	CreateConsoleMsg("  - disable173/enable173");
	CreateConsoleMsg("  - disable106/enable106");
	CreateConsoleMsg("  - 173state/106state/096state");
	CreateConsoleMsg("  - spawn [npc type]");
	BumpEnabled = GetINIInt("options.ini", "options", "bump mapping enabled");
	HUDenabled = GetINIInt("options.ini", "options", "HUD enabled");
	Brightness = bbInt(GetINIFloat("options.ini", "options", "brightness"));
	CameraFogNear = GetINIFloat("options.ini", "options", "camera fog near");
	CameraFogFar = GetINIFloat("options.ini", "options", "camera fog far");
	StoredCameraFogFar = CameraFogFar;
	MouseSens = GetINIFloat("options.ini", "options", "mouse sensitivity");
	EnableVRam = GetINIInt("options.ini", "options", "enable vram");

	// Include "Dreamfilter.bb": declarations only
	LightSpriteTex.dim(10);
	TempSoundIndex = 0;
	Music.dim(40);
	Music(0) = "The Dread";
	Music(1) = "HeavyContainment";
	Music(2) = "EntranceZone";
	Music(3) = "PD";
	Music(4) = "079";
	Music(5) = "GateB1";
	Music(6) = "GateB2";
	Music(7) = "Room3Storage";
	Music(8) = "Room049";
	Music(9) = "8601";
	Music(10) = "106";
	Music(11) = "Menu";
	Music(12) = "8601Cancer";
	Music(13) = "Intro";
	Music(14) = "178";
	Music(15) = "PDTrench";
	Music(16) = "205";
	Music(17) = "GateA";
	Music(18) = "1499";
	Music(19) = "1499Danger";
	Music(20) = "049Chase";
	Music(21) = "..\\Ending\\MenuBreath";
	Music(22) = "914";
	Music(23) = "Ending";
	Music(24) = "Credits";
	Music(25) = "SaveMeFrom";
	MusicVolume = GetINIFloat(OptionFile, "audio", "music volume");
	MusicCHN = StreamSound_Strict("SFX\\Music\\" + Music(2) + ".ogg", MusicVolume, Mode);
	CurrMusicVolume = 1.0f;
	NowPlaying = 2;
	ShouldPlay = 11;
	CurrMusic = 1;

	DrawLoading(10, 1);
	OpenDoorSFX.dim(3, 3);
	CloseDoorSFX.dim(3, 3);
	DecaySFX.dim(5);

	DrawLoading(20, 1);
	RustleSFX.dim(3);
	DripSFX.dim(4);
	RadioSFX.dim(5, 10);
	PickSFX.dim(10);
	AmbientSFXAmount.dim(6);
	// 0 = light containment, 1 = heavy containment, 2 = entrance
	AmbientSFXAmount(0) = 8;
	AmbientSFXAmount(1) = 11;
	AmbientSFXAmount(2) = 12;
	// 3 = general, 4 = pre-breach
	AmbientSFXAmount(3) = 15;
	AmbientSFXAmount(4) = 5;
	// 5 = forest
	AmbientSFXAmount(5) = 10;
	AmbientSFX.dim(6, 15);
	OldManSFX.dim(8);
	Scp173SFX.dim(3);
	HorrorSFX.dim(20);

	DrawLoading(25, 1);
	IntroSFX.dim(20);
	AlarmSFX.dim(5);
	CommotionState.dim(25);
	BreathSFX.dim(2, 5);
	NeckSnapSFX.dim(3);
	DamageSFX.dim(9);
	MTFSFX.dim(8);
	CoughSFX.dim(3);
	StepSFX.dim(5, 2, 8);
	Step2SFX.dim(6);

	DrawLoading(30, 1);
	PlayCustomMusic = 0;
	CustomMusic = 0;
	MonitorTimer = 0.0f;
	MonitorTimer2 = 0.0f;
	NoTarget = 0;
	NVGImages = LoadAnimImage("GFX\\battery.png", 64, 64, 0, 2);
	MaskImage(NVGImages, 255, 0, 255);
	Wearing1499 = 0;
	EnableUserTracks = GetINIInt(OptionFile, "audio", "enable user tracks");
	UserTrackMode = GetINIInt(OptionFile, "audio", "user track setting");
	UserTrackCheck = 0;
	UserTrackCheck2 = 0;
	UserTrackMusicAmount = 0;
	UserTrackFlag = 0;
	UserTrackName.dim(256);
	OptionsMenu = 0;
	QuitMSG = 0;
	InFacility = 1;
	PrevMusicVolume = MusicVolume;
	PrevSFXVolume = SFXVolume;
	DeafPlayer = 0;
	DeafTimer = 0.0f;
	IsZombie = 0;
	room2gw_brokendoor = 0;
	room2gw_x = 0.0f;
	room2gw_z = 0.0f;
	menuroomscale = 8.0f / 2048.0f;
	CurrMenu_TestIMG = "";
	ParticleAmount = GetINIInt(OptionFile, "options", "particle amount");
	NavImages.dim(5);
	for (i = 0; i <= 3; i++) {
		NavImages(i) = LoadImage_Strict("GFX\\navigator\\roomborder" + bbStr(i) + ".png");
		MaskImage(NavImages(i), 255, 0, 255);
	}
	NavImages(4) = LoadImage_Strict("GFX\\navigator\\batterymeter.png");
	NavBG = CreateImage(GraphicWidth, GraphicHeight);

	DrawLoading(35, 1);

	// ----------------------------------------------  Items  -----------------------------------------------------

	bbInclude_Items();

	// --------------------------------------- Particles ------------------------------------------------------------

	bbInclude_Particles();
	BigDoorOBJ.dim(2);
	HeavyDoorObj.dim(2);
	OBJTunnel.dim(7);

	DrawLoading(40, 1);

	bbInclude_MapSystem();

	DrawLoading(80, 1);

	// Include "NPCs.bb": declarations only

	// Include "UpdateEvents.bb": declarations only

	Collisions(HIT_PLAYER, HIT_MAP, 2, 2);
	Collisions(HIT_PLAYER, HIT_PLAYER, 1, 3);
	Collisions(HIT_ITEM, HIT_MAP, 2, 2);
	Collisions(HIT_APACHE, HIT_APACHE, 1, 2);
	Collisions(HIT_178, HIT_MAP, 2, 2);
	Collisions(HIT_178, HIT_178, 1, 3);
	Collisions(HIT_DEAD, HIT_MAP, 2, 2);

	DrawLoading(90, 1);
	LightSpriteTex.dim(5);
	DecalTextures.dim(20);
	UnableToMove = 0;
	ShouldEntitiesFall = 1;
	PlayerFallingPickDistance = 10.0f;
	Save_MSG = "";
	Save_MSG_Timer = 0.0f;
	Save_MSG_Y = 0.0f;
	MTF_CameraCheckTimer = 0.0f;
	MTF_CameraCheckDetected = 0;

	// ---------------------------------------------------------------------------------------------------

	bbInclude_Menu();
	MainMenuOpen = 1;
	m = bbNew<MEMORYSTATUS>();

	FlushKeys();
	FlushMouse();

	DrawLoading(100, 1);

	LoopDelay = MilliSecs();
	UpdateParticles_Time = 0.0f;
	Input_ResetTime = 0.0f;
	I_427 = bbNew<SCP427>();
	I_Zone = bbNew<MapZones>();

	// ----------------------------------------------------------------------------------------------------------------------------------------------------
	// ----------------------------------------------       		MAIN LOOP                 ---------------------------------------------------------------
	// ----------------------------------------------------------------------------------------------------------------------------------------------------

	for (;;) {
		Cls();

		CurTime = MilliSecs2();
		ElapsedTime = float(CurTime - PrevTime) / 1000.0f;
		PrevTime = CurTime;
		PrevFPSFactor = FPSfactor;
		FPSfactor = Max(Min(ElapsedTime * 70.0f, 5.0f), 0.2f);
		FPSfactor2 = FPSfactor;

		if (MenuOpen || InvOpen || OtherOpen != nullptr || ConsoleOpen || SelectedDoor != nullptr || SelectedScreen != nullptr || Using294) FPSfactor = 0.0f;

		if (Framelimit > 0) {
			// Framelimit
			WaitingTime = bbInt(1000.0f / float(Framelimit) - float(MilliSecs2() - LoopDelay));
			Delay(WaitingTime);

			LoopDelay = MilliSecs2();
		}

		// Counting the fps
		if (CheckFPS < MilliSecs2()) {
			FPS = ElapsedLoops;
			ElapsedLoops = 0;
			CheckFPS = MilliSecs2() + 1000;
		}
		ElapsedLoops++;

		if (Input_ResetTime <= 0.0f) {
			DoubleClick = 0;
			MouseHit1 = MouseHit(1);
			if (MouseHit1) {
				if (MilliSecs2() - LastMouseHit1 < 800) DoubleClick = 1;
				LastMouseHit1 = MilliSecs2();
			}

			prevmousedown1 = MouseDown1;
			MouseDown1 = MouseDown(1);
			if (prevmousedown1 == 1 && MouseDown1 == 0) {
				MouseUp1 = 1;
			} else {
				MouseUp1 = 0;
			}

			MouseHit2 = MouseHit(2);

			if (!MouseDown1 && !MouseHit1) GrabbedEntity = 0;
		} else {
			Input_ResetTime = Max(Input_ResetTime - FPSfactor, 0.0f);
		}

		UpdateMusic();
		if (EnableSFXRelease) AutoReleaseSounds();

		if (MainMenuOpen) {
			if (ShouldPlay == 21) {
				EndBreathSFX = LoadSound("SFX\\Ending\\MenuBreath.ogg");
				EndBreathCHN = PlaySound(EndBreathSFX);
				ShouldPlay = 66;
			} else if (ShouldPlay == 66) {
				if (!ChannelPlaying(EndBreathCHN)) {
					FreeSound(EndBreathSFX);
					ShouldPlay = 11;
				}
			} else {
				ShouldPlay = 11;
			}
			UpdateMainMenu();
		} else {
			UpdateStreamSounds();

			ShouldPlay = bbInt(Min(float(PlayerZone), 2.0f));

			DrawHandIcon = 0;

			RestoreSanity = 1;
			ShouldEntitiesFall = 1;

			if (FPSfactor > 0.0f && PlayerRoom->RoomTemplate->Name != "dimension1499") UpdateSecurityCams();

			if (PlayerRoom->RoomTemplate->Name != "pocketdimension" && PlayerRoom->RoomTemplate->Name != "gatea" && PlayerRoom->RoomTemplate->Name != "exit1" && !MenuOpen && !ConsoleOpen && !InvOpen) {
				if (Rand(1500) == 1) {
					for (i = 0; i <= 5; i++) {
						if (AmbientSFX(i, CurrAmbientSFX) != 0) {
							if (ChannelPlaying(AmbientSFXCHN) == 0) {
								FreeSound_Strict(AmbientSFX(i, CurrAmbientSFX));
								AmbientSFX(i, CurrAmbientSFX) = 0;
							}
						}
					}

					float tmp = Rnd(-1.0f, 1.0f);
					PositionEntity(SoundEmitter, EntityX(Camera) + tmp, 0.0f, EntityZ(Camera) + Rnd(-1.0f, 1.0f));

					if (Rand(3) == 1) PlayerZone = 3;

					if (PlayerRoom->RoomTemplate->Name == "173") {
						PlayerZone = 4;
					} else if (PlayerRoom->RoomTemplate->Name == "room860") {
						for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
							if (e->EventName == "room860") {
								if (bbEq(e->EventState, 1.0f)) {
									PlayerZone = 5;
									PositionEntity(SoundEmitter, EntityX(SoundEmitter), 30.0f, EntityZ(SoundEmitter));
								}

								break;
							}
						}
					}

					CurrAmbientSFX = Rand(0, AmbientSFXAmount(PlayerZone) - 1);

					switch (PlayerZone) {
						case 0:
						case 1:
						case 2: {
							if (AmbientSFX(PlayerZone, CurrAmbientSFX) == 0) AmbientSFX(PlayerZone, CurrAmbientSFX) = LoadSound_Strict("SFX\\Ambient\\Zone" + bbStr(PlayerZone + 1) + "\\ambient" + bbStr(CurrAmbientSFX + 1) + ".ogg");
							break;
						}
						case 3: {
							if (AmbientSFX(PlayerZone, CurrAmbientSFX) == 0) AmbientSFX(PlayerZone, CurrAmbientSFX) = LoadSound_Strict("SFX\\Ambient\\General\\ambient" + bbStr(CurrAmbientSFX + 1) + ".ogg");
							break;
						}
						case 4: {
							if (AmbientSFX(PlayerZone, CurrAmbientSFX) == 0) AmbientSFX(PlayerZone, CurrAmbientSFX) = LoadSound_Strict("SFX\\Ambient\\Pre-breach\\ambient" + bbStr(CurrAmbientSFX + 1) + ".ogg");
							break;
						}
						case 5: {
							if (AmbientSFX(PlayerZone, CurrAmbientSFX) == 0) AmbientSFX(PlayerZone, CurrAmbientSFX) = LoadSound_Strict("SFX\\Ambient\\Forest\\ambient" + bbStr(CurrAmbientSFX + 1) + ".ogg");
							break;
						}
					}

					AmbientSFXCHN = PlaySound2(AmbientSFX(PlayerZone, CurrAmbientSFX), Camera, SoundEmitter);
				}
				UpdateSoundOrigin(AmbientSFXCHN, Camera, SoundEmitter);

				if (Rand(50000) == 3) {
					RN = PlayerRoom->RoomTemplate->Name;
					if (RN != "room860" && RN != "room1123" && RN != "173" && RN != "dimension1499") {
						if (FPSfactor > 0.0f) LightBlink = Rnd(1.0f, 2.0f);
						PlaySound_Strict(LoadTempSound("SFX\\SCP\\079\\Broadcast" + bbStr(Rand(1, 7)) + ".ogg"));
					}
				}
			}

			UpdateCheckpoint1 = 0;
			UpdateCheckpoint2 = 0;

			if (!MenuOpen && !InvOpen && OtherOpen == nullptr && SelectedDoor == nullptr && ConsoleOpen == 0 && Using294 == 0 && SelectedScreen == nullptr && EndingTimer >= 0.0f) {
				LightVolume = CurveValue(TempLightVolume, LightVolume, 50.0f);
				CameraFogRange(Camera, CameraFogNear * LightVolume, CameraFogFar * LightVolume);
				CameraFogColor(Camera, 0.0f, 0.0f, 0.0f);
				CameraFogMode(Camera, 1);
				CameraRange(Camera, 0.05f, Min(CameraFogFar * LightVolume * 1.5f, 28.0f));
				if (PlayerRoom->RoomTemplate->Name != "pocketdimension") {
					CameraClsColor(Camera, 0.0f, 0.0f, 0.0f);
				}

				AmbientLight(float(Brightness), float(Brightness), float(Brightness));
				PlayerSoundVolume = CurveValue(0.0f, PlayerSoundVolume, 5.0f);

				CanSave = 1;
				UpdateDeafPlayer();
				UpdateEmitters();
				MouseLook();
				if (PlayerRoom->RoomTemplate->Name == "dimension1499" && QuickLoadPercent > 0 && QuickLoadPercent < 100) {
					ShouldEntitiesFall = 0;
				}
				MovePlayer();
				InFacility = CheckForPlayerInFacility();
				if (PlayerRoom->RoomTemplate->Name == "dimension1499") {
					if (QuickLoadPercent == -1 || QuickLoadPercent == 100) {
						UpdateDimension1499();
					}
					UpdateLeave1499();
				} else if (int(PlayerRoom->RoomTemplate->Name == "gatea") | ((PlayerRoom->RoomTemplate->Name == "exit1") & (EntityY(Collider) > 1040.0f * RoomScale))) {
					UpdateDoors();
					if (QuickLoadPercent == -1 || QuickLoadPercent == 100) {
						UpdateEndings();
					}
					UpdateScreens();
					UpdateRoomLights(Camera);
				} else {
					UpdateDoors();
					if (QuickLoadPercent == -1 || QuickLoadPercent == 100) {
						UpdateEvents();
					}
					UpdateScreens();
					TimeCheckpointMonitors();
					Update294();
					UpdateRoomLights(Camera);
				}
				UpdateDecals();
				UpdateMTF();
				UpdateNPCs();
				UpdateItems();
				UpdateParticles();
				Use427();
				UpdateMonitorSaving();
				// Added a simple code for updating the Particles function depending on the FPSFactor (still WIP, might not be the final version of it) - ENDSHN
				UpdateParticles_Time = Min(1.0f, UpdateParticles_Time + FPSfactor);
				if (bbEq(UpdateParticles_Time, 1.0f)) {
					UpdateDevilEmitters();
					UpdateParticles_Devil();
					UpdateParticles_Time = 0.0f;
				}
			}

			if (InfiniteStamina) Stamina = Min(100.0f, Stamina + (100.0f - Stamina) * 0.01f * FPSfactor);

			if (bbEq(FPSfactor, 0.0f)) {
				UpdateWorld(0.0f);
			} else {
				UpdateWorld();
				ManipulateNPCBones();
			}
			RenderWorld2();

			BlurVolume = Min(CurveValue(0.0f, BlurVolume, 20.0f), 0.95f);
			if (BlurTimer > 0.0f) {
				BlurVolume = Max(Min(0.95f, BlurTimer / 1000.0f), BlurVolume);
				BlurTimer = Max(BlurTimer - FPSfactor, 0.0f);
			}

			UpdateBlur(BlurVolume);


			darkA = 0.0f;
			if (!MenuOpen) {
				if (Sanity < 0.0f) {
					if (RestoreSanity) Sanity = Min(Sanity + FPSfactor, 0.0f);
					if (Sanity < -200.0f) {
						darkA = Max(Min((-Sanity - 200.0f) / 700.0f, 0.6f), darkA);
						if (KillTimer >= 0.0f) {
							HeartBeatVolume = Min(bbAbs(Sanity + 200.0f) / 500.0f, 1.0f);
							HeartBeatRate = Max(70.0f + bbAbs(Sanity + 200.0f) / 6.0f, HeartBeatRate);
						}
					}
				}

				if (EyeStuck > 0.0f) {
					BlinkTimer = BLINKFREQ;
					EyeStuck = Max(EyeStuck - FPSfactor, 0.0f);

					if (EyeStuck < 9000.0f) BlurTimer = Max(BlurTimer, (9000.0f - EyeStuck) * 0.5f);
					if (EyeStuck < 6000.0f) darkA = Min(Max(darkA, (6000.0f - EyeStuck) / 5000.0f), 1.0f);
					if (EyeStuck < 9000.0f && EyeStuck + FPSfactor >= 9000.0f) {
						Msg = "The eyedrops are causing your eyes to tear up.";
						MsgTimer = 420.0f;
					}
				}

				if (BlinkTimer < 0.0f) {
					if (BlinkTimer > -5.0f) {
						darkA = Max(darkA, Sin(bbAbs(BlinkTimer * 18.0f)));
					} else if (BlinkTimer > -15.0f) {
						darkA = 1.0f;
					} else {
						darkA = Max(darkA, bbAbs(Sin(BlinkTimer * 18.0f)));
					}

					if (BlinkTimer <= -20.0f) {
						// Randomizes the frequency of blinking. Scales with difficulty.
						switch (SelectedDifficulty->otherFactors) {
							case EASY: {
								BLINKFREQ = Rnd(490.0f, 700.0f);
								break;
							}
							case NORMAL: {
								BLINKFREQ = Rnd(455.0f, 665.0f);
								break;
							}
							case HARD: {
								BLINKFREQ = Rnd(420.0f, 630.0f);
								break;
							}
						}
						BlinkTimer = BLINKFREQ;
					}

					BlinkTimer -= FPSfactor;
				} else {
					BlinkTimer -= FPSfactor * 0.6f * BlinkEffect;
					if (EyeIrritation > 0.0f) BlinkTimer -= Min(EyeIrritation / 100.0f + 1.0f, 4.0f) * FPSfactor;

					darkA = Max(darkA, 0.0f);
				}

				EyeIrritation = Max(0.0f, EyeIrritation - FPSfactor);

				if (BlinkEffectTimer > 0.0f) {
					BlinkEffectTimer -= FPSfactor / 70.0f;
				} else {
					if (bbNe(BlinkEffect, 1.0f)) BlinkEffect = 1.0f;
				}

				LightBlink = Max(LightBlink - FPSfactor / 35.0f, 0.0f);
				if (LightBlink > 0.0f) darkA = Min(Max(darkA, LightBlink * Rnd(0.3f, 0.8f)), 1.0f);

				if (Using294) darkA = 1.0f;

				if (!WearingNightVision) darkA = Max((1.0f - SecondaryLightOn) * 0.9f, darkA);

				if (KillTimer < 0.0f) {
					InvOpen = 0;
					SelectedItem = nullptr;
					SelectedScreen = nullptr;
					SelectedMonitor = nullptr;
					BlurTimer = bbAbs(KillTimer * 5.0f);
					KillTimer -= FPSfactor * 0.8f;
					if (KillTimer < -360.0f) {
						MenuOpen = 1;
						if (SelectedEnding != "") EndingTimer = Min(KillTimer, -0.1f);
					}
					darkA = Max(darkA, Min(bbAbs(KillTimer / 400.0f), 1.0f));
				}

				if (FallTimer < 0.0f) {
					if (SelectedItem != nullptr) {
						if (Instr(SelectedItem->itemtemplate->tempname, "hazmatsuit") | Instr(SelectedItem->itemtemplate->tempname, "vest")) {
							if (WearingHazmat == 0 && WearingVest == 0) {
								DropItem(SelectedItem);
							}
						}
					}
					InvOpen = 0;
					SelectedItem = nullptr;
					SelectedScreen = nullptr;
					SelectedMonitor = nullptr;
					BlurTimer = bbAbs(FallTimer * 10.0f);
					FallTimer -= FPSfactor;
					darkA = Max(darkA, Min(bbAbs(FallTimer / 400.0f), 1.0f));
				}

				if (SelectedItem != nullptr) {
					if (SelectedItem->itemtemplate->tempname == "navigator" || SelectedItem->itemtemplate->tempname == "nav") darkA = Max(darkA, 0.5f);
				}
				if (SelectedScreen != nullptr) darkA = Max(darkA, 0.5f);

				EntityAlpha(Dark, darkA);
			}

			if (LightFlash > 0.0f) {
				ShowEntity(Light);
				EntityAlpha(Light, Max(Min(LightFlash + Rnd(-0.2f, 0.2f), 1.0f), 0.0f));
				LightFlash = Max(LightFlash - FPSfactor / 70.0f, 0.0f);
			} else {
				HideEntity(Light);
				// EntityAlpha(Light, LightFlash)
			}

			EntityColor(Light, 255.0f, 255.0f, 255.0f);


			if (KeyHit(KEY_INV) & int(VomitTimer >= 0.0f)) {
				if (!UnableToMove && !IsZombie && !Using294) {
					W = "";
					V = 0.0f;
					if (SelectedItem != nullptr) {
						W = SelectedItem->itemtemplate->tempname;
						V = SelectedItem->state;
					}
					if ((W != "vest" && W != "finevest" && W != "hazmatsuit" && W != "hazmatsuit2" && W != "hazmatsuit3") || bbEq(V, 0.0f) || bbEq(V, 100.0f)) {
						if (InvOpen) {
							ResumeSounds();
							MouseXSpeed();
							MouseYSpeed();
							MouseZSpeed();
							mouse_x_speed_1 = 0.0f;
							mouse_y_speed_1 = 0.0f;
						} else {
							PauseSounds();
						}
						InvOpen = !InvOpen;
						if (OtherOpen != nullptr) OtherOpen = nullptr;
						SelectedItem = nullptr;
					}
				}
			}

			if (KeyHit(KEY_SAVE)) {
				if (SelectedDifficulty->saveType == SAVEANYWHERE) {
					RN = PlayerRoom->RoomTemplate->Name;
					if (int(RN == "173") | ((RN == "exit1") & (EntityY(Collider) > 1040.0f * RoomScale)) || RN == "gatea") {
						Msg = "You cannot save in this location.";
						MsgTimer = 280.0f;
						// SetSaveMSG("You cannot save in this location.")
					} else if (!CanSave || QuickLoadPercent > -1) {
						Msg = "You cannot save at this moment.";
						MsgTimer = 280.0f;
						// SetSaveMSG("You cannot save at this moment.")
						if (QuickLoadPercent > -1) {
							Msg += " (game is loading)";
							// Save_MSG = Save_MSG + " (game is loading)"
						}
					} else {
						SaveGame(SavePath + CurrSave + "\\");
					}
				} else if (SelectedDifficulty->saveType == SAVEONSCREENS) {
					if (SelectedScreen == nullptr && SelectedMonitor == nullptr) {
						Msg = "Saving is only permitted on clickable monitors scattered throughout the facility.";
						MsgTimer = 280.0f;
						// SetSaveMSG("Saving is only permitted on clickable monitors scattered throughout the facility.")
					} else {
						RN = PlayerRoom->RoomTemplate->Name;
						if (int(RN == "173") | ((RN == "exit1") & (EntityY(Collider) > 1040.0f * RoomScale)) || RN == "gatea") {
							Msg = "You cannot save in this location.";
							MsgTimer = 280.0f;
							// SetSaveMSG("You cannot save in this location.")
						} else if (!CanSave || QuickLoadPercent > -1) {
							Msg = "You cannot save at this moment.";
							MsgTimer = 280.0f;
							// SetSaveMSG("You cannot save at this moment.")
							if (QuickLoadPercent > -1) {
								Msg += " (game is loading)";
								// Save_MSG = Save_MSG + " (game is loading)"
							}
						} else {
							if (SelectedScreen != nullptr) {
								GameSaved = 0;
								Playable = 1;
								DropSpeed = 0.0f;
							}
							SaveGame(SavePath + CurrSave + "\\");
						}
					}
				} else {
					Msg = "Quick saving is disabled.";
					MsgTimer = 280.0f;
					// SetSaveMSG("Quick saving is disabled.")
				}
			} else if (SelectedDifficulty->saveType == SAVEONSCREENS && (SelectedScreen != nullptr || SelectedMonitor != nullptr)) {
				if ((Msg != "Game progress saved." && Msg != "You cannot save in this location." && Msg != "You cannot save at this moment.") || MsgTimer <= 0.0f) {
					Msg = "Press " + KeyName(KEY_SAVE) + " to save.";
					MsgTimer = 280.0f;
					// SetSaveMSG("Press "+KeyName(KEY_SAVE)+" to save.")
				}

				if (MouseHit2) SelectedMonitor = nullptr;
			}

			if (KeyHit(KEY_CONSOLE)) {
				if (CanOpenConsole) {
					if (ConsoleOpen) {
						UsedConsole = 1;
						ResumeSounds();
						MouseXSpeed();
						MouseYSpeed();
						MouseZSpeed();
						mouse_x_speed_1 = 0.0f;
						mouse_y_speed_1 = 0.0f;
					} else {
						PauseSounds();
					}
					ConsoleOpen = !ConsoleOpen;
					FlushKeys();
				}
			}

			DrawGUI();

			if (EndingTimer < 0.0f) {
				if (SelectedEnding != "") DrawEnding();
			} else {
				DrawMenu();
			}

			UpdateConsole();

			if (PlayerRoom != nullptr) {
				if (PlayerRoom->RoomTemplate->Name == "173") {
					for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
						if (e->EventName == "173") {
							if (e->EventState3 >= 40.0f && e->EventState3 < 50.0f) {
								if (InvOpen) {
									Msg = "Double click on the document to view it.";
									MsgTimer = 490.0f;
									e->EventState3 = 50.0f;
								}
							}
						}
					}
				}
			}

			if (MsgTimer > 0.0f) {
				temp = 0;
				if (!InvOpen) {
					if (SelectedItem != nullptr) {
						if (SelectedItem->itemtemplate->tempname == "paper" || SelectedItem->itemtemplate->tempname == "oldpaper") {
							temp = 1;
						}
					}
				}

				if (!temp) {
					Color(0, 0, 0);
					AAText((GraphicWidth >> 1) + 1, (GraphicHeight >> 1) + 201, Msg, 1, 0, Min(MsgTimer / 2.0f, 255.0f) / 255.0f);
					Color(255, 255, 255); // Min(MsgTimer / 2, 255), Min(MsgTimer / 2, 255), Min(MsgTimer / 2, 255)
					if (Left(Msg, 14) == "Blitz3D Error!") {
						Color(255, 0, 0);
					}
					AAText(GraphicWidth >> 1, (GraphicHeight >> 1) + 200, Msg, 1, 0, Min(MsgTimer / 2.0f, 255.0f) / 255.0f);
				} else {
					Color(0, 0, 0);
					AAText((GraphicWidth >> 1) + 1, bbInt(float(GraphicHeight) * 0.94f + 1.0f), Msg, 1, 0, Min(MsgTimer / 2.0f, 255.0f) / 255.0f);
					Color(255, 255, 255); // Min(MsgTimer / 2, 255), Min(MsgTimer / 2, 255), Min(MsgTimer / 2, 255)
					if (Left(Msg, 14) == "Blitz3D Error!") {
						Color(255, 0, 0);
					}
					AAText(GraphicWidth >> 1, bbInt(float(GraphicHeight) * 0.94f), Msg, 1, 0, Min(MsgTimer / 2.0f, 255.0f) / 255.0f);
				}
				MsgTimer -= FPSfactor2;
			}

			Color(255, 255, 255);
			if (ShowFPS) {
				AASetFont(ConsoleFont);
				AAText(20, 20, "FPS: " + bbStr(FPS));
				AASetFont(Font1);
			}

			DrawQuickLoading();

			UpdateAchievementMsg();
			// UpdateSaveMSG()
		}

		if (BorderlessWindowed) {
			if (RealGraphicWidth != GraphicWidth || RealGraphicHeight != GraphicHeight) {
				SetBuffer(TextureBuffer(fresize_texture));
				ClsColor(0, 0, 0);
				Cls();
				CopyRect(0, 0, GraphicWidth, GraphicHeight, 1024 - (GraphicWidth >> 1), 1024 - (GraphicHeight >> 1), BackBuffer(), TextureBuffer(fresize_texture));
				SetBuffer(BackBuffer());
				ClsColor(0, 0, 0);
				Cls();
				ScaleRender(0.0f, 0.0f, 2050.0f / float(GraphicWidth) * AspectRatioRatio, 2050.0f / float(GraphicWidth) * AspectRatioRatio);
				// might want to replace Float(GraphicWidth) with Max(GraphicWidth,GraphicHeight) if portrait sizes cause issues
				// everyone uses landscape so it's probably a non-issue
			}
		}

		// not by any means a perfect solution
		// Not even proper gamma correction but it's a nice looking alternative that works in windowed mode
		if (ScreenGamma > 1.0f) {
			CopyRect(0, 0, RealGraphicWidth, RealGraphicHeight, 1024 - (RealGraphicWidth >> 1), 1024 - (RealGraphicHeight >> 1), BackBuffer(), TextureBuffer(fresize_texture));
			EntityBlend(fresize_image, 1);
			ClsColor(0, 0, 0);
			Cls();
			ScaleRender(-1.0f / float(RealGraphicWidth), 1.0f / float(RealGraphicWidth), 2048.0f / float(RealGraphicWidth), 2048.0f / float(RealGraphicWidth));
			EntityFX(fresize_image, 1 + 32);
			EntityBlend(fresize_image, 3);
			EntityAlpha(fresize_image, ScreenGamma - 1.0f);
			ScaleRender(-1.0f / float(RealGraphicWidth), 1.0f / float(RealGraphicWidth), 2048.0f / float(RealGraphicWidth), 2048.0f / float(RealGraphicWidth));
		} else if (ScreenGamma < 1.0f) { // todo: maybe optimize this if it's too slow, alternatively give players the option to disable gamma
			CopyRect(0, 0, RealGraphicWidth, RealGraphicHeight, 1024 - (RealGraphicWidth >> 1), 1024 - (RealGraphicHeight >> 1), BackBuffer(), TextureBuffer(fresize_texture));
			EntityBlend(fresize_image, 1);
			ClsColor(0, 0, 0);
			Cls();
			ScaleRender(-1.0f / float(RealGraphicWidth), 1.0f / float(RealGraphicWidth), 2048.0f / float(RealGraphicWidth), 2048.0f / float(RealGraphicWidth));
			EntityFX(fresize_image, 1 + 32);
			EntityBlend(fresize_image, 2);
			EntityAlpha(fresize_image, 1.0f);
			SetBuffer(TextureBuffer(fresize_texture2));
			ClsColor(bbInt(255.0f * ScreenGamma), bbInt(255.0f * ScreenGamma), bbInt(255.0f * ScreenGamma));
			Cls();
			SetBuffer(BackBuffer());
			ScaleRender(-1.0f / float(RealGraphicWidth), 1.0f / float(RealGraphicWidth), 2048.0f / float(RealGraphicWidth), 2048.0f / float(RealGraphicWidth));
			SetBuffer(TextureBuffer(fresize_texture2));
			ClsColor(0, 0, 0);
			Cls();
			SetBuffer(BackBuffer());
		}
		EntityFX(fresize_image, 1);
		EntityBlend(fresize_image, 1);
		EntityAlpha(fresize_image, 1.0f);

		CatchErrors("Main loop / uncaught");

		if (Vsync == 0) {
			Flip(0);
		} else {
			Flip(1);
		}
	}
	CreditsTimer = 0.0f;

	// ----------------------------------------------------------------------------------------------

	// Include "LoadAllSounds.bb": declarations only

	// Include "Save.bb": declarations only
}
