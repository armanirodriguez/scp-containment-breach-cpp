// The NPC type registry (docs/ARCHITECTURE.md 7.4): NpcKind, the base types and the lookups.
#include "check.h"
#include "game.h"
#include "content/register_base.h"

#include <algorithm>
#include <iterator>

// NpcKind has the values of the NPCtype constants, which are the NPC bytes of a save.
static_assert(int(NpcKind::Scp173) == NPCtype173 && int(NpcKind::Scp106) == NPCtypeOldMan &&
    int(NpcKind::Guard) == NPCtypeGuard && int(NpcKind::ClassD) == NPCtypeD &&
    int(NpcKind::Scp372) == NPCtype372 && int(NpcKind::Apache) == NPCtypeApache &&
    int(NpcKind::Mtf) == NPCtypeMTF && int(NpcKind::Scp096) == NPCtype096 &&
    int(NpcKind::Scp049) == NPCtype049 && int(NpcKind::Scp0492) == NPCtypeZombie &&
    int(NpcKind::Scp5131) == NPCtype5131 && int(NpcKind::Tentacle) == NPCtypeTentacle &&
    int(NpcKind::Scp860) == NPCtype860 && int(NpcKind::Scp939) == NPCtype939 &&
    int(NpcKind::Scp066) == NPCtype066 && int(NpcKind::PdPlane) == NPCtypePdPlane &&
    int(NpcKind::Scp966) == NPCtype966 && int(NpcKind::Scp1048a) == NPCtype1048a &&
    int(NpcKind::Scp1499) == NPCtype1499 && int(NpcKind::Scp008) == NPCtype008 &&
    int(NpcKind::Clerk) == NPCtypeClerk);

void testNpcTypes() {
	Registries reg;
	content::registerNpcs(reg);
	const int ids[] = {NPCtype173, NPCtypeOldMan, NPCtypeGuard, NPCtypeD, NPCtype372, NPCtypeApache, NPCtypeMTF,
	    NPCtype096, NPCtype049, NPCtypeZombie, NPCtype5131, NPCtypeTentacle, NPCtype860, NPCtype939, NPCtype066,
	    NPCtypePdPlane, NPCtype966, NPCtype1048a, NPCtype1499, NPCtype008, NPCtypeClerk};
	auto type = reg.npcTypes.begin();
	for (int id : ids) {
		check(type != reg.npcTypes.end() && type->legacyId == id, "the base types come in the order of their NPCtype");
		check(type != reg.npcTypes.end() && findNpcType(reg.npcTypes, NpcKind(id)) == &*type, "findNpcType finds each");
		if (type != reg.npcTypes.end()) ++type;
	}
	check(type == reg.npcTypes.end(), "21 base types");
	check(findNpcType(reg.npcTypes, NpcKind(0)) == nullptr && findNpcType(reg.npcTypes, NpcKind(5)) == nullptr,
	    "no type for 0 and 5");
	check(reg.npcTypes.find("scp173") == findNpcType(reg.npcTypes, NpcKind::Scp173) &&
	        reg.npcTypes.find("classd") == findNpcType(reg.npcTypes, NpcKind::ClassD) &&
	        reg.npcTypes.find("pdplane") == findNpcType(reg.npcTypes, NpcKind::PdPlane),
	    "keys: the NpcKind name in lower case");
	check(reg.npcTypes.find("173") == nullptr && findNpcConsoleName(reg.npcTypes, "173") == findNpcType(reg.npcTypes, NpcKind::Scp173),
	    "a console name is no key");

	// The names of UpdateMTFUnit's realType switch, which no scenario reaches (it ends the program); the MTF, SCP-008
	// and the clerk had no case.
	const char *mtfNames[] = {"173", "106", "guard", "d", "372", "apache", "", "096", "049", "zombie", "513-1",
	    "tentacle", "860", "939", "066", "PDPlane", "966", "1048-A", "1499-1", "", ""};
	check(std::equal(reg.npcTypes.begin(), reg.npcTypes.end(), std::begin(mtfNames), std::end(mtfNames),
	          [](const NpcType &t, const char *name) { return t.mtfName == name; }),
	    "mtfName: what the realType switch called each kind");

	core::Registry<NpcType> types;
	(void)types.add("a", {.legacyId = 1, .consoleNames = {"x", "y"}});
	(void)types.add("b", {.legacyId = 2, .consoleNames = {"z"}});
	check(findNpcConsoleName(types, "y") == types.find("a") && findNpcConsoleName(types, "z") == types.find("b"),
	    "findNpcConsoleName finds the type of any of its names");
	check(findNpcConsoleName(types, "a") == nullptr && findNpcConsoleName(types, "") == nullptr,
	    "a key is no console name");
}
