#include "game.h"

// Save options to .ini.
void SaveOptionsINI() {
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
