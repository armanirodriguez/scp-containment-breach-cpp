#include "game.h"

// The options.ini reads of start-up, in their original order. The INI cache is filled once and never
// re-read, so these reads give the values they gave at their old places in bbMain.
void Options::load() {
	EnableSFXRelease = GetINIInt(OptionFile, "audio", "sfx release");
	CanOpenConsole = GetINIInt(OptionFile, "console", "enabled");
	LauncherWidth = bbInt(Min(float(GetINIInt(OptionFile, "launcher", "launcher width")), 1024.0f));
	LauncherHeight = bbInt(Min(float(GetINIInt(OptionFile, "launcher", "launcher height")), 768.0f));
	LauncherEnabled = GetINIInt(OptionFile, "launcher", "launcher enabled");
	GraphicWidth = GetINIInt(OptionFile, "options", "width");
	GraphicHeight = GetINIInt(OptionFile, "options", "height");
	Fullscreen = GetINIInt(OptionFile, "options", "fullscreen");
	SelectedGFXDriver = bbInt(Max(float(GetINIInt(OptionFile, "options", "gfx driver")), 1.0f));
	ShowFPS = GetINIInt(OptionFile, "options", "show FPS");
	BorderlessWindowed = GetINIInt(OptionFile, "options", "borderless windowed");
	EnableRoomLights = GetINIInt(OptionFile, "options", "room lights enabled");
	TextureDetails = GetINIInt(OptionFile, "options", "texture details");
	ConsoleOpening = GetINIInt(OptionFile, "console", "auto opening");
	SFXVolume = GetINIFloat(OptionFile, "audio", "sound volume");
	Bit16Mode = GetINIInt(OptionFile, "options", "16bit");
	Framelimit = GetINIInt(OptionFile, "options", "framelimit");
	Vsync = GetINIInt(OptionFile, "options", "vsync");
	Opt_AntiAlias = GetINIInt(OptionFile, "options", "antialias");
	ScreenGamma = GetINIFloat(OptionFile, "options", "screengamma");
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
	InvertMouse = GetINIInt(OptionFile, "options", "invert mouse y");
	BumpEnabled = GetINIInt("options.ini", "options", "bump mapping enabled");
	HUDenabled = GetINIInt("options.ini", "options", "HUD enabled");
	Brightness = bbInt(GetINIFloat("options.ini", "options", "brightness"));
	CameraFogNear = GetINIFloat("options.ini", "options", "camera fog near");
	CameraFogFar = GetINIFloat("options.ini", "options", "camera fog far");
	MouseSens = GetINIFloat("options.ini", "options", "mouse sensitivity");
	EnableVRam = GetINIInt("options.ini", "options", "enable vram");
	MusicVolume = GetINIFloat(OptionFile, "audio", "music volume");
	EnableUserTracks = GetINIInt(OptionFile, "audio", "enable user tracks");
	UserTrackMode = GetINIInt(OptionFile, "audio", "user track setting");
	ParticleAmount = GetINIInt(OptionFile, "options", "particle amount");
}

// Save options to .ini.
void Options::save() {
	PutINIValue(OptionFile, "options", "mouse sensitivity", bbStr(MouseSens));
	PutINIValue(OptionFile, "options", "invert mouse y", bbStr(InvertMouse));
	PutINIValue(OptionFile, "options", "bump mapping enabled", bbStr(BumpEnabled));
	PutINIValue(OptionFile, "options", "HUD enabled", bbStr(HUDenabled));
	PutINIValue(OptionFile, "options", "screengamma", bbStr(ScreenGamma));
	PutINIValue(OptionFile, "options", "antialias", bbStr(Opt_AntiAlias));
	PutINIValue(OptionFile, "options", "vsync", bbStr(Vsync));
	PutINIValue(OptionFile, "options", "show FPS", bbStr(ShowFPS));
	PutINIValue(OptionFile, "options", "framelimit", bbStr(Framelimit));
	PutINIValue(OptionFile, "options", "achievement popup enabled", bbStr(AchvMSGenabled));
	PutINIValue(OptionFile, "options", "room lights enabled", bbStr(EnableRoomLights));
	PutINIValue(OptionFile, "options", "texture details", bbStr(TextureDetails));
	PutINIValue(OptionFile, "console", "enabled", bbStr(CanOpenConsole));
	PutINIValue(OptionFile, "console", "auto opening", bbStr(ConsoleOpening));
	PutINIValue(OptionFile, "options", "antialiased text", bbStr(AATextEnable));
	PutINIValue(OptionFile, "options", "particle amount", bbStr(ParticleAmount));
	PutINIValue(OptionFile, "options", "enable vram", bbStr(EnableVRam));
	PutINIValue(OptionFile, "options", "mouse smoothing", bbStr(MouseSmooth));

	PutINIValue(OptionFile, "audio", "music volume", bbStr(MusicVolume));
	PutINIValue(OptionFile, "audio", "sound volume", bbStr(PrevSFXVolume));
	PutINIValue(OptionFile, "audio", "sfx release", bbStr(EnableSFXRelease));
	PutINIValue(OptionFile, "audio", "enable user tracks", bbStr(EnableUserTracks));
	PutINIValue(OptionFile, "audio", "user track setting", bbStr(UserTrackMode));

	PutINIValue(OptionFile, "binds", "Right key", bbStr(KEY_RIGHT));
	PutINIValue(OptionFile, "binds", "Left key", bbStr(KEY_LEFT));
	PutINIValue(OptionFile, "binds", "Up key", bbStr(KEY_UP));
	PutINIValue(OptionFile, "binds", "Down key", bbStr(KEY_DOWN));
	PutINIValue(OptionFile, "binds", "Blink key", bbStr(KEY_BLINK));
	PutINIValue(OptionFile, "binds", "Sprint key", bbStr(KEY_SPRINT));
	PutINIValue(OptionFile, "binds", "Inventory key", bbStr(KEY_INV));
	PutINIValue(OptionFile, "binds", "Crouch key", bbStr(KEY_CROUCH));
	PutINIValue(OptionFile, "binds", "Save key", bbStr(KEY_SAVE));
	PutINIValue(OptionFile, "binds", "Console key", bbStr(KEY_CONSOLE));
}

void SaveOptionsINI() {
	game().options.save();
}
