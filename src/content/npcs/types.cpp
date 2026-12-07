#include "game.h"
#include "content/register_base.h"

// The NPC types of the base game (docs/ARCHITECTURE.md 7.4). extract.py moves their hooks here from the chains
// of CreateNPC (npc/npc_system.cpp), NPCSpeedChange and Console_SpawnNPC (npc/ai.cpp) and from the realType
// switch of UpdateMTFUnit (npc/mtf.cpp), with the jobs in tools/refactor/jobs/M17. Each hook is the body of its
// branch, token for token.

// What a handler of the realType switch writes into realType: the name of its kind in UpdateMTFUnit's message.
static std::string mtfNameOf(void (*handler)(std::string &realType)) {
	std::string realType;
	handler(realType);
	return realType;
}

// A name the spawn command accepts for the type of key.
static void addConsoleName(core::Registry<NpcType> &reg, const std::string &name, const std::string &key) {
	const NpcType *type = reg.find(key);
	if (type == nullptr) RuntimeError("Base content: there is no NPC type \"" + key + "\"");
	std::vector<std::string> names = type->consoleNames;
	names.push_back(name);
	content::set(reg, key, &NpcType::consoleNames, std::move(names));
}

// The branch of Console_SpawnNPC whose first name is key, which is also the key of its type.
static void setConsoleSpawned(core::Registry<NpcType> &reg, const std::string &key, decltype(NpcType::consoleSpawned) hook) {
	addConsoleName(reg, key, key);
	content::set(reg, key, &NpcType::consoleSpawned, std::move(hook));
}

// The hooks of the chains on the NPCtype number, which fill base by that number before the types are added.
static void registerCreate(BaseNpcTypes &base) {
}

static void registerSpeed(BaseNpcTypes &base) {
}

static void registerMtfNames(BaseNpcTypes &base) {
}

// The hooks of the chain on the console name, on the types added already.
static void registerConsoleSpawn(core::Registry<NpcType> &reg) {
}

// The base types in the order of their NPCtype numbers, each with the hooks base holds for it.
static void addTypes(core::Registry<NpcType> &reg, BaseNpcTypes &base) {
	const auto add = [&](const std::string &key, NpcKind kind) {
		NpcType &type = base[int(kind)];
		type.legacyId = int(kind);
		content::add(reg, key, std::move(type));
	};
	add("173", NpcKind::Scp173);
	add("106", NpcKind::Scp106);
	add("guard", NpcKind::Guard);
	add("class-d", NpcKind::ClassD);
	add("372", NpcKind::Scp372);
	add("apache", NpcKind::Apache);
	add("mtf", NpcKind::Mtf);
	add("096", NpcKind::Scp096);
	add("049", NpcKind::Scp049);
	add("049-2", NpcKind::Scp0492);
	add("513-1", NpcKind::Scp5131);
	add("tentacle", NpcKind::Tentacle);
	add("860-2", NpcKind::Scp860);
	add("939", NpcKind::Scp939);
	add("066", NpcKind::Scp066);
	add("pdplane", NpcKind::PdPlane);
	add("966", NpcKind::Scp966);
	add("1048-a", NpcKind::Scp1048a);
	add("1499-1", NpcKind::Scp1499);
	add("008", NpcKind::Scp008);
	add("clerk", NpcKind::Clerk);
}

void content::registerNpcs(Registries &reg) {
	BaseNpcTypes base{};
	registerCreate(base);
	registerSpeed(base);
	registerMtfNames(base);
	addTypes(reg.npcTypes, base);
	registerConsoleSpawn(reg.npcTypes);
}
