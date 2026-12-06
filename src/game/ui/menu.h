#pragma once

// ---- Menu.bb

struct LoadingScreens : bbObj {
	std::string imgpath;
	int img = 0;
	int ID = 0;
	std::string title;
	int alignx = 0, aligny = 0;
	int disablebackground = 0;
	bbVec<std::string, 6> txt;
	int txtamount = 0;
};

extern int MenuBack;
extern int MenuText;
extern int Menu173;
extern int QuickLoadIcon;
extern std::string RandomSeed;
extern bbArray<int> MenuBlinkTimer;
extern bbArray<int> MenuBlinkDuration;
extern std::string MenuStr;
extern int MenuStrX;
extern int MenuStrY;
extern int MainMenuTab;
extern int IntroEnabled;
extern int SelectedInputBox;
extern std::string SavePath;
extern std::string SaveMSG;
extern std::string CurrSave;
extern int SaveGameAmount;
extern bbArray<std::string> SaveGames;
extern bbArray<std::string> SaveGameTime;
extern bbArray<std::string> SaveGameDate;
extern bbArray<std::string> SaveGameVersion;
extern int SavedMapsAmount;
extern bbArray<std::string> SavedMaps;
extern bbArray<std::string> SavedMapsAuthor;
extern std::string SelectedMap;
extern int CurrLoadGamePage;
extern int QuickLoadPercent;
extern float QuickLoadPercent_DisplayTimer;
extern bbRef<Events> QuickLoad_CurrEvent;
extern int OnSliderID;
extern int OnBar;
extern float ScrollBarY;
extern float ScrollMenuHeight;

void UpdateMainMenu();
void UpdateLauncher();
void DrawTiledImageRect(int img, int srcX, int srcY, float srcwidth, float srcheight, int x, int y, int width, int height);
void InitLoadingScreens(std::string file);
void DrawLoading(int percent, int shortloading = 0);
std::string rInput(std::string aString);
std::string InputBox(int x, int y, int width, int height, std::string Txt, int ID = 0);
void DrawFrame(int x, int y, int width, int height, int xoffset = 0, int yoffset = 0);
int DrawButton(int x, int y, int width, int height, std::string txt, int bigfont = 1, int waitForMouseUp = 0, int usingAA = 1);
int DrawButton2(int x, int y, int width, int height, std::string txt, int bigfont = 1);
int DrawTick(int x, int y, int selected, int locked = 0);
float SlideBar(int x, int y, int width, float value);
void RowText(std::string A, int X, int Y, int W, int H, int align = 0, float Leading = 1.0f);
void RowText2(std::string A, int X, int Y, int W, int H, int align = 0, float Leading = 1.0f);
int GetLineAmount(std::string A, int W, int H, float Leading = 1.0f);
int GetLineAmount2(std::string A, int W, int H, float Leading = 1.0f);
int LimitText(const std::string &txt, int x, int y, int width, int usingAA = 1);
void DrawTooltip(const std::string &message);
void DrawQuickLoading();
void DrawOptionsTooltip(int x, int y, int width, int height, const std::string &option, float value = 0.0f, int ingame = 0);
void DrawMapCreatorTooltip(int x, int y, int width, int height, std::string mapname);
void ChangeMenu_TestIMG(std::string change);
int Slider3(int x, int y, int width, int value, int ID, const std::string &val1, const std::string &val2, const std::string &val3);
int Slider4(int x, int y, int width, int value, int ID, const std::string &val1, const std::string &val2, const std::string &val3, const std::string &val4);
int Slider5(int x, int y, int width, int value, int ID, const std::string &val1, const std::string &val2, const std::string &val3, const std::string &val4, const std::string &val5);
int Slider7(int x, int y, int width, int value, int ID, const std::string &val1, const std::string &val2, const std::string &val3, const std::string &val4, const std::string &val5, const std::string &val6, const std::string &val7);
float DrawScrollBar(int x, int y, int width, int height, int barx, int bary, int barwidth, int barheight, float bar, int dir = 0);
int Button(int x, int y, int width, int height, std::string txt, int disabled = 0);
void bbInclude_Menu();
int MouseOn(int x, int y, int width, int height);
