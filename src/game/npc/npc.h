#pragma once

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

// ---- NPCs.bb

struct Npc : bbObj {
	eng::Entity obj, obj2, obj3, obj4, Collider;
	int NPCtype = 0, ID = 0;
	float DropSpeed = 0.0f;
	int Gravity = 0;
	float State = 0.0f, State2 = 0.0f, State3 = 0.0f;
	int PrevState = 0;
	int MakingNoise = 0;

	float Frame = 0.0f;

	float Angle = 0.0f;
	audio::SoundId Sound;
	eng::Channel SoundChn;
	float SoundTimer = 0.0f;
	audio::SoundId Sound2;
	eng::Channel SoundChn2;

	float Speed = 0.0f, CurrSpeed = 0.0f;

	std::string texture;

	float Idle = 0.0f;

	float Reload = 0.0f;

	int LastSeen = 0;
	float LastDist = 0.0f;

	float PrevX = 0.0f, PrevY = 0.0f, PrevZ = 0.0f;

	bbRef<Npc> Target;
	int TargetID = 0;
	float EnemyX = 0.0f, EnemyY = 0.0f, EnemyZ = 0.0f;

	bbVec<bbRef<WayPoint>, 21> Path;
	int PathStatus = 0;
	float PathTimer = 0.0f;
	int PathLocation = 0;

	float NVX = 0.0f, NVY = 0.0f, NVZ = 0.0f;
	std::string NVName;

	float GravityMult = 0.0f; // Blitz3D ignores the Field initialiser "= 1.0f"
	float MaxGravity = 0.0f; // Blitz3D ignores the Field initialiser "= 0.2f"

	int MTFVariant = 0;
	bbRef<Npc> MTFLeader;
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

bbRef<Npc> CreateNPC(int NPCtype, float x, float y, float z);
void RemoveNPC(bbRef<Npc> n);
void UpdateNPCs();
void TeleportCloser(bbRef<Npc> n);
int OtherNPCSeesMeNPC(bbRef<Npc> me, bbRef<Npc> other);
int MeNPCSeesPlayer(bbRef<Npc> me, int disablesoundoncrouch = 0);
void TeleportMTFGroup(bbRef<Npc> n);
void UpdateMTFUnit(bbRef<Npc> n);
void Shoot(float x, float y, float z, float hitProb = 1.0f, int particles = 1, int instaKill = 0);
void PlayMTFSound(int sound, bbRef<Npc> n);
void MoveToPocketDimension();
int FindFreeNPCID();
void ForceSetNPCID(bbRef<Npc> n, int newID);
int Find860Angle(bbRef<Npc> n, bbRef<Forest> fr);
void Console_SpawnNPC(std::string c_input, std::string c_state = "");
void ManipulateNPCBones();
std::string GetNPCManipulationValue(std::string NPC, std::string bone, std::string section, int valuetype = 0);
int ChangeAngleValueForCorrectBoneAssigning(float value);
void NPCSpeedChange(bbRef<Npc> n);
int PlayerInReachableRoom(int canSpawnIn049Chamber = 0);
int CheckForNPCInFacility(bbRef<Npc> n);
void FindNextElevator(bbRef<Npc> n);
void GoToElevator(bbRef<Npc> n);
void FinishWalking(bbRef<Npc> n, float startframe, float endframe, float speed);
void ChangeNPCTextureID(bbRef<Npc> n, int textureid);
void AnimateNPC(bbRef<Npc> n, float start, float quit, float speed, int loop = 1);
void SetNPCFrame(bbRef<Npc> n, float frame);
float Animate2(int entity, float curr, int start, int quit, float speed, int loop = 1);
int UpdateMTF();

// The NPC type registry (content/npcs/npcs.h) by NPCtype number and by a name of the spawn command; nullptr when
// no type has it.
[[nodiscard]] const NpcType *findNpcType(const core::Registry<NpcType> &types, NpcKind kind);
[[nodiscard]] const NpcType *findNpcConsoleName(const core::Registry<NpcType> &types, std::string_view name);
