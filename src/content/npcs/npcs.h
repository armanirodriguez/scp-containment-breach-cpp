#pragma once

// The NPC types of the base game (docs/ARCHITECTURE.md 7.4). game.h includes this header in front of
// app/game_state.h, because Registries holds the NPC type registry by value. The hooks and their registration
// are in content/npcs/types.cpp, the update hooks in content/npcs/update.cpp; npc/npc.h declares the lookups.
#include <array>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

struct Game;

// The NPCtype numbers of npc/npc.h, which are also the NPC bytes of a save. The int constants stay until M49.
enum class NpcKind : std::uint8_t {
	Scp173 = 1,
	Scp106 = 2,
	Guard = 3,
	ClassD = 4,
	Scp372 = 6,
	Apache = 7,
	Mtf = 8,
	Scp096 = 9,
	Scp049 = 10,
	Scp0492 = 11,
	Scp5131 = 12,
	Tentacle = 13,
	Scp860 = 14,
	Scp939 = 15,
	Scp066 = 16,
	PdPlane = 17,
	Scp966 = 18,
	Scp1048a = 19,
	Scp1499 = 20,
	Scp008 = 21,
	Clerk = 22,
};

// The locals of CreateNPC that the create hooks use (CONVENTIONS.md 4.15). extract.py writes the members.
struct NpcCreateScratch {
	bbRef<Room> r;
	int tex = 0;
	int BLEND_ADD = 0;
	bbRef<Npc> n2;
	float temp = 0.0f;
	int i = 0;
};

// The locals of UpdateNPCs that the update hooks use (CONVENTIONS.md 4.15): one object per call, shared by all
// NPCs of the loop, as the locals were. extract.py writes the members.
struct NpcScratch {
	int temp = 0;
	int pvt = 0;
	int pick = 0;
	int j = 0;
	int instaKillPlayer = 0;
	int x2 = 0;
	int z2 = 0;
	float SoundVol = 0.0f;
	float closestdist = 0.0f;
	float currdist = 0.0f;
	bbRef<WayPoint> w;
	bbRef<WayPoint> wayPointCloseToPlayer;
	bbRef<WayPoint> wp;
	bbRef<Event> e;
	bbRef<Room> closestRoom;
	bbRef<Particle> p;
	bbRef<Npc> n2;
	bbRef<Door> d;
	bbRef<Decal> de;
	bbRef<Room> r;
	int i = 0;
	float dist = 0.0f;
	float dist2 = 0.0f;
	float angle = 0.0f;
	float x = 0.0f;
	float z = 0.0f;
	float prevFrame = 0.0f;
	int PlayerSeeAble = 0;
	std::string RN;
	int target = 0;
};

// An entry of the NPC type registry. The key is the name of its NpcKind in lower case ("scp173", "classd",
// "pdplane"). Hooks may be empty: a kind without a case in a chain had none there.
struct NpcType {
	int legacyId = 0; // the NPCtype number (NpcKind), which is also the NPC byte of a save
	std::vector<std::string> consoleNames; // the names the spawn command accepts, in Console_SpawnNPC's order
	std::string mtfName; // what UpdateMTFUnit's error message calls the kind
	std::function<void(core::Ref<Npc> &n, Game &g, NpcCreateScratch &s)> create; // the CreateNPC case
	std::function<void(core::Ref<Npc> &n, Game &g, NpcScratch &s)> update; // the UpdateNPCs case
	std::function<void(core::Ref<Npc> &n)> speedChange; // the NPCSpeedChange case
	// The Console_SpawnNPC branch: spawns the NPC into n and sets the message (or says that it cannot).
	std::function<void(core::Ref<Npc> &n, Game &g, std::string &consoleMSG)> consoleSpawned;
	std::string modKey; // the key of a mod's type (legacyId 128 to 254), which the sidecar of a save names; "" for base types
};

// The base types while the chains on the NPCtype number register their hooks, indexed by that number
// (content/npcs/types.cpp).
using BaseNpcTypes = std::array<NpcType, int(NpcKind::Clerk) + 1>;

namespace content {
void registerNpcsUpdate(BaseNpcTypes &base); // content/npcs/update.cpp: the update hooks, by NPCtype number
}
