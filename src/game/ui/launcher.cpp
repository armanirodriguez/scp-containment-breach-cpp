#include "game.h"

void UpdateLauncher() {
	int n = 0, lock = 0;
	MenuScale = 1.0f;

	Graphics3DExt(LauncherWidth, LauncherHeight, 0, 2);

	// InitExt

	SetBuffer(BackBuffer());

	RealGraphicWidth = GraphicWidth;
	RealGraphicHeight = GraphicHeight;

	Font1 = LoadFont_Strict("GFX\\font\\cour\\Courier New.ttf", 18, 0, 0, 0);
	SetFont(Font1);
	MenuWhite = LoadImage_Strict("GFX\\menu\\menuwhite.jpg");
	MenuBlack = LoadImage_Strict("GFX\\menu\\menublack.jpg");
	MaskImage(MenuBlack, 255, 255, 0);
	LauncherIMG = LoadImage_Strict("GFX\\menu\\launcher.jpg");
	ButtonSFX = LoadSound_Strict("SFX\\Interact\\Button.ogg");
	int i = 0;

	for (i = 0; i <= 3; i++) {
		ArrowIMG(i) = LoadImage_Strict("GFX\\menu\\arrow.png");
		RotateImage(ArrowIMG(i), float(90 * i));
		HandleImage(ArrowIMG(i), 0, 0);
	}

	for (i = 1; i <= TotalGFXModes; i++) {
		int samefound = 0;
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

	BlinkMeterIMG = LoadImage_Strict("GFX\\blinkmeter.jpg");
	// [C++ port] CheckForUpdates()

	AppTitle("SCP - Containment Breach Launcher");

	for (;;) {
		// Cls
		Color(0, 0, 0);
		Rect(0, 0, LauncherWidth, LauncherHeight, 1);

		MouseHit1 = MouseHit(1);

		Color(255, 255, 255);
		DrawImage(LauncherIMG, 0, 0);

		Text(20, 240 - 65, "Resolution: ");

		int x = 40;
		int y = 270 - 65;
		for (i = 0; i <= GFXModes - 1; i++) {
			Color(0, 0, 0);
			if (SelectedGFXMode == i) Rect(x - 1, y - 1, 100, 20, 0);

			Text(x, y, bbStr(GfxModeWidths(i)) + "x" + bbStr(GfxModeHeights(i)));
			if (MouseOn(x - 1, y - 1, 100, 20)) {
				Color(100, 100, 100);
				Rect(x - 1, y - 1, 100, 20, 0);
				if (MouseHit1) SelectedGFXMode = i;
			}

			y += 20;
			if (y >= 250 - 65 + (LauncherHeight - 80 - 260)) {
				y = 270 - 65;
				x += 100;
			}
		}

		// -----------------------------------------------------------------
		Color(255, 255, 255);
		x = 30;
		y = 369;
		Rect(x - 10, y, 340, 95);
		Text(x - 10, y - 25, "Graphics:");

		y += 10;
		for (i = 1; i <= CountGfxDrivers(); i++) {
			Color(0, 0, 0);
			if (SelectedGFXDriver == i) Rect(x - 1, y - 1, 290, 20, 0);
			// text(x, y, bbGfxDriverName(i))
			LimitText(GfxDriverName(i), x, y, 290, 0);
			if (MouseOn(x - 1, y - 1, 290, 20)) {
				Color(100, 100, 100);
				Rect(x - 1, y - 1, 290, 20, 0);
				if (MouseHit1) SelectedGFXDriver = i;
			}

			y += 20;
		}

		Fullscreen = DrawTick(40 + 430 - 15, 260 - 55 + 5 - 8, Fullscreen, BorderlessWindowed);
		BorderlessWindowed = DrawTick(40 + 430 - 15, 260 - 55 + 35, BorderlessWindowed);
		lock = 0;

		if (BorderlessWindowed || !Fullscreen) lock = 1;
		Bit16Mode = DrawTick(40 + 430 - 15, 260 - 55 + 65 + 8, Bit16Mode, lock);
		LauncherEnabled = DrawTick(40 + 430 - 15, 260 - 55 + 95 + 8, LauncherEnabled);

		if (BorderlessWindowed) {
			Color(255, 0, 0);
			Fullscreen = 0;
		} else {
			Color(255, 255, 255);
		}

		Text(40 + 430 + 15, 262 - 55 + 5 - 8, "Fullscreen");
		Color(255, 255, 255);
		Text(40 + 430 + 15, 262 - 55 + 35 - 8, "Borderless", 0, 0);
		Text(40 + 430 + 15, 262 - 55 + 35 + 12, "windowed mode", 0, 0);

		if (BorderlessWindowed || !Fullscreen) {
			Color(255, 0, 0);
			Bit16Mode = 0;
		} else {
			Color(255, 255, 255);
		}

		Text(40 + 430 + 15, 262 - 55 + 65 + 8, "16 Bit");
		Color(255, 255, 255);
		Text(40 + 430 + 15, 262 - 55 + 95 + 8, "Use launcher");

		if (!BorderlessWindowed) {
			if (Fullscreen) {
				Text(40 + 260 + 15, 262 - 55 + 140, "Current Resolution: " + (bbStr(GfxModeWidths(SelectedGFXMode)) + "x" + bbStr(GfxModeHeights(SelectedGFXMode)) + "," + bbStr(16 + 16 * int(!Bit16Mode))));
			} else {
				Text(40 + 260 + 15, 262 - 55 + 140, "Current Resolution: " + (bbStr(GfxModeWidths(SelectedGFXMode)) + "x" + bbStr(GfxModeHeights(SelectedGFXMode)) + ",32"));
			}
		} else {
			Text(40 + 260 + 15, 262 - 55 + 140, "Current Resolution: " + bbStr(GfxModeWidths(SelectedGFXMode)) + "x" + bbStr(GfxModeHeights(SelectedGFXMode)) + ",32");
			if (GfxModeWidths(SelectedGFXMode) < G_viewport_width) {
				Text(40 + 260 + 65, 262 - 55 + 160, "(upscaled to");
				Text(40 + 260 + 65, 262 - 55 + 180, bbStr(G_viewport_width) + "x" + bbStr(G_viewport_height) + ",32)");
			} else if (GfxModeWidths(SelectedGFXMode) > G_viewport_width) {
				Text(40 + 260 + 65, 262 - 55 + 160, "(downscaled to");
				Text(40 + 260 + 65, 262 - 55 + 180, bbStr(G_viewport_width) + "x" + bbStr(G_viewport_height) + ",32)");
			}
		}

		// [C++ port] UpdateCheckEnabled = DrawTick(LauncherWidth - 275, LauncherHeight - 50, UpdateCheckEnabled)
		Color(255, 255, 255);
		// [C++ port] Text LauncherWidth-250,LauncherHeight-70,"Check for"
		// [C++ port] Text LauncherWidth-250,LauncherHeight-50,"updates on"
		// [C++ port] Text LauncherWidth-250,LauncherHeight-30,"launch"

		if (DrawButton(LauncherWidth - 30 - 90, LauncherHeight - 50 - 55, 100, 30, "LAUNCH", 0, 0, 0)) {
			GraphicWidth = GfxModeWidths(SelectedGFXMode);
			GraphicHeight = GfxModeHeights(SelectedGFXMode);
			RealGraphicWidth = GraphicWidth;
			RealGraphicHeight = GraphicHeight;
			break;
		}

		if (DrawButton(LauncherWidth - 30 - 90, LauncherHeight - 50, 100, 30, "EXIT", 0, 0, 0)) End();
		Flip();
	}

	PutINIValue(OptionFile, "options", "width", bbStr(GfxModeWidths(SelectedGFXMode)));
	PutINIValue(OptionFile, "options", "height", bbStr(GfxModeHeights(SelectedGFXMode)));
	if (Fullscreen) {
		PutINIValue(OptionFile, "options", "fullscreen", "true");
	} else {
		PutINIValue(OptionFile, "options", "fullscreen", "false");
	}
	if (LauncherEnabled) {
		PutINIValue(OptionFile, "launcher", "launcher enabled", "true");
	} else {
		PutINIValue(OptionFile, "launcher", "launcher enabled", "false");
	}
	if (BorderlessWindowed) {
		PutINIValue(OptionFile, "options", "borderless windowed", "true");
	} else {
		PutINIValue(OptionFile, "options", "borderless windowed", "false");
	}
	if (Bit16Mode) {
		PutINIValue(OptionFile, "options", "16bit", "true");
	} else {
		PutINIValue(OptionFile, "options", "16bit", "false");
	}
	PutINIValue(OptionFile, "options", "gfx driver", bbStr(SelectedGFXDriver));
	// [C++ port] If UpdateCheckEnabled Then
	// [C++ port] PutINIValue(OptionFile, "options", "check for updates", "true")
	// [C++ port] Else
	// [C++ port] PutINIValue(OptionFile, "options", "check for updates", "false")
	// [C++ port] EndIf
}
