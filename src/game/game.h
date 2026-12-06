// Shared declarations of the transpiled game: constants, Types, globals and function prototypes.
// Machine-translated from Main.bb of SCP - Containment Breach v1.3.11 and its includes, now maintained as C++.
#ifndef GAME_H
#define GAME_H

#include "bblang.h"
#include "bbapi.h"
#include "userlibs.h"

#include <string_view>

// Warnings that are noise for translated Blitz code: unused parameters / locals / functions,
// unreachable code after Return, locals hiding globals, constant conditions, Select with only Default.
#ifdef _MSC_VER
#pragma warning(disable : 4100 4101 4189 4505 4702 4456 4457 4458 4459 4127 4065)
#endif

// ======== constants

// ---- FMod.bb
constexpr int Freq = 44100; // Hz
constexpr int Channels = 64; // Standartwert
constexpr int Flags = 0;
constexpr int Mode = 2; // Mode = 2 means that the sounds play in a loop
constexpr int F_Offset = 0;
constexpr int Lenght = 0;
constexpr int MaxVol = 255;
constexpr int MinVol = 0;
constexpr int PanLeft = 0;
constexpr int PanRight = 255;
constexpr int PanMid = -1;
constexpr int AllChannel = -3;
constexpr int FreeChannel = -1;

// ---- fullscreen_window_fix.bb
constexpr int C_GWL_STYLE = -16;
constexpr int C_WS_POPUP = (-2147483647 - 1);
constexpr int C_HWND_TOP = 0;
constexpr int C_SWP_SHOWWINDOW = 64;

// ---- Main.bb
// If Fullscreen Then UpdateScreenGamma()

constexpr int HIT_MAP = 1;
constexpr int HIT_PLAYER = 2;
constexpr int HIT_ITEM = 3;
constexpr int HIT_APACHE = 4;
constexpr int HIT_178 = 5;
constexpr int HIT_DEAD = 6;

constexpr float INFINITY_ = bbInfinity; // bbPow(999.0f, 99999.0f)
constexpr float NAN_ = bbNaN; // bbPow(-1.0f, 0.5f)

// ---- Achievements.bb
constexpr int MAXACHIEVEMENTS = 37;

constexpr int Achv008 = 0;
constexpr int Achv012 = 1;
constexpr int Achv035 = 2;
constexpr int Achv049 = 3;
constexpr int Achv055 = 4;
constexpr int Achv079 = 5;
constexpr int Achv096 = 6;
constexpr int Achv106 = 7;
constexpr int Achv148 = 8;
constexpr int Achv205 = 9;
constexpr int Achv294 = 10;
constexpr int Achv372 = 11;
constexpr int Achv420 = 12;
constexpr int Achv427 = 13;
constexpr int Achv500 = 14;
constexpr int Achv513 = 15;
constexpr int Achv714 = 16;
constexpr int Achv789 = 17;
constexpr int Achv860 = 18;
constexpr int Achv895 = 19;
constexpr int Achv914 = 20;
constexpr int Achv939 = 21;
constexpr int Achv966 = 22;
constexpr int Achv970 = 23;
constexpr int Achv1025 = 24;
constexpr int Achv1048 = 25;
constexpr int Achv1123 = 26;

constexpr int AchvMaynard = 27;
constexpr int AchvHarp = 28;
constexpr int AchvSNAV = 29;
constexpr int AchvOmni = 30;
constexpr int AchvConsole = 31;
constexpr int AchvTesla = 32;
constexpr int AchvPD = 33;

constexpr int Achv1162 = 34;
constexpr int Achv1499 = 35;

constexpr int AchvKeter = 36;

// ---- Difficulty.bb

constexpr int SAFE = 0;
constexpr int EUCLID = 1;
constexpr int KETER = 2;
constexpr int CUSTOM = 3;

constexpr int SAVEANYWHERE = 0;
constexpr int SAVEONQUIT = 1;
constexpr int SAVEONSCREENS = 2;

constexpr int EASY = 0;
constexpr int NORMAL = 1;
constexpr int HARD = 2;

// ---- Main.bb

constexpr int MaxDTextures = 8;

// ---- Items.bb

constexpr int MaxItemAmount = 10;

// ---- MapSystem.bb

// ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
// ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
// ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

// Forest gen consts
constexpr int gridsize = 10;
constexpr int deviation_chance = 40; // out of 100
constexpr int branch_chance = 65;
constexpr int branch_max_life = 4;
constexpr int branch_die_chance = 18;
constexpr int max_deviation_distance = 3;
constexpr int return_chance = 27;
constexpr int center = 5; // (gridsize-1) / 2

// ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
// ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
// ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

constexpr int MaxRoomLights = 32;
constexpr int MaxRoomEmitters = 8;
constexpr int MaxRoomObjects = 30;

constexpr int ROOM1 = 1;
constexpr int ROOM2 = 2;
constexpr int ROOM2C = 3;
constexpr int ROOM3 = 4;
constexpr int ROOM4 = 5;
constexpr int ZONEAMOUNT = 3;

constexpr int gridsz = 19; // Same size as the main map itself (better for the map creator)

// ---- NPCs.bb
constexpr int NPCtype173 = 1;
constexpr int NPCtypeOldMan = 2;
constexpr int NPCtypeGuard = 3;
constexpr int NPCtypeD = 4;
constexpr int NPCtype372 = 6;
constexpr int NPCtypeApache = 7;
constexpr int NPCtypeMTF = 8;
constexpr int NPCtype096 = 9;
constexpr int NPCtype049 = 10;
constexpr int NPCtypeZombie = 11;
constexpr int NPCtype5131 = 12;
constexpr int NPCtypeTentacle = 13;
constexpr int NPCtype860 = 14;
constexpr int NPCtype939 = 15;
constexpr int NPCtype066 = 16;
constexpr int NPCtypePdPlane = 17;
constexpr int NPCtype966 = 18;
constexpr int NPCtype1048a = 19;
constexpr int NPCtype1499 = 20;
constexpr int NPCtype008 = 21;
constexpr int NPCtypeClerk = 22;

// ======== types
struct Sound;
struct Stream;
struct Template;
struct Emitter;
struct Particle;
struct AAFont;
struct AchievementMsg;
struct Difficulty;
struct ConsoleMsg;
struct ItemTemplates;
struct Items;
struct Particles;
struct Emitters;
struct DevilEmitters;
struct Doors;
struct Materials;
struct DrawPortal;
struct Forest;
struct RoomTemplates;
struct Rooms;
struct Grids;
struct LightTemplates;
struct TempWayPoints;
struct WayPoints;
struct Screens;
struct TempScreens;
struct SecurityCams;
struct Props;
struct ChunkPart;
struct Chunk;
struct Dummy1499;
struct ElevatorObj;
struct NPCs;
struct Events;
struct LoadingScreens;
struct MEMORYSTATUS;
struct SCP427;
struct MapZones;
struct CreditsLine;
struct Decals;
struct INIFile;

// ---- StrictLoads.bb

struct Sound : bbObj {
	int internalHandle = 0;
	std::string name;
	bbVec<int, 33> channels;
	int releaseTime = 0;
};

struct Stream : bbObj {
	int sfx = 0;
	int chn = 0;
};

// ---- DevilParticleSystem.bb
struct Template : bbObj {
	bbVec<bbRef<Template>, 8> sub_template; // Sub templates
	int emitter_blend = 0; // blendmode of emitter entity
	int interval = 0, particles_per_interval = 0; // particle interval
	int max_particles = 0; // max particles
	int emitter_max_time = 0; // Emitter life time
	int min_time = 0, max_time = 0; // Particle life time
	int tex = 0, animtex = 0; // Texture
	float texframe = 0.0f;
	int maxtexframes = 0;
	float texspeed = 0.0f;
	float min_ox = 0.0f, max_ox = 0.0f, min_oy = 0.0f, max_oy = 0.0f, min_oz = 0.0f, max_oz = 0.0f; // Offset
	float min_xv = 0.0f, max_xv = 0.0f, min_yv = 0.0f, max_yv = 0.0f, min_zv = 0.0f, max_zv = 0.0f; // Velocity
	float rot_vel1 = 0.0f, rot_vel2 = 0.0f; // Rotation
	int align_to_fall = 0, align_to_fall_offset = 0;
	float gravity = 0.0f; // Gravity
	float alpha = 0.0f; // Alpha
	int alpha_vel = 0;
	float sx = 0.0f, sy = 0.0f, size_multiplicator1 = 0.0f, size_multiplicator2 = 0.0f; // Size
	float size_add = 0.0f, size_mult = 0.0f; // Size velocity
	int r1 = 0, g1 = 0, b1 = 0, r2 = 0, g2 = 0, b2 = 0; // Colors
	int Brightness = 0; // Brightness
	float floor_y = 0.0f, floor_bounce = 0.0f; // Floor
	int pitch_fix = 0, yaw_fix = 0; // Fix angles

	float yaw = 0.0f;
};
struct Emitter : bbObj {
	int fixed = 0;
	float cnt_loop = 0.0f, age = 0.0f, max_time = 0.0f;
	bbRef<Template> tmp;
	int owner = 0, ent = 0, surf = 0;
	int del = 0, frozen = 0;
};
struct Particle : bbObj {
	bbRef<Emitter> emitter;
	int age = 0, max_time = 0; // Life time
	float x = 0.0f, y = 0.0f, z = 0.0f; // Position
	float xv = 0.0f, yv = 0.0f, zv = 0.0f; // Velocity
	float rot = 0.0f, rot_vel = 0.0f; // Rotation
	float sx = 0.0f, sy = 0.0f; // Size
};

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

// ---- Achievements.bb

struct AchievementMsg : bbObj {
	int achvID = 0;
	std::string txt;
	float msgx = 0.0f;
	float msgtime = 0.0f;
	int msgID = 0;
};

// ---- Difficulty.bb
struct Difficulty : bbObj {
	std::string name;
	std::string description;
	int permaDeath = 0;
	int aggressiveNPCs = 0;
	int saveType = 0;
	int otherFactors = 0;

	int r = 0;
	int g = 0;
	int b = 0;

	int customizable = 0;
};

// ---- Main.bb

struct ConsoleMsg : bbObj {
	std::string txt;
	int isCommand = 0;
	int r = 0, g = 0, b = 0;
};

// ---- Items.bb

struct ItemTemplates : bbObj {
	std::string name;
	std::string tempname;

	int sound = 0;

	int found = 0;

	int obj = 0;
	std::string objpath, parentobjpath;
	int invimg = 0, invimg2 = 0;
	std::string invimgpath;
	std::string imgpath;
	int img = 0;

	int isAnim = 0;

	float scale = 0.0f;
	// Field bumptex%
	int tex = 0;
	std::string texpath;
};

struct Items : bbObj {
	std::string name;
	int collider = 0, model = 0;
	bbRef<ItemTemplates> itemtemplate;
	float DropSpeed = 0.0f;

	int r = 0, g = 0, b = 0;
	float a = 0.0f;

	int level = 0;

	int SoundChn = 0;

	float dist = 0.0f, disttimer = 0.0f;

	float state = 0.0f, state2 = 0.0f;

	int Picked = 0, Dropped = 0;

	int invimg = 0;
	int WontColl = 0; // Blitz3D ignores the Field initialiser "= 0"
	float xspeed = 0.0f, zspeed = 0.0f;
	bbVec<bbRef<Items>, 21> SecondInv;
	int ID = 0;
	int invSlots = 0;
};

// ---- Particles.bb

struct Particles : bbObj {
	int obj = 0, pvt = 0;
	int image = 0;

	float R = 0.0f, G = 0.0f, B = 0.0f, A = 0.0f, size = 0.0f;
	float speed = 0.0f, yspeed = 0.0f, gravity = 0.0f;
	float Rchange = 0.0f, Gchange = 0.0f, Bchange = 0.0f, Achange = 0.0f;
	float SizeChange = 0.0f;

	float lifetime = 0.0f;
};

struct Emitters : bbObj {
	int Obj = 0;

	float Size = 0.0f;
	int MinImage = 0, MaxImage = 0;
	float Gravity = 0.0f;
	int LifeTime = 0;

	int Disable = 0;

	bbRef<Rooms> Room;

	int SoundCHN = 0;

	float Speed = 0.0f, RandAngle = 0.0f;
	float SizeChange = 0.0f, Achange = 0.0f;
};

struct DevilEmitters : bbObj {
	int obj = 0;
	float x = 0.0f, y = 0.0f, z = 0.0f;
	int particleID = 0;
	bbRef<Rooms> room;
	float timer = 0.0f; // Blitz3D ignores the Field initialiser "= 0.0f"
	float maxtimer = 0.0f;
	int SoundCHN = 0;
	int isDeconGas = 0; // Blitz3D ignores the Field initialiser "= 0"
};

// ---- Main.bb
struct Doors : bbObj {
	int obj = 0, obj2 = 0, frameobj = 0;
	bbVec<int, 3> buttons;
	int locked = 0, open = 0, angle = 0;
	float openstate = 0.0f;
	int fastopen = 0;
	int dir = 0;
	int timer = 0;
	float timerstate = 0.0f;
	int KeyCard = 0;
	bbRef<Rooms> room;

	int DisableWaypoint = 0;

	float dist = 0.0f;

	int SoundCHN = 0;

	std::string Code;

	int ID = 0;

	int Level = 0;
	int LevelDest = 0;

	int AutoClose = 0;

	bbRef<Doors> LinkedDoor;

	int IsElevatorDoor = 0; // Blitz3D ignores the Field initialiser "= 0"

	int MTFClose = 0; // Blitz3D ignores the Field initialiser "= 1"
	int NPCCalledElevator = 0; // Blitz3D ignores the Field initialiser "= 0"

	int DoorHitOBJ = 0;
};

// ---- MapSystem.bb
struct Materials : bbObj {
	std::string name;
	int Diff = 0;
	int Bump = 0;

	int StepSound = 0;
};

// ---- DrawPortals.bb
struct DrawPortal : bbObj {
	// Field x#,y#,z#
	float w = 0.0f, h = 0.0f;
	// Field pitch#,yaw#,roll#

	int cam = 0, portal = 0;
	// Field camx#,camy#,camz#
	float camZoom = 0.0f;
	float campitch = 0.0f, camyaw = 0.0f, camroll = 0.0f;
	int tex = 0; // ,brush%,surface%
	int texw = 0, texh = 0;
	int id = 0;
};

// ---- MapSystem.bb

struct Forest : bbObj {
	bbVec<int, 7> TileMesh;
	bbVec<int, 7> DetailMesh;
	bbVec<int, 11> TileTexture;
	bbVec<int, 112> grid;
	bbVec<int, 102> TileEntities;
	int Forest_Pivot = 0;

	bbVec<int, 3> Door;
	bbVec<int, 3> DetailEntities;

	int ID = 0;
};
struct RoomTemplates : bbObj {
	int obj = 0, id = 0;
	std::string objPath;

	bbVec<int, 6> zone;

	// Field ambience%

	bbVec<int, 9> TempSoundEmitter;
	bbVec<float, 9> TempSoundEmitterX, TempSoundEmitterY, TempSoundEmitterZ;
	bbVec<float, 9> TempSoundEmitterRange;

	int Shape = 0;
	std::string Name;
	int Commonness = 0, Large = 0;
	int DisableDecals = 0;

	int TempTriggerboxAmount = 0;
	bbVec<int, 129> TempTriggerbox;
	bbVec<std::string, 129> TempTriggerboxName;

	int UseLightCones = 0;

	int DisableOverlapCheck = 0; // Blitz3D ignores the Field initialiser "= 1"

	float MinX = 0.0f, MinY = 0.0f, MinZ = 0.0f;
	float MaxX = 0.0f, MaxY = 0.0f, MaxZ = 0.0f;
};

struct Rooms : bbObj {
	int zone = 0;

	int found = 0;

	int obj = 0;
	float x = 0.0f, y = 0.0f, z = 0.0f;
	int angle = 0;
	bbRef<RoomTemplates> RoomTemplate;

	float dist = 0.0f;

	int SoundCHN = 0;

	bbRef<DrawPortal> dp;
	bbRef<Forest> fr;

	bbVec<int, 9> SoundEmitter;
	bbVec<int, 9> SoundEmitterObj;
	bbVec<float, 9> SoundEmitterRange;
	bbVec<int, 9> SoundEmitterCHN;

	bbVec<int, 33> Lights;
	bbVec<float, 33> LightIntensity;

	bbVec<int, 33> LightSprites;

	bbVec<int, 31> Objects;
	bbVec<int, 12> Levers;
	bbVec<bbRef<Doors>, 8> RoomDoors;
	bbVec<bbRef<NPCs>, 13> NPC;
	bbRef<Grids> grid;

	bbVec<bbRef<Rooms>, 5> Adjacent;
	bbVec<bbRef<Doors>, 5> AdjDoor;

	bbVec<int, 11> NonFreeAble;
	bbVec<int, 11> Textures;

	int MaxLights = 0; // Blitz3D ignores the Field initialiser "= 0"
	bbVec<int, 33> LightSpriteHidden;
	bbVec<int, 33> LightSpritesPivot;
	bbVec<int, 33> LightSprites2;
	bbVec<int, 33> LightHidden;
	bbVec<int, 33> LightFlicker;
	bbVec<int, 2> AlarmRotor;
	bbVec<int, 2> AlarmRotorLight;
	int TriggerboxAmount = 0;
	bbVec<int, 129> Triggerbox;
	bbVec<std::string, 129> TriggerboxName;
	float MaxWayPointY = 0.0f;
	bbVec<float, 33> LightR, LightG, LightB;
	bbVec<int, 33> LightCone;
	bbVec<int, 33> LightConeSpark;
	bbVec<float, 33> LightConeSparkTimer;

	float MinX = 0.0f, MinY = 0.0f, MinZ = 0.0f;
	float MaxX = 0.0f, MaxY = 0.0f, MaxZ = 0.0f;
};
struct Grids : bbObj {
	bbVec<int, 362> grid;
	bbVec<int, 362> angles;
	bbVec<int, 8> Meshes;
	bbVec<int, 362> Entities;
	bbVec<bbRef<WayPoints>, 362> waypoints;
};

struct LightTemplates : bbObj {
	bbRef<RoomTemplates> roomtemplate;
	int ltype = 0;
	float x = 0.0f, y = 0.0f, z = 0.0f;
	float range = 0.0f;
	int r = 0, g = 0, b = 0;

	float pitch = 0.0f, yaw = 0.0f;
	int innerconeangle = 0;
	float outerconeangle = 0.0f;
};

// -------------------------------------------------------------------------------------------------------

struct TempWayPoints : bbObj {
	float x = 0.0f, y = 0.0f, z = 0.0f;
	bbRef<RoomTemplates> roomtemplate;
};

struct WayPoints : bbObj {
	int obj = 0;
	bbRef<Doors> door;
	bbRef<Rooms> room;
	int state = 0;
	// Field tempDist#
	// Field tempSteps%
	bbVec<bbRef<WayPoints>, 6> connected;
	bbVec<float, 6> dist;

	float Fcost = 0.0f, Gcost = 0.0f, Hcost = 0.0f;

	bbRef<WayPoints> parent;
};
struct Screens : bbObj {
	int obj = 0;
	std::string imgpath;
	int img = 0;
	bbRef<Rooms> room;
};

struct TempScreens : bbObj {
	std::string imgpath;
	float x = 0.0f, y = 0.0f, z = 0.0f;
	bbRef<RoomTemplates> roomtemplate;
};
struct SecurityCams : bbObj {
	int obj = 0, MonitorObj = 0;

	int BaseObj = 0, CameraObj = 0;

	int ScrObj = 0;
	float ScrWidth = 0.0f, ScrHeight = 0.0f;
	int Screen = 0, Cam = 0, ScrTexture = 0, ScrOverlay = 0;
	float angle = 0.0f, turn = 0.0f, CurrAngle = 0.0f;
	float State = 0.0f;
	int PlayerState = 0;

	int soundCHN = 0;

	int InSight = 0;

	float RenderInterval = 0.0f;

	bbRef<Rooms> room;

	int FollowPlayer = 0;
	int CoffinEffect = 0;

	int AllowSaving = 0;

	float MinAngle = 0.0f, MaxAngle = 0.0f;
	int dir = 0;
};
// -------------------------------------------------------------------------------------------------------

struct Props : bbObj {
	std::string file;
	int obj = 0;
};

struct ChunkPart : bbObj {
	int Amount = 0;
	bbVec<int, 129> obj;
	bbVec<float, 129> RandomYaw;
	int ID = 0;
};

struct Chunk : bbObj {
	bbVec<int, 129> obj;
	float x = 0.0f, z = 0.0f, y = 0.0f;
	int Amount = 0;
	int IsSpawnChunk = 0;
	int ChunkPivot = 0;
	// Field ChunkPivotDebug%
	// Field ChunkDebugObj%
	int PlatForm = 0;
};

struct Dummy1499 : bbObj {
	int anim = 0;
	int obj = 0;
};

// #########################################################################
// END CHUNKS
// #########################################################################

struct ElevatorObj : bbObj {
	int obj = 0;
	int InFacility = 0;
	bbRef<Doors> door;
};

// ---- NPCs.bb
// [End Block]

struct NPCs : bbObj {
	int obj = 0, obj2 = 0, obj3 = 0, obj4 = 0, Collider = 0;
	int NPCtype = 0, ID = 0;
	float DropSpeed = 0.0f;
	int Gravity = 0;
	float State = 0.0f, State2 = 0.0f, State3 = 0.0f;
	int PrevState = 0;
	int MakingNoise = 0;

	float Frame = 0.0f;

	float Angle = 0.0f;
	int Sound = 0, SoundChn = 0;
	float SoundTimer = 0.0f;
	int Sound2 = 0, SoundChn2 = 0;

	float Speed = 0.0f, CurrSpeed = 0.0f;

	std::string texture;

	float Idle = 0.0f;

	float Reload = 0.0f;

	int LastSeen = 0;
	float LastDist = 0.0f;

	float PrevX = 0.0f, PrevY = 0.0f, PrevZ = 0.0f;

	bbRef<NPCs> Target;
	int TargetID = 0;
	float EnemyX = 0.0f, EnemyY = 0.0f, EnemyZ = 0.0f;

	bbVec<bbRef<WayPoints>, 21> Path;
	int PathStatus = 0;
	float PathTimer = 0.0f;
	int PathLocation = 0;

	float NVX = 0.0f, NVY = 0.0f, NVZ = 0.0f;
	std::string NVName;

	float GravityMult = 0.0f; // Blitz3D ignores the Field initialiser "= 1.0f"
	float MaxGravity = 0.0f; // Blitz3D ignores the Field initialiser "= 0.2f"

	int MTFVariant = 0;
	bbRef<NPCs> MTFLeader;
	int IsDead = 0;
	float BlinkTimer = 0.0f; // Blitz3D ignores the Field initialiser "= 1.0f"
	int IgnorePlayer = 0;

	int ManipulateBone = 0;
	int ManipulationType = 0;
	std::string BoneToManipulate;
	float BonePitch = 0.0f;
	float BoneYaw = 0.0f;
	float BoneRoll = 0.0f;
	std::string NPCNameInSection;
	int InFacility = 0; // Blitz3D ignores the Field initialiser "= 1"
	int CanUseElevator = 0; // Blitz3D ignores the Field initialiser "= 0"
	bbRef<ElevatorObj> CurrElevator;
	int HP = 0;
	float PathX = 0.0f, PathZ = 0.0f;
	std::string Model;
	float ModelScaleX = 0.0f, ModelScaleY = 0.0f, ModelScaleZ = 0.0f;
	int HideFromNVG = 0;
	int TextureID = 0; // Blitz3D ignores the Field initialiser "= -1"
	float CollRadius = 0.0f;
	float IdleTimer = 0.0f;
	int SoundChn_IsStream = 0, SoundChn2_IsStream = 0;
	float FallingPickDistance = 0.0f;
	float SeenTimer = 0.0f; // SCP-939 and MTF units: ticks left of their last-seen countdown (saved as LastSeen)
};

// ---- Main.bb

// -------------------------------------  Events --------------------------------------------------------------

struct Events : bbObj {
	std::string EventName;
	bbRef<Rooms> room;

	float EventState = 0.0f, EventState2 = 0.0f, EventState3 = 0.0f;
	int SoundCHN = 0, SoundCHN2 = 0;
	int Sound = 0, Sound2 = 0;
	int SoundCHN_isStream = 0, SoundCHN2_isStream = 0;

	std::string EventStr;

	int img = 0;
};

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

// ---- Main.bb

// ---------------------------------------------------------------------------------------------------

struct MEMORYSTATUS : bbObj {
	int dwLength = 0;
	int dwMemoryLoad = 0;
	int dwTotalPhys = 0;
	int dwAvailPhys = 0;
	int dwTotalPageFile = 0;
	int dwAvailPageFile = 0;
	int dwTotalVirtual = 0;
	int dwAvailVirtual = 0;
};

struct SCP427 : bbObj {
	int Using = 0;
	float Timer = 0.0f;
	bbVec<int, 2> Sound;
	bbVec<int, 2> SoundCHN;
};

struct MapZones : bbObj {
	bbVec<int, 2> Transition;
	int HasCustomForest = 0;
	int HasCustomMT = 0;
};

struct CreditsLine : bbObj {
	std::string txt;
	int id = 0;
	int stay = 0;
};

// --------------------------------------- decals -------------------------------------------------------

struct Decals : bbObj {
	int obj = 0;
	float SizeChange = 0.0f, Size = 0.0f, MaxSize = 0.0f;
	float AlphaChange = 0.0f, Alpha = 0.0f;
	int blendmode = 0;
	int fx = 0;
	int ID = 0;
	float Timer = 0.0f;

	float lifetime = 0.0f;

	float x = 0.0f, y = 0.0f, z = 0.0f;
	float pitch = 0.0f, yaw = 0.0f, roll = 0.0f;
};

// --------------------------------------- INI-functions -------------------------------------------------------

struct INIFile : bbObj {
	std::string name;
	int bank = 0;
	int bankOffset = 0; // Blitz3D ignores the Field initialiser "= 0"
	int size = 0;
};

// ======== globals and Dim arrays
extern int G_desktop_screen_width;
extern int G_desktop_screen_height;
extern int G_viewport_x;
extern int G_viewport_y;
extern int G_viewport_width;
extern int G_viewport_height;
extern int G_app_handle;
extern bbArray<std::string> KeyName;
extern int i;
extern std::string OptionFile;
extern int ParticleCam;
extern int ParticlePiv;
extern std::string ErrorFile;
extern int UpdaterFont;
extern int Font1;
extern int Font2;
extern int Font3;
extern int Font4;
extern int Font5;
extern int ConsoleFont;
extern std::string VersionNumber;
extern std::string CompatibleNumber;
extern int MenuWhite;
extern int MenuBlack;
extern int ButtonSFX;
extern int EnableSFXRelease;
extern int EnableSFXRelease_Prev;
extern int CanOpenConsole;
extern bbArray<int> ArrowIMG;
extern int LauncherWidth;
extern int LauncherHeight;
extern int LauncherEnabled;
extern int LauncherIMG;
extern int GraphicWidth;
extern int GraphicHeight;
extern int Depth;
extern int Fullscreen;
extern int SelectedGFXMode;
extern int SelectedGFXDriver;
extern int fresize_image;
extern int fresize_texture;
extern int fresize_texture2;
extern int fresize_cam;
extern int ShowFPS;
extern int WireframeState;
extern int HalloweenTex;
extern int TotalGFXModes;
extern int GFXModes;
extern bbArray<int> GfxModeWidths;
extern bbArray<int> GfxModeHeights;
extern int BorderlessWindowed;
extern int RealGraphicWidth;
extern int RealGraphicHeight;
extern float AspectRatioRatio;
extern int EnableRoomLights;
extern int TextureDetails;
extern float TextureFloat;
extern int ConsoleOpening;
extern float SFXVolume;
extern int Bit16Mode;
extern int AATextEnable;
extern int AASelectedFont;
extern int AATextCam;
extern bbVec<int, 151> AATextSprite;
extern int AACharW;
extern int AACharH;
extern int AATextEnable_Prev;
extern int AACamViewW;
extern int AACamViewH;
extern float MenuScale;
extern int CurTime;
extern int PrevTime;
extern int LoopDelay;
extern float FPSfactor;
extern float FPSfactor2;
extern float PrevFPSFactor;
extern int Framelimit;
extern int Vsync;
extern int Opt_AntiAlias;
extern float CurrFrameLimit;
extern float ScreenGamma;
extern int GameSaved;
extern int CanSave;
extern int CursorIMG;
extern bbRef<LoadingScreens> SelectedLoadingScreen;
extern int LoadingScreenAmount;
extern int LoadingScreenText;
extern int LoadingBack;
extern int CreditsFont;
extern int CreditsFont2;
extern int BlinkMeterIMG;
extern int viewport_center_x;
extern int viewport_center_y;
extern float mouselook_x_inc;
extern float mouselook_y_inc;
extern int mouse_left_limit;
extern int mouse_right_limit;
extern int mouse_top_limit;
extern int mouse_bottom_limit;
extern float mouse_x_speed_1;
extern float mouse_y_speed_1;
extern int KEY_RIGHT;
extern int KEY_LEFT;
extern int KEY_UP;
extern int KEY_DOWN;
extern int KEY_BLINK;
extern int KEY_SPRINT;
extern int KEY_INV;
extern int KEY_CROUCH;
extern int KEY_SAVE;
extern int KEY_CONSOLE;
extern float MouseSmooth;
extern float Mesh_MinX;
extern float Mesh_MinY;
extern float Mesh_MinZ;
extern float Mesh_MaxX;
extern float Mesh_MaxY;
extern float Mesh_MaxZ;
extern float Mesh_MagX;
extern float Mesh_MagY;
extern float Mesh_MagZ;
extern float KillTimer;
extern int KillAnim;
extern float FallTimer;
extern float DeathTimer;
extern float Sanity;
extern float ForceMove;
extern float ForceAngle;
extern int RestoreSanity;
extern int Playable;
extern float BLINKFREQ;
extern float BlinkTimer;
extern float EyeIrritation;
extern float EyeStuck;
extern float BlinkEffect;
extern float BlinkEffectTimer;
extern float Stamina;
extern float StaminaEffect;
extern float StaminaEffectTimer;
extern float CameraShakeTimer;
extern int Vomit;
extern float VomitTimer;
extern int Regurgitate;
extern bbVec<float, 7> SCP1025state;
extern float HeartBeatRate;
extern float HeartBeatTimer;
extern float HeartBeatVolume;
extern int WearingGasMask;
extern int WearingHazmat;
extern int WearingVest;
extern int Wearing714;
extern int WearingNightVision;
extern float NVTimer;
extern int SuperMan;
extern float SuperManTimer;
extern float Injuries;
extern float Bloodloss;
extern float Infect;
extern float HealTimer;
extern int RefinedItems;
extern bbArray<int> Achievements;
extern int UsedConsole;
extern int AchievementsMenu;
extern int AchvMSGenabled;
extern bbArray<std::string> AchievementStrings;
extern bbArray<std::string> AchievementDescs;
extern bbArray<int> AchvIMG;
extern int AchvLocked;
extern int CurrAchvMSGID;
extern float DropSpeed;
extern float HeadDropSpeed;
extern float CurrSpeed;
extern float user_camera_pitch;
extern float side;
extern int Crouch;
extern float CrouchState;
extern int PlayerZone;
extern bbRef<Rooms> PlayerRoom;
extern int GrabbedEntity;
extern int InvertMouse;
extern int MouseHit1;
extern int MouseDown1;
extern int MouseHit2;
extern int DoubleClick;
extern int LastMouseHit1;
extern int MouseUp1;
extern int GodMode;
extern int NoClip;
extern float NoClipSpeed;
extern float CoffinDistance;
extern float PlayerSoundVolume;
extern float Shake;
extern float ExplosionTimer;
extern int ExplosionSFX;
extern int LightsOn;
extern int SoundTransmission;
extern int MainMenuOpen;
extern int MenuOpen;
extern float StopHidingTimer;
extern int InvOpen;
extern bbRef<Items> OtherOpen;
extern std::string SelectedEnding;
extern int EndingScreen;
extern float EndingTimer;
extern float MsgTimer;
extern std::string Msg;
extern std::string DeathMSG;
extern int AccessCode;
extern std::string KeypadInput;
extern float KeypadTimer;
extern std::string KeypadMSG;
extern int DrawHandIcon;
extern bbArray<int> DrawArrowIcon;
extern bbArray<bbRef<Difficulty>> difficulties;
extern bbRef<Difficulty> SelectedDifficulty;
extern float MTFtimer;
extern bbVec<bbRef<Rooms>, 11> MTFrooms;
extern bbVec<int, 11> MTFroomState;
extern bbArray<float> RadioState;
extern bbArray<int> RadioState3;
extern bbArray<int> RadioState4;
extern bbArray<int> RadioCHN;
extern bbArray<int> OldAiPics;
extern int PlayTime;
extern int ConsoleFlush;
extern int ConsoleFlushSnd;
extern int ConsoleMusFlush;
extern int ConsoleMusPlay;
extern int InfiniteStamina;
extern int NVBlink;
extern int IsNVGBlinking;
extern int ConsoleOpen;
extern std::string ConsoleInput;
extern float ConsoleScroll;
extern int ConsoleScrollDragging;
extern int ConsoleMouseMem;
extern bbRef<ConsoleMsg> ConsoleReissue;
extern int ConsoleR;
extern int ConsoleG;
extern int ConsoleB;
extern int DebugHUD;
extern float BlurVolume;
extern float BlurTimer;
extern float LightBlink;
extern float LightFlash;
extern int BumpEnabled;
extern int HUDenabled;
extern int Camera;
extern float CameraShake;
extern float CurrCameraZoom;
extern int Brightness;
extern float CameraFogNear;
extern float CameraFogFar;
extern float StoredCameraFogFar;
extern float MouseSens;
extern int EnableVRam;
extern int ark_blur_image;
extern int ark_blur_texture;
extern int ark_sw;
extern int ark_sh;
extern int ark_blur_cam;
extern bbArray<int> LightSpriteTex;
extern int SoundEmitter;
extern bbVec<int, 11> TempSounds;
extern int TempSoundCHN;
extern int TempSoundIndex;
extern bbArray<std::string> Music;
extern float MusicVolume;
extern int CurrMusicStream;
extern int MusicCHN;
extern float CurrMusicVolume;
extern int NowPlaying;
extern int ShouldPlay;
extern int CurrMusic;
extern bbArray<int> OpenDoorSFX;
extern bbArray<int> CloseDoorSFX;
extern int KeyCardSFX1;
extern int KeyCardSFX2;
extern int ButtonSFX2;
extern int ScannerSFX1;
extern int ScannerSFX2;
extern int OpenDoorFastSFX;
extern int CautionSFX;
extern int NuclearSirenSFX;
extern int CameraSFX;
extern int StoneDragSFX;
extern int GunshotSFX;
extern int Gunshot2SFX;
extern int Gunshot3SFX;
extern int BullethitSFX;
extern int TeslaIdleSFX;
extern int TeslaActivateSFX;
extern int TeslaPowerUpSFX;
extern int MagnetUpSFX;
extern int MagnetDownSFX;
extern int FemurBreakerSFX;
extern int EndBreathCHN;
extern int EndBreathSFX;
extern bbArray<int> DecaySFX;
extern int BurstSFX;
extern bbArray<int> RustleSFX;
extern int Use914SFX;
extern int Death914SFX;
extern bbArray<int> DripSFX;
extern int LeverSFX;
extern int LightSFX;
extern int ButtGhostSFX;
extern bbArray<int> RadioSFX;
extern int RadioSquelch;
extern int RadioStatic;
extern int RadioBuzz;
extern int ElevatorBeepSFX;
extern int ElevatorMoveSFX;
extern bbArray<int> PickSFX;
extern int AmbientSFXCHN;
extern int CurrAmbientSFX;
extern bbArray<int> AmbientSFXAmount;
extern bbArray<int> AmbientSFX;
extern bbArray<int> OldManSFX;
extern bbArray<int> Scp173SFX;
extern bbArray<int> HorrorSFX;
extern bbArray<int> IntroSFX;
extern bbArray<int> AlarmSFX;
extern bbArray<int> CommotionState;
extern int HeartBeatSFX;
extern int VomitSFX;
extern bbArray<int> BreathSFX;
extern int BreathCHN;
extern bbArray<int> NeckSnapSFX;
extern bbArray<int> DamageSFX;
extern bbArray<int> MTFSFX;
extern bbArray<int> CoughSFX;
extern int CoughCHN;
extern int VomitCHN;
extern int MachineSFX;
extern int ApacheSFX;
extern int CurrStepSFX;
extern bbArray<int> StepSFX;
extern bbArray<int> Step2SFX;
extern int PlayCustomMusic;
extern int CustomMusic;
extern int Monitor2;
extern int Monitor3;
extern int MonitorTexture2;
extern int MonitorTexture3;
extern int MonitorTexture4;
extern int MonitorTextureOff;
extern float MonitorTimer;
extern float MonitorTimer2;
extern int UpdateCheckpoint1;
extern int UpdateCheckpoint2;
extern int PlayerDetected;
extern float PrevInjuries;
extern float PrevBloodloss;
extern int NoTarget;
extern int NVGImages;
extern int Wearing1499;
extern int AmbientLightRoomTex;
extern int AmbientLightRoomVal;
extern int EnableUserTracks;
extern int UserTrackMode;
extern int UserTrackCheck;
extern int UserTrackCheck2;
extern int UserTrackMusicAmount;
extern int CurrUserTrack;
extern int UserTrackFlag;
extern bbArray<std::string> UserTrackName;
extern float NTF_1499PrevX;
extern float NTF_1499PrevY;
extern float NTF_1499PrevZ;
extern bbRef<Rooms> NTF_1499PrevRoom;
extern float NTF_1499X;
extern float NTF_1499Y;
extern float NTF_1499Z;
extern int NTF_1499Sky;
extern int OptionsMenu;
extern int QuitMSG;
extern int InFacility;
extern float PrevMusicVolume;
extern float PrevSFXVolume;
extern int DeafPlayer;
extern float DeafTimer;
extern int IsZombie;
extern int room2gw_brokendoor;
extern float room2gw_x;
extern float room2gw_z;
extern int Menu_TestIMG;
extern float menuroomscale;
extern std::string CurrMenu_TestIMG;
extern int ParticleAmount;
extern bbArray<int> NavImages;
extern int NavBG;
extern int LightConeModel;
extern bbVec<int, 11> ParticleEffect;
extern bbVec<int, 9> DTextures;
extern int NPC049OBJ;
extern int NPC0492OBJ;
extern int ClerkOBJ;
extern int IntercomStreamCHN;
extern int ForestNPC;
extern int ForestNPCTex;
extern bbVec<float, 4> ForestNPCData;
extern int PauseMenuIMG;
extern int SprintIcon;
extern int BlinkIcon;
extern int CrouchIcon;
extern int HandIcon;
extern int HandIcon2;
extern int StaminaMeterIMG;
extern int KeypadHUD;
extern int Panel294;
extern int Using294;
extern std::string Input294;
extern int BurntNote;
extern int ItemAmount;
extern bbArray<bbRef<Items>> Inventory;
extern int InvSelect;
extern bbRef<Items> SelectedItem;
extern bbRef<Items> ClosestItem;
extern int LastItemID;
extern bbArray<int> ParticleTextures;
extern int InSmoke;
extern int HissSFX;
extern float SmokeDelay;
extern int ClosestButton;
extern bbRef<Doors> ClosestDoor;
extern bbRef<Doors> SelectedDoor;
extern float UpdateDoorsTimer;
extern int DoorTempID;
extern bbArray<int> BigDoorOBJ;
extern bbArray<int> HeavyDoorObj;
extern bbArray<int> OBJTunnel;
extern int RoomTempID;
extern float RoomScale;
extern int MapWidth;
extern int MapHeight;
extern bbArray<int> MapTemp;
extern bbArray<int> MapFound;
extern bbVec<int, 21> RoomAmbience;
extern int Sky;
extern float HideDistance;
extern float SecondaryLightOn;
extern float PrevSecondaryLightOn;
extern int RemoteDoorOn;
extern int Contained106;
extern float LightVolume;
extern float TempLightVolume;
extern bbArray<int> MapF;
extern bbArray<int> MapG;
extern bbArray<int> MapH;
extern bbArray<int> MapState;
extern bbArray<int> MapParent;
extern bbRef<Screens> SelectedScreen;
extern bbArray<std::string> MapName;
extern bbArray<int> MapRoomID;
extern bbArray<std::string> MapRoom;
extern bbArray<int> GorePics;
extern bbRef<SecurityCams> SelectedMonitor;
extern bbRef<SecurityCams> CoffinCam;
extern bbVec<int, 3> ScreenTexs;
extern int CurrRoom2slRenderCam;
extern int Room2slCam;
extern float UpdateRoomLightsTimer;
extern bbArray<int> CHUNKDATA;
extern bbRef<NPCs> Curr173;
extern bbRef<NPCs> Curr106;
extern bbRef<NPCs> Curr096;
extern bbRef<NPCs> Curr5131;
extern int FogTexture;
extern int Fog;
extern int GasMaskTexture;
extern int GasMaskOverlay;
extern int InfectTexture;
extern int InfectOverlay;
extern int DarkTexture;
extern int Dark;
extern int Collider;
extern int Head;
extern int FogNVTexture;
extern int NVTexture;
extern int NVOverlay;
extern int TeslaTexture;
extern int LightTexture;
extern int Light;
extern int DoorOBJ;
extern int DoorFrameOBJ;
extern int LeverOBJ;
extern int LeverBaseOBJ;
extern int DoorColl;
extern int ButtonOBJ;
extern int ButtonKeyOBJ;
extern int ButtonCodeOBJ;
extern int ButtonScannerOBJ;
extern bbArray<int> DecalTextures;
extern int Monitor;
extern int MonitorTexture;
extern int CamBaseOBJ;
extern int CamOBJ;
extern int LiquidObj;
extern int MTFObj;
extern int GuardObj;
extern int ClassDObj;
extern int ApacheObj;
extern int ApacheRotorObj;
extern int UnableToMove;
extern int ShouldEntitiesFall;
extern float PlayerFallingPickDistance;
extern std::string Save_MSG;
extern float Save_MSG_Timer;
extern float Save_MSG_Y;
extern float MTF_CameraCheckTimer;
extern int MTF_CameraCheckDetected;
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
extern bbRef<MEMORYSTATUS> m;
extern float UpdateParticles_Time;
extern int CurrTrisAmount;
extern float Input_ResetTime;
extern bbRef<SCP427> I_427;
extern bbRef<MapZones> I_Zone;
extern float CreditsTimer;
extern int CreditsScreen;
extern const bbDataItem bbData[];

// ======== functions
void bbInclude_FMod();
int LoadImage_Strict(const std::string &file);
void AutoReleaseSounds();
int PlaySound_Strict(int sndHandle);
int LoadSound_Strict(std::string file);
void FreeSound_Strict(int sndHandle);
int StreamSound_Strict(std::string file, float volume = 1.0f, int custommode = 2);
void StopStream_Strict(int streamHandle);
void SetStreamVolume_Strict(int streamHandle, float volume);
void SetStreamPaused_Strict(int streamHandle, int paused);
int IsStreamPlaying_Strict(int streamHandle);
void SetStreamPan_Strict(int streamHandle, float pan);
void UpdateStreamSoundOrigin(int streamHandle, int cam, int entity, float range = 10.0f, float volume = 1.0f);
int LoadMesh_Strict(const std::string &File, int parent = 0);
int LoadAnimMesh_Strict(const std::string &File, int parent = 0);
int LoadTexture_Strict(const std::string &File, int flags = 1);
int LoadBrush_Strict(const std::string &file, int flags, float u = 1.0f, float v = 1.0f);
int LoadFont_Strict(const std::string &file = "Tahoma", int height = 13, int bold = 0, int italic = 0, int underline = 0);
void GetDesktopSize();
void SyncGame();
void bbInclude_fullscreen_window_fix();
void bbInclude_KeyName();
void PokeString(int bankHandle, int offset, const std::string &value);
std::string PeekString(int bankHandle, int offset);
void DumpBank(int bankHandle, int rowSize = 16);
std::string File_GetDirName(std::string path);
std::string File_GetFileName(const std::string &path);
std::string File_GetExtension(const std::string &fileName);
std::string File_ConvertSlashes(const std::string &fileName);
std::string File_SplitAfterChar(const std::string &fileName, const std::string &char_);
void InitParticles(int cam);
void FreeParticles();
int CreateTemplate();
void FreeTemplate(int template_);
void SetTemplateEmitterBlend(int template_, int emitter_blend);
void SetTemplateInterval(int template_, int interval);
void SetTemplateParticlesPerInterval(int template_, int particles_per_interval);
void SetTemplateMaxParticles(int template_, int max_particles);
void SetTemplateParticleLifeTime(int template_, int min_time, int max_time);
void SetTemplateEmitterLifeTime(int template_, int emitter_max_time);
void SetTemplateTexture(int template_, const std::string &path, int mode = 0, int blend = 1);
void SetTemplateAnimTexture(int template_, const std::string &path, int mode, int blend, int w, int h, int maxframes, float speed = 1.0f);
void SetTemplateOffset(int template_, float min_ox, float max_ox, float min_oy, float max_oy, float min_oz, float max_oz);
void SetTemplateVelocity(int template_, float min_xv, float max_xv, float min_yv, float max_yv, float min_zv, float max_zv);
void SetTemplateRotation(int template_, float rot_vel1, float rot_vel2);
void SetTemplateAlignToFall(int template_, int align_to_fall, int align_to_fall_offset = 0);
void SetTemplateGravity(int template_, float gravity);
void SetTemplateSize(int template_, float sx, float sy, float size_multiplicator1 = 1.0f, float size_multiplicator2 = 1.0f);
void SetTemplateSizeVel(int template_, float size_add, float size_mult);
void SetTemplateAlpha(int template_, float alpha);
void SetTemplateAlphaVel(int template_, int alpha_vel);
void SetTemplateColors(int template_, int col1, int col2);
void SetTemplateBrightness(int template_, int brightness);
void SetTemplateFloor(int template_, float floor_y, float floor_bounce = 0.5f);
void SetTemplateFixAngles(int template_, int pitch_fix, int yaw_fix);
void SetTemplateSubTemplate(int template_, int sub_template, int for_each_particle = 0);
int SetEmitter(int owner, int template_, int fixed = 0);
void FreeEmitter(int ent, int delete_particles = 1);
void FreezeEmitter(int ent);
void UnfreezeEmitter(int ent);
void SetTemplateYaw(int template_, float yaw);
void UpdateParticles_Devil();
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
void GiveAchievement(int achvname, int showMessage = 1);
void AchievementTooltip(int achvno);
void DrawAchvIMG(int x, int y, int achvno);
bbRef<AchievementMsg> CreateAchievementMsg(int id, std::string txt);
void UpdateAchievementMsg();
void bbInclude_Achievements();
void bbInclude_Difficulty();
void CreateConsoleMsg(std::string txt, int r = -1, int g = -1, int b = -1, int isCommand = 0);
void UpdateConsole();
void CreateBlurImage();
void UpdateBlur(float power);
bbRef<ItemTemplates> CreateItemTemplate(std::string name, std::string tempname, std::string objpath, std::string invimgpath, std::string imgpath, float scale, std::string texturepath = "", std::string invimgpath2 = "", int Anim = 0, int texflags = 9);
void InitItemTemplates();
bbRef<Items> CreateItem(std::string name, std::string tempname, float x, float y, float z, int r = 0, int g = 0, int b = 0, float a = 1.0f, int invSlots = 0);
void RemoveItem(bbRef<Items> i);
void UnwearMissingItems();
void UpdateItems();
void PickItem(bbRef<Items> item);
void DropItem(bbRef<Items> item, int playdropsound = 1);
void Update294();
void bbInclude_Items();
bbRef<Particles> CreateParticle(float x, float y, float z, int image, float size, float gravity = 1.0f, int lifetime = 200);
void UpdateParticles();
void RemoveParticle(bbRef<Particles> p);
void UpdateEmitters();
bbRef<Emitters> CreateEmitter(float x, float y, float z, int emittertype);
bbRef<DevilEmitters> CreateDevilEmitter(float x, float y, float z, bbRef<Rooms> room, int particleID, float maxTime = 2.0f);
void UpdateDevilEmitters();
void DeleteDevilEmitters();
void bbInclude_Particles();
bbRef<Doors> CreateDoor(int lvl, float x, float y, float z, float angle, bbRef<Rooms> room, int dopen = 0, int big = 0, int keycard = 0, std::string code = "", int useCollisionMesh = 0);
int CreateButton(float x, float y, float z, float pitch, float yaw, float roll = 0.0f);
void UpdateDoors();
void UseDoor(bbRef<Doors> d, int showmsg = 1, int playsfx = 1);
void RemoveDoor(bbRef<Doors> d);
void LoadMaterials(std::string file);
int LoadWorld(std::string file, bbRef<RoomTemplates> rt);
std::string StripFilename(const std::string &file);
int GetTextureFromCache(const std::string &name);
int GetBumpFromCache(const std::string &name);
bbRef<Materials> GetCache(const std::string &name);
void AddTextureToCache(int texture);
void ClearTextureCache();
void FreeTextureCache();
int LoadRMesh(std::string file, bbRef<RoomTemplates> rt);
std::string StripPath(const std::string &file);
std::string Piece(std::string s, int entry, const std::string &char_ = " ");
std::string KeyValue(int entity, std::string key, const std::string &defaultvalue = "");
bbRef<DrawPortal> CreateDrawPortal(float x, float y, float z, float pitch, float yaw, float roll, float w, float h, float camx = 0.0f, float camy = 0.0f, float camz = 0.0f, float campitch = 0.0f, float camyaw = 0.0f, float camroll = 0.0f, float camZoom = 1.0f, int texw = 2048, int texh = 2048);
void DestroyDrawPortal(bbRef<DrawPortal> ndp);
void UpdateDrawPortal(bbRef<DrawPortal> ndp);
int move_forward(int dir, int pathx, int pathy, int retval = 0);
int chance(int chanc);
int turn_if_deviating(int max_deviation_distance_, int pathx, int center_, int dir, int retval = 0);
void GenForestGrid(bbRef<Forest> fr);
void PlaceForest(bbRef<Forest> fr, float x, float y, float z, bbRef<Rooms> r);
void PlaceForest_MapCreator(bbRef<Forest> fr, float x, float y, float z, bbRef<Rooms> r);
void DestroyForest(bbRef<Forest> fr);
void UpdateForest(bbRef<Forest> fr, int ent);
bbRef<RoomTemplates> CreateRoomTemplate(std::string meshpath);
void LoadRoomTemplates(std::string file);
void LoadRoomMesh(bbRef<RoomTemplates> rt);
void LoadRoomMeshes();
void UpdateGrid(bbRef<Grids> grid);
void PlaceGrid_MapCreator(bbRef<Rooms> r);
bbRef<Rooms> CreateRoom(int zone, int roomshape, float x, float y, float z, std::string name = "");
void FillRoom(bbRef<Rooms> r);
void UpdateRooms();
int IsRoomAdjacent(bbRef<Rooms> this_, bbRef<Rooms> that);
int AddLight(bbRef<Rooms> room, float x, float y, float z, int ltype, float range, int r, int g, int b);
bbRef<LightTemplates> AddTempLight(bbRef<RoomTemplates> rt, float x, float y, float z, int ltype, float range, int r, int g, int b);
bbRef<WayPoints> CreateWaypoint(float x, float y, float z, bbRef<Doors> door, bbRef<Rooms> room);
void InitWayPoints(int loadingstart = 45);
void RemoveWaypoint(bbRef<WayPoints> w);
int FindPath(bbRef<NPCs> n, float x, float y, float z);
int CreateLine(float x1, float y1, float z1, float x2, float y2, float z2, int mesh = 0);
bbRef<Screens> CreateScreen(float x, float y, float z, std::string imgpath, bbRef<Rooms> r);
void UpdateScreens();
bbRef<SecurityCams> CreateSecurityCam(float x, float y, float z, bbRef<Rooms> r, int screen = 0);
void UpdateSecurityCams();
void UpdateMonitorSaving();
int UpdateLever(int obj, int locked = 0);
void UpdateButton(int obj);
float UpdateElevators(float State, bbRef<Doors> door1, bbRef<Doors> door2, int room1, int room2, bbRef<Events> event, int ignorerotation = 1);
int CreatePropObj(std::string file);
void CreateMap();
int SetRoom(std::string room_name, int room_type, int pos, int min_pos, int max_pos);
int GetZone(int y);
int load_terrain(int hmap, float yscale, int t1, int t2, int mask);
int sky_CreateSky(const std::string &filename, int parent = 0);
void UpdateSky();
void Update1499Sky();
void bbInclude_Skybox();
void UpdateRoomLights(int cam);
void UpdateCheckpointMonitors(int numb);
void TurnCheckpointMonitorsOff(int numb);
void TimeCheckpointMonitors();
void AmbientLightRooms(int value = 0);
void SetChunkDataValues();
void CreateChunkParts(bbRef<Rooms> r);
bbRef<Chunk> CreateChunk(int obj, float x, float y, float z, int isSpawnChunk = 0);
void UpdateChunks(bbRef<Rooms> r, int ChunkPartAmount, int spawnNPCs = 1);
void HideChunks();
void DeleteChunks();
bbRef<ElevatorObj> AssignElevatorObj(int obj, bbRef<Doors> door, int in_facility);
void DeleteElevatorObjects();
int ValidRoom2slCamRoom(bbRef<Rooms> r);
void FindAndDeleteFakeMonitor(bbRef<Rooms> r, float x, float y, float z, int Amount);
void AddLightCones(bbRef<Rooms> room);
void CalculateRoomTemplateExtents(bbRef<RoomTemplates> r);
void CalculateRoomExtents(bbRef<Rooms> r);
int CheckRoomOverlap(bbRef<Rooms> r1, bbRef<Rooms> r2);
int PreventRoomOverlap(bbRef<Rooms> r);
void bbInclude_MapSystem();
bbRef<NPCs> CreateNPC(int NPCtype, float x, float y, float z);
void RemoveNPC(bbRef<NPCs> n);
void UpdateNPCs();
void TeleportCloser(bbRef<NPCs> n);
int OtherNPCSeesMeNPC(bbRef<NPCs> me, bbRef<NPCs> other);
int MeNPCSeesPlayer(bbRef<NPCs> me, int disablesoundoncrouch = 0);
void TeleportMTFGroup(bbRef<NPCs> n);
void UpdateMTFUnit(bbRef<NPCs> n);
void Shoot(float x, float y, float z, float hitProb = 1.0f, int particles = 1, int instaKill = 0);
void PlayMTFSound(int sound, bbRef<NPCs> n);
void MoveToPocketDimension();
int FindFreeNPCID();
void ForceSetNPCID(bbRef<NPCs> n, int newID);
int Find860Angle(bbRef<NPCs> n, bbRef<Forest> fr);
void Console_SpawnNPC(std::string c_input, std::string c_state = "");
void ManipulateNPCBones();
std::string GetNPCManipulationValue(std::string NPC, std::string bone, std::string section, int valuetype = 0);
int ChangeAngleValueForCorrectBoneAssigning(float value);
void NPCSpeedChange(bbRef<NPCs> n);
int PlayerInReachableRoom(int canSpawnIn049Chamber = 0);
int CheckForNPCInFacility(bbRef<NPCs> n);
void FindNextElevator(bbRef<NPCs> n);
void GoToElevator(bbRef<NPCs> n);
void FinishWalking(bbRef<NPCs> n, float startframe, float endframe, float speed);
void ChangeNPCTextureID(bbRef<NPCs> n, int textureid);
bbRef<Events> CreateEvent(std::string eventname, std::string roomname, int id, float prob = 0.0f);
void InitEvents();
void UpdateEvents();
void UpdateDimension1499();
void UpdateEndings();
void RemoveEvent(bbRef<Events> e);
int MilliSecs2();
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
void QuickLoadEvents();
void Kill();
void DrawEnding();
void InitCredits();
void DrawCredits();
void MovePlayer();
void MouseLook();
void DrawGUI();
void DrawMenu();
int MouseOn(int x, int y, int width, int height);
void LoadAllSounds();
void LoadEntities();
void InitNewGame();
void InitLoadGame();
void NullGame(int playbuttonsfx = 1);
void SaveGame(std::string file);
void LoadGame(std::string file);
void LoadGameQuick(std::string file);
void LoadSaveGames();
void LoadSavedMaps();
void LoadMap(std::string file);
int PlaySound2(int SoundHandle, int cam, int entity, float range = 10.0f, float volume = 1.0f);
int LoopSound2(int SoundHandle, int Chn, int cam, int entity, float range = 10.0f, float volume = 1.0f);
int LoadTempSound(std::string file);
int LoadEventSound(bbRef<Events> e, std::string file, int num = 0);
void UpdateMusic();
void PauseSounds();
void ResumeSounds();
void KillSounds();
int GetStepSound(int entity);
void UpdateSoundOrigin2(int Chn, int cam, int entity, float range = 10.0f, float volume = 1.0f);
void UpdateSoundOrigin(int Chn, int cam, int entity, float range = 10.0f, float volume = 1.0f);
std::string f2s(float n, int count);
void AnimateNPC(bbRef<NPCs> n, float start, float quit, float speed, int loop = 1);
void SetNPCFrame(bbRef<NPCs> n, float frame);
float Animate2(int entity, float curr, int start, int quit, float speed, int loop = 1);
void Use914(bbRef<Items> item, std::string setting, float x, float y, float z);
void Use294();
void Use427();
int UpdateMTF();
void UpdateInfect();
int GenerateSeedNumber(const std::string &seed);
float Distance(float x1, float y1, float x2, float y2);
float CurveValue(float number, float old, float smooth);
float CurveAngle(float val, float old, float smooth);
float WrapAngle(float angle);
float GetAngle(float x1, float y1, float x2, float y2);
int CircleToLineSegIsect(float cx, float cy, float r, float l1x, float l1y, float l2x, float l2y);
float Min(float a, float b);
float Max(float a, float b);
float point_direction(float x1, float z1, float x2, float z2);
float point_distance(float x1, float z1, float x2, float z2);
float angleDist(float a0, float a1);
float Inverse(float number);
float Rnd_Array(float numb1, float numb2, float Array1, float Array2);
bbRef<Decals> CreateDecal(int id, float x, float y, float z, float pitch, float yaw, float roll);
void UpdateDecals();
std::string ReadINILine(bbRef<INIFile> file);
std::string UpdateINIFile(const std::string &filename);
std::string GetINIString(std::string file, std::string section, std::string parameter, std::string defaultvalue = "");
int GetINIInt(std::string file, std::string section, std::string parameter, int defaultvalue = 0);
float GetINIFloat(std::string file, std::string section, std::string parameter, float defaultvalue = 0.0f);
std::string GetINIString2(const std::string &file, int start, const std::string &parameter, const std::string &defaultvalue = "");
int GetINIInt2(const std::string &file, int start, const std::string &parameter, const std::string &defaultvalue = "");
int GetINISectionLocation(const std::string &file, std::string section);
int PutINIValue(const std::string &file, std::string INI_sSection, std::string INI_sKey, std::string INI_sValue);
std::string INI_FileToString(const std::string &INI_sFilename);
std::string INI_CreateSection(int INI_lFileHandle, const std::string &INI_sNewSection);
int INI_CreateKey(int INI_lFileHandle, const std::string &INI_sKey, const std::string &INI_sValue);
void SaveOptionsINI();
void MakeCollBox(int mesh);
void GetMeshExtents(int Mesh);
float EntityScaleX(int entity, int globl = 0);
float EntityScaleY(int entity, int globl = 0);
float EntityScaleZ(int entity, int globl = 0);
int Graphics3DExt(int width, int height, int depth = 32, int mode = 2);
int ResizeImage2(int image, int width, int height);
void RenderWorld2();
void ScaleRender(float x, float y, float hscale = 1.0f, float vscale = 1.0f);
void InitFastResize();
void UpdateLeave1499();
int CheckForPlayerInFacility();
int IsItemGoodFor1162(bbRef<ItemTemplates> itt);
void ControlSoundVolume();
void UpdateDeafPlayer();
std::string CheckTriggers();
int ScaledMouseX();
int ScaledMouseY();
void CatchErrors(std::string location);
int Create3DIcon(int width, int height, std::string modelpath, float modelX = 0.0f, float modelY = 0.0f, float modelZ = 0.0f, float modelPitch = 0.0f, float modelYaw = 0.0f, float modelRoll = 0.0f, float modelscaleX = 1.0f, float modelscaleY = 1.0f, float modelscaleZ = 1.0f, int withfog = 0);
void PlayAnnouncement(std::string file);
void UpdateStreamSounds();
void TeleportEntity(int entity, float x, float y, float z, float customradius = 0.3f, int isglobal = 0, float pickrange = 2.0f, int dir = 0);
void PlayStartupVideos();
void ProjectImage(int img, float w, float h, int Quad, int Texture);
int CreateQuad();
int CanUseItem(int canUseWithHazmat, int canUseWithGasMask, int canUseWithEyewear);
void ResetInput();
float Update096ElevatorEvent(bbRef<Events> e, float EventState, bbRef<Doors> d, int elevatorobj);
int RotateEntity90DegreeAngles(int entity);
void bbMain();

// WorldDump.cpp: with BB_DUMPWORLD set, appends the state of the world to worlddump.txt (the oracle compares it)
void dumpWorld(std::string_view cause);

#endif
