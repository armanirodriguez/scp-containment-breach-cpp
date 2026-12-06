#include "game.h"

int QuickLoadIcon;

void InitLoadingScreens(std::string file) {
	std::string TemporaryString;
	int i = 0;
	bbRef<LoadingScreens> ls;

	int f = OpenFile(file);

	while (!Eof(f)) {
		TemporaryString = Trim(ReadLine(f));
		if (Left(TemporaryString, 1) == "[") {
			TemporaryString = Mid(TemporaryString, 2, Len(TemporaryString) - 2);

			ls = bbNew<LoadingScreens>();
			LoadingScreenAmount++;
			ls->ID = LoadingScreenAmount;

			ls->title = TemporaryString;
			ls->imgpath = GetINIString(file, TemporaryString, "image path");

			for (i = 0; i <= 4; i++) {
				ls->txt[i] = GetINIString(file, TemporaryString, "text" + bbStr(i + 1));
				if (ls->txt[i] != "") ls->txtamount++;
			}

			ls->disablebackground = GetINIInt(file, TemporaryString, "disablebackground");

			if (std::string sel = Lower(GetINIString(file, TemporaryString, "align x")); sel == "left") {
				ls->alignx = -1;
			} else if (sel == "middle" || sel == "center") {
				ls->alignx = 0;
			} else if (sel == "right") {
				ls->alignx = 1;
			}

			if (std::string sel2 = Lower(GetINIString(file, TemporaryString, "align y")); sel2 == "top" || sel2 == "up") {
				ls->aligny = -1;
			} else if (sel2 == "middle" || sel2 == "center") {
				ls->aligny = 0;
			} else if (sel2 == "bottom" || sel2 == "down") {
				ls->aligny = 1;
			}
		}
	}

	CloseFile(f);
}

void DrawLoading(int percent, int shortloading) {
	int temp = 0, firstloop = 0, i = 0;
	bbRef<LoadingScreens> ls;
	std::string strtemp;

	int x = 0, y = 0;

	if (percent == 0) {
		LoadingScreenText = 0;

		temp = Rand(1, LoadingScreenAmount);
		for (ls = bbFirst<LoadingScreens>(); ls != nullptr; ls = bbAfter(ls)) {
			if (ls->ID == temp) {
				if (ls->img == 0) ls->img = LoadImage_Strict("Loadingscreens\\" + ls->imgpath);
				SelectedLoadingScreen = ls;
				break;
			}
		}
	}

	firstloop = 1;
	do {
		// Color 0,0,0
		// Rect 0,0,GraphicWidth,GraphicHeight,True
		// Color 255, 255, 255
		ClsColor(0, 0, 0);
		Cls();

		// Cls(True,False)

		if (percent > 20) {
			UpdateMusic();
		}

		if (shortloading == 0) {
			if (double(percent) > 100.0f / float(SelectedLoadingScreen->txtamount) * float(LoadingScreenText + 1)) {
				LoadingScreenText++;
			}
		}

		if (!SelectedLoadingScreen->disablebackground) {
			DrawImage(LoadingBack, (GraphicWidth >> 1) - (ImageWidth(LoadingBack) >> 1), (GraphicHeight >> 1) - (ImageHeight(LoadingBack) >> 1));
		}

		if (SelectedLoadingScreen->alignx == 0) {
			x = (GraphicWidth >> 1) - (ImageWidth(SelectedLoadingScreen->img) >> 1);
		} else if (SelectedLoadingScreen->alignx == 1) {
			x = GraphicWidth - ImageWidth(SelectedLoadingScreen->img);
		} else {
			x = 0;
		}

		if (SelectedLoadingScreen->aligny == 0) {
			y = (GraphicHeight >> 1) - (ImageHeight(SelectedLoadingScreen->img) >> 1);
		} else if (SelectedLoadingScreen->aligny == 1) {
			y = GraphicHeight - ImageHeight(SelectedLoadingScreen->img);
		} else {
			y = 0;
		}

		DrawImage(SelectedLoadingScreen->img, x, y);

		int width = 300, height = 20;
		x = (GraphicWidth >> 1) - (width >> 1);
		y = (GraphicHeight >> 1) + 30 - 100;

		Rect(x, y, width + 4, height, 0);
		for (i = 1; i <= bbInt(float(width - 2) * (float(percent) / 100.0f) / 10.0f); i++) {
			DrawImage(BlinkMeterIMG, x + 3 + 10 * (i - 1), y + 3);
		}

		if (SelectedLoadingScreen->title == "CWM") {
			if (!shortloading) {
				if (firstloop) {
					if (percent == 0) {
						PlaySound_Strict(LoadTempSound("SFX\\SCP\\990\\cwm1.cwm"));
					} else if (percent == 100) {
						PlaySound_Strict(LoadTempSound("SFX\\SCP\\990\\cwm2.cwm"));
					}
				}
			}

			AASetFont(Font2);
			strtemp = "";
			temp = Rand(2, 9);
			for (i = 0; i <= temp; i++) {
				strtemp += Chr(Rand(48, 122));
			}
			AAText(GraphicWidth >> 1, (GraphicHeight >> 1) + 80, strtemp, 1, 1);

			if (percent == 0) {
				if (Rand(5) == 1) {
					switch (Rand(2)) {
						case 1: {
							SelectedLoadingScreen->txt[0] = "It will happen on " + CurrentDate() + ".";
							break;
						}
						case 2: {
							SelectedLoadingScreen->txt[0] = CurrentTime();
							break;
						}
					}
				} else {
					switch (Rand(13)) {
						case 1: {
							SelectedLoadingScreen->txt[0] = "A very fine radio might prove to be useful.";
							break;
						}
						case 2: {
							SelectedLoadingScreen->txt[0] = "ThIS PLaCE WiLL BUrN";
							break;
						}
						case 3: {
							SelectedLoadingScreen->txt[0] = "You cannot control it.";
							break;
						}
						case 4: {
							SelectedLoadingScreen->txt[0] = "eof9nsd3jue4iwe1fgj";
							break;
						}
						case 5: {
							SelectedLoadingScreen->txt[0] = "YOU NEED TO TRUST IT";
							break;
						}
						case 6: {
							SelectedLoadingScreen->txt[0] = "Look my friend in the eye when you address him, isn't that the way of the gentleman?";
							break;
						}
						case 7: {
							SelectedLoadingScreen->txt[0] = "???____??_???__????n?";
							break;
						}
						case 8:
						case 9: {
							SelectedLoadingScreen->txt[0] = "Jorge has been expecting you.";
							break;
						}
						case 10: {
							SelectedLoadingScreen->txt[0] = "???????????";
							break;
						}
						case 11: {
							SelectedLoadingScreen->txt[0] = "Make her a member of the midnight crew.";
							break;
						}
						case 12: {
							SelectedLoadingScreen->txt[0] = "oncluded that coming here was a mistake. We have to turn back.";
							break;
						}
						case 13: {
							SelectedLoadingScreen->txt[0] = "This alloy contains the essence of my life.";
							break;
						}
					}
				}
			}

			strtemp = SelectedLoadingScreen->txt[0];
			temp = Len(SelectedLoadingScreen->txt[0]) - Rand(5);
			for (i = 0; i <= Rand(10, 15); i++) { // temp
				int tmp2 = Rand(1, Len(strtemp) - 1);
				strtemp = Replace(SelectedLoadingScreen->txt[0], Mid(SelectedLoadingScreen->txt[0], tmp2, 1), Chr(Rand(130, 250)));
			}
			AASetFont(Font1);
			RowText(strtemp, (GraphicWidth >> 1) - 200, (GraphicHeight >> 1) + 120, 400, 300, 1);
		} else {
			Color(0, 0, 0);
			AASetFont(Font2);
			AAText((GraphicWidth >> 1) + 1, (GraphicHeight >> 1) + 80 + 1, SelectedLoadingScreen->title, 1, 1);
			AASetFont(Font1);
			RowText(SelectedLoadingScreen->txt[LoadingScreenText], (GraphicWidth >> 1) - 200 + 1, (GraphicHeight >> 1) + 120 + 1, 400, 300, 1);

			Color(255, 255, 255);
			AASetFont(Font2);
			AAText(GraphicWidth >> 1, (GraphicHeight >> 1) + 80, SelectedLoadingScreen->title, 1, 1);
			AASetFont(Font1);
			RowText(SelectedLoadingScreen->txt[LoadingScreenText], (GraphicWidth >> 1) - 200, (GraphicHeight >> 1) + 120, 400, 300, 1);
		}

		Color(0, 0, 0);
		AAText((GraphicWidth >> 1) + 1, (GraphicHeight >> 1) - 100 + 1, "LOADING - " + bbStr(percent) + " %", 1, 1);
		Color(255, 255, 255);
		AAText(GraphicWidth >> 1, (GraphicHeight >> 1) - 100, "LOADING - " + bbStr(percent) + " %", 1, 1);

		if (percent == 100) {
			if (firstloop & int(SelectedLoadingScreen->title != "CWM")) PlaySound_Strict(LoadTempSound("SFX\\Horror\\Horror8.ogg"));
			AAText(GraphicWidth >> 1, GraphicHeight - 50, "PRESS ANY KEY TO CONTINUE", 1, 1);
		} else {
			FlushKeys();
			FlushMouse();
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

		Flip(0);

		firstloop = 0;
		if (percent != 100) break;

	} while ([&] { int tmp = GetKey(); return !(int(tmp != 0) | MouseHit(1)); }());
}

int QuickLoadPercent;
float QuickLoadPercent_DisplayTimer;
bbRef<Events> QuickLoad_CurrEvent;

void DrawQuickLoading() {
	if (QuickLoadPercent > -1) {
		MidHandle(QuickLoadIcon);
		DrawImage(QuickLoadIcon, GraphicWidth - 90, GraphicHeight - 150);
		Color(255, 255, 255);
		AASetFont(Font1);
		AAText(GraphicWidth - 100, GraphicHeight - 90, "LOADING: " + bbStr(QuickLoadPercent) + "%", 1);
		if (QuickLoadPercent > 99) {
			if (QuickLoadPercent_DisplayTimer < 70.0f) {
				QuickLoadPercent_DisplayTimer = Min(QuickLoadPercent_DisplayTimer + FPSfactor, 70.0f);
			} else {
				QuickLoadPercent = -1;
			}
		}
		QuickLoadEvents();
	} else {
		QuickLoadPercent = -1;
		QuickLoadPercent_DisplayTimer = 0.0f;
		QuickLoad_CurrEvent = nullptr;
	}
}
