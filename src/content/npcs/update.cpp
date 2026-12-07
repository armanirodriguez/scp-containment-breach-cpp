#include "game.h"
#include "content/register_base.h"

// The update hooks of the NPC kinds (docs/ARCHITECTURE.md 7.4): the cases of the switch in UpdateNPCs
// (npc/npc_system.cpp), moved here by extract.py with the jobs in tools/refactor/jobs. Each hook is the body of its
// case, token for token; NpcScratch (content/npcs/npcs.h) holds the locals of UpdateNPCs that the cases share.

// The update hooks by NPCtype number, set in base before content::registerNpcs adds the types.
static void registerUpdate(BaseNpcTypes &base) {}

void content::registerNpcsUpdate(BaseNpcTypes &base) {
	registerUpdate(base);
}
