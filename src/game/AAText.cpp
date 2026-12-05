// Machine-translated from AAText.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

int AATextEnable;
int AASelectedFont;
int AATextCam; bbVec<int, 151> AATextSprite;
int AACharW, AACharH;
int AATextEnable_Prev;

int AACamViewW, AACamViewH;

void InitAAFont() {
	int i = 0;
	if (AATextEnable) {
		// Create Camera
		int cam = CreateCamera();
		CameraViewport(cam, 0, 0, 10, 10); // GraphicWidth,GraphicHeight
		// CameraProjMode cam, 2
		CameraZoom(cam, 0.1f);
		CameraClsMode(cam, 0, 0);
		CameraRange(cam, 0.1f, 1.5f);
		MoveEntity(cam, 0.0f, 0.0f, -20000.0f);
		AATextCam = cam;
		CameraProjMode(cam, 0);

		// Create sprite
		int spr = CreateMesh(cam);
		int sf = CreateSurface(spr);
		AddVertex(sf, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f); // vertex 0; uv:0,0
		AddVertex(sf, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f); // vertex 1; uv:1,0
		AddVertex(sf, -1.0f, -1.0f, 0.0f, 0.0f, 1.0f); // vertex 2; uv:0,1
		AddVertex(sf, 1.0f, -1.0f, 0.0f, 1.0f, 1.0f); // vertex 3; uv:1,1
		AddTriangle(sf, 0, 1, 2);
		AddTriangle(sf, 3, 2, 1);
		EntityFX(spr, 17 + 32);
		PositionEntity(spr, 0.0f, 0.0f, 1.0001f);
		EntityOrder(spr, -100001);
		EntityBlend(spr, 1);
		AATextSprite[0] = spr;
		HideEntity(AATextSprite[0]);
		for (i = 1; i <= 149; i++) {
			spr = CopyMesh(AATextSprite[0], cam);
			EntityFX(spr, 17 + 32);
			PositionEntity(spr, 0.0f, 0.0f, 1.0001f);
			EntityOrder(spr, -100001);
			EntityBlend(spr, 1);
			AATextSprite[i] = spr;
			HideEntity(AATextSprite[i]);
		}
	}
}

void AASpritePosition(int ind, int x, int y) {
	// THE HORROR
	float nx = float(x - (AACamViewW >> 1)) / float(AACamViewW) * 2.0f;
	float ny = -(float(y - (AACamViewH >> 1)) / float(AACamViewW) * 2.0f);

	// how does this work pls help
	nx = nx - 1.0f / float(AACamViewW) * float((AACharW - 2) % 2) + 1.0f / float(AACamViewW);
	ny = ny - 1.0f / float(AACamViewW) * float((AACharH - 2) % 2) + 1.0f / float(AACamViewW);

	PositionEntity(AATextSprite[ind], nx, ny, 1.0f);
}

void AASpriteScale(int ind, int w, int h) {
	ScaleEntity(AATextSprite[ind], 1.0f / float(AACamViewW) * float(w), 1.0f / float(AACamViewW) * float(h), 1.0f);
	AACharW = w;
	AACharH = h;
}

void ReloadAAFont() { // CALL ONLY AFTER CLEARWORLD
	bbRef<AAFont> font;
	int ix = 0, iy = 0, px = 0;
	if (AATextEnable) {
		InitAAFont();
		for (font = bbFirst<AAFont>(); font != nullptr; font = bbAfter(font)) {
			if (font->isAA) {
				font->texture = CreateTexture(1024, 1024, 3);
				LockBuffer(ImageBuffer(font->backup));
				LockBuffer(TextureBuffer(font->texture));
				for (ix = 0; ix <= 1023; ix++) {
					for (iy = 0; iy <= font->texH; iy++) {
						px = ReadPixelFast(ix, iy, ImageBuffer(font->backup)) << 24;
						WritePixelFast(ix, iy, 0xFFFFFF + px, TextureBuffer(font->texture));
					}
				}
				UnlockBuffer(TextureBuffer(font->texture));
				UnlockBuffer(ImageBuffer(font->backup));
			}
		}
	}
}

void AASetFont(int fnt) {
	int i = 0;
	AASelectedFont = fnt;
	bbRef<AAFont> font = bbObject<AAFont>(AASelectedFont);
	if (AATextEnable & font->isAA) {
		for (i = 0; i <= 149; i++) {
			EntityTexture(AATextSprite[i], font->texture);
		}
	}
}

int AAStringWidth(const std::string &txt) {
	int i = 0;
	bbRef<AAFont> font = bbObject<AAFont>(AASelectedFont);
	if (AATextEnable & font->isAA) {
		int retVal = 0;
		for (i = 1; i <= Len(txt); i++) {
			int char_ = Asc(Mid(txt, i, 1));
			if (char_ >= 0 && char_ <= 127) {
				retVal = retVal + font->w[char_] - 2;
			}
		}
		return retVal + 2;
	} else {
		SetFont(font->lowResFont);
		return StringWidth(txt);
	}
	return 0;
}

int AAStringHeight(const std::string &txt) {
	bbRef<AAFont> font = bbObject<AAFont>(AASelectedFont);
	if (AATextEnable & font->isAA) {
		return font->mH;
	} else {
		SetFont(font->lowResFont);
		return StringHeight(txt);
	}
	return 0;
}

void AAText(int x, int y, const std::string &txt, int cx, int cy, float a) {
	int i = 0;
	if (Len(txt) == 0) return;
	bbRef<AAFont> font = bbObject<AAFont>(AASelectedFont);

	if (GraphicsBuffer() != BackBuffer() || !AATextEnable || !font->isAA) {
		SetFont(font->lowResFont);
		int oldr = ColorRed(), oldg = ColorGreen(), oldb = ColorBlue();
		Color(bbInt(float(oldr) * a), bbInt(float(oldg) * a), bbInt(float(oldb) * a));
		Text(x, y, txt, cx, cy);
		Color(oldr, oldg, oldb);
		return;
	}

	if (cx) {
		x -= AAStringWidth(txt) >> 1;
	}

	if (cy) {
		y -= AAStringHeight(txt) >> 1;
	}

	if (Camera != 0) HideEntity(Camera);
	if (ark_blur_cam != 0) HideEntity(ark_blur_cam);

	int tX = 0;
	CameraProjMode(AATextCam, 2);

	int char_ = 0;

	int tw = 0;
	for (i = 1; i <= Len(txt); i++) {
		char_ = Asc(Mid(txt, i, 1));
		if (char_ >= 0 && char_ <= 127) {
			tw += font->w[char_];
		}
	}

	AACamViewW = tw;
	AACamViewW += AACamViewW % 2;
	AACamViewH = AAStringHeight(txt);
	AACamViewH += AACamViewH % 2;

	int vx = x;
	if (vx < 0) vx = 0;
	int vy = y;
	if (vy < 0) vy = 0;
	int vw = AACamViewW + (x - vx);
	if (vw + vx > GraphicWidth) vw = GraphicWidth - vx;
	int vh = AACamViewH + (y - vy);
	if (vh + vy > GraphicHeight) vh = GraphicHeight - vy;
	vw -= vw % 2;
	vh -= vh % 2;
	AACamViewH += AACamViewH % 2;
	AACamViewW = vw;
	AACamViewH = vh;

	CameraViewport(AATextCam, vx, vy, vw, vh);
	for (i = 1; i <= Len(txt); i++) {
		EntityAlpha(AATextSprite[i - 1], a);
		EntityColor(AATextSprite[i - 1], float(ColorRed()), float(ColorGreen()), float(ColorBlue()));
		ShowEntity(AATextSprite[i - 1]);
		char_ = Asc(Mid(txt, i, 1));
		if (char_ >= 0 && char_ <= 127) {
			AASpriteScale(i - 1, font->w[char_], font->h[char_]);
			AASpritePosition(i - 1, tX + (x - vx) + (font->w[char_] >> 1), y - vy + (font->h[char_] >> 1));
			VertexTexCoords(GetSurface(AATextSprite[i - 1], 1), 0, float(font->x[char_]) / 1024.0f, float(font->y[char_]) / 1024.0f);
			VertexTexCoords(GetSurface(AATextSprite[i - 1], 1), 1, float(font->x[char_] + font->w[char_]) / 1024.0f, float(font->y[char_]) / 1024.0f);
			VertexTexCoords(GetSurface(AATextSprite[i - 1], 1), 2, float(font->x[char_]) / 1024.0f, float(font->y[char_] + font->h[char_]) / 1024.0f);
			VertexTexCoords(GetSurface(AATextSprite[i - 1], 1), 3, float(font->x[char_] + font->w[char_]) / 1024.0f, float(font->y[char_] + font->h[char_]) / 1024.0f);
			tX = tX + font->w[char_] - 2;
		}
	}
	RenderWorld();
	CameraProjMode(AATextCam, 0);

	for (i = 1; i <= Len(txt); i++) {
		HideEntity(AATextSprite[i - 1]);
	}

	if (Camera != 0) ShowEntity(Camera);
	if (ark_blur_cam != 0) ShowEntity(ark_blur_cam);
}

int AALoadFont(const std::string &file, int height, int bold, int italic, int underline, int AATextScaleFactor) {
	int ix = 0, iy = 0, i = 0, iiy = 0, iix = 0, px = 0;
	bbRef<AAFont> newFont = bbNew<AAFont>();

	newFont->lowResFont = LoadFont(file, height, bold, italic, underline);

	SetFont(newFont->lowResFont);
	newFont->mW = FontWidth();
	newFont->mH = FontHeight();

	if (AATextEnable & int(AATextScaleFactor > 1)) {
		int hResFont = LoadFont(file, height * AATextScaleFactor, bold, italic, underline);
		int tImage = CreateTexture(1024, 1024, 3);
		int tX = 0, tY = 1;

		SetFont(hResFont);
		int tCharImage = CreateImage(FontWidth() + 2 * AATextScaleFactor, FontHeight() + 2 * AATextScaleFactor);
		ClsColor(0, 0, 0);
		LockBuffer(TextureBuffer(tImage));

		int miy = newFont->mH * (((newFont->mW * 95) >> 10) + 2);
		DebugLog(bbStr(miy));

		newFont->mW = 0;

		for (ix = 0; ix <= 1023; ix++) {
			for (iy = 0; iy <= miy; iy++) {
				WritePixelFast(ix, iy, 0xFFFFFF, TextureBuffer(tImage));
			}
		}

		for (i = 32; i <= 126; i++) {
			SetBuffer(ImageBuffer(tCharImage));
			Cls();

			Color(255, 255, 255);
			SetFont(hResFont);
			Text(AATextScaleFactor >> 1, AATextScaleFactor >> 1, Chr(i));
			int tw = StringWidth(Chr(i)), th = FontHeight();
			SetFont(newFont->lowResFont);
			int dsw = StringWidth(Chr(i)), dsh = FontHeight();

			float wRatio = float(tw) / float(dsw);
			float hRatio = float(th) / float(dsh);

			SetBuffer(BackBuffer());

			LockBuffer(ImageBuffer(tCharImage));

			for (iy = 0; iy <= dsh - 1; iy++) {
				for (ix = 0; ix <= dsw - 1; ix++) {
					int rsx = bbInt(float(ix) * wRatio - wRatio * 0.0f);
					if (rsx < 0) rsx = 0;
					int rsy = bbInt(float(iy) * hRatio - hRatio * 0.0f);
					if (rsy < 0) rsy = 0;
					int rdx = bbInt(float(ix) * wRatio + wRatio * 1.0f);
					if (rdx > tw) rdx = tw - 1;
					int rdy = bbInt(float(iy) * hRatio + hRatio * 1.0f);
					if (rdy > th) rdy = th - 1;
					int ar = 0;
					if (bbAbs(rsx - rdx) * bbAbs(rsy - rdy) > 0) {
						for (iiy = rsy; iiy <= rdy - 1; iiy++) {
							for (iix = rsx; iix <= rdx - 1; iix++) {
								ar += ReadPixelFast(iix, iiy, ImageBuffer(tCharImage)) & 0xFF;
							}
						}
						ar /= bbAbs(rsx - rdx) * bbAbs(rsy - rdy);
						if (ar > 255) ar = 255;
						ar = bbInt(bbPow(float(ar) / 255.0f, 0.5f) * 255.0f);
					}
					WritePixelFast(ix + tX, iy + tY, 0xFFFFFF + (ar << 24), TextureBuffer(tImage));
				}
			}

			UnlockBuffer(ImageBuffer(tCharImage));

			newFont->x[i] = tX;
			newFont->y[i] = tY;
			newFont->w[i] = dsw + 2;

			if (newFont->mW < newFont->w[i] - 3) newFont->mW = newFont->w[i] - 3;

			newFont->h[i] = dsh + 2;
			tX = tX + newFont->w[i] + 2;
			if (tX > 1024 - FontWidth() - 4) {
				tX = 0;
				tY = tY + FontHeight() + 6;
			}
		}

		newFont->texH = miy;

		int backup = CreateImage(1024, 1024);
		LockBuffer(ImageBuffer(backup));
		for (ix = 0; ix <= 1023; ix++) {
			for (iy = 0; iy <= newFont->texH; iy++) {
				px = bbShr(ReadPixelFast(ix, iy, TextureBuffer(tImage)), 24);
				px = px + (px << 8) + (px << 16);
				WritePixelFast(ix, iy, (int)0xFF000000 + px, ImageBuffer(backup));
			}
		}
		UnlockBuffer(ImageBuffer(backup));
		newFont->backup = backup;

		UnlockBuffer(TextureBuffer(tImage));

		FreeImage(tCharImage);
		FreeFont(hResFont);
		newFont->texture = tImage;
		newFont->isAA = 1;
	} else {
		newFont->isAA = 0;
	}
	return bbHandle(newFont);
}

// ~IDEal Editor Parameters:
// ~F#9#19#3F#4B#50#63#6D#7E#88#CB
// ~C#Blitz3D

// Top-level statements of AAText.bb, in program order.
void bbInclude_AAText() {
	AATextEnable = GetINIInt(OptionFile, "options", "antialiased text");
	AATextEnable_Prev = AATextEnable;
}
