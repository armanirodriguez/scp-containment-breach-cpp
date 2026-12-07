#pragma once

// ---- Main.bb
// If Fullscreen Then UpdateScreenGamma()

constexpr int HIT_MAP = 1;
constexpr int HIT_PLAYER = 2;
constexpr int HIT_ITEM = 3;
constexpr int HIT_APACHE = 4;
constexpr int HIT_178 = 5;
constexpr int HIT_DEAD = 6;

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

// ---- DevilParticleSystem.bb
struct DpsTemplate : bbObj {
	bbVec<bbRef<DpsTemplate>, 8> sub_template; // Sub templates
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
struct DpsEmitter : bbObj {
	int fixed = 0;
	float cnt_loop = 0.0f, age = 0.0f, max_time = 0.0f;
	bbRef<DpsTemplate> tmp;
	int owner = 0, ent = 0, surf = 0;
	int del = 0, frozen = 0;
};
struct DpsParticle : bbObj {
	bbRef<DpsEmitter> emitter;
	int age = 0, max_time = 0; // Life time
	float x = 0.0f, y = 0.0f, z = 0.0f; // Position
	float xv = 0.0f, yv = 0.0f, zv = 0.0f; // Velocity
	float rot = 0.0f, rot_vel = 0.0f; // Rotation
	float sx = 0.0f, sy = 0.0f; // Size
};

// ---- Particles.bb

struct Particle : bbObj {
	int obj = 0, pvt = 0;
	int image = 0;

	float R = 0.0f, G = 0.0f, B = 0.0f, A = 0.0f, size = 0.0f;
	float speed = 0.0f, yspeed = 0.0f, gravity = 0.0f;
	float Rchange = 0.0f, Gchange = 0.0f, Bchange = 0.0f, Achange = 0.0f;
	float SizeChange = 0.0f;

	float lifetime = 0.0f;
};

struct Emitter : bbObj {
	int Obj = 0;

	float Size = 0.0f;
	int MinImage = 0, MaxImage = 0;
	float Gravity = 0.0f;
	int LifeTime = 0;

	int Disable = 0;

	bbRef<Room> room;

	int SoundCHN = 0;

	float Speed = 0.0f, RandAngle = 0.0f;
	float SizeChange = 0.0f, Achange = 0.0f;
};

struct DevilEmitter : bbObj {
	int obj = 0;
	float x = 0.0f, y = 0.0f, z = 0.0f;
	int particleID = 0;
	bbRef<Room> room;
	float timer = 0.0f; // Blitz3D ignores the Field initialiser "= 0.0f"
	float maxtimer = 0.0f;
	int SoundCHN = 0;
	int isDeconGas = 0; // Blitz3D ignores the Field initialiser "= 0"
};

// ---- Main.bb
struct Door : bbObj {
	eng::Entity obj, obj2, frameobj;
	bbVec<eng::Entity, 3> buttons;
	int locked = 0, open = 0, angle = 0;
	float openstate = 0.0f;
	int fastopen = 0;
	int dir = 0;
	int timer = 0;
	float timerstate = 0.0f;
	int KeyCard = 0;
	bbRef<Room> room;

	int DisableWaypoint = 0;

	float dist = 0.0f;

	eng::Channel SoundCHN;

	std::string Code;

	int ID = 0;

	int Level = 0;
	int LevelDest = 0;

	int AutoClose = 0;

	bbRef<Door> LinkedDoor;

	int IsElevatorDoor = 0; // Blitz3D ignores the Field initialiser "= 0"

	int MTFClose = 0; // Blitz3D ignores the Field initialiser "= 1"
	int NPCCalledElevator = 0; // Blitz3D ignores the Field initialiser "= 0"

	eng::Entity DoorHitOBJ;
};

// ---- MapSystem.bb
struct Material : bbObj {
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

	bbVec<int, 3> door;
	bbVec<int, 3> DetailEntities;

	int ID = 0;
};
struct RoomTemplate : bbObj {
	eng::Entity obj;
	int id = 0;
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
	bbVec<eng::Entity, 129> TempTriggerbox;
	bbVec<std::string, 129> TempTriggerboxName;

	int UseLightCones = 0;

	int DisableOverlapCheck = 0; // Blitz3D ignores the Field initialiser "= 1"

	float MinX = 0.0f, MinY = 0.0f, MinZ = 0.0f;
	float MaxX = 0.0f, MaxY = 0.0f, MaxZ = 0.0f;
};

struct Room : bbObj {
	int zone = 0;

	int found = 0;

	eng::Entity obj;
	float x = 0.0f, y = 0.0f, z = 0.0f;
	int angle = 0;
	bbRef<RoomTemplate> roomTemplate;

	float dist = 0.0f;

	eng::Channel SoundCHN;

	bbRef<DrawPortal> dp;
	bbRef<Forest> fr;

	bbVec<int, 9> SoundEmitter;
	bbVec<eng::Entity, 9> SoundEmitterObj;
	bbVec<float, 9> SoundEmitterRange;
	bbVec<eng::Channel, 9> SoundEmitterCHN;

	bbVec<eng::Light, 33> Lights;
	bbVec<float, 33> LightIntensity;

	bbVec<eng::Entity, 33> LightSprites;

	bbVec<eng::Entity, 31> Objects;
	bbVec<eng::Entity, 12> Levers;
	bbVec<bbRef<Door>, 8> RoomDoors;
	bbVec<bbRef<Npc>, 13> NPC;
	bbRef<Grid> grid;

	bbVec<bbRef<Room>, 5> Adjacent;
	bbVec<bbRef<Door>, 5> AdjDoor;

	bbVec<eng::Surface, 11> NonFreeAble;
	bbVec<eng::Texture, 11> Textures;

	int MaxLights = 0; // Blitz3D ignores the Field initialiser "= 0"
	bbVec<int, 33> LightSpriteHidden;
	bbVec<eng::Entity, 33> LightSpritesPivot;
	bbVec<eng::Entity, 33> LightSprites2;
	bbVec<int, 33> LightHidden;
	bbVec<int, 33> LightFlicker;
	bbVec<int, 2> AlarmRotor;
	bbVec<int, 2> AlarmRotorLight;
	int TriggerboxAmount = 0;
	bbVec<eng::Entity, 129> Triggerbox;
	bbVec<std::string, 129> TriggerboxName;
	float MaxWayPointY = 0.0f;
	bbVec<float, 33> LightR, LightG, LightB;
	bbVec<eng::Entity, 33> LightCone;
	bbVec<eng::Entity, 33> LightConeSpark;
	bbVec<float, 33> LightConeSparkTimer;

	float MinX = 0.0f, MinY = 0.0f, MinZ = 0.0f;
	float MaxX = 0.0f, MaxY = 0.0f, MaxZ = 0.0f;
};
struct Grid : bbObj {
	bbVec<int, 362> grid;
	bbVec<int, 362> angles;
	bbVec<int, 8> Meshes;
	bbVec<int, 362> Entities;
	bbVec<bbRef<WayPoint>, 362> waypoints;
};

struct LightTemplate : bbObj {
	bbRef<RoomTemplate> roomtemplate;
	int ltype = 0;
	float x = 0.0f, y = 0.0f, z = 0.0f;
	float range = 0.0f;
	int r = 0, g = 0, b = 0;

	float pitch = 0.0f, yaw = 0.0f;
	int innerconeangle = 0;
	float outerconeangle = 0.0f;
};

// -------------------------------------------------------------------------------------------------------

struct TempWayPoint : bbObj {
	float x = 0.0f, y = 0.0f, z = 0.0f;
	bbRef<RoomTemplate> roomtemplate;
};

struct WayPoint : bbObj {
	int obj = 0;
	bbRef<Door> door;
	bbRef<Room> room;
	int state = 0;
	// Field tempDist#
	// Field tempSteps%
	bbVec<bbRef<WayPoint>, 6> connected;
	bbVec<float, 6> dist;

	float Fcost = 0.0f, Gcost = 0.0f, Hcost = 0.0f;

	bbRef<WayPoint> parent;
};
struct Screen : bbObj {
	int obj = 0;
	std::string imgpath;
	int img = 0;
	bbRef<Room> room;
};

struct TempScreen : bbObj {
	std::string imgpath;
	float x = 0.0f, y = 0.0f, z = 0.0f;
	bbRef<RoomTemplate> roomtemplate;
};
struct SecurityCam : bbObj {
	int obj = 0, MonitorObj = 0;

	int BaseObj = 0, CameraObj = 0;

	int ScrObj = 0;
	float ScrWidth = 0.0f, ScrHeight = 0.0f;
	int screen = 0, Cam = 0, ScrTexture = 0, ScrOverlay = 0;
	float angle = 0.0f, turn = 0.0f, CurrAngle = 0.0f;
	float State = 0.0f;
	int PlayerState = 0;

	int soundCHN = 0;

	int InSight = 0;

	float RenderInterval = 0.0f;

	bbRef<Room> room;

	int FollowPlayer = 0;
	int CoffinEffect = 0;

	int AllowSaving = 0;

	float MinAngle = 0.0f, MaxAngle = 0.0f;
	int dir = 0;
};
// -------------------------------------------------------------------------------------------------------

struct Prop : bbObj {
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
	bbRef<Door> door;
};

struct MapZone : bbObj {
	bbVec<int, 2> Transition;
	int HasCustomForest = 0;
	int HasCustomMT = 0;
};

// --------------------------------------- decals -------------------------------------------------------

struct Decal : bbObj {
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
