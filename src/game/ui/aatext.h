#pragma once

// ---- AAText.bb

struct AAFont : bbObj {
	int texture = 0;
	int backup = 0; // images don't get erased by clearworld

	bbVec<int, 129> x; // not going to bother with unicode
	bbVec<int, 129> y;
	bbVec<int, 129> w;
	bbVec<int, 129> h;

	int lowResFont = 0; // for use on other buffers

	int mW = 0;
	int mH = 0;
	int texH = 0;

	int isAA = 0;
};

extern int AATextEnable;
extern int AASelectedFont;
extern int AATextCam;
extern bbVec<int, 151> AATextSprite;
extern int AACharW;
extern int AACharH;
extern int AATextEnable_Prev;
extern int AACamViewW;
extern int AACamViewH;

void InitAAFont();
void AASpritePosition(int ind, int x, int y);
void AASpriteScale(int ind, int w, int h);
void ReloadAAFont();
void AASetFont(int fnt);
int AAStringWidth(const std::string &txt);
int AAStringHeight(const std::string &txt);
void AAText(int x, int y, const std::string &txt, int cx = 0, int cy = 0, float a = 1.0f);
int AALoadFont(const std::string &file = "Tahoma", int height = 13, int bold = 0, int italic = 0, int underline = 0, int AATextScaleFactor = 2);
void bbInclude_AAText();
