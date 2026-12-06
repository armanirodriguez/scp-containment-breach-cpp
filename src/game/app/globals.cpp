#include "game.h"

std::string OptionFile;

std::string ErrorFile;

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

int Framelimit;
int Vsync;

int Opt_AntiAlias;

float CurrFrameLimit;

float ScreenGamma;


int GameSaved;

int CanSave;

// ---------------------------------------------------------------------------------------------------------------------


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


// ----------------------------------------------  Console -----------------------------------------------------

int ConsoleOpen;
std::string ConsoleInput;
float ConsoleScroll;
int ConsoleScrollDragging;
int ConsoleMouseMem;
bbRef<ConsoleMsg> ConsoleReissue;
int ConsoleR, ConsoleG, ConsoleB;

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


// New Sounds and Meshes/Other things in SCP:CB 1.3 - ENDSHN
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

float CreditsTimer;
int CreditsScreen;
