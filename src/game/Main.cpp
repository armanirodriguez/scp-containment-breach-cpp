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

std::string OptionFile;

std::string ErrorFile;
static int ErrorFileInd;

int UpdaterFont;
int Font1, Font2, Font3, Font4, Font5;
int ConsoleFont;

std::string VersionNumber;
std::string CompatibleNumber; // Only change this if the version given isn't working with the current build version - ENDSHN

int MenuWhite, MenuBlack;
int ButtonSFX;

int EnableSFXRelease;
int EnableSFXRelease_Prev;

int CanOpenConsole;

bbArray<int> ArrowIMG;

// [Block]

int LauncherWidth;
int LauncherHeight;
int LauncherEnabled;
int LauncherIMG;

int GraphicWidth;
int GraphicHeight;
int Depth, Fullscreen;

int SelectedGFXMode;
int SelectedGFXDriver;

int fresize_image, fresize_texture, fresize_texture2;
int fresize_cam;

int ShowFPS;

int WireframeState;
int HalloweenTex;

int TotalGFXModes, GFXModes;
bbArray<int> GfxModeWidths;
bbArray<int> GfxModeHeights;

int BorderlessWindowed;
int RealGraphicWidth, RealGraphicHeight;
float AspectRatioRatio;

int EnableRoomLights;

int TextureDetails;
float TextureFloat;
int ConsoleOpening;
float SFXVolume;

int Bit16Mode;

float MenuScale;

int CurTime, PrevTime, LoopDelay;
float FPSfactor, FPSfactor2, PrevFPSFactor;
static int CheckFPS, ElapsedLoops, FPS;
static float ElapsedTime;

int Framelimit;
int Vsync;

int Opt_AntiAlias;

float CurrFrameLimit;

float ScreenGamma;

// [End block]

int GameSaved;

int CanSave;

// ---------------------------------------------------------------------------------------------------------------------

// [Block]

int CursorIMG;

bbRef<LoadingScreens> SelectedLoadingScreen;
int LoadingScreenAmount, LoadingScreenText;
int LoadingBack;

int CreditsFont, CreditsFont2;

int BlinkMeterIMG;

// - -Viewport.
int viewport_center_x, viewport_center_y;

// -- Mouselook.
float mouselook_x_inc; // This sets both the sensitivity and direction (+/-) of the mouse on the X axis.
float mouselook_y_inc; // This sets both the sensitivity and direction (+/-) of the mouse on the Y axis.
// Used to limit the mouse movement to within a certain number of pixels (250 is used here) from the center of the screen. This produces smoother mouse movement than continuously moving the mouse back to the center each loop.
int mouse_left_limit, mouse_right_limit;
int mouse_top_limit, mouse_bottom_limit; // As above.
float mouse_x_speed_1, mouse_y_speed_1;

int KEY_RIGHT;
int KEY_LEFT;
int KEY_UP;
int KEY_DOWN;

int KEY_BLINK;
int KEY_SPRINT;
int KEY_INV;
int KEY_CROUCH;
int KEY_SAVE;
int KEY_CONSOLE;

float MouseSmooth;

float Mesh_MinX, Mesh_MinY, Mesh_MinZ;
float Mesh_MaxX, Mesh_MaxY, Mesh_MaxZ;
float Mesh_MagX, Mesh_MagY, Mesh_MagZ;

// player stats -------------------------------------------------------------------------------------------------------
float KillTimer;
int KillAnim;
float FallTimer, DeathTimer;
float Sanity, ForceMove, ForceAngle;
int RestoreSanity;

int Playable;

float BLINKFREQ;
float BlinkTimer, EyeIrritation, EyeStuck, BlinkEffect, BlinkEffectTimer;

float Stamina, StaminaEffect, StaminaEffectTimer;

float CameraShakeTimer;
int Vomit;
float VomitTimer;
int Regurgitate;

bbVec<float, 7> SCP1025state;

float HeartBeatRate, HeartBeatTimer, HeartBeatVolume;

int WearingGasMask, WearingHazmat, WearingVest, Wearing714, WearingNightVision;
float NVTimer;

int SuperMan;
float SuperManTimer;

float Injuries, Bloodloss, Infect, HealTimer;

int RefinedItems;

// player coordinates, angle, speed, movement etc ---------------------------------------------------------------------
float DropSpeed, HeadDropSpeed, CurrSpeed;
float user_camera_pitch, side;
int Crouch;
float CrouchState;

int PlayerZone;
bbRef<Rooms> PlayerRoom;

int GrabbedEntity;

int InvertMouse;
int MouseHit1, MouseDown1, MouseHit2, DoubleClick, LastMouseHit1, MouseUp1;

int GodMode, NoClip;
float NoClipSpeed;

float CoffinDistance;

float PlayerSoundVolume;

// camera/lighting effects (blur, camera shake, etc)-------------------------------------------------------------------
float Shake;

float ExplosionTimer;
int ExplosionSFX;

int LightsOn;

int SoundTransmission;

// menus, GUI ---------------------------------------------------------------------------------------------------------
int MainMenuOpen, MenuOpen;
float StopHidingTimer;
int InvOpen;
bbRef<Items> OtherOpen;

std::string SelectedEnding;
int EndingScreen;
float EndingTimer;

float MsgTimer;
std::string Msg, DeathMSG;

int AccessCode;
std::string KeypadInput;
float KeypadTimer;
std::string KeypadMSG;

int DrawHandIcon;
bbArray<int> DrawArrowIcon;

float MTFtimer;
bbVec<bbRef<Rooms>, 11> MTFrooms;
bbVec<int, 11> MTFroomState;

bbArray<float> RadioState;
bbArray<int> RadioState3;
bbArray<int> RadioState4;
bbArray<int> RadioCHN;

bbArray<int> OldAiPics;

int PlayTime;
int ConsoleFlush;
int ConsoleFlushSnd, ConsoleMusFlush, ConsoleMusPlay;

int InfiniteStamina;
int NVBlink;
int IsNVGBlinking;

// [End block]

// ----------------------------------------------  Console -----------------------------------------------------

int ConsoleOpen;
std::string ConsoleInput;
float ConsoleScroll;
int ConsoleScrollDragging;
int ConsoleMouseMem;
bbRef<ConsoleMsg> ConsoleReissue;
int ConsoleR, ConsoleG, ConsoleB;

void CreateConsoleMsg(std::string txt, int r, int g, int b, int isCommand) {
	bbRef<ConsoleMsg> c = bbNew<ConsoleMsg>();
	bbInsertBefore(c, bbFirst<ConsoleMsg>());

	c->txt = txt;
	c->isCommand = isCommand;

	c->r = r;
	c->g = g;
	c->b = b;

	if (c->r < 0) c->r = ConsoleR;
	if (c->g < 0) c->g = ConsoleG;
	if (c->b < 0) c->b = ConsoleB;
}

void UpdateConsole() {
	int inBar = 0, inBox = 0, mouseScroll = 0, c = 0, sf = 0, b = 0, t = 0;
	std::string texname, args, StrTemp2, StrTemp3;
	bbRef<ItemTemplates> itt;
	bbRef<NPCs> n;
	bbRef<Sound> snd;
	bbRef<Events> e;

	if (CanOpenConsole == 0) {
		ConsoleOpen = 0;
		return;
	}

	if (ConsoleOpen) {
		bbRef<ConsoleMsg> cm;

		AASetFont(ConsoleFont);

		ConsoleR = 255;
		ConsoleG = 255;
		ConsoleB = 255;

		int x = 0, y = bbInt(float(GraphicHeight) - 300.0f * MenuScale), width = GraphicWidth, height = bbInt(300.0f * MenuScale - 30.0f * MenuScale);
		std::string StrTemp;
		int temp = 0, i = 0;
		bbRef<Events> ev;
		bbRef<Rooms> r;
		bbRef<Items> it;

		DrawFrame(x, y, width, bbInt(float(height) + 30.0f * MenuScale));

		int consoleHeight = 0;
		int scrollbarHeight = 0;
		for (cm = bbFirst<ConsoleMsg>(); cm != nullptr; cm = bbAfter(cm)) {
			consoleHeight = bbInt(float(consoleHeight) + 15.0f * MenuScale);
		}
		scrollbarHeight = bbInt(float(height) / float(consoleHeight) * float(height));
		if (scrollbarHeight > height) scrollbarHeight = height;
		if (consoleHeight < height) consoleHeight = height;

		Color(50, 50, 50);
		inBar = MouseOn(bbInt(float(x + width) - 26.0f * MenuScale), y, bbInt(26.0f * MenuScale), height);
		if (inBar) Color(70, 70, 70);
		Rect(bbInt(float(x + width) - 26.0f * MenuScale), y, bbInt(26.0f * MenuScale), height, 1);

		Color(120, 120, 120);
		inBox = MouseOn(bbInt(float(x + width) - 23.0f * MenuScale), bbInt(float(y + height - scrollbarHeight) + ConsoleScroll * float(scrollbarHeight) / float(height)), bbInt(20.0f * MenuScale), scrollbarHeight);
		if (inBox) Color(200, 200, 200);
		if (ConsoleScrollDragging) Color(255, 255, 255);
		Rect(bbInt(float(x + width) - 23.0f * MenuScale), bbInt(float(y + height - scrollbarHeight) + ConsoleScroll * float(scrollbarHeight) / float(height)), bbInt(20.0f * MenuScale), scrollbarHeight, 1);

		if (!MouseDown(1)) {
			ConsoleScrollDragging = 0;
		} else if (ConsoleScrollDragging) {
			ConsoleScroll += float((ScaledMouseY() - ConsoleMouseMem) * height / scrollbarHeight);
			ConsoleMouseMem = ScaledMouseY();
		}

		if (!ConsoleScrollDragging) {
			if (MouseHit1) {
				if (inBox) {
					ConsoleScrollDragging = 1;
					ConsoleMouseMem = ScaledMouseY();
				} else if (inBar) {
					ConsoleScroll += float((ScaledMouseY() - (y + height)) * consoleHeight / height + (height >> 1));
					ConsoleScroll /= 2.0f;
				}
			}
		}

		mouseScroll = MouseZSpeed();
		if (mouseScroll == 1) {
			ConsoleScroll -= 15.0f * MenuScale;
		} else if (mouseScroll == -1) {
			ConsoleScroll += 15.0f * MenuScale;
		}

		int reissuePos = 0;
		if (KeyHit(200)) {
			reissuePos = 0;
			if (ConsoleReissue == nullptr) {
				ConsoleReissue = bbFirst<ConsoleMsg>();

				while (ConsoleReissue != nullptr) {
					if (ConsoleReissue->isCommand) {
						break;
					}
					reissuePos = bbInt(float(reissuePos) - 15.0f * MenuScale);
					ConsoleReissue = bbAfter(ConsoleReissue);
				}

			} else {
				cm = bbFirst<ConsoleMsg>();
				while (cm != nullptr) {
					if (cm == ConsoleReissue) break;
					reissuePos = bbInt(float(reissuePos) - 15.0f * MenuScale);
					cm = bbAfter(cm);
				}
				ConsoleReissue = bbAfter(ConsoleReissue);
				reissuePos = bbInt(float(reissuePos) - 15.0f * MenuScale);

				while (1) {
					if (ConsoleReissue == nullptr) {
						ConsoleReissue = bbFirst<ConsoleMsg>();
						reissuePos = 0;
					}

					if (ConsoleReissue->isCommand) {
						break;
					}
					reissuePos = bbInt(float(reissuePos) - 15.0f * MenuScale);
					ConsoleReissue = bbAfter(ConsoleReissue);
				}
			}

			if (ConsoleReissue != nullptr) {
				ConsoleInput = ConsoleReissue->txt;
				ConsoleScroll = float(reissuePos + (height >> 1));
			}
		}

		if (KeyHit(208)) {
			reissuePos = bbInt(float(-consoleHeight) + 15.0f * MenuScale);
			if (ConsoleReissue == nullptr) {
				ConsoleReissue = bbLast<ConsoleMsg>();

				while (ConsoleReissue != nullptr) {
					if (ConsoleReissue->isCommand) {
						break;
					}
					reissuePos = bbInt(float(reissuePos) + 15.0f * MenuScale);
					ConsoleReissue = bbBefore(ConsoleReissue);
				}

			} else {
				cm = bbLast<ConsoleMsg>();
				while (cm != nullptr) {
					if (cm == ConsoleReissue) break;
					reissuePos = bbInt(float(reissuePos) + 15.0f * MenuScale);
					cm = bbBefore(cm);
				}
				ConsoleReissue = bbBefore(ConsoleReissue);
				reissuePos = bbInt(float(reissuePos) + 15.0f * MenuScale);

				while (1) {
					if (ConsoleReissue == nullptr) {
						ConsoleReissue = bbLast<ConsoleMsg>();
						reissuePos = bbInt(float(-consoleHeight) + 15.0f * MenuScale);
					}

					if (ConsoleReissue->isCommand) {
						break;
					}
					reissuePos = bbInt(float(reissuePos) + 15.0f * MenuScale);
					ConsoleReissue = bbBefore(ConsoleReissue);
				}
			}

			if (ConsoleReissue != nullptr) {
				ConsoleInput = ConsoleReissue->txt;
				ConsoleScroll = float(reissuePos + (height >> 1));
			}
		}

		if (ConsoleScroll < double(-consoleHeight + height)) ConsoleScroll = float(-consoleHeight + height);
		if (ConsoleScroll > 0.0f) ConsoleScroll = 0.0f;

		Color(255, 255, 255);

		SelectedInputBox = 2;
		std::string oldConsoleInput = ConsoleInput;
		ConsoleInput = InputBox(x, y + height, width, bbInt(30.0f * MenuScale), ConsoleInput, 2);
		if (oldConsoleInput != ConsoleInput) {
			ConsoleReissue = nullptr;
		}
		ConsoleInput = Left(ConsoleInput, 100);

		if (KeyHit(28) & int(ConsoleInput != "")) {
			ConsoleReissue = nullptr;
			ConsoleScroll = 0.0f;
			CreateConsoleMsg(ConsoleInput, 255, 255, 0, 1);
			if (Instr(ConsoleInput, " ") > 0) {
				StrTemp = Lower(Left(ConsoleInput, Instr(ConsoleInput, " ") - 1));
			} else {
				StrTemp = Lower(ConsoleInput);
			}

			if (std::string sel = Lower(StrTemp); sel == "help") {
				// [Block]
				if (Instr(ConsoleInput, " ") != 0) {
					StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				} else {
					StrTemp = "";
				}
				ConsoleR = 0;
				ConsoleG = 255;
				ConsoleB = 255;

				if (std::string sel2 = Lower(StrTemp); sel2 == "1" || sel2 == "") {
					CreateConsoleMsg("LIST OF COMMANDS - PAGE 1/3");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("- asd");
					CreateConsoleMsg("- status");
					CreateConsoleMsg("- camerapick");
					CreateConsoleMsg("- ending");
					CreateConsoleMsg("- noclipspeed");
					CreateConsoleMsg("- noclip");
					CreateConsoleMsg("- injure [value]");
					CreateConsoleMsg("- infect [value]");
					CreateConsoleMsg("- heal");
					CreateConsoleMsg("- teleport [room name]");
					CreateConsoleMsg("- spawnitem [item name]");
					CreateConsoleMsg("- wireframe");
					CreateConsoleMsg("- 173speed");
					CreateConsoleMsg("- 106speed");
					CreateConsoleMsg("- 173state");
					CreateConsoleMsg("- 106state");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("Use " + Chr(34) + "help 2/3" + Chr(34) + " to find more commands.");
					CreateConsoleMsg("Use " + Chr(34) + "help [command name]" + Chr(34) + " to get more information about a command.");
					CreateConsoleMsg("******************************");
				} else if (sel2 == "2") {
					CreateConsoleMsg("LIST OF COMMANDS - PAGE 2/3");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("- spawn [npc type] [state]");
					CreateConsoleMsg("- reset096");
					CreateConsoleMsg("- disable173");
					CreateConsoleMsg("- enable173");
					CreateConsoleMsg("- disable106");
					CreateConsoleMsg("- enable106");
					CreateConsoleMsg("- halloween");
					CreateConsoleMsg("- sanic");
					CreateConsoleMsg("- scp-420-j");
					CreateConsoleMsg("- godmode");
					CreateConsoleMsg("- revive");
					CreateConsoleMsg("- noclip");
					CreateConsoleMsg("- showfps");
					CreateConsoleMsg("- 096state");
					CreateConsoleMsg("- debughud");
					CreateConsoleMsg("- camerafog [near] [far]");
					CreateConsoleMsg("- gamma [value]");
					CreateConsoleMsg("- infinitestamina");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("Use " + Chr(34) + "help [command name]" + Chr(34) + " to get more information about a command.");
					CreateConsoleMsg("******************************");
				} else if (sel2 == "3") {
					CreateConsoleMsg("- playmusic [clip + .wav/.ogg]");
					CreateConsoleMsg("- notarget");
					CreateConsoleMsg("- unlockexits");
				} else if (sel2 == "asd") {
					CreateConsoleMsg("HELP - asd");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("Actives godmode, noclip, wireframe and");
					CreateConsoleMsg("sets fog distance to 20 near, 30 far");
					CreateConsoleMsg("******************************");
				} else if (sel2 == "camerafog") {
					CreateConsoleMsg("HELP - camerafog");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("Sets the draw distance of the fog.");
					CreateConsoleMsg("The fog begins generating at 'CameraFogNear' units");
					CreateConsoleMsg("away from the camera and becomes completely opaque");
					CreateConsoleMsg("at 'CameraFogFar' units away from the camera.");
					CreateConsoleMsg("Example: camerafog 20 40");
					CreateConsoleMsg("******************************");
				} else if (sel2 == "gamma") {
					CreateConsoleMsg("HELP - gamma");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("Sets the gamma correction.");
					CreateConsoleMsg("Should be set to a value between 0.0 and 2.0.");
					CreateConsoleMsg("Default is 1.0.");
					CreateConsoleMsg("******************************");
				} else if (sel2 == "noclip" || sel2 == "fly") {
					CreateConsoleMsg("HELP - noclip");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("Toggles noclip, unless a valid parameter");
					CreateConsoleMsg("is specified (on/off).");
					CreateConsoleMsg("Allows the camera to move in any direction while");
					CreateConsoleMsg("bypassing collision.");
					CreateConsoleMsg("******************************");
				} else if (sel2 == "godmode" || sel2 == "god") {
					CreateConsoleMsg("HELP - godmode");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("Toggles godmode, unless a valid parameter");
					CreateConsoleMsg("is specified (on/off).");
					CreateConsoleMsg("Prevents player death under normal circumstances.");
					CreateConsoleMsg("******************************");
				} else if (sel2 == "wireframe") {
					CreateConsoleMsg("HELP - wireframe");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("Toggles wireframe, unless a valid parameter");
					CreateConsoleMsg("is specified (on/off).");
					CreateConsoleMsg("Allows only the edges of geometry to be rendered,");
					CreateConsoleMsg("making everything else transparent.");
					CreateConsoleMsg("******************************");
				} else if (sel2 == "spawnitem") {
					CreateConsoleMsg("HELP - spawnitem");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("Spawns an item at the player's location.");
					CreateConsoleMsg("Any name that can appear in your inventory");
					CreateConsoleMsg("is a valid parameter.");
					CreateConsoleMsg("Example: spawnitem Key Card Omni");
					CreateConsoleMsg("******************************");
				} else if (sel2 == "spawn") {
					CreateConsoleMsg("HELP - spawn");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("Spawns an NPC at the player's location.");
					CreateConsoleMsg("Valid parameters are:");
					CreateConsoleMsg("008zombie / 049 / 049-2 / 066 / 096 / 106 / 173");
					CreateConsoleMsg("/ 178-1 / 372 / 513-1 / 966 / 1499-1 / class-d");
					CreateConsoleMsg("/ guard / mtf / apache / tentacle");
					CreateConsoleMsg("******************************");
				} else if (sel2 == "revive" || sel2 == "undead" || sel2 == "resurrect") {
					CreateConsoleMsg("HELP - revive");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("Resets the player's death timer after the dying");
					CreateConsoleMsg("animation triggers.");
					CreateConsoleMsg("Does not affect injury, blood loss");
					CreateConsoleMsg("or 008 infection values.");
					CreateConsoleMsg("******************************");
				} else if (sel2 == "teleport") {
					CreateConsoleMsg("HELP - teleport");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("Teleports the player to the first instance");
					CreateConsoleMsg("of the specified room. Any room that appears");
					CreateConsoleMsg("in rooms.ini is a valid parameter.");
					CreateConsoleMsg("******************************");
				} else if (sel2 == "stopsound" || sel2 == "stfu") {
					CreateConsoleMsg("HELP - stopsound");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("Stops all currently playing sounds.");
					CreateConsoleMsg("******************************");
				} else if (sel2 == "camerapick") {
					CreateConsoleMsg("HELP - camerapick");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("Prints the texture name and coordinates of");
					CreateConsoleMsg("the model the camera is pointing at.");
					CreateConsoleMsg("******************************");
				} else if (sel2 == "status") {
					CreateConsoleMsg("HELP - status");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("Prints player, camera, and room information.");
					CreateConsoleMsg("******************************");
				} else if (sel2 == "weed" || sel2 == "scp-420-j" || sel2 == "420") {
					CreateConsoleMsg("HELP - 420");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("Generates dank memes.");
					CreateConsoleMsg("******************************");
				} else if (sel2 == "playmusic") {
					CreateConsoleMsg("HELP - playmusic");
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("Will play tracks in .ogg/.wav format");
					CreateConsoleMsg("from " + Chr(34) + "SFX\\Music\\Custom\\" + Chr(34) + ".");
					CreateConsoleMsg("******************************");

				} else {
					CreateConsoleMsg("There is no help available for that command.", 255, 150, 0);
				}

				// [End Block]
			} else if (sel == "asd") {
				// [Block]
				WireFrame(1);
				WireframeState = 1;
				GodMode = 1;
				NoClip = 1;
				CameraFogNear = 15.0f;
				CameraFogFar = 20.0f;
				// [End Block]
			} else if (sel == "status") {
				// [Block]
				ConsoleR = 0;
				ConsoleG = 255;
				ConsoleB = 0;
				CreateConsoleMsg("******************************");
				CreateConsoleMsg("Status: ");
				CreateConsoleMsg("Coordinates: ");
				CreateConsoleMsg("    - collider: " + bbStr(EntityX(Collider)) + ", " + bbStr(EntityY(Collider)) + ", " + bbStr(EntityZ(Collider)));
				CreateConsoleMsg("    - camera: " + bbStr(EntityX(Camera)) + ", " + bbStr(EntityY(Camera)) + ", " + bbStr(EntityZ(Camera)));

				CreateConsoleMsg("Rotation: ");
				CreateConsoleMsg("    - collider: " + bbStr(EntityPitch(Collider)) + ", " + bbStr(EntityYaw(Collider)) + ", " + bbStr(EntityRoll(Collider)));
				CreateConsoleMsg("    - camera: " + bbStr(EntityPitch(Camera)) + ", " + bbStr(EntityYaw(Camera)) + ", " + bbStr(EntityRoll(Camera)));

				CreateConsoleMsg("Room: " + PlayerRoom->RoomTemplate->Name);
				for (ev = bbFirst<Events>(); ev != nullptr; ev = bbAfter(ev)) {
					if (ev->room == PlayerRoom) {
						CreateConsoleMsg("Room event: " + ev->EventName);
						CreateConsoleMsg("-    state: " + bbStr(ev->EventState));
						CreateConsoleMsg("-    state2: " + bbStr(ev->EventState2));
						CreateConsoleMsg("-    state3: " + bbStr(ev->EventState3));
						break;
					}
				}

				CreateConsoleMsg("Room coordinates: " + bbStr(Floor(EntityX(PlayerRoom->obj) / 8.0f + 0.5f)) + ", " + bbStr(Floor(EntityZ(PlayerRoom->obj) / 8.0f + 0.5f)));
				CreateConsoleMsg("Stamina: " + bbStr(Stamina));
				CreateConsoleMsg("Death timer: " + bbStr(KillTimer));
				CreateConsoleMsg("Blinktimer: " + bbStr(BlinkTimer));
				CreateConsoleMsg("Injuries: " + bbStr(Injuries));
				CreateConsoleMsg("Bloodloss: " + bbStr(Bloodloss));
				CreateConsoleMsg("******************************");
				// [End Block]
			} else if (sel == "camerapick") {
				// [Block]
				ConsoleR = 0;
				ConsoleG = 255;
				ConsoleB = 0;
				c = CameraPick(Camera, float(GraphicWidth >> 1), float(GraphicHeight >> 1));
				if (c == 0) {
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("No entity  picked");
					CreateConsoleMsg("******************************");
				} else {
					CreateConsoleMsg("******************************");
					CreateConsoleMsg("Picked entity:");
					sf = GetSurface(c, 1);
					b = GetSurfaceBrush(sf);
					t = GetBrushTexture(b, 0);
					texname = StripPath(TextureName(t));
					CreateConsoleMsg("Texture name: " + texname);
					CreateConsoleMsg("Coordinates: " + bbStr(EntityX(c)) + ", " + bbStr(EntityY(c)) + ", " + bbStr(EntityZ(c)));
					CreateConsoleMsg("******************************");
				}
				// [End Block]
			} else if (sel == "hidedistance") {
				// [Block]
				HideDistance = bbFloat(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				CreateConsoleMsg("Hidedistance set to " + bbStr(HideDistance));
				// [End Block]
			} else if (sel == "ending") {
				// [Block]
				SelectedEnding = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				KillTimer = -0.1f;
				// EndingTimer = -0.1
				// [End Block]
			} else if (sel == "noclipspeed") {
				// [Block]
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

				NoClipSpeed = bbFloat(StrTemp);
				// [End Block]
			} else if (sel == "injure") {
				// [Block]
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

				Injuries = bbFloat(StrTemp);
				// [End Block]
			} else if (sel == "infect") {
				// [Block]
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

				Infect = bbFloat(StrTemp);
				// [End Block]
			} else if (sel == "heal") {
				// [Block]
				Injuries = 0.0f;
				Bloodloss = 0.0f;
				// [End Block]
			} else if (sel == "teleport") {
				// [Block]
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

				if (StrTemp == "895" || StrTemp == "scp-895") {
					StrTemp = "coffin";
				} else if (StrTemp == "scp-914") {
					StrTemp = "914";
				} else if (StrTemp == "offices" || StrTemp == "office") {
					StrTemp = "room2offices";
				}

				for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
					if (r->RoomTemplate->Name == StrTemp) {
						// PositionEntity (Collider, EntityX(r\obj), 0.7, EntityZ(r\obj))
						PositionEntity(Collider, EntityX(r->obj), EntityY(r->obj) + 0.7f, EntityZ(r->obj));
						ResetEntity(Collider);
						UpdateDoors();
						UpdateRooms();
						for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
							it->disttimer = 0.0f;
						}
						PlayerRoom = r;
						break;
					}
				}

				if (PlayerRoom->RoomTemplate->Name != StrTemp) CreateConsoleMsg("Room not found.", 255, 150, 0);
				// [End Block]
			} else if (sel == "spawnitem") {
				// [Block]
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				temp = 0;
				for (itt = bbFirst<ItemTemplates>(); itt != nullptr; itt = bbAfter(itt)) {
					if (Lower(itt->name) == StrTemp) {
						temp = 1;
						CreateConsoleMsg(itt->name + " spawned.");
						it = CreateItem(itt->name, itt->tempname, EntityX(Collider), EntityY(Camera, 1), EntityZ(Collider));
						EntityType(it->collider, HIT_ITEM);
						break;
					} else if (Lower(itt->tempname) == StrTemp) {
						temp = 1;
						CreateConsoleMsg(itt->name + " spawned.");
						it = CreateItem(itt->name, itt->tempname, EntityX(Collider), EntityY(Camera, 1), EntityZ(Collider));
						EntityType(it->collider, HIT_ITEM);
						break;
					}
				}

				if (temp == 0) CreateConsoleMsg("Item not found.", 255, 150, 0);
				// [End Block]
			} else if (sel == "wireframe") {
				// [Block]
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

				if (StrTemp == "on" || StrTemp == "1" || StrTemp == "true") {
					WireframeState = 1;
				} else if (StrTemp == "off" || StrTemp == "0" || StrTemp == "false") {
					WireframeState = 0;
				} else {
					WireframeState = !WireframeState;
				}

				if (WireframeState) {
					CreateConsoleMsg("WIREFRAME ON");
				} else {
					CreateConsoleMsg("WIREFRAME OFF");
				}

				WireFrame(WireframeState);
				// [End Block]
			} else if (sel == "173speed") {
				// [Block]
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				Curr173->Speed = bbFloat(StrTemp);
				CreateConsoleMsg("173's speed set to " + StrTemp);
				// [End Block]
			} else if (sel == "106speed") {
				// [Block]
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				Curr106->Speed = bbFloat(StrTemp);
				CreateConsoleMsg("106's speed set to " + StrTemp);
				// [End Block]
			} else if (sel == "173state") {
				// [Block]
				CreateConsoleMsg("SCP-173");
				CreateConsoleMsg("Position: " + bbStr(EntityX(Curr173->obj)) + ", " + bbStr(EntityY(Curr173->obj)) + ", " + bbStr(EntityZ(Curr173->obj)));
				CreateConsoleMsg("Idle: " + bbStr(Curr173->Idle));
				CreateConsoleMsg("State: " + bbStr(Curr173->State));
				// [End Block]
			} else if (sel == "106state") {
				// [Block]
				CreateConsoleMsg("SCP-106");
				CreateConsoleMsg("Position: " + bbStr(EntityX(Curr106->obj)) + ", " + bbStr(EntityY(Curr106->obj)) + ", " + bbStr(EntityZ(Curr106->obj)));
				CreateConsoleMsg("Idle: " + bbStr(Curr106->Idle));
				CreateConsoleMsg("State: " + bbStr(Curr106->State));
				// [End Block]
			} else if (sel == "reset096") {
				// [Block]
				for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
					if (n->NPCtype == NPCtype096) {
						n->State = 0.0f;
						StopStream_Strict(n->SoundChn);
						n->SoundChn = 0;
						if (n->SoundChn2 != 0) {
							StopStream_Strict(n->SoundChn2);
							n->SoundChn2 = 0;
						}
						break;
					}
				}
				// [End Block]
			} else if (sel == "disable173") {
				// [Block]
				Curr173->Idle = 3.0f; // This phenominal comment is brought to you by PolyFox. His absolute wisdom in this fatigue of knowledge brought about a new era of 173 state checks.
				HideEntity(Curr173->obj);
				HideEntity(Curr173->Collider);
				// [End Block]
			} else if (sel == "enable173") {
				// [Block]
				Curr173->Idle = 0.0f;
				ShowEntity(Curr173->obj);
				ShowEntity(Curr173->Collider);
				// [End Block]
			} else if (sel == "disable106") {
				// [Block]
				Curr106->Idle = 1.0f;
				Curr106->State = 200000.0f;
				Contained106 = 1;
				// [End Block]
			} else if (sel == "enable106") {
				// [Block]
				Curr106->Idle = 0.0f;
				Contained106 = 0;
				ShowEntity(Curr106->Collider);
				ShowEntity(Curr106->obj);
				// [End Block]
			} else if (sel == "halloween") {
				// [Block]
				HalloweenTex = !HalloweenTex;
				if (HalloweenTex) {
					int tex = LoadTexture_Strict("GFX\\npcs\\173h.pt", 1);
					EntityTexture(Curr173->obj, tex, 0, 0);
					FreeTexture(tex);
					CreateConsoleMsg("173 JACK-O-LANTERN ON");
				} else {
					int tex2 = LoadTexture_Strict("GFX\\npcs\\173texture.jpg", 1);
					EntityTexture(Curr173->obj, tex2, 0, 0);
					FreeTexture(tex2);
					CreateConsoleMsg("173 JACK-O-LANTERN OFF");
				}
				// [End Block]
			} else if (sel == "sanic") {
				// [Block]
				SuperMan = !SuperMan;
				if (SuperMan == 1) {
					CreateConsoleMsg("GOTTA GO FAST");
				} else {
					CreateConsoleMsg("WHOA SLOW DOWN");
				}
				// [End Block]
			} else if (sel == "scp-420-j" || sel == "420" || sel == "weed") {
				// [Block]
				for (i = 1; i <= 20; i++) {
					if (Rand(2) == 1) {
						float tmp = Rnd(0.3f, 0.5f);
						it = CreateItem("Some SCP-420-J", "420", EntityX(Collider, 1) + Cos(360.0f / 20.0f * float(i)) * tmp, EntityY(Camera, 1), EntityZ(Collider, 1) + Sin(360.0f / 20.0f * float(i)) * Rnd(0.3f, 0.5f));
					} else {
						float tmp2 = Rnd(0.3f, 0.5f);
						it = CreateItem("Joint", "420s", EntityX(Collider, 1) + Cos(360.0f / 20.0f * float(i)) * tmp2, EntityY(Camera, 1), EntityZ(Collider, 1) + Sin(360.0f / 20.0f * float(i)) * Rnd(0.3f, 0.5f));
					}
					EntityType(it->collider, HIT_ITEM);
				}
				PlaySound_Strict(LoadTempSound("SFX\\Music\\420J.ogg"));
				// [End Block]
			} else if (sel == "godmode" || sel == "god") {
				// [Block]
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

				if (StrTemp == "on" || StrTemp == "1" || StrTemp == "true") {
					GodMode = 1;
				} else if (StrTemp == "off" || StrTemp == "0" || StrTemp == "false") {
					GodMode = 0;
				} else {
					GodMode = !GodMode;
				}
				if (GodMode) {
					CreateConsoleMsg("GODMODE ON");
				} else {
					CreateConsoleMsg("GODMODE OFF");
				}
				// [End Block]
			} else if (sel == "revive" || sel == "undead" || sel == "resurrect") {
				// [Block]
				DropSpeed = -0.1f;
				HeadDropSpeed = 0.0f;
				Shake = 0.0f;
				CurrSpeed = 0.0f;

				HeartBeatVolume = 0.0f;

				CameraShake = 0.0f;
				Shake = 0.0f;
				LightFlash = 0.0f;
				BlurTimer = 0.0f;

				FallTimer = 0.0f;
				MenuOpen = 0;

				GodMode = 0;
				NoClip = 0;

				ShowEntity(Collider);

				KillTimer = 0.0f;
				KillAnim = 0;
				// [End Block]
			} else if (sel == "noclip" || sel == "fly") {
				// [Block]
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

				if (StrTemp == "on" || StrTemp == "1" || StrTemp == "true") {
					NoClip = 1;
					Playable = 1;
				} else if (StrTemp == "off" || StrTemp == "0" || StrTemp == "false") {
					NoClip = 0;
					RotateEntity(Collider, 0.0f, EntityYaw(Collider), 0.0f);
				} else {
					NoClip = !NoClip;
					if (NoClip == 0) {
						RotateEntity(Collider, 0.0f, EntityYaw(Collider), 0.0f);
					} else {
						Playable = 1;
					}
				}

				if (NoClip) {
					CreateConsoleMsg("NOCLIP ON");
				} else {
					CreateConsoleMsg("NOCLIP OFF");
				}

				DropSpeed = 0.0f;
				// [End Block]
			} else if (sel == "showfps") {
				// [Block]
				ShowFPS = !ShowFPS;
				CreateConsoleMsg("ShowFPS: " + bbStr(ShowFPS));
				// [End Block]
			} else if (sel == "096state") {
				// [Block]
				for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
					if (n->NPCtype == NPCtype096) {
						CreateConsoleMsg("SCP-096");
						CreateConsoleMsg("Position: " + bbStr(EntityX(n->obj)) + ", " + bbStr(EntityY(n->obj)) + ", " + bbStr(EntityZ(n->obj)));
						CreateConsoleMsg("Idle: " + bbStr(n->Idle));
						CreateConsoleMsg("State: " + bbStr(n->State));
						break;
					}
				}
				if (n == nullptr) CreateConsoleMsg("SCP-096 has not spawned."); // the loop ran to its end
				// [End Block]
			} else if (sel == "debughud") {
				// [Block]
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				if (StrTemp == "on" || StrTemp == "1" || StrTemp == "true") {
					DebugHUD = 1;
				} else if (StrTemp == "off" || StrTemp == "0" || StrTemp == "false") {
					DebugHUD = 0;
				} else {
					DebugHUD = !DebugHUD;
				}

				if (DebugHUD) {
					CreateConsoleMsg("Debug Mode On");
				} else {
					CreateConsoleMsg("Debug Mode Off");
				}
				// [End Block]
			} else if (sel == "stopsound" || sel == "stfu") {
				// [Block]
				for (snd = bbFirst<Sound>(); snd != nullptr; snd = bbAfter(snd)) {
					for (i = 0; i <= 31; i++) {
						if (snd->channels[i] != 0) {
							StopChannel(snd->channels[i]);
						}
					}
				}

				for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
					if (e->EventName == "alarm") {
						if (e->room->NPC[0] != nullptr) RemoveNPC(e->room->NPC[0]);
						if (e->room->NPC[1] != nullptr) RemoveNPC(e->room->NPC[1]);
						if (e->room->NPC[2] != nullptr) RemoveNPC(e->room->NPC[2]);

						FreeEntity(e->room->Objects[0]);
						e->room->Objects[0] = 0;
						FreeEntity(e->room->Objects[1]);
						e->room->Objects[1] = 0;
						PositionEntity(Curr173->Collider, 0.0f, 0.0f, 0.0f);
						ResetEntity(Curr173->Collider);
						ShowEntity(Curr173->obj);
						RemoveEvent(e);
						break;
					}
				}
				CreateConsoleMsg("Stopped all sounds.");
				// [End Block]
			} else if (sel == "camerafog") {
				// [Block]
				args = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				CameraFogNear = bbFloat(Piece(args, 1));
				CameraFogFar = bbFloat(Piece(args, 2));
				CreateConsoleMsg("Near set to: " + bbStr(CameraFogNear) + ", far set to: " + bbStr(CameraFogFar));
				// [End Block]
			} else if (sel == "gamma") {
				// [Block]
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				ScreenGamma = bbFloat(StrTemp);
				CreateConsoleMsg("Gamma set to " + bbStr(ScreenGamma));
				// [End Block]
			} else if (sel == "spawn") {
				// [Block]
				args = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				StrTemp = Piece(args, 1);
				StrTemp2 = Piece(args, 2);

				// Hacky fix for when the user doesn't input a second parameter.
				if (StrTemp != StrTemp2) {
					Console_SpawnNPC(StrTemp, StrTemp2);
				} else {
					Console_SpawnNPC(StrTemp);
				}
				// [End Block]
				// new Console Commands in SCP:CB 1.3 - ENDSHN
			} else if (sel == "infinitestamina" || sel == "infstam") {
				// [Block]
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

				if (StrTemp == "on" || StrTemp == "1" || StrTemp == "true") {
					InfiniteStamina = 1;
				} else if (StrTemp == "off" || StrTemp == "0" || StrTemp == "false") {
					InfiniteStamina = 0;
				} else {
					InfiniteStamina = !InfiniteStamina;
				}

				if (InfiniteStamina) {
					CreateConsoleMsg("INFINITE STAMINA ON");
				} else {
					CreateConsoleMsg("INFINITE STAMINA OFF");
				}
				// [End Block]
			} else if (sel == "asd2") {
				// [Block]
				GodMode = 1;
				InfiniteStamina = 1;
				Curr173->Idle = 3.0f;
				Curr106->Idle = 1.0f;
				Curr106->State = 200000.0f;
				Contained106 = 1;
				// [End Block]
			} else if (sel == "toggle_warhead_lever") {
				// [Block]
				for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
					if (e->EventName == "room2nuke") {
						e->EventState = float(bbEq(e->EventState, 0.0f));
						break;
					}
				}
				// [End Block]
			} else if (sel == "unlockexits") {
				// [Block]
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

				if (StrTemp == "a") {
					for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
						if (e->EventName == "gateaentrance") {
							e->EventState3 = 1.0f;
							e->room->RoomDoors[1]->open = 1;
							break;
						}
					}
					CreateConsoleMsg("Gate A is now unlocked.");
				} else if (StrTemp == "b") {
					for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
						if (e->EventName == "exit1") {
							e->EventState3 = 1.0f;
							e->room->RoomDoors[4]->open = 1;
							break;
						}
					}
					CreateConsoleMsg("Gate B is now unlocked.");
				} else {
					for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
						if (e->EventName == "gateaentrance") {
							e->EventState3 = 1.0f;
							e->room->RoomDoors[1]->open = 1;
						} else if (e->EventName == "exit1") {
							e->EventState3 = 1.0f;
							e->room->RoomDoors[4]->open = 1;
						}
					}
					CreateConsoleMsg("Gate A and B are now unlocked.");
				}

				RemoteDoorOn = 1;
				// [End Block]
			} else if (sel == "kill" || sel == "suicide") {
				// [Block]
				KillTimer = -1.0f;
				switch (Rand(4)) {
					case 1: {
						DeathMSG = "[REDACTED]";
						break;
					}
					case 2: {
						DeathMSG = "Subject D-9341 found dead in Sector [REDACTED]. ";
						DeathMSG += "The subject appears to have attained no physical damage, and there is no visible indication as to what killed him. ";
						DeathMSG += "Body was sent for autopsy.";
						break;
					}
					case 3: {
						DeathMSG = "EXCP_ACCESS_VIOLATION";
						break;
					}
					case 4: {
						DeathMSG = "Subject D-9341 found dead in Sector [REDACTED]. ";
						DeathMSG = DeathMSG + "The subject appears to have scribbled the letters " + Chr(34) + "kys" + Chr(34) + " in his own blood beside him. ";
						DeathMSG += "No other signs of physical trauma or struggle can be observed. Body was sent for autopsy.";
						break;
					}
				}
				// [End Block]
			} else if (sel == "playmusic") {
				// [Block]
				// I think this might be broken since the FMod library streaming was added. -Mark
				if (Instr(ConsoleInput, " ") != 0) {
					StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				} else {
					StrTemp = "";
				}

				if (StrTemp != "") {
					PlayCustomMusic = 1;
					if (CustomMusic != 0) {
						FreeSound_Strict(CustomMusic);
						CustomMusic = 0;
					}
					if (MusicCHN != 0) StopChannel(MusicCHN);
					CustomMusic = LoadSound_Strict("SFX\\Music\\Custom\\" + StrTemp);
					if (CustomMusic == 0) {
						PlayCustomMusic = 0;
					}
				} else {
					PlayCustomMusic = 0;
					if (CustomMusic != 0) {
						FreeSound_Strict(CustomMusic);
						CustomMusic = 0;
					}
					if (MusicCHN != 0) StopChannel(MusicCHN);
				}
				// [End Block]
			} else if (sel == "tp") {
				// [Block]
				for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
					if (n->NPCtype == NPCtypeMTF) {
						if (n->MTFLeader == nullptr) {
							PositionEntity(Collider, EntityX(n->Collider), EntityY(n->Collider) + 5.0f, EntityZ(n->Collider));
							ResetEntity(Collider);
							break;
						}
					}
				}
				// [End Block]
			} else if (sel == "tele") {
				// [Block]
				args = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				StrTemp = Piece(args, 1, " ");
				StrTemp2 = Piece(args, 2, " ");
				StrTemp3 = Piece(args, 3, " ");
				PositionEntity(Collider, bbFloat(StrTemp), bbFloat(StrTemp2), bbFloat(StrTemp3));
				PositionEntity(Camera, bbFloat(StrTemp), bbFloat(StrTemp2), bbFloat(StrTemp3));
				ResetEntity(Collider);
				ResetEntity(Camera);
				CreateConsoleMsg("Teleported to coordinates (X|Y|Z): " + bbStr(EntityX(Collider)) + "|" + bbStr(EntityY(Collider)) + "|" + bbStr(EntityZ(Collider)));
				// [End Block]
			} else if (sel == "notarget") {
				// [Block]
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

				if (StrTemp == "on" || StrTemp == "1" || StrTemp == "true") {
					NoTarget = 1;
				} else if (StrTemp == "off" || StrTemp == "0" || StrTemp == "false") {
					NoTarget = 0;
				} else {
					NoTarget = !NoTarget;
				}

				if (NoTarget == 0) {
					CreateConsoleMsg("NOTARGET OFF");
				} else {
					CreateConsoleMsg("NOTARGET ON");
				}
				// [End Block]
			} else if (sel == "spawnradio") {
				// [Block]
				it = CreateItem("Radio Transceiver", "fineradio", EntityX(Collider), EntityY(Camera, 1), EntityZ(Collider));
				EntityType(it->collider, HIT_ITEM);
				it->state = 101.0f;
				// [End Block]
			} else if (sel == "spawnnvg") {
				// [Block]
				it = CreateItem("Night Vision Goggles", "nvgoggles", EntityX(Collider), EntityY(Camera, 1), EntityZ(Collider));
				EntityType(it->collider, HIT_ITEM);
				it->state = 1000.0f;
				// [End Block]
			} else if (sel == "spawnpumpkin" || sel == "pumpkin") {
				// [Block]
				CreateConsoleMsg("What pumpkin?");
				// [End Block]
			} else if (sel == "spawnnav") {
				// [Block]
				it = CreateItem("S-NAV Navigator Ultimate", "nav", EntityX(Collider), EntityY(Camera, 1), EntityZ(Collider));
				EntityType(it->collider, HIT_ITEM);
				it->state = 101.0f;
				// [End Block]
			} else if (sel == "teleport173") {
				// [Block]
				PositionEntity(Curr173->Collider, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
				ResetEntity(Curr173->Collider);
				// [End Block]
			} else if (sel == "seteventstate") {
				// [Block]
				args = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				StrTemp = Piece(args, 1, " ");
				StrTemp2 = Piece(args, 2, " ");
				StrTemp3 = Piece(args, 3, " ");
				int pl_room_found = 0;
				if (StrTemp == "" || StrTemp2 == "" || StrTemp3 == "") {
					CreateConsoleMsg("Too few parameters. This command requires 3.", 255, 150, 0);
				} else {
					for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
						if (e->room == PlayerRoom) {
							if (Lower(StrTemp) != "keep") {
								e->EventState = bbFloat(StrTemp);
							}
							if (Lower(StrTemp2) != "keep") {
								e->EventState2 = bbFloat(StrTemp2);
							}
							if (Lower(StrTemp3) != "keep") {
								e->EventState3 = bbFloat(StrTemp3);
							}
							CreateConsoleMsg("Changed event states from current player room to: " + bbStr(e->EventState) + "|" + bbStr(e->EventState2) + "|" + bbStr(e->EventState3));
							pl_room_found = 1;
							break;
						}
					}
					if (!pl_room_found) {
						CreateConsoleMsg("The current room doesn't has any event applied.", 255, 150, 0);
					}
				}
				// [End Block]
			} else if (sel == "spawnparticles") {
				// [Block]
				if (Instr(ConsoleInput, " ") != 0) {
					StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				} else {
					StrTemp = "";
				}

				if (bbInt(StrTemp) > -1 && bbInt(StrTemp) <= 1) { // <--- This is the maximum ID of particles by Devil Particle system, will be increased after time - ENDSHN
					SetEmitter(Collider, ParticleEffect[bbInt(StrTemp)]);
					CreateConsoleMsg("Spawned particle emitter with ID " + bbStr(bbInt(StrTemp)) + " at player's position.");
				} else {
					CreateConsoleMsg("Particle emitter with ID " + bbStr(bbInt(StrTemp)) + " not found.", 255, 150, 0);
				}
				// [End Block]
			} else if (sel == "giveachievement") {
				// [Block]
				if (Instr(ConsoleInput, " ") != 0) {
					StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				} else {
					StrTemp = "";
				}

				if (bbInt(StrTemp) >= 0 && bbInt(StrTemp) < MAXACHIEVEMENTS) {
					Achievements(bbInt(StrTemp)) = 1;
					CreateConsoleMsg("Achievemt " + AchievementStrings(bbInt(StrTemp)) + " unlocked.");
				} else {
					CreateConsoleMsg("Achievement with ID " + bbStr(bbInt(StrTemp)) + " doesn't exist.", 255, 150, 0);
				}
				// [End Block]
			} else if (sel == "427state") {
				// [Block]
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

				I_427->Timer = bbFloat(StrTemp) * 70.0f;
				// [End Block]
			} else if (sel == "teleport106") {
				// [Block]
				Curr106->State = 0.0f;
				Curr106->Idle = 0.0f;
				// [End Block]
			} else if (sel == "setblinkeffect") {
				// [Block]
				args = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				BlinkEffect = bbFloat(Piece(args, 1));
				BlinkEffectTimer = bbFloat(Piece(args, 2));
				CreateConsoleMsg("Set BlinkEffect to: " + bbStr(BlinkEffect) + "and BlinkEffect timer: " + bbStr(BlinkEffectTimer));
				// [End Block]
			} else if (sel == "jorge") {
				// [Block]
				CreateConsoleMsg(Chr(74) + Chr(79) + Chr(82) + Chr(71) + Chr(69) + Chr(32) + Chr(72) + Chr(65) + Chr(83) + Chr(32) + Chr(66) + Chr(69) + Chr(69) + Chr(78) + Chr(32) + Chr(69) + Chr(88) + Chr(80) + Chr(69) + Chr(67) + Chr(84) + Chr(73) + Chr(78) + Chr(71) + Chr(32) + Chr(89) + Chr(79) + Chr(85) + Chr(46));
				//					Return
				//					ConsoleFlush = True
				//
				//					If ConsoleFlushSnd = 0 Then
				//						ConsoleFlushSnd = LoadSound(Chr(83)+Chr(70)+Chr(88)+Chr(92)+Chr(83)+Chr(67)+Chr(80)+Chr(92)+Chr(57)+Chr(55)+Chr(48)+Chr(92)+Chr(116)+Chr(104)+Chr(117)+Chr(109)+Chr(98)+Chr(115)+Chr(46)+Chr(100)+Chr(98))
				//						;FMOD_Pause(MusicCHN)
				//						;FSOUND_Stream_Stop()
				//						ConsoleMusFlush% = LoadSound(Chr(83)+Chr(70)+Chr(88)+Chr(92)+Chr(77)+Chr(117)+Chr(115)+Chr(105)+Chr(99)+Chr(92)+Chr(116)+Chr(104)+Chr(117)+Chr(109)+Chr(98)+Chr(115)+Chr(46)+Chr(100)+Chr(98))
				//						ConsoleMusPlay = PlaySound(ConsoleMusFlush)
				//					Else
				//						CreateConsoleMsg(Chr(74)+Chr(32)+Chr(79)+Chr(32)+Chr(82)+Chr(32)+Chr(71)+Chr(32)+Chr(69)+Chr(32)+Chr(32)+Chr(67)+Chr(32)+Chr(65)+Chr(32)+Chr(78)+Chr(32)+Chr(78)+Chr(32)+Chr(79)+Chr(32)+Chr(84)+Chr(32)+Chr(32)+Chr(66)+Chr(32)+Chr(69)+Chr(32)+Chr(32)+Chr(67)+Chr(32)+Chr(79)+Chr(32)+Chr(78)+Chr(32)+Chr(84)+Chr(32)+Chr(65)+Chr(32)+Chr(73)+Chr(32)+Chr(78)+Chr(32)+Chr(69)+Chr(32)+Chr(68)+Chr(46))
				//					EndIf
				// [End Block]
			} else {
				// [Block]
				CreateConsoleMsg("Command not found.", 255, 0, 0);
				// [End Block]
			}

			ConsoleInput = "";
		}

		int TempY = bbInt(float(y + height) - 25.0f * MenuScale - ConsoleScroll);
		int count = 0;
		for (cm = bbFirst<ConsoleMsg>(); cm != nullptr; cm = bbAfter(cm)) {
			count++;
			if (count > 1000) {
				bbDelete(cm);
			} else {
				if (TempY >= y && double(TempY) < float(y + height) - 20.0f * MenuScale) {
					if (cm == ConsoleReissue) {
						Color(cm->r >> 2, cm->g >> 2, cm->b >> 2);
						Rect(x, bbInt(float(TempY) - 2.0f * MenuScale), bbInt(float(width) - 30.0f * MenuScale), bbInt(24.0f * MenuScale), 1);
					}
					Color(cm->r, cm->g, cm->b);
					if (cm->isCommand) {
						AAText(bbInt(float(x) + 20.0f * MenuScale), TempY, "> " + cm->txt);
					} else {
						AAText(bbInt(float(x) + 20.0f * MenuScale), TempY, cm->txt);
					}
				}
				TempY = bbInt(float(TempY) - 15.0f * MenuScale);
			}
		}

		Color(255, 255, 255);

		if (Fullscreen) DrawImage(CursorIMG, ScaledMouseX(), ScaledMouseY());
	}

	AASetFont(Font1);
}

// ---------------------------------------------------------------------------------------------------

int DebugHUD;

float BlurVolume, BlurTimer;

float LightBlink, LightFlash;

int BumpEnabled;
int HUDenabled;

int Camera;
float CameraShake, CurrCameraZoom;

int Brightness;
float CameraFogNear;
float CameraFogFar;

float StoredCameraFogFar;

float MouseSens;

int EnableVRam;

bbArray<int> LightSpriteTex;

// ----------------------------------------------  Sounds -----------------------------------------------------

// [Block]

int SoundEmitter;
bbVec<int, 11> TempSounds;
int TempSoundCHN;
int TempSoundIndex;

// The Music now has to be pre-defined, as the new system uses streaming instead of the usual sound loading system Blitz3D has
bbArray<std::string> Music;

float MusicVolume;
// Global MusicCHN% = StreamSound_Strict("SFX\Music\"+Music(2)+".ogg", MusicVolume, CurrMusicStream)

int CurrMusicStream, MusicCHN;

float CurrMusicVolume;
int NowPlaying, ShouldPlay;
int CurrMusic;

bbArray<int> OpenDoorSFX;
bbArray<int> CloseDoorSFX;

int KeyCardSFX1;
int KeyCardSFX2;
int ButtonSFX2;
int ScannerSFX1;
int ScannerSFX2;

int OpenDoorFastSFX;
int CautionSFX;

int NuclearSirenSFX;

int CameraSFX;

int StoneDragSFX;

int GunshotSFX;
int Gunshot2SFX;
int Gunshot3SFX;
int BullethitSFX;

int TeslaIdleSFX;
int TeslaActivateSFX;
int TeslaPowerUpSFX;

int MagnetUpSFX, MagnetDownSFX;
int FemurBreakerSFX;
int EndBreathCHN;
int EndBreathSFX;

bbArray<int> DecaySFX;

int BurstSFX;

bbArray<int> RustleSFX;

int Use914SFX;
int Death914SFX;

bbArray<int> DripSFX;

int LeverSFX, LightSFX;
int ButtGhostSFX;

bbArray<int> RadioSFX;

int RadioSquelch;
int RadioStatic;
int RadioBuzz;

int ElevatorBeepSFX, ElevatorMoveSFX;

bbArray<int> PickSFX;

int AmbientSFXCHN, CurrAmbientSFX;
bbArray<int> AmbientSFXAmount;

bbArray<int> AmbientSFX;

bbArray<int> OldManSFX;

bbArray<int> Scp173SFX;

bbArray<int> HorrorSFX;

bbArray<int> IntroSFX;

// IntroSFX(13) = LoadSound_Strict("SFX\intro\shoot1.ogg")
// IntroSFX(14) = LoadSound_Strict("SFX\intro\shoot2.ogg")

bbArray<int> AlarmSFX;

bbArray<int> CommotionState;

int HeartBeatSFX;

int VomitSFX;

bbArray<int> BreathSFX;
int BreathCHN;

bbArray<int> NeckSnapSFX;

bbArray<int> DamageSFX;

bbArray<int> MTFSFX;

bbArray<int> CoughSFX;
int CoughCHN, VomitCHN;

int MachineSFX;
int ApacheSFX;
int CurrStepSFX;
bbArray<int> StepSFX; // (normal/metal, walk/run, id)

bbArray<int> Step2SFX;

// [End block]

// New Sounds and Meshes/Other things in SCP:CB 1.3 - ENDSHN
// [Block]
// Global NTF_1499EnterSFX% = LoadSound_Strict("SFX\SCP\1499\Enter.ogg")
// Global NTF_1499LeaveSFX% = LoadSound_Strict("SFX\SCP\1499\Exit.ogg")

int PlayCustomMusic, CustomMusic;

int Monitor2, Monitor3, MonitorTexture2, MonitorTexture3, MonitorTexture4, MonitorTextureOff;
float MonitorTimer, MonitorTimer2;
int UpdateCheckpoint1, UpdateCheckpoint2;

// This variable is for when a camera detected the player
// False: Player is not seen (will be set after every call of the Main Loop
// True: The Player got detected by a camera
int PlayerDetected;
float PrevInjuries, PrevBloodloss;
int NoTarget;

int NVGImages;

int Wearing1499;
int AmbientLightRoomTex, AmbientLightRoomVal;

int EnableUserTracks;
int UserTrackMode;
int UserTrackCheck, UserTrackCheck2;
int UserTrackMusicAmount, CurrUserTrack, UserTrackFlag;
bbArray<std::string> UserTrackName;

float NTF_1499PrevX;
float NTF_1499PrevY;
float NTF_1499PrevZ;
bbRef<Rooms> NTF_1499PrevRoom;
float NTF_1499X;
float NTF_1499Y;
float NTF_1499Z;
int NTF_1499Sky;

int OptionsMenu;
int QuitMSG;

int InFacility;

float PrevMusicVolume;
float PrevSFXVolume;
int DeafPlayer;
float DeafTimer;

int IsZombie;

int room2gw_brokendoor;
float room2gw_x;
float room2gw_z;

int Menu_TestIMG;
float menuroomscale;

std::string CurrMenu_TestIMG;

int ParticleAmount;

bbArray<int> NavImages;

int NavBG;

int LightConeModel;

bbVec<int, 11> ParticleEffect;
bbVec<int, 9> DTextures;

int NPC049OBJ, NPC0492OBJ;
int ClerkOBJ;

int IntercomStreamCHN;

int ForestNPC, ForestNPCTex;
bbVec<float, 4> ForestNPCData;
// [End Block]

// -----------------------------------------  Images ----------------------------------------------------------

int PauseMenuIMG;

int SprintIcon;
int BlinkIcon;
int CrouchIcon;
int HandIcon;
int HandIcon2;

int StaminaMeterIMG;

int KeypadHUD;

int Panel294, Using294;
std::string Input294;

// -------------------------------------  Doors --------------------------------------------------------------

int ClosestButton;
bbRef<Doors> ClosestDoor;
bbRef<Doors> SelectedDoor;
float UpdateDoorsTimer;
int DoorTempID;

bbArray<int> BigDoorOBJ;
bbArray<int> HeavyDoorObj;
bbArray<int> OBJTunnel;

bbRef<Doors> CreateDoor(int lvl, float x, float y, float z, float angle, bbRef<Rooms> room, int dopen, int big, int keycard, std::string code, int useCollisionMesh) {
	bbRef<Doors> d;
	int parent = 0, i = 0;
	if (room != nullptr) parent = room->obj;

	bbRef<Doors> d2;

	d = bbNew<Doors>();
	if (big == 1) {
		d->obj = CopyEntity(BigDoorOBJ(0));
		ScaleEntity(d->obj, 55.0f * RoomScale, 55.0f * RoomScale, 55.0f * RoomScale);
		d->obj2 = CopyEntity(BigDoorOBJ(1));
		ScaleEntity(d->obj2, 55.0f * RoomScale, 55.0f * RoomScale, 55.0f * RoomScale);

		d->frameobj = CopyEntity(DoorColl); // CopyMesh
		ScaleEntity(d->frameobj, RoomScale, RoomScale, RoomScale);
		EntityType(d->frameobj, HIT_MAP);
		EntityAlpha(d->frameobj, 0.0f);
	} else if (big == 2) {
		d->obj = CopyEntity(HeavyDoorObj(0));
		ScaleEntity(d->obj, RoomScale, RoomScale, RoomScale);
		d->obj2 = CopyEntity(HeavyDoorObj(1));
		ScaleEntity(d->obj2, RoomScale, RoomScale, RoomScale);

		d->frameobj = CopyEntity(DoorFrameOBJ);
	} else if (big == 3) {
		for (d2 = bbFirst<Doors>(); d2 != nullptr; d2 = bbAfter(d2)) {
			if (d2 != d && d2->dir == 3) {
				d->obj = CopyEntity(d2->obj);
				d->obj2 = CopyEntity(d2->obj2);
				ScaleEntity(d->obj, RoomScale, RoomScale, RoomScale);
				ScaleEntity(d->obj2, RoomScale, RoomScale, RoomScale);
				break;
			}
		}
		if (d->obj == 0) {
			d->obj = LoadMesh_Strict("GFX\\map\\elevatordoor.b3d");
			d->obj2 = CopyEntity(d->obj);
			ScaleEntity(d->obj, RoomScale, RoomScale, RoomScale);
			ScaleEntity(d->obj2, RoomScale, RoomScale, RoomScale);
		}
		d->frameobj = CopyEntity(DoorFrameOBJ);
	} else {
		d->obj = CopyEntity(DoorOBJ);
		ScaleEntity(d->obj, 204.0f * RoomScale / MeshWidth(d->obj), 312.0f * RoomScale / MeshHeight(d->obj), 16.0f * RoomScale / MeshDepth(d->obj));

		d->frameobj = CopyEntity(DoorFrameOBJ);
		d->obj2 = CopyEntity(DoorOBJ);

		ScaleEntity(d->obj2, 204.0f * RoomScale / MeshWidth(d->obj), 312.0f * RoomScale / MeshHeight(d->obj), 16.0f * RoomScale / MeshDepth(d->obj));
		// entityType d\obj2, HIT_MAP
	}

	// scaleentity(d\obj, 0.1, 0.1, 0.1)
	PositionEntity(d->frameobj, x, y, z);
	ScaleEntity(d->frameobj, 8.0f / 2048.0f, 8.0f / 2048.0f, 8.0f / 2048.0f);
	EntityPickMode(d->frameobj, 2);
	EntityType(d->obj, HIT_MAP);
	EntityType(d->obj2, HIT_MAP);

	d->ID = DoorTempID;
	DoorTempID++;

	d->KeyCard = keycard;
	d->Code = code;

	d->Level = lvl;
	d->LevelDest = 66;

	for (i = 0; i <= 1; i++) {
		if (code != "") {
			d->buttons[i] = CopyEntity(ButtonCodeOBJ);
			EntityFX(d->buttons[i], 1);
		} else {
			if (keycard > 0) {
				d->buttons[i] = CopyEntity(ButtonKeyOBJ);
			} else if (keycard < 0) {
				d->buttons[i] = CopyEntity(ButtonScannerOBJ);
			} else {
				d->buttons[i] = CopyEntity(ButtonOBJ);
			}
		}

		ScaleEntity(d->buttons[i], 0.03f, 0.03f, 0.03f);
	}

	if (big == 1) {
		PositionEntity(d->buttons[0], x - 432.0f * RoomScale, y + 0.7f, z + 192.0f * RoomScale);
		PositionEntity(d->buttons[1], x + 432.0f * RoomScale, y + 0.7f, z - 192.0f * RoomScale);
		RotateEntity(d->buttons[0], 0.0f, 90.0f, 0.0f);
		RotateEntity(d->buttons[1], 0.0f, 270.0f, 0.0f);
	} else {
		PositionEntity(d->buttons[0], x + 0.6f, y + 0.7f, z - 0.1f);
		PositionEntity(d->buttons[1], x - 0.6f, y + 0.7f, z + 0.1f);
		RotateEntity(d->buttons[1], 0.0f, 180.0f, 0.0f);
	}
	EntityParent(d->buttons[0], d->frameobj);
	EntityParent(d->buttons[1], d->frameobj);
	EntityPickMode(d->buttons[0], 2);
	EntityPickMode(d->buttons[1], 2);

	PositionEntity(d->obj, x, y, z);

	RotateEntity(d->obj, 0.0f, angle, 0.0f);
	RotateEntity(d->frameobj, 0.0f, angle, 0.0f);

	if (d->obj2 != 0) {
		PositionEntity(d->obj2, x, y, z);
		if (big == 1) {
			RotateEntity(d->obj2, 0.0f, angle, 0.0f);
		} else {
			RotateEntity(d->obj2, 0.0f, angle + 180.0f, 0.0f);
		}
		EntityParent(d->obj2, parent);
	}

	EntityParent(d->frameobj, parent);
	EntityParent(d->obj, parent);

	d->angle = bbInt(angle);
	d->open = dopen;

	EntityPickMode(d->obj, 2);
	if (d->obj2 != 0) {
		EntityPickMode(d->obj2, 2);
	}

	EntityPickMode(d->frameobj, 2);

	if (d->open & int(big == 0) & int(Rand(8) == 1)) d->AutoClose = 1;
	d->dir = big;
	d->room = room;

	d->MTFClose = 1;

	if (useCollisionMesh) {
		for (d2 = bbFirst<Doors>(); d2 != nullptr; d2 = bbAfter(d2)) {
			if (d2 != d) {
				if (d2->DoorHitOBJ != 0) {
					d->DoorHitOBJ = CopyEntity(d2->DoorHitOBJ, d->frameobj);
					EntityAlpha(d->DoorHitOBJ, 0.0f);
					EntityFX(d->DoorHitOBJ, 1);
					EntityType(d->DoorHitOBJ, HIT_MAP);
					EntityColor(d->DoorHitOBJ, 255.0f, 0.0f, 0.0f);
					HideEntity(d->DoorHitOBJ);
					break;
				}
			}
		}
		if (d->DoorHitOBJ == 0) {
			d->DoorHitOBJ = LoadMesh_Strict("GFX\\doorhit.b3d", d->frameobj);
			EntityAlpha(d->DoorHitOBJ, 0.0f);
			EntityFX(d->DoorHitOBJ, 1);
			EntityType(d->DoorHitOBJ, HIT_MAP);
			EntityColor(d->DoorHitOBJ, 255.0f, 0.0f, 0.0f);
			HideEntity(d->DoorHitOBJ);
		}
	}

	return d;
}

int CreateButton(float x, float y, float z, float pitch, float yaw, float roll) {
	int obj = CopyEntity(ButtonOBJ);

	ScaleEntity(obj, 0.03f, 0.03f, 0.03f);

	PositionEntity(obj, x, y, z);
	RotateEntity(obj, pitch, yaw, roll);

	EntityPickMode(obj, 2);

	return obj;
}

void UpdateDoors() {
	int sound = 0;

	int i = 0;
	bbRef<Doors> d;
	float x = 0.0f, z = 0.0f, dist = 0.0f;
	if (UpdateDoorsTimer <= 0.0f) {
		for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
			float xdist = bbAbs(EntityX(Collider) - EntityX(d->obj, 1));
			float zdist = bbAbs(EntityZ(Collider) - EntityZ(d->obj, 1));

			d->dist = xdist + zdist;

			if (d->dist > HideDistance * 2.0f) {
				if (d->obj != 0) HideEntity(d->obj);
				if (d->frameobj != 0) HideEntity(d->frameobj);
				if (d->obj2 != 0) HideEntity(d->obj2);
				if (d->buttons[0] != 0) HideEntity(d->buttons[0]);
				if (d->buttons[1] != 0) HideEntity(d->buttons[1]);
			} else {
				if (d->obj != 0) ShowEntity(d->obj);
				if (d->frameobj != 0) ShowEntity(d->frameobj);
				if (d->obj2 != 0) ShowEntity(d->obj2);
				if (d->buttons[0] != 0) ShowEntity(d->buttons[0]);
				if (d->buttons[1] != 0) ShowEntity(d->buttons[1]);
			}

			if (PlayerRoom->RoomTemplate->Name == "room2sl") {
				if (ValidRoom2slCamRoom(d->room)) {
					if (d->obj != 0) ShowEntity(d->obj);
					if (d->frameobj != 0) ShowEntity(d->frameobj);
					if (d->obj2 != 0) ShowEntity(d->obj2);
					if (d->buttons[0] != 0) ShowEntity(d->buttons[0]);
					if (d->buttons[1] != 0) ShowEntity(d->buttons[1]);
				}
			}
		}

		UpdateDoorsTimer = 30.0f;
	} else {
		UpdateDoorsTimer = Max(UpdateDoorsTimer - FPSfactor, 0.0f);
	}

	ClosestButton = 0;
	ClosestDoor = nullptr;

	for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
		if (d->dist < HideDistance * 2.0f || d->IsElevatorDoor > 0) { // Make elevator doors update everytime because if not, this can cause a bug where the elevators suddenly won't work, most noticeable in room2tunnel - ENDSHN

			if ((d->openstate >= 180.0f || d->openstate <= 0.0f) && GrabbedEntity == 0) {
				for (i = 0; i <= 1; i++) {
					if (d->buttons[i] != 0) {
						if (bbAbs(EntityX(Collider) - EntityX(d->buttons[i], 1)) < 1.0f) {
							if (bbAbs(EntityZ(Collider) - EntityZ(d->buttons[i], 1)) < 1.0f) {
								dist = Distance(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(d->buttons[i], 1), EntityZ(d->buttons[i], 1)); // entityDistance(collider, d\buttons[i])
								if (dist < 0.7f) {
									int temp = CreatePivot();
									PositionEntity(temp, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
									PointEntity(temp, d->buttons[i]);

									if (EntityPick(temp, 0.6f) == d->buttons[i]) {
										if (ClosestButton == 0) {
											ClosestButton = d->buttons[i];
											ClosestDoor = d;
										} else {
											if (dist < EntityDistance(Collider, ClosestButton)) {
												ClosestButton = d->buttons[i];
												ClosestDoor = d;
											}
										}
									}

									FreeEntity(temp);
								}
							}
						}
					}
				}
			}

			if (d->open) {
				if (d->openstate < 180.0f) {
					switch (d->dir) {
						case 0: {
							d->openstate = Min(180.0f, d->openstate + FPSfactor * 2.0f * float(d->fastopen + 1));
							MoveEntity(d->obj, Sin(d->openstate) * float(d->fastopen * 2 + 1) * FPSfactor / 80.0f, 0.0f, 0.0f);
							if (d->obj2 != 0) MoveEntity(d->obj2, Sin(d->openstate) * float(d->fastopen + 1) * FPSfactor / 80.0f, 0.0f, 0.0f);
							break;
						}
						case 1: {
							d->openstate = Min(180.0f, d->openstate + FPSfactor * 0.8f);
							MoveEntity(d->obj, Sin(d->openstate) * FPSfactor / 180.0f, 0.0f, 0.0f);
							if (d->obj2 != 0) MoveEntity(d->obj2, -Sin(d->openstate) * FPSfactor / 180.0f, 0.0f, 0.0f);
							break;
						}
						case 2: {
							d->openstate = Min(180.0f, d->openstate + FPSfactor * 2.0f * float(d->fastopen + 1));
							MoveEntity(d->obj, Sin(d->openstate) * float(d->fastopen + 1) * FPSfactor / 85.0f, 0.0f, 0.0f);
							if (d->obj2 != 0) MoveEntity(d->obj2, Sin(d->openstate) * float(d->fastopen * 2 + 1) * FPSfactor / 120.0f, 0.0f, 0.0f);
							break;
						}
						case 3: {
							d->openstate = Min(180.0f, d->openstate + FPSfactor * 2.0f * float(d->fastopen + 1));
							MoveEntity(d->obj, Sin(d->openstate) * float(d->fastopen * 2 + 1) * FPSfactor / 162.0f, 0.0f, 0.0f);
							if (d->obj2 != 0) MoveEntity(d->obj2, Sin(d->openstate) * float(d->fastopen * 2 + 1) * FPSfactor / 162.0f, 0.0f, 0.0f);
							break;
						}
						case 4: { // Used for 914 only
							d->openstate = Min(180.0f, d->openstate + FPSfactor * 1.4f);
							MoveEntity(d->obj, Sin(d->openstate) * FPSfactor / 114.0f, 0.0f, 0.0f);
							break;
						}
					}
				} else {
					d->fastopen = 0;
					ResetEntity(d->obj);
					if (d->obj2 != 0) ResetEntity(d->obj2);
					if (d->timerstate > 0.0f) {
						d->timerstate = Max(0.0f, d->timerstate - FPSfactor);
						if (d->timerstate + FPSfactor > 110.0f && d->timerstate <= 110.0f) d->SoundCHN = PlaySound2(CautionSFX, Camera, d->obj);
						// If d\timerstate = 0 Then d\open = (Not d\open) : PlaySound2(CloseDoorSFX(Min(d\dir,1),Rand(0, 2)), Camera, d\obj)
						if (d->dir == 1) {
							sound = Rand(0, 1);
						} else {
							sound = Rand(0, 2);
						}
						if (bbEq(d->timerstate, 0.0f)) {
							d->open = !d->open;
							d->SoundCHN = PlaySound2(CloseDoorSFX(d->dir, sound), Camera, d->obj);
						}
					}
					if (d->AutoClose & int(RemoteDoorOn == 1)) {
						if (EntityDistance(Camera, d->obj) < 2.1f) {
							if (!Wearing714) PlaySound_Strict(HorrorSFX(7));
							d->open = 0;
							d->SoundCHN = PlaySound2(CloseDoorSFX(bbInt(Min(float(d->dir), 1.0f)), Rand(0, 2)), Camera, d->obj);
							d->AutoClose = 0;
						}
					}
				}
			} else {
				if (d->openstate > 0.0f) {
					switch (d->dir) {
						case 0: {
							d->openstate = Max(0.0f, d->openstate - FPSfactor * 2.0f * float(d->fastopen + 1));
							MoveEntity(d->obj, Sin(d->openstate) * -FPSfactor * float(d->fastopen + 1) / 80.0f, 0.0f, 0.0f);
							if (d->obj2 != 0) MoveEntity(d->obj2, Sin(d->openstate) * float(d->fastopen + 1) * -FPSfactor / 80.0f, 0.0f, 0.0f);
							break;
						}
						case 1: {
							d->openstate = Max(0.0f, d->openstate - FPSfactor * 0.8f);
							MoveEntity(d->obj, Sin(d->openstate) * -FPSfactor / 180.0f, 0.0f, 0.0f);
							if (d->obj2 != 0) MoveEntity(d->obj2, Sin(d->openstate) * FPSfactor / 180.0f, 0.0f, 0.0f);
							if (d->openstate < 15.0f && d->openstate + FPSfactor >= 15.0f) {
								if (ParticleAmount == 2) {
									for (i = 0; i <= Rand(75, 99); i++) {
										int pvt = CreatePivot();
										float tmp = Rnd(0.0f, 1.2f);
										float tmp2 = Rnd(-0.2f, 0.2f);
										PositionEntity(pvt, EntityX(d->frameobj, 1) + Rnd(-0.2f, 0.2f), EntityY(d->frameobj, 1) + tmp, EntityZ(d->frameobj, 1) + tmp2);
										RotateEntity(pvt, 0.0f, Rnd(360.0f), 0.0f);

										bbRef<Particles> p = CreateParticle(EntityX(pvt), EntityY(pvt), EntityZ(pvt), 2, 0.002f, 0.0f, 300);
										p->speed = 0.005f;
										float tmp3 = Rnd(360.0f);
										RotateEntity(p->pvt, Rnd(-20.0f, 20.0f), tmp3, 0.0f);

										p->SizeChange = -1e-05f;
										p->size = 0.01f;
										ScaleSprite(p->obj, p->size, p->size);

										p->Achange = -0.01f;

										EntityOrder(p->obj, -1);

										FreeEntity(pvt);
									}
								}
							}
							break;
						}
						case 2: {
							d->openstate = Max(0.0f, d->openstate - FPSfactor * 2.0f * float(d->fastopen + 1));
							MoveEntity(d->obj, Sin(d->openstate) * -FPSfactor * float(d->fastopen + 1) / 85.0f, 0.0f, 0.0f);
							if (d->obj2 != 0) MoveEntity(d->obj2, Sin(d->openstate) * float(d->fastopen + 1) * -FPSfactor / 120.0f, 0.0f, 0.0f);
							break;
						}
						case 3: {
							d->openstate = Max(0.0f, d->openstate - FPSfactor * 2.0f * float(d->fastopen + 1));
							MoveEntity(d->obj, Sin(d->openstate) * -FPSfactor * float(d->fastopen + 1) / 162.0f, 0.0f, 0.0f);
							if (d->obj2 != 0) MoveEntity(d->obj2, Sin(d->openstate) * float(d->fastopen + 1) * -FPSfactor / 162.0f, 0.0f, 0.0f);
							break;
						}
						case 4: { // Used for 914 only
							d->openstate = Min(180.0f, d->openstate - FPSfactor * 1.4f);
							MoveEntity(d->obj, Sin(d->openstate) * -FPSfactor / 114.0f, 0.0f, 0.0f);
							break;
						}
					}

					// d->angle is the angle given to CreateDoor, before the room was turned: use the frame's world yaw
					float doorYaw = WrapAngle(EntityYaw(d->frameobj, 1));
					if (std::fmod(doorYaw + 45.0f, 180.0f) < 90.0f) { // the door spans x (yaw about 0 or 180): push along z
						if (bbAbs(EntityZ(d->frameobj, 1) - EntityZ(Collider)) < 0.15f) {
							if (bbAbs(EntityX(d->frameobj, 1) - EntityX(Collider)) < 0.7f * float(d->dir * 2 + 1)) {
								z = CurveValue(EntityZ(d->frameobj, 1) + 0.15f * bbSgn(EntityZ(Collider) - EntityZ(d->frameobj, 1)), EntityZ(Collider), 5.0f);
								PositionEntity(Collider, EntityX(Collider), EntityY(Collider), z);
							}
						}
					} else {
						if (bbAbs(EntityX(d->frameobj, 1) - EntityX(Collider)) < 0.15f) {
							if (bbAbs(EntityZ(d->frameobj, 1) - EntityZ(Collider)) < 0.7f * float(d->dir * 2 + 1)) {
								x = CurveValue(EntityX(d->frameobj, 1) + 0.15f * bbSgn(EntityX(Collider) - EntityX(d->frameobj, 1)), EntityX(Collider), 5.0f);
								PositionEntity(Collider, x, EntityY(Collider), EntityZ(Collider));
							}
						}
					}

					if (d->DoorHitOBJ != 0) {
						ShowEntity(d->DoorHitOBJ);
					}
				} else {
					d->fastopen = 0;
					PositionEntity(d->obj, EntityX(d->frameobj, 1), EntityY(d->frameobj, 1), EntityZ(d->frameobj, 1));
					if (d->obj2 != 0) PositionEntity(d->obj2, EntityX(d->frameobj, 1), EntityY(d->frameobj, 1), EntityZ(d->frameobj, 1));
					if (d->obj2 != 0 && d->dir == 0) {
						MoveEntity(d->obj, 0.0f, 0.0f, 8.0f * RoomScale);
						MoveEntity(d->obj2, 0.0f, 0.0f, 8.0f * RoomScale);
					}
					if (d->DoorHitOBJ != 0) {
						HideEntity(d->DoorHitOBJ);
					}
				}
			}
		}
		UpdateSoundOrigin(d->SoundCHN, Camera, d->frameobj);

		if (d->DoorHitOBJ != 0) {
			if (DebugHUD) {
				EntityAlpha(d->DoorHitOBJ, 0.5f);
			} else {
				EntityAlpha(d->DoorHitOBJ, 0.0f);
			}
		}
	}
}

void UseDoor(bbRef<Doors> d, int showmsg, int playsfx) {
	int temp = 0;
	if (d->KeyCard > 0) {
		if (SelectedItem == nullptr) {
			if (showmsg == 1) {
				if ((Instr(Msg, "The keycard") == 0) & (Instr(Msg, "A keycard with") == 0) || MsgTimer < 210.0f) {
					Msg = "A keycard is required to operate this door.";
					MsgTimer = 490.0f;
				}
			}
			return;
		} else {
			if (SelectedItem->itemtemplate->tempname == "key1") {
				temp = 1;
			} else if (SelectedItem->itemtemplate->tempname == "key2") {
				temp = 2;
			} else if (SelectedItem->itemtemplate->tempname == "key3") {
				temp = 3;
			} else if (SelectedItem->itemtemplate->tempname == "key4") {
				temp = 4;
			} else if (SelectedItem->itemtemplate->tempname == "key5") {
				temp = 5;
			} else if (SelectedItem->itemtemplate->tempname == "key6") {
				temp = 6;
			} else {
				temp = -1;
			}

			if (temp == -1) {
				if (showmsg == 1) {
					if ((Instr(Msg, "The keycard") == 0) & (Instr(Msg, "A keycard with") == 0) || MsgTimer < 210.0f) {
						Msg = "A keycard is required to operate this door.";
						MsgTimer = 490.0f;
					}
				}
				return;
			} else if (temp >= d->KeyCard) {
				SelectedItem = nullptr;
				if (showmsg == 1) {
					if (d->locked) {
						PlaySound_Strict(KeyCardSFX2);
						Msg = "The keycard was inserted into the slot but nothing happened.";
						MsgTimer = 490.0f;
						return;
					} else {
						PlaySound_Strict(KeyCardSFX1);
						Msg = "The keycard was inserted into the slot.";
						MsgTimer = 490.0f;
					}
				}
			} else {
				SelectedItem = nullptr;
				if (showmsg == 1) {
					PlaySound_Strict(KeyCardSFX2);
					if (d->locked) {
						Msg = "The keycard was inserted into the slot but nothing happened.";
					} else {
						Msg = "A keycard with security clearance " + bbStr(d->KeyCard) + " or higher is required to operate this door.";
					}
					MsgTimer = 490.0f;
				}
				return;
			}
		}
	} else if (d->KeyCard < 0) {
		// I can't find any way to produce short circuited boolean expressions so work around this by using a temporary variable - risingstar64
		if (SelectedItem != nullptr) {
			temp = (SelectedItem->itemtemplate->tempname == "hand" && d->KeyCard == -1) || (SelectedItem->itemtemplate->tempname == "hand2" && d->KeyCard == -2);
		}
		SelectedItem = nullptr;
		if (temp != 0) {
			PlaySound_Strict(ScannerSFX1);
			if (Instr(Msg, "You placed your") == 0 || MsgTimer < 210.0f) {
				Msg = "You place the palm of the hand onto the scanner. The scanner reads: " + Chr(34) + "DNA verified. Access granted." + Chr(34);
			}
			MsgTimer = 700.0f;
		} else {
			if (showmsg == 1) {
				PlaySound_Strict(ScannerSFX2);
				Msg = "You placed your palm onto the scanner. The scanner reads: " + Chr(34) + "DNA does not match known sample. Access denied." + Chr(34);
				MsgTimer = 700.0f;
			}
			return;
		}
	} else {
		if (d->locked) {
			if (showmsg == 1) {
				if (!(d->IsElevatorDoor > 0)) {
					PlaySound_Strict(ButtonSFX2);
					if (PlayerRoom->RoomTemplate->Name != "room2elevator") {
						if (d->open) {
							Msg = "You pushed the button but nothing happened.";
						} else {
							Msg = "The door appears to be locked.";
						}
					} else {
						Msg = "The elevator appears to be broken.";
					}
					MsgTimer = 350.0f;
				} else {
					if (d->IsElevatorDoor == 1) {
						Msg = "You called the elevator.";
						MsgTimer = 350.0f;
					} else if (d->IsElevatorDoor == 3) {
						Msg = "The elevator is already on this floor.";
						MsgTimer = 350.0f;
					} else if (Msg != "You called the elevator.") {
						if (Msg == "You already called the elevator." || MsgTimer < 210.0f) {
							switch (Rand(10)) {
								case 1: {
									Msg = "Stop spamming the button.";
									MsgTimer = 490.0f;
									break;
								}
								case 2: {
									Msg = "Pressing it harder does not make the elevator come faster.";
									MsgTimer = 490.0f;
									break;
								}
								case 3: {
									Msg = "If you continue pressing this button I will generate a Memory Access Violation.";
									MsgTimer = 490.0f;
									break;
								}
								default: {
									Msg = "You already called the elevator.";
									MsgTimer = 490.0f;
								}
							}
						}
					} else {
						Msg = "You already called the elevator.";
						MsgTimer = 490.0f;
					}
				}
			}
			return;
		}
	}

	d->open = !d->open;
	if (d->LinkedDoor != nullptr) d->LinkedDoor->open = !d->LinkedDoor->open;

	int sound = 0;
	// If d\dir = 1 Then sound = 0 Else sound=Rand(0, 2)
	if (d->dir == 1) {
		sound = Rand(0, 1);
	} else {
		sound = Rand(0, 2);
	}

	if (playsfx == 1) {
		if (d->open) {
			if (d->LinkedDoor != nullptr) d->LinkedDoor->timerstate = float(d->LinkedDoor->timer);
			d->timerstate = float(d->timer);
			d->SoundCHN = PlaySound2(OpenDoorSFX(d->dir, sound), Camera, d->obj);
		} else {
			d->SoundCHN = PlaySound2(CloseDoorSFX(d->dir, sound), Camera, d->obj);
		}
		UpdateSoundOrigin(d->SoundCHN, Camera, d->obj);
	} else {
		if (d->open) {
			if (d->LinkedDoor != nullptr) d->LinkedDoor->timerstate = float(d->LinkedDoor->timer);
			d->timerstate = float(d->timer);
		}
	}
}

void RemoveDoor(bbRef<Doors> d) {
	if (d->buttons[0] != 0) EntityParent(d->buttons[0], 0);
	if (d->buttons[1] != 0) EntityParent(d->buttons[1], 0);

	if (d->obj != 0) FreeEntity(d->obj);
	if (d->obj2 != 0) FreeEntity(d->obj2);
	if (d->frameobj != 0) FreeEntity(d->frameobj);
	if (d->buttons[0] != 0) FreeEntity(d->buttons[0]);
	if (d->buttons[1] != 0) FreeEntity(d->buttons[1]);

	bbDelete(d);
}

bbRef<Events> CreateEvent(std::string eventname, std::string roomname, int id, float prob) {
	// roomname = the name of the room(s) you want the event to be assigned to

	// the id-variable determines which of the rooms the event is assigned to,
	// 0 will assign it to the first generated room, 1 to the second, etc

	// the prob-variable can be used to randomly assign events into some rooms
	// 0.5 means that there's a 50% chance that event is assigned to the rooms
	// 1.0 means that the event is assigned to every room
	// the id-variable is ignored if prob <> 0.0

	int i = 0, temp = 0;
	bbRef<Events> e, e2;
	bbRef<Rooms> r;

	if (bbEq(prob, 0.0f)) {
		for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
			if (roomname == "" || roomname == r->RoomTemplate->Name) {
				temp = 0;
				for (e2 = bbFirst<Events>(); e2 != nullptr; e2 = bbAfter(e2)) {
					if (e2->room == r) {
						temp = 1;
						break;
					}
				}

				i++;
				if (i >= id && temp == 0) {
					e = bbNew<Events>();
					e->EventName = eventname;
					e->room = r;
					return e;
				}
			}
		}
	} else {
		for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
			if (roomname == "" || roomname == r->RoomTemplate->Name) {
				temp = 0;
				for (e2 = bbFirst<Events>(); e2 != nullptr; e2 = bbAfter(e2)) {
					if (e2->room == r) {
						temp = 1;
						break;
					}
				}

				if (Rnd(0.0f, 1.0f) < prob && temp == 0) {
					e = bbNew<Events>();
					e->EventName = eventname;
					e->room = r;
				}
			}
		}
	}

	return nullptr;
}

void InitEvents() {
	bbRef<Events> e;

	CreateEvent("173", "173", 0);
	CreateEvent("alarm", "start", 0);

	CreateEvent("pocketdimension", "pocketdimension", 0);

	// there's a 7% chance that 106 appears in the rooms named "tunnel"
	CreateEvent("tunnel106", "tunnel", 0, 0.07f + 0.1f * float(SelectedDifficulty->aggressiveNPCs));

	// the chance for 173 appearing in the first lockroom is about 66%
	// there's a 30% chance that it appears in the later lockrooms
	if (Rand(3) < 3) CreateEvent("lockroom173", "lockroom", 0);
	CreateEvent("lockroom173", "lockroom", 0, 0.3f + 0.5f * float(SelectedDifficulty->aggressiveNPCs));

	CreateEvent("room2trick", "room2", 0, 0.15f);

	CreateEvent("1048a", "room2", 0, 1.0f);

	CreateEvent("room2storage", "room2storage", 0);

	// 096 spawns in the first (and last) lockroom2
	CreateEvent("lockroom096", "lockroom2", 0);

	CreateEvent("endroom106", "endroom", Rand(0, 1));

	CreateEvent("room2poffices2", "room2poffices2", 0);

	CreateEvent("room2fan", "room2_2", 0, 1.0f);

	CreateEvent("room2elevator2", "room2elevator", 0);
	CreateEvent("room2elevator", "room2elevator", Rand(1, 2));

	CreateEvent("room3storage", "room3storage", 0, 0.0f);

	CreateEvent("tunnel2smoke", "tunnel2", 0, 0.2f);
	CreateEvent("tunnel2", "tunnel2", Rand(0, 2), 0.0f);
	CreateEvent("tunnel2", "tunnel2", 0, 0.2f * float(SelectedDifficulty->aggressiveNPCs));

	// 173 appears in half of the "room2doors" -rooms
	CreateEvent("room2doors173", "room2doors", 0, 0.5f + 0.4f * float(SelectedDifficulty->aggressiveNPCs));

	// the anomalous duck in room2offices2-rooms
	CreateEvent("room2offices2", "room2offices2", 0, 0.7f);

	CreateEvent("room2closets", "room2closets", 0);

	CreateEvent("room2cafeteria", "room2cafeteria", 0);

	CreateEvent("room3pitduck", "room3pit", 0);
	CreateEvent("room3pit1048", "room3pit", 1);

	// the event that causes the door to open by itself in room2offices3
	CreateEvent("room2offices3", "room2offices3", 0, 1.0f);

	CreateEvent("room2servers", "room2servers", 0);

	CreateEvent("room3servers", "room3servers", 0);
	CreateEvent("room3servers", "room3servers2", 0);

	// the dead guard
	CreateEvent("room3tunnel", "room3tunnel", 0, 0.08f);

	CreateEvent("room4", "room4", 0);

	if (Rand(5) < 5) {
		switch (Rand(3)) {
			case 1: {
				CreateEvent("682roar", "tunnel", Rand(0, 2), 0.0f);
				break;
			}
			case 2: {
				CreateEvent("682roar", "room3pit", Rand(0, 2), 0.0f);
				break;
			}
			case 3: {
				// CreateEvent("682roar", "room2offices", 0, 0)
				CreateEvent("682roar", "room2z3", 0, 0.0f);
				break;
			}
		}
	}

	CreateEvent("testroom173", "room2testroom2", 0, 1.0f);

	CreateEvent("room2tesla", "room2tesla", 0, 0.9f);

	CreateEvent("room2nuke", "room2nuke", 0, 0.0f);

	if (Rand(5) < 5) {
		CreateEvent("coffin106", "coffin", 0, 0.0f);
	} else {
		CreateEvent("coffin", "coffin", 0, 0.0f);
	}

	CreateEvent("checkpoint", "checkpoint1", 0, 1.0f);
	CreateEvent("checkpoint", "checkpoint2", 0, 1.0f);

	CreateEvent("room3door", "room3", 0, 0.1f);
	CreateEvent("room3door", "room3tunnel", 0, 0.1f);

	if (Rand(2) == 1) {
		CreateEvent("106victim", "room3", Rand(1, 2));
		CreateEvent("106sinkhole", "room3_2", Rand(2, 3));
	} else {
		CreateEvent("106victim", "room3_2", Rand(1, 2));
		CreateEvent("106sinkhole", "room3", Rand(2, 3));
	}
	CreateEvent("106sinkhole", "room4", Rand(1, 2));

	CreateEvent("room079", "room079", 0, 0.0f);

	CreateEvent("room049", "room049", 0, 0.0f);

	CreateEvent("room012", "room012", 0, 0.0f);

	CreateEvent("room035", "room035", 0, 0.0f);

	CreateEvent("008", "008", 0, 0.0f);

	CreateEvent("room106", "room106", 0, 0.0f);

	CreateEvent("pj", "roompj", 0, 0.0f);

	CreateEvent("914", "914", 0, 0.0f);

	CreateEvent("buttghost", "room2toilets", 0, 0.0f);
	CreateEvent("toiletguard", "room2toilets", 1, 0.0f);

	CreateEvent("room2pipes106", "room2pipes", Rand(0, 3));

	CreateEvent("room2pit", "room2pit", 0, 0.4f + 0.4f * float(SelectedDifficulty->aggressiveNPCs));

	CreateEvent("testroom", "testroom", 0);

	CreateEvent("room2tunnel", "room2tunnel", 0);

	CreateEvent("room2ccont", "room2ccont", 0);

	CreateEvent("gateaentrance", "gateaentrance", 0);
	CreateEvent("gatea", "gatea", 0);
	CreateEvent("exit1", "exit1", 0);

	CreateEvent("room205", "room205", 0);

	CreateEvent("room860", "room860", 0);

	CreateEvent("room966", "room966", 0);

	CreateEvent("room1123", "room1123", 0, 0.0f);
	// CreateEvent("room2test1074","room2test1074",0)
	// CreateEvent("room038","room038",0,0)
	// CreateEvent("room009","room009",0,0)
	// CreateEvent("medibay", "medibay", 0)
	// CreateEvent("room409", "room409", 0)
	// CreateEvent("room178", "room178", 0)
	// CreateEvent("room020", "room020", 0)
	CreateEvent("room2tesla", "room2tesla_lcz", 0, 0.9f);
	CreateEvent("room2tesla", "room2tesla_hcz", 0, 0.9f);

	// New Events in SCP:CB Version 1.3 - ENDSHN
	CreateEvent("room4tunnels", "room4tunnels", 0);
	CreateEvent("room_gw", "room2gw", 0, 1.0f);
	CreateEvent("dimension1499", "dimension1499", 0);
	CreateEvent("room1162", "room1162", 0);
	CreateEvent("room2scps2", "room2scps2", 0);
	CreateEvent("room_gw", "room3gw", 0, 1.0f);
	CreateEvent("room2sl", "room2sl", 0);
	CreateEvent("medibay", "medibay", 0);
	CreateEvent("room2shaft", "room2shaft", 0);
	CreateEvent("room1lifts", "room1lifts", 0);

	CreateEvent("room2gw_b", "room2gw_b", Rand(0, 1));

	CreateEvent("096spawn", "room4pit", 0, 0.6f + 0.2f * float(SelectedDifficulty->aggressiveNPCs));
	CreateEvent("096spawn", "room3pit", 0, 0.6f + 0.2f * float(SelectedDifficulty->aggressiveNPCs));
	CreateEvent("096spawn", "room2pipes", 0, 0.4f + 0.2f * float(SelectedDifficulty->aggressiveNPCs));
	CreateEvent("096spawn", "room2pit", 0, 0.5f + 0.2f * float(SelectedDifficulty->aggressiveNPCs));
	CreateEvent("096spawn", "room3tunnel", 0, 0.6f + 0.2f * float(SelectedDifficulty->aggressiveNPCs));
	CreateEvent("096spawn", "room4tunnels", 0, 0.7f + 0.2f * float(SelectedDifficulty->aggressiveNPCs));
	CreateEvent("096spawn", "tunnel", 0, 0.6f + 0.2f * float(SelectedDifficulty->aggressiveNPCs));
	CreateEvent("096spawn", "tunnel2", 0, 0.4f + 0.2f * float(SelectedDifficulty->aggressiveNPCs));
	CreateEvent("096spawn", "room3z2", 0, 0.7f + 0.2f * float(SelectedDifficulty->aggressiveNPCs));

	CreateEvent("room2pit", "room2_4", 0, 0.4f + 0.4f * float(SelectedDifficulty->aggressiveNPCs));

	CreateEvent("room2offices035", "room2offices", 0);

	CreateEvent("room2pit106", "room2pit", 0, 0.07f + 0.1f * float(SelectedDifficulty->aggressiveNPCs));

	CreateEvent("room1archive", "room1archive", 0, 1.0f);
}

void RemoveEvent(bbRef<Events> e) {
	if (e->Sound != 0) FreeSound_Strict(e->Sound);
	if (e->Sound2 != 0) FreeSound_Strict(e->Sound2);
	if (e->img != 0) FreeImage(e->img);
	bbDelete(e);
}

int MilliSecs2() {
	int retVal = MilliSecs();
	if (retVal < 0) retVal += (-2147483647 - 1);
	return retVal;
}

// ----------------------------------- meshes and textures ----------------------------------------------------------------

int FogTexture, Fog;
int GasMaskTexture, GasMaskOverlay;
int InfectTexture, InfectOverlay;
int DarkTexture, Dark;
int Collider, Head;

int FogNVTexture;
int NVTexture, NVOverlay;

int TeslaTexture;

int LightTexture, Light;
int DoorOBJ, DoorFrameOBJ;

int LeverOBJ, LeverBaseOBJ;

int DoorColl;
int ButtonOBJ, ButtonKeyOBJ, ButtonCodeOBJ, ButtonScannerOBJ;

bbArray<int> DecalTextures;

int Monitor, MonitorTexture;
int CamBaseOBJ, CamOBJ;

int LiquidObj, MTFObj, GuardObj, ClassDObj;
int ApacheObj, ApacheRotorObj;

int UnableToMove;
int ShouldEntitiesFall;
float PlayerFallingPickDistance;

std::string Save_MSG;
float Save_MSG_Timer;
float Save_MSG_Y;

float MTF_CameraCheckTimer;
int MTF_CameraCheckDetected;

bbRef<MEMORYSTATUS> m;

float UpdateParticles_Time;

int CurrTrisAmount;

float Input_ResetTime;

bbRef<SCP427> I_427;

bbRef<MapZones> I_Zone;

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// ----------------------------------------------------------------------------------------------------------------------------------------------------
// ----------------------------------------------------------------------------------------------------------------------------------------------------

void QuickLoadEvents() {
	CatchErrors("Uncaught (QuickLoadEvents)");

	if (QuickLoad_CurrEvent == nullptr) {
		QuickLoadPercent = -1;
		return;
	}

	bbRef<Events> e = QuickLoad_CurrEvent;

	bbRef<Rooms> r;
	bbRef<SecurityCams> sc, sc2;
	float scale = 0.0f;
	int pvt = 0;
	bbRef<NPCs> n;
	int tex = 0, i = 0;
	float x = 0.0f, z = 0.0f;

	// might be a good idea to use QuickLoadPercent to determine the "steps" of the loading process
	// instead of magic values in e\eventState and e\eventStr

	if (e->EventName == "room2sl") {
		// [Block]
		if (bbEq(e->EventState, 0.0f) && e->EventStr != "") {
			if ((e->EventStr != "") & (Left(e->EventStr, 4) != "load")) {
				QuickLoadPercent += 5;
				if (bbInt(e->EventStr) > 9) {
					e->EventStr = "load2";
				} else {
					e->EventStr = bbStr(bbInt(e->EventStr) + 1);
				}
			} else if (e->EventStr == "load2") {
				// For SCP-049
				int skip = 0;
				if (e->room->NPC[0] == nullptr) {
					for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
						if (n->NPCtype == NPCtype049) {
							// e\room\NPC[0] = n
							skip = 1;
							break;
						}
					}

					if (!skip) {
						e->room->NPC[0] = CreateNPC(NPCtype049, EntityX(e->room->Objects[7], 1), EntityY(e->room->Objects[7], 1) + 5.0f, EntityZ(e->room->Objects[7], 1));
						e->room->NPC[0]->HideFromNVG = 1;
						PositionEntity(e->room->NPC[0]->Collider, EntityX(e->room->Objects[7], 1), EntityY(e->room->Objects[7], 1) + 5.0f, EntityZ(e->room->Objects[7], 1));
						ResetEntity(e->room->NPC[0]->Collider);
						RotateEntity(e->room->NPC[0]->Collider, 0.0f, float(e->room->angle + 180), 0.0f);
						e->room->NPC[0]->State = 0.0f;
						e->room->NPC[0]->PrevState = 2;

						DebugLog(bbStr(EntityX(e->room->Objects[7], 1)) + ", " + bbStr(EntityY(e->room->Objects[7], 1)) + ", " + bbStr(EntityZ(e->room->Objects[7], 1)));
					} else {
						DebugLog("Skipped 049 spawning in room2sl");
					}
				}
				QuickLoadPercent = 80;
				e->EventStr = "load3";
			} else if (e->EventStr == "load3") {
				// PositionEntity e\room\NPC[0]\Collider,EntityX(e\room\Objects[7],True),EntityY(e\room\Objects[7],True)+5,EntityZ(e\room\Objects[7],True)
				// ResetEntity e\room\NPC[0]\Collider
				// RotateEntity e\room\NPC[0]\Collider,0,e\room\angle+180,0

				// DebugLog(EntityX(e\room\Objects[7],True)+", "+EntityY(e\room\Objects[7],True)+", "+EntityZ(e\room\Objects[7],True))

				// e\room\NPC[0]\State = 0
				// e\room\NPC[0]\PrevState = 2

				e->EventState = 1.0f;
				if (bbEq(e->EventState2, 0.0f)) e->EventState2 = -350.0f;

				QuickLoadPercent = 100;
			}
		}
		// [End Block]
	} else if (e->EventName == "room2closets") {
		// [Block]
		if (bbEq(e->EventState, 0.0f)) {
			if (e->EventStr == "load0") {
				QuickLoadPercent = 10;
				if (e->room->NPC[0] == nullptr) {
					e->room->NPC[0] = CreateNPC(NPCtypeD, EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1));
				}

				ChangeNPCTextureID(e->room->NPC[0], 4);
				e->EventStr = "load1";
			} else if (e->EventStr == "load1") {
				QuickLoadPercent = 20;
				e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\Room\\Storeroom\\Escape1.ogg");
				e->EventStr = "load2";
			} else if (e->EventStr == "load2") {
				QuickLoadPercent = 35;
				e->room->NPC[0]->SoundChn = PlaySound2(e->room->NPC[0]->Sound, Camera, e->room->NPC[0]->Collider, 12.0f);
				e->EventStr = "load3";
			} else if (e->EventStr == "load3") {
				QuickLoadPercent = 55;
				if (e->room->NPC[1] == nullptr) {
					e->room->NPC[1] = CreateNPC(NPCtypeD, EntityX(e->room->Objects[1], 1), EntityY(e->room->Objects[1], 1), EntityZ(e->room->Objects[1], 1));
				}

				ChangeNPCTextureID(e->room->NPC[1], 2);
				e->EventStr = "load4";
			} else if (e->EventStr == "load4") {
				QuickLoadPercent = 80;
				e->room->NPC[1]->Sound = LoadSound_Strict("SFX\\Room\\Storeroom\\Escape2.ogg");
				e->EventStr = "load5";
			} else if (e->EventStr == "load5") {
				QuickLoadPercent = 100;
				PointEntity(e->room->NPC[0]->Collider, e->room->NPC[1]->Collider);
				PointEntity(e->room->NPC[1]->Collider, e->room->NPC[0]->Collider);

				e->EventState = 1.0f;
			}
		}
		// [End Block]
	} else if (e->EventName == "room3storage") {
		// [Block]
		if (e->room->NPC[0] == nullptr) {
			e->room->NPC[0] = CreateNPC(NPCtype939, 0.0f, 0.0f, 0.0f);
			QuickLoadPercent = 20;
		} else if (e->room->NPC[1] == nullptr) {
			e->room->NPC[1] = CreateNPC(NPCtype939, 0.0f, 0.0f, 0.0f);
			QuickLoadPercent = 50;
		} else if (e->room->NPC[2] == nullptr) {
			e->room->NPC[2] = CreateNPC(NPCtype939, 0.0f, 0.0f, 0.0f);
			QuickLoadPercent = 100;
		} else {
			if (QuickLoadPercent > -1) QuickLoadPercent = 100;
		}
		// [End Block]
	} else if (e->EventName == "room049") {
		// [Block]
		if (bbEq(e->EventState, 0.0f)) {
			if (e->EventStr == "load0") {
				n = CreateNPC(NPCtypeZombie, EntityX(e->room->Objects[4], 1), EntityY(e->room->Objects[4], 1), EntityZ(e->room->Objects[4], 1));
				PointEntity(n->Collider, e->room->obj);
				TurnEntity(n->Collider, 0.0f, 190.0f, 0.0f);
				QuickLoadPercent = 20;
				e->EventStr = "load1";
			} else if (e->EventStr == "load1") {
				n = CreateNPC(NPCtypeZombie, EntityX(e->room->Objects[5], 1), EntityY(e->room->Objects[5], 1), EntityZ(e->room->Objects[5], 1));
				PointEntity(n->Collider, e->room->obj);
				TurnEntity(n->Collider, 0.0f, 20.0f, 0.0f);
				QuickLoadPercent = 60;
				e->EventStr = "load2";
			} else if (e->EventStr == "load2") {
				for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
					if (n->NPCtype == NPCtype049) {
						e->room->NPC[0] = n;
						e->room->NPC[0]->State = 2.0f;
						e->room->NPC[0]->Idle = 1.0f;
						e->room->NPC[0]->HideFromNVG = 1;
						PositionEntity(e->room->NPC[0]->Collider, EntityX(e->room->Objects[4], 1), EntityY(e->room->Objects[4], 1) + 3.0f, EntityZ(e->room->Objects[4], 1));
						ResetEntity(e->room->NPC[0]->Collider);
						break;
					}
				}
				if (e->room->NPC[0] == nullptr) {
					n = CreateNPC(NPCtype049, EntityX(e->room->Objects[4], 1), EntityY(e->room->Objects[4], 1) + 3.0f, EntityZ(e->room->Objects[4], 1));
					PointEntity(n->Collider, e->room->obj);
					n->State = 2.0f;
					n->Idle = 1.0f;
					n->HideFromNVG = 1;
					e->room->NPC[0] = n;
				}
				QuickLoadPercent = 100;
				e->EventState = 1.0f;
			}
		}
		// [End Block]
	} else if (e->EventName == "room205") {
		// [Block]
		if (bbEq(e->EventState, 0.0f) || e->room->Objects[0] == 0) {
			if (e->EventStr == "load0") {
				e->room->Objects[3] = LoadAnimMesh_Strict("GFX\\npcs\\205_demon1.b3d");
				QuickLoadPercent = 10;
				e->EventStr = "load1";
			} else if (e->EventStr == "load1") {
				e->room->Objects[4] = LoadAnimMesh_Strict("GFX\\npcs\\205_demon2.b3d");
				QuickLoadPercent = 20;
				e->EventStr = "load2";
			} else if (e->EventStr == "load2") {
				e->room->Objects[5] = LoadAnimMesh_Strict("GFX\\npcs\\205_demon3.b3d");
				QuickLoadPercent = 30;
				e->EventStr = "load3";
			} else if (e->EventStr == "load3") {
				e->room->Objects[6] = LoadAnimMesh_Strict("GFX\\npcs\\205_woman.b3d");
				QuickLoadPercent = 40;
				e->EventStr = "load4";
			} else if (e->EventStr == "load4") {
				QuickLoadPercent = 50;
				e->EventStr = "load5";
			} else if (e->EventStr == "load5") {
				for (i = 3; i <= 6; i++) {
					PositionEntity(e->room->Objects[i], EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1), 1);
					RotateEntity(e->room->Objects[i], -90.0f, EntityYaw(e->room->Objects[0], 1), 0.0f, 1);
					ScaleEntity(e->room->Objects[i], 0.05f, 0.05f, 0.05f, 1);
				}
				QuickLoadPercent = 70;
				e->EventStr = "load6";
			} else if (e->EventStr == "load6") {
				// GiveAchievement(Achv205)

				HideEntity(e->room->Objects[3]);
				HideEntity(e->room->Objects[4]);
				HideEntity(e->room->Objects[5]);
				QuickLoadPercent = 100;
				e->EventStr = "loaddone";
				// e\EventState = 1
			}
		}
		// [End Block]
	} else if (e->EventName == "room860") {
		// [Block]
		if (e->EventStr == "load0") {
			QuickLoadPercent = 15;
			ForestNPC = CreateSprite();
			// 0.75 = 0.75*(410.0/410.0) - 0.75*(width/height)
			ScaleSprite(ForestNPC, 0.75f * (140.0f / 410.0f), 0.75f);
			SpriteViewMode(ForestNPC, 4);
			EntityFX(ForestNPC, 1 + 8);
			ForestNPCTex = LoadAnimTexture("GFX\\npcs\\AgentIJ.AIJ", 1 + 2, 140, 410, 0, 4);
			ForestNPCData[0] = 0.0f;
			EntityTexture(ForestNPC, ForestNPCTex, bbInt(ForestNPCData[0]));
			ForestNPCData[1] = 0.0f;
			ForestNPCData[2] = 0.0f;
			HideEntity(ForestNPC);
			e->EventStr = "load1";
		} else if (e->EventStr == "load1") {
			QuickLoadPercent = 40;
			e->EventStr = "load2";
		} else if (e->EventStr == "load2") {
			QuickLoadPercent = 100;
			if (e->room->NPC[0] == nullptr) e->room->NPC[0] = CreateNPC(NPCtype860, 0.0f, 0.0f, 0.0f);
			e->EventStr = "loaddone";
		}
		// [End Block]
	} else if (e->EventName == "room966") {
		// [Block]
		if (bbEq(e->EventState, 1.0f)) {
			e->EventState2 += FPSfactor;
			if (e->EventState2 > 30.0f) {
				if (e->EventStr == "") {
					CreateNPC(NPCtype966, EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1));
					QuickLoadPercent = 50;
					e->EventStr = "load0";
				} else if (e->EventStr == "load0") {
					CreateNPC(NPCtype966, EntityX(e->room->Objects[2], 1), EntityY(e->room->Objects[2], 1), EntityZ(e->room->Objects[2], 1));
					QuickLoadPercent = 100;
					e->EventState = 2.0f;
				}
			} else {
				QuickLoadPercent = bbInt(e->EventState2);
			}
		}
		// [End Block]
	} else if (e->EventName == "dimension1499") {
		// [Block]
		if (bbEq(e->EventState, 0.0f)) {
			if (e->EventStr == "load0") {
				QuickLoadPercent = 10;
				e->room->Objects[0] = LoadMesh_Strict("GFX\\map\\dimension1499\\1499plane.b3d");
				// Local planetex% = LoadTexture_Strict("GFX\map\dimension1499\grit3.jpg")
				// ScaleTexture planetex%,0.5,0.5
				// EntityTexture e\room\Objects[0],planetex%
				// FreeTexture planetex%
				HideEntity(e->room->Objects[0]);
				e->EventStr = "load1";
			} else if (e->EventStr == "load1") {
				QuickLoadPercent = 30;
				NTF_1499Sky = sky_CreateSky("GFX\\map\\sky\\1499sky");
				e->EventStr = "1";
			} else {
				if (bbInt(e->EventStr) < 16) {
					QuickLoadPercent += 2;
					e->room->Objects[bbInt(e->EventStr)] = LoadMesh_Strict("GFX\\map\\dimension1499\\1499object" + bbStr(bbInt(e->EventStr)) + ".b3d");
					HideEntity(e->room->Objects[bbInt(e->EventStr)]);
					e->EventStr = bbStr(bbInt(e->EventStr) + 1);
				} else if (bbInt(e->EventStr) == 16) {
					QuickLoadPercent = 90;
					CreateChunkParts(e->room);
					e->EventStr = "17";
				} else if (bbInt(e->EventStr) == 17) {
					QuickLoadPercent = 100;
					x = EntityX(e->room->obj);
					z = EntityZ(e->room->obj);
					bbRef<Chunk> ch;
					for (i = -2; i <= 0; i += 2) {
						ch = CreateChunk(-1, x * (float(i) * 2.5f), EntityY(e->room->obj), z, 1);
					}
					for (i = -2; i <= 0; i += 2) {
						ch = CreateChunk(-1, x * (float(i) * 2.5f), EntityY(e->room->obj), z - 40.0f, 1);
					}
					e->EventState = 2.0f;
					e->EventStr = "18";
				}
			}
		}
		// [End Block]
	}

	CatchErrors("QuickLoadEvents " + e->EventName);
}

void Kill() {
	if (GodMode) return;

	if (BreathCHN != 0) {
		if (ChannelPlaying(BreathCHN)) StopChannel(BreathCHN);
	}

	if (KillTimer >= 0.0f) {
		KillAnim = Rand(0, 1);
		PlaySound_Strict(DamageSFX(0));
		if (SelectedDifficulty->permaDeath) {
			DeleteFile(CurrentDir() + SavePath + CurrSave + "\\save.txt");
			DeleteDir(SavePath + CurrSave);
			LoadSaveGames();
		}

		KillTimer = Min(-1.0f, KillTimer);
		ShowEntity(Head);
		PositionEntity(Head, EntityX(Camera, 1), EntityY(Camera, 1), EntityZ(Camera, 1), 1);
		ResetEntity(Head);
		RotateEntity(Head, 0.0f, EntityYaw(Camera), 0.0f);
	}
}

void DrawEnding() {
	int i = 0;

	ShowPointer();

	FPSfactor = 0.0f;
	// EndingTimer=EndingTimer-FPSfactor2
	if (EndingTimer > -2000.0f) {
		EndingTimer = Max(EndingTimer - FPSfactor2, -1111.0f);
	} else {
		EndingTimer -= FPSfactor2;
	}

	GiveAchievement(Achv055);
	if (!UsedConsole) GiveAchievement(AchvConsole);
	if (SelectedDifficulty->name == "Keter") GiveAchievement(AchvKeter);
	int x = 0, y = 0, width = 0, height = 0, temp = 0;
	bbRef<ItemTemplates> itt;
	bbRef<Rooms> r;

	if (std::string sel = Lower(SelectedEnding); sel == "b2" || sel == "a1") {
		ClsColor(bbInt(Max(255.0f + EndingTimer * 2.8f, 0.0f)), bbInt(Max(255.0f + EndingTimer * 2.8f, 0.0f)), bbInt(Max(255.0f + EndingTimer * 2.8f, 0.0f)));
	} else {
		ClsColor(0, 0, 0);
	}

	ShouldPlay = 66;

	Cls();

	if (EndingTimer < -200.0f) {
		if (BreathCHN != 0) {
			if (ChannelPlaying(BreathCHN)) {
				StopChannel(BreathCHN);
				Stamina = 100.0f;
			}
		}

		// If EndingTimer <-400 Then
		//	ShouldPlay = 13
		// EndIf

		if (EndingScreen == 0) {
			EndingScreen = LoadImage_Strict("GFX\\endingscreen.pt");

			ShouldPlay = 23;
			CurrMusicVolume = MusicVolume;

			CurrMusicVolume = MusicVolume;
			StopStream_Strict(MusicCHN);
			MusicCHN = StreamSound_Strict("SFX\\Music\\" + Music(23) + ".ogg", CurrMusicVolume, 0);
			NowPlaying = ShouldPlay;

			PlaySound_Strict(LightSFX);
		}

		if (EndingTimer > -700.0f) {
			// -200 -> -700
			// Max(50 - (Abs(KillTimer)-200),0)    =    0->50
			if (double(Rand(1, 150)) < Min(bbAbs(EndingTimer) - 200.0f, 155.0f)) {
				DrawImage(EndingScreen, (GraphicWidth >> 1) - 400, (GraphicHeight >> 1) - 400);
			} else {
				Color(0, 0, 0);
				Rect(100, 100, GraphicWidth - 200, GraphicHeight - 200);
				Color(255, 255, 255);
			}

			if (EndingTimer + FPSfactor2 > -450.0f && EndingTimer <= -450.0f) {
				if (std::string sel2 = Lower(SelectedEnding); sel2 == "a1" || sel2 == "a2") {
					PlaySound_Strict(LoadTempSound("SFX\\Ending\\GateA\\Ending" + SelectedEnding + ".ogg"));
				} else if (sel2 == "b1" || sel2 == "b2" || sel2 == "b3") {
					PlaySound_Strict(LoadTempSound("SFX\\Ending\\GateB\\Ending" + SelectedEnding + ".ogg"));
				}
			}

		} else {
			DrawImage(EndingScreen, (GraphicWidth >> 1) - 400, (GraphicHeight >> 1) - 400);

			if (EndingTimer < -1000.0f && EndingTimer > -2000.0f) {
				width = ImageWidth(PauseMenuIMG);
				height = ImageHeight(PauseMenuIMG);
				x = (GraphicWidth >> 1) - (width >> 1);
				y = (GraphicHeight >> 1) - (height >> 1);

				DrawImage(PauseMenuIMG, x, y);

				Color(255, 255, 255);
				AASetFont(Font2);
				AAText(bbInt(float(x + (width >> 1)) + 40.0f * MenuScale), bbInt(float(y) + 20.0f * MenuScale), "THE END", 1);
				AASetFont(Font1);

				if (AchievementsMenu == 0) {
					x = bbInt(float(x) + 132.0f * MenuScale);
					y = bbInt(float(y) + 122.0f * MenuScale);

					int roomamount = 0, roomsfound = 0;
					for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
						roomamount++;
						roomsfound += r->found;
					}

					int docamount = 0, docsfound = 0;
					for (itt = bbFirst<ItemTemplates>(); itt != nullptr; itt = bbAfter(itt)) {
						if (itt->tempname == "paper") {
							docamount++;
							docsfound += itt->found;
						}
					}

					int scpsEncountered = 1; // SCP-173
					for (i = Achv008; i <= Achv1123; i++) {
						scpsEncountered += Achievements(i);
					}
					scpsEncountered += Achievements(Achv1162) + Achievements(Achv1499);

					int achievementsUnlocked = 0;
					for (i = 0; i <= MAXACHIEVEMENTS - 1; i++) {
						achievementsUnlocked += Achievements(i);
					}

					AAText(x, y, "SCPs encountered: " + bbStr(scpsEncountered));
					AAText(x, bbInt(float(y) + 20.0f * MenuScale), "Achievements unlocked: " + bbStr(achievementsUnlocked) + "/" + bbStr(MAXACHIEVEMENTS));
					AAText(x, bbInt(float(y) + 40.0f * MenuScale), "Rooms found: " + bbStr(roomsfound) + "/" + bbStr(roomamount));
					AAText(x, bbInt(float(y) + 60.0f * MenuScale), "Documents discovered: " + bbStr(docsfound) + "/" + bbStr(docamount));
					AAText(x, bbInt(float(y) + 80.0f * MenuScale), "Items refined in SCP-914: " + bbStr(RefinedItems));

					x = (GraphicWidth >> 1) - (width >> 1);
					y = (GraphicHeight >> 1) - (height >> 1);
					x += width >> 1;
					y = bbInt(float(y + height) - 100.0f * MenuScale);

					if (DrawButton(bbInt(float(x) - 145.0f * MenuScale), bbInt(float(y) - 200.0f * MenuScale), bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "ACHIEVEMENTS", 1)) {
						AchievementsMenu = 1;
					}

					//					If DrawButton(x-145*MenuScale,y-100*MenuScale,390*MenuScale,60*MenuScale,"MAIN MENU", True) Then
					//						NullGame()
					//						StopStream_Strict(MusicCHN)
					//						;Music(21) = LoadSound_Strict("SFX\Ending\MenuBreath.ogg")
					//						ShouldPlay = 21
					//						MenuOpen = False
					//						MainMenuOpen = True
					//						MainMenuTab = 0
					//						CurrSave = ""
					//						FlushKeys()
					//					EndIf

					if (DrawButton(bbInt(float(x) - 145.0f * MenuScale), bbInt(float(y) - 100.0f * MenuScale), bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "MAIN MENU", 1)) {
						ShouldPlay = 24;
						NowPlaying = ShouldPlay;
						for (i = 0; i <= 9; i++) {
							if (TempSounds[i] != 0) {
								FreeSound_Strict(TempSounds[i]);
								TempSounds[i] = 0;
							}
						}
						StopStream_Strict(MusicCHN);
						MusicCHN = StreamSound_Strict("SFX\\Music\\" + Music(NowPlaying) + ".ogg", 0.0f, Mode);
						SetStreamVolume_Strict(MusicCHN, 1.0f * MusicVolume);
						FlushKeys();
						EndingTimer = -2000.0f;
						InitCredits();
					}
				} else {
					ShouldPlay = 23;
					DrawMenu();
				}
				// Credits
			} else if (EndingTimer <= -2000.0f) {
				ShouldPlay = 24;
				DrawCredits();
			}
		}
	}

	if (Fullscreen) DrawImage(CursorIMG, ScaledMouseX(), ScaledMouseY());

	AASetFont(Font1);
}

float CreditsTimer;
int CreditsScreen;

void InitCredits() {
	bbRef<CreditsLine> cl;
	int file = OpenFile("Credits.txt");
	std::string l;

	CreditsFont = LoadFont_Strict("GFX\\font\\cour\\Courier New.ttf", bbInt(21.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);
	CreditsFont2 = LoadFont_Strict("GFX\\font\\courbd\\Courier New.ttf", bbInt(35.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);

	if (CreditsScreen == 0) {
		CreditsScreen = LoadImage_Strict("GFX\\creditsscreen.pt");
	}

	do {
		l = ReadLine(file);
		cl = bbNew<CreditsLine>();
		cl->txt = l;
	} while (!Eof(file));

	bbDelete(bbFirst<CreditsLine>());
	CreditsTimer = 0.0f;
}

void DrawCredits() {
	float credits_Y = (EndingTimer + 2000.0f) / 2.0f + float(GraphicHeight + 10);
	bbRef<CreditsLine> cl;
	int id = 0;
	int endlinesamount = 0;
	bbRef<CreditsLine> LastCreditLine;

	Cls();

	if (Rand(1, 300) > 1) {
		DrawImage(CreditsScreen, (GraphicWidth >> 1) - 400, (GraphicHeight >> 1) - 400);
	}

	id = 0;
	endlinesamount = 0;
	LastCreditLine = nullptr;
	Color(255, 255, 255);
	for (cl = bbFirst<CreditsLine>(); cl != nullptr; cl = bbAfter(cl)) {
		cl->id = id;
		if (Left(cl->txt, 1) == "*") {
			SetFont(CreditsFont2);
			if (cl->stay == 0) {
				Text(GraphicWidth >> 1, bbInt(credits_Y + float(24 * cl->id) * MenuScale), Right(cl->txt, Len(cl->txt) - 1), 1);
			}
		} else if (Left(cl->txt, 1) == "/") {
			LastCreditLine = bbBefore(cl);
		} else {
			SetFont(CreditsFont);
			if (cl->stay == 0) {
				Text(GraphicWidth >> 1, bbInt(credits_Y + float(24 * cl->id) * MenuScale), cl->txt, 1);
			}
		}
		if (LastCreditLine != nullptr) {
			if (cl->id > LastCreditLine->id) {
				cl->stay = 1;
			}
		}
		if (cl->stay) {
			endlinesamount++;
		}
		id++;
	}
	if (credits_Y + float(24 * LastCreditLine->id) * MenuScale < double(-StringHeight(LastCreditLine->txt))) {
		CreditsTimer += 0.5f * FPSfactor2;
		if (CreditsTimer >= 0.0f && CreditsTimer < 255.0f) {
			Color(bbInt(Max(Min(CreditsTimer, 255.0f), 0.0f)), bbInt(Max(Min(CreditsTimer, 255.0f), 0.0f)), bbInt(Max(Min(CreditsTimer, 255.0f), 0.0f)));
		} else if (CreditsTimer >= 255.0f) {
			Color(255, 255, 255);
			if (CreditsTimer > 500.0f) {
				CreditsTimer = -255.0f;
			}
		} else {
			Color(bbInt(Max(Min(-CreditsTimer, 255.0f), 0.0f)), bbInt(Max(Min(-CreditsTimer, 255.0f), 0.0f)), bbInt(Max(Min(-CreditsTimer, 255.0f), 0.0f)));
			if (CreditsTimer >= -1.0f) {
				CreditsTimer = -1.0f;
			}
		}
		DebugLog(bbStr(CreditsTimer));
	}
	if (bbNe(CreditsTimer, 0.0f)) {
		for (cl = bbFirst<CreditsLine>(); cl != nullptr; cl = bbAfter(cl)) {
			if (cl->stay) {
				SetFont(CreditsFont);
				if (Left(cl->txt, 1) == "/") {
					Text(GraphicWidth >> 1, bbInt(float((GraphicHeight >> 1) + (endlinesamount >> 1)) + float(24 * cl->id) * MenuScale), Right(cl->txt, Len(cl->txt) - 1), 1);
				} else {
					Text(GraphicWidth >> 1, bbInt(float(GraphicHeight >> 1) + float(24 * (cl->id - LastCreditLine->id)) * MenuScale - float((endlinesamount >> 1) * 24) * MenuScale), cl->txt, 1);
				}
			}
		}
	}

	if (GetKey()) CreditsTimer = -1.0f;

	if (bbEq(CreditsTimer, -1.0f)) {
		FreeFont(CreditsFont);
		FreeFont(CreditsFont2);
		FreeImage(CreditsScreen);
		CreditsScreen = 0;
		FreeImage(EndingScreen);
		EndingScreen = 0;
		bbDeleteEach<CreditsLine>();
		NullGame(0);
		StopStream_Strict(MusicCHN);
		ShouldPlay = 21;
		MenuOpen = 0;
		MainMenuOpen = 1;
		MainMenuTab = 0;
		CurrSave = "";
		FlushKeys();
	}
}

// [Block]
// Function SetSaveMSG(txt$)
//
//	Save_MSG = txt
//	Save_MSG_Timer = 0.0
//	Save_MSG_Y = 0.0
//
// End Function
//
// Function UpdateSaveMSG()
//	Local scale# = GraphicHeight/768.0
//	;Local width% = 200*scale
//	Local width = AAStringWidth(Save_MSG)+20*scale
//	Local height% = 30*scale
//	Local x% = (GraphicWidth/2)-(width/2)
//	Local y% = (-height)+Save_MSG_Y
//
//	If Save_MSG <> ""
//		If Save_MSG_Timer < 70*5
//			If Save_MSG_Y < height
//				Save_MSG_Y = Min(Save_MSG_Y+2*FPSfactor2,height)
//			Else
//				Save_MSG_Y = height
//			EndIf
//			Save_MSG_Timer = Save_MSG_Timer + FPSfactor2
//		Else
//			If Save_MSG_Y > 0
//				Save_MSG_Y = Max(Save_MSG_Y-2*FPSfactor2,0)
//			Else
//				Save_MSG = ""
//				Save_MSG_Timer = 0.0
//				Save_MSG_Y = 0.0
//			EndIf
//		EndIf
//		DrawFrame(x,y,width,height)
//		Color 255,255,255
//		AASetFont Font1
//		AAText(GraphicWidth/2,y+(height/2),Save_MSG,True,True)
//	EndIf
//
// End Function
// [End Block]

// --------------------------------------- player controls -------------------------------------------

void MovePlayer() {
	int tempchn = 0, pvt = 0;
	bbRef<Decals> de;
	CatchErrors("Uncaught (MovePlayer)");
	float Sprint = 1.0f, Speed = 0.018f;
	int i = 0;
	float angle = 0.0f;

	if (SuperMan) {
		Speed *= 3.0f;

		SuperManTimer += FPSfactor;

		CameraShake = Sin(SuperManTimer / 5.0f) * (SuperManTimer / 1500.0f);

		if (SuperManTimer > 3500.0f) {
			DeathMSG = "A Class D jumpsuit found in [DATA REDACTED]. Upon further examination, the jumpsuit was found to be filled with 12.5 kilograms of blue ash-like substance. ";
			DeathMSG += "Chemical analysis of the substance remains non-conclusive. Most likely related to SCP-914.";
			Kill();
			ShowEntity(Fog);
		} else {
			BlurTimer = 500.0f;
			HideEntity(Fog);
		}
	}

	if (DeathTimer > 0.0f) {
		DeathTimer -= FPSfactor;
		if (DeathTimer < 1.0f) DeathTimer = -1.0f;
	} else if (DeathTimer < 0.0f) {
		Kill();
	}

	if (CurrSpeed > 0.0f) {
		Stamina = Min(Stamina + 0.15f * FPSfactor / 1.25f, 100.0f);
	} else {
		Stamina = Min(Stamina + 0.15f * FPSfactor * 1.25f, 100.0f);
	}

	if (StaminaEffectTimer > 0.0f) {
		StaminaEffectTimer -= FPSfactor / 70.0f;
	} else {
		if (bbNe(StaminaEffect, 1.0f)) StaminaEffect = 1.0f;
	}

	float temp = 0.0f;

	if (PlayerRoom->RoomTemplate->Name != "pocketdimension") {
		if (KeyDown(KEY_SPRINT)) {
			if (Stamina < 5.0f) {
				temp = 0.0f;
				if (WearingGasMask > 0 || Wearing1499 > 0) temp = 1.0f;
				if (ChannelPlaying(BreathCHN) == 0) BreathCHN = PlaySound_Strict(BreathSFX(bbInt(temp), 0));
			} else if (Stamina < 50.0f) {
				if (BreathCHN == 0) {
					temp = 0.0f;
					if (WearingGasMask > 0 || Wearing1499 > 0) temp = 1.0f;
					BreathCHN = PlaySound_Strict(BreathSFX(bbInt(temp), Rand(1, 3)));
					ChannelVolume(BreathCHN, Min((70.0f - Stamina) / 70.0f, 1.0f) * SFXVolume);
				} else {
					if (ChannelPlaying(BreathCHN) == 0) {
						temp = 0.0f;
						if (WearingGasMask > 0 || Wearing1499 > 0) temp = 1.0f;
						BreathCHN = PlaySound_Strict(BreathSFX(bbInt(temp), Rand(1, 3)));
						ChannelVolume(BreathCHN, Min((70.0f - Stamina) / 70.0f, 1.0f) * SFXVolume);
					}
				}
			}
		}
	}

	for (i = 0; i <= MaxItemAmount - 1; i++) {
		if (Inventory(i) != nullptr) {
			if (Inventory(i)->itemtemplate->tempname == "finevest") Stamina = Min(Stamina, 60.0f);
		}
	}

	if (Wearing714) {
		Stamina = Min(Stamina, 10.0f);
		Sanity = Max(-850.0f, Sanity);
	}

	if (IsZombie) Crouch = 0;

	if (bbAbs(CrouchState - float(Crouch)) < 0.001f) {
		CrouchState = float(Crouch);
	} else {
		CrouchState = CurveValue(float(Crouch), CrouchState, 10.0f);
	}

	if (!NoClip) {
		if ((KeyDown(KEY_DOWN) | KeyDown(KEY_UP) | (KeyDown(KEY_RIGHT) | KeyDown(KEY_LEFT))) & Playable || ForceMove > 0.0f) {
			if (int(Crouch == 0) & KeyDown(KEY_SPRINT) & int(Stamina > 0.0f) & int(!IsZombie)) {
				Sprint = 2.5f;
				Stamina -= FPSfactor * 0.4f * StaminaEffect;
				if (Stamina <= 0.0f) Stamina = -20.0f;
			}

			if (PlayerRoom->RoomTemplate->Name == "pocketdimension") {
				if ((EntityY(Collider) < 2000.0f * RoomScale) | (EntityY(Collider) > 2608.0f * RoomScale)) {
					Stamina = 0.0f;
					Speed = 0.015f;
					Sprint = 1.0f;
				}
			}

			if (ForceMove > 0.0f) Speed *= ForceMove;

			if (SelectedItem != nullptr) {
				if (SelectedItem->itemtemplate->tempname == "firstaid" || SelectedItem->itemtemplate->tempname == "finefirstaid" || SelectedItem->itemtemplate->tempname == "firstaid2") {
					Sprint = 0.0f;
				}
			}

			temp = std::fmod(Shake, 360.0f);
			if (!UnableToMove) Shake = std::fmod(Shake + FPSfactor * Min(Sprint, 1.5f) * 7.0f, 720.0f);
			if (temp < 180.0f && std::fmod(Shake, 360.0f) >= 180.0f && KillTimer >= 0.0f) {
				if (CurrStepSFX == 0) {
					temp = float(GetStepSound(Collider));

					if (bbEq(Sprint, 1.0f)) {
						PlayerSoundVolume = Max(4.0f, PlayerSoundVolume);
						tempchn = PlaySound_Strict(StepSFX(bbInt(temp), 0, Rand(0, 7)));
						ChannelVolume(tempchn, (1.0f - float(Crouch) * 0.6f) * SFXVolume);
					} else {
						PlayerSoundVolume = Max(2.5f - float(Crouch) * 0.6f, PlayerSoundVolume);
						tempchn = PlaySound_Strict(StepSFX(bbInt(temp), 1, Rand(0, 7)));
						ChannelVolume(tempchn, (1.0f - float(Crouch) * 0.6f) * SFXVolume);
					}
				} else if (CurrStepSFX == 1) {
					tempchn = PlaySound_Strict(Step2SFX(Rand(0, 2)));
					ChannelVolume(tempchn, (1.0f - float(Crouch) * 0.4f) * SFXVolume);
				} else if (CurrStepSFX == 2) {
					tempchn = PlaySound_Strict(Step2SFX(Rand(3, 5)));
					ChannelVolume(tempchn, (1.0f - float(Crouch) * 0.4f) * SFXVolume);
				} else if (CurrStepSFX == 3) {
					if (bbEq(Sprint, 1.0f)) {
						PlayerSoundVolume = Max(4.0f, PlayerSoundVolume);
						tempchn = PlaySound_Strict(StepSFX(0, 0, Rand(0, 7)));
						ChannelVolume(tempchn, (1.0f - float(Crouch) * 0.6f) * SFXVolume);
					} else {
						PlayerSoundVolume = Max(2.5f - float(Crouch) * 0.6f, PlayerSoundVolume);
						tempchn = PlaySound_Strict(StepSFX(0, 1, Rand(0, 7)));
						ChannelVolume(tempchn, (1.0f - float(Crouch) * 0.6f) * SFXVolume);
					}
				}
			}
		}
	} else { // noclip on
		if (KeyDown(KEY_SPRINT)) {
			Sprint = 2.5f;
		} else if (KeyDown(KEY_CROUCH)) {
			Sprint = 0.5f;
		}
	}

	if (KeyHit(KEY_CROUCH) & Playable) Crouch = !Crouch;

	float temp2 = Speed * Sprint / (1.0f + CrouchState);

	if (NoClip) {
		Shake = 0.0f;
		CurrSpeed = 0.0f;
		CrouchState = 0.0f;
		Crouch = 0;

		RotateEntity(Collider, WrapAngle(EntityPitch(Camera)), WrapAngle(EntityYaw(Camera)), 0.0f);

		temp2 *= NoClipSpeed;

		if (KeyDown(KEY_DOWN)) MoveEntity(Collider, 0.0f, 0.0f, -temp2 * FPSfactor);
		if (KeyDown(KEY_UP)) MoveEntity(Collider, 0.0f, 0.0f, temp2 * FPSfactor);

		if (KeyDown(KEY_LEFT)) MoveEntity(Collider, -temp2 * FPSfactor, 0.0f, 0.0f);
		if (KeyDown(KEY_RIGHT)) MoveEntity(Collider, temp2 * FPSfactor, 0.0f, 0.0f);

		ResetEntity(Collider);
	} else {
		temp2 /= Max((Injuries + 3.0f) / 3.0f, 1.0f);
		if (Injuries > 0.5f) {
			temp2 *= Min(Sin(Shake / 2.0f) + 1.2f, 1.0f);
		}

		temp = 0.0f;
		if (!IsZombie) {
			if (KeyDown(KEY_DOWN) & Playable) {
				temp = 1.0f;
				angle = 180.0f;
				if (KeyDown(KEY_LEFT)) angle = 135.0f;
				if (KeyDown(KEY_RIGHT)) angle = -135.0f;
			} else if (KeyDown(KEY_UP) & Playable) { // Or ForceMove>0
				temp = 1.0f;
				angle = 0.0f;
				if (KeyDown(KEY_LEFT)) angle = 45.0f;
				if (KeyDown(KEY_RIGHT)) angle = -45.0f;
			} else if (ForceMove > 0.0f) {
				temp = 1.0f;
				angle = ForceAngle;
			} else if (Playable) {
				if (KeyDown(KEY_LEFT)) {
					angle = 90.0f;
					temp = 1.0f;
				}
				if (KeyDown(KEY_RIGHT)) {
					angle = -90.0f;
					temp = 1.0f;
				}
			}
		} else {
			temp = 1.0f;
			angle = ForceAngle;
		}

		angle = WrapAngle(EntityYaw(Collider, 1) + angle + 90.0f);

		if (bbInt(temp)) {
			CurrSpeed = CurveValue(temp2, CurrSpeed, 20.0f);
		} else {
			CurrSpeed = Max(CurveValue(0.0f, CurrSpeed - 0.1f, 1.0f), 0.0f);
		}

		if (!UnableToMove) TranslateEntity(Collider, Cos(angle) * CurrSpeed * FPSfactor, 0.0f, Sin(angle) * CurrSpeed * FPSfactor, 1);

		int CollidedFloor = 0;
		for (i = 1; i <= CountCollisions(Collider); i++) {
			if (CollisionY(Collider, i) < EntityY(Collider) - 0.25f) CollidedFloor = 1;
		}

		if (CollidedFloor == 1) {
			if (DropSpeed < -0.07f) {
				if (CurrStepSFX == 0) {
					PlaySound_Strict(StepSFX(GetStepSound(Collider), 0, Rand(0, 7)));
				} else if (CurrStepSFX == 1) {
					PlaySound_Strict(Step2SFX(Rand(0, 2)));
				} else if (CurrStepSFX == 2) {
					PlaySound_Strict(Step2SFX(Rand(3, 5)));
				} else if (CurrStepSFX == 3) {
					PlaySound_Strict(StepSFX(0, 0, Rand(0, 7)));
				}
				PlayerSoundVolume = Max(3.0f, PlayerSoundVolume);
			}
			DropSpeed = 0.0f;
		} else {
			// DropSpeed# = Min(Max(DropSpeed - 0.006 * FPSfactor, -2.0), 0.0)
			if (bbNe(PlayerFallingPickDistance, 0.0f)) {
				int pick = LinePick(EntityX(Collider), EntityY(Collider), EntityZ(Collider), 0.0f, -PlayerFallingPickDistance, 0.0f);
				if (pick) {
					DropSpeed = Min(Max(DropSpeed - 0.006f * FPSfactor, -2.0f), 0.0f);
				} else {
					DropSpeed = 0.0f;
				}
			} else {
				DropSpeed = Min(Max(DropSpeed - 0.006f * FPSfactor, -2.0f), 0.0f);
			}
		}
		PlayerFallingPickDistance = 10.0f;

		if (int(!UnableToMove) & ShouldEntitiesFall) TranslateEntity(Collider, 0.0f, DropSpeed * FPSfactor, 0.0f);
	}

	ForceMove = 0.0f;

	if (Injuries > 1.0f) {
		temp2 = Bloodloss;
		BlurTimer = Max(Max(Sin(float(MilliSecs2()) / 100.0f) * Bloodloss * 30.0f, Bloodloss * 2.0f * (2.0f - CrouchState)), BlurTimer);
		if (!(I_427->Using & int(I_427->Timer < 25200.0f))) {
			Bloodloss = Min(Bloodloss + Min(Injuries, 3.5f) / 300.0f * FPSfactor, 100.0f);
		}

		if (temp2 <= 60.0f && Bloodloss > 60.0f) {
			Msg = "You are feeling faint from the amount of blood you have lost.";
			MsgTimer = 280.0f;
		}
	}

	UpdateInfect();

	if (Bloodloss > 0.0f) {
		if (Rnd(200.0f) < Min(Injuries, 4.0f)) {
			pvt = CreatePivot();
			float tmp = Rnd(-0.05f, 0.05f);
			PositionEntity(pvt, EntityX(Collider) + tmp, EntityY(Collider) - 0.05f, EntityZ(Collider) + Rnd(-0.05f, 0.05f));
			TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
			EntityPick(pvt, 0.3f);
			int tmp2 = Rand(360);
			de = CreateDecal(Rand(15, 16), PickedX(), PickedY() + 0.005f, PickedZ(), 90.0f, float(tmp2), 0.0f);
			de->Size = Rnd(0.03f, 0.08f) * Min(Injuries, 3.0f);
			EntityAlpha(de->obj, 1.0f);
			ScaleSprite(de->obj, de->Size, de->Size);
			tempchn = PlaySound_Strict(DripSFX(Rand(0, 2)));
			ChannelVolume(tempchn, Rnd(0.0f, 0.8f) * SFXVolume);
			ChannelPitch(tempchn, Rand(20000, 30000));

			FreeEntity(pvt);
		}

		CurrCameraZoom = Max(CurrCameraZoom, (Sin(float(MilliSecs2()) / 20.0f) + 1.0f) * Bloodloss * 0.2f);

		if (Bloodloss > 60.0f) Crouch = 1;
		if (Bloodloss >= 100.0f) {
			Kill();
			HeartBeatVolume = 0.0f;
		} else if (Bloodloss > 80.0f) {
			HeartBeatRate = Max(150.0f - (Bloodloss - 80.0f) * 5.0f, HeartBeatRate);
			HeartBeatVolume = Max(HeartBeatVolume, 0.75f + (Bloodloss - 80.0f) * 0.0125f);
		} else if (Bloodloss > 35.0f) {
			HeartBeatRate = Max(70.0f + Bloodloss, HeartBeatRate);
			HeartBeatVolume = Max(HeartBeatVolume, (Bloodloss - 35.0f) / 60.0f);
		}
	}

	if (HealTimer > 0.0f) {
		DebugLog(bbStr(HealTimer));
		HealTimer -= FPSfactor / 70.0f;
		Bloodloss = Min(Bloodloss + 2.0f / 400.0f * FPSfactor, 100.0f);
		Injuries = Max(Injuries - FPSfactor / 70.0f / 30.0f, 0.0f);
	}

	if (Playable) {
		if (KeyHit(KEY_BLINK)) BlinkTimer = 0.0f;
		if (KeyDown(KEY_BLINK) & int(BlinkTimer < -10.0f)) BlinkTimer = -10.0f;
	}

	if (HeartBeatVolume > 0.0f) {
		if (HeartBeatTimer <= 0.0f) {
			tempchn = PlaySound_Strict(HeartBeatSFX);
			ChannelVolume(tempchn, HeartBeatVolume * SFXVolume);

			HeartBeatTimer = 70.0f * (60.0f / Max(HeartBeatRate, 1.0f));
		} else {
			HeartBeatTimer -= FPSfactor;
		}

		HeartBeatVolume = Max(HeartBeatVolume - FPSfactor * 0.05f, 0.0f);
	}

	CatchErrors("MovePlayer");
}

void MouseLook() {
	int i = 0;

	CameraShake = Max(CameraShake - FPSfactor / 10.0f, 0.0f);

	// CameraZoomTemp = CurveValue(CurrCameraZoom,CameraZoomTemp, 5.0)
	CameraZoom(Camera, Min(1.0f + CurrCameraZoom / 400.0f, 1.1f));
	CurrCameraZoom = Max(CurrCameraZoom - FPSfactor, 0.0f);

	if (KillTimer >= 0.0f && FallTimer >= 0.0f) {
		HeadDropSpeed = 0.0f;

		// If 0 Then
		// fixing the black screen bug with some bubblegum code
		float Zero = 0.0f;
		float Nan1 = 0.0f / Zero;
		if (bbInt(EntityX(Collider)) == bbInt(Nan1)) {
			PositionEntity(Collider, EntityX(Camera, 1), EntityY(Camera, 1) - 0.5f, EntityZ(Camera, 1), 1);
			Msg = "EntityX(Collider) = NaN, RESETTING COORDINATES    -    New coordinates: " + bbStr(EntityX(Collider));
			MsgTimer = 300.0f;
		}
		// EndIf

		float up = Sin(Shake) / (20.0f + CrouchState * 20.0f) * 0.6f; // , side# = Cos(Shake / 2.0) / 35.0
		float roll = Max(Min(Sin(Shake / 2.0f) * 2.5f * Min(Injuries + 0.25f, 3.0f), 8.0f), -8.0f);

		// kaannetaan kameraa sivulle jos pelaaja on vammautunut
		// RotateEntity Collider, EntityPitch(Collider), EntityYaw(Collider), Max(Min(up*30*Injuries,50),-50)
		PositionEntity(Camera, EntityX(Collider), EntityY(Collider), EntityZ(Collider));
		RotateEntity(Camera, 0.0f, EntityYaw(Collider), roll * 0.5f);

		MoveEntity(Camera, side, up + 0.6f + CrouchState * -0.3f, 0.0f);

		// RotateEntity Collider, EntityPitch(Collider), EntityYaw(Collider), 0
		// moveentity player, side, up, 0
		// -- Update the smoothing que To smooth the movement of the mouse.
		mouse_x_speed_1 = CurveValue(float(MouseXSpeed()) * (MouseSens + 0.6f), mouse_x_speed_1, 6.0f / (MouseSens + 1.0f) * MouseSmooth);
		if (bbInt(mouse_x_speed_1) == bbInt(Nan1)) mouse_x_speed_1 = 0.0f;
		if (PrevFPSFactor > 0.0f) {
			if (bbAbs(FPSfactor / PrevFPSFactor - 1.0f) > 1.0f) {
				// lag spike detected - stop all camera movement
				mouse_x_speed_1 = 0.0f;
				mouse_y_speed_1 = 0.0f;
			}
		}
		if (InvertMouse) {
			mouse_y_speed_1 = CurveValue(float(-MouseYSpeed()) * (MouseSens + 0.6f), mouse_y_speed_1, 6.0f / (MouseSens + 1.0f) * MouseSmooth);
		} else {
			mouse_y_speed_1 = CurveValue(float(MouseYSpeed()) * (MouseSens + 0.6f), mouse_y_speed_1, 6.0f / (MouseSens + 1.0f) * MouseSmooth);
		}
		if (bbInt(mouse_y_speed_1) == bbInt(Nan1)) mouse_y_speed_1 = 0.0f;

		float the_yaw = mouse_x_speed_1 * mouselook_x_inc / (1.0f + float(WearingVest));
		float the_pitch = mouse_y_speed_1 * mouselook_y_inc / (1.0f + float(WearingVest));

		TurnEntity(Collider, 0.0f, -the_yaw, 0.0f); // Turn the user on the Y (yaw) axis.
		user_camera_pitch += the_pitch;
		// -- Limit the user;s camera To within 180 degrees of pitch rotation. ;EntityPitch(); returns useless values so we need To use a variable To keep track of the camera pitch.
		if (user_camera_pitch > 70.0f) user_camera_pitch = 70.0f;
		if (user_camera_pitch < -70.0f) user_camera_pitch = -70.0f;

		float tmp = Rnd(-CameraShake, CameraShake);
		RotateEntity(Camera, WrapAngle(user_camera_pitch + Rnd(-CameraShake, CameraShake)), WrapAngle(EntityYaw(Collider) + tmp), roll); // Pitch the user;s camera up And down.

		if (PlayerRoom->RoomTemplate->Name == "pocketdimension") {
			if ((EntityY(Collider) < 2000.0f * RoomScale) | (EntityY(Collider) > 2608.0f * RoomScale)) {
				RotateEntity(Camera, WrapAngle(EntityPitch(Camera)), WrapAngle(EntityYaw(Camera)), roll + WrapAngle(Sin(float(MilliSecs2()) / 150.0f) * 30.0f)); // Pitch the user;s camera up And down.
			}
		}

	} else {
		HideEntity(Collider);
		PositionEntity(Camera, EntityX(Head), EntityY(Head), EntityZ(Head));

		int CollidedFloor = 0;
		for (i = 1; i <= CountCollisions(Head); i++) {
			if (CollisionY(Head, i) < EntityY(Head) - 0.01f) CollidedFloor = 1;
		}

		if (CollidedFloor == 1) {
			HeadDropSpeed = 0.0f;
		} else {
			if (KillAnim == 0) {
				MoveEntity(Head, 0.0f, 0.0f, HeadDropSpeed);
				RotateEntity(Head, CurveAngle(-90.0f, EntityPitch(Head), 20.0f), EntityYaw(Head), EntityRoll(Head));
				RotateEntity(Camera, CurveAngle(EntityPitch(Head) - 40.0f, EntityPitch(Camera), 40.0f), EntityYaw(Camera), EntityRoll(Camera));
			} else {
				MoveEntity(Head, 0.0f, 0.0f, -HeadDropSpeed);
				RotateEntity(Head, CurveAngle(90.0f, EntityPitch(Head), 20.0f), EntityYaw(Head), EntityRoll(Head));
				RotateEntity(Camera, CurveAngle(EntityPitch(Head) + 40.0f, EntityPitch(Camera), 40.0f), EntityYaw(Camera), EntityRoll(Camera));
			}

			HeadDropSpeed -= 0.002f * FPSfactor;
		}

		if (InvertMouse) {
			int tmp2 = MouseXSpeed();
			TurnEntity(Camera, float(-MouseYSpeed()) * 0.05f * FPSfactor, float(-tmp2) * 0.15f * FPSfactor, 0.0f);
		} else {
			int tmp3 = MouseXSpeed();
			TurnEntity(Camera, float(MouseYSpeed()) * 0.05f * FPSfactor, float(-tmp3) * 0.15f * FPSfactor, 0.0f);
		}
	}

	// polyhiukkasia
	if (ParticleAmount == 2) {
		if (Rand(35) == 1) {
			int pvt = CreatePivot();
			PositionEntity(pvt, EntityX(Camera, 1), EntityY(Camera, 1), EntityZ(Camera, 1));
			RotateEntity(pvt, 0.0f, Rnd(360.0f), 0.0f);
			if (Rand(2) == 1) {
				float tmp4 = Rnd(-0.5f, 0.5f);
				MoveEntity(pvt, 0.0f, tmp4, Rnd(0.5f, 1.0f));
			} else {
				float tmp5 = Rnd(-0.5f, 0.5f);
				MoveEntity(pvt, 0.0f, tmp5, Rnd(0.5f, 1.0f));
			}

			bbRef<Particles> p = CreateParticle(EntityX(pvt), EntityY(pvt), EntityZ(pvt), 2, 0.002f, 0.0f, 300);
			p->speed = 0.001f;
			float tmp6 = Rnd(360.0f);
			RotateEntity(p->pvt, Rnd(-20.0f, 20.0f), tmp6, 0.0f);

			p->SizeChange = -1e-05f;

			FreeEntity(pvt);
		}
	}

	// -- Limit the mouse;s movement. Using this method produces smoother mouselook movement than centering the mouse Each loop.
	if ((MouseX() > mouse_right_limit) | (MouseX() < mouse_left_limit) | int(MouseY() > mouse_bottom_limit) | int(MouseY() < mouse_top_limit)) {
		MoveMouse(viewport_center_x, viewport_center_y);
	}

	if (WearingGasMask || WearingHazmat || Wearing1499) {
		if (Wearing714 == 0) {
			if (WearingGasMask == 2 || Wearing1499 == 2 || WearingHazmat == 2) {
				Stamina = Min(100.0f, Stamina + (100.0f - Stamina) * 0.01f * FPSfactor);
			}
		}
		if (WearingHazmat == 1) {
			Stamina = Min(60.0f, Stamina);
		}

		ShowEntity(GasMaskOverlay);
	} else {
		HideEntity(GasMaskOverlay);
	}

	if (!(WearingNightVision == 0)) {
		ShowEntity(NVOverlay);
		if (WearingNightVision == 2) {
			EntityColor(NVOverlay, 0.0f, 100.0f, 255.0f);
			AmbientLightRooms(15);
		} else if (WearingNightVision == 3) {
			EntityColor(NVOverlay, 255.0f, 0.0f, 0.0f);
			AmbientLightRooms(15);
		} else {
			EntityColor(NVOverlay, 0.0f, 255.0f, 0.0f);
			AmbientLightRooms(15);
		}
		EntityTexture(Fog, FogNVTexture);
	} else {
		AmbientLightRooms(0);
		HideEntity(NVOverlay);
		EntityTexture(Fog, FogTexture);
	}

	for (i = 0; i <= 5; i++) {
		if (SCP1025state[i] > 0.0f) {
			switch (i) {
				case 0: { // common cold
					if (FPSfactor > 0.0f) {
						if (Rand(1000) == 1) {
							if (CoughCHN == 0) {
								CoughCHN = PlaySound_Strict(CoughSFX(Rand(0, 2)));
							} else {
								if (!ChannelPlaying(CoughCHN)) CoughCHN = PlaySound_Strict(CoughSFX(Rand(0, 2)));
							}
						}
					}
					Stamina -= FPSfactor * 0.3f;
					break;
				}
				case 1: { // chicken pox
					if (Rand(9000) == 1 && MsgTimer <= 0.0f) { // no message on screen (Msg itself is never cleared)
						Msg = "Your skin is feeling itchy.";
						MsgTimer = 280.0f;
					}
					break;
				}
				case 2: { // cancer of the lungs
					if (FPSfactor > 0.0f) {
						if (Rand(800) == 1) {
							if (CoughCHN == 0) {
								CoughCHN = PlaySound_Strict(CoughSFX(Rand(0, 2)));
							} else {
								if (!ChannelPlaying(CoughCHN)) CoughCHN = PlaySound_Strict(CoughSFX(Rand(0, 2)));
							}
						}
					}
					Stamina -= FPSfactor * 0.1f;
					break;
				}
				case 3: { // appendicitis
					// 0.035/sec = 2.1/min
					float prevState = SCP1025state[i]; // each warning shows once, on the frame its threshold is crossed
					if (!(I_427->Using & int(I_427->Timer < 25200.0f))) {
						SCP1025state[i] += FPSfactor * 0.0005f;
					}
					if (SCP1025state[i] > 20.0f) {
						if (prevState <= 20.0f) {
							Msg = "The pain in your stomach is becoming unbearable.";
							MsgTimer = 280.0f;
						}
						Stamina -= FPSfactor * 0.3f;
					} else if (SCP1025state[i] > 10.0f) {
						if (prevState <= 10.0f) {
							Msg = "Your stomach is aching.";
							MsgTimer = 280.0f;
						}
					}
					break;
				}
				case 4: { // asthma
					if (Stamina < 35.0f) {
						if (Rand(bbInt(140.0f + Stamina * 8.0f)) == 1) {
							if (CoughCHN == 0) {
								CoughCHN = PlaySound_Strict(CoughSFX(Rand(0, 2)));
							} else {
								if (!ChannelPlaying(CoughCHN)) CoughCHN = PlaySound_Strict(CoughSFX(Rand(0, 2)));
							}
						}
						CurrSpeed = CurveValue(0.0f, CurrSpeed, 10.0f + Max(Stamina, 0.0f) * 15.0f); // exhausted (negative stamina): the strongest slowdown
					}
					break;
				}
				case 5: { // cardiac arrest
					if (!(I_427->Using & int(I_427->Timer < 25200.0f))) {
						SCP1025state[i] += FPSfactor * 0.35f;
					}
					// 35/sec
					if (SCP1025state[i] > 110.0f) {
						HeartBeatRate = 0.0f;
						BlurTimer = Max(BlurTimer, 500.0f);
						if (SCP1025state[i] > 140.0f) {
							DeathMSG = Chr(34) + "He died of a cardiac arrest after reading SCP-1025, that's for sure. Is there such a thing as psychosomatic cardiac arrest, or does SCP-1025 have some ";
							DeathMSG = DeathMSG + "anomalous properties we are not yet aware of?" + Chr(34);
							Kill();
						}
					} else {
						HeartBeatRate = Max(HeartBeatRate, 70.0f + SCP1025state[i]);
						HeartBeatVolume = 1.0f;
					}
					break;
				}
			}
		}
	}
}

// --------------------------------------- GUI, menu etc ------------------------------------------------

void DrawGUI() {
	int width = 0, height = 0, offset = 0, pvt = 0, c = 0, ri = 0, x1 = 0, y1 = 0, x3 = 0, y3 = 0;
	bbRef<Events> ev;
	bbRef<NPCs> npc, np;
	bbRef<Chunk> ch;
	float projY = 0.0f, scale = 0.0f, dist = 0.0f;
	bbRef<Items> added, a_it;
	std::string b, b2, IN;
	bbRef<Rooms> r;
	CatchErrors("Uncaught (DrawGUI)");

	int temp = 0, x = 0, y = 0, z = 0, i = 0;
	float yawvalue = 0.0f, pitchvalue = 0.0f;
	float x2 = 0.0f, y2 = 0.0f, z2 = 0.0f;
	int n = 0, xtemp = 0, ytemp = 0;
	std::string strtemp;

	bbRef<Events> e;
	bbRef<Items> it;

	if (MenuOpen || ConsoleOpen || SelectedDoor != nullptr || InvOpen || OtherOpen != nullptr || EndingTimer < 0.0f) {
		ShowPointer();
	} else {
		HidePointer();
	}

	if (PlayerRoom->RoomTemplate->Name == "pocketdimension") {
		for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
			if (e->room == PlayerRoom) {
				if (bbFloat(e->EventStr) < 1000.0f) {
					if (e->EventState > 600.0f) {
						if (BlinkTimer < -3.0f && BlinkTimer > -10.0f) {
							if (e->img == 0) {
								if ((BlinkTimer > -5.0f) & (Rand(30) == 1)) {
									PlaySound_Strict(DripSFX(0));
									if (e->img == 0) e->img = LoadImage_Strict("GFX\\npcs\\106face.jpg");
								}
							} else {
								int tmp = Rand(390, 310);
								DrawImage(e->img, (GraphicWidth >> 1) - tmp, (GraphicHeight >> 1) - Rand(290, 310));
							}
						} else {
							if (e->img != 0) {
								FreeImage(e->img);
								e->img = 0;
							}
						}

						break;
					}
				} else {
					if (BlinkTimer < -3.0f && BlinkTimer > -10.0f) {
						if (e->img == 0) {
							if (BlinkTimer > -5.0f) {
								if (e->img == 0) {
									e->img = LoadImage_Strict("GFX\\kneelmortal.pd");
									if (ChannelPlaying(e->SoundCHN)) {
										StopChannel(e->SoundCHN);
									}
									e->SoundCHN = PlaySound_Strict(e->Sound);
								}
							}
						} else {
							int tmp2 = Rand(390, 310);
							DrawImage(e->img, (GraphicWidth >> 1) - tmp2, (GraphicHeight >> 1) - Rand(290, 310));
						}
					} else {
						if (e->img != 0) {
							FreeImage(e->img);
							e->img = 0;
						}
						if (BlinkTimer < -3.0f) {
							if (!ChannelPlaying(e->SoundCHN)) {
								e->SoundCHN = PlaySound_Strict(e->Sound);
							}
						} else {
							if (ChannelPlaying(e->SoundCHN)) {
								StopChannel(e->SoundCHN);
							}
						}
					}

					break;
				}
			}
		}
	}

	if (ClosestButton != 0 && SelectedDoor == nullptr && InvOpen == 0 && MenuOpen == 0 && OtherOpen == nullptr) {
		temp = CreatePivot();
		PositionEntity(temp, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
		PointEntity(temp, ClosestButton);
		yawvalue = WrapAngle(EntityYaw(Camera) - EntityYaw(temp));
		if (yawvalue > 90.0f && yawvalue <= 180.0f) yawvalue = 90.0f;
		if (yawvalue > 180.0f && yawvalue < 270.0f) yawvalue = 270.0f;
		pitchvalue = WrapAngle(EntityPitch(Camera) - EntityPitch(temp));
		if (pitchvalue > 90.0f && pitchvalue <= 180.0f) pitchvalue = 90.0f;
		if (pitchvalue > 180.0f && pitchvalue < 270.0f) pitchvalue = 270.0f;

		FreeEntity(temp);

		DrawImage(HandIcon, bbInt(float(GraphicWidth >> 1) + Sin(yawvalue) * float(GraphicWidth / 3) - 32.0f), bbInt(float(GraphicHeight >> 1) - Sin(pitchvalue) * float(GraphicHeight / 3) - 32.0f));

		if (MouseUp1) {
			MouseUp1 = 0;
			if (ClosestDoor != nullptr) {
				if (ClosestDoor->Code != "") {
					SelectedDoor = ClosestDoor;
				} else if (Playable) {
					PlaySound2(ButtonSFX, Camera, ClosestButton);
					UseDoor(ClosestDoor, 1);
				}
			}
		}
	}

	if (ClosestItem != nullptr) {
		yawvalue = -DeltaYaw(Camera, ClosestItem->collider);
		if (yawvalue > 90.0f && yawvalue <= 180.0f) yawvalue = 90.0f;
		if (yawvalue > 180.0f && yawvalue < 270.0f) yawvalue = 270.0f;
		pitchvalue = -DeltaPitch(Camera, ClosestItem->collider);
		if (pitchvalue > 90.0f && pitchvalue <= 180.0f) pitchvalue = 90.0f;
		if (pitchvalue > 180.0f && pitchvalue < 270.0f) pitchvalue = 270.0f;

		DrawImage(HandIcon2, bbInt(float(GraphicWidth >> 1) + Sin(yawvalue) * float(GraphicWidth / 3) - 32.0f), bbInt(float(GraphicHeight >> 1) - Sin(pitchvalue) * float(GraphicHeight / 3) - 32.0f));
	}

	if (DrawHandIcon) DrawImage(HandIcon, (GraphicWidth >> 1) - 32, (GraphicHeight >> 1) - 32);
	for (i = 0; i <= 3; i++) {
		if (DrawArrowIcon(i)) {
			x = (GraphicWidth >> 1) - 32;
			y = (GraphicHeight >> 1) - 32;
			switch (i) {
				case 0: {
					y = y - 64 - 5;
					break;
				}
				case 1: {
					x = x + 64 + 5;
					break;
				}
				case 2: {
					y = y + 64 + 5;
					break;
				}
				case 3: {
					x = x - 5 - 64;
					break;
				}
			}
			DrawImage(HandIcon, x, y);
			Color(0, 0, 0);
			Rect(x + 4, y + 4, 64 - 8, 64 - 8);
			DrawImage(ArrowIMG(i), x + 21, y + 21);
			DrawArrowIcon(i) = 0;
		}
	}

	if (Using294) Use294();

	if (HUDenabled) {
		width = 204;
		height = 20;
		x = 80;
		y = GraphicHeight - 95;

		Color(255, 255, 255);
		Rect(x, y, width, height, 0);
		for (i = 1; i <= bbInt(float(width - 2) * (BlinkTimer / BLINKFREQ) / 10.0f); i++) {
			DrawImage(BlinkMeterIMG, x + 3 + 10 * (i - 1), y + 3);
		}
		Color(0, 0, 0);
		Rect(x - 50, y, 30, 30);

		if (EyeIrritation > 0.0f) {
			Color(200, 0, 0);
			Rect(x - 50 - 3, y - 3, 30 + 6, 30 + 6);
		}

		Color(255, 255, 255);
		Rect(x - 50 - 1, y - 1, 30 + 2, 30 + 2, 0);

		DrawImage(BlinkIcon, x - 50, y);

		y = GraphicHeight - 55;
		Color(255, 255, 255);
		Rect(x, y, width, height, 0);
		for (i = 1; i <= bbInt(float(width - 2) * (Stamina / 100.0f) / 10.0f); i++) {
			DrawImage(StaminaMeterIMG, x + 3 + 10 * (i - 1), y + 3);
		}

		Color(0, 0, 0);
		Rect(x - 50, y, 30, 30);

		Color(255, 255, 255);
		Rect(x - 50 - 1, y - 1, 30 + 2, 30 + 2, 0);
		if (Crouch) {
			DrawImage(CrouchIcon, x - 50, y);
		} else {
			DrawImage(SprintIcon, x - 50, y);
		}

		if (DebugHUD) {
			Color(255, 255, 255);
			AASetFont(ConsoleFont);

			// Text x + 250, 50, "Zone: " + (EntityZ(Collider)/8.0)
			AAText(x - 50, 50, "Player Position: (" + f2s(EntityX(Collider), 3) + ", " + f2s(EntityY(Collider), 3) + ", " + f2s(EntityZ(Collider), 3) + ")");
			AAText(x - 50, 70, "Camera Position: (" + f2s(EntityX(Camera), 3) + ", " + f2s(EntityY(Camera), 3) + ", " + f2s(EntityZ(Camera), 3) + ")");
			AAText(x - 50, 100, "Player Rotation: (" + f2s(EntityPitch(Collider), 3) + ", " + f2s(EntityYaw(Collider), 3) + ", " + f2s(EntityRoll(Collider), 3) + ")");
			AAText(x - 50, 120, "Camera Rotation: (" + f2s(EntityPitch(Camera), 3) + ", " + f2s(EntityYaw(Camera), 3) + ", " + f2s(EntityRoll(Camera), 3) + ")");
			AAText(x - 50, 150, "Room: " + PlayerRoom->RoomTemplate->Name);
			for (ev = bbFirst<Events>(); ev != nullptr; ev = bbAfter(ev)) {
				if (ev->room == PlayerRoom) {
					AAText(x - 50, 170, "Room event: " + ev->EventName);
					AAText(x - 50, 190, "state: " + bbStr(ev->EventState));
					AAText(x - 50, 210, "state2: " + bbStr(ev->EventState2));
					AAText(x - 50, 230, "state3: " + bbStr(ev->EventState3));
					AAText(x - 50, 250, "str: " + ev->EventStr);
					break;
				}
			}
			AAText(x - 50, 280, "Room coordinates: (" + bbStr(Floor(EntityX(PlayerRoom->obj) / 8.0f + 0.5f)) + ", " + bbStr(Floor(EntityZ(PlayerRoom->obj) / 8.0f + 0.5f)) + ", angle: " + bbStr(PlayerRoom->angle) + ")");
			AAText(x - 50, 300, "Stamina: " + f2s(Stamina, 3));
			AAText(x - 50, 320, "Death timer: " + f2s(KillTimer, 3));
			AAText(x - 50, 340, "Blink timer: " + f2s(BlinkTimer, 3));
			AAText(x - 50, 360, "Injuries: " + bbStr(Injuries));
			AAText(x - 50, 380, "Bloodloss: " + bbStr(Bloodloss));
			if (Curr173 != nullptr) {
				AAText(x - 50, 410, "SCP - 173 Position (collider): (" + f2s(EntityX(Curr173->Collider), 3) + ", " + f2s(EntityY(Curr173->Collider), 3) + ", " + f2s(EntityZ(Curr173->Collider), 3) + ")");
				AAText(x - 50, 430, "SCP - 173 Position (obj): (" + f2s(EntityX(Curr173->obj), 3) + ", " + f2s(EntityY(Curr173->obj), 3) + ", " + f2s(EntityZ(Curr173->obj), 3) + ")");
				// Text x - 50, 410, "SCP - 173 Idle: " + Curr173\Idle
				AAText(x - 50, 450, "SCP - 173 State: " + bbStr(Curr173->State));
			}
			if (Curr106 != nullptr) {
				AAText(x - 50, 470, "SCP - 106 Position: (" + f2s(EntityX(Curr106->obj), 3) + ", " + f2s(EntityY(Curr106->obj), 3) + ", " + f2s(EntityZ(Curr106->obj), 3) + ")");
				AAText(x - 50, 490, "SCP - 106 Idle: " + bbStr(Curr106->Idle));
				AAText(x - 50, 510, "SCP - 106 State: " + bbStr(Curr106->State));
			}
			offset = 0;
			for (npc = bbFirst<NPCs>(); npc != nullptr; npc = bbAfter(npc)) {
				if (npc->NPCtype == NPCtype096) {
					AAText(x - 50, 530, "SCP - 096 Position: (" + f2s(EntityX(npc->obj), 3) + ", " + f2s(EntityY(npc->obj), 3) + ", " + f2s(EntityZ(npc->obj), 3) + ")");
					AAText(x - 50, 550, "SCP - 096 Idle: " + bbStr(npc->Idle));
					AAText(x - 50, 570, "SCP - 096 State: " + bbStr(npc->State));
					AAText(x - 50, 590, "SCP - 096 Speed: " + f2s(npc->CurrSpeed, 5));
				}
				if (npc->NPCtype == NPCtypeMTF) {
					AAText(x - 50, 620 + 60 * offset, "MTF " + bbStr(offset) + " Position: (" + f2s(EntityX(npc->obj), 3) + ", " + f2s(EntityY(npc->obj), 3) + ", " + f2s(EntityZ(npc->obj), 3) + ")");
					AAText(x - 50, 640 + 60 * offset, "MTF " + bbStr(offset) + " State: " + bbStr(npc->State));
					AAText(x - 50, 660 + 60 * offset, "MTF " + bbStr(offset) + " LastSeen: " + bbStr(npc->LastSeen));
					offset++;
				}
			}
			if (PlayerRoom->RoomTemplate->Name == "dimension1499") {
				AAText(x + 350, 50, "Current Chunk X/Z: (" + bbStr(bbInt((EntityX(Collider) + 20.0f) / 40.0f)) + ", " + bbStr(bbInt((EntityZ(Collider) + 20.0f) / 40.0f)) + ")");
				int CH_Amount = 0;
				for (ch = bbFirst<Chunk>(); ch != nullptr; ch = bbAfter(ch)) {
					CH_Amount++;
				}
				AAText(x + 350, 70, "Current Chunk Amount: " + bbStr(CH_Amount));
			} else {
				AAText(x + 350, 50, "Current Room Position: (" + bbStr(PlayerRoom->x) + ", " + bbStr(PlayerRoom->y) + ", " + bbStr(PlayerRoom->z) + ")");
			}
			{ // GlobalMemoryStatus gets the fields of m as its memory block
				int bbBlock = CreateBank(32);
				PokeInt(bbBlock, 0, m->dwLength);
				PokeInt(bbBlock, 4, m->dwMemoryLoad);
				PokeInt(bbBlock, 8, m->dwTotalPhys);
				PokeInt(bbBlock, 12, m->dwAvailPhys);
				PokeInt(bbBlock, 16, m->dwTotalPageFile);
				PokeInt(bbBlock, 20, m->dwAvailPageFile);
				PokeInt(bbBlock, 24, m->dwTotalVirtual);
				PokeInt(bbBlock, 28, m->dwAvailVirtual);
				GlobalMemoryStatus(bbBlock);
				m->dwLength = PeekInt(bbBlock, 0);
				m->dwMemoryLoad = PeekInt(bbBlock, 4);
				m->dwTotalPhys = PeekInt(bbBlock, 8);
				m->dwAvailPhys = PeekInt(bbBlock, 12);
				m->dwTotalPageFile = PeekInt(bbBlock, 16);
				m->dwAvailPageFile = PeekInt(bbBlock, 20);
				m->dwTotalVirtual = PeekInt(bbBlock, 24);
				m->dwAvailVirtual = PeekInt(bbBlock, 28);
				FreeBank(bbBlock);
			}
			AAText(x + 350, 90, bbStr((m->dwAvailPhys >> 10) >> 10) + " MB/" + bbStr((m->dwTotalPhys >> 10) >> 10) + " MB (" + bbStr(m->dwAvailPhys >> 10) + " KB/" + bbStr(m->dwTotalPhys >> 10) + " KB)");
			AAText(x + 350, 110, "Triangles rendered: " + bbStr(CurrTrisAmount));
			AAText(x + 350, 130, "Active textures: " + bbStr(ActiveTextures()));
			AAText(x + 350, 150, "SCP-427 state (secs): " + bbStr(bbInt(I_427->Timer / 70.0f)));
			AAText(x + 350, 170, "SCP-008 infection: " + bbStr(Infect));
			for (i = 0; i <= 5; i++) {
				AAText(x + 350, 190 + 20 * i, "SCP-1025 State " + bbStr(i) + ": " + bbStr(SCP1025state[i]));
			}
			if (SelectedMonitor != nullptr) {
				AAText(x + 350, 310, "Current monitor: " + bbStr(SelectedMonitor->ScrObj));
			} else {
				AAText(x + 350, 310, "Current monitor: NULL");
			}

			AASetFont(Font1);
		}
	}

	if (SelectedScreen != nullptr) {
		DrawImage(SelectedScreen->img, (GraphicWidth >> 1) - (ImageWidth(SelectedScreen->img) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedScreen->img) >> 1));

		if (MouseUp1 || MouseHit2) {
			FreeImage(SelectedScreen->img);
			SelectedScreen->img = 0;
			SelectedScreen = nullptr;
			MouseUp1 = 0;
		}
	}

	int PrevInvOpen = InvOpen, MouseSlot = 66;

	int shouldDrawHUD = 1;
	if (SelectedDoor != nullptr) {
		SelectedItem = nullptr;

		if (shouldDrawHUD) {
			pvt = CreatePivot();
			PositionEntity(pvt, EntityX(ClosestButton, 1), EntityY(ClosestButton, 1), EntityZ(ClosestButton, 1));
			RotateEntity(pvt, 0.0f, EntityYaw(ClosestButton, 1) - 180.0f, 0.0f);
			MoveEntity(pvt, 0.0f, 0.0f, 0.22f);
			PositionEntity(Camera, EntityX(pvt), EntityY(pvt), EntityZ(pvt));
			PointEntity(Camera, ClosestButton);
			FreeEntity(pvt);

			CameraProject(Camera, EntityX(ClosestButton, 1), EntityY(ClosestButton, 1) + MeshHeight(ButtonOBJ) * 0.015f, EntityZ(ClosestButton, 1));
			projY = ProjectedY();
			CameraProject(Camera, EntityX(ClosestButton, 1), EntityY(ClosestButton, 1) - MeshHeight(ButtonOBJ) * 0.015f, EntityZ(ClosestButton, 1));
			scale = (ProjectedY() - projY) / 462.0f;

			x = bbInt(float(GraphicWidth >> 1) - float(ImageWidth(KeypadHUD)) * scale / 2.0f);
			y = bbInt(float(GraphicHeight >> 1) - float(ImageHeight(KeypadHUD)) * scale / 2.0f);

			AASetFont(Font3);
			if (KeypadMSG != "") {
				KeypadTimer -= FPSfactor2;

				if (std::fmod(KeypadTimer, 70.0f) < 35.0f) AAText(GraphicWidth >> 1, bbInt(float(y) + 124.0f * scale), KeypadMSG, 1, 1);
				if (KeypadTimer <= 0.0f) {
					KeypadMSG = "";
					SelectedDoor = nullptr;
					MouseXSpeed();
					MouseYSpeed();
					MouseZSpeed();
					mouse_x_speed_1 = 0.0f;
					mouse_y_speed_1 = 0.0f;
				}
			} else {
				AAText(GraphicWidth >> 1, bbInt(float(y) + 70.0f * scale), "ACCESS CODE: ", 1, 1);
				AASetFont(Font4);
				AAText(GraphicWidth >> 1, bbInt(float(y) + 124.0f * scale), KeypadInput, 1, 1);
			}

			x = bbInt(float(x) + 44.0f * scale);
			y = bbInt(float(y) + 249.0f * scale);

			for (n = 0; n <= 3; n++) {
				for (i = 0; i <= 2; i++) {
					xtemp = x + bbInt(58.5f * scale * float(n));
					ytemp = bbInt(float(y) + 67.0f * scale * float(i));

					temp = 0;
					if (MouseOn(xtemp, ytemp, bbInt(54.0f * scale), bbInt(65.0f * scale)) & int(KeypadMSG == "")) {
						if (MouseUp1) {
							PlaySound_Strict(ButtonSFX);

							switch (n + 1 + i * 4) {
								case 1:
								case 2:
								case 3: {
									KeypadInput += bbStr(n + 1 + i * 4);
									break;
								}
								case 4: {
									KeypadInput += "0";
									break;
								}
								case 5:
								case 6:
								case 7: {
									KeypadInput += bbStr(n + 1 + i * 4 - 1);
									break;
								}
								case 8: { // enter
									if (KeypadInput == SelectedDoor->Code) {
										PlaySound_Strict(ScannerSFX1);

										if (SelectedDoor->Code == bbStr(AccessCode)) {
											GiveAchievement(AchvMaynard);
										} else if (SelectedDoor->Code == "7816") {
											GiveAchievement(AchvHarp);
										}

										SelectedDoor->locked = 0;
										UseDoor(SelectedDoor, 1);
										SelectedDoor = nullptr;
										MouseXSpeed();
										MouseYSpeed();
										MouseZSpeed();
										mouse_x_speed_1 = 0.0f;
										mouse_y_speed_1 = 0.0f;
									} else {
										PlaySound_Strict(ScannerSFX2);
										KeypadMSG = "ACCESS DENIED";
										KeypadTimer = 210.0f;
										KeypadInput = "";
									}
									break;
								}
								case 9:
								case 10:
								case 11: {
									KeypadInput += bbStr(n + 1 + i * 4 - 2);
									break;
								}
								case 12: {
									KeypadInput = "";
									break;
								}
							}

							if (Len(KeypadInput) > 4) KeypadInput = Left(KeypadInput, 4);
						}

					} else {
						temp = 0;
					}
				}
			}

			if (Fullscreen) DrawImage(CursorIMG, ScaledMouseX(), ScaledMouseY());

			if (MouseHit2) {
				SelectedDoor = nullptr;
				MouseXSpeed();
				MouseYSpeed();
				MouseZSpeed();
				mouse_x_speed_1 = 0.0f;
				mouse_y_speed_1 = 0.0f;
			}
		} else {
			SelectedDoor = nullptr;
		}
	} else {
		KeypadInput = "";
		KeypadTimer = 0.0f;
		KeypadMSG = "";
	}

	if (KeyHit(1) & int(bbEq(EndingTimer, 0.0f)) & int(!Using294)) {
		if (MenuOpen || InvOpen) {
			ResumeSounds();
			if (OptionsMenu != 0) SaveOptionsINI();
			MouseXSpeed();
			MouseYSpeed();
			MouseZSpeed();
			mouse_x_speed_1 = 0.0f;
			mouse_y_speed_1 = 0.0f;
		} else {
			PauseSounds();
		}
		MenuOpen = !MenuOpen;

		AchievementsMenu = 0;
		OptionsMenu = 0;
		QuitMSG = 0;

		SelectedDoor = nullptr;
		SelectedScreen = nullptr;
		SelectedMonitor = nullptr;
		if (SelectedItem != nullptr) {
			if (Instr(SelectedItem->itemtemplate->tempname, "vest") | Instr(SelectedItem->itemtemplate->tempname, "hazmatsuit")) {
				if (!WearingVest && !WearingHazmat) {
					DropItem(SelectedItem);
				}
				SelectedItem = nullptr;
			}
		}
	}

	int spacing = 0;
	bbRef<Items> PrevOtherOpen;

	int OtherSize = 0, OtherAmount = 0;

	int isEmpty = 0;

	int isMouseOn = 0;

	int closedInv = 0;

	if (OtherOpen != nullptr) {
		// [Block]
		if (PlayerRoom->RoomTemplate->Name == "gatea") {
			HideEntity(Fog);
			CameraFogRange(Camera, 5.0f, 30.0f);
			CameraFogColor(Camera, 200.0f, 200.0f, 200.0f);
			CameraClsColor(Camera, 200.0f, 200.0f, 200.0f);
			CameraRange(Camera, 0.05f, 30.0f);
		} else if ((PlayerRoom->RoomTemplate->Name == "exit1") & (EntityY(Collider) > 1040.0f * RoomScale)) {
			HideEntity(Fog);
			CameraFogRange(Camera, 5.0f, 45.0f);
			CameraFogColor(Camera, 200.0f, 200.0f, 200.0f);
			CameraClsColor(Camera, 200.0f, 200.0f, 200.0f);
			CameraRange(Camera, 0.05f, 60.0f);
		}

		PrevOtherOpen = OtherOpen;
		OtherSize = OtherOpen->invSlots; // Int(OtherOpen\state2)

		for (i = 0; i <= OtherSize - 1; i++) {
			if (OtherOpen->SecondInv[i] != nullptr) {
				OtherAmount++;
			}
		}

		// If OtherAmount > 0 Then
		//	OtherOpen\state = 1.0
		// Else
		//	OtherOpen\state = 0.0
		// EndIf
		InvOpen = 0;
		SelectedDoor = nullptr;
		int tempX = 0;

		width = 70;
		height = 70;
		spacing = 35;

		x = (GraphicWidth >> 1) - ((((width * MaxItemAmount) >> 1) + spacing * (MaxItemAmount / 2 - 1)) >> 1);
		y = (GraphicHeight >> 1) - ((height * OtherSize / 5 + spacing * (OtherSize / 5 - 1)) >> 1); // height

		ItemAmount = 0;
		for (n = 0; n <= OtherSize - 1; n++) {
			isMouseOn = 0;
			if ((ScaledMouseX() > x) & (ScaledMouseX() < x + width)) {
				if ((ScaledMouseY() > y) & (ScaledMouseY() < y + height)) {
					isMouseOn = 1;
				}
			}

			if (isMouseOn) {
				MouseSlot = n;
				Color(255, 0, 0);
				Rect(x - 1, y - 1, width + 2, height + 2);
			}

			DrawFrame(x, y, width, height, x % 64, x % 64);

			if (OtherOpen == nullptr) break;

			if (OtherOpen->SecondInv[n] != nullptr) {
				if (SelectedItem != OtherOpen->SecondInv[n] || isMouseOn) DrawImage(OtherOpen->SecondInv[n]->invimg, x + (width >> 1) - 32, y + (height >> 1) - 32);
			}
			DebugLog("otheropen: " + bbStr(int(OtherOpen != nullptr)));
			if (OtherOpen->SecondInv[n] != nullptr && SelectedItem != OtherOpen->SecondInv[n]) {
				// drawimage(OtherOpen\SecondInv[n].InvIMG, x + width / 2 - 32, y + height / 2 - 32)
				if (isMouseOn) {
					Color(255, 255, 255);
					AAText(x + (width >> 1), y + height + spacing - 15, OtherOpen->SecondInv[n]->itemtemplate->name, 1);
					if (SelectedItem == nullptr) {
						if (MouseHit1) {
							SelectedItem = OtherOpen->SecondInv[n];
							MouseHit1 = 0;

							if (DoubleClick) {
								if (OtherOpen->SecondInv[n]->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(OtherOpen->SecondInv[n]->itemtemplate->sound));
								OtherOpen = nullptr;
								closedInv = 1;
								InvOpen = 0;
								DoubleClick = 0;
							}
						}
					} else {
					}
				}

				ItemAmount++;
			} else {
				if (isMouseOn & MouseHit1) {
					for (z = 0; z <= OtherSize - 1; z++) {
						if (OtherOpen->SecondInv[z] == SelectedItem) OtherOpen->SecondInv[z] = nullptr;
					}
					OtherOpen->SecondInv[n] = SelectedItem;
				}
			}

			x = x + width + spacing;
			tempX++;
			if (tempX == 5) {
				tempX = 0;
				y += height * 2;
				x = (GraphicWidth >> 1) - ((((width * MaxItemAmount) >> 1) + spacing * (MaxItemAmount / 2 - 1)) >> 1);
			}
		}

		if (SelectedItem != nullptr) {
			if (MouseDown1) {
				if (MouseSlot == 66) {
					DrawImage(SelectedItem->invimg, ScaledMouseX() - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), ScaledMouseY() - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));
				} else if (SelectedItem != PrevOtherOpen->SecondInv[MouseSlot]) {
					DrawImage(SelectedItem->invimg, ScaledMouseX() - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), ScaledMouseY() - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));
				}
			} else {
				if (MouseSlot == 66) {
					if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));

					ShowEntity(SelectedItem->collider);
					PositionEntity(SelectedItem->collider, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
					RotateEntity(SelectedItem->collider, EntityPitch(Camera), EntityYaw(Camera), 0.0f);
					MoveEntity(SelectedItem->collider, 0.0f, -0.1f, 0.1f);
					RotateEntity(SelectedItem->collider, 0.0f, float(Rand(360)), 0.0f);
					ResetEntity(SelectedItem->collider);
					// move the item so that it doesn't overlap with other items
					// For it.Items = Each Items
					//	If it <> SelectedItem And it\Picked = False Then
					//		x = Abs(EntityX(SelectedItem\collider, True)-EntityX(it\collider, True))
					//		If x < 0.2 Then
					//			z = Abs(EntityZ(SelectedItem\collider, True)-EntityZ(it\collider, True))
					//			If z < 0.2 Then
					//				While (x+z)<0.25
					//					MoveEntity(SelectedItem\collider, 0, 0, 0.025)
					//					x = Abs(EntityX(SelectedItem\collider, True)-EntityX(it\collider, True))
					//					z = Abs(EntityZ(SelectedItem\collider, True)-EntityZ(it\collider, True))
					//				Wend
					//			EndIf
					//		EndIf
					//	EndIf
					// Next

					SelectedItem->DropSpeed = 0.0f;

					SelectedItem->Picked = 0;
					for (z = 0; z <= OtherSize - 1; z++) {
						if (OtherOpen->SecondInv[z] == SelectedItem) OtherOpen->SecondInv[z] = nullptr;
					}

					isEmpty = 1;
					if (OtherOpen->itemtemplate->tempname == "wallet") {
						for (z = 0; z <= OtherSize - 1; z++) {
							if (OtherOpen->SecondInv[z] != nullptr) {
								std::string name = OtherOpen->SecondInv[z]->itemtemplate->tempname;
								if (name != "25ct" && name != "coin" && name != "key" && name != "scp860" && name != "scp714") {
									isEmpty = 0;
									break;
								}
							}
						}
					} else {
						for (z = 0; z <= OtherSize - 1; z++) {
							if (OtherOpen->SecondInv[z] != nullptr) {
								isEmpty = 0;
								break;
							}
						}
					}

					if (isEmpty) {
						if (OtherOpen->itemtemplate->tempname == "clipboard") {
							OtherOpen->invimg = OtherOpen->itemtemplate->invimg2;
							SetAnimTime(OtherOpen->model, 17.0f);
						} else if (OtherOpen->itemtemplate->tempname == "wallet") {
							SetAnimTime(OtherOpen->model, 0.0f);
						}
					}

					SelectedItem = nullptr;
					OtherOpen = nullptr;
					closedInv = 1;

					MoveMouse(viewport_center_x, viewport_center_y);
				} else {
					if (PrevOtherOpen->SecondInv[MouseSlot] == nullptr) {
						for (z = 0; z <= OtherSize - 1; z++) {
							if (PrevOtherOpen->SecondInv[z] == SelectedItem) PrevOtherOpen->SecondInv[z] = nullptr;
						}
						PrevOtherOpen->SecondInv[MouseSlot] = SelectedItem;
						SelectedItem = nullptr;
					} else if (PrevOtherOpen->SecondInv[MouseSlot] != SelectedItem) {
						{
							Msg = "You cannot combine these two items.";
							MsgTimer = 350.0f;
						}
					}
				}
				SelectedItem = nullptr;
			}
		}

		if (Fullscreen) DrawImage(CursorIMG, ScaledMouseX(), ScaledMouseY());
		if (closedInv & int(!InvOpen)) {
			ResumeSounds();
			OtherOpen = nullptr;
			MouseXSpeed();
			MouseYSpeed();
			MouseZSpeed();
			mouse_x_speed_1 = 0.0f;
			mouse_y_speed_1 = 0.0f;
		}
		// [End Block]

	} else if (InvOpen) {
		if (PlayerRoom->RoomTemplate->Name == "gatea") {
			HideEntity(Fog);
			CameraFogRange(Camera, 5.0f, 30.0f);
			CameraFogColor(Camera, 200.0f, 200.0f, 200.0f);
			CameraClsColor(Camera, 200.0f, 200.0f, 200.0f);
			CameraRange(Camera, 0.05f, 30.0f);
		} else if ((PlayerRoom->RoomTemplate->Name == "exit1") & (EntityY(Collider) > 1040.0f * RoomScale)) {
			HideEntity(Fog);
			CameraFogRange(Camera, 5.0f, 45.0f);
			CameraFogColor(Camera, 200.0f, 200.0f, 200.0f);
			CameraClsColor(Camera, 200.0f, 200.0f, 200.0f);
			CameraRange(Camera, 0.05f, 60.0f);
		}

		SelectedDoor = nullptr;

		width = 70;
		height = 70;
		spacing = 35;

		x = (GraphicWidth >> 1) - ((((width * MaxItemAmount) >> 1) + spacing * (MaxItemAmount / 2 - 1)) >> 1);
		y = (GraphicHeight >> 1) - height;

		ItemAmount = 0;
		for (n = 0; n <= MaxItemAmount - 1; n++) {
			isMouseOn = 0;
			if ((ScaledMouseX() > x) & (ScaledMouseX() < x + width)) {
				if ((ScaledMouseY() > y) & (ScaledMouseY() < y + height)) {
					isMouseOn = 1;
				}
			}

			if (Inventory(n) != nullptr) {
				Color(200, 200, 200);
				if (std::string sel = Inventory(n)->itemtemplate->tempname; sel == "gasmask") {
					if (WearingGasMask == 1) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "supergasmask") {
					if (WearingGasMask == 2) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "gasmask3") {
					if (WearingGasMask == 3) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "hazmatsuit") {
					if (WearingHazmat == 1) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "hazmatsuit2") {
					if (WearingHazmat == 2) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "hazmatsuit3") {
					if (WearingHazmat == 3) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "vest") {
					if (WearingVest == 1) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "finevest") {
					if (WearingVest == 2) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "scp714") {
					if (Wearing714 == 1) Rect(x - 3, y - 3, width + 6, height + 6);
					// BoH items
					// Case "ring"
					//	If Wearing714=2 Then Rect(x - 3, y - 3, width + 6, height + 6)
					// Case "scp178"
					//	If Wearing178=1 Then Rect(x - 3, y - 3, width + 6, height + 6)
					// Case "glasses"
					//	If Wearing178=2 Then Rect(x - 3, y - 3, width + 6, height + 6)
				} else if (sel == "nvgoggles") {
					if (WearingNightVision == 1) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "supernv") {
					if (WearingNightVision == 2) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "scp1499") {
					if (Wearing1499 == 1) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "super1499") {
					if (Wearing1499 == 2) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "finenvgoggles") {
					if (WearingNightVision == 3) Rect(x - 3, y - 3, width + 6, height + 6);
				} else if (sel == "scp427") {
					if (I_427->Using == 1) Rect(x - 3, y - 3, width + 6, height + 6);
				}
			}

			if (isMouseOn) {
				MouseSlot = n;
				Color(255, 0, 0);
				Rect(x - 1, y - 1, width + 2, height + 2);
			}

			Color(255, 255, 255);
			DrawFrame(x, y, width, height, x % 64, x % 64);

			if (Inventory(n) != nullptr) {
				if (SelectedItem != Inventory(n) || isMouseOn) {
					DrawImage(Inventory(n)->invimg, x + (width >> 1) - 32, y + (height >> 1) - 32);
				}
			}

			if (Inventory(n) != nullptr && SelectedItem != Inventory(n)) {
				// drawimage(Inventory(n).InvIMG, x + width / 2 - 32, y + height / 2 - 32)
				if (isMouseOn) {
					if (SelectedItem == nullptr) {
						if (MouseHit1) {
							SelectedItem = Inventory(n);
							MouseHit1 = 0;

							if (DoubleClick) {
								if ((WearingHazmat > 0) & (Instr(SelectedItem->itemtemplate->tempname, "hazmatsuit") == 0)) {
									Msg = "You cannot use any items while wearing a hazmat suit.";
									MsgTimer = 350.0f;
									SelectedItem = nullptr;
									return;
								}
								if (Inventory(n)->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(Inventory(n)->itemtemplate->sound));
								InvOpen = 0;
								DoubleClick = 0;
							}
						}

						AASetFont(Font1);
						Color(0, 0, 0);
						AAText(x + (width >> 1) + 1, y + height + spacing - 15 + 1, Inventory(n)->name, 1);
						Color(255, 255, 255);
						AAText(x + (width >> 1), y + height + spacing - 15, Inventory(n)->name, 1);
					}
				}

				ItemAmount++;
			} else {
				if (isMouseOn & MouseHit1) {
					for (z = 0; z <= MaxItemAmount - 1; z++) {
						if (Inventory(z) == SelectedItem) Inventory(z) = nullptr;
					}
					Inventory(n) = SelectedItem;
				}
			}

			x = x + width + spacing;
			if (n == 4) {
				y += height * 2;
				x = (GraphicWidth >> 1) - ((((width * MaxItemAmount) >> 1) + spacing * (MaxItemAmount / 2 - 1)) >> 1);
			}
		}

		if (SelectedItem != nullptr) {
			if (MouseDown1) {
				if (MouseSlot == 66) {
					DrawImage(SelectedItem->invimg, ScaledMouseX() - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), ScaledMouseY() - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));
				} else if (SelectedItem != Inventory(MouseSlot)) {
					DrawImage(SelectedItem->invimg, ScaledMouseX() - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), ScaledMouseY() - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));
				}
			} else {
				if (MouseSlot == 66) {
					if (SelectedItem->itemtemplate->tempname == "vest" || SelectedItem->itemtemplate->tempname == "finevest" || SelectedItem->itemtemplate->tempname == "hazmatsuit" || SelectedItem->itemtemplate->tempname == "hazmatsuit2" || SelectedItem->itemtemplate->tempname == "hazmatsuit3") {
						Msg = "Double click on this item to take it off.";
						MsgTimer = 350.0f;
					} else if (SelectedItem->itemtemplate->tempname == "scp1499" || SelectedItem->itemtemplate->tempname == "super1499") {
						if (Wearing1499 > 0) {
							Msg = "Double click on this item to take it off.";
							MsgTimer = 350.0f;
						} else {
							DropItem(SelectedItem);
							SelectedItem = nullptr;
							InvOpen = 0;
						}
					} else {
						DropItem(SelectedItem);
						SelectedItem = nullptr;
						InvOpen = 0;
					}

					MoveMouse(viewport_center_x, viewport_center_y);
				} else {
					if (Inventory(MouseSlot) == nullptr) {
						for (z = 0; z <= MaxItemAmount - 1; z++) {
							if (Inventory(z) == SelectedItem) Inventory(z) = nullptr;
						}
						Inventory(MouseSlot) = SelectedItem;
						SelectedItem = nullptr;
					} else if (Inventory(MouseSlot) != SelectedItem) {
						if (SelectedItem->itemtemplate->tempname == "paper" || SelectedItem->itemtemplate->tempname == "key1" || SelectedItem->itemtemplate->tempname == "key2" || SelectedItem->itemtemplate->tempname == "key3" || SelectedItem->itemtemplate->tempname == "key4" || SelectedItem->itemtemplate->tempname == "key5" || SelectedItem->itemtemplate->tempname == "key6" || SelectedItem->itemtemplate->tempname == "misc" || SelectedItem->itemtemplate->tempname == "oldpaper" || SelectedItem->itemtemplate->tempname == "badge" || SelectedItem->itemtemplate->tempname == "ticket" || SelectedItem->itemtemplate->tempname == "25ct" || SelectedItem->itemtemplate->tempname == "coin" || SelectedItem->itemtemplate->tempname == "key" || SelectedItem->itemtemplate->tempname == "scp860") {
							// [Block]
							if (Inventory(MouseSlot)->itemtemplate->tempname == "clipboard") {
								// Add an item to clipboard
								added = nullptr;
								b = SelectedItem->itemtemplate->tempname;
								b2 = SelectedItem->itemtemplate->name;
								if ((b != "misc" && b != "25ct" && b != "coin" && b != "key" && b != "scp860" && b != "scp714") || (b2 == "Playing Card" || b2 == "Mastercard")) {
									for (c = 0; c <= Inventory(MouseSlot)->invSlots - 1; c++) {
										if (Inventory(MouseSlot)->SecondInv[c] == nullptr) {
											if (SelectedItem != nullptr) {
												Inventory(MouseSlot)->SecondInv[c] = SelectedItem;
												Inventory(MouseSlot)->state = 1.0f;
												SetAnimTime(Inventory(MouseSlot)->model, 0.0f);
												Inventory(MouseSlot)->invimg = Inventory(MouseSlot)->itemtemplate->invimg;

												for (ri = 0; ri <= MaxItemAmount - 1; ri++) {
													if (Inventory(ri) == SelectedItem) {
														Inventory(ri) = nullptr;
														PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
													}
												}
												added = SelectedItem;
												SelectedItem = nullptr;
												break;
											}
										}
									}
									if (SelectedItem != nullptr) {
										Msg = "The paperclip is not strong enough to hold any more items.";
									} else {
										if (added->itemtemplate->tempname == "paper" || added->itemtemplate->tempname == "oldpaper") {
											Msg = "This document was added to the clipboard.";
										} else if (added->itemtemplate->tempname == "badge") {
											Msg = added->itemtemplate->name + " was added to the clipboard.";
										} else {
											Msg = "The " + added->itemtemplate->name + " was added to the clipboard.";
										}
									}
									MsgTimer = 350.0f;
								} else {
									Msg = "You cannot combine these two items.";
									MsgTimer = 350.0f;
								}
							} else if (Inventory(MouseSlot)->itemtemplate->tempname == "wallet") {
								// Add an item to clipboard
								added = nullptr;
								b = SelectedItem->itemtemplate->tempname;
								b2 = SelectedItem->itemtemplate->name;
								if ((b != "misc" && b != "paper" && b != "oldpaper") || (b2 == "Playing Card" || b2 == "Mastercard")) {
									for (c = 0; c <= Inventory(MouseSlot)->invSlots - 1; c++) {
										if (Inventory(MouseSlot)->SecondInv[c] == nullptr) {
											if (SelectedItem != nullptr) {
												Inventory(MouseSlot)->SecondInv[c] = SelectedItem;
												Inventory(MouseSlot)->state = 1.0f;
												if (b != "25ct" && b != "coin" && b != "key" && b != "scp860") {
													SetAnimTime(Inventory(MouseSlot)->model, 3.0f);
												}
												Inventory(MouseSlot)->invimg = Inventory(MouseSlot)->itemtemplate->invimg;

												for (ri = 0; ri <= MaxItemAmount - 1; ri++) {
													if (Inventory(ri) == SelectedItem) {
														Inventory(ri) = nullptr;
														PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
													}
												}
												added = SelectedItem;
												SelectedItem = nullptr;
												break;
											}
										}
									}
									if (SelectedItem != nullptr) {
										Msg = "The wallet is full.";
									} else {
										Msg = "You put " + added->itemtemplate->name + " into the wallet.";
									}

									MsgTimer = 350.0f;
								} else {
									Msg = "You cannot combine these two items.";
									MsgTimer = 350.0f;
								}
							} else {
								Msg = "You cannot combine these two items.";
								MsgTimer = 350.0f;
							}
							SelectedItem = nullptr;

							// [End Block]
						} else if (SelectedItem->itemtemplate->tempname == "battery" || SelectedItem->itemtemplate->tempname == "bat") {
							// [Block]
							if (std::string sel2 = Inventory(MouseSlot)->itemtemplate->name; sel2 == "S-NAV Navigator" || sel2 == "S-NAV 300 Navigator" || sel2 == "S-NAV 310 Navigator") {
								if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
								RemoveItem(SelectedItem);
								SelectedItem = nullptr;
								Inventory(MouseSlot)->state = 100.0f;
								Msg = "You replaced the navigator's battery.";
								MsgTimer = 350.0f;
							} else if (sel2 == "S-NAV Navigator Ultimate") {
								Msg = "There seems to be no place for batteries in this navigator.";
								MsgTimer = 350.0f;
							} else if (sel2 == "Radio Transceiver") {
								if (std::string sel3 = Inventory(MouseSlot)->itemtemplate->tempname; sel3 == "fineradio" || sel3 == "veryfineradio") {
									Msg = "There seems to be no place for batteries in this radio.";
									MsgTimer = 350.0f;
								} else if (sel3 == "18vradio") {
									Msg = "The battery does not fit inside this radio.";
									MsgTimer = 350.0f;
								} else if (sel3 == "radio") {
									if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
									RemoveItem(SelectedItem);
									SelectedItem = nullptr;
									Inventory(MouseSlot)->state = 100.0f;
									Msg = "You replaced the radio's battery.";
									MsgTimer = 350.0f;
								}
							} else if (sel2 == "Night Vision Goggles") {
								std::string nvname = Inventory(MouseSlot)->itemtemplate->tempname;
								if (nvname == "nvgoggles" || nvname == "supernv") {
									if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
									RemoveItem(SelectedItem);
									SelectedItem = nullptr;
									Inventory(MouseSlot)->state = 1000.0f;
									Msg = "You replaced the goggles' battery.";
									MsgTimer = 350.0f;
								} else {
									Msg = "There seems to be no place for batteries in these night vision goggles.";
									MsgTimer = 350.0f;
								}
							} else {
								Msg = "You cannot combine these two items.";
								MsgTimer = 350.0f;
							}
							// [End Block]
						} else if (SelectedItem->itemtemplate->tempname == "18vbat") {
							// [Block]
							if (std::string sel4 = Inventory(MouseSlot)->itemtemplate->name; sel4 == "S-NAV Navigator" || sel4 == "S-NAV 300 Navigator" || sel4 == "S-NAV 310 Navigator") {
								Msg = "The battery does not fit inside this navigator.";
								MsgTimer = 350.0f;
							} else if (sel4 == "S-NAV Navigator Ultimate") {
								Msg = "There seems to be no place for batteries in this navigator.";
								MsgTimer = 350.0f;
							} else if (sel4 == "Radio Transceiver") {
								if (std::string sel5 = Inventory(MouseSlot)->itemtemplate->tempname; sel5 == "fineradio" || sel5 == "veryfineradio") {
									Msg = "There seems to be no place for batteries in this radio.";
									MsgTimer = 350.0f;
								} else if (sel5 == "18vradio") {
									if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
									RemoveItem(SelectedItem);
									SelectedItem = nullptr;
									Inventory(MouseSlot)->state = 100.0f;
									Msg = "You replaced the radio's battery.";
									MsgTimer = 350.0f;
								}
							} else {
								Msg = "You cannot combine these two items.";
								MsgTimer = 350.0f;
							}
							// [End Block]
						} else {
							// [Block]
							Msg = "You cannot combine these two items.";
							MsgTimer = 350.0f;
							// [End Block]
						}
					}
				}
				SelectedItem = nullptr;
			}
		}

		if (Fullscreen) DrawImage(CursorIMG, ScaledMouseX(), ScaledMouseY());

		if (InvOpen == 0) {
			ResumeSounds();
			MouseXSpeed();
			MouseYSpeed();
			MouseZSpeed();
			mouse_x_speed_1 = 0.0f;
			mouse_y_speed_1 = 0.0f;
		}
	} else { // invopen = False

		if (SelectedItem != nullptr) {
			if (SelectedItem->itemtemplate->tempname == "nvgoggles") {
				// [Block]
				if (Wearing1499 == 0 && WearingHazmat == 0) {
					if (WearingNightVision == 1) {
						Msg = "You removed the goggles.";
						CameraFogFar = StoredCameraFogFar;
					} else {
						Msg = "You put on the goggles.";
						if (WearingNightVision) CameraFogFar = StoredCameraFogFar;
						WearingGasMask = 0;
						WearingNightVision = 0;
						StoredCameraFogFar = CameraFogFar;
						CameraFogFar = 30.0f;
					}

					WearingNightVision = !WearingNightVision;
				} else if (Wearing1499 > 0) {
					Msg = "You need to take off SCP-1499 in order to put on the goggles.";
				} else {
					Msg = "You need to take off the hazmat suit in order to put on the goggles.";
				}
				SelectedItem = nullptr;
				MsgTimer = 350.0f;
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "supernv") {
				// [Block]
				if (Wearing1499 == 0 && WearingHazmat == 0) {
					if (WearingNightVision == 2) {
						Msg = "You removed the goggles.";
						CameraFogFar = StoredCameraFogFar;
					} else {
						Msg = "You put on the goggles.";
						if (WearingNightVision) CameraFogFar = StoredCameraFogFar;
						WearingGasMask = 0;
						WearingNightVision = 0;
						StoredCameraFogFar = CameraFogFar;
						CameraFogFar = 30.0f;
					}

					WearingNightVision = int(!WearingNightVision) * 2;
				} else if (Wearing1499 > 0) {
					Msg = "You need to take off SCP-1499 in order to put on the goggles.";
				} else {
					Msg = "You need to take off the hazmat suit in order to put on the goggles.";
				}
				SelectedItem = nullptr;
				MsgTimer = 350.0f;
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "finenvgoggles") {
				// [Block]
				if (Wearing1499 == 0 && WearingHazmat == 0) {
					if (WearingNightVision == 3) {
						Msg = "You removed the goggles.";
						CameraFogFar = StoredCameraFogFar;
					} else {
						Msg = "You put on the goggles.";
						if (WearingNightVision) CameraFogFar = StoredCameraFogFar;
						WearingGasMask = 0;
						WearingNightVision = 0;
						StoredCameraFogFar = CameraFogFar;
						CameraFogFar = 30.0f;
					}

					WearingNightVision = int(!WearingNightVision) * 3;
				} else if (Wearing1499 > 0) {
					Msg = "You need to take off SCP-1499 in order to put on the goggles.";
				} else {
					Msg = "You need to take off the hazmat suit in order to put on the goggles.";
				}
				SelectedItem = nullptr;
				MsgTimer = 350.0f;
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "ring") {
				// [Block]
				if (Wearing714 == 2) {
					Msg = "You removed the ring.";
					Wearing714 = 0;
				} else {
					// Achievements(Achv714)=True
					Msg = "You put on the ring.";
					Wearing714 = 2;
				}
				MsgTimer = 350.0f;
				SelectedItem = nullptr;
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "1123") {
				// [Block]
				if (!(Wearing714 == 1)) {
					if (PlayerRoom->RoomTemplate->Name != "room1123") {
						ShowEntity(Light);
						LightFlash = 7.0f;
						PlaySound_Strict(LoadTempSound("SFX\\SCP\\1123\\Touch.ogg"));
						DeathMSG = "Subject D-9341 was shot dead after attempting to attack a member of Nine-Tailed Fox. Surveillance tapes show that the subject had been ";
						DeathMSG = DeathMSG + "wandering around the site approximately 9 minutes prior, shouting the phrase " + Chr(34) + "get rid of the four pests" + Chr(34);
						DeathMSG += " in chinese. SCP-1123 was found in [REDACTED] nearby, suggesting the subject had come into physical contact with it. How ";
						DeathMSG += "exactly SCP-1123 was removed from its containment chamber is still unknown.";
						Kill();
						return;
					}
					for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
						if (e->EventName == "room1123") {
							if (bbEq(e->EventState, 0.0f)) {
								ShowEntity(Light);
								LightFlash = 3.0f;
								PlaySound_Strict(LoadTempSound("SFX\\SCP\\1123\\Touch.ogg"));
							}
							e->EventState = Max(1.0f, e->EventState);
							break;
						}
					}
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "battery") {
				// [Block]
				// InvOpen = True
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "key1" || SelectedItem->itemtemplate->tempname == "key2" || SelectedItem->itemtemplate->tempname == "key3" || SelectedItem->itemtemplate->tempname == "key4" || SelectedItem->itemtemplate->tempname == "key5" || SelectedItem->itemtemplate->tempname == "key6" || SelectedItem->itemtemplate->tempname == "keyomni" || SelectedItem->itemtemplate->tempname == "scp860" || SelectedItem->itemtemplate->tempname == "hand" || SelectedItem->itemtemplate->tempname == "hand2" || SelectedItem->itemtemplate->tempname == "25ct") {
				// [Block]
				DrawImage(SelectedItem->itemtemplate->invimg, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "scp513") {
				// [Block]
				PlaySound_Strict(LoadTempSound("SFX\\SCP\\513\\Bell1.ogg"));

				if (Curr5131 == nullptr) {
					Curr5131 = CreateNPC(NPCtype5131, 0.0f, 0.0f, 0.0f);
				}
				SelectedItem = nullptr;
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "scp500") {
				// [Block]
				if (CanUseItem(0, 0, 1)) {
					GiveAchievement(Achv500);

					if (Infect > 0.0f) {
						Msg = "You swallowed the pill. Your nausea is fading.";
					} else {
						Msg = "You swallowed the pill.";
					}
					MsgTimer = 490.0f;

					DeathTimer = 0.0f;
					Infect = 0.0f;
					Stamina = 100.0f;
					for (i = 0; i <= 5; i++) {
						SCP1025state[i] = 0.0f;
					}
					if (StaminaEffect > 1.0f) {
						StaminaEffect = 1.0f;
						StaminaEffectTimer = 0.0f;
					}

					RemoveItem(SelectedItem);
					SelectedItem = nullptr;
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "veryfinefirstaid") {
				// [Block]
				if (CanUseItem(0, 0, 1)) {
					switch (Rand(5)) {
						case 1: {
							Injuries = 3.5f;
							Msg = "You started bleeding heavily.";
							MsgTimer = 490.0f;
							break;
						}
						case 2: {
							Injuries = 0.0f;
							Bloodloss = 0.0f;
							Msg = "Your wounds are healing up rapidly.";
							MsgTimer = 490.0f;
							break;
						}
						case 3: {
							Injuries = Max(0.0f, Injuries - Rnd(0.5f, 3.5f));
							Bloodloss = Max(0.0f, Bloodloss - Rnd(10.0f, 100.0f));
							Msg = "You feel much better.";
							MsgTimer = 490.0f;
							break;
						}
						case 4: {
							BlurTimer = 10000.0f;
							Bloodloss = 0.0f;
							Msg = "You feel nauseated.";
							MsgTimer = 490.0f;
							break;
						}
						case 5: {
							BlinkTimer = -10.0f;
							std::string roomname = PlayerRoom->RoomTemplate->Name;
							if (int(roomname == "dimension1499" || roomname == "gatea") | ((roomname == "exit1") & (EntityY(Collider) > 1040.0f * RoomScale))) {
								Injuries = 2.5f;
								Msg = "You started bleeding heavily.";
								MsgTimer = 490.0f;
							} else {
								for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
									if (r->RoomTemplate->Name == "pocketdimension") {
										PositionEntity(Collider, EntityX(r->obj), 0.8f, EntityZ(r->obj));
										ResetEntity(Collider);
										UpdateDoors();
										UpdateRooms();
										PlaySound_Strict(Use914SFX);
										DropSpeed = 0.0f;
										Curr106->State = -2500.0f;
										break;
									}
								}
								Msg = "For some inexplicable reason, you find yourself inside the pocket dimension.";
								MsgTimer = 560.0f;
							}
							break;
						}
					}

					RemoveItem(SelectedItem);
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "firstaid" || SelectedItem->itemtemplate->tempname == "finefirstaid" || SelectedItem->itemtemplate->tempname == "firstaid2") {
				// [Block]
				if (bbEq(Bloodloss, 0.0f) && bbEq(Injuries, 0.0f)) {
					Msg = "You do not need to use a first aid kit right now.";
					MsgTimer = 350.0f;
					SelectedItem = nullptr;
				} else {
					if (CanUseItem(0, 1, 1)) {
						CurrSpeed = CurveValue(0.0f, CurrSpeed, 5.0f);
						Crouch = 1;

						DrawImage(SelectedItem->itemtemplate->invimg, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));

						width = 300;
						height = 20;
						x = (GraphicWidth >> 1) - (width >> 1);
						y = (GraphicHeight >> 1) + 80;
						Rect(x, y, width + 4, height, 0);
						for (i = 1; i <= bbInt(float(width - 2) * (SelectedItem->state / 100.0f) / 10.0f); i++) {
							DrawImage(BlinkMeterIMG, x + 3 + 10 * (i - 1), y + 3);
						}

						SelectedItem->state = Min(SelectedItem->state + FPSfactor / 5.0f, 100.0f);

						if (bbEq(SelectedItem->state, 100.0f)) {
							if (SelectedItem->itemtemplate->tempname == "finefirstaid") {
								Bloodloss = 0.0f;
								Injuries = Max(0.0f, Injuries - 2.0f);
								if (bbEq(Injuries, 0.0f)) {
									Msg = "You bandaged the wounds and took a painkiller. You feel fine.";
								} else if (Injuries > 1.0f) {
									Msg = "You bandaged the wounds and took a painkiller, but you were not able to stop the bleeding.";
								} else {
									Msg = "You bandaged the wounds and took a painkiller, but you still feel sore.";
								}
								MsgTimer = 350.0f;
								RemoveItem(SelectedItem);
							} else {
								Bloodloss = Max(0.0f, Bloodloss - float(Rand(10, 20)));
								if (Injuries >= 2.5f) {
									Msg = "The wounds were way too severe to staunch the bleeding completely.";
									Injuries = Max(2.5f, Injuries - Rnd(0.3f, 0.7f));
								} else if (Injuries > 1.0f) {
									Injuries = Max(0.5f, Injuries - Rnd(0.5f, 1.0f));
									if (Injuries > 1.0f) {
										Msg = "You bandaged the wounds but were unable to staunch the bleeding completely.";
									} else {
										Msg = "You managed to stop the bleeding.";
									}
								} else {
									if (Injuries > 0.5f) {
										Injuries = 0.5f;
										Msg = "You took a painkiller, easing the pain slightly.";
									} else {
										Injuries = 0.5f;
										Msg = "You took a painkiller, but it still hurts to walk.";
									}
								}

								if (SelectedItem->itemtemplate->tempname == "firstaid2") {
									switch (Rand(6)) {
										case 1: {
											SuperMan = 1;
											Msg = "You have becomed overwhelmedwithadrenalineholyshitWOOOOOO~!";
											break;
										}
										case 2: {
											InvertMouse = !InvertMouse;
											Msg = "You suddenly find it very difficult to turn your head.";
											break;
										}
										case 3: {
											BlurTimer = 5000.0f;
											Msg = "You feel nauseated.";
											break;
										}
										case 4: {
											BlinkEffect = 0.6f;
											BlinkEffectTimer = float(Rand(20, 30));
											break;
										}
										case 5: {
											Bloodloss = 0.0f;
											Injuries = 0.0f;
											Msg = "You bandaged the wounds. The bleeding stopped completely and you feel fine.";
											break;
										}
										case 6: {
											Msg = "You bandaged the wounds and blood started pouring heavily through the bandages.";
											Injuries = 3.5f;
											break;
										}
									}
								}

								MsgTimer = 350.0f;
								RemoveItem(SelectedItem);
							}
						}
					}
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "eyedrops") {
				// [Block]
				if (CanUseItem(0, 0, 0)) {
					if (!(Wearing714 == 1)) { // wtf is this
						BlinkEffect = 0.6f;
						BlinkEffectTimer = float(Rand(20, 30));
						BlurTimer = 200.0f;
					}
					RemoveItem(SelectedItem);
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "fineeyedrops") {
				// [Block]
				if (CanUseItem(0, 0, 0)) {
					if (!(Wearing714 == 1)) {
						BlinkEffect = 0.4f;
						BlinkEffectTimer = float(Rand(30, 40));
						Bloodloss = Max(Bloodloss - 1.0f, 0.0f);
						BlurTimer = 200.0f;
					}
					RemoveItem(SelectedItem);
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "supereyedrops") {
				// [Block]
				if (CanUseItem(0, 0, 0)) {
					if (!(Wearing714 == 1)) {
						BlinkEffect = 0.0f;
						BlinkEffectTimer = 60.0f;
						EyeStuck = 10000.0f;
					}
					BlurTimer = 1000.0f;
					RemoveItem(SelectedItem);
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "paper" || SelectedItem->itemtemplate->tempname == "ticket") {
				// [Block]
				if (SelectedItem->itemtemplate->img == 0) {
					if (SelectedItem->itemtemplate->name == "Burnt Note") {
						SelectedItem->itemtemplate->img = LoadImage_Strict("GFX\\items\\bn.it");
						SetBuffer(ImageBuffer(SelectedItem->itemtemplate->img));
						Color(0, 0, 0);
						AAText(277, 469, bbStr(AccessCode), 1, 1);
						Color(255, 255, 255);
						SetBuffer(BackBuffer());
					} else if (SelectedItem->itemtemplate->name == "Document SCP-372") {
						SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);
						SelectedItem->itemtemplate->img = ResizeImage2(SelectedItem->itemtemplate->img, bbInt(float(ImageWidth(SelectedItem->itemtemplate->img)) * MenuScale), bbInt(float(ImageHeight(SelectedItem->itemtemplate->img)) * MenuScale));

						SetBuffer(ImageBuffer(SelectedItem->itemtemplate->img));
						Color(37, 45, 137);
						AASetFont(Font5);
						temp = AccessCode * 3 % 10000;
						if (temp < 1000) temp += 1000;
						AAText(bbInt(383.0f * MenuScale), bbInt(734.0f * MenuScale), bbStr(temp), 1, 1);
						Color(255, 255, 255);
						SetBuffer(BackBuffer());
					} else if (SelectedItem->itemtemplate->name == "Movie Ticket") {
						// don't resize because it messes up the masking
						SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);

						if (bbEq(SelectedItem->state, 0.0f)) {
							Msg = Chr(34) + "Hey, I remember this movie!" + Chr(34);
							MsgTimer = 700.0f;
							PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\NostalgiaCancer" + bbStr(Rand(1, 5)) + ".ogg"));
							SelectedItem->state = 1.0f;
						}
					} else {
						SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);
						SelectedItem->itemtemplate->img = ResizeImage2(SelectedItem->itemtemplate->img, bbInt(float(ImageWidth(SelectedItem->itemtemplate->img)) * MenuScale), bbInt(float(ImageHeight(SelectedItem->itemtemplate->img)) * MenuScale));
					}

					MaskImage(SelectedItem->itemtemplate->img, 255, 0, 255);
				}

				DrawImage(SelectedItem->itemtemplate->img, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->img) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->img) >> 1));
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "scp1025") {
				// [Block]
				GiveAchievement(Achv1025);
				if (SelectedItem->itemtemplate->img == 0) {
					SelectedItem->state = float(Rand(0, 5));
					SelectedItem->itemtemplate->img = LoadImage_Strict("GFX\\items\\1025\\1025_" + bbStr(bbInt(SelectedItem->state)) + ".jpg");
					SelectedItem->itemtemplate->img = ResizeImage2(SelectedItem->itemtemplate->img, bbInt(float(ImageWidth(SelectedItem->itemtemplate->img)) * MenuScale), bbInt(float(ImageHeight(SelectedItem->itemtemplate->img)) * MenuScale));

					MaskImage(SelectedItem->itemtemplate->img, 255, 0, 255);
				}

				if (!Wearing714) SCP1025state[bbInt(SelectedItem->state)] = Max(1.0f, SCP1025state[bbInt(SelectedItem->state)]);

				DrawImage(SelectedItem->itemtemplate->img, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->img) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->img) >> 1));
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "cup") {
				// [Block]
				if (CanUseItem(0, 0, 1)) {
					SelectedItem->name = Trim(Lower(SelectedItem->name));
					if (Left(SelectedItem->name, bbInt(Min(6.0f, float(Len(SelectedItem->name))))) == "cup of") {
						SelectedItem->name = Right(SelectedItem->name, Len(SelectedItem->name) - 7);
					} else if (Left(SelectedItem->name, bbInt(Min(8.0f, float(Len(SelectedItem->name))))) == "a cup of") {
						SelectedItem->name = Right(SelectedItem->name, Len(SelectedItem->name) - 9);
					}

					// the state of refined items is more than 1.0 (fine setting increases it by 1, very fine doubles it)
					x2 = SelectedItem->state + 1.0f;

					std::string iniStr = "DATA\\SCP-294.ini";

					int loc = GetINISectionLocation(iniStr, SelectedItem->name);

					// Stop

					strtemp = GetINIString2(iniStr, loc, "message");
					if (strtemp != "") {
						Msg = strtemp;
						MsgTimer = 420.0f;
					}

					int tmp3 = GetINIInt2(iniStr, loc, "lethal");
					if (tmp3 | GetINIInt2(iniStr, loc, "deathtimer")) {
						DeathMSG = GetINIString2(iniStr, loc, "deathmessage");
						if (GetINIInt2(iniStr, loc, "lethal")) Kill();
					}
					BlurTimer = float(GetINIInt2(iniStr, loc, "blur") * 70); // *temp
					if (bbEq(VomitTimer, 0.0f)) VomitTimer = float(GetINIInt2(iniStr, loc, "vomit"));
					CameraShakeTimer = bbFloat(GetINIString2(iniStr, loc, "camerashake"));
					Injuries = Max(Injuries + bbFloat(GetINIString2(iniStr, loc, "damage")), 0.0f); // *temp
					Bloodloss = Max(Bloodloss + float(GetINIInt2(iniStr, loc, "blood loss")), 0.0f); // *temp
					strtemp = GetINIString2(iniStr, loc, "sound");
					if (strtemp != "") {
						PlaySound_Strict(LoadTempSound(strtemp));
					}
					if (GetINIInt2(iniStr, loc, "stomachache")) SCP1025state[3] = 1.0f;

					DeathTimer = float(GetINIInt2(iniStr, loc, "deathtimer") * 70);

					BlinkEffect = bbFloat(GetINIString2(iniStr, loc, "blink effect", "1.0")) * x2;
					BlinkEffectTimer = bbFloat(GetINIString2(iniStr, loc, "blink effect timer", "1.0")) * x2;

					StaminaEffect = bbFloat(GetINIString2(iniStr, loc, "stamina effect", "1.0")) * x2;
					StaminaEffectTimer = bbFloat(GetINIString2(iniStr, loc, "stamina effect timer", "1.0")) * x2;

					strtemp = GetINIString2(iniStr, loc, "refusemessage");
					if (strtemp != "") {
						Msg = strtemp;
						MsgTimer = 420.0f;
					} else {
						it = CreateItem("Empty Cup", "emptycup", 0.0f, 0.0f, 0.0f);
						it->Picked = 1;
						for (i = 0; i <= MaxItemAmount - 1; i++) {
							if (Inventory(i) == SelectedItem) {
								Inventory(i) = it;
								break;
							}
						}
						EntityType(it->collider, HIT_ITEM);

						RemoveItem(SelectedItem);
					}

					SelectedItem = nullptr;
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "syringe") {
				// [Block]
				if (CanUseItem(0, 1, 1)) {
					HealTimer = 30.0f;
					StaminaEffect = 0.5f;
					StaminaEffectTimer = 20.0f;

					Msg = "You injected yourself with the syringe and feel a slight adrenaline rush.";
					MsgTimer = 560.0f;

					RemoveItem(SelectedItem);
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "finesyringe") {
				// [Block]
				if (CanUseItem(0, 1, 1)) {
					HealTimer = Rnd(20.0f, 40.0f);
					StaminaEffect = Rnd(0.5f, 0.8f);
					StaminaEffectTimer = Rnd(20.0f, 30.0f);

					Msg = "You injected yourself with the syringe and feel an adrenaline rush.";
					MsgTimer = 560.0f;

					RemoveItem(SelectedItem);
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "veryfinesyringe") {
				// [Block]
				if (CanUseItem(0, 1, 1)) {
					switch (Rand(3)) {
						case 1: {
							HealTimer = Rnd(40.0f, 60.0f);
							StaminaEffect = 0.1f;
							StaminaEffectTimer = 30.0f;
							Msg = "You injected yourself with the syringe and feel a huge adrenaline rush.";
							break;
						}
						case 2: {
							SuperMan = 1;
							Msg = "You injected yourself with the syringe and feel a humongous adrenaline rush.";
							break;
						}
						case 3: {
							VomitTimer = 30.0f;
							Msg = "You injected yourself with the syringe and feel a pain in your stomach.";
							break;
						}
					}

					MsgTimer = 560.0f;
					RemoveItem(SelectedItem);
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "radio" || SelectedItem->itemtemplate->tempname == "18vradio" || SelectedItem->itemtemplate->tempname == "fineradio" || SelectedItem->itemtemplate->tempname == "veryfineradio") {
				// [Block]
				if (SelectedItem->state <= 100.0f) SelectedItem->state = Max(0.0f, SelectedItem->state - FPSfactor * 0.004f);

				if (SelectedItem->itemtemplate->img == 0) {
					SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);
					MaskImage(SelectedItem->itemtemplate->img, 255, 0, 255);
				}

				// radiostate(5) = has the "use the number keys" -message been shown yet (true/false)
				// radiostate(6) = a timer for the "code channel"
				// RadioState(7) = another timer for the "code channel"

				if (bbEq(RadioState(5), 0.0f)) {
					Msg = "Use the numbered keys 1 through 5 to cycle between various channels.";
					MsgTimer = 350.0f;
					RadioState(5) = 1.0f;
					RadioState(0) = -1.0f;
				}

				strtemp = "";

				x = GraphicWidth - ImageWidth(SelectedItem->itemtemplate->img); // + 120
				y = GraphicHeight - ImageHeight(SelectedItem->itemtemplate->img); // - 30

				DrawImage(SelectedItem->itemtemplate->img, x, y);

				if (SelectedItem->state > 0.0f) {
					if (PlayerRoom->RoomTemplate->Name == "pocketdimension" || CoffinDistance < 4.0f) {
						ResumeChannel(RadioCHN(5));
						if (ChannelPlaying(RadioCHN(5)) == 0) RadioCHN(5) = PlaySound_Strict(RadioStatic);
					} else {
						switch (bbInt(SelectedItem->state2)) {
							case 0: { // randomkanava
								ResumeChannel(RadioCHN(0));
								strtemp = "        USER TRACK PLAYER - ";
								if (!EnableUserTracks) {
									if (ChannelPlaying(RadioCHN(0)) == 0) RadioCHN(0) = PlaySound_Strict(RadioStatic);
									strtemp += "NOT ENABLED     ";
								} else if (UserTrackMusicAmount < 1) {
									if (ChannelPlaying(RadioCHN(0)) == 0) RadioCHN(0) = PlaySound_Strict(RadioStatic);
									strtemp += "NO TRACKS FOUND     ";
								} else {
									if (!ChannelPlaying(RadioCHN(0))) {
										if (!UserTrackFlag) {
											if (UserTrackMode) {
												if (RadioState(0) < double(UserTrackMusicAmount - 1)) {
													RadioState(0) += 1.0f;
												} else {
													RadioState(0) = 0.0f;
												}
												UserTrackFlag = 1;
											} else {
												RadioState(0) = float(Rand(0, UserTrackMusicAmount - 1));
											}
										}
										if (CurrUserTrack != 0) {
											FreeSound_Strict(CurrUserTrack);
											CurrUserTrack = 0;
										}
										CurrUserTrack = LoadSound_Strict("SFX\\Radio\\UserTracks\\" + UserTrackName(bbInt(RadioState(0))));
										RadioCHN(0) = PlaySound_Strict(CurrUserTrack);
										DebugLog("CurrTrack: " + bbStr(RadioState(0)));
										DebugLog(UserTrackName(bbInt(RadioState(0))));
									} else {
										strtemp = strtemp + Upper(UserTrackName(bbInt(RadioState(0)))) + "          ";
										UserTrackFlag = 0;
									}

									if (KeyHit(2)) {
										PlaySound_Strict(RadioSquelch);
										if (!UserTrackFlag) {
											if (UserTrackMode) {
												if (RadioState(0) < double(UserTrackMusicAmount - 1)) {
													RadioState(0) += 1.0f;
												} else {
													RadioState(0) = 0.0f;
												}
												UserTrackFlag = 1;
											} else {
												RadioState(0) = float(Rand(0, UserTrackMusicAmount - 1));
											}
										}
										if (CurrUserTrack != 0) {
											FreeSound_Strict(CurrUserTrack);
											CurrUserTrack = 0;
										}
										CurrUserTrack = LoadSound_Strict("SFX\\Radio\\UserTracks\\" + UserTrackName(bbInt(RadioState(0))));
										RadioCHN(0) = PlaySound_Strict(CurrUserTrack);
										DebugLog("CurrTrack: " + bbStr(RadioState(0)));
										DebugLog(UserTrackName(bbInt(RadioState(0))));
									}
								}
								break;
							}
							case 1: { // halytyskanava
								DebugLog(bbStr(RadioState(1)));

								ResumeChannel(RadioCHN(1));
								strtemp = "        WARNING - CONTAINMENT BREACH          ";
								if (ChannelPlaying(RadioCHN(1)) == 0) {
									if (RadioState(1) >= 5.0f) {
										RadioCHN(1) = PlaySound_Strict(RadioSFX(1, 1));
										RadioState(1) = 0.0f;
									} else {
										RadioState(1) += 1.0f;
										RadioCHN(1) = PlaySound_Strict(RadioSFX(1, 0));
									}
								}

								break;
							}
							case 2: { // scp-radio
								ResumeChannel(RadioCHN(2));
								strtemp = "        SCP Foundation On-Site Radio          ";
								if (ChannelPlaying(RadioCHN(2)) == 0) {
									RadioState(2) += 1.0f;
									if (bbEq(RadioState(2), 17.0f)) RadioState(2) = 1.0f;
									if (bbEq(Floor(RadioState(2) / 2.0f), Ceil(RadioState(2) / 2.0f))) { // parillinen, soitetaan normiviesti
										RadioCHN(2) = PlaySound_Strict(RadioSFX(2, bbInt(RadioState(2) / 2.0f)));
									} else { // pariton, soitetaan musiikkia
										RadioCHN(2) = PlaySound_Strict(RadioSFX(2, 0));
									}
								}
								break;
							}
							case 3: {
								ResumeChannel(RadioCHN(3));
								strtemp = "             EMERGENCY CHANNEL - RESERVED FOR COMMUNICATION IN THE EVENT OF A CONTAINMENT BREACH         ";
								if (ChannelPlaying(RadioCHN(3)) == 0) RadioCHN(3) = PlaySound_Strict(RadioStatic);

								if (MTFtimer > 0.0f) {
									RadioState(3) += Max(float(Rand(-10, 1)), 0.0f);
									if (float sel6 = RadioState(3); bbEq(sel6, 40.0f)) {
										if (!RadioState3(0)) {
											RadioCHN(3) = PlaySound_Strict(LoadTempSound("SFX\\Character\\MTF\\Random1.ogg"));
											RadioState(3) += 1.0f;
											RadioState3(0) = 1;
										}
									} else if (bbEq(sel6, 400.0f)) {
										if (!RadioState3(1)) {
											RadioCHN(3) = PlaySound_Strict(LoadTempSound("SFX\\Character\\MTF\\Random2.ogg"));
											RadioState(3) += 1.0f;
											RadioState3(1) = 1;
										}
									} else if (bbEq(sel6, 800.0f)) {
										if (!RadioState3(2)) {
											RadioCHN(3) = PlaySound_Strict(LoadTempSound("SFX\\Character\\MTF\\Random3.ogg"));
											RadioState(3) += 1.0f;
											RadioState3(2) = 1;
										}
									} else if (bbEq(sel6, 1200.0f)) {
										if (!RadioState3(3)) {
											RadioCHN(3) = PlaySound_Strict(LoadTempSound("SFX\\Character\\MTF\\Random4.ogg"));
											RadioState(3) += 1.0f;
											RadioState3(3) = 1;
										}
									} else if (bbEq(sel6, 1600.0f)) {
										if (!RadioState3(4)) {
											RadioCHN(3) = PlaySound_Strict(LoadTempSound("SFX\\Character\\MTF\\Random5.ogg"));
											RadioState(3) += 1.0f;
											RadioState3(4) = 1;
										}
									} else if (bbEq(sel6, 2000.0f)) {
										if (!RadioState3(5)) {
											RadioCHN(3) = PlaySound_Strict(LoadTempSound("SFX\\Character\\MTF\\Random6.ogg"));
											RadioState(3) += 1.0f;
											RadioState3(5) = 1;
										}
									} else if (bbEq(sel6, 2400.0f)) {
										if (!RadioState3(6)) {
											RadioCHN(3) = PlaySound_Strict(LoadTempSound("SFX\\Character\\MTF\\Random7.ogg"));
											RadioState(3) += 1.0f;
											RadioState3(6) = 1;
										}
									}
								}
								break;
							}
							case 4: {
								ResumeChannel(RadioCHN(6)); // taustalle kohinaa
								if (ChannelPlaying(RadioCHN(6)) == 0) RadioCHN(6) = PlaySound_Strict(RadioStatic);

								ResumeChannel(RadioCHN(4));
								if (ChannelPlaying(RadioCHN(4)) == 0) {
									if (RemoteDoorOn == 0 && bbEq(RadioState(8), 0.0f)) {
										RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\radio\\Chatter3.ogg"));
										RadioState(8) = 1.0f;
									} else {
										RadioState(4) += Max(float(Rand(-10, 1)), 0.0f);

										if (float sel7 = RadioState(4); bbEq(sel7, 10.0f)) {
											if (!Contained106) {
												if (!RadioState4(0)) {
													RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\radio\\OhGod.ogg"));
													RadioState(4) += 1.0f;
													RadioState4(0) = 1;
												}
											}
										} else if (bbEq(sel7, 100.0f)) {
											if (!RadioState4(1)) {
												RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\radio\\Chatter2.ogg"));
												RadioState(4) += 1.0f;
												RadioState4(1) = 1;
											}
										} else if (bbEq(sel7, 158.0f)) {
											if (bbEq(MTFtimer, 0.0f) && !RadioState4(2)) {
												RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\radio\\franklin1.ogg"));
												RadioState(4) += 1.0f;
												RadioState(2) = 1.0f;
											}
										} else if (bbEq(sel7, 200.0f)) {
											if (!RadioState4(3)) {
												RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\radio\\Chatter4.ogg"));
												RadioState(4) += 1.0f;
												RadioState4(3) = 1;
											}
										} else if (bbEq(sel7, 260.0f)) {
											if (!RadioState4(4)) {
												RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\SCP\\035\\RadioHelp1.ogg"));
												RadioState(4) += 1.0f;
												RadioState4(4) = 1;
											}
										} else if (bbEq(sel7, 300.0f)) {
											if (!RadioState4(5)) {
												RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\radio\\Chatter1.ogg"));
												RadioState(4) += 1.0f;
												RadioState4(5) = 1;
											}
										} else if (bbEq(sel7, 350.0f)) {
											if (!RadioState4(6)) {
												RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\radio\\franklin2.ogg"));
												RadioState(4) += 1.0f;
												RadioState4(6) = 1;
											}
										} else if (bbEq(sel7, 400.0f)) {
											if (!RadioState4(7)) {
												RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\SCP\\035\\RadioHelp2.ogg"));
												RadioState(4) += 1.0f;
												RadioState4(7) = 1;
											}
										} else if (bbEq(sel7, 450.0f)) {
											if (!RadioState4(8)) {
												RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\radio\\franklin3.ogg"));
												RadioState(4) += 1.0f;
												RadioState4(8) = 1;
											}
										} else if (bbEq(sel7, 600.0f)) {
											if (!RadioState4(9)) {
												RadioCHN(4) = PlaySound_Strict(LoadTempSound("SFX\\radio\\franklin4.ogg"));
												RadioState(4) += 1.0f;
												RadioState4(9) = 1;
											}
										}
									}
								}

								break;
							}
							case 5: {
								ResumeChannel(RadioCHN(5));
								if (ChannelPlaying(RadioCHN(5)) == 0) RadioCHN(5) = PlaySound_Strict(RadioStatic);
								break;
							}
						}

						x += 66;
						y += 419;

						Color(30, 30, 30);

						if (SelectedItem->state <= 100.0f) {
							// Text (x - 60, y - 20, "BATTERY")
							for (i = 0; i <= 4; i++) {
								Rect(x, y + 8 * i, 43 - i * 6, 4, Ceil(SelectedItem->state / 20.0f) > double(4 - i));
							}
						}

						AASetFont(Font3);
						AAText(x + 60, y, "CHN");

						if (SelectedItem->itemtemplate->tempname == "veryfineradio") { // "KOODIKANAVA"
							ResumeChannel(RadioCHN(0));
							if (ChannelPlaying(RadioCHN(0)) == 0) RadioCHN(0) = PlaySound_Strict(RadioStatic);

							// radiostate(7)=kuinka mones piippaus menossa
							// radiostate(8)=kuinka mones access coden numero menossa
							RadioState(6) += FPSfactor;
							temp = bbInt(Mid(bbStr(AccessCode), bbInt(RadioState(8) + 1.0f), 1));
							if (RadioState(6) - FPSfactor <= RadioState(7) * 50.0f && RadioState(6) > RadioState(7) * 50.0f) {
								PlaySound_Strict(RadioBuzz);
								RadioState(7) += 1.0f;
								if (RadioState(7) >= double(temp)) {
									RadioState(7) = 0.0f;
									RadioState(6) = -100.0f;
									RadioState(8) += 1.0f;
									if (bbEq(RadioState(8), 4.0f)) {
										RadioState(8) = 0.0f;
										RadioState(6) = -200.0f;
									}
								}
							}

							strtemp = "";
							for (i = 0; i <= Rand(5, 30); i++) {
								strtemp += Chr(Rand(1, 100));
							}

							AASetFont(Font4);
							AAText(x + 97, y + 16, bbStr(Rand(0, 9)), 1, 1);

						} else {
							for (i = 2; i <= 6; i++) {
								if (KeyHit(i)) {
									if (bbNe(SelectedItem->state2, double(i - 2))) { // pausetetaan nykyinen radiokanava
										PlaySound_Strict(RadioSquelch);
										if (RadioCHN(bbInt(SelectedItem->state2)) != 0) PauseChannel(RadioCHN(bbInt(SelectedItem->state2)));
									}
									SelectedItem->state2 = float(i - 2);
									// jos nykyista kanavaa ollaan soitettu, laitetaan jatketaan toistoa samasta kohdasta
									if (RadioCHN(bbInt(SelectedItem->state2)) != 0) ResumeChannel(RadioCHN(bbInt(SelectedItem->state2)));
								}
							}

							AASetFont(Font4);
							AAText(x + 97, y + 16, bbStr(bbInt(SelectedItem->state2 + 1.0f)), 1, 1);
						}

						AASetFont(Font3);
						if (strtemp != "") {
							strtemp = Right(Left(strtemp, MilliSecs2() / 300 % Len(strtemp)), 10);
							AAText(x + 32, y + 33, strtemp);
						}

						AASetFont(Font1);
					}
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "cigarette") {
				// [Block]
				if (CanUseItem(0, 0, 1)) {
					if (bbEq(SelectedItem->state, 0.0f)) {
						SelectedItem->state = 1.0f; // before the switch: cases 3 and 6 delete the item
						switch (Rand(6)) {
							case 1: {
								Msg = Chr(34) + "I don't have anything to light it with. Umm, what about that... Nevermind." + Chr(34);
								break;
							}
							case 2: {
								Msg = "You are unable to get lit.";
								break;
							}
							case 3: {
								Msg = Chr(34) + "I quit that a long time ago." + Chr(34);
								RemoveItem(SelectedItem);
								break;
							}
							case 4: {
								Msg = Chr(34) + "Even if I wanted one, I have nothing to light it with." + Chr(34);
								break;
							}
							case 5: {
								Msg = Chr(34) + "Could really go for one now... Wish I had a lighter." + Chr(34);
								break;
							}
							case 6: {
								Msg = Chr(34) + "Don't plan on starting, even at a time like this." + Chr(34);
								RemoveItem(SelectedItem);
								break;
							}
						}
					} else {
						Msg = "You are unable to get lit.";
					}

					MsgTimer = 350.0f;
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "420") {
				// [Block]
				if (CanUseItem(0, 0, 1)) {
					if (Wearing714 == 1) {
						Msg = Chr(34) + "DUDE WTF THIS SHIT DOESN'T EVEN WORK" + Chr(34);
					} else {
						Msg = Chr(34) + "MAN DATS SUM GOOD ASS SHIT" + Chr(34);
						Injuries = Max(Injuries - 0.5f, 0.0f);
						BlurTimer = 500.0f;
						GiveAchievement(Achv420);
						PlaySound_Strict(LoadTempSound("SFX\\Music\\420J.ogg"));
					}
					MsgTimer = 350.0f;
					RemoveItem(SelectedItem);
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "420s") {
				// [Block]
				if (CanUseItem(0, 0, 1)) {
					if (Wearing714 == 1) {
						Msg = Chr(34) + "DUDE WTF THIS SHIT DOESN'T EVEN WORK" + Chr(34);
					} else {
						DeathMSG = "Subject D-9341 found in a comatose state in [DATA REDACTED]. The subject was holding what appears to be a cigarette while smiling widely. ";
						DeathMSG += "Chemical analysis of the cigarette has been inconclusive, although it seems to contain a high concentration of an unidentified chemical ";
						DeathMSG += "whose molecular structure is remarkably similar to that of tetrahydrocannabinol.";
						Msg = Chr(34) + "UH WHERE... WHAT WAS I DOING AGAIN... MAN I NEED TO TAKE A NAP..." + Chr(34);
						KillTimer = -1.0f;
					}
					MsgTimer = 420.0f;
					RemoveItem(SelectedItem);
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "scp714") {
				// [Block]
				if (Wearing714 == 1) {
					Msg = "You removed the ring.";
					Wearing714 = 0;
				} else {
					GiveAchievement(Achv714);
					Msg = "You put on the ring.";
					Wearing714 = 1;
				}
				MsgTimer = 350.0f;
				SelectedItem = nullptr;
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "hazmatsuit" || SelectedItem->itemtemplate->tempname == "hazmatsuit2" || SelectedItem->itemtemplate->tempname == "hazmatsuit3") {
				// [Block]
				if (WearingVest == 0) {
					CurrSpeed = CurveValue(0.0f, CurrSpeed, 5.0f);

					DrawImage(SelectedItem->itemtemplate->invimg, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));

					width = 300;
					height = 20;
					x = (GraphicWidth >> 1) - (width >> 1);
					y = (GraphicHeight >> 1) + 80;
					Rect(x, y, width + 4, height, 0);
					for (i = 1; i <= bbInt(float(width - 2) * (SelectedItem->state / 100.0f) / 10.0f); i++) {
						DrawImage(BlinkMeterIMG, x + 3 + 10 * (i - 1), y + 3);
					}

					SelectedItem->state = Min(SelectedItem->state + FPSfactor / 4.0f, 100.0f);

					if (bbEq(SelectedItem->state, 100.0f)) {
						if (WearingHazmat > 0) {
							Msg = "You removed the hazmat suit.";
							WearingHazmat = 0;
							DropItem(SelectedItem);
						} else {
							if (SelectedItem->itemtemplate->tempname == "hazmatsuit") {
								// Msg = "Hazmat1."
								WearingHazmat = 1;
							} else if (SelectedItem->itemtemplate->tempname == "hazmatsuit2") {
								// Msg = "Hazmat2."
								WearingHazmat = 2;
							} else {
								// Msg = "Hazmat3."
								WearingHazmat = 3;
							}
							if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
							Msg = "You put on the hazmat suit.";
							if (WearingNightVision) CameraFogFar = StoredCameraFogFar;
							WearingGasMask = 0;
							WearingNightVision = 0;
						}
						SelectedItem->state = 0.0f;
						MsgTimer = 350.0f;
						SelectedItem = nullptr;
					}
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "vest" || SelectedItem->itemtemplate->tempname == "finevest") {
				// [Block]
				CurrSpeed = CurveValue(0.0f, CurrSpeed, 5.0f);

				DrawImage(SelectedItem->itemtemplate->invimg, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));

				width = 300;
				height = 20;
				x = (GraphicWidth >> 1) - (width >> 1);
				y = (GraphicHeight >> 1) + 80;
				Rect(x, y, width + 4, height, 0);
				for (i = 1; i <= bbInt(float(width - 2) * (SelectedItem->state / 100.0f) / 10.0f); i++) {
					DrawImage(BlinkMeterIMG, x + 3 + 10 * (i - 1), y + 3);
				}

				SelectedItem->state = Min(SelectedItem->state + FPSfactor / (2.0f + 0.5f * float(SelectedItem->itemtemplate->tempname == "finevest")), 100.0f);

				if (bbEq(SelectedItem->state, 100.0f)) {
					if (WearingVest > 0) {
						Msg = "You removed the vest.";
						WearingVest = 0;
						DropItem(SelectedItem);
					} else {
						if (SelectedItem->itemtemplate->tempname == "vest") {
							Msg = "You put on the vest and feel slightly encumbered.";
							WearingVest = 1;
						} else {
							Msg = "You put on the vest and feel heavily encumbered.";
							WearingVest = 2;
						}
						if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
					}
					SelectedItem->state = 0.0f;
					MsgTimer = 350.0f;
					SelectedItem = nullptr;
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "gasmask" || SelectedItem->itemtemplate->tempname == "supergasmask" || SelectedItem->itemtemplate->tempname == "gasmask3") {
				// [Block]
				if (Wearing1499 == 0 && WearingHazmat == 0) {
					if (WearingGasMask) {
						Msg = "You removed the gas mask.";
					} else {
						if (SelectedItem->itemtemplate->tempname == "supergasmask") {
							Msg = "You put on the gas mask and you can breathe easier.";
						} else {
							Msg = "You put on the gas mask.";
						}
						if (WearingNightVision) CameraFogFar = StoredCameraFogFar;
						WearingNightVision = 0;
						WearingGasMask = 0;
					}
					if (SelectedItem->itemtemplate->tempname == "gasmask3") {
						if (WearingGasMask == 0) {
							WearingGasMask = 3;
						} else {
							WearingGasMask = 0;
						}
					} else if (SelectedItem->itemtemplate->tempname == "supergasmask") {
						if (WearingGasMask == 0) {
							WearingGasMask = 2;
						} else {
							WearingGasMask = 0;
						}
					} else {
						WearingGasMask = !WearingGasMask;
					}
				} else if (Wearing1499 > 0) {
					Msg = "You need to take off SCP-1499 in order to put on the gas mask.";
				} else {
					Msg = "You need to take off the hazmat suit in order to put on the gas mask.";
				}
				SelectedItem = nullptr;
				MsgTimer = 350.0f;
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "navigator" || SelectedItem->itemtemplate->tempname == "nav") {
				// [Block]

				if (SelectedItem->itemtemplate->img == 0) {
					SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);
					MaskImage(SelectedItem->itemtemplate->img, 255, 0, 255);
				}

				if (SelectedItem->state <= 100.0f) SelectedItem->state = Max(0.0f, SelectedItem->state - FPSfactor * 0.005f);

				x = bbInt(float(GraphicWidth) - float(ImageWidth(SelectedItem->itemtemplate->img)) * 0.5f + 20.0f);
				y = bbInt(float(GraphicHeight) - float(ImageHeight(SelectedItem->itemtemplate->img)) * 0.4f - 85.0f);
				width = 287;
				height = 256;

				int PlayerX = 0, PlayerZ = 0;

				DrawImage(SelectedItem->itemtemplate->img, x - (ImageWidth(SelectedItem->itemtemplate->img) >> 1), y - (ImageHeight(SelectedItem->itemtemplate->img) >> 1) + 85);

				AASetFont(Font3);

				int NavWorks = 1;
				if (PlayerRoom->RoomTemplate->Name == "pocketdimension" || PlayerRoom->RoomTemplate->Name == "dimension1499") {
					NavWorks = 0;
				} else if (PlayerRoom->RoomTemplate->Name == "room860") {
					for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
						if (e->EventName == "room860") {
							if (bbEq(e->EventState, 1.0f)) {
								NavWorks = 0;
							}
							break;
						}
					}
				}

				if (!NavWorks) {
					if (MilliSecs2() % 1000 > 300) {
						Color(200, 0, 0);
						AAText(x, y + (height >> 1) - 80, "ERROR 06", 1);
						AAText(x, y + (height >> 1) - 60, "LOCATION UNKNOWN", 1);
					}
				} else {
					if ((SelectedItem->state > 0.0f) & (Rnd(CoffinDistance + 15.0f) > 1.0f || PlayerRoom->RoomTemplate->Name != "coffin")) {
						PlayerX = bbInt(Floor((EntityX(PlayerRoom->obj) + 8.0f) / 8.0f + 0.5f));
						PlayerZ = bbInt(Floor((EntityZ(PlayerRoom->obj) + 8.0f) / 8.0f + 0.5f));

						SetBuffer(ImageBuffer(NavBG));
						int xx = x - (ImageWidth(SelectedItem->itemtemplate->img) >> 1);
						int yy = y - (ImageHeight(SelectedItem->itemtemplate->img) >> 1) + 85;
						DrawImage(SelectedItem->itemtemplate->img, xx, yy);

						x = bbInt(float(x - 12) + std::fmod(EntityX(Collider) - 4.0f + 8.0f, 8.0f) * 3.0f);
						y = bbInt(float(y + 12) - std::fmod(EntityZ(Collider) - 4.0f + 8.0f, 8.0f) * 3.0f);
						for (x2 = Max(0.0f, float(PlayerX - 6)); x2 <= Min(float(MapWidth), float(PlayerX + 6)); x2 += 1.0f) {
							for (z2 = Max(0.0f, float(PlayerZ - 6)); z2 <= Min(float(MapHeight), float(PlayerZ + 6)); z2 += 1.0f) {
								if ((CoffinDistance > 16.0f) | (Rnd(16.0f) < CoffinDistance)) {
									if (MapTemp(bbInt(x2), bbInt(z2)) > 0 && (MapFound(bbInt(x2), bbInt(z2)) > 0 || SelectedItem->itemtemplate->name == "S-NAV 310 Navigator" || SelectedItem->itemtemplate->name == "S-NAV Navigator Ultimate")) {
										int drawx = bbInt(float(x) + (float(PlayerX - 1) - x2) * 24.0f), drawy = bbInt(float(y) - (float(PlayerZ - 1) - z2) * 24.0f);

										if (x2 + 1.0f <= double(MapWidth)) {
											if (MapTemp(bbInt(x2 + 1.0f), bbInt(z2)) == 0) {
												DrawImage(NavImages(3), drawx - 12, drawy - 12);
											}
										} else {
											DrawImage(NavImages(3), drawx - 12, drawy - 12);
										}
										if (x2 - 1.0f >= 0.0f) {
											if (MapTemp(bbInt(x2 - 1.0f), bbInt(z2)) == 0) {
												DrawImage(NavImages(1), drawx - 12, drawy - 12);
											}
										} else {
											DrawImage(NavImages(1), drawx - 12, drawy - 12);
										}
										if (z2 - 1.0f >= 0.0f) {
											if (MapTemp(bbInt(x2), bbInt(z2 - 1.0f)) == 0) {
												DrawImage(NavImages(0), drawx - 12, drawy - 12);
											}
										} else {
											DrawImage(NavImages(0), drawx - 12, drawy - 12);
										}
										if (z2 + 1.0f <= double(MapHeight)) {
											if (MapTemp(bbInt(x2), bbInt(z2 + 1.0f)) == 0) {
												DrawImage(NavImages(2), drawx - 12, drawy - 12);
											}
										} else {
											DrawImage(NavImages(2), drawx - 12, drawy - 12);
										}
									}
								}
							}
						}

						SetBuffer(BackBuffer());
						DrawImageRect(NavBG, xx + 80, yy + 70, xx + 80, yy + 70, 270, 230);
						Color(30, 30, 30);
						if (SelectedItem->itemtemplate->name == "S-NAV Navigator") Color(100, 0, 0);
						Rect(xx + 80, yy + 70, 270, 230, 0);

						x = bbInt(float(GraphicWidth) - float(ImageWidth(SelectedItem->itemtemplate->img)) * 0.5f + 20.0f);
						y = bbInt(float(GraphicHeight) - float(ImageHeight(SelectedItem->itemtemplate->img)) * 0.4f - 85.0f);

						if (SelectedItem->itemtemplate->name == "S-NAV Navigator") {
							Color(100, 0, 0);
						} else {
							Color(30, 30, 30);
						}
						if (MilliSecs2() % 1000 > 300) {
							if (SelectedItem->itemtemplate->name != "S-NAV 310 Navigator" && SelectedItem->itemtemplate->name != "S-NAV Navigator Ultimate") {
								AAText(x - (width >> 1) + 10, y - (height >> 1) + 10, "MAP DATABASE OFFLINE");
							}

							yawvalue = EntityYaw(Collider) - 90.0f;
							x1 = bbInt(float(x) + Cos(yawvalue) * 6.0f);
							y1 = bbInt(float(y) - Sin(yawvalue) * 6.0f);
							x2 = float(x) + Cos(yawvalue - 140.0f) * 5.0f;
							y2 = float(y) - Sin(yawvalue - 140.0f) * 5.0f;
							x3 = bbInt(float(x) + Cos(yawvalue + 140.0f) * 5.0f);
							y3 = bbInt(float(y) - Sin(yawvalue + 140.0f) * 5.0f);

							Line(x1, y1, bbInt(x2), bbInt(y2));
							Line(x1, y1, x3, y3);
							Line(bbInt(x2), bbInt(y2), x3, y3);
						}

						int SCPs_found = 0;
						if ((SelectedItem->itemtemplate->name == "S-NAV Navigator Ultimate") & (MilliSecs2() % 600 < 400)) {
							if (Curr173 != nullptr) {
								dist = EntityDistance(Camera, Curr173->obj);
								dist = Ceil(dist / 8.0f) * 8.0f;
								if (dist < 8.0f * 4.0f) {
									Color(100, 0, 0);
									Oval(bbInt(float(x) - dist * 3.0f), bbInt(float(y - 7) - dist * 3.0f), bbInt(dist * 3.0f * 2.0f), bbInt(dist * 3.0f * 2.0f), 0);
									AAText(x - (width >> 1) + 10, y - (height >> 1) + 30, "SCP-173");
									SCPs_found++;
								}
							}
							if (Curr106 != nullptr) {
								dist = EntityDistance(Camera, Curr106->obj);
								if (dist < 8.0f * 4.0f) {
									Color(100, 0, 0);
									Oval(bbInt(float(x) - dist * 1.5f), bbInt(float(y - 7) - dist * 1.5f), bbInt(dist * 3.0f), bbInt(dist * 3.0f), 0);
									AAText(x - (width >> 1) + 10, y - (height >> 1) + 30 + 20 * SCPs_found, "SCP-106");
									SCPs_found++;
								}
							}
							if (Curr096 != nullptr) {
								dist = EntityDistance(Camera, Curr096->obj);
								if (dist < 8.0f * 4.0f) {
									Color(100, 0, 0);
									Oval(bbInt(float(x) - dist * 1.5f), bbInt(float(y - 7) - dist * 1.5f), bbInt(dist * 3.0f), bbInt(dist * 3.0f), 0);
									AAText(x - (width >> 1) + 10, y - (height >> 1) + 30 + 20 * SCPs_found, "SCP-096");
									SCPs_found++;
								}
							}
							for (np = bbFirst<NPCs>(); np != nullptr; np = bbAfter(np)) {
								if (np->NPCtype == NPCtype049) {
									dist = EntityDistance(Camera, np->obj);
									if (dist < 8.0f * 4.0f) {
										if (!np->HideFromNVG) {
											Color(100, 0, 0);
											Oval(bbInt(float(x) - dist * 1.5f), bbInt(float(y - 7) - dist * 1.5f), bbInt(dist * 3.0f), bbInt(dist * 3.0f), 0);
											AAText(x - (width >> 1) + 10, y - (height >> 1) + 30 + 20 * SCPs_found, "SCP-049");
											SCPs_found++;
										}
									}
									break;
								}
							}
							if (PlayerRoom->RoomTemplate->Name == "coffin") {
								if (CoffinDistance < 8.0f) {
									dist = Rnd(4.0f, 8.0f);
									Color(100, 0, 0);
									Oval(bbInt(float(x) - dist * 1.5f), bbInt(float(y - 7) - dist * 1.5f), bbInt(dist * 3.0f), bbInt(dist * 3.0f), 0);
									AAText(x - (width >> 1) + 10, y - (height >> 1) + 30 + 20 * SCPs_found, "SCP-895");
								}
							}
						}

						Color(30, 30, 30);
						if (SelectedItem->itemtemplate->name == "S-NAV Navigator") Color(100, 0, 0);
						if (SelectedItem->state <= 100.0f) {
							// AAText (x - width/2 + 10, y - height/2 + 10, "BATTERY")
							// xtemp = x - width/2 + 10
							// ytemp = y - height/2 + 30
							// Line xtemp, ytemp, xtemp+20, ytemp
							// Line xtemp, ytemp+100, xtemp+20, ytemp+100
							// Line xtemp, ytemp, xtemp, ytemp+100
							// Line xtemp+20, ytemp, xtemp+20, ytemp+100
							//
							// AASetFont Font4
							// For i = 1 To Ceil(SelectedItem\state / 10.0)
							//	AAText (xtemp+11, ytemp+i*10-26, "-", True)
							//	;Rect(x - width/2, y+i*15, 40 - i * 6, 5, Ceil(SelectedItem\state / 20.0) > 4 - i)
							// Next
							// AASetFont Font3

							xtemp = x - (width >> 1) + 196;
							ytemp = y - (height >> 1) + 10;
							Rect(xtemp, ytemp, 80, 20, 0);

							for (i = 1; i <= bbInt(Ceil(SelectedItem->state / 10.0f)); i++) {
								DrawImage(NavImages(4), xtemp + i * 8 - 6, ytemp + 4);
							}

							AASetFont(Font3);
						}
					}
				}
				// [End Block]
				// new Items in SCP:CB 1.3
			} else if (SelectedItem->itemtemplate->tempname == "scp1499" || SelectedItem->itemtemplate->tempname == "super1499") {
				// [Block]
				if (WearingHazmat > 0) {
					Msg = "You are not able to wear SCP-1499 and a hazmat suit at the same time.";
					MsgTimer = 350.0f;
					SelectedItem = nullptr;
					return;
				}

				CurrSpeed = CurveValue(0.0f, CurrSpeed, 5.0f);

				DrawImage(SelectedItem->itemtemplate->invimg, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));

				width = 300;
				height = 20;
				x = (GraphicWidth >> 1) - (width >> 1);
				y = (GraphicHeight >> 1) + 80;
				Rect(x, y, width + 4, height, 0);
				for (i = 1; i <= bbInt(float(width - 2) * (SelectedItem->state / 100.0f) / 10.0f); i++) {
					DrawImage(BlinkMeterIMG, x + 3 + 10 * (i - 1), y + 3);
				}

				SelectedItem->state = Min(SelectedItem->state + FPSfactor, 100.0f);

				if (bbEq(SelectedItem->state, 100.0f)) {
					if (Wearing1499 > 0) {
						// Msg = "1499remove."
						Wearing1499 = 0;
						// DropItem(SelectedItem)
						if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
					} else {
						if (SelectedItem->itemtemplate->tempname == "scp1499") {
							// Msg = "scp1499."
							Wearing1499 = 1;
						} else {
							// Msg = "super1499."
							Wearing1499 = 2;
						}
						if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
						GiveAchievement(Achv1499);
						if (WearingNightVision) CameraFogFar = StoredCameraFogFar;
						WearingGasMask = 0;
						WearingNightVision = 0;
						for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
							if (r->RoomTemplate->Name == "dimension1499") {
								BlinkTimer = -1.0f;
								NTF_1499PrevRoom = PlayerRoom;
								NTF_1499PrevX = EntityX(Collider);
								NTF_1499PrevY = EntityY(Collider);
								NTF_1499PrevZ = EntityZ(Collider);

								if (bbEq(NTF_1499X, 0.0f) && bbEq(NTF_1499Y, 0.0f) && bbEq(NTF_1499Z, 0.0f)) {
									PositionEntity(Collider, r->x + 6086.0f * RoomScale, r->y + 304.0f * RoomScale, r->z + 2292.5f * RoomScale);
									RotateEntity(Collider, 0.0f, 90.0f, 0.0f, 1);
								} else {
									PositionEntity(Collider, NTF_1499X, NTF_1499Y + 0.05f, NTF_1499Z);
								}
								ResetEntity(Collider);
								UpdateDoors();
								UpdateRooms();
								for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
									it->disttimer = 0.0f;
								}
								PlayerRoom = r;
								PlaySound_Strict(LoadTempSound("SFX\\SCP\\1499\\Enter.ogg"));
								NTF_1499X = 0.0f;
								NTF_1499Y = 0.0f;
								NTF_1499Z = 0.0f;
								if (Curr096 != nullptr) {
									if (Curr096->SoundChn != 0) {
										SetStreamVolume_Strict(Curr096->SoundChn, 0.0f);
									}
								}
								for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
									if (e->EventName == "dimension1499") {
										if (EntityDistance(e->room->obj, Collider) > 8300.0f * RoomScale) {
											if (e->EventState2 < 5.0f) {
												e->EventState2 += 1.0f;
											}
										}
										break;
									}
								}
								break;
							}
						}
					}
					SelectedItem->state = 0.0f;
					// MsgTimer = 70 * 5
					SelectedItem = nullptr;
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "badge") {
				// [Block]
				if (SelectedItem->itemtemplate->img == 0) {
					SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);
					// SelectedItem\itemtemplate\img = ResizeImage2(SelectedItem\itemtemplate\img, ImageWidth(SelectedItem\itemtemplate\img) * MenuScale, ImageHeight(SelectedItem\itemtemplate\img) * MenuScale)

					MaskImage(SelectedItem->itemtemplate->img, 255, 0, 255);
				}

				DrawImage(SelectedItem->itemtemplate->img, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->img) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->img) >> 1));

				if (bbEq(SelectedItem->state, 0.0f)) {
					PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\NostalgiaCancer" + bbStr(Rand(6, 10)) + ".ogg"));
					if (SelectedItem->itemtemplate->name == "Old Badge") {
						Msg = Chr(34) + "Huh? This guy looks just like me!" + Chr(34);
						MsgTimer = 700.0f;
					}

					SelectedItem->state = 1.0f;
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "key") {
				// [Block]
				if (bbEq(SelectedItem->state, 0.0f)) {
					PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\NostalgiaCancer" + bbStr(Rand(6, 10)) + ".ogg"));

					Msg = Chr(34) + "Isn't this the key to that old shack? The one where I... No, it can't be." + Chr(34);
					MsgTimer = 700.0f;
				}

				SelectedItem->state = 1.0f;
				SelectedItem = nullptr;
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "oldpaper") {
				// [Block]
				if (SelectedItem->itemtemplate->img == 0) {
					SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);
					SelectedItem->itemtemplate->img = ResizeImage2(SelectedItem->itemtemplate->img, bbInt(float(ImageWidth(SelectedItem->itemtemplate->img)) * MenuScale), bbInt(float(ImageHeight(SelectedItem->itemtemplate->img)) * MenuScale));

					MaskImage(SelectedItem->itemtemplate->img, 255, 0, 255);
				}

				DrawImage(SelectedItem->itemtemplate->img, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->img) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->img) >> 1));

				if (bbEq(SelectedItem->state, 0.0f)) {
					if (SelectedItem->itemtemplate->name == "Disciplinary Hearing DH-S-4137-17092") {
						BlurTimer = 1000.0f;

						Msg = Chr(34) + "Why does this seem so familiar?" + Chr(34);
						MsgTimer = 700.0f;
						PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\NostalgiaCancer" + bbStr(Rand(6, 10)) + ".ogg"));
						SelectedItem->state = 1.0f;
					}
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "coin") {
				// [Block]
				if (bbEq(SelectedItem->state, 0.0f)) {
					PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\NostalgiaCancer" + bbStr(Rand(1, 5)) + ".ogg"));
				}

				Msg = "";

				SelectedItem->state = 1.0f;
				DrawImage(SelectedItem->itemtemplate->invimg, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "scp427") {
				// [Block]
				if (I_427->Using == 1) {
					Msg = "You closed the locket.";
					I_427->Using = 0;
				} else {
					GiveAchievement(Achv427);
					Msg = "You opened the locket.";
					I_427->Using = 1;
				}
				MsgTimer = 350.0f;
				SelectedItem = nullptr;
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "pill") {
				// [Block]
				if (CanUseItem(0, 0, 1)) {
					Msg = "You swallowed the pill.";
					MsgTimer = 490.0f;

					RemoveItem(SelectedItem);
					SelectedItem = nullptr;
				}
				// [End Block]
			} else if (SelectedItem->itemtemplate->tempname == "scp500death") {
				// [Block]
				if (CanUseItem(0, 0, 1)) {
					Msg = "You swallowed the pill.";
					MsgTimer = 490.0f;

					if (I_427->Timer < 25200.0f) {
						I_427->Timer = 25200.0f;
					}

					RemoveItem(SelectedItem);
					SelectedItem = nullptr;
				}
				// [End Block]
			} else {
				// [Block]
				// check if the item is an inventory-type object
				if (SelectedItem->invSlots > 0) {
					DoubleClick = 0;
					MouseHit1 = 0;
					MouseDown1 = 0;
					LastMouseHit1 = 0;
					OtherOpen = SelectedItem;
					SelectedItem = nullptr;
				}

				// [End Block]
			}

			if (SelectedItem != nullptr) {
				if (SelectedItem->itemtemplate->img != 0) {
					IN = SelectedItem->itemtemplate->tempname;
					if (IN == "paper" || IN == "badge" || IN == "oldpaper" || IN == "ticket") {
						for (a_it = bbFirst<Items>(); a_it != nullptr; a_it = bbAfter(a_it)) {
							if (a_it != SelectedItem) {
								std::string IN2 = a_it->itemtemplate->tempname;
								if (IN2 == "paper" || IN2 == "badge" || IN2 == "oldpaper" || IN2 == "ticket") {
									if (a_it->itemtemplate->img != 0) {
										if (a_it->itemtemplate->img != SelectedItem->itemtemplate->img) {
											FreeImage(a_it->itemtemplate->img);
											a_it->itemtemplate->img = 0;
										}
									}
								}
							}
						}
					}
				}
			}

			if (MouseHit2) {
				EntityAlpha(Dark, 0.0f);

				IN = SelectedItem->itemtemplate->tempname;
				if (IN == "scp1025") {
					if (SelectedItem->itemtemplate->img != 0) FreeImage(SelectedItem->itemtemplate->img);
					SelectedItem->itemtemplate->img = 0;
				} else if (IN == "firstaid" || IN == "finefirstaid" || IN == "firstaid2") {
					SelectedItem->state = 0.0f;
				} else if (IN == "vest" || IN == "finevest") {
					SelectedItem->state = 0.0f;
					if (!WearingVest) {
						DropItem(SelectedItem, 0);
					}
				} else if (IN == "hazmatsuit" || IN == "hazmatsuit2" || IN == "hazmatsuit3") {
					SelectedItem->state = 0.0f;
					if (!WearingHazmat) {
						DropItem(SelectedItem, 0);
					}
				} else if (IN == "scp1499" || IN == "super1499") {
					SelectedItem->state = 0.0f;
					// If (Not Wearing1499)
					//	DropItem(SelectedItem,False)
					// EndIf
				}

				if (SelectedItem->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(SelectedItem->itemtemplate->sound));
				SelectedItem = nullptr;
			}
		}
	}

	if (SelectedItem == nullptr) {
		for (i = 0; i <= 6; i++) {
			if (RadioCHN(i) != 0) {
				if (ChannelPlaying(RadioCHN(i))) PauseChannel(RadioCHN(i));
			}
		}
	}

	for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
		if (it != SelectedItem) {
			if (it->itemtemplate->tempname == "firstaid" || it->itemtemplate->tempname == "finefirstaid" || it->itemtemplate->tempname == "firstaid2" || it->itemtemplate->tempname == "vest" || it->itemtemplate->tempname == "finevest" || it->itemtemplate->tempname == "hazmatsuit" || it->itemtemplate->tempname == "hazmatsuit2" || it->itemtemplate->tempname == "hazmatsuit3" || it->itemtemplate->tempname == "scp1499" || it->itemtemplate->tempname == "super1499") {
				it->state = 0.0f;
			}
		}
	}

	if (PrevInvOpen & int(!InvOpen)) MoveMouse(viewport_center_x, viewport_center_y);

	CatchErrors("DrawGUI");
}

void DrawMenu() {
	int i = 0, key = 0, z = 0;
	bbRef<AAFont> font;
	bbRef<Rooms> r;
	CatchErrors("Uncaught (DrawMenu)");

	int x = 0, y = 0, width = 0, height = 0;
	if (api_GetFocus() == 0) { // Game is out of focus -> pause the game
		if (!Using294) {
			MenuOpen = 1;
			PauseSounds();
		}
		Delay(1000); // Reduce the CPU take while game is not in focus
	}
	if (MenuOpen) {
		// DebugLog AchievementsMenu+"|"+OptionsMenu+"|"+QuitMSG

		if (PlayerRoom->RoomTemplate->Name != "exit1" && PlayerRoom->RoomTemplate->Name != "gatea") {
			if (bbEq(StopHidingTimer, 0.0f)) {
				if ((EntityDistance(Curr173->Collider, Collider) < 4.0f) | (EntityDistance(Curr106->Collider, Collider) < 4.0f)) {
					StopHidingTimer = 1.0f;
				}
			} else if (StopHidingTimer < 40.0f) {
				if (KillTimer >= 0.0f) {
					StopHidingTimer += FPSfactor2; // FPSfactor is 0 while the menu is open

					if (StopHidingTimer >= 40.0f) {
						PlaySound_Strict(HorrorSFX(15));
						Msg = "STOP HIDING";
						MsgTimer = 420.0f;
						MenuOpen = 0;
						ResumeSounds(); // as the Resume button does
						MouseXSpeed();
						MouseYSpeed();
						MouseZSpeed();
						mouse_x_speed_1 = 0.0f;
						mouse_y_speed_1 = 0.0f;
						return;
					}
				}
			}
		}

		InvOpen = 0;

		width = ImageWidth(PauseMenuIMG);
		height = ImageHeight(PauseMenuIMG);
		x = (GraphicWidth >> 1) - (width >> 1);
		y = (GraphicHeight >> 1) - (height >> 1);

		DrawImage(PauseMenuIMG, x, y);

		Color(255, 255, 255);

		x = bbInt(float(x) + 132.0f * MenuScale);
		y = bbInt(float(y) + 122.0f * MenuScale);

		if (!MouseDown1) {
			OnSliderID = 0;
		}

		if (AchievementsMenu > 0) {
			AASetFont(Font2);
			AAText(x, bbInt(float(y) - 77.0f * MenuScale), "ACHIEVEMENTS", 0, 1);
			AASetFont(Font1);
		} else if (OptionsMenu > 0) {
			AASetFont(Font2);
			AAText(x, bbInt(float(y) - 77.0f * MenuScale), "OPTIONS", 0, 1);
			AASetFont(Font1);
		} else if (QuitMSG > 0) {
			AASetFont(Font2);
			AAText(x, bbInt(float(y) - 77.0f * MenuScale), "QUIT?", 0, 1);
			AASetFont(Font1);
		} else if (KillTimer >= 0.0f) {
			AASetFont(Font2);
			AAText(x, bbInt(float(y) - 77.0f * MenuScale), "PAUSED", 0, 1);
			AASetFont(Font1);
		} else {
			AASetFont(Font2);
			AAText(x, bbInt(float(y) - 77.0f * MenuScale), "YOU DIED", 0, 1);
			AASetFont(Font1);
		}

		int AchvXIMG = bbInt(float(x) + 22.0f * MenuScale);
		float scale = float(GraphicHeight) / 768.0f;
		int SeparationConst = bbInt(76.0f * scale);
		int imgsize = 64;

		if (AchievementsMenu <= 0 && OptionsMenu <= 0 && QuitMSG <= 0) {
			AASetFont(Font1);
			AAText(x, y, "Difficulty: " + SelectedDifficulty->name);
			AAText(x, bbInt(float(y) + 20.0f * MenuScale), "Save: " + CurrSave);
			AAText(x, bbInt(float(y) + 40.0f * MenuScale), "Map seed: " + RandomSeed);
		} else if (AchievementsMenu <= 0 && OptionsMenu > 0 && QuitMSG <= 0 && KillTimer >= 0.0f) {
			if (DrawButton(bbInt(float(x) + 101.0f * MenuScale), bbInt(float(y) + 390.0f * MenuScale), bbInt(230.0f * MenuScale), bbInt(60.0f * MenuScale), "Back")) {
				AchievementsMenu = 0;
				OptionsMenu = 0;
				QuitMSG = 0;
				MouseHit1 = 0;
				SaveOptionsINI();

				AntiAlias(Opt_AntiAlias);
				TextureLodBias(TextureFloat);
			}

			Color(0, 255, 0);
			if (OptionsMenu == 1) {
				Rect(bbInt(float(x) - 10.0f * MenuScale), bbInt(float(y) - 5.0f * MenuScale), bbInt(110.0f * MenuScale), bbInt(40.0f * MenuScale), 1);
			} else if (OptionsMenu == 2) {
				Rect(bbInt(float(x) + 100.0f * MenuScale), bbInt(float(y) - 5.0f * MenuScale), bbInt(110.0f * MenuScale), bbInt(40.0f * MenuScale), 1);
			} else if (OptionsMenu == 3) {
				Rect(bbInt(float(x) + 210.0f * MenuScale), bbInt(float(y) - 5.0f * MenuScale), bbInt(110.0f * MenuScale), bbInt(40.0f * MenuScale), 1);
			} else if (OptionsMenu == 4) {
				Rect(bbInt(float(x) + 320.0f * MenuScale), bbInt(float(y) - 5.0f * MenuScale), bbInt(110.0f * MenuScale), bbInt(40.0f * MenuScale), 1);
			}

			if (DrawButton(bbInt(float(x) - 5.0f * MenuScale), y, bbInt(100.0f * MenuScale), bbInt(30.0f * MenuScale), "GRAPHICS", 0)) OptionsMenu = 1;
			if (DrawButton(bbInt(float(x) + 105.0f * MenuScale), y, bbInt(100.0f * MenuScale), bbInt(30.0f * MenuScale), "AUDIO", 0)) OptionsMenu = 2;
			if (DrawButton(bbInt(float(x) + 215.0f * MenuScale), y, bbInt(100.0f * MenuScale), bbInt(30.0f * MenuScale), "CONTROLS", 0)) OptionsMenu = 3;
			if (DrawButton(bbInt(float(x) + 325.0f * MenuScale), y, bbInt(100.0f * MenuScale), bbInt(30.0f * MenuScale), "ADVANCED", 0)) OptionsMenu = 4;

			float tx = float((GraphicWidth >> 1) + (width >> 1));
			float ty = float(y);
			float tw = 400.0f * MenuScale;
			float th = 150.0f * MenuScale;

			Color(255, 255, 255);
			switch (OptionsMenu) {
				case 1: { // Graphics
					AASetFont(Font1);
					// [Block]
					y = bbInt(float(y) + 50.0f * MenuScale);

					Color(100, 100, 100);
					AAText(x, y, "Enable bump mapping:");
					BumpEnabled = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), BumpEnabled, 1);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale)) & int(OnSliderID == 0)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "bump");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "VSync:");
					Vsync = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), Vsync);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale)) & int(OnSliderID == 0)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "vsync");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Anti-aliasing:");
					Opt_AntiAlias = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), Opt_AntiAlias);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale)) & int(OnSliderID == 0)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "antialias");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Enable room lights:");
					EnableRoomLights = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), EnableRoomLights);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale)) & int(OnSliderID == 0)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "roomlights");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					ScreenGamma = SlideBar(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + 6.0f * MenuScale), bbInt(100.0f * MenuScale), ScreenGamma * 50.0f) / 50.0f;
					Color(255, 255, 255);
					AAText(x, y, "Screen gamma");
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + 6.0f * MenuScale), bbInt(100.0f * MenuScale + 14.0f), 20) & int(OnSliderID == 0)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "gamma", ScreenGamma);
					}

					// y = y + 50*MenuScale

					y = bbInt(float(y) + 50.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Particle amount:");
					ParticleAmount = Slider3(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + 6.0f * MenuScale), bbInt(100.0f * MenuScale), ParticleAmount, 2, "MINIMAL", "REDUCED", "FULL");
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) - 6.0f * MenuScale), bbInt(100.0f * MenuScale + 14.0f), 20) & int(OnSliderID == 0) || OnSliderID == 2) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "particleamount", float(ParticleAmount));
					}

					y = bbInt(float(y) + 50.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Texture LOD Bias:");
					TextureDetails = Slider5(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + 6.0f * MenuScale), bbInt(100.0f * MenuScale), TextureDetails, 3, "0.8", "0.4", "0.0", "-0.4", "-0.8");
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
					TextureLodBias(TextureFloat);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) - 6.0f * MenuScale), bbInt(100.0f * MenuScale + 14.0f), 20) & int(OnSliderID == 0) || OnSliderID == 3) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th + 100.0f * MenuScale), "texquality");
					}

					y = bbInt(float(y) + 50.0f * MenuScale);
					Color(100, 100, 100);
					AAText(x, y, "Save textures in the VRAM:");
					EnableVRam = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), EnableVRam, 1);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale)) & int(OnSliderID == 0)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "vram");
					}

					// [End Block]
					break;
				}
				case 2: { // Audio
					AASetFont(Font1);
					// [Block]
					y = bbInt(float(y) + 50.0f * MenuScale);

					MusicVolume = SlideBar(bbInt(float(x) + 250.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(100.0f * MenuScale), MusicVolume * 100.0f) / 100.0f;
					Color(255, 255, 255);
					AAText(x, y, "Music volume:");
					if (MouseOn(bbInt(float(x) + 250.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(100.0f * MenuScale + 14.0f), 20)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "musicvol", MusicVolume);
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					PrevSFXVolume = SlideBar(bbInt(float(x) + 250.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(100.0f * MenuScale), PrevSFXVolume * 100.0f) / 100.0f;
					if (!DeafPlayer) SFXVolume = PrevSFXVolume;
					Color(255, 255, 255);
					AAText(x, y, "Sound volume:");
					if (MouseOn(bbInt(float(x) + 250.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(100.0f * MenuScale + 14.0f), 20)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "soundvol", PrevSFXVolume);
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(100, 100, 100);
					AAText(x, y, "Sound auto-release:");
					EnableSFXRelease = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), EnableSFXRelease, 1);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th + 220.0f * MenuScale), "sfxautorelease");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(100, 100, 100);
					AAText(x, y, "Enable user tracks:");
					EnableUserTracks = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), EnableUserTracks, 1);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "usertrack");
					}

					if (EnableUserTracks) {
						y = bbInt(float(y) + 30.0f * MenuScale);
						Color(255, 255, 255);
						AAText(x, y, "User track mode:");
						UserTrackMode = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), UserTrackMode);
						if (UserTrackMode) {
							AAText(x, bbInt(float(y) + 20.0f * MenuScale), "Repeat");
						} else {
							AAText(x, bbInt(float(y) + 20.0f * MenuScale), "Random");
						}
						if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
							DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "usertrackmode");
						}
						// DrawButton(x, y + 30 * MenuScale, 190 * MenuScale, 25 * MenuScale, "Scan for User Tracks",False)
						// If MouseOn(x,y+30*MenuScale,190*MenuScale,25*MenuScale)
						//	DrawOptionsTooltip(tx,ty,tw,th,"usertrackscan")
						// EndIf
					}
					// [End Block]
					break;
				}
				case 3: { // Controls
					AASetFont(Font1);
					// [Block]
					y = bbInt(float(y) + 50.0f * MenuScale);

					MouseSens = SlideBar(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(100.0f * MenuScale), (MouseSens + 0.5f) * 100.0f) / 100.0f - 0.5f;
					Color(255, 255, 255);
					AAText(x, y, "Mouse sensitivity:");
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(100.0f * MenuScale + 14.0f), 20)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "mousesensitivity", MouseSens);
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Invert mouse Y-axis:");
					InvertMouse = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), InvertMouse);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "mouseinvert");
					}

					y = bbInt(float(y) + 40.0f * MenuScale);

					MouseSmooth = SlideBar(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(100.0f * MenuScale), MouseSmooth * 50.0f) / 50.0f;
					Color(255, 255, 255);
					AAText(x, y, "Mouse smoothing:");
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) - 4.0f * MenuScale), bbInt(100.0f * MenuScale + 14.0f), 20)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "mousesmoothing", MouseSmooth);
					}

					Color(255, 255, 255);

					y = bbInt(float(y) + 30.0f * MenuScale);
					AAText(x, y, "Control configuration:");
					y = bbInt(float(y) + 10.0f * MenuScale);

					AAText(x, bbInt(float(y) + 20.0f * MenuScale), "Move Forward");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 20.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_UP), 255.0f))), 5);
					AAText(x, bbInt(float(y) + 40.0f * MenuScale), "Strafe Left");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 40.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_LEFT), 255.0f))), 3);
					AAText(x, bbInt(float(y) + 60.0f * MenuScale), "Move Backward");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 60.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_DOWN), 255.0f))), 6);
					AAText(x, bbInt(float(y) + 80.0f * MenuScale), "Strafe Right");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 80.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_RIGHT), 255.0f))), 4);

					AAText(x, bbInt(float(y) + 100.0f * MenuScale), "Manual Blink");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 100.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_BLINK), 255.0f))), 7);
					AAText(x, bbInt(float(y) + 120.0f * MenuScale), "Sprint");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 120.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_SPRINT), 255.0f))), 8);
					AAText(x, bbInt(float(y) + 140.0f * MenuScale), "Open/Close Inventory");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 140.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_INV), 255.0f))), 9);
					AAText(x, bbInt(float(y) + 160.0f * MenuScale), "Crouch");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 160.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_CROUCH), 255.0f))), 10);
					AAText(x, bbInt(float(y) + 180.0f * MenuScale), "Quick Save");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 180.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_SAVE), 255.0f))), 11);
					AAText(x, bbInt(float(y) + 200.0f * MenuScale), "Open/Close Console");
					InputBox(bbInt(float(x) + 200.0f * MenuScale), bbInt(float(y) + 200.0f * MenuScale), bbInt(100.0f * MenuScale), bbInt(20.0f * MenuScale), KeyName(bbInt(Min(float(KEY_CONSOLE), 255.0f))), 12);

					if (MouseOn(x, y, bbInt(300.0f * MenuScale), bbInt(220.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "controls");
					}

					for (i = 0; i <= 227; i++) {
						if (KeyHit(i)) {
							key = i;
							break;
						}
					}
					if (key != 0) {
						switch (SelectedInputBox) {
							case 3: {
								KEY_LEFT = key;
								break;
							}
							case 4: {
								KEY_RIGHT = key;
								break;
							}
							case 5: {
								KEY_UP = key;
								break;
							}
							case 6: {
								KEY_DOWN = key;
								break;
							}
							case 7: {
								KEY_BLINK = key;
								break;
							}
							case 8: {
								KEY_SPRINT = key;
								break;
							}
							case 9: {
								KEY_INV = key;
								break;
							}
							case 10: {
								KEY_CROUCH = key;
								break;
							}
							case 11: {
								KEY_SAVE = key;
								break;
							}
							case 12: {
								KEY_CONSOLE = key;
								break;
							}
						}
						SelectedInputBox = 0;
					}
					// [End Block]
					break;
				}
				case 4: { // Advanced
					AASetFont(Font1);
					// [Block]
					y = bbInt(float(y) + 50.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Show HUD:");
					HUDenabled = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), HUDenabled);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "hud");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Enable console:");
					CanOpenConsole = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), CanOpenConsole);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "consoleenable");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Open console on error:");
					ConsoleOpening = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), ConsoleOpening);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "consoleerror");
					}

					y = bbInt(float(y) + 50.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Achievement popups:");
					AchvMSGenabled = DrawTick(bbInt(float(x) + 270.0f * MenuScale), y, AchvMSGenabled);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "achpopup");
					}

					y = bbInt(float(y) + 50.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Show FPS:");
					ShowFPS = DrawTick(bbInt(float(x) + 270.0f * MenuScale), y, ShowFPS);
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "showfps");
					}

					y = bbInt(float(y) + 30.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Framelimit:");

					Color(255, 255, 255);
					if (DrawTick(bbInt(float(x) + 270.0f * MenuScale), y, CurrFrameLimit > 0.0f)) {
						// CurrFrameLimit# = (SlideBar(x + 150*MenuScale, y+30*MenuScale, 100*MenuScale, CurrFrameLimit#*50.0)/50.0)
						// CurrFrameLimit = Max(CurrFrameLimit, 0.1)
						// Framelimit% = CurrFrameLimit#*100.0
						CurrFrameLimit = SlideBar(bbInt(float(x) + 150.0f * MenuScale), bbInt(float(y) + 30.0f * MenuScale), bbInt(100.0f * MenuScale), CurrFrameLimit * 99.0f) / 99.0f;
						CurrFrameLimit = Max(CurrFrameLimit, 0.01f);
						Framelimit = bbInt(19.0f + CurrFrameLimit * 100.0f);
						Color(255, 255, 0);
						AAText(bbInt(float(x) + 5.0f * MenuScale), bbInt(float(y) + 25.0f * MenuScale), bbStr(Framelimit) + " FPS");
					} else {
						CurrFrameLimit = 0.0f;
						Framelimit = 0;
					}
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "framelimit", float(Framelimit));
					}
					if (MouseOn(bbInt(float(x) + 150.0f * MenuScale), bbInt(float(y) + 30.0f * MenuScale), bbInt(100.0f * MenuScale + 14.0f), 20)) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "framelimit", float(Framelimit));
					}

					y = bbInt(float(y) + 80.0f * MenuScale);

					Color(255, 255, 255);
					AAText(x, y, "Antialiased text:");
					AATextEnable = DrawTick(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), AATextEnable);
					if (AATextEnable_Prev != AATextEnable) {
						for (font = bbFirst<AAFont>(); font != nullptr; font = bbAfter(font)) {
							FreeFont(font->lowResFont);
							if (!AATextEnable) {
								FreeTexture(font->texture);
								FreeImage(font->backup);
							}
							bbDelete(font);
						}
						if (!AATextEnable) {
							FreeEntity(AATextCam);
							// For i%=0 To 149
							//	FreeEntity AATextSprite[i]
							// Next
						}
						InitAAFont();
						Font1 = AALoadFont("GFX\\font\\cour\\Courier New.ttf", bbInt(18.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);
						Font2 = AALoadFont("GFX\\font\\courbd\\Courier New.ttf", bbInt(58.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);
						Font3 = AALoadFont("GFX\\font\\DS-DIGI\\DS-Digital.ttf", bbInt(22.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);
						Font4 = AALoadFont("GFX\\font\\DS-DIGI\\DS-Digital.ttf", bbInt(60.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);
						Font5 = AALoadFont("GFX\\font\\Journal\\Journal.ttf", bbInt(58.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0);
						ConsoleFont = AALoadFont("Blitz", bbInt(22.0f * (float(GraphicHeight) / 1024.0f)), 0, 0, 0, 1);
						// ReloadAAFont()
						AATextEnable_Prev = AATextEnable;
					}
					if (MouseOn(bbInt(float(x) + 270.0f * MenuScale), bbInt(float(y) + MenuScale), bbInt(20.0f * MenuScale), bbInt(20.0f * MenuScale))) {
						DrawOptionsTooltip(bbInt(tx), bbInt(ty), bbInt(tw), bbInt(th), "antialiastext");
					}
					// [End Block]
					break;
				}
			}
		} else if (AchievementsMenu <= 0 && OptionsMenu <= 0 && QuitMSG > 0 && KillTimer >= 0.0f) {
			int QuitButton = 60;
			if (SelectedDifficulty->saveType == SAVEONQUIT || SelectedDifficulty->saveType == SAVEANYWHERE) {
				std::string RN = PlayerRoom->RoomTemplate->Name;
				int AbleToSave = 1;
				if (RN == "173" || RN == "exit1" || RN == "gatea") AbleToSave = 0;
				if (!CanSave) AbleToSave = 0;
				if (AbleToSave) {
					QuitButton = 140;
					if (DrawButton(x, bbInt(float(y) + 60.0f * MenuScale), bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "Save & Quit")) {
						DropSpeed = 0.0f;
						SaveGame(SavePath + CurrSave + "\\");
						NullGame();
						MenuOpen = 0;
						MainMenuOpen = 1;
						MainMenuTab = 0;
						CurrSave = "";
						FlushKeys();
					}
				}
			}

			if (DrawButton(x, bbInt(float(y) + float(QuitButton) * MenuScale), bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "Quit")) {
				NullGame();
				MenuOpen = 0;
				MainMenuOpen = 1;
				MainMenuTab = 0;
				CurrSave = "";
				FlushKeys();
			}

			if (DrawButton(bbInt(float(x) + 101.0f * MenuScale), bbInt(float(y) + 344.0f * MenuScale), bbInt(230.0f * MenuScale), bbInt(60.0f * MenuScale), "Back")) {
				AchievementsMenu = 0;
				OptionsMenu = 0;
				QuitMSG = 0;
				MouseHit1 = 0;
			}
		} else {
			if (DrawButton(bbInt(float(x) + 101.0f * MenuScale), bbInt(float(y) + 344.0f * MenuScale), bbInt(230.0f * MenuScale), bbInt(60.0f * MenuScale), "Back")) {
				AchievementsMenu = 0;
				OptionsMenu = 0;
				QuitMSG = 0;
				MouseHit1 = 0;
			}

			if (AchievementsMenu > 0) {
				// DebugLog AchievementsMenu
				if (double(AchievementsMenu) <= Floor(float(MAXACHIEVEMENTS - 1) / 12.0f)) {
					if (DrawButton(bbInt(float(x) + 341.0f * MenuScale), bbInt(float(y) + 344.0f * MenuScale), bbInt(50.0f * MenuScale), bbInt(60.0f * MenuScale), ">")) {
						AchievementsMenu++;
					}
				}
				if (AchievementsMenu > 1) {
					if (DrawButton(bbInt(float(x) + 41.0f * MenuScale), bbInt(float(y) + 344.0f * MenuScale), bbInt(50.0f * MenuScale), bbInt(60.0f * MenuScale), "<")) {
						AchievementsMenu--;
					}
				}

				for (i = 0; i <= 11; i++) {
					if (i + (AchievementsMenu - 1) * 12 < MAXACHIEVEMENTS) {
						DrawAchvIMG(AchvXIMG, bbInt(float(y) + float((i >> 2) * 120) * MenuScale), i + (AchievementsMenu - 1) * 12);
					} else {
						break;
					}
				}

				for (i = 0; i <= 11; i++) {
					if (i + (AchievementsMenu - 1) * 12 < MAXACHIEVEMENTS) {
						if (MouseOn(AchvXIMG + i % 4 * SeparationConst, bbInt(float(y) + float((i >> 2) * 120) * MenuScale), bbInt(64.0f * scale), bbInt(64.0f * scale))) {
							AchievementTooltip(i + (AchievementsMenu - 1) * 12);
							break;
						}
					} else {
						break;
					}
				}
			}
		}

		y += 10;

		if (AchievementsMenu <= 0 && OptionsMenu <= 0 && QuitMSG <= 0) {
			if (KillTimer >= 0.0f) {
				y = bbInt(float(y) + 72.0f * MenuScale);

				if (DrawButton(x, y, bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "Resume", 1, 1)) {
					MenuOpen = 0;
					ResumeSounds();
					MouseXSpeed();
					MouseYSpeed();
					MouseZSpeed();
					mouse_x_speed_1 = 0.0f;
					mouse_y_speed_1 = 0.0f;
				}

				y = bbInt(float(y) + 75.0f * MenuScale);
				if (!SelectedDifficulty->permaDeath) {
					if (GameSaved) {
						if (DrawButton(x, y, bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "Load Game")) {
							DrawLoading(0);

							MenuOpen = 0;
							LoadGameQuick(SavePath + CurrSave + "\\");

							MoveMouse(viewport_center_x, viewport_center_y);
							AASetFont(Font1);
							HidePointer();

							FlushKeys();
							FlushMouse();
							Playable = 1;

							UpdateRooms();

							for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
								x = bbInt(bbAbs(EntityX(Collider) - EntityX(r->obj)));
								z = bbInt(bbAbs(EntityZ(Collider) - EntityZ(r->obj)));

								if (double(x) < 12.0f && double(z) < 12.0f) {
									MapFound(bbInt(Floor(EntityX(r->obj) / 8.0f)), bbInt(Floor(EntityZ(r->obj) / 8.0f))) = bbInt(Max(float(MapFound(bbInt(Floor(EntityX(r->obj) / 8.0f)), bbInt(Floor(EntityZ(r->obj) / 8.0f)))), 1.0f));
									if (double(x) < 4.0f && double(z) < 4.0f) {
										if (bbAbs(EntityY(Collider) - EntityY(r->obj)) < 1.5f) PlayerRoom = r;
										MapFound(bbInt(Floor(EntityX(r->obj) / 8.0f)), bbInt(Floor(EntityZ(r->obj) / 8.0f))) = 1;
									}
								}
							}

							DrawLoading(100);

							DropSpeed = 0.0f;

							UpdateWorld(0.0f);

							PrevTime = MilliSecs();
							FPSfactor = 0.0f;

							ResetInput();
						}
					} else {
						DrawFrame(x, y, bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale));
						Color(100, 100, 100);
						AASetFont(Font2);
						AAText(bbInt(float(x) + 390.0f * MenuScale / 2.0f), bbInt(float(y) + 60.0f * MenuScale / 2.0f), "Load Game", 1, 1);
					}
					y = bbInt(float(y) + 75.0f * MenuScale);
				}

				if (DrawButton(x, y, bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "Achievements")) AchievementsMenu = 1;
				y = bbInt(float(y) + 75.0f * MenuScale);
				if (DrawButton(x, y, bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "Options")) OptionsMenu = 1;
				y = bbInt(float(y) + 75.0f * MenuScale);
			} else {
				y = bbInt(float(y) + 104.0f * MenuScale);
				if (GameSaved & int(!SelectedDifficulty->permaDeath)) {
					if (DrawButton(x, y, bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "Load Game")) {
						DrawLoading(0);

						MenuOpen = 0;
						LoadGameQuick(SavePath + CurrSave + "\\");

						MoveMouse(viewport_center_x, viewport_center_y);
						AASetFont(Font1);
						HidePointer();

						FlushKeys();
						FlushMouse();
						Playable = 1;

						UpdateRooms();

						for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
							x = bbInt(bbAbs(EntityX(Collider) - EntityX(r->obj)));
							z = bbInt(bbAbs(EntityZ(Collider) - EntityZ(r->obj)));

							if (double(x) < 12.0f && double(z) < 12.0f) {
								MapFound(bbInt(Floor(EntityX(r->obj) / 8.0f)), bbInt(Floor(EntityZ(r->obj) / 8.0f))) = bbInt(Max(float(MapFound(bbInt(Floor(EntityX(r->obj) / 8.0f)), bbInt(Floor(EntityZ(r->obj) / 8.0f)))), 1.0f));
								if (double(x) < 4.0f && double(z) < 4.0f) {
									if (bbAbs(EntityY(Collider) - EntityY(r->obj)) < 1.5f) PlayerRoom = r;
									MapFound(bbInt(Floor(EntityX(r->obj) / 8.0f)), bbInt(Floor(EntityZ(r->obj) / 8.0f))) = 1;
								}
							}
						}

						DrawLoading(100);

						DropSpeed = 0.0f;

						UpdateWorld(0.0f);

						PrevTime = MilliSecs();
						FPSfactor = 0.0f;

						ResetInput();
					}
				} else {
					DrawButton(x, y, bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "");
					Color(50, 50, 50);
					AAText(bbInt(float(x) + 185.0f * MenuScale), bbInt(float(y) + 30.0f * MenuScale), "Load Game", 1, 1);
				}
				if (DrawButton(x, bbInt(float(y) + 80.0f * MenuScale), bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "Quit to Menu")) {
					NullGame();
					MenuOpen = 0;
					MainMenuOpen = 1;
					MainMenuTab = 0;
					CurrSave = "";
					FlushKeys();
				}
				y = bbInt(float(y) + 80.0f * MenuScale);
			}

			if (KillTimer >= 0.0f && !MainMenuOpen) {
				if (DrawButton(x, y, bbInt(390.0f * MenuScale), bbInt(60.0f * MenuScale), "Quit")) {
					QuitMSG = 1;
				}
			}

			AASetFont(Font1);
			if (KillTimer < 0.0f) RowText(DeathMSG, x, bbInt(float(y) + 80.0f * MenuScale), bbInt(390.0f * MenuScale), bbInt(600.0f * MenuScale));
		}

		if (Fullscreen) DrawImage(CursorIMG, ScaledMouseX(), ScaledMouseY());

	} else if (StopHidingTimer < 40.0f) {
		StopHidingTimer = 0.0f; // only a pause that began near 173 or 106 counts
	}

	AASetFont(Font1);

	CatchErrors("DrawMenu");
}

int MouseOn(int x, int y, int width, int height) {
	if ((ScaledMouseX() > x) & (ScaledMouseX() < x + width)) {
		if ((ScaledMouseY() > y) & (ScaledMouseY() < y + height)) {
			return 1;
		}
	}
	return 0;
}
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
	// [Block]
	NPC049OBJ = LoadAnimMesh_Strict("GFX\\npcs\\scp-049.b3d");
	HideEntity(NPC049OBJ);
	NPC0492OBJ = LoadAnimMesh_Strict("GFX\\npcs\\zombie1.b3d");
	HideEntity(NPC0492OBJ);
	ClerkOBJ = LoadAnimMesh_Strict("GFX\\npcs\\clerk.b3d");
	HideEntity(ClerkOBJ);
	// [End Block]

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
	// [Block]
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

	// [End Block]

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
	CatchErrors("Uncaught (InitNewGame)");
	int i = 0;
	bbRef<Decals> de;
	bbRef<Doors> d;
	bbRef<Items> it;
	bbRef<Rooms> r;
	bbRef<SecurityCams> sc;
	bbRef<Events> e;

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

	for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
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

	for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
		EntityType(it->collider, HIT_ITEM);
		EntityParent(it->collider, 0);
	}

	DrawLoading(80);
	for (sc = bbFirst<SecurityCams>(); sc != nullptr; sc = bbAfter(sc)) {
		sc->angle = EntityYaw(sc->obj) + sc->angle;
		EntityParent(sc->obj, 0);
	}

	for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
		for (i = 0; i <= MaxRoomLights; i++) {
			if (r->Lights[i] != 0) EntityParent(r->Lights[i], 0);
		}

		if (!r->RoomTemplate->DisableDecals) {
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

		if (r->RoomTemplate->Name == "start" && IntroEnabled == 0) {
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
		} else if (int(r->RoomTemplate->Name == "173") & IntroEnabled) {
			PositionEntity(Collider, EntityX(r->obj), 1.0f, EntityZ(r->obj));
			PlayerRoom = r;
		}
	}

	bbRef<RoomTemplates> rt;
	for (rt = bbFirst<RoomTemplates>(); rt != nullptr; rt = bbAfter(rt)) {
		FreeEntity(rt->obj);
	}

	bbRef<TempWayPoints> tw;
	for (tw = bbFirst<TempWayPoints>(); tw != nullptr; tw = bbAfter(tw)) {
		bbDelete(tw);
	}

	TurnEntity(Collider, 0.0f, float(Rand(160, 200)), 0.0f);

	ResetEntity(Collider);

	if (SelectedMap == "") InitEvents();

	for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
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
	bbRef<Doors> d;
	bbRef<SecurityCams> sc;
	bbRef<RoomTemplates> rt;
	bbRef<Events> e;

	DrawLoading(80);

	for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
		EntityParent(d->obj, 0);
		if (d->obj2 != 0) EntityParent(d->obj2, 0);
		if (d->frameobj != 0) EntityParent(d->frameobj, 0);
		if (d->buttons[0] != 0) EntityParent(d->buttons[0], 0);
		if (d->buttons[1] != 0) EntityParent(d->buttons[1], 0);
	}

	for (sc = bbFirst<SecurityCams>(); sc != nullptr; sc = bbAfter(sc)) {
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

	for (rt = bbFirst<RoomTemplates>(); rt != nullptr; rt = bbAfter(rt)) {
		if (rt->obj != 0) {
			FreeEntity(rt->obj);
			rt->obj = 0;
		}
	}

	DropSpeed = 0.0f;

	for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
		// Loading the necessary stuff for dimension1499, but this will only be done if the player is in this dimension already
		if (e->EventName == "dimension1499") {
			if (bbEq(e->EventState, 2.0f)) {
				// [Block]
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
				// [End Block]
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

void NullGame(int playbuttonsfx) {
	bbRef<Props> pr;
	bbRef<Decals> de;
	bbRef<NPCs> n;
	bbRef<SecurityCams> sc;
	bbRef<Emitters> em;
	bbRef<Particles> p;
	bbRef<RoomTemplates> rt;
	CatchErrors("Uncaught (NullGame)");
	int i = 0, x = 0, y = 0, lvl = 0;
	bbRef<ItemTemplates> itt;
	bbRef<Screens> s;
	bbRef<LightTemplates> lt;
	bbRef<Doors> d;
	bbRef<Materials> m_;
	bbRef<WayPoints> wp;
	bbRef<TempWayPoints> twp;
	bbRef<Rooms> r;
	bbRef<Items> it;

	KillSounds();
	if (playbuttonsfx) PlaySound_Strict(ButtonSFX);

	FreeParticles();

	ClearTextureCache();

	DebugHUD = 0;

	UnableToMove = 0;

	QuickLoadPercent = -1;
	QuickLoadPercent_DisplayTimer = 0.0f;
	QuickLoad_CurrEvent = nullptr;

	DeathMSG = "";

	SelectedMap = "";

	UsedConsole = 0;

	DoorTempID = 0;
	RoomTempID = 0;

	GameSaved = 0;

	HideDistance = 15.0f;

	for (lvl = 0; lvl <= 0; lvl++) {
		for (x = 0; x <= MapWidth + 1; x++) {
			for (y = 0; y <= MapHeight + 1; y++) {
				MapTemp(x, y) = 0;
				MapFound(x, y) = 0;
			}
		}
	}

	for (itt = bbFirst<ItemTemplates>(); itt != nullptr; itt = bbAfter(itt)) {
		itt->found = 0;
	}

	DropSpeed = 0.0f;
	Shake = 0.0f;
	CurrSpeed = 0.0f;

	DeathTimer = 0.0f;

	HeartBeatVolume = 0.0f;

	StaminaEffect = 1.0f;
	StaminaEffectTimer = 0.0f;
	BlinkEffect = 1.0f;
	BlinkEffectTimer = 0.0f;

	Bloodloss = 0.0f;
	Injuries = 0.0f;
	Infect = 0.0f;

	for (i = 0; i <= 5; i++) {
		SCP1025state[i] = 0.0f;
	}

	SelectedEnding = "";
	EndingTimer = 0.0f;
	ExplosionTimer = 0.0f;

	CameraShake = 0.0f;
	Shake = 0.0f;
	LightFlash = 0.0f;

	GodMode = 0;
	NoClip = 0;
	WireframeState = 0;
	WireFrame(0);
	WearingGasMask = 0;
	WearingHazmat = 0;
	WearingVest = 0;
	Wearing714 = 0;
	if (WearingNightVision) {
		CameraFogFar = StoredCameraFogFar;
		WearingNightVision = 0;
	}
	I_427->Using = 0;
	I_427->Timer = 0.0f;

	ForceMove = 0.0f;
	ForceAngle = 0.0f;
	Playable = 1;

	CoffinDistance = 100.0f;

	Contained106 = 0;
	if (Curr173 != nullptr) Curr173->Idle = 0.0f;

	MTFtimer = 0.0f;
	for (i = 0; i <= 9; i++) {
		MTFrooms[i] = nullptr;
		MTFroomState[i] = 0;
	}

	for (s = bbFirst<Screens>(); s != nullptr; s = bbAfter(s)) {
		if (s->img != 0) {
			FreeImage(s->img);
			s->img = 0;
		}
		bbDelete(s);
	}

	for (i = 0; i <= MAXACHIEVEMENTS - 1; i++) {
		Achievements(i) = 0;
	}
	RefinedItems = 0;

	ConsoleInput = "";
	ConsoleOpen = 0;

	EyeIrritation = 0.0f;
	EyeStuck = 0.0f;

	ShouldPlay = 0;

	KillTimer = 0.0f;
	FallTimer = 0.0f;
	Stamina = 100.0f;
	BlurTimer = 0.0f;
	SuperMan = 0;
	SuperManTimer = 0.0f;
	Sanity = 0.0f;
	RestoreSanity = 1;
	Crouch = 0;
	CrouchState = 0.0f;
	LightVolume = 0.0f;
	Vomit = 0;
	VomitTimer = 0.0f;
	SecondaryLightOn = 1.0f;
	PrevSecondaryLightOn = 1.0f;
	RemoteDoorOn = 1;
	SoundTransmission = 0;

	InfiniteStamina = 0;

	Msg = "";
	MsgTimer = 0.0f;

	SelectedItem = nullptr;

	for (i = 0; i <= MaxItemAmount - 1; i++) {
		Inventory(i) = nullptr;
	}
	SelectedItem = nullptr;

	ClosestButton = 0;

	for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
		bbDelete(d);
	}

	// ClearWorld

	for (lt = bbFirst<LightTemplates>(); lt != nullptr; lt = bbAfter(lt)) {
		bbDelete(lt);
	}

	for (m_ = bbFirst<Materials>(); m_ != nullptr; m_ = bbAfter(m_)) {
		bbDelete(m_);
	}

	for (wp = bbFirst<WayPoints>(); wp != nullptr; wp = bbAfter(wp)) {
		bbDelete(wp);
	}

	for (twp = bbFirst<TempWayPoints>(); twp != nullptr; twp = bbAfter(twp)) {
		bbDelete(twp);
	}

	for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
		bbDelete(r);
	}

	for (itt = bbFirst<ItemTemplates>(); itt != nullptr; itt = bbAfter(itt)) {
		bbDelete(itt);
	}

	for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
		bbDelete(it);
	}

	for (pr = bbFirst<Props>(); pr != nullptr; pr = bbAfter(pr)) {
		bbDelete(pr);
	}

	for (de = bbFirst<Decals>(); de != nullptr; de = bbAfter(de)) {
		bbDelete(de);
	}

	for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
		bbDelete(n);
	}
	Curr173 = nullptr;
	Curr106 = nullptr;
	Curr096 = nullptr;
	for (i = 0; i <= 6; i++) {
		MTFrooms[i] = nullptr;
	}
	ForestNPC = 0;
	ForestNPCTex = 0;

	bbRef<Events> e;
	for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
		if (e->Sound != 0) FreeSound_Strict(e->Sound);
		if (e->Sound2 != 0) FreeSound_Strict(e->Sound2);
		bbDelete(e);
	}

	for (sc = bbFirst<SecurityCams>(); sc != nullptr; sc = bbAfter(sc)) {
		bbDelete(sc);
	}

	for (em = bbFirst<Emitters>(); em != nullptr; em = bbAfter(em)) {
		bbDelete(em);
	}

	for (p = bbFirst<Particles>(); p != nullptr; p = bbAfter(p)) {
		bbDelete(p);
	}

	for (rt = bbFirst<RoomTemplates>(); rt != nullptr; rt = bbAfter(rt)) {
		rt->obj = 0;
	}

	for (i = 0; i <= 5; i++) {
		if (ChannelPlaying(RadioCHN(i))) StopChannel(RadioCHN(i));
	}

	NTF_1499PrevX = 0.0f;
	NTF_1499PrevY = 0.0f;
	NTF_1499PrevZ = 0.0f;
	NTF_1499PrevRoom = nullptr;
	NTF_1499X = 0.0f;
	NTF_1499Y = 0.0f;
	NTF_1499Z = 0.0f;
	Wearing1499 = 0;
	DeleteChunks();

	DeleteElevatorObjects();

	DeleteDevilEmitters();

	NoTarget = 0;
	StopHidingTimer = 0.0f;

	OptionsMenu = -1;
	QuitMSG = -1;
	AchievementsMenu = -1;

	MusicVolume = PrevMusicVolume;
	SFXVolume = PrevSFXVolume;
	DeafPlayer = 0;
	DeafTimer = 0.0f;

	IsZombie = 0;

	bbDeleteEach<AchievementMsg>();
	CurrAchvMSGID = 0;

	// DeInitExt

	ClearWorld();
	ReloadAAFont();
	Camera = 0;
	ark_blur_cam = 0;
	Collider = 0;
	Sky = 0;
	InitFastResize();

	CatchErrors("NullGame");
}

// --------------------------------------- music & sounds ----------------------------------------------

int PlaySound2(int SoundHandle, int cam, int entity, float range, float volume) {
	range = Max(range, 1.0f);
	int soundchn = 0;

	if (volume > 0.0f) {
		float dist = EntityDistance(cam, entity) / range;
		if (1.0f - dist > 0.0f && 1.0f - dist < 1.0f) {
			float panvalue = Sin(-DeltaYaw(cam, entity));
			soundchn = PlaySound_Strict(SoundHandle);

			ChannelVolume(soundchn, volume * (1.0f - dist) * SFXVolume);
			ChannelPan(soundchn, panvalue);
		}
	}

	return soundchn;
}

int LoopSound2(int SoundHandle, int Chn, int cam, int entity, float range, float volume) {
	range = Max(range, 1.0f);

	if (volume > 0.0f) {
		float dist = EntityDistance(cam, entity) / range;
		// If 1 - dist# > 0 And 1 - dist# < 1 Then

		float panvalue = Sin(-DeltaYaw(cam, entity));

		if (Chn == 0) {
			Chn = PlaySound_Strict(SoundHandle);
		} else {
			if (!ChannelPlaying(Chn)) Chn = PlaySound_Strict(SoundHandle);
		}

		ChannelVolume(Chn, volume * (1.0f - dist) * SFXVolume);
		ChannelPan(Chn, panvalue);
		// EndIf
	} else {
		if (Chn != 0) {
			ChannelVolume(Chn, 0.0f);
		}
	}

	return Chn;
}

int LoadTempSound(std::string file) {
	int TempSound = 0;
	if (TempSounds[TempSoundIndex] != 0) FreeSound_Strict(TempSounds[TempSoundIndex]);
	TempSound = LoadSound_Strict(file);
	TempSounds[TempSoundIndex] = TempSound;

	TempSoundIndex = (TempSoundIndex + 1) % 10;

	return TempSound;
}

int LoadEventSound(bbRef<Events> e, std::string file, int num) {
	if (num == 0) {
		if (e->Sound != 0) {
			FreeSound_Strict(e->Sound);
			e->Sound = 0;
		}
		e->Sound = LoadSound_Strict(file);
		return e->Sound;
	} else if (num == 1) {
		if (e->Sound2 != 0) {
			FreeSound_Strict(e->Sound2);
			e->Sound2 = 0;
		}
		e->Sound2 = LoadSound_Strict(file);
		return e->Sound2;
	}
	return 0;
}

void UpdateMusic() {
	if (ConsoleFlush) {
		if (!ChannelPlaying(ConsoleMusPlay)) ConsoleMusPlay = PlaySound(ConsoleMusFlush);
	} else if (!PlayCustomMusic) {
		if (NowPlaying != ShouldPlay) { // playing the wrong clip, fade out
			CurrMusicVolume = Max(CurrMusicVolume - FPSfactor / 250.0f, 0.0f);
			if (bbEq(CurrMusicVolume, 0.0f)) {
				if (NowPlaying < 66) {
					StopStream_Strict(MusicCHN);
				}
				NowPlaying = ShouldPlay;
				MusicCHN = 0;
				CurrMusic = 0;
			}
		} else { // playing the right clip
			CurrMusicVolume += (MusicVolume - CurrMusicVolume) * (0.1f * FPSfactor);
		}

		if (NowPlaying < 66) {
			if (CurrMusic == 0) {
				MusicCHN = StreamSound_Strict("SFX\\Music\\" + Music(NowPlaying) + ".ogg", 0.0f, Mode);
				CurrMusic = 1;
			}
			SetStreamVolume_Strict(MusicCHN, CurrMusicVolume);
		}
	} else {
		if (FPSfactor > 0.0f || OptionsMenu == 2) {
			// CurrMusicVolume = 1.0
			if (!ChannelPlaying(MusicCHN)) MusicCHN = PlaySound_Strict(CustomMusic);
			ChannelVolume(MusicCHN, 1.0f * MusicVolume);
		}
	}
}

void PauseSounds() {
	bbRef<Events> e;
	bbRef<NPCs> n;
	bbRef<Doors> d;
	bbRef<DevilEmitters> dem;
	for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
		if (e->SoundCHN != 0) {
			if (!e->SoundCHN_isStream) {
				if (ChannelPlaying(e->SoundCHN)) PauseChannel(e->SoundCHN);
			} else {
				SetStreamPaused_Strict(e->SoundCHN, 1);
			}
		}
		if (e->SoundCHN2 != 0) {
			if (!e->SoundCHN2_isStream) {
				if (ChannelPlaying(e->SoundCHN2)) PauseChannel(e->SoundCHN2);
			} else {
				SetStreamPaused_Strict(e->SoundCHN2, 1);
			}
		}
	}

	for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
		if (n->SoundChn != 0) {
			if (!n->SoundChn_IsStream) {
				if (ChannelPlaying(n->SoundChn)) PauseChannel(n->SoundChn);
			} else {
				if (n->SoundChn_IsStream == 1) {
					SetStreamPaused_Strict(n->SoundChn, 1);
				}
			}
		}
		if (n->SoundChn2 != 0) {
			if (!n->SoundChn2_IsStream) {
				if (ChannelPlaying(n->SoundChn2)) PauseChannel(n->SoundChn2);
			} else {
				if (n->SoundChn2_IsStream == 1) {
					SetStreamPaused_Strict(n->SoundChn2, 1);
				}
			}
		}
	}

	for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
		if (d->SoundCHN != 0) {
			if (ChannelPlaying(d->SoundCHN)) PauseChannel(d->SoundCHN);
		}
	}

	for (dem = bbFirst<DevilEmitters>(); dem != nullptr; dem = bbAfter(dem)) {
		if (dem->SoundCHN != 0) {
			if (ChannelPlaying(dem->SoundCHN)) PauseChannel(dem->SoundCHN);
		}
	}

	if (AmbientSFXCHN != 0) {
		if (ChannelPlaying(AmbientSFXCHN)) PauseChannel(AmbientSFXCHN);
	}

	if (BreathCHN != 0) {
		if (ChannelPlaying(BreathCHN)) PauseChannel(BreathCHN);
	}

	if (IntercomStreamCHN != 0) {
		SetStreamPaused_Strict(IntercomStreamCHN, 1);
	}
}

void ResumeSounds() {
	bbRef<Events> e;
	bbRef<NPCs> n;
	bbRef<Doors> d;
	bbRef<DevilEmitters> dem;
	for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
		if (e->SoundCHN != 0) {
			if (!e->SoundCHN_isStream) {
				if (ChannelPlaying(e->SoundCHN)) ResumeChannel(e->SoundCHN);
			} else {
				SetStreamPaused_Strict(e->SoundCHN, 0);
			}
		}
		if (e->SoundCHN2 != 0) {
			if (!e->SoundCHN2_isStream) {
				if (ChannelPlaying(e->SoundCHN2)) ResumeChannel(e->SoundCHN2);
			} else {
				SetStreamPaused_Strict(e->SoundCHN2, 0);
			}
		}
	}

	for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
		if (n->SoundChn != 0) {
			if (!n->SoundChn_IsStream) {
				if (ChannelPlaying(n->SoundChn)) ResumeChannel(n->SoundChn);
			} else {
				if (n->SoundChn_IsStream == 1) {
					SetStreamPaused_Strict(n->SoundChn, 0);
				}
			}
		}
		if (n->SoundChn2 != 0) {
			if (!n->SoundChn2_IsStream) {
				if (ChannelPlaying(n->SoundChn2)) ResumeChannel(n->SoundChn2);
			} else {
				if (n->SoundChn2_IsStream == 1) {
					SetStreamPaused_Strict(n->SoundChn2, 0);
				}
			}
		}
	}

	for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
		if (d->SoundCHN != 0) {
			if (ChannelPlaying(d->SoundCHN)) ResumeChannel(d->SoundCHN);
		}
	}

	for (dem = bbFirst<DevilEmitters>(); dem != nullptr; dem = bbAfter(dem)) {
		if (dem->SoundCHN != 0) {
			if (ChannelPlaying(dem->SoundCHN)) ResumeChannel(dem->SoundCHN);
		}
	}

	if (AmbientSFXCHN != 0) {
		if (ChannelPlaying(AmbientSFXCHN)) ResumeChannel(AmbientSFXCHN);
	}

	if (BreathCHN != 0) {
		if (ChannelPlaying(BreathCHN)) ResumeChannel(BreathCHN);
	}

	if (IntercomStreamCHN != 0) {
		SetStreamPaused_Strict(IntercomStreamCHN, 0);
	}
}

void KillSounds() {
	int i = 0;
	bbRef<Events> e;
	bbRef<NPCs> n;
	bbRef<Doors> d;
	bbRef<DevilEmitters> dem;
	bbRef<Sound> snd;

	for (i = 0; i <= 9; i++) {
		if (TempSounds[i] != 0) {
			FreeSound_Strict(TempSounds[i]);
			TempSounds[i] = 0;
		}
	}
	for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
		if (e->SoundCHN != 0) {
			if (!e->SoundCHN_isStream) {
				if (ChannelPlaying(e->SoundCHN)) StopChannel(e->SoundCHN);
			} else {
				StopStream_Strict(e->SoundCHN);
			}
		}
		if (e->SoundCHN2 != 0) {
			if (!e->SoundCHN2_isStream) {
				if (ChannelPlaying(e->SoundCHN2)) StopChannel(e->SoundCHN2);
			} else {
				StopStream_Strict(e->SoundCHN2);
			}
		}
	}
	for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
		if (n->SoundChn != 0) {
			if (!n->SoundChn_IsStream) {
				if (ChannelPlaying(n->SoundChn)) StopChannel(n->SoundChn);
			} else {
				StopStream_Strict(n->SoundChn);
			}
		}
		if (n->SoundChn2 != 0) {
			if (!n->SoundChn2_IsStream) {
				if (ChannelPlaying(n->SoundChn2)) StopChannel(n->SoundChn2);
			} else {
				StopStream_Strict(n->SoundChn2);
			}
		}
	}
	for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
		if (d->SoundCHN != 0) {
			if (ChannelPlaying(d->SoundCHN)) StopChannel(d->SoundCHN);
		}
	}
	for (dem = bbFirst<DevilEmitters>(); dem != nullptr; dem = bbAfter(dem)) {
		if (dem->SoundCHN != 0) {
			if (ChannelPlaying(dem->SoundCHN)) StopChannel(dem->SoundCHN);
		}
	}
	if (AmbientSFXCHN != 0) {
		if (ChannelPlaying(AmbientSFXCHN)) StopChannel(AmbientSFXCHN);
	}
	if (BreathCHN != 0) {
		if (ChannelPlaying(BreathCHN)) StopChannel(BreathCHN);
	}
	if (IntercomStreamCHN != 0) {
		StopStream_Strict(IntercomStreamCHN);
		IntercomStreamCHN = 0;
	}
	if (EnableSFXRelease) {
		for (snd = bbFirst<Sound>(); snd != nullptr; snd = bbAfter(snd)) {
			if (snd->internalHandle != 0) {
				FreeSound(snd->internalHandle);
				snd->internalHandle = 0;
				snd->releaseTime = 0;
			}
		}
	}

	for (snd = bbFirst<Sound>(); snd != nullptr; snd = bbAfter(snd)) {
		for (i = 0; i <= 31; i++) {
			if (snd->channels[i] != 0) {
				StopChannel(snd->channels[i]);
			}
		}
	}

	DebugLog("Terminated all sounds");
}

int GetStepSound(int entity) {
	int picker = 0, brush = 0, texture = 0;
	std::string name;
	bbRef<Materials> mat;

	picker = LinePick(EntityX(entity), EntityY(entity), EntityZ(entity), 0.0f, -1.0f, 0.0f);
	if (picker != 0) {
		if (GetEntityType(picker) != HIT_MAP) return 0;
		brush = GetSurfaceBrush(GetSurface(picker, CountSurfaces(picker)));
		if (brush != 0) {
			texture = GetBrushTexture(brush, 3);
			if (texture != 0) {
				name = StripPath(TextureName(texture));
				if (name != "") FreeTexture(texture);
				for (mat = bbFirst<Materials>(); mat != nullptr; mat = bbAfter(mat)) {
					if (mat->name == name) {
						if (mat->StepSound > 0) {
							FreeBrush(brush);
							return mat->StepSound - 1;
						}
						break;
					}
				}
			}
			texture = GetBrushTexture(brush, 2);
			if (texture != 0) {
				name = StripPath(TextureName(texture));
				if (name != "") FreeTexture(texture);
				for (mat = bbFirst<Materials>(); mat != nullptr; mat = bbAfter(mat)) {
					if (mat->name == name) {
						if (mat->StepSound > 0) {
							FreeBrush(brush);
							return mat->StepSound - 1;
						}
						break;
					}
				}
			}
			texture = GetBrushTexture(brush, 1);
			if (texture != 0) {
				name = StripPath(TextureName(texture));
				if (name != "") FreeTexture(texture);
				FreeBrush(brush);
				for (mat = bbFirst<Materials>(); mat != nullptr; mat = bbAfter(mat)) {
					if (mat->name == name) {
						if (mat->StepSound > 0) {
							return mat->StepSound - 1;
						}
						break;
					}
				}
			}
		}
	}

	return 0;
}

void UpdateSoundOrigin2(int Chn, int cam, int entity, float range, float volume) {
	range = Max(range, 1.0f);

	if (volume > 0.0f) {
		float dist = EntityDistance(cam, entity) / range;
		if (1.0f - dist > 0.0f && 1.0f - dist < 1.0f) {
			float panvalue = Sin(-DeltaYaw(cam, entity));

			ChannelVolume(Chn, volume * (1.0f - dist));
			ChannelPan(Chn, panvalue);
		}
	} else {
		if (Chn != 0) {
			ChannelVolume(Chn, 0.0f);
		}
	}
}

void UpdateSoundOrigin(int Chn, int cam, int entity, float range, float volume) {
	range = Max(range, 1.0f);

	if (volume > 0.0f) {
		float dist = EntityDistance(cam, entity) / range;
		if (1.0f - dist > 0.0f && 1.0f - dist < 1.0f) {
			float panvalue = Sin(-DeltaYaw(cam, entity));

			ChannelVolume(Chn, volume * (1.0f - dist) * SFXVolume);
			ChannelPan(Chn, panvalue);
		}
	} else {
		if (Chn != 0) {
			ChannelVolume(Chn, 0.0f);
		}
	}
}
// --------------------------------------- random -------------------------------------------------------

std::string f2s(float n, int count) {
	return Left(bbStr(n), Len(bbStr(bbInt(n))) + count + 1);
}

void AnimateNPC(bbRef<NPCs> n, float start, float quit, float speed, int loop) {
	int temp = 0;
	float newTime = 0.0f;

	if (speed > 0.0f) {
		newTime = Max(Min(n->Frame + speed * FPSfactor, quit), start);

		if (loop & int(newTime >= quit)) {
			newTime = start;
		}
	} else {
		if (start < quit) {
			temp = bbInt(start);
			start = quit;
			quit = float(temp);
		}

		if (loop) {
			newTime = n->Frame + speed * FPSfactor;

			if (newTime < quit) {
				newTime = start;
			} else if (newTime > start) {
				newTime = quit;
			}
		} else {
			newTime = Max(Min(n->Frame + speed * FPSfactor, start), quit);
		}
	}
	SetNPCFrame(n, newTime);
}

void SetNPCFrame(bbRef<NPCs> n, float frame) {
	if (bbAbs(n->Frame - frame) < 0.001f) return;

	SetAnimTime(n->obj, frame);

	n->Frame = frame;
}

float Animate2(int entity, float curr, int start, int quit, float speed, int loop) {
	int temp = 0;

	float newTime = 0.0f;

	if (speed > 0.0f) {
		newTime = Max(Min(curr + speed * FPSfactor, float(quit)), float(start));

		if (loop) {
			if (newTime >= double(quit)) {
				// SetAnimTime entity, start
				newTime = float(start);
			} else {
				// SetAnimTime entity, newTime
			}
		} else {
			// SetAnimTime entity, newTime
		}
	} else {
		if (start < quit) {
			temp = start;
			start = quit;
			quit = temp;
		}

		if (loop) {
			newTime = curr + speed * FPSfactor;

			if (newTime < double(quit)) newTime = float(start);
			if (newTime > double(start)) newTime = float(quit);

			// SetAnimTime entity, newTime
		} else {
			// SetAnimTime (entity, Max(Min(curr + speed * FPSfactor,start),quit))
			newTime = Max(Min(curr + speed * FPSfactor, float(start)), float(quit));
		}
	}

	SetAnimTime(entity, newTime);
	return newTime;
}

void Use914(bbRef<Items> item, std::string setting, float x, float y, float z) {
	bbRef<Decals> d;
	bbRef<NPCs> n;
	int i = 0, CurrAchvAmount = 0;
	bbRef<Items> it, it3;

	RefinedItems++;

	bbRef<Items> it2;
	if (item->itemtemplate->name == "Gas Mask" || item->itemtemplate->name == "Heavy Gas Mask") {
		if (setting == "rough" || setting == "coarse") {
			d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.12f;
			ScaleSprite(d->obj, d->Size, d->Size);
			RemoveItem(item);
		} else if (setting == "1:1") {
			PositionEntity(item->collider, x, y, z);
			ResetEntity(item->collider);
		} else if (setting == "fine" || setting == "very fine") {
			it2 = CreateItem("Gas Mask", "supergasmask", x, y, z);
			RemoveItem(item);
		}
	} else if (item->itemtemplate->name == "SCP-1499") {
		if (setting == "rough" || setting == "coarse") {
			d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.12f;
			ScaleSprite(d->obj, d->Size, d->Size);
			RemoveItem(item);
		} else if (setting == "1:1") {
			it2 = CreateItem("Gas Mask", "gasmask", x, y, z);
			RemoveItem(item);
		} else if (setting == "fine") {
			it2 = CreateItem("SCP-1499", "super1499", x, y, z);
			RemoveItem(item);
		} else if (setting == "very fine") {
			n = CreateNPC(NPCtype1499, x, y, z);
			n->State = 1.0f;
			n->Sound = LoadSound_Strict("SFX\\SCP\\1499\\Triggered.ogg");
			n->SoundChn = PlaySound2(n->Sound, Camera, n->Collider, 20.0f);
			n->State3 = 1.0f;
			RemoveItem(item);
		}
	} else if (item->itemtemplate->name == "Ballistic Vest") {
		if (setting == "rough" || setting == "coarse") {
			d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.12f;
			ScaleSprite(d->obj, d->Size, d->Size);
			RemoveItem(item);
		} else if (setting == "1:1") {
			PositionEntity(item->collider, x, y, z);
			ResetEntity(item->collider);
		} else if (setting == "fine") {
			it2 = CreateItem("Heavy Ballistic Vest", "finevest", x, y, z);
			RemoveItem(item);
		} else if (setting == "very fine") {
			it2 = CreateItem("Bulky Ballistic Vest", "veryfinevest", x, y, z);
			RemoveItem(item);
		}
	} else if (item->itemtemplate->name == "Clipboard") {
		if (setting == "rough" || setting == "coarse") {
			d = CreateDecal(7, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.12f;
			ScaleSprite(d->obj, d->Size, d->Size);
			for (i = 0; i <= 19; i++) {
				if (item->SecondInv[i] != nullptr) RemoveItem(item->SecondInv[i]);
				item->SecondInv[i] = nullptr;
			}
			RemoveItem(item);
		} else if (setting == "1:1") {
			PositionEntity(item->collider, x, y, z);
			ResetEntity(item->collider);
		} else if (setting == "fine") {
			item->invSlots = bbInt(Max(item->state2, 15.0f));
			PositionEntity(item->collider, x, y, z);
			ResetEntity(item->collider);
		} else if (setting == "very fine") {
			item->invSlots = bbInt(Max(item->state2, 20.0f));
			PositionEntity(item->collider, x, y, z);
			ResetEntity(item->collider);
		}
	} else if (item->itemtemplate->name == "Cowbell") {
		if (setting == "rough" || setting == "coarse") {
			d = CreateDecal(0, x, 8.0f * RoomScale + 0.01f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.2f;
			EntityAlpha(d->obj, 0.8f);
			ScaleSprite(d->obj, d->Size, d->Size);
			RemoveItem(item);
		} else if (setting == "1:1" || setting == "fine" || setting == "very fine") {
			PositionEntity(item->collider, x, y, z);
			ResetEntity(item->collider);
		}
	} else if (item->itemtemplate->name == "Night Vision Goggles") {
		if (setting == "rough" || setting == "coarse") {
			d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.12f;
			ScaleSprite(d->obj, d->Size, d->Size);
			RemoveItem(item);
		} else if (setting == "1:1") {
			PositionEntity(item->collider, x, y, z);
			ResetEntity(item->collider);
		} else if (setting == "fine") {
			it2 = CreateItem("Night Vision Goggles", "finenvgoggles", x, y, z);
			RemoveItem(item);
		} else if (setting == "very fine") {
			it2 = CreateItem("Night Vision Goggles", "supernv", x, y, z);
			it2->state = 1000.0f;
			RemoveItem(item);
		}
	} else if (item->itemtemplate->name == "Metal Panel" || item->itemtemplate->name == "SCP-148 Ingot") {
		if (setting == "rough" || setting == "coarse") {
			it2 = CreateItem("SCP-148 Ingot", "scp148ingot", x, y, z);
			RemoveItem(item);
		} else if (setting == "1:1" || setting == "fine" || setting == "very fine") {
			it2 = nullptr;
			for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
				if (it != item && it->collider != 0 && it->Picked == 0) {
					if (Distance(EntityX(it->collider, 1), EntityZ(it->collider, 1), EntityX(item->collider, 1), EntityZ(item->collider, 1)) < 180.0f * RoomScale) {
						it2 = it;
						break;
					} else if (Distance(EntityX(it->collider, 1), EntityZ(it->collider, 1), x, z) < 180.0f * RoomScale) {
						it2 = it;
						break;
					}
				}
			}

			if (it2 != nullptr) {
				if (it2->itemtemplate->tempname == "gasmask" || it2->itemtemplate->tempname == "supergasmask") {
					RemoveItem(it2);
					RemoveItem(item);

					it2 = CreateItem("Heavy Gas Mask", "gasmask3", x, y, z);
				} else if (it2->itemtemplate->tempname == "vest") {
					RemoveItem(it2);
					RemoveItem(item);
					it2 = CreateItem("Heavy Ballistic Vest", "finevest", x, y, z);
				} else if (it2->itemtemplate->tempname == "hazmatsuit" || it2->itemtemplate->tempname == "hazmatsuit2") {
					RemoveItem(it2);
					RemoveItem(item);
					it2 = CreateItem("Heavy Hazmat Suit", "hazmatsuit3", x, y, z);
				}
			} else {
				if (item->itemtemplate->name == "SCP-148 Ingot") {
					it2 = CreateItem("Metal Panel", "scp148", x, y, z);
					RemoveItem(item);
				} else {
					PositionEntity(item->collider, x, y, z);
					ResetEntity(item->collider);
				}
			}
		}
	} else if (item->itemtemplate->name == "Severed Hand" || item->itemtemplate->name == "Black Severed Hand") {
		if (setting == "rough" || setting == "coarse") {
			d = CreateDecal(3, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.12f;
			ScaleSprite(d->obj, d->Size, d->Size);
		} else if (setting == "1:1" || setting == "fine" || setting == "very fine") {
			if (item->itemtemplate->name == "Severed Hand") {
				it2 = CreateItem("Black Severed Hand", "hand2", x, y, z);
			} else {
				it2 = CreateItem("Severed Hand", "hand", x, y, z);
			}
		}
		RemoveItem(item);
	} else if (item->itemtemplate->name == "First Aid Kit" || item->itemtemplate->name == "Blue First Aid Kit") {
		if (setting == "rough" || setting == "coarse") {
			d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.12f;
			ScaleSprite(d->obj, d->Size, d->Size);
		} else if (setting == "1:1") {
			if (Rand(2) == 1) {
				it2 = CreateItem("Blue First Aid Kit", "firstaid2", x, y, z);
			} else {
				it2 = CreateItem("First Aid Kit", "firstaid", x, y, z);
			}
		} else if (setting == "fine") {
			it2 = CreateItem("Small First Aid Kit", "finefirstaid", x, y, z);
		} else if (setting == "very fine") {
			it2 = CreateItem("Strange Bottle", "veryfinefirstaid", x, y, z);
		}
		RemoveItem(item);
	} else if (item->itemtemplate->name == "Level 1 Key Card" || item->itemtemplate->name == "Level 2 Key Card" || item->itemtemplate->name == "Level 3 Key Card" || item->itemtemplate->name == "Level 4 Key Card" || item->itemtemplate->name == "Level 5 Key Card" || item->itemtemplate->name == "Key Card") {
		if (setting == "rough" || setting == "coarse") {
			d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.07f;
			ScaleSprite(d->obj, d->Size, d->Size);
		} else if (setting == "1:1") {
			it2 = CreateItem("Playing Card", "misc", x, y, z);
		} else if (setting == "fine") {
			if (item->itemtemplate->name == "Level 1 Key Card") {
				switch (SelectedDifficulty->otherFactors) {
					case EASY: {
						it2 = CreateItem("Level 2 Key Card", "key2", x, y, z);
						break;
					}
					case NORMAL: {
						if (Rand(5) == 1) {
							it2 = CreateItem("Mastercard", "misc", x, y, z);
						} else {
							it2 = CreateItem("Level 2 Key Card", "key2", x, y, z);
						}
						break;
					}
					case HARD: {
						if (Rand(4) == 1) {
							it2 = CreateItem("Mastercard", "misc", x, y, z);
						} else {
							it2 = CreateItem("Level 2 Key Card", "key2", x, y, z);
						}
						break;
					}
				}
			} else if (item->itemtemplate->name == "Level 2 Key Card") {
				switch (SelectedDifficulty->otherFactors) {
					case EASY: {
						it2 = CreateItem("Level 3 Key Card", "key3", x, y, z);
						break;
					}
					case NORMAL: {
						if (Rand(4) == 1) {
							it2 = CreateItem("Mastercard", "misc", x, y, z);
						} else {
							it2 = CreateItem("Level 3 Key Card", "key3", x, y, z);
						}
						break;
					}
					case HARD: {
						if (Rand(3) == 1) {
							it2 = CreateItem("Mastercard", "misc", x, y, z);
						} else {
							it2 = CreateItem("Level 3 Key Card", "key3", x, y, z);
						}
						break;
					}
				}
			} else if (item->itemtemplate->name == "Level 3 Key Card") {
				switch (SelectedDifficulty->otherFactors) {
					case EASY: {
						if (Rand(10) == 1) {
							it2 = CreateItem("Level 4 Key Card", "key4", x, y, z);
						} else {
							it2 = CreateItem("Playing Card", "misc", x, y, z);
						}
						break;
					}
					case NORMAL: {
						if (Rand(15) == 1) {
							it2 = CreateItem("Level 4 Key Card", "key4", x, y, z);
						} else {
							it2 = CreateItem("Playing Card", "misc", x, y, z);
						}
						break;
					}
					case HARD: {
						if (Rand(20) == 1) {
							it2 = CreateItem("Level 4 Key Card", "key4", x, y, z);
						} else {
							it2 = CreateItem("Playing Card", "misc", x, y, z);
						}
						break;
					}
				}
			} else if (item->itemtemplate->name == "Level 4 Key Card") {
				switch (SelectedDifficulty->otherFactors) {
					case EASY: {
						it2 = CreateItem("Level 5 Key Card", "key5", x, y, z);
						break;
					}
					case NORMAL: {
						if (Rand(4) == 1) {
							it2 = CreateItem("Mastercard", "misc", x, y, z);
						} else {
							it2 = CreateItem("Level 5 Key Card", "key5", x, y, z);
						}
						break;
					}
					case HARD: {
						if (Rand(3) == 1) {
							it2 = CreateItem("Mastercard", "misc", x, y, z);
						} else {
							it2 = CreateItem("Level 5 Key Card", "key5", x, y, z);
						}
						break;
					}
				}
			} else if (item->itemtemplate->name == "Level 5 Key Card") {
				CurrAchvAmount = 0;
				for (i = 0; i <= MAXACHIEVEMENTS - 1; i++) {
					if (Achievements(i) == 1) {
						CurrAchvAmount++;
					}
				}

				DebugLog(bbStr(CurrAchvAmount));

				switch (SelectedDifficulty->otherFactors) {
					case EASY: {
						if (Rand(0, (MAXACHIEVEMENTS - 1) * 3 - (CurrAchvAmount - 1) * 3) == 0) {
							it2 = CreateItem("Key Card Omni", "key6", x, y, z);
						} else {
							it2 = CreateItem("Mastercard", "misc", x, y, z);
						}
						break;
					}
					case NORMAL: {
						if (Rand(0, (MAXACHIEVEMENTS - 1) * 4 - (CurrAchvAmount - 1) * 3) == 0) {
							it2 = CreateItem("Key Card Omni", "key6", x, y, z);
						} else {
							it2 = CreateItem("Mastercard", "misc", x, y, z);
						}
						break;
					}
					case HARD: {
						if (Rand(0, (MAXACHIEVEMENTS - 1) * 5 - (CurrAchvAmount - 1) * 3) == 0) {
							it2 = CreateItem("Key Card Omni", "key6", x, y, z);
						} else {
							it2 = CreateItem("Mastercard", "misc", x, y, z);
						}
						break;
					}
				}
			}
		} else if (setting == "very fine") {
			CurrAchvAmount = 0;
			for (i = 0; i <= MAXACHIEVEMENTS - 1; i++) {
				if (Achievements(i) == 1) {
					CurrAchvAmount++;
				}
			}

			DebugLog(bbStr(CurrAchvAmount));

			switch (SelectedDifficulty->otherFactors) {
				case EASY: {
					if (Rand(0, (MAXACHIEVEMENTS - 1) * 3 - (CurrAchvAmount - 1) * 3) == 0) {
						it2 = CreateItem("Key Card Omni", "key6", x, y, z);
					} else {
						it2 = CreateItem("Mastercard", "misc", x, y, z);
					}
					break;
				}
				case NORMAL: {
					if (Rand(0, (MAXACHIEVEMENTS - 1) * 4 - (CurrAchvAmount - 1) * 3) == 0) {
						it2 = CreateItem("Key Card Omni", "key6", x, y, z);
					} else {
						it2 = CreateItem("Mastercard", "misc", x, y, z);
					}
					break;
				}
				case HARD: {
					if (Rand(0, (MAXACHIEVEMENTS - 1) * 5 - (CurrAchvAmount - 1) * 3) == 0) {
						it2 = CreateItem("Key Card Omni", "key6", x, y, z);
					} else {
						it2 = CreateItem("Mastercard", "misc", x, y, z);
					}
					break;
				}
			}
		}

		RemoveItem(item);
	} else if (item->itemtemplate->name == "Key Card Omni") {
		if (setting == "rough" || setting == "coarse") {
			d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.07f;
			ScaleSprite(d->obj, d->Size, d->Size);
		} else if (setting == "1:1") {
			if (Rand(2) == 1) {
				it2 = CreateItem("Mastercard", "misc", x, y, z);
			} else {
				it2 = CreateItem("Playing Card", "misc", x, y, z);
			}
		} else if (setting == "fine" || setting == "very fine") {
			it2 = CreateItem("Key Card Omni", "key6", x, y, z);
		}

		RemoveItem(item);
	} else if (item->itemtemplate->name == "Playing Card" || item->itemtemplate->name == "Coin" || item->itemtemplate->name == "Quarter") {
		if (setting == "rough" || setting == "coarse") {
			d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.07f;
			ScaleSprite(d->obj, d->Size, d->Size);
		} else if (setting == "1:1") {
			it2 = CreateItem("Level 1 Key Card", "key1", x, y, z);
		} else if (setting == "fine" || setting == "very fine") {
			it2 = CreateItem("Level 2 Key Card", "key2", x, y, z);
		}
		RemoveItem(item);
	} else if (item->itemtemplate->name == "Mastercard") {
		if (setting == "rough") {
			d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.07f;
			ScaleSprite(d->obj, d->Size, d->Size);
		} else if (setting == "coarse") {
			it2 = CreateItem("Quarter", "25ct", x, y, z);
			bbRef<Items> it4, it5;
			it3 = CreateItem("Quarter", "25ct", x, y, z);
			it4 = CreateItem("Quarter", "25ct", x, y, z);
			it5 = CreateItem("Quarter", "25ct", x, y, z);
			EntityType(it3->collider, HIT_ITEM);
			EntityType(it4->collider, HIT_ITEM);
			EntityType(it5->collider, HIT_ITEM);
		} else if (setting == "1:1") {
			it2 = CreateItem("Level 1 Key Card", "key1", x, y, z);
		} else if (setting == "fine" || setting == "very fine") {
			it2 = CreateItem("Level 2 Key Card", "key2", x, y, z);
		}
		RemoveItem(item);
	} else if (item->itemtemplate->name == "S-NAV 300 Navigator" || item->itemtemplate->name == "S-NAV 310 Navigator" || item->itemtemplate->name == "S-NAV Navigator" || item->itemtemplate->name == "S-NAV Navigator Ultimate") {
		if (setting == "rough" || setting == "coarse") {
			it2 = CreateItem("Electronical components", "misc", x, y, z);
		} else if (setting == "1:1") {
			it2 = CreateItem("S-NAV Navigator", "nav", x, y, z);
			it2->state = 100.0f;
		} else if (setting == "fine") {
			it2 = CreateItem("S-NAV 310 Navigator", "nav", x, y, z);
			it2->state = 100.0f;
		} else if (setting == "very fine") {
			it2 = CreateItem("S-NAV Navigator Ultimate", "nav", x, y, z);
			it2->state = 101.0f;
		}

		RemoveItem(item);
	} else if (item->itemtemplate->name == "Radio Transceiver") {
		if (setting == "rough" || setting == "coarse") {
			it2 = CreateItem("Electronical components", "misc", x, y, z);
		} else if (setting == "1:1") {
			it2 = CreateItem("Radio Transceiver", "18vradio", x, y, z);
			it2->state = 100.0f;
		} else if (setting == "fine") {
			it2 = CreateItem("Radio Transceiver", "fineradio", x, y, z);
			it2->state = 101.0f;
		} else if (setting == "very fine") {
			it2 = CreateItem("Radio Transceiver", "veryfineradio", x, y, z);
			it2->state = 101.0f;
		}

		RemoveItem(item);
	} else if (item->itemtemplate->name == "SCP-513") {
		if (setting == "rough" || setting == "coarse") {
			PlaySound_Strict(LoadTempSound("SFX\\SCP\\513\\914Refine.ogg"));
			for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
				if (n->NPCtype == NPCtype5131) RemoveNPC(n);
			}
			d = CreateDecal(0, x, 8.0f * RoomScale + 0.01f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.2f;
			EntityAlpha(d->obj, 0.8f);
			ScaleSprite(d->obj, d->Size, d->Size);
		} else if (setting == "1:1" || setting == "fine" || setting == "very fine") {
			it2 = CreateItem("SCP-513", "scp513", x, y, z);
		}

		RemoveItem(item);
	} else if (item->itemtemplate->name == "Some SCP-420-J" || item->itemtemplate->name == "Cigarette") {
		if (setting == "rough" || setting == "coarse") {
			d = CreateDecal(0, x, 8.0f * RoomScale + 0.01f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.2f;
			EntityAlpha(d->obj, 0.8f);
			ScaleSprite(d->obj, d->Size, d->Size);
		} else if (setting == "1:1") {
			it2 = CreateItem("Cigarette", "cigarette", x + 1.5f, y + 0.5f, z + 1.0f);
		} else if (setting == "fine") {
			it2 = CreateItem("Joint", "420s", x + 1.5f, y + 0.5f, z + 1.0f);
		} else if (setting == "very fine") {
			it2 = CreateItem("Smelly Joint", "420s", x + 1.5f, y + 0.5f, z + 1.0f);
		}

		RemoveItem(item);
	} else if (item->itemtemplate->name == "9V Battery" || item->itemtemplate->name == "18V Battery" || item->itemtemplate->name == "Strange Battery") {
		if (setting == "rough" || setting == "coarse") {
			d = CreateDecal(0, x, 8.0f * RoomScale + 0.01f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.2f;
			EntityAlpha(d->obj, 0.8f);
			ScaleSprite(d->obj, d->Size, d->Size);
		} else if (setting == "1:1") {
			it2 = CreateItem("18V Battery", "18vbat", x, y, z);
		} else if (setting == "fine") {
			it2 = CreateItem("Strange Battery", "killbat", x, y, z);
		} else if (setting == "very fine") {
			it2 = CreateItem("Strange Battery", "killbat", x, y, z);
		}

		RemoveItem(item);
	} else if (item->itemtemplate->name == "ReVision Eyedrops" || item->itemtemplate->name == "RedVision Eyedrops" || item->itemtemplate->name == "Eyedrops") {
		if (setting == "rough" || setting == "coarse") {
			d = CreateDecal(0, x, 8.0f * RoomScale + 0.01f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.2f;
			EntityAlpha(d->obj, 0.8f);
			ScaleSprite(d->obj, d->Size, d->Size);
		} else if (setting == "1:1") {
			it2 = CreateItem("RedVision Eyedrops", "eyedrops", x, y, z);
		} else if (setting == "fine") {
			it2 = CreateItem("Eyedrops", "fineeyedrops", x, y, z);
		} else if (setting == "very fine") {
			it2 = CreateItem("Eyedrops", "supereyedrops", x, y, z);
		}

		RemoveItem(item);
	} else if (item->itemtemplate->name == "Hazmat Suit") {
		if (setting == "rough" || setting == "coarse") {
			d = CreateDecal(0, x, 8.0f * RoomScale + 0.01f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.2f;
			EntityAlpha(d->obj, 0.8f);
			ScaleSprite(d->obj, d->Size, d->Size);
		} else if (setting == "1:1") {
			it2 = CreateItem("Hazmat Suit", "hazmatsuit", x, y, z);
		} else if (setting == "fine") {
			it2 = CreateItem("Hazmat Suit", "hazmatsuit2", x, y, z);
		} else if (setting == "very fine") {
			it2 = CreateItem("Hazmat Suit", "hazmatsuit2", x, y, z);
		}

		RemoveItem(item);

	} else if (item->itemtemplate->name == "Syringe") {
		if (item->itemtemplate->tempname == "syringe") {
			if (setting == "rough" || setting == "coarse") {
				d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
				d->Size = 0.07f;
				ScaleSprite(d->obj, d->Size, d->Size);
			} else if (setting == "1:1") {
				it2 = CreateItem("Small First Aid Kit", "finefirstaid", x, y, z);
			} else if (setting == "fine") {
				it2 = CreateItem("Syringe", "finesyringe", x, y, z);
			} else if (setting == "very fine") {
				it2 = CreateItem("Syringe", "veryfinesyringe", x, y, z);
			}

		} else if (item->itemtemplate->tempname == "finesyringe") {
			if (setting == "rough") {
				d = CreateDecal(0, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
				d->Size = 0.07f;
				ScaleSprite(d->obj, d->Size, d->Size);
			} else if (setting == "coarse") {
				it2 = CreateItem("First Aid Kit", "firstaid", x, y, z);
			} else if (setting == "1:1") {
				it2 = CreateItem("Blue First Aid Kit", "firstaid2", x, y, z);
			} else if (setting == "fine" || setting == "very fine") {
				it2 = CreateItem("Syringe", "veryfinesyringe", x, y, z);
			}

		} else if (item->itemtemplate->tempname == "veryfinesyringe") {
			if (setting == "rough" || setting == "coarse" || setting == "1:1" || setting == "fine") {
				it2 = CreateItem("Electronical components", "misc", x, y, z);
			} else if (setting == "very fine") {
				n = CreateNPC(NPCtype008, x, y, z);
				n->State = 2.0f;
			}
		}

		RemoveItem(item);

	} else if (item->itemtemplate->name == "SCP-500-01" || item->itemtemplate->name == "Upgraded pill" || item->itemtemplate->name == "Pill") {
		if (setting == "rough" || setting == "coarse") {
			d = CreateDecal(0, x, 8.0f * RoomScale + 0.01f, z, 90.0f, float(Rand(360)), 0.0f);
			d->Size = 0.2f;
			EntityAlpha(d->obj, 0.8f);
			ScaleSprite(d->obj, d->Size, d->Size);
			RemoveItem(item);
		} else if (setting == "1:1") {
			it2 = CreateItem("Pill", "pill", x, y, z);
			RemoveItem(item);
		} else if (setting == "fine") {
			int no427Spawn = 0;
			for (it3 = bbFirst<Items>(); it3 != nullptr; it3 = bbAfter(it3)) {
				if (it3->itemtemplate->tempname == "scp427") {
					no427Spawn = 1;
					break;
				}
			}
			if (!no427Spawn) {
				it2 = CreateItem("SCP-427", "scp427", x, y, z);
			} else {
				it2 = CreateItem("Upgraded pill", "scp500death", x, y, z);
			}
			RemoveItem(item);
		} else if (setting == "very fine") {
			it2 = CreateItem("Upgraded pill", "scp500death", x, y, z);
			RemoveItem(item);
		}

	} else {
		if (item->itemtemplate->tempname == "cup") {
			if (setting == "rough" || setting == "coarse") {
				d = CreateDecal(0, x, 8.0f * RoomScale + 0.01f, z, 90.0f, float(Rand(360)), 0.0f);
				d->Size = 0.2f;
				EntityAlpha(d->obj, 0.8f);
				ScaleSprite(d->obj, d->Size, d->Size);
			} else if (setting == "1:1") {
				// CreateItem tints the liquid, so the new colour and alpha go in as arguments
				it2 = CreateItem("cup", "cup", x, y, z, 255 - item->r, 255 - item->g, 255 - item->b, item->a);
				it2->name = item->name;
			} else if (setting == "fine") {
				int cr = bbInt(Min(float(item->r) * Rnd(0.9f, 1.1f), 255.0f));
				int cg = bbInt(Min(float(item->g) * Rnd(0.9f, 1.1f), 255.0f));
				int cb = bbInt(Min(float(item->b) * Rnd(0.9f, 1.1f), 255.0f));
				it2 = CreateItem("cup", "cup", x, y, z, cr, cg, cb, item->a);
				it2->name = item->name;
				it2->state = item->state + 1.0f;
			} else if (setting == "very fine") {
				int cr = bbInt(Min(float(item->r) * Rnd(0.5f, 1.5f), 255.0f));
				int cg = bbInt(Min(float(item->g) * Rnd(0.5f, 1.5f), 255.0f));
				int cb = bbInt(Min(float(item->b) * Rnd(0.5f, 1.5f), 255.0f));
				it2 = CreateItem("cup", "cup", x, y, z, cr, cg, cb, item->a);
				it2->name = item->name;
				it2->state = Max(item->state * 2.0f, 2.0f);
				if (Rand(5) == 1) {
					ExplosionTimer = 135.0f;
				}
			}

			RemoveItem(item);
		} else if (item->itemtemplate->tempname == "paper") {
			if (setting == "rough" || setting == "coarse") {
				d = CreateDecal(7, x, 8.0f * RoomScale + 0.005f, z, 90.0f, float(Rand(360)), 0.0f);
				d->Size = 0.12f;
				ScaleSprite(d->obj, d->Size, d->Size);
			} else if (setting == "1:1") {
				switch (Rand(6)) {
					case 1: {
						it2 = CreateItem("Document SCP-106", "paper", x, y, z);
						break;
					}
					case 2: {
						it2 = CreateItem("Document SCP-079", "paper", x, y, z);
						break;
					}
					case 3: {
						it2 = CreateItem("Document SCP-173", "paper", x, y, z);
						break;
					}
					case 4: {
						it2 = CreateItem("Document SCP-895", "paper", x, y, z);
						break;
					}
					case 5: {
						it2 = CreateItem("Document SCP-682", "paper", x, y, z);
						break;
					}
					case 6: {
						it2 = CreateItem("Document SCP-860", "paper", x, y, z);
						break;
					}
				}
			} else if (setting == "fine" || setting == "very fine") {
				it2 = CreateItem("Origami", "misc", x, y, z);
			}

			RemoveItem(item);
		} else {
			PositionEntity(item->collider, x, y, z);
			ResetEntity(item->collider);
		}
	}

	if (it2 != nullptr) EntityType(it2->collider, HIT_ITEM);
}

void Use294() {
	int loc = 0, sep1 = 0, sep2 = 0, r = 0, g = 0, b = 0, glow = 0;
	float alpha = 0.0f;
	bbRef<Items> it;
	float x = 0.0f, y = 0.0f;
	int xtemp = 0, ytemp = 0;
	std::string strtemp;
	int temp = 0;

	ShowPointer();

	x = float((GraphicWidth >> 1) - (ImageWidth(Panel294) >> 1));
	y = float((GraphicHeight >> 1) - (ImageHeight(Panel294) >> 1));
	DrawImage(Panel294, bbInt(x), bbInt(y));
	if (Fullscreen) DrawImage(CursorIMG, ScaledMouseX(), ScaledMouseY());

	temp = 1;
	if (PlayerRoom->SoundCHN != 0) temp = 0;

	AAText(bbInt(x + 907.0f), bbInt(y + 185.0f), Input294, 1, 1);

	if (temp) {
		if (MouseHit1) {
			xtemp = bbInt(Floor((float(ScaledMouseX()) - x - 228.0f) / 35.5f));
			ytemp = bbInt(Floor((float(ScaledMouseY()) - y - 342.0f) / 36.5f));

			if (ytemp >= 0 && ytemp < 5) {
				if (xtemp >= 0 && xtemp < 10) PlaySound_Strict(ButtonSFX);
			}

			strtemp = "";

			temp = 0;

			switch (ytemp) {
				case 0: {
					strtemp = bbStr((xtemp + 1) % 10);
					break;
				}
				case 1: {
					switch (xtemp) {
						case 0: {
							strtemp = "Q";
							break;
						}
						case 1: {
							strtemp = "W";
							break;
						}
						case 2: {
							strtemp = "E";
							break;
						}
						case 3: {
							strtemp = "R";
							break;
						}
						case 4: {
							strtemp = "T";
							break;
						}
						case 5: {
							strtemp = "Y";
							break;
						}
						case 6: {
							strtemp = "U";
							break;
						}
						case 7: {
							strtemp = "I";
							break;
						}
						case 8: {
							strtemp = "O";
							break;
						}
						case 9: {
							strtemp = "P";
							break;
						}
					}
					break;
				}
				case 2: {
					switch (xtemp) {
						case 0: {
							strtemp = "A";
							break;
						}
						case 1: {
							strtemp = "S";
							break;
						}
						case 2: {
							strtemp = "D";
							break;
						}
						case 3: {
							strtemp = "F";
							break;
						}
						case 4: {
							strtemp = "G";
							break;
						}
						case 5: {
							strtemp = "H";
							break;
						}
						case 6: {
							strtemp = "J";
							break;
						}
						case 7: {
							strtemp = "K";
							break;
						}
						case 8: {
							strtemp = "L";
							break;
						}
						case 9: { // dispense
							temp = 1;
							break;
						}
					}
					break;
				}
				case 3: {
					switch (xtemp) {
						case 0: {
							strtemp = "Z";
							break;
						}
						case 1: {
							strtemp = "X";
							break;
						}
						case 2: {
							strtemp = "C";
							break;
						}
						case 3: {
							strtemp = "V";
							break;
						}
						case 4: {
							strtemp = "B";
							break;
						}
						case 5: {
							strtemp = "N";
							break;
						}
						case 6: {
							strtemp = "M";
							break;
						}
						case 7: {
							strtemp = "-";
							break;
						}
						case 8: {
							strtemp = " ";
							break;
						}
						case 9: {
							Input294 = Left(Input294, bbInt(Max(float(Len(Input294) - 1), 0.0f)));
							break;
						}
					}
					break;
				}
				case 4: {
					strtemp = " ";
					break;
				}
			}

			Input294 += strtemp;

			Input294 = Left(Input294, bbInt(Min(float(Len(Input294)), 15.0f)));

			if (temp & int(Input294 != "")) { // dispense
				Input294 = Trim(Lower(Input294));
				if (Left(Input294, bbInt(Min(7.0f, float(Len(Input294))))) == "cup of ") {
					Input294 = Right(Input294, Len(Input294) - 7);
				} else if (Left(Input294, bbInt(Min(9.0f, float(Len(Input294))))) == "a cup of ") {
					Input294 = Right(Input294, Len(Input294) - 9);
				}

				if (Input294 != "") {
					loc = GetINISectionLocation("DATA\\SCP-294.ini", Input294);
				}

				if (loc > 0) {
					strtemp = GetINIString2("DATA\\SCP-294.ini", loc, "dispensesound");
					if (strtemp == "") {
						PlayerRoom->SoundCHN = PlaySound_Strict(LoadTempSound("SFX\\SCP\\294\\dispense1.ogg"));
					} else {
						PlayerRoom->SoundCHN = PlaySound_Strict(LoadTempSound(strtemp));
					}

					if (GetINIInt2("DATA\\SCP-294.ini", loc, "explosion") == 1) {
						ExplosionTimer = 135.0f;
						DeathMSG = GetINIString2("DATA\\SCP-294.ini", loc, "deathmessage");
					}

					strtemp = GetINIString2("DATA\\SCP-294.ini", loc, "color");

					sep1 = Instr(strtemp, ",", 1);
					sep2 = Instr(strtemp, ",", sep1 + 1);
					r = bbInt(Trim(Left(strtemp, sep1 - 1)));
					g = bbInt(Trim(Mid(strtemp, sep1 + 1, sep2 - sep1 - 1)));
					b = bbInt(Trim(Right(strtemp, Len(strtemp) - sep2)));

					alpha = bbFloat(GetINIString2("DATA\\SCP-294.ini", loc, "alpha", "1.0"));
					glow = GetINIInt2("DATA\\SCP-294.ini", loc, "glow");
					// If alpha = 0 Then alpha = 1.0
					if (glow) alpha = -alpha;

					it = CreateItem("Cup", "cup", EntityX(PlayerRoom->Objects[1], 1), EntityY(PlayerRoom->Objects[1], 1), EntityZ(PlayerRoom->Objects[1], 1), r, g, b, alpha);
					it->name = "Cup of " + Input294;
					EntityType(it->collider, HIT_ITEM);

				} else {
					// out of range
					Input294 = "OUT OF RANGE";
					PlayerRoom->SoundCHN = PlaySound_Strict(LoadTempSound("SFX\\SCP\\294\\outofrange.ogg"));
				}
			}

		} // if mousehit1

		if (MouseHit2 || !Using294) {
			HidePointer();
			Using294 = 0;
			Input294 = "";
			MouseXSpeed();
			MouseYSpeed();
			MouseZSpeed();
			mouse_x_speed_1 = 0.0f;
			mouse_y_speed_1 = 0.0f;
		}

	} else { // playing a dispensing sound
		if (Input294 != "OUT OF RANGE") Input294 = "DISPENSING...";

		if (!ChannelPlaying(PlayerRoom->SoundCHN)) {
			if (Input294 != "OUT OF RANGE") {
				HidePointer();
				Using294 = 0;
				MouseXSpeed();
				MouseYSpeed();
				MouseZSpeed();
				mouse_x_speed_1 = 0.0f;
				mouse_y_speed_1 = 0.0f;
				bbRef<Events> e;
				for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
					if (e->room == PlayerRoom) {
						e->EventState2 = 0.0f;
						break;
					}
				}
			}
			Input294 = "";
			PlayerRoom->SoundCHN = 0;
		}
	}
}

void Use427() {
	int i = 0, pvt = 0;
	bbRef<Decals> de;
	int tempchn = 0;
	float prevI427Timer = I_427->Timer;

	if (I_427->Timer < 25200.0f) {
		if (I_427->Using == 1) {
			I_427->Timer += FPSfactor;
			if (Injuries > 0.0f) {
				Injuries = Max(Injuries - 0.0005f * FPSfactor, 0.0f);
			}
			if (Bloodloss > 0.0f && Injuries <= 1.0f) {
				Bloodloss = Max(Bloodloss - 0.001f * FPSfactor, 0.0f);
			}
			if (Infect > 0.0f) {
				Infect = Max(Infect - 0.001f * FPSfactor, 0.0f);
			}
			for (i = 0; i <= 5; i++) {
				if (SCP1025state[i] > 0.0f) {
					SCP1025state[i] = Max(SCP1025state[i] - 0.001f * FPSfactor, 0.0f);
				}
			}
			if (I_427->Sound[0] == 0) {
				I_427->Sound[0] = LoadSound_Strict("SFX\\SCP\\427\\Effect.ogg");
			}
			if (!ChannelPlaying(I_427->SoundCHN[0])) {
				I_427->SoundCHN[0] = PlaySound_Strict(I_427->Sound[0]);
			}
			if (I_427->Timer >= 12600.0f) {
				if (I_427->Sound[1] == 0) {
					I_427->Sound[1] = LoadSound_Strict("SFX\\SCP\\427\\Transform.ogg");
				}
				if (!ChannelPlaying(I_427->SoundCHN[1])) {
					I_427->SoundCHN[1] = PlaySound_Strict(I_427->Sound[1]);
				}
			}
			if (prevI427Timer < 4200.0f && I_427->Timer >= 4200.0f) {
				Msg = "You feel refreshed and energetic.";
				MsgTimer = 350.0f;
			} else if (prevI427Timer < 12600.0f && I_427->Timer >= 12600.0f) {
				Msg = "You feel gentle muscle spasms all over your body.";
				MsgTimer = 350.0f;
			} else if (prevI427Timer < 25200.0f && I_427->Timer >= 25200.0f) { // the timer passes 25200 here
				Msg = "Your muscles are swelling. You feel more powerful than ever.";
				MsgTimer = 350.0f;
			}
		} else {
			for (i = 0; i <= 1; i++) {
				if (I_427->SoundCHN[i] != 0) {
					if (ChannelPlaying(I_427->SoundCHN[i])) {
						StopChannel(I_427->SoundCHN[i]);
					}
				}
			}
		}
	} else {
		I_427->Timer += FPSfactor;
		if (prevI427Timer < 27300.0f && I_427->Timer >= 27300.0f) {
			Msg = "You can't feel your legs. But you don't need legs anymore.";
			MsgTimer = 350.0f;
		}
		if (I_427->Sound[0] == 0) {
			I_427->Sound[0] = LoadSound_Strict("SFX\\SCP\\427\\Effect.ogg");
		}
		if (I_427->Sound[1] == 0) {
			I_427->Sound[1] = LoadSound_Strict("SFX\\SCP\\427\\Transform.ogg");
		}
		for (i = 0; i <= 1; i++) {
			if (!ChannelPlaying(I_427->SoundCHN[i])) {
				I_427->SoundCHN[i] = PlaySound_Strict(I_427->Sound[i]);
			}
		}
		if (Rnd(200.0f) < 2.0f) {
			pvt = CreatePivot();
			float tmp = Rnd(-0.05f, 0.05f);
			PositionEntity(pvt, EntityX(Collider) + tmp, EntityY(Collider) - 0.05f, EntityZ(Collider) + Rnd(-0.05f, 0.05f));
			TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
			EntityPick(pvt, 0.3f);
			de = CreateDecal(20, PickedX(), PickedY() + 0.005f, PickedZ(), 90.0f, float(Rand(360)), 0.0f);
			de->Size = Rnd(0.03f, 0.08f) * 2.0f;
			EntityAlpha(de->obj, 1.0f);
			ScaleSprite(de->obj, de->Size, de->Size);
			tempchn = PlaySound_Strict(DripSFX(Rand(0, 2)));
			ChannelVolume(tempchn, Rnd(0.0f, 0.8f) * SFXVolume);
			ChannelPitch(tempchn, Rand(20000, 30000));
			FreeEntity(pvt);
			BlurTimer = 800.0f;
		}
		if (I_427->Timer >= 29400.0f) {
			Kill();
			DeathMSG = Chr(34) + "Requesting support from MTF Nu-7. We need more firepower to take this thing down." + Chr(34);
		} else if (I_427->Timer >= 27300.0f) {
			Crouch = 1;
		}
	}
}

int UpdateMTF() {
	if (PlayerRoom->RoomTemplate->Name == "gateaentrance") return 0;

	bbRef<Rooms> r;
	bbRef<NPCs> n;
	float dist = 0.0f;
	int i = 0;

	// mtf ei viela spawnannut, spawnataan jos pelaaja menee tarpeeksi lahelle gate b:ta
	if (bbEq(MTFtimer, 0.0f)) {
		if (Rand(30) == 1 && PlayerRoom->RoomTemplate->Name != "dimension1499") {
			bbRef<Rooms> entrance = nullptr;
			for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
				if (Lower(r->RoomTemplate->Name) == "gateaentrance") {
					entrance = r;
					break;
				}
			}

			if (entrance != nullptr) {
				if (bbAbs(EntityZ(entrance->obj) - EntityZ(Collider)) < 30.0f) {
					// If PlayerRoom\RoomTemplate\Name<>"room860" And PlayerRoom\RoomTemplate\Name<>"pocketdimension" Then
					if (PlayerInReachableRoom()) {
						// PlaySound_Strict LoadTempSound("SFX\Character\MTF\Announc.ogg")
						PlayAnnouncement("SFX\\Character\\MTF\\Announc.ogg");
					}

					MTFtimer = FPSfactor;
					bbRef<NPCs> leader;
					for (i = 0; i <= 2; i++) {
						n = CreateNPC(NPCtypeMTF, EntityX(entrance->obj) + 0.3f * float(i - 1), 1.0f, EntityZ(entrance->obj) + 8.0f);

						if (i == 0) {
							leader = n;
						} else {
							n->MTFLeader = leader;
						}

						n->PrevX = float(i);
					}
				}
			}
		}
	} else {
		if (MTFtimer <= 8400.0f) { // 70*120
			MTFtimer += FPSfactor;
		} else if (MTFtimer > 8400.0f && MTFtimer < 10000.0f) {
			if (PlayerInReachableRoom()) {
				PlayAnnouncement("SFX\\Character\\MTF\\AnnouncAfter1.ogg");
			}
			MTFtimer = 10000.0f;
		} else if (MTFtimer >= 10000.0f && MTFtimer <= 18400.0f) { // 70*120
			MTFtimer += FPSfactor;
		} else if (MTFtimer > 18400.0f && MTFtimer < 20000.0f) {
			if (PlayerInReachableRoom()) {
				PlayAnnouncement("SFX\\Character\\MTF\\AnnouncAfter2.ogg");
			}
			MTFtimer = 20000.0f;
		} else if (MTFtimer >= 20000.0f && MTFtimer <= 24200.0f) { // 70*120
			MTFtimer += FPSfactor;
		} else if (MTFtimer > 24200.0f && MTFtimer < 25000.0f) {
			if (PlayerInReachableRoom()) {
				// If the player has an SCP in their inventory play special voice line.
				for (i = 0; i <= MaxItemAmount - 1; i++) {
					if (Inventory(i) != nullptr) {
						if ((Left(Inventory(i)->itemtemplate->name, 4) == "SCP-") & (Left(Inventory(i)->itemtemplate->name, 7) != "SCP-035") & int(Left(Inventory(i)->itemtemplate->name, 7) != "SCP-093")) {
							PlayAnnouncement("SFX\\Character\\MTF\\ThreatAnnouncPossession.ogg");
							MTFtimer = 25000.0f;
							return 0;
							break;
						}
					}
				}

				PlayAnnouncement("SFX\\Character\\MTF\\ThreatAnnounc" + bbStr(Rand(1, 3)) + ".ogg");
			}
			MTFtimer = 25000.0f;

		} else if (MTFtimer >= 25000.0f && MTFtimer <= 29200.0f) { // 70*120
			MTFtimer += FPSfactor;
		} else if (MTFtimer > 29200.0f && MTFtimer < 30000.0f) {
			if (PlayerInReachableRoom()) {
				PlayAnnouncement("SFX\\Character\\MTF\\ThreatAnnouncFinal.ogg");
			}
			MTFtimer = 30000.0f;
		}
	}

	return 0;
}

void UpdateInfect() {
	bbRef<Events> e;
	int tex = 0;
	bbRef<Decals> de;
	bbRef<Particles> p;
	float temp = 0.0f;
	int i = 0;
	bbRef<Rooms> r;

	int teleportForInfect = 1;

	if (PlayerRoom->RoomTemplate->Name == "room860") {
		for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
			if (e->EventName == "room860") {
				if (bbEq(e->EventState, 1.0f)) {
					teleportForInfect = 0;
				}
				break;
			}
		}
	} else if (PlayerRoom->RoomTemplate->Name == "dimension1499" || PlayerRoom->RoomTemplate->Name == "pocketdimension" || PlayerRoom->RoomTemplate->Name == "gatea") {
		teleportForInfect = 0;
	} else if ((PlayerRoom->RoomTemplate->Name == "exit1") & (EntityY(Collider) > 1040.0f * RoomScale)) {
		teleportForInfect = 0;
	}

	if (Infect > 0.0f) {
		ShowEntity(InfectOverlay);

		if (Infect < 93.0f) {
			temp = Infect;
			if (!(I_427->Using & int(I_427->Timer < 25200.0f))) {
				Infect = Min(Infect + FPSfactor * 0.002f, 100.0f);
			}

			BlurTimer = Max(Infect * 3.0f * (2.0f - CrouchState), BlurTimer);

			HeartBeatRate = Max(HeartBeatRate, 100.0f);
			HeartBeatVolume = Max(HeartBeatVolume, Infect / 120.0f);

			EntityAlpha(InfectOverlay, Min(bbPow(Infect * 0.2f, 2.0f) / 1000.0f, 0.5f) * (Sin(float(MilliSecs2()) / 8.0f) + 2.0f));

			for (i = 0; i <= 6; i++) {
				if (Infect > double(i * 15 + 10) && temp <= double(i * 15 + 10)) {
					PlaySound_Strict(LoadTempSound("SFX\\SCP\\008\\Voices" + bbStr(i) + ".ogg"));
				}
			}

			if (Infect > 20.0f && temp <= 20.0f) {
				Msg = "You feel kinda feverish.";
				MsgTimer = 420.0f;
			} else if (Infect > 40.0f && temp <= 40.0f) {
				Msg = "You feel nauseated.";
				MsgTimer = 420.0f;
			} else if (Infect > 60.0f && temp <= 60.0f) {
				Msg = "The nausea's getting worse.";
				MsgTimer = 420.0f;
			} else if (Infect > 80.0f && temp <= 80.0f) {
				Msg = "You feel very faint.";
				MsgTimer = 420.0f;
			} else if (Infect >= 91.5f) {
				BlinkTimer = Max(Min(-10.0f * (Infect - 91.5f), BlinkTimer), -10.0f);
				IsZombie = 1;
				UnableToMove = 1;
				if (Infect >= 92.7f && temp < 92.7f) {
					if (teleportForInfect) {
						for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
							if (r->RoomTemplate->Name == "008") {
								PositionEntity(Collider, EntityX(r->Objects[7], 1), EntityY(r->Objects[7], 1), EntityZ(r->Objects[7], 1), 1);
								ResetEntity(Collider);
								r->NPC[0] = CreateNPC(NPCtypeD, EntityX(r->Objects[6], 1), EntityY(r->Objects[6], 1) + 0.2f, EntityZ(r->Objects[6], 1));
								r->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\008\\KillScientist1.ogg");
								r->NPC[0]->SoundChn = PlaySound_Strict(r->NPC[0]->Sound);
								tex = LoadTexture_Strict("GFX\\npcs\\scientist2.jpg");
								EntityTexture(r->NPC[0]->obj, tex);
								FreeTexture(tex);
								r->NPC[0]->State = 6.0f;
								PlayerRoom = r;
								UnableToMove = 0;
								break;
							}
						}
					}
				}
			}
		} else {
			temp = Infect;
			Infect = Min(Infect + FPSfactor * 0.004f, 100.0f);

			if (teleportForInfect) {
				if (Infect < 94.7f) {
					EntityAlpha(InfectOverlay, 0.5f * (Sin(float(MilliSecs2()) / 8.0f) + 2.0f));
					BlurTimer = 900.0f;

					if (Infect > 94.5f) BlinkTimer = Max(Min(-50.0f * (Infect - 94.5f), BlinkTimer), -10.0f);
					PointEntity(Collider, PlayerRoom->NPC[0]->Collider);
					PointEntity(PlayerRoom->NPC[0]->Collider, Collider);
					PointEntity(Camera, PlayerRoom->NPC[0]->Collider, EntityRoll(Camera));
					ForceMove = 0.75f;
					Injuries = 2.5f;
					Bloodloss = 0.0f;
					UnableToMove = 0;

					Animate2(PlayerRoom->NPC[0]->obj, AnimTime(PlayerRoom->NPC[0]->obj), 357, 381, 0.3f);
				} else if (Infect < 98.5f) {
					EntityAlpha(InfectOverlay, 0.5f * (Sin(float(MilliSecs2()) / 5.0f) + 2.0f));
					BlurTimer = 950.0f;

					ForceMove = 0.0f;
					UnableToMove = 1;
					PointEntity(Camera, PlayerRoom->NPC[0]->Collider);

					if (temp < 94.7f) {
						PlayerRoom->NPC[0]->Sound = LoadSound_Strict("SFX\\SCP\\008\\KillScientist2.ogg");
						PlayerRoom->NPC[0]->SoundChn = PlaySound_Strict(PlayerRoom->NPC[0]->Sound);

						DeathMSG = "Subject D-9341 found ingesting Dr. [REDACTED] at Sector [REDACTED]. Subject was immediately terminated by Nine-Tailed Fox and sent for autopsy. ";
						DeathMSG += "SCP-008 infection was confirmed, after which the body was incinerated.";

						Kill();
						de = CreateDecal(3, EntityX(PlayerRoom->NPC[0]->Collider), 544.0f * RoomScale + 0.01f, EntityZ(PlayerRoom->NPC[0]->Collider), 90.0f, Rnd(360.0f), 0.0f);
						de->Size = 0.8f;
						ScaleSprite(de->obj, de->Size, de->Size);
					} else if (Infect > 96.0f) {
						BlinkTimer = Max(Min(-10.0f * (Infect - 96.0f), BlinkTimer), -10.0f);
					} else {
						KillTimer = Max(-350.0f, KillTimer);
					}

					if (bbEq(PlayerRoom->NPC[0]->State2, 0.0f)) {
						Animate2(PlayerRoom->NPC[0]->obj, AnimTime(PlayerRoom->NPC[0]->obj), 13, 19, 0.3f, 0);
						if (AnimTime(PlayerRoom->NPC[0]->obj) >= 19.0f) PlayerRoom->NPC[0]->State2 = 1.0f;
					} else {
						Animate2(PlayerRoom->NPC[0]->obj, AnimTime(PlayerRoom->NPC[0]->obj), 19, 13, -0.3f);
						if (AnimTime(PlayerRoom->NPC[0]->obj) <= 13.0f) PlayerRoom->NPC[0]->State2 = 0.0f;
					}

					if (ParticleAmount > 0) {
						if (Rand(50) == 1) {
							p = CreateParticle(EntityX(PlayerRoom->NPC[0]->Collider), EntityY(PlayerRoom->NPC[0]->Collider), EntityZ(PlayerRoom->NPC[0]->Collider), 5, Rnd(0.05f, 0.1f), 0.15f, 200);
							p->speed = 0.01f;
							p->SizeChange = 0.01f;
							p->A = 0.5f;
							p->Achange = -0.01f;
							float tmp = Rnd(360.0f);
							RotateEntity(p->pvt, Rnd(360.0f), tmp, 0.0f);
						}
					}

					PositionEntity(Head, EntityX(PlayerRoom->NPC[0]->Collider, 1), EntityY(PlayerRoom->NPC[0]->Collider, 1) + 0.65f, EntityZ(PlayerRoom->NPC[0]->Collider, 1), 1);
					RotateEntity(Head, (1.0f + Sin(float(MilliSecs2()) / 5.0f)) * 15.0f, float(PlayerRoom->angle - 180), 0.0f, 1);
					MoveEntity(Head, 0.0f, 0.0f, -0.4f);
					TurnEntity(Head, 80.0f + Sin(float(MilliSecs2()) / 5.0f) * 30.0f, Sin(float(MilliSecs2()) / 5.0f) * 40.0f, 0.0f);
				}
			} else {
				Kill();
				BlinkTimer = Max(Min(-10.0f * (Infect - 96.0f), BlinkTimer), -10.0f);
				if (PlayerRoom->RoomTemplate->Name == "dimension1499") {
					DeathMSG = "The whereabouts of SCP-1499 are still unknown, but a recon team has been dispatched to investigate reports of a violent attack to a church in the Russian town of [REDACTED].";
				} else if (PlayerRoom->RoomTemplate->Name == "gatea" || PlayerRoom->RoomTemplate->Name == "exit1") {
					DeathMSG = "Subject D-9341 found wandering around Gate ";
					if (PlayerRoom->RoomTemplate->Name == "gatea") {
						DeathMSG += "A";
					} else {
						DeathMSG += "B";
					}
					DeathMSG += ". Subject was immediately terminated by Nine-Tailed Fox and sent for autopsy. ";
					DeathMSG += "SCP-008 infection was confirmed, after which the body was incinerated.";
				} else {
					DeathMSG = "";
				}
			}
		}

	} else {
		HideEntity(InfectOverlay);
	}
}

// --------------------------------------- math -------------------------------------------------------

int GenerateSeedNumber(const std::string &seed) {
	int i = 0;
	int temp = 0;
	int shift = 0;
	for (i = 1; i <= Len(seed); i++) {
		temp = temp ^ bbShl(Asc(Mid(seed, i, 1)), shift);
		shift = (shift + 1) % 24;
	}
	return temp;
}

float Distance(float x1, float y1, float x2, float y2) {
	float x = x2 - x1, y = y2 - y1;
	return Sqr(x * x + y * y);
}

float CurveValue(float number, float old, float smooth) {
	if (bbEq(FPSfactor, 0.0f)) return old;

	if (number < old) {
		return Max(old + (number - old) * (1.0f / smooth * FPSfactor), number);
	} else {
		return Min(old + (number - old) * (1.0f / smooth * FPSfactor), number);
	}
	return 0.0f;
}

float CurveAngle(float val, float old, float smooth) {
	if (bbEq(FPSfactor, 0.0f)) return old;

	float diff = WrapAngle(val) - WrapAngle(old);
	if (diff > 180.0f) diff -= 360.0f;
	if (diff < -180.0f) diff += 360.0f;
	return WrapAngle(old + diff * (1.0f / smooth * FPSfactor));
}

float WrapAngle(float angle) {
	if (bbEq(angle, INFINITY_)) return 0.0f;
	while (angle < 0.0f) {
		angle += 360.0f;
	}
	while (angle >= 360.0f) {
		angle -= 360.0f;
	}
	return angle;
}

float GetAngle(float x1, float y1, float x2, float y2) {
	return ATan2(y2 - y1, x2 - x1);
}

int CircleToLineSegIsect(float cx, float cy, float r, float l1x, float l1y, float l2x, float l2y) {
	// Palauttaa:
	//  True (1) kun:
	//      Ympyra [keskipiste = (cx, cy): sade = r]
	//      leikkaa janan, joka kulkee pisteiden (l1x, l1y) & (l2x, l2y) kaitta
	//  False (0) muulloin

	// Ympyran keskipisteen ja (ainakin toisen) janan paatepisteen etaisyys < r
	// -> leikkaus
	if (Distance(cx, cy, l1x, l1y) <= r) {
		return 1;
	}

	if (Distance(cx, cy, l2x, l2y) <= r) {
		return 1;
	}

	// Vektorit (janan vektori ja vektorit janan paatepisteista ympyran keskipisteeseen)
	float SegVecX = l2x - l1x;
	float SegVecY = l2y - l1y;

	float PntVec1X = cx - l1x;
	float PntVec1Y = cy - l1y;

	float PntVec2X = cx - l2x;
	float PntVec2Y = cy - l2y;

	// Em. vektorien pistetulot
	float dp1 = SegVecX * PntVec1X + SegVecY * PntVec1Y;
	float dp2 = -SegVecX * PntVec2X - SegVecY * PntVec2Y;

	// Tarkistaa onko toisen pistetulon arvo 0
	// tai molempien merkki sama
	if (bbEq(dp1, 0.0f) || bbEq(dp2, 0.0f)) {
	} else if ((dp1 > 0.0f && dp2 > 0.0f) || (dp1 < 0.0f && dp2 < 0.0f)) {
	} else {
		// Ei kumpikaan -> ei leikkausta
		return 0;
	}

	// Janan paatepisteiden kautta kulkevan suoran ;yhtalo; (ax + by + c = 0)
	float a = (l2y - l1y) / (l2x - l1x);
	float b = -1.0f;
	float c = -(l2y - l1y) / (l2x - l1x) * l1x + l1y;

	// Ympyran keskipisteen etaisyys suorasta
	float d = bbAbs(a * cx + b * cy + c) / Sqr(a * a + b * b);

	// Ympyra on liian kaukana
	// -> ei leikkausta
	if (d > r) return 0;

	// Local kateetin_pituus# = Cos(angle) * hyp

	// Jos paastaan tanne saakka, ympyra ja jana leikkaavat (tai ovat sisakkain)
	return 1;
}

float Min(float a, float b) {
	if (a < b) {
		return a;
	} else {
		return b;
	}
	return 0.0f;
}

float Max(float a, float b) {
	if (a > b) {
		return a;
	} else {
		return b;
	}
	return 0.0f;
}

float point_direction(float x1, float z1, float x2, float z2) {
	float dx = 0.0f, dz = 0.0f;
	dx = x1 - x2;
	dz = z1 - z2;
	return ATan2(dz, dx);
}

float point_distance(float x1, float z1, float x2, float z2) {
	float dx = 0.0f, dy = 0.0f;
	dx = x1 - x2;
	dy = z1 - z2;
	return Sqr(dx * dx + dy * dy);
}

float angleDist(float a0, float a1) {
	float b = a0 - a1;
	float bb = 0.0f;
	if (b < -180.0f) {
		bb = b + 360.0f;
	} else if (b > 180.0f) {
		bb = b - 360.0f;
	} else {
		bb = b;
	}
	return bb;
}

float Inverse(float number) {
	return 1.0f - number;
}

float Rnd_Array(float numb1, float numb2, float Array1, float Array2) {
	int whatarray = Rand(1, 2);

	if (whatarray == 1) {
		return Rnd(Array1, numb1);
	} else {
		return Rnd(numb2, Array2);
	}

	return 0.0f;
}

bbRef<Decals> CreateDecal(int id, float x, float y, float z, float pitch, float yaw, float roll) {
	bbRef<Decals> d = bbNew<Decals>();

	d->x = x;
	d->y = y;
	d->z = z;
	d->pitch = pitch;
	d->yaw = yaw;
	d->roll = roll;

	d->MaxSize = 1.0f;

	d->Alpha = 1.0f;
	d->Size = 1.0f;
	d->obj = CreateSprite();
	d->blendmode = 1;

	EntityTexture(d->obj, DecalTextures(id));
	EntityFX(d->obj, 0);
	SpriteViewMode(d->obj, 2);
	PositionEntity(d->obj, x, y, z);
	RotateEntity(d->obj, pitch, yaw, roll);

	d->ID = id;

	if (DecalTextures(id) == 0 || d->obj == 0) return nullptr;

	return d;
}

void UpdateDecals() {
	bbRef<Decals> d;
	for (d = bbFirst<Decals>(); d != nullptr; d = bbAfter(d)) {
		if (bbNe(d->SizeChange, 0.0f)) {
			d->Size += d->SizeChange * FPSfactor;
			ScaleSprite(d->obj, d->Size, d->Size);

			switch (d->ID) {
				case 0: {
					if (d->Timer <= 0.0f) {
						float angle = float(Rand(360));
						float temp = Rnd(d->Size);
						bbRef<Decals> d2 = CreateDecal(1, EntityX(d->obj) + Cos(angle) * temp, EntityY(d->obj) - 0.0005f, EntityZ(d->obj) + Sin(angle) * temp, EntityPitch(d->obj), Rnd(360.0f), EntityRoll(d->obj));
						d2->Size = Rnd(0.1f, 0.5f);
						ScaleSprite(d2->obj, d2->Size, d2->Size);
						float tmp = Rnd(0.1f, 0.5f);
						PlaySound2(DecaySFX(Rand(1, 3)), Camera, d2->obj, 10.0f, tmp);
						// d\Timer = d\Timer + Rand(50,150)
						d->Timer = float(Rand(50, 100));
					} else {
						d->Timer -= FPSfactor;
					}
					// Case 6
					//	EntityBlend d\obj, 2
					break;
				}
			}

			if (d->Size >= d->MaxSize) {
				d->SizeChange = 0.0f;
				d->Size = d->MaxSize;
			}
		}

		if (bbNe(d->AlphaChange, 0.0f)) {
			d->Alpha = Min(d->Alpha + FPSfactor * d->AlphaChange, 1.0f);
			EntityAlpha(d->obj, d->Alpha);
		}

		if (d->lifetime > 0.0f) {
			d->lifetime = Max(d->lifetime - FPSfactor, 5.0f);
		}

		if (d->Size <= 0.0f || d->Alpha <= 0.0f || bbEq(d->lifetime, 5.0f)) {
			FreeEntity(d->obj);
			bbDelete(d);
		}
	}
}

std::string ReadINILine(bbRef<INIFile> file) {
	int rdbyte = 0;
	int firstbyte = 1;
	int offset = file->bankOffset;
	int bank = file->bank;
	std::string retStr = "";
	rdbyte = PeekByte(bank, offset);
	while ((firstbyte | int(rdbyte != 13 && rdbyte != 10)) & int(offset < file->size)) {
		rdbyte = PeekByte(bank, offset);
		if (rdbyte != 13 && rdbyte != 10) {
			firstbyte = 0;
			retStr += Chr(rdbyte);
		}
		offset++;
	}
	file->bankOffset = offset;
	return retStr;
}

std::string UpdateINIFile(const std::string &filename) {
	bbRef<INIFile> k;
	bbRef<INIFile> file = nullptr;
	for (k = bbFirst<INIFile>(); k != nullptr; k = bbAfter(k)) {
		if (k->name == Lower(filename)) {
			file = k;
		}
	}

	if (file == nullptr) return "";

	if (file->bank != 0) FreeBank(file->bank);
	int f = ReadFile(file->name);
	int fleSize = 1;
	while (fleSize < FileSize(file->name)) {
		fleSize *= 2;
	}
	file->bank = CreateBank(fleSize);
	file->size = 0;
	while (!Eof(f)) {
		PokeByte(file->bank, file->size, ReadByte(f));
		file->size++;
	}
	CloseFile(f);
	return "";
}

std::string GetINIString(std::string file, std::string section, std::string parameter, std::string defaultvalue) {
	bbRef<INIFile> k;
	std::string TemporaryString = "";

	bbRef<INIFile> lfile = nullptr;
	for (k = bbFirst<INIFile>(); k != nullptr; k = bbAfter(k)) {
		if (k->name == Lower(file)) {
			lfile = k;
		}
	}

	if (lfile == nullptr) {
		DebugLog("CREATE BANK FOR " + file);
		lfile = bbNew<INIFile>();
		lfile->name = Lower(file);
		lfile->bank = 0;
		UpdateINIFile(lfile->name);
	}

	lfile->bankOffset = 0;

	section = Lower(section);

	// While Not Eof(f)
	while (lfile->bankOffset < lfile->size) {
		std::string strtemp = ReadINILine(lfile);
		if (Left(strtemp, 1) == "[") {
			strtemp = Lower(strtemp);
			if (Mid(strtemp, 2, Len(strtemp) - 2) == section) {
				do {
					TemporaryString = ReadINILine(lfile);
					if (Lower(Trim(Left(TemporaryString, bbInt(Max(float(Instr(TemporaryString, "=") - 1), 0.0f))))) == Lower(parameter)) {
						// CloseFile f
						return Trim(Right(TemporaryString, Len(TemporaryString) - Instr(TemporaryString, "=")));
					}
				} while (!(Left(TemporaryString, 1) == "[" || lfile->bankOffset >= lfile->size));

				// CloseFile f
				return defaultvalue;
			}
		}
	}

	return defaultvalue;
}

int GetINIInt(std::string file, std::string section, std::string parameter, int defaultvalue) {
	std::string txt = GetINIString(file, section, parameter, bbStr(defaultvalue));
	if (Lower(txt) == "true") {
		return 1;
	} else if (Lower(txt) == "false") {
		return 0;
	} else {
		return bbInt(txt);
	}
	return 0;
}

float GetINIFloat(std::string file, std::string section, std::string parameter, float defaultvalue) {
	return bbFloat(GetINIString(file, section, parameter, bbStr(defaultvalue)));
}

std::string GetINIString2(const std::string &file, int start, const std::string &parameter, const std::string &defaultvalue) {
	std::string TemporaryString = "";
	int f = ReadFile(file);

	int n = 0;
	while (!Eof(f)) {
		std::string strtemp = ReadLine(f);
		n++;
		if (n == start) {
			do {
				TemporaryString = ReadLine(f);
				if (Lower(Trim(Left(TemporaryString, bbInt(Max(float(Instr(TemporaryString, "=") - 1), 0.0f))))) == Lower(parameter)) {
					CloseFile(f);
					return Trim(Right(TemporaryString, Len(TemporaryString) - Instr(TemporaryString, "=")));
				}
			} while (!(int(Left(TemporaryString, 1) == "[") | Eof(f)));
			CloseFile(f);
			return defaultvalue;
		}
	}

	CloseFile(f);

	return defaultvalue;
}

int GetINIInt2(const std::string &file, int start, const std::string &parameter, const std::string &defaultvalue) {
	std::string txt = GetINIString2(file, start, parameter, defaultvalue);
	if (Lower(txt) == "true") {
		return 1;
	} else if (Lower(txt) == "false") {
		return 0;
	} else {
		return bbInt(txt);
	}
	return 0;
}

int GetINISectionLocation(const std::string &file, std::string section) {
	int Temp = 0;
	int f = ReadFile(file);

	section = Lower(section);

	int n = 0;
	int prefixLine = 0;
	while (!Eof(f)) {
		std::string strtemp = ReadLine(f);
		n++;
		if (Left(strtemp, 1) == "[") {
			strtemp = Lower(strtemp);
			// A section [A|B|C] with a name equal to the input wins. The original took the first section where the
			// input starts a name ("me" gave [Iron|Steel|Metal...]) and skipped a section where the input first
			// appears inside another name ("106" in "SCP-106|106"). That rule stays as the fallback: the SCP-294
			// keypad cuts long names to 15 characters.
			size_t close = strtemp.find(']');
			std::string names = strtemp.substr(1, close == std::string::npos ? std::string::npos : close - 1);
			for (size_t start = 0;;) {
				size_t bar = names.find('|', start);
				if (Trim(names.substr(start, bar == std::string::npos ? std::string::npos : bar - start)) == section) {
					CloseFile(f);
					return n;
				}
				if (bar == std::string::npos) break;
				start = bar + 1;
			}
			Temp = Instr(strtemp, section);
			if (Temp > 0 && prefixLine == 0) {
				if ((Mid(strtemp, Temp - 1, 1) == "[") | (Mid(strtemp, Temp - 1, 1) == "|")) {
					prefixLine = n;
				}
			}
		}
	}

	CloseFile(f);
	return prefixLine;
}

int PutINIValue(const std::string &file, std::string INI_sSection, std::string INI_sKey, std::string INI_sValue) {
	// Returns: True (Success) Or False (Failed)

	INI_sSection = "[" + Trim(INI_sSection) + "]";
	std::string INI_sUpperSection = Upper(INI_sSection);
	INI_sKey = Trim(INI_sKey);
	INI_sValue = Trim(INI_sValue);
	std::string INI_sFilename = file;

	// Retrieve the INI Data (If it exists)

	std::string INI_sContents = INI_FileToString(INI_sFilename);

	// (Re)Create the INI file updating/adding the SECTION, KEY And VALUE

	int INI_bWrittenKey = 0;
	int INI_bSectionFound = 0;
	std::string INI_sCurrentSection = "";

	int INI_lFileHandle = WriteFile(INI_sFilename);
	if (INI_lFileHandle == 0) return 0; // Create file failed!

	int INI_lOldPos = 1;
	int INI_lPos = Instr(INI_sContents, Chr(0));

	while (INI_lPos != 0) {
		std::string INI_sTemp = Mid(INI_sContents, INI_lOldPos, INI_lPos - INI_lOldPos);

		if (INI_sTemp != "") {
			if ((Left(INI_sTemp, 1) == "[") & (Right(INI_sTemp, 1) == "]")) {
				// Process SECTION

				if (INI_sCurrentSection == INI_sUpperSection && INI_bWrittenKey == 0) {
					INI_bWrittenKey = INI_CreateKey(INI_lFileHandle, INI_sKey, INI_sValue);
				}
				INI_sCurrentSection = Upper(INI_CreateSection(INI_lFileHandle, INI_sTemp));
				if (INI_sCurrentSection == INI_sUpperSection) INI_bSectionFound = 1;

			} else {
				if (Left(INI_sTemp, 1) == ":") {
					WriteLine(INI_lFileHandle, INI_sTemp);
				} else {
					// KEY=VALUE
					int lEqualsPos = Instr(INI_sTemp, "=");
					if (lEqualsPos != 0) {
						if ((INI_sCurrentSection == INI_sUpperSection) & (Upper(Trim(Left(INI_sTemp, lEqualsPos - 1))) == Upper(INI_sKey))) {
							if (INI_sValue != "") INI_CreateKey(INI_lFileHandle, INI_sKey, INI_sValue);
							INI_bWrittenKey = 1;
						} else {
							WriteLine(INI_lFileHandle, INI_sTemp);
						}
					}
				}
			}
		}

		// Move through the INI file...

		INI_lOldPos = INI_lPos + 1;
		INI_lPos = Instr(INI_sContents, Chr(0), INI_lOldPos);
	}

	// KEY wasn;t found in the INI file - Append a New SECTION If required And create our KEY=VALUE Line

	if (INI_bWrittenKey == 0) {
		if (INI_bSectionFound == 0) INI_CreateSection(INI_lFileHandle, INI_sSection);
		INI_CreateKey(INI_lFileHandle, INI_sKey, INI_sValue);
	}

	CloseFile(INI_lFileHandle);

	return 1; // Success
}

std::string INI_FileToString(const std::string &INI_sFilename) {
	std::string INI_sString = "";
	int INI_lFileHandle = ReadFile(INI_sFilename);
	if (INI_lFileHandle != 0) {
		while (!Eof(INI_lFileHandle)) {
			INI_sString = INI_sString + ReadLine(INI_lFileHandle) + Chr(0);
		}
		CloseFile(INI_lFileHandle);
	}
	return INI_sString;
}

std::string INI_CreateSection(int INI_lFileHandle, const std::string &INI_sNewSection) {
	if (FilePos(INI_lFileHandle) != 0) WriteLine(INI_lFileHandle, ""); // Blank Line between sections
	WriteLine(INI_lFileHandle, INI_sNewSection);
	return INI_sNewSection;
}

int INI_CreateKey(int INI_lFileHandle, const std::string &INI_sKey, const std::string &INI_sValue) {
	WriteLine(INI_lFileHandle, INI_sKey + " = " + INI_sValue);
	return 1;
}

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

// --------------------------------------- MakeCollBox -functions -------------------------------------------------------

// Create a collision box For a mesh entity taking into account entity scale
// (will not work in non-uniform scaled space)
void MakeCollBox(int mesh) {
	float sx = EntityScaleX(mesh, 1);
	float sy = Max(EntityScaleY(mesh, 1), 0.001f);
	float sz = EntityScaleZ(mesh, 1);
	GetMeshExtents(mesh);
	EntityBox(mesh, Mesh_MinX * sx, Mesh_MinY * sy, Mesh_MinZ * sz, Mesh_MagX * sx, Mesh_MagY * sy, Mesh_MagZ * sz);
}

// Find mesh extents
void GetMeshExtents(int Mesh) {
	int s = 0, surf = 0, surfs = 0, v = 0, verts = 0;
	float x = 0.0f, y = 0.0f, z = 0.0f;
	float minx = INFINITY_;
	float miny = INFINITY_;
	float minz = INFINITY_;
	float maxx = -INFINITY_;
	float maxy = -INFINITY_;
	float maxz = -INFINITY_;

	surfs = CountSurfaces(Mesh);

	for (s = 1; s <= surfs; s++) {
		surf = GetSurface(Mesh, s);
		verts = CountVertices(surf);

		for (v = 0; v <= verts - 1; v++) {
			x = VertexX(surf, v);
			y = VertexY(surf, v);
			z = VertexZ(surf, v);

			if (x < minx) minx = x;
			if (x > maxx) maxx = x;
			if (y < miny) miny = y;
			if (y > maxy) maxy = y;
			if (z < minz) minz = z;
			if (z > maxz) maxz = z;
		}
	}

	Mesh_MinX = minx;
	Mesh_MinY = miny;
	Mesh_MinZ = minz;
	Mesh_MaxX = maxx;
	Mesh_MaxY = maxy;
	Mesh_MaxZ = maxz;
	Mesh_MagX = maxx - minx;
	Mesh_MagY = maxy - miny;
	Mesh_MagZ = maxz - minz;
}

float EntityScaleX(int entity, int globl) {
	if (globl) {
		TFormVector(1.0f, 0.0f, 0.0f, entity, 0);
	} else {
		TFormVector(1.0f, 0.0f, 0.0f, entity, GetParent(entity));
	}
	return Sqr(TFormedX() * TFormedX() + TFormedY() * TFormedY() + TFormedZ() * TFormedZ());
}

float EntityScaleY(int entity, int globl) {
	if (globl) {
		TFormVector(0.0f, 1.0f, 0.0f, entity, 0);
	} else {
		TFormVector(0.0f, 1.0f, 0.0f, entity, GetParent(entity));
	}
	return Sqr(TFormedX() * TFormedX() + TFormedY() * TFormedY() + TFormedZ() * TFormedZ());
}

float EntityScaleZ(int entity, int globl) {
	if (globl) {
		TFormVector(0.0f, 0.0f, 1.0f, entity, 0);
	} else {
		TFormVector(0.0f, 0.0f, 1.0f, entity, GetParent(entity));
	}
	return Sqr(TFormedX() * TFormedX() + TFormedY() * TFormedY() + TFormedZ() * TFormedZ());
}

int Graphics3DExt(int width, int height, int depth, int mode) {
	// If FE_InitExtFlag = 1 Then DeInitExt() ;prevent FastExt from breaking itself
	Graphics3D(width, height, depth, mode);
	InitFastResize();
	// InitExt()
	AntiAlias(GetINIInt(OptionFile, "options", "antialias"));
	// TextureAnisotropy% (GetINIInt(OptionFile,"options","anisotropy"),-1)
	return 0;
}

int ResizeImage2(int image, int width, int height) {
	int img = 0, oldWidth = 0, oldHeight = 0;
	img = CreateImage(width, height);

	oldWidth = ImageWidth(image);
	oldHeight = ImageHeight(image);
	CopyRect(0, 0, oldWidth, oldHeight, 1024 - (oldWidth >> 1), 1024 - (oldHeight >> 1), ImageBuffer(image), TextureBuffer(fresize_texture));
	SetBuffer(BackBuffer());
	ScaleRender(0.0f, 0.0f, 2048.0f / float(RealGraphicWidth) * float(width) / float(oldWidth), 2048.0f / float(RealGraphicWidth) * float(height) / float(oldHeight));
	// might want to replace Float(GraphicWidth) with Max(GraphicWidth,GraphicHeight) if portrait sizes cause issues
	// everyone uses landscape so it's probably a non-issue
	CopyRect((RealGraphicWidth >> 1) - (width >> 1), (RealGraphicHeight >> 1) - (height >> 1), width, height, 0, 0, BackBuffer(), ImageBuffer(img));

	FreeImage(image);
	return img;
}

void RenderWorld2() {
	int i = 0, temp = 0, temp2 = 0, k = 0, l = 0;
	bbRef<NPCs> np;
	float dist = 0.0f, yawvalue = 0.0f, xvalue = 0.0f, pitchvalue = 0.0f, yvalue = 0.0f;
	CameraProjMode(ark_blur_cam, 0);
	CameraProjMode(Camera, 1);

	if (WearingNightVision > 0 && WearingNightVision < 3) {
		AmbientLight(Min(float(Brightness * 2), 255.0f), Min(float(Brightness * 2), 255.0f), Min(float(Brightness * 2), 255.0f));
	} else if (WearingNightVision == 3) {
		AmbientLight(255.0f, 255.0f, 255.0f);
	} else if (PlayerRoom != nullptr) {
		if (PlayerRoom->RoomTemplate->Name != "173" && PlayerRoom->RoomTemplate->Name != "exit1" && PlayerRoom->RoomTemplate->Name != "gatea") {
			AmbientLight(float(Brightness), float(Brightness), float(Brightness));
		}
	}

	IsNVGBlinking = 0;
	HideEntity(NVBlink);

	CameraViewport(Camera, 0, 0, GraphicWidth, GraphicHeight);

	int hasBattery = 2;
	int power = 0;
	if (WearingNightVision == 1 || WearingNightVision == 2) {
		for (i = 0; i <= MaxItemAmount - 1; i++) {
			if (Inventory(i) != nullptr) {
				if ((WearingNightVision == 1 && Inventory(i)->itemtemplate->tempname == "nvgoggles") || (WearingNightVision == 2 && Inventory(i)->itemtemplate->tempname == "supernv")) {
					Inventory(i)->state -= FPSfactor * (0.02f * float(WearingNightVision));
					power = bbInt(Inventory(i)->state);
					if (Inventory(i)->state <= 0.0f) { // this nvg can't be used
						hasBattery = 0;
						Msg = "The batteries in these night vision goggles died.";
						BlinkTimer = -1.0f;
						MsgTimer = 350.0f;
						break;
					} else if (Inventory(i)->state <= 100.0f) {
						hasBattery = 1;
					}
				}
			}
		}

		if (hasBattery) {
			RenderWorld();
		}
	} else {
		RenderWorld();
	}

	CurrTrisAmount = TrisRendered();

	if (hasBattery == 0 && WearingNightVision != 3) {
		IsNVGBlinking = 1;
		ShowEntity(NVBlink);
	}

	if (BlinkTimer < -16.0f || BlinkTimer > -6.0f) {
		if (WearingNightVision == 2 && hasBattery != 0) { // show a HUD
			NVTimer -= FPSfactor;

			if (NVTimer <= 0.0f) {
				for (np = bbFirst<NPCs>(); np != nullptr; np = bbAfter(np)) {
					np->NVX = EntityX(np->Collider, 1);
					np->NVY = EntityY(np->Collider, 1);
					np->NVZ = EntityZ(np->Collider, 1);
				}
				IsNVGBlinking = 1;
				ShowEntity(NVBlink);
				if (NVTimer <= -10.0f) {
					NVTimer = 600.0f;
				}
			}

			Color(255, 255, 255);

			AASetFont(Font3);

			int plusY = 0;
			if (hasBattery == 1) plusY = 40;

			AAText(GraphicWidth >> 1, bbInt(float(20 + plusY) * MenuScale), "REFRESHING DATA IN", 1, 0);

			AAText(GraphicWidth >> 1, bbInt(float(60 + plusY) * MenuScale), bbStr(Max(bbFloat(f2s(NVTimer / 60.0f, 1)), 0.0f)), 1, 0);
			AAText(GraphicWidth >> 1, bbInt(float(100 + plusY) * MenuScale), "SECONDS", 1, 0);

			temp = CreatePivot();
			temp2 = CreatePivot();
			PositionEntity(temp, EntityX(Collider), EntityY(Collider), EntityZ(Collider));

			Color(255, 255, 255); // *(NVTimer/600.0)

			for (np = bbFirst<NPCs>(); np != nullptr; np = bbAfter(np)) {
				if (np->NVName != "" && !np->HideFromNVG) { // don't waste your time if the string is empty
					PositionEntity(temp2, np->NVX, np->NVY, np->NVZ);
					dist = EntityDistance(temp2, Collider);
					if (dist < 23.5f) { // don't draw text if the NPC is too far away
						PointEntity(temp, temp2);
						yawvalue = WrapAngle(EntityYaw(Camera) - EntityYaw(temp));
						xvalue = 0.0f;
						if (yawvalue > 90.0f && yawvalue <= 180.0f) {
							xvalue = Sin(90.0f) / 90.0f * yawvalue;
						} else if (yawvalue > 180.0f && yawvalue < 270.0f) {
							xvalue = Sin(270.0f) / yawvalue * 270.0f;
						} else {
							xvalue = Sin(yawvalue);
						}
						pitchvalue = WrapAngle(EntityPitch(Camera) - EntityPitch(temp));
						yvalue = 0.0f;
						if (pitchvalue > 90.0f && pitchvalue <= 180.0f) {
							yvalue = Sin(90.0f) / 90.0f * pitchvalue;
						} else if (pitchvalue > 180.0f && pitchvalue < 270.0f) {
							yvalue = Sin(270.0f) / pitchvalue * 270.0f;
						} else {
							yvalue = Sin(pitchvalue);
						}

						if (!IsNVGBlinking) {
							AAText(bbInt(float(GraphicWidth >> 1) + xvalue * float(GraphicWidth >> 1)), bbInt(float(GraphicHeight >> 1) - yvalue * float(GraphicHeight >> 1)), np->NVName, 1, 1);
							AAText(bbInt(float(GraphicWidth >> 1) + xvalue * float(GraphicWidth >> 1)), bbInt(float(GraphicHeight >> 1) - yvalue * float(GraphicHeight >> 1) + 30.0f * MenuScale), f2s(dist, 1) + " m", 1, 1);
						}
					}
				}
			}

			FreeEntity(temp);
			FreeEntity(temp2);

			Color(0, 0, 55);
			for (k = 0; k <= 10; k++) {
				Rect(45, bbInt(float(GraphicHeight) * 0.5f - float(k * 20)), 54, 10, 1);
			}
			Color(0, 0, 255);
			for (l = 0; l <= bbInt(Floor(float(power + 50) * 0.01f)); l++) {
				Rect(45, bbInt(float(GraphicHeight) * 0.5f - float(l * 20)), 54, 10, 1);
			}
			DrawImage(NVGImages, 40, bbInt(float(GraphicHeight) * 0.5f + 30.0f), 1);

			Color(255, 255, 255);
		} else if (WearingNightVision == 1 && hasBattery != 0) {
			Color(0, 55, 0);
			for (k = 0; k <= 10; k++) {
				Rect(45, bbInt(float(GraphicHeight) * 0.5f - float(k * 20)), 54, 10, 1);
			}
			Color(0, 255, 0);
			for (l = 0; l <= bbInt(Floor(float(power + 50) * 0.01f)); l++) {
				Rect(45, bbInt(float(GraphicHeight) * 0.5f - float(l * 20)), 54, 10, 1);
			}
			DrawImage(NVGImages, 40, bbInt(float(GraphicHeight) * 0.5f + 30.0f), 0);
		}
	}

	// render sprites
	CameraProjMode(ark_blur_cam, 2);
	CameraProjMode(Camera, 0);
	RenderWorld();
	CameraProjMode(ark_blur_cam, 0);

	if (BlinkTimer < -16.0f || BlinkTimer > -6.0f) {
		if (((WearingNightVision == 1 || WearingNightVision == 2) && hasBattery == 1) & (MilliSecs2() % 800 < 400)) {
			Color(255, 0, 0);
			AASetFont(Font3);

			AAText(GraphicWidth >> 1, bbInt(20.0f * MenuScale), "WARNING: LOW BATTERY", 1, 0);
			Color(255, 255, 255);
		}
	}
}

void ScaleRender(float x, float y, float hscale, float vscale) {
	if (Camera != 0) HideEntity(Camera);
	WireFrame(0);
	ShowEntity(fresize_image);
	ScaleEntity(fresize_image, hscale, vscale, 1.0f);
	PositionEntity(fresize_image, x, y, 1.0001f);
	ShowEntity(fresize_cam);
	RenderWorld();
	HideEntity(fresize_cam);
	HideEntity(fresize_image);
	WireFrame(WireframeState);
	if (Camera != 0) ShowEntity(Camera);
}

void InitFastResize() {
	// Create Camera
	int cam = CreateCamera();
	CameraProjMode(cam, 2);
	CameraZoom(cam, 0.1f);
	CameraClsMode(cam, 0, 0);
	CameraRange(cam, 0.1f, 1.5f);
	MoveEntity(cam, 0.0f, 0.0f, -10000.0f);

	fresize_cam = cam;

	// ark_sw = GraphicsWidth()
	// ark_sh = GraphicsHeight()

	// Create sprite
	int spr = CreateMesh(cam);
	int sf = CreateSurface(spr);
	AddVertex(sf, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
	AddVertex(sf, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f);
	AddVertex(sf, -1.0f, -1.0f, 0.0f, 0.0f, 1.0f);
	AddVertex(sf, 1.0f, -1.0f, 0.0f, 1.0f, 1.0f);
	AddTriangle(sf, 0, 1, 2);
	AddTriangle(sf, 3, 2, 1);
	EntityFX(spr, 17);
	ScaleEntity(spr, 2048.0f / float(RealGraphicWidth), 2048.0f / float(RealGraphicHeight), 1.0f);
	PositionEntity(spr, 0.0f, 0.0f, 1.0001f);
	EntityOrder(spr, -100001);
	EntityBlend(spr, 1);
	fresize_image = spr;

	// Create texture
	fresize_texture = CreateTexture(2048, 2048, 1 + 256);
	fresize_texture2 = CreateTexture(2048, 2048, 1 + 256);
	TextureBlend(fresize_texture2, 3);
	SetBuffer(TextureBuffer(fresize_texture2));
	ClsColor(0, 0, 0);
	Cls();
	SetBuffer(BackBuffer());
	// TextureAnisotropy(fresize_texture)
	EntityTexture(spr, fresize_texture, 0, 0);
	EntityTexture(spr, fresize_texture2, 0, 1);

	HideEntity(fresize_cam);
}

// --------------------------------------- Some new 1.3 -functions -------------------------------------------------------

void UpdateLeave1499() {
	bbRef<Rooms> r;
	bbRef<Items> it;
	bbRef<Rooms> r2;
	int i = 0;
	bbRef<Rooms> r1499;

	if (!Wearing1499 && PlayerRoom->RoomTemplate->Name == "dimension1499") {
		for (r = bbFirst<Rooms>(); r != nullptr; r = bbAfter(r)) {
			if (r == NTF_1499PrevRoom) {
				BlinkTimer = -1.0f;
				NTF_1499X = EntityX(Collider);
				NTF_1499Y = EntityY(Collider);
				NTF_1499Z = EntityZ(Collider);
				PositionEntity(Collider, NTF_1499PrevX, NTF_1499PrevY + 0.05f, NTF_1499PrevZ);
				ResetEntity(Collider);
				PlayerRoom = r;
				UpdateDoors();
				UpdateRooms();
				if (PlayerRoom->RoomTemplate->Name == "room3storage") {
					if (EntityY(Collider) < -4600.0f * RoomScale) {
						for (i = 0; i <= 2; i++) {
							PlayerRoom->NPC[i]->State = 2.0f;
							PositionEntity(PlayerRoom->NPC[i]->Collider, EntityX(PlayerRoom->Objects[bbInt(PlayerRoom->NPC[i]->State2)], 1), EntityY(PlayerRoom->Objects[bbInt(PlayerRoom->NPC[i]->State2)], 1) + 0.2f, EntityZ(PlayerRoom->Objects[bbInt(PlayerRoom->NPC[i]->State2)], 1));
							ResetEntity(PlayerRoom->NPC[i]->Collider);
							PlayerRoom->NPC[i]->State2 += 1.0f;
							if (PlayerRoom->NPC[i]->State2 > double(PlayerRoom->NPC[i]->PrevState)) PlayerRoom->NPC[i]->State2 = float(PlayerRoom->NPC[i]->PrevState - 3);
						}
					}
				} else if (PlayerRoom->RoomTemplate->Name == "pocketdimension") {
					CameraFogColor(Camera, 0.0f, 0.0f, 0.0f);
					CameraClsColor(Camera, 0.0f, 0.0f, 0.0f);
				}
				for (r2 = bbFirst<Rooms>(); r2 != nullptr; r2 = bbAfter(r2)) {
					if (r2->RoomTemplate->Name == "dimension1499") {
						r1499 = r2;
						break;
					}
				}
				for (it = bbFirst<Items>(); it != nullptr; it = bbAfter(it)) {
					it->disttimer = 0.0f;
					if (it->itemtemplate->tempname == "scp1499" || it->itemtemplate->tempname == "super1499") {
						if (EntityY(it->collider) >= EntityY(r1499->obj) - 5.0f) {
							PositionEntity(it->collider, NTF_1499PrevX, NTF_1499PrevY + (EntityY(it->collider) - EntityY(r1499->obj)), NTF_1499PrevZ);
							ResetEntity(it->collider);
							break;
						}
					}
				}
				r1499 = nullptr;
				ShouldEntitiesFall = 0;
				PlaySound_Strict(LoadTempSound("SFX\\SCP\\1499\\Exit.ogg"));
				NTF_1499PrevX = 0.0f;
				NTF_1499PrevY = 0.0f;
				NTF_1499PrevZ = 0.0f;
				NTF_1499PrevRoom = nullptr;
				break;
			}
		}
	}
}

int CheckForPlayerInFacility() {
	// False (=0): NPC is not in facility (mostly meant for "dimension1499")
	// True (=1): NPC is in facility
	// 2: NPC is in tunnels (maintenance tunnels/049 tunnels/939 storage room, etc...)

	if (EntityY(Collider) > 100.0f) {
		return 0;
	}
	if (EntityY(Collider) < -10.0f) {
		return 2;
	}
	if ((EntityY(Collider) > 7.0f) & (EntityY(Collider) <= 100.0f)) {
		return 2;
	}

	return 1;
}

int IsItemGoodFor1162(bbRef<ItemTemplates> itt) {
	std::string IN = itt->tempname;

	if (itt->tempname == "key1" || itt->tempname == "key2" || itt->tempname == "key3") {
		return 1;
	} else if (itt->tempname == "misc" || itt->tempname == "420" || itt->tempname == "cigarette") {
		return 1;
	} else if (itt->tempname == "vest" || itt->tempname == "finevest" || itt->tempname == "gasmask") {
		return 1;
	} else if (itt->tempname == "radio" || itt->tempname == "18vradio") {
		return 1;
	} else if (itt->tempname == "clipboard" || itt->tempname == "eyedrops" || itt->tempname == "nvgoggles") {
		return 1;
	} else {
		if (itt->tempname != "paper") {
			return 0;
		} else if (Instr(itt->name, "Leaflet")) {
			return 0;
		} else {
			// if the item is a paper, only allow spawning it if the name contains the word "note" or "log"
			// (because those are items created recently, which D-9341 has most likely never seen)
			return !Instr(itt->name, "Note") & !Instr(itt->name, "Log");
		}
	}
	return 0;
}

void ControlSoundVolume() {
	bbRef<Sound> snd;
	int i = 0;

	for (snd = bbFirst<Sound>(); snd != nullptr; snd = bbAfter(snd)) {
		for (i = 0; i <= 31; i++) {
			// If snd\channels[i]<>0 Then
			//	ChannelVolume snd\channels[i],SFXVolume#
			// Else
			ChannelVolume(snd->channels[i], SFXVolume);
			// EndIf
		}
	}
}

void UpdateDeafPlayer() {
	if (DeafTimer > 0.0f) {
		DeafTimer -= FPSfactor;
		SFXVolume = 0.0f;
		if (SFXVolume > 0.0f) {
			ControlSoundVolume();
		}
		DebugLog(bbStr(DeafTimer));
	} else {
		DeafTimer = 0.0f;
		// If SFXVolume# < PrevSFXVolume#
		//	SFXVolume# = Min(SFXVolume# + (0.001*PrevSFXVolume)*FPSfactor,PrevSFXVolume#)
		//	ControlSoundVolume()
		// Else
		SFXVolume = PrevSFXVolume;
		if (DeafPlayer) ControlSoundVolume();
		DeafPlayer = 0;
		// EndIf
	}
}

std::string CheckTriggers() {
	int i = 0;
	int inside = -1;

	if (PlayerRoom->TriggerboxAmount == 0) {
		return "";
	} else {
		for (i = 0; i <= PlayerRoom->TriggerboxAmount - 1; i++) {
			EntityAlpha(PlayerRoom->Triggerbox[i], 1.0f);
			GetMeshExtents(PlayerRoom->Triggerbox[i]);
			if (DebugHUD) {
				EntityColor(PlayerRoom->Triggerbox[i], 255.0f, 255.0f, 0.0f);
				EntityAlpha(PlayerRoom->Triggerbox[i], 0.2f);
			} else {
				EntityColor(PlayerRoom->Triggerbox[i], 255.0f, 255.0f, 255.0f);
				EntityAlpha(PlayerRoom->Triggerbox[i], 0.0f);
			}
			// test the player in the box's own space, so that the room's turn and scale apply to the box
			TFormPoint(EntityX(Collider), EntityY(Collider), EntityZ(Collider), 0, PlayerRoom->Triggerbox[i]);
			if ((TFormedX() > Mesh_MinX) & (TFormedX() < Mesh_MaxX)) {
				if ((TFormedY() > Mesh_MinY) & (TFormedY() < Mesh_MaxY)) {
					if ((TFormedZ() > Mesh_MinZ) & (TFormedZ() < Mesh_MaxZ)) {
						inside = i;
						break;
					}
				}
			}
		}

		if (inside > -1) return PlayerRoom->TriggerboxName[inside];
	}

	return "";
}

int ScaledMouseX() {
	return bbInt((float(MouseX()) - float(RealGraphicWidth) * 0.5f * (1.0f - AspectRatioRatio)) * float(GraphicWidth) / (float(RealGraphicWidth) * AspectRatioRatio));
}

int ScaledMouseY() {
	return bbInt(float(MouseY()) * float(GraphicHeight) / float(RealGraphicHeight));
}

void CatchErrors(std::string location) {
	int canwriteError = 0;
	std::string errStr = bbErrorLog();
	int errF = 0;
	if (Len(errStr) > 0) {
		if (FileType(ErrorFile) == 0) {
			errF = WriteFile(ErrorFile);
			WriteLine(errF, "An error occured in SCP - Containment Breach!");
			WriteLine(errF, "Version: " + VersionNumber);
			WriteLine(errF, "Save compatible version: " + CompatibleNumber);
			WriteLine(errF, "Date and time: " + CurrentDate() + " at " + CurrentTime());
			WriteLine(errF, "Total video memory (MB): " + bbStr((TotalVidMem() >> 10) >> 10));
			WriteLine(errF, "Available video memory (MB): " + bbStr((AvailVidMem() >> 10) >> 10));
			{ // GlobalMemoryStatus gets the fields of m as its memory block
				int bbBlock = CreateBank(32);
				PokeInt(bbBlock, 0, m->dwLength);
				PokeInt(bbBlock, 4, m->dwMemoryLoad);
				PokeInt(bbBlock, 8, m->dwTotalPhys);
				PokeInt(bbBlock, 12, m->dwAvailPhys);
				PokeInt(bbBlock, 16, m->dwTotalPageFile);
				PokeInt(bbBlock, 20, m->dwAvailPageFile);
				PokeInt(bbBlock, 24, m->dwTotalVirtual);
				PokeInt(bbBlock, 28, m->dwAvailVirtual);
				GlobalMemoryStatus(bbBlock);
				m->dwLength = PeekInt(bbBlock, 0);
				m->dwMemoryLoad = PeekInt(bbBlock, 4);
				m->dwTotalPhys = PeekInt(bbBlock, 8);
				m->dwAvailPhys = PeekInt(bbBlock, 12);
				m->dwTotalPageFile = PeekInt(bbBlock, 16);
				m->dwAvailPageFile = PeekInt(bbBlock, 20);
				m->dwTotalVirtual = PeekInt(bbBlock, 24);
				m->dwAvailVirtual = PeekInt(bbBlock, 28);
				FreeBank(bbBlock);
			}
			WriteLine(errF, "Global memory status: " + bbStr((m->dwAvailPhys >> 10) >> 10) + " MB/" + bbStr((m->dwTotalPhys >> 10) >> 10) + " MB (" + bbStr(m->dwAvailPhys >> 10) + " KB/" + bbStr(m->dwTotalPhys >> 10) + " KB)");
			WriteLine(errF, "Triangles rendered: " + bbStr(CurrTrisAmount));
			WriteLine(errF, "Active textures: " + bbStr(ActiveTextures()));
			WriteLine(errF, "");
			WriteLine(errF, "Error(s):");
		} else {
			canwriteError = 1;
			errF = OpenFile(ErrorFile);
			while (!Eof(errF)) {
				std::string l = ReadLine(errF);
				if (Left(l, Len(location)) == location) {
					canwriteError = 0;
					break;
				}
			}
			if (canwriteError) {
				SeekFile(errF, FileSize(ErrorFile));
			}
		}
		if (canwriteError) {
			WriteLine(errF, location + " ***************");
			while (Len(errStr) > 0) {
				WriteLine(errF, errStr);
				DebugLog(errStr);
				errStr = bbErrorLog();
			}
		}
		Msg = "Blitz3D Error! Details in " + Chr(34) + ErrorFile + Chr(34);
		MsgTimer = 1400.0f;
		CloseFile(errF);
	}
}

int Create3DIcon(int width, int height, std::string modelpath, float modelX, float modelY, float modelZ, float modelPitch, float modelYaw, float modelRoll, float modelscaleX, float modelscaleY, float modelscaleZ, int withfog) {
	int img = CreateImage(width, height);
	int cam = CreateCamera();
	int model = 0;

	CameraRange(cam, 0.01f, 16.0f);
	CameraViewport(cam, 0, 0, width, height);
	if (withfog) {
		CameraFogMode(cam, 1);
		CameraFogRange(cam, CameraFogNear, CameraFogFar);
	}

	if (Right(Lower(modelpath), 6) == ".rmesh") {
		model = LoadRMesh(modelpath, nullptr);
	} else {
		model = LoadMesh(modelpath);
	}
	ScaleEntity(model, modelscaleX, modelscaleY, modelscaleZ);
	PositionEntity(model, modelX, modelY, modelZ);
	RotateEntity(model, modelPitch, modelYaw, modelRoll);

	// Cls
	RenderWorld();
	CopyRect(0, 0, width, height, 0, 0, BackBuffer(), ImageBuffer(img));

	FreeEntity(model);
	FreeEntity(cam);
	return img;
}

void PlayAnnouncement(std::string file) { // This function streams the announcement currently playing

	if (IntercomStreamCHN != 0) {
		StopStream_Strict(IntercomStreamCHN);
		IntercomStreamCHN = 0;
	}

	IntercomStreamCHN = StreamSound_Strict(file, SFXVolume, 0);
}

void UpdateStreamSounds() {
	bbRef<Events> e;

	if (FPSfactor > 0.0f) {
		if (IntercomStreamCHN != 0) {
			SetStreamVolume_Strict(IntercomStreamCHN, SFXVolume);
		}
		for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
			if (e->SoundCHN != 0) {
				if (e->SoundCHN_isStream) {
					SetStreamVolume_Strict(e->SoundCHN, SFXVolume);
				}
			}
			if (e->SoundCHN2 != 0) {
				if (e->SoundCHN2_isStream) {
					SetStreamVolume_Strict(e->SoundCHN2, SFXVolume);
				}
			}
		}
	}

	if (!PlayerInReachableRoom()) {
		if (PlayerRoom->RoomTemplate->Name != "exit1" && PlayerRoom->RoomTemplate->Name != "gatea") {
			if (IntercomStreamCHN != 0) {
				StopStream_Strict(IntercomStreamCHN);
				IntercomStreamCHN = 0;
			}
			if (PlayerRoom->RoomTemplate->Name != "dimension1499") {
				for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
					if (int(e->SoundCHN != 0) & e->SoundCHN_isStream) {
						StopStream_Strict(e->SoundCHN);
						e->SoundCHN = 0;
						e->SoundCHN_isStream = 0;
					}
					if (int(e->SoundCHN2 != 0) & e->SoundCHN2_isStream) {
						StopStream_Strict(e->SoundCHN2);
						e->SoundCHN = 0;
						e->SoundCHN_isStream = 0;
					}
				}
			}
		}
	}
}

void TeleportEntity(int entity, float x, float y, float z, float customradius, int isglobal, float pickrange, int dir) {
	int pvt = 0, pick = 0;
	// dir = 0 - towards the floor (default)
	// dir = 1 - towrads the ceiling (mostly for PD decal after leaving dimension)

	pvt = CreatePivot();
	PositionEntity(pvt, x, y + 0.05f, z, isglobal);
	if (dir == 0) {
		RotateEntity(pvt, 90.0f, 0.0f, 0.0f);
	} else {
		RotateEntity(pvt, -90.0f, 0.0f, 0.0f);
	}
	pick = EntityPick(pvt, pickrange);
	if (pick != 0) {
		if (dir == 0) {
			PositionEntity(entity, x, PickedY() + customradius + 0.02f, z, isglobal);
		} else {
			PositionEntity(entity, x, PickedY() + customradius - 0.02f, z, isglobal);
		}
		DebugLog("Entity teleported successfully");
	} else {
		PositionEntity(entity, x, y, z, isglobal);
		DebugLog("Warning: no ground found when teleporting an entity");
	}
	FreeEntity(pvt);
	ResetEntity(entity);
	DebugLog("Teleported entity to: " + bbStr(EntityX(entity)) + "/" + bbStr(EntityY(entity)) + "/" + bbStr(EntityZ(entity)));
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

int CanUseItem(int canUseWithHazmat, int canUseWithGasMask, int canUseWithEyewear) {
	if (int(canUseWithHazmat == 0) & int(WearingHazmat != 0)) { // the flags can be 2 or 3
		Msg = "You can't use that item while wearing a hazmat suit.";
		MsgTimer = 350.0f;
		return 0;
	} else if (int(canUseWithGasMask == 0) & int((WearingGasMask | Wearing1499) != 0)) {
		Msg = "You can't use that item while wearing a gas mask.";
		MsgTimer = 350.0f;
		return 0;
	} else if (int(canUseWithEyewear == 0) & int(WearingNightVision != 0)) {
		Msg = "You can't use that item while wearing headgear.";
		MsgTimer = 350.0f;
		return 0;
	}

	return 1;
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

float Update096ElevatorEvent(bbRef<Events> e, float EventState, bbRef<Doors> d, int elevatorobj) {
	float prevEventState = EventState;

	if (EventState < 0.0f) {
		EventState = 0.0f;
		prevEventState = 0.0f;
	}

	if (bbEq(d->openstate, 0.0f) && d->open == 0) {
		if (bbAbs(EntityX(Collider) - EntityX(elevatorobj, 1)) <= 280.0f * RoomScale + 0.015f * FPSfactor) {
			if (bbAbs(EntityZ(Collider) - EntityZ(elevatorobj, 1)) <= 280.0f * RoomScale + 0.015f * FPSfactor) {
				if (bbAbs(EntityY(Collider) - EntityY(elevatorobj, 1)) <= 280.0f * RoomScale + 0.015f * FPSfactor) {
					d->locked = 1;
					if (bbEq(EventState, 0.0f)) {
						TeleportEntity(Curr096->Collider, EntityX(d->frameobj), EntityY(d->frameobj) + 1.0f, EntityZ(d->frameobj), Curr096->CollRadius);
						PointEntity(Curr096->Collider, elevatorobj);
						RotateEntity(Curr096->Collider, 0.0f, EntityYaw(Curr096->Collider), 0.0f);
						MoveEntity(Curr096->Collider, 0.0f, 0.0f, -0.5f);
						ResetEntity(Curr096->Collider);
						Curr096->State = 6.0f;
						SetNPCFrame(Curr096, 0.0f);
						e->Sound = LoadSound_Strict("SFX\\SCP\\096\\ElevatorSlam.ogg");
						EventState += FPSfactor * 1.4f;
					}
				}
			}
		}
	}

	if (EventState > 0.0f) {
		if (bbEq(prevEventState, 0.0f)) {
			e->SoundCHN = PlaySound_Strict(e->Sound);
		}

		if (EventState > 70.0f * 1.9f && EventState < 140.0f + FPSfactor) {
			CameraShake = 7.0f;
		} else if (EventState > 70.0f * 4.2f && EventState < 70.0f * 4.25f + FPSfactor) {
			CameraShake = 1.0f;
		} else if (EventState > 70.0f * 5.9f && EventState < 70.0f * 5.95f + FPSfactor) {
			CameraShake = 1.0f;
		} else if (EventState > 70.0f * 7.25f && EventState < 70.0f * 7.3f + FPSfactor) {
			CameraShake = 1.0f;
			d->fastopen = 1;
			d->open = 1;
			Curr096->State = 4.0f;
			Curr096->LastSeen = 1;
		} else if (EventState > 70.0f * 8.1f && EventState < 70.0f * 8.15f + FPSfactor) {
			CameraShake = 1.0f;
		}

		if (EventState <= 70.0f * 8.1f) {
			d->openstate = Min(d->openstate, 20.0f);
		}
		EventState += FPSfactor * 1.4f;
	}
	return EventState;
}

int RotateEntity90DegreeAngles(int entity) {
	int angle = bbInt(WrapAngle(float(entity)));

	if (double(angle) < 45.0f) {
		return 0;
	} else if (double(angle) >= 45.0f && angle < 135) {
		return 90;
	} else if (angle >= 135 && angle < 225) {
		return 180;
	} else {
		return 270;
	}

	return 0;
}

// ~IDEal Editor Parameters:
// ~F#39#D8#177#17D#18D#241#2EC#2F5#315#329#32E#334#33A#340#346#34B#369#37F#394#39A
// ~F#3A0#3A7#3AE#3BB#3C1#3C7#3CD#3D4#3E3#3EC#3F8#40A#423#43F#444#451#463#47E#485#48B
// ~F#499#4AC#4B5#4BE#4E4#4F6#50D#519#525#538#53E#544#548#54E#553#572#581#590#596#5A5
// ~F#600#6A3#716#73A#7DC#7E9#8BC#959#972#980#9B2#A70#A7F#AB7#AD1#ADA#BB9#CFB#D0C#D43
// ~F#D6B#D7A#DA2#DCC#DE5#DF8#E28#E40#EF3#EFC#F13#F71#F9E#10E7#11D4#1365#14E9#1542#1571#158C
// ~F#15A3#15B6#15C9#15DC#15EB#1607#160B#160F#1618#1633#1666#16C0#16CB#16D7#16E3#170E#171E#175D#176A#1777
// ~F#178C#18D1#18ED#18FD#190D#191A#1944#196A#1983#1A3C#1A96#1AAC#1AB8#1ACF#1ADA#1AE7#1AF1#1AFF#1B58#1BD2
// ~F#1C2C#1C67#1CB7#1E05#1E11#1ED3#1FAF#203D#20D9#2106#2137#224C#225E#227A#2284#2291#22B5#22F5#2335#2385
// ~F#23BE#23D2#23E7#23EB#240B#2413#243E#26A5#2763#27C2#281A#28C6#28D0#28D6#28E0#28EC#28F7#28FB#2936#293E
// ~F#2946#294D#2954#2961#2967#2972#29B1#29C0#29DE#2A0C#2A13#2A26#2A3F#2A6C#2A77#2A7C#2A96#2AA2#2ABD#2B0F
// ~F#2B1D#2B25#2B2D#2B59#2B62#2B8B#2B90#2B95#2B9A#2BA3#2BB4#2C59#2C67#2CD2#2CE4#2D03#2D12#2D29#2D4C#2D50
// ~F#2D54#2D82#2DA0#2DAB#2DD9#2DF7#2E42#2E5B#2E6A#2E7A#2E8A#2EC5
// ~B#11DC#1454#1BF2
// ~C#Blitz3D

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

// main-program variables declared by use or inside a block
static int samefound;
static int n;
static int WaitingTime;
static int prevmousedown1;
static bbRef<Events> e;
static std::string RN;
static float darkA;
static std::string W;
static float V;
static int temp;

// Top-level statements of Main.bb, in program order.
void bbMain() {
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

			// [Block]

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

			// [End block]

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
