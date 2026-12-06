#include "game.h"

int SelectedInputBox;

void DrawTiledImageRect(int img, int srcX, int srcY, float srcwidth, float srcheight, int x, int y, int width, int height) {
	int x2 = x;
	while (x2 < x + width) {
		int y2 = y;
		while (y2 < y + height) {
			if (float(x2) + srcwidth > double(x + width)) srcwidth -= Max(float(x2) + srcwidth - float(x + width), 1.0f);
			if (float(y2) + srcheight > double(y + height)) srcheight -= Max(float(y2) + srcheight - float(y + height), 1.0f);
			DrawImageRect(img, x2, y2, srcX, srcY, bbInt(srcwidth), bbInt(srcheight));
			y2 = bbInt(float(y2) + srcheight);
		}
		x2 = bbInt(float(x2) + srcwidth);
	}
}

std::string rInput(std::string aString) {
	int value = GetKey();
	int length = Len(aString);

	if (value == 8) {
		value = 0;
		if (length > 0) aString = Left(aString, length - 1);
	}

	if (value == 13 || value == 0) {
		return aString;
	} else if ((((value > 0 && value < 7) || value > 26) && value < 32) || value == 9) {
		return aString;
	} else {
		aString += Chr(value);
		return aString;
	}
	return "";
}

std::string InputBox(int x, int y, int width, int height, std::string Txt, int ID) {
	// TextBox(x,y,width,height,Txt$)
	Color(255, 255, 255);
	DrawTiledImageRect(MenuWhite, x % 256, y % 256, 512.0f, 512.0f, x, y, width, height);
	// Rect(x, y, width, height)
	Color(0, 0, 0);

	int MouseOnBox = 0;
	if (MouseOn(x, y, width, height)) {
		Color(50, 50, 50);
		MouseOnBox = 1;
		if (MouseHit1) {
			SelectedInputBox = ID;
			FlushKeys();
		}
	}

	Rect(x + 2, y + 2, width - 4, height - 4);
	Color(255, 255, 255);

	if (int(!MouseOnBox) & MouseHit1 & int(SelectedInputBox == ID)) SelectedInputBox = 0;

	if (SelectedInputBox == ID) {
		Txt = rInput(Txt);
		if (MilliSecs2() % 800 < 400) Rect(x + (width >> 1) + (AAStringWidth(Txt) >> 1) + 2, y + (height >> 1) - 5, 2, 12);
	}

	AAText(x + (width >> 1), y + (height >> 1), Txt, 1, 1);

	return Txt;
}

void DrawFrame(int x, int y, int width, int height, int xoffset, int yoffset) {
	Color(255, 255, 255);
	DrawTiledImageRect(MenuWhite, xoffset, y % 256, 512.0f, 512.0f, x, y, width, height);

	DrawTiledImageRect(MenuBlack, yoffset, y % 256, 512.0f, 512.0f, bbInt(float(x) + 3.0f * MenuScale), bbInt(float(y) + 3.0f * MenuScale), bbInt(float(width) - 6.0f * MenuScale), bbInt(float(height) - 6.0f * MenuScale));
}

int DrawButton(int x, int y, int width, int height, std::string txt, int bigfont, int waitForMouseUp, int usingAA) {
	int clicked = 0;

	DrawFrame(x, y, width, height);
	if (MouseOn(x, y, width, height)) {
		Color(30, 30, 30);
		if (MouseHit1 & int(!waitForMouseUp) || MouseUp1 & waitForMouseUp) {
			clicked = 1;
			PlaySound_Strict(ButtonSFX);
		}
		Rect(x + 4, y + 4, width - 8, height - 8);
	} else {
		Color(0, 0, 0);
	}

	Color(255, 255, 255);
	if (usingAA) {
		if (bigfont) {
			AASetFont(Font2);
		} else {
			AASetFont(Font1);
		}
		AAText(x + (width >> 1), y + (height >> 1), txt, 1, 1);
	} else {
		if (bigfont) {
			SetFont(Font2);
		} else {
			SetFont(Font1);
		}
		Text(x + (width >> 1), y + (height >> 1), txt, 1, 1);
	}

	return clicked;
}

int DrawButton2(int x, int y, int width, int height, std::string txt, int bigfont) {
	int clicked = 0;

	DrawFrame(x, y, width, height);
	int hit = MouseHit(1);
	if (MouseOn(x, y, width, height)) {
		Color(30, 30, 30);
		if (hit) {
			clicked = 1;
			PlaySound_Strict(ButtonSFX);
		}
		Rect(x + 4, y + 4, width - 8, height - 8);
	} else {
		Color(0, 0, 0);
	}

	Color(255, 255, 255);
	if (bigfont) {
		SetFont(Font2);
	} else {
		SetFont(Font1);
	}
	Text(x + (width >> 1), y + (height >> 1), txt, 1, 1);

	return clicked;
}

int DrawTick(int x, int y, int selected, int locked) {
	int width = bbInt(20.0f * MenuScale), height = bbInt(20.0f * MenuScale);

	Color(255, 255, 255);
	DrawTiledImageRect(MenuWhite, x % 256, y % 256, 512.0f, 512.0f, x, y, width, height);
	// Rect(x, y, width, height)

	int Highlight = MouseOn(x, y, width, height) & int(!locked);

	if (Highlight) {
		Color(50, 50, 50);
		if (MouseHit1) {
			selected = !selected;
			PlaySound_Strict(ButtonSFX);
		}
	} else {
		Color(0, 0, 0);
	}

	Rect(x + 2, y + 2, width - 4, height - 4);

	if (selected) {
		if (Highlight) {
			Color(255, 255, 255);
		} else {
			Color(200, 200, 200);
		}
		DrawTiledImageRect(MenuWhite, x % 256, y % 256, 512.0f, 512.0f, x + 4, y + 4, width - 8, height - 8);
		// Rect(x + 4, y + 4, width - 8, height - 8)
	}

	Color(255, 255, 255);

	return selected;
}

float SlideBar(int x, int y, int width, float value) {
	if (MouseDown1 & int(OnSliderID == 0)) {
		if ((ScaledMouseX() >= x) & (ScaledMouseX() <= x + width + 14) & int(ScaledMouseY() >= y) & int(ScaledMouseY() <= y + 20)) {
			value = Min(Max(float((ScaledMouseX() - x) * 100 / width), 0.0f), 100.0f);
		}
	}

	Color(255, 255, 255);
	Rect(x, y, width + 14, 20, 0);

	DrawImage(BlinkMeterIMG, bbInt(float(x) + float(width) * value / 100.0f + 3.0f), y + 3);

	Color(170, 170, 170);
	AAText(bbInt(float(x) - 50.0f * MenuScale), bbInt(float(y) + 4.0f * MenuScale), "LOW");
	AAText(bbInt(float(x + width) + 38.0f * MenuScale), bbInt(float(y) + 4.0f * MenuScale), "HIGH");

	return value;
}

void RowText(std::string A, int X, int Y, int W, int H, int align, float Leading) {
	// Display A$ starting at X,Y - no wider than W And no taller than H (all in pixels).
	// Leading is optional extra vertical spacing in pixels

	if (H < 1) H = 2048;

	int LinesShown = 0;
	int Height = bbInt(float(AAStringHeight(A)) + Leading);
	std::string b;

	while (Len(A) > 0) {
		int space = Instr(A, " ");
		if (space == 0) space = Len(A);
		std::string temp = Left(A, space);
		std::string trimmed = Trim(temp); // we might ignore a final space
		int extra = 0; // we haven't ignored it yet
		// ignore final space If doing so would make a word fit at End of Line:
		int tmp = AAStringWidth(b + temp);
		if ((tmp > W) & (AAStringWidth(b + trimmed) <= W)) {
			temp = trimmed;
			extra = 1;
		}

		if (AAStringWidth(b + temp) > W) { // too big, so Print what will fit
			if (align) {
				AAText(X + (W >> 1) - (AAStringWidth(b) >> 1), LinesShown * Height + Y, b);
			} else {
				AAText(X, LinesShown * Height + Y, b);
			}

			LinesShown++;
			b = "";
		} else { // append it To b$ (which will eventually be printed) And remove it from A$
			b += temp;
			A = Right(A, Len(A) - (Len(temp) + extra));
		}

		if ((LinesShown + 1) * Height > H) break; // the Next Line would be too tall, so leave
	}

	if (b != "" && LinesShown + 1 <= H) {
		if (align) {
			AAText(X + (W >> 1) - (AAStringWidth(b) >> 1), LinesShown * Height + Y, b); // Print any remaining Text If it'll fit vertically
		} else {
			AAText(X, LinesShown * Height + Y, b); // Print any remaining Text If it'll fit vertically
		}
	}
}

void RowText2(std::string A, int X, int Y, int W, int H, int align, float Leading) {
	// Display A$ starting at X,Y - no wider than W And no taller than H (all in pixels).
	// Leading is optional extra vertical spacing in pixels

	if (H < 1) H = 2048;

	int LinesShown = 0;
	int Height = bbInt(float(StringHeight(A)) + Leading);
	std::string b;

	while (Len(A) > 0) {
		int space = Instr(A, " ");
		if (space == 0) space = Len(A);
		std::string temp = Left(A, space);
		std::string trimmed = Trim(temp); // we might ignore a final space
		int extra = 0; // we haven't ignored it yet
		// ignore final space If doing so would make a word fit at End of Line:
		if ((StringWidth(b + temp) > W) & (StringWidth(b + trimmed) <= W)) {
			temp = trimmed;
			extra = 1;
		}

		if (StringWidth(b + temp) > W) { // too big, so Print what will fit
			if (align) {
				Text(X + (W >> 1) - (StringWidth(b) >> 1), LinesShown * Height + Y, b);
			} else {
				Text(X, LinesShown * Height + Y, b);
			}

			LinesShown++;
			b = "";
		} else { // append it To b$ (which will eventually be printed) And remove it from A$
			b += temp;
			A = Right(A, Len(A) - (Len(temp) + extra));
		}

		if ((LinesShown + 1) * Height > H) break; // the Next Line would be too tall, so leave
	}

	if (b != "" && LinesShown + 1 <= H) {
		if (align) {
			Text(X + (W >> 1) - (StringWidth(b) >> 1), LinesShown * Height + Y, b); // Print any remaining Text If it'll fit vertically
		} else {
			Text(X, LinesShown * Height + Y, b); // Print any remaining Text If it'll fit vertically
		}
	}
}

int GetLineAmount(std::string A, int W, int H, float Leading) {
	// Display A$ starting at X,Y - no wider than W And no taller than H (all in pixels).
	// Leading is optional extra vertical spacing in pixels

	if (H < 1) H = 2048;

	int LinesShown = 0;
	int Height = bbInt(float(AAStringHeight(A)) + Leading);
	std::string b;

	while (Len(A) > 0) {
		int space = Instr(A, " ");
		if (space == 0) space = Len(A);
		std::string temp = Left(A, space);
		std::string trimmed = Trim(temp); // we might ignore a final space
		int extra = 0; // we haven't ignored it yet
		// ignore final space If doing so would make a word fit at End of Line:
		int tmp = AAStringWidth(b + temp);
		if ((tmp > W) & (AAStringWidth(b + trimmed) <= W)) {
			temp = trimmed;
			extra = 1;
		}

		if (AAStringWidth(b + temp) > W) { // too big, so Print what will fit

			LinesShown++;
			b = "";
		} else { // append it To b$ (which will eventually be printed) And remove it from A$
			b += temp;
			A = Right(A, Len(A) - (Len(temp) + extra));
		}

		if ((LinesShown + 1) * Height > H) break; // the Next Line would be too tall, so leave
	}

	return LinesShown + 1;
}

int GetLineAmount2(std::string A, int W, int H, float Leading) {
	// Display A$ starting at X,Y - no wider than W And no taller than H (all in pixels).
	// Leading is optional extra vertical spacing in pixels

	if (H < 1) H = 2048;

	int LinesShown = 0;
	int Height = bbInt(float(StringHeight(A)) + Leading);
	std::string b;

	while (Len(A) > 0) {
		int space = Instr(A, " ");
		if (space == 0) space = Len(A);
		std::string temp = Left(A, space);
		std::string trimmed = Trim(temp); // we might ignore a final space
		int extra = 0; // we haven't ignored it yet
		// ignore final space If doing so would make a word fit at End of Line:
		if ((StringWidth(b + temp) > W) & (StringWidth(b + trimmed) <= W)) {
			temp = trimmed;
			extra = 1;
		}

		if (StringWidth(b + temp) > W) { // too big, so Print what will fit

			LinesShown++;
			b = "";
		} else { // append it To b$ (which will eventually be printed) And remove it from A$
			b += temp;
			A = Right(A, Len(A) - (Len(temp) + extra));
		}

		if ((LinesShown + 1) * Height > H) break; // the Next Line would be too tall, so leave
	}

	return LinesShown + 1;
}

int LimitText(const std::string &txt, int x, int y, int width, int usingAA) {
	int TextLength = 0;
	int UnFitting = 0;
	int LetterWidth = 0;
	if (usingAA) {
		if (txt == "" || width == 0) return 0;
		TextLength = AAStringWidth(txt);
		UnFitting = TextLength - width;
		if (UnFitting <= 0) { // mahtuu
			AAText(x, y, txt);
		} else { // ei mahdu
			LetterWidth = TextLength / Len(txt);

			AAText(x, y, Left(txt, bbInt(Max(float(Len(txt) - UnFitting / LetterWidth - 4), 1.0f))) + "...");
		}
	} else {
		if (txt == "" || width == 0) return 0;
		TextLength = StringWidth(txt);
		UnFitting = TextLength - width;
		if (UnFitting <= 0) { // mahtuu
			Text(x, y, txt);
		} else { // ei mahdu
			LetterWidth = TextLength / Len(txt);

			Text(x, y, Left(txt, bbInt(Max(float(Len(txt) - UnFitting / LetterWidth - 4), 1.0f))) + "...");
		}
	}
	return 0;
}

void DrawTooltip(const std::string &message) {
	float scale = float(GraphicHeight) / 768.0f;

	int width = bbInt(float(AAStringWidth(message)) + 20.0f * MenuScale);

	Color(25, 25, 25);
	Rect(ScaledMouseX() + 20, ScaledMouseY(), width, bbInt(19.0f * scale), 1);
	Color(150, 150, 150);
	Rect(ScaledMouseX() + 20, ScaledMouseY(), width, bbInt(19.0f * scale), 0);
	AASetFont(Font1);
	AAText(bbInt(float(ScaledMouseX()) + 20.0f * MenuScale + float(width >> 1)), bbInt(float(ScaledMouseY()) + 12.0f * MenuScale), message, 1, 1);
}

int OnSliderID;

int Slider3(int x, int y, int width, int value, int ID, const std::string &val1, const std::string &val2, const std::string &val3) {
	if (MouseDown1) {
		if ((ScaledMouseX() >= x) & (ScaledMouseX() <= x + width + 14) & int(ScaledMouseY() >= y - 8) & int(ScaledMouseY() <= y + 10)) {
			OnSliderID = ID;
		}
	}

	Color(200, 200, 200);
	Rect(x, y, width + 14, 10, 1);
	Rect(x, y - 8, 4, 14, 1);
	Rect(x + (width >> 1) + 5, y - 8, 4, 14, 1);
	Rect(x + width + 10, y - 8, 4, 14, 1);

	if (ID == OnSliderID) {
		if (ScaledMouseX() <= x + 8) {
			value = 0;
		} else if ((ScaledMouseX() >= x + (width >> 1)) & (ScaledMouseX() <= x + (width >> 1) + 8)) {
			value = 1;
		} else if (ScaledMouseX() >= x + width) {
			value = 2;
		}
		Color(0, 255, 0);
		Rect(x, y, width + 14, 10, 1);
	} else {
		if ((ScaledMouseX() >= x) & (ScaledMouseX() <= x + width + 14) & int(ScaledMouseY() >= y - 8) & int(ScaledMouseY() <= y + 10)) {
			Color(0, 200, 0);
			Rect(x, y, width + 14, 10, 0);
		}
	}

	if (value == 0) {
		DrawImage(BlinkMeterIMG, x, y - 8);
	} else if (value == 1) {
		DrawImage(BlinkMeterIMG, x + (width >> 1) + 3, y - 8);
	} else {
		DrawImage(BlinkMeterIMG, x + width + 6, y - 8);
	}

	Color(170, 170, 170);
	if (value == 0) {
		AAText(x + 2, bbInt(float(y + 10) + MenuScale), val1, 1);
	} else if (value == 1) {
		AAText(x + (width >> 1) + 7, bbInt(float(y + 10) + MenuScale), val2, 1);
	} else {
		AAText(x + width + 12, bbInt(float(y + 10) + MenuScale), val3, 1);
	}

	return value;
}

int Slider4(int x, int y, int width, int value, int ID, const std::string &val1, const std::string &val2, const std::string &val3, const std::string &val4) {
	if (MouseDown1) {
		if ((ScaledMouseX() >= x) & (ScaledMouseX() <= x + width + 14) & int(ScaledMouseY() >= y - 8) & int(ScaledMouseY() <= y + 10)) {
			OnSliderID = ID;
		}
	}

	Color(200, 200, 200);
	Rect(x, y, width + 14, 10, 1);
	Rect(x, y - 8, 4, 14, 1); // 1
	Rect(bbInt(float(x) + float(width) * (1.0f / 3.0f) + 10.0f / 3.0f), y - 8, 4, 14, 1); // 2
	Rect(bbInt(float(x) + float(width) * (2.0f / 3.0f) + 20.0f / 3.0f), y - 8, 4, 14, 1); // 3
	Rect(x + width + 10, y - 8, 4, 14, 1); // 4

	if (ID == OnSliderID) {
		if (ScaledMouseX() <= x + 8) {
			value = 0;
		} else if ((double(ScaledMouseX()) >= float(x) + float(width) * (1.0f / 3.0f)) & (double(ScaledMouseX()) <= float(x) + float(width) * (1.0f / 3.0f) + 8.0f)) {
			value = 1;
		} else if ((double(ScaledMouseX()) >= float(x) + float(width) * (2.0f / 3.0f)) & (double(ScaledMouseX()) <= float(x) + float(width) * (2.0f / 3.0f) + 8.0f)) {
			value = 2;
		} else if (ScaledMouseX() >= x + width) {
			value = 3;
		}
		Color(0, 255, 0);
		Rect(x, y, width + 14, 10, 1);
	} else {
		if ((ScaledMouseX() >= x) & (ScaledMouseX() <= x + width + 14) & int(ScaledMouseY() >= y - 8) & int(ScaledMouseY() <= y + 10)) {
			Color(0, 200, 0);
			Rect(x, y, width + 14, 10, 0);
		}
	}

	if (value == 0) {
		DrawImage(BlinkMeterIMG, x, y - 8);
	} else if (value == 1) {
		DrawImage(BlinkMeterIMG, bbInt(float(x) + float(width) * (1.0f / 3.0f) + 2.0f), y - 8);
	} else if (value == 2) {
		DrawImage(BlinkMeterIMG, bbInt(float(x) + float(width) * (2.0f / 3.0f) + 4.0f), y - 8);
	} else {
		DrawImage(BlinkMeterIMG, x + width + 6, y - 8);
	}

	Color(170, 170, 170);
	if (value == 0) {
		AAText(x + 2, bbInt(float(y + 10) + MenuScale), val1, 1);
	} else if (value == 1) {
		AAText(bbInt(float(x) + float(width) * (1.0f / 3.0f) + 2.0f + 10.0f / 3.0f), bbInt(float(y + 10) + MenuScale), val2, 1);
	} else if (value == 2) {
		AAText(bbInt(float(x) + float(width) * (2.0f / 3.0f) + 2.0f + 10.0f / 3.0f * 2.0f), bbInt(float(y + 10) + MenuScale), val3, 1);
	} else {
		AAText(x + width + 12, bbInt(float(y + 10) + MenuScale), val4, 1);
	}

	return value;
}

int Slider5(int x, int y, int width, int value, int ID, const std::string &val1, const std::string &val2, const std::string &val3, const std::string &val4, const std::string &val5) {
	if (MouseDown1) {
		if ((ScaledMouseX() >= x) & (ScaledMouseX() <= x + width + 14) & int(ScaledMouseY() >= y - 8) & int(ScaledMouseY() <= y + 10)) {
			OnSliderID = ID;
		}
	}

	Color(200, 200, 200);
	Rect(x, y, width + 14, 10, 1);
	Rect(x, y - 8, 4, 14, 1); // 1
	Rect(bbInt(float(x + (width >> 2)) + 2.5f), y - 8, 4, 14, 1); // 2
	Rect(x + (width >> 1) + 5, y - 8, 4, 14, 1); // 3
	Rect(bbInt(float(x) + float(width) * 0.75f + 7.5f), y - 8, 4, 14, 1); // 4
	Rect(x + width + 10, y - 8, 4, 14, 1); // 5

	if (ID == OnSliderID) {
		if (ScaledMouseX() <= x + 8) {
			value = 0;
		} else if ((ScaledMouseX() >= x + (width >> 2)) & (ScaledMouseX() <= x + (width >> 2) + 8)) {
			value = 1;
		} else if ((ScaledMouseX() >= x + (width >> 1)) & (ScaledMouseX() <= x + (width >> 1) + 8)) {
			value = 2;
		} else if ((double(ScaledMouseX()) >= float(x) + float(width) * 0.75f) & (double(ScaledMouseX()) <= float(x) + float(width) * 0.75f + 8.0f)) {
			value = 3;
		} else if (ScaledMouseX() >= x + width) {
			value = 4;
		}
		Color(0, 255, 0);
		Rect(x, y, width + 14, 10, 1);
	} else {
		if ((ScaledMouseX() >= x) & (ScaledMouseX() <= x + width + 14) & int(ScaledMouseY() >= y - 8) & int(ScaledMouseY() <= y + 10)) {
			Color(0, 200, 0);
			Rect(x, y, width + 14, 10, 0);
		}
	}

	if (value == 0) {
		DrawImage(BlinkMeterIMG, x, y - 8);
	} else if (value == 1) {
		DrawImage(BlinkMeterIMG, bbInt(float(x + (width >> 2)) + 1.5f), y - 8);
	} else if (value == 2) {
		DrawImage(BlinkMeterIMG, x + (width >> 1) + 3, y - 8);
	} else if (value == 3) {
		DrawImage(BlinkMeterIMG, bbInt(float(x) + float(width) * 0.75f + 4.5f), y - 8);
	} else {
		DrawImage(BlinkMeterIMG, x + width + 6, y - 8);
	}

	Color(170, 170, 170);
	if (value == 0) {
		AAText(x + 2, bbInt(float(y + 10) + MenuScale), val1, 1);
	} else if (value == 1) {
		AAText(bbInt(float(x + (width >> 2)) + 4.5f), bbInt(float(y + 10) + MenuScale), val2, 1);
	} else if (value == 2) {
		AAText(x + (width >> 1) + 7, bbInt(float(y + 10) + MenuScale), val3, 1);
	} else if (value == 3) {
		AAText(bbInt(float(x) + float(width) * 0.75f + 9.5f), bbInt(float(y + 10) + MenuScale), val4, 1);
	} else {
		AAText(x + width + 12, bbInt(float(y + 10) + MenuScale), val5, 1);
	}

	return value;
}

int Slider7(int x, int y, int width, int value, int ID, const std::string &val1, const std::string &val2, const std::string &val3, const std::string &val4, const std::string &val5, const std::string &val6, const std::string &val7) {
	if (MouseDown1) {
		if ((ScaledMouseX() >= x) & (ScaledMouseX() <= x + width + 14) & int(ScaledMouseY() >= y - 8) & int(ScaledMouseY() <= y + 10)) {
			OnSliderID = ID;
		}
	}

	Color(200, 200, 200);
	Rect(x, y, width + 14, 10, 1);
	Rect(x, y - 8, 4, 14, 1); // 1
	Rect(bbInt(float(x) + float(width) * (1.0f / 6.0f) + 10.0f / 6.0f), y - 8, 4, 14, 1); // 2
	Rect(bbInt(float(x) + float(width) * (2.0f / 6.0f) + 20.0f / 6.0f), y - 8, 4, 14, 1); // 3
	Rect(bbInt(float(x) + float(width) * (3.0f / 6.0f) + 30.0f / 6.0f), y - 8, 4, 14, 1); // 4
	Rect(bbInt(float(x) + float(width) * (4.0f / 6.0f) + 40.0f / 6.0f), y - 8, 4, 14, 1); // 5
	Rect(bbInt(float(x) + float(width) * (5.0f / 6.0f) + 50.0f / 6.0f), y - 8, 4, 14, 1); // 6
	Rect(x + width + 10, y - 8, 4, 14, 1); // 7

	if (ID == OnSliderID) {
		if (ScaledMouseX() <= x + 8) {
			value = 0;
		} else if ((double(ScaledMouseX()) >= float(x) + float(width) * (1.0f / 6.0f)) & (double(ScaledMouseX()) <= float(x) + float(width) * (1.0f / 6.0f) + 8.0f)) {
			value = 1;
		} else if ((double(ScaledMouseX()) >= float(x) + float(width) * (2.0f / 6.0f)) & (double(ScaledMouseX()) <= float(x) + float(width) * (2.0f / 6.0f) + 8.0f)) {
			value = 2;
		} else if ((double(ScaledMouseX()) >= float(x) + float(width) * (3.0f / 6.0f)) & (double(ScaledMouseX()) <= float(x) + float(width) * (3.0f / 6.0f) + 8.0f)) {
			value = 3;
		} else if ((double(ScaledMouseX()) >= float(x) + float(width) * (4.0f / 6.0f)) & (double(ScaledMouseX()) <= float(x) + float(width) * (4.0f / 6.0f) + 8.0f)) {
			value = 4;
		} else if ((double(ScaledMouseX()) >= float(x) + float(width) * (5.0f / 6.0f)) & (double(ScaledMouseX()) <= float(x) + float(width) * (5.0f / 6.0f) + 8.0f)) {
			value = 5;
		} else if (ScaledMouseX() >= x + width) {
			value = 6;
		}
		Color(0, 255, 0);
		Rect(x, y, width + 14, 10, 1);
	} else {
		if ((ScaledMouseX() >= x) & (ScaledMouseX() <= x + width + 14) & int(ScaledMouseY() >= y - 8) & int(ScaledMouseY() <= y + 10)) {
			Color(0, 200, 0);
			Rect(x, y, width + 14, 10, 0);
		}
	}

	if (value == 0) {
		DrawImage(BlinkMeterIMG, x, y - 8);
	} else if (value == 1) {
		DrawImage(BlinkMeterIMG, bbInt(float(x) + float(width) * (1.0f / 6.0f) + 1.0f), y - 8);
	} else if (value == 2) {
		DrawImage(BlinkMeterIMG, bbInt(float(x) + float(width) * (2.0f / 6.0f) + 2.0f), y - 8);
	} else if (value == 3) {
		DrawImage(BlinkMeterIMG, bbInt(float(x) + float(width) * (3.0f / 6.0f) + 3.0f), y - 8);
	} else if (value == 4) {
		DrawImage(BlinkMeterIMG, bbInt(float(x) + float(width) * (4.0f / 6.0f) + 4.0f), y - 8);
	} else if (value == 5) {
		DrawImage(BlinkMeterIMG, bbInt(float(x) + float(width) * (5.0f / 6.0f) + 5.0f), y - 8);
	} else {
		DrawImage(BlinkMeterIMG, x + width + 6, y - 8);
	}

	Color(170, 170, 170);
	if (value == 0) {
		AAText(x + 2, bbInt(float(y + 10) + MenuScale), val1, 1);
	} else if (value == 1) {
		AAText(bbInt(float(x) + float(width) * (1.0f / 6.0f) + 2.0f + 10.0f / 6.0f), bbInt(float(y + 10) + MenuScale), val2, 1);
	} else if (value == 2) {
		AAText(bbInt(float(x) + float(width) * (2.0f / 6.0f) + 2.0f + 10.0f / 6.0f * 2.0f), bbInt(float(y + 10) + MenuScale), val3, 1);
	} else if (value == 3) {
		AAText(bbInt(float(x) + float(width) * (3.0f / 6.0f) + 2.0f + 10.0f / 6.0f * 3.0f), bbInt(float(y + 10) + MenuScale), val4, 1);
	} else if (value == 4) {
		AAText(bbInt(float(x) + float(width) * (4.0f / 6.0f) + 2.0f + 10.0f / 6.0f * 4.0f), bbInt(float(y + 10) + MenuScale), val5, 1);
	} else if (value == 5) {
		AAText(bbInt(float(x) + float(width) * (5.0f / 6.0f) + 2.0f + 10.0f / 6.0f * 5.0f), bbInt(float(y + 10) + MenuScale), val6, 1);
	} else {
		AAText(x + width + 12, bbInt(float(y + 10) + MenuScale), val7, 1);
	}

	return value;
}

int OnBar;
float ScrollBarY;
float ScrollMenuHeight;

float DrawScrollBar(int x, int y, int width, int height, int barx, int bary, int barwidth, int barheight, float bar, int dir) {
	// 0 = vaakasuuntainen, 1 = pystysuuntainen

	int MouseSpeedX = MouseXSpeed();
	int MouseSpeedY = MouseYSpeed();

	Color(0, 0, 0);
	// Rect(x, y, width, height)
	Button(barx, bary, barwidth, barheight, "");

	if (dir == 0) { // vaakasuunnassa
		if (height > 10) {
			Color(250, 250, 250);
			Rect(barx + (barwidth >> 1), bbInt(float(bary) + 5.0f * MenuScale), bbInt(2.0f * MenuScale), barheight - 10);
			Rect(bbInt(float(barx + (barwidth >> 1)) - 3.0f * MenuScale), bbInt(float(bary) + 5.0f * MenuScale), bbInt(2.0f * MenuScale), barheight - 10);
			Rect(bbInt(float(barx + (barwidth >> 1)) + 3.0f * MenuScale), bbInt(float(bary) + 5.0f * MenuScale), bbInt(2.0f * MenuScale), barheight - 10);
		}
	} else { // pystysuunnassa
		if (width > 10) {
			Color(250, 250, 250);
			Rect(bbInt(float(barx) + 4.0f * MenuScale), bary + (barheight >> 1), bbInt(float(barwidth) - 10.0f * MenuScale), bbInt(2.0f * MenuScale));
			Rect(bbInt(float(barx) + 4.0f * MenuScale), bbInt(float(bary + (barheight >> 1)) - 3.0f * MenuScale), bbInt(float(barwidth) - 10.0f * MenuScale), bbInt(2.0f * MenuScale));
			Rect(bbInt(float(barx) + 4.0f * MenuScale), bbInt(float(bary + (barheight >> 1)) + 3.0f * MenuScale), bbInt(float(barwidth) - 10.0f * MenuScale), bbInt(2.0f * MenuScale));
		}
	}

	if ((MouseX() > barx) & (MouseX() < barx + barwidth)) {
		if ((MouseY() > bary) & (MouseY() < bary + barheight)) {
			OnBar = 1;
		} else {
			if (!MouseDown1) {
				OnBar = 0;
			}
		}
	} else {
		if (!MouseDown1) {
			OnBar = 0;
		}
	}

	if (MouseDown1) {
		if (OnBar) {
			if (dir == 0) {
				return Min(Max(bar + float(MouseSpeedX) / float(width - barwidth), 0.0f), 1.0f);
			} else {
				return Min(Max(bar + float(MouseSpeedY) / float(height - barheight), 0.0f), 1.0f);
			}
		}
	}

	return bar;
}

int Button(int x, int y, int width, int height, std::string txt, int disabled) {
	int Pushed = 0;

	Color(50, 50, 50);
	if (!disabled) {
		if ((MouseX() > x) & (MouseX() < x + width)) {
			if ((MouseY() > y) & (MouseY() < y + height)) {
				if (MouseDown1) {
					Pushed = 1;
					Color(30, 30, 30);
				} else {
					Color(bbInt(Min(50.0f * 1.2f, 255.0f)), bbInt(Min(50.0f * 1.2f, 255.0f)), bbInt(Min(50.0f * 1.2f, 255.0f)));
				}
			}
		}
	}

	if (Pushed) {
		Rect(x, y, width, height);
		Color(133, 130, 125);
		Rect(bbInt(float(x) + 1.0f * MenuScale), bbInt(float(y) + 1.0f * MenuScale), bbInt(float(width) - 1.0f * MenuScale), bbInt(float(height) - 1.0f * MenuScale), 0);
		Color(10, 10, 10);
		Rect(x, y, width, height, 0);
		Color(250, 250, 250);
		Line(x, bbInt(float(y + height) - 1.0f * MenuScale), bbInt(float(x + width) - 1.0f * MenuScale), bbInt(float(y + height) - 1.0f * MenuScale));
		Line(bbInt(float(x + width) - 1.0f * MenuScale), y, bbInt(float(x + width) - 1.0f * MenuScale), bbInt(float(y + height) - 1.0f * MenuScale));
	} else {
		Rect(x, y, width, height);
		Color(133, 130, 125);
		Rect(x, y, bbInt(float(width) - 1.0f * MenuScale), bbInt(float(height) - 1.0f * MenuScale), 0);
		Color(250, 250, 250);
		Rect(x, y, width, height, 0);
		Color(10, 10, 10);
		Line(x, y + height - 1, x + width - 1, y + height - 1);
		Line(x + width - 1, y, x + width - 1, y + height - 1);
	}

	Color(255, 255, 255);
	if (disabled) Color(70, 70, 70);
	Text(x + (width >> 1), bbInt(float(y + (height >> 1)) - 1.0f * MenuScale), txt, 1, 1);

	Color(0, 0, 0);

	if (Pushed & MouseHit1) {
		PlaySound_Strict(ButtonSFX);
		return 1;
	}
	return 0;
}

int MouseOn(int x, int y, int width, int height) {
	if ((ScaledMouseX() > x) & (ScaledMouseX() < x + width)) {
		if ((ScaledMouseY() > y) & (ScaledMouseY() < y + height)) {
			return 1;
		}
	}
	return 0;
}
