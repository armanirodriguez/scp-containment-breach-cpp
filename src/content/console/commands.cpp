#include "game.h"
#include "content/register_base.h"

// The console commands of the base game (docs/ARCHITECTURE.md 7.9). extract.py moves them here from the two
// chains of UpdateConsole (ui/console.cpp) with the jobs in tools/refactor/jobs/M15: first the help pages of the
// "help" command, then the commands. Each handler is the body of its branch, token for token.

// Puts a help page on the entry of key, or on a new entry when no command has that name (the pages "1" to "3").
static void setHelp(core::Registry<ConsoleCommand> &reg, const std::string &key, std::function<void(Game &g)> help) {
	content::set(reg, key, &ConsoleCommand::help, std::move(help));
}

static void helpPage1(Game &g) {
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
}

static void helpPage2(Game &g) {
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
}

static void helpPage3(Game &g) {
	CreateConsoleMsg("- playmusic [clip + .wav/.ogg]");
	CreateConsoleMsg("- notarget");
	CreateConsoleMsg("- unlockexits");
}

static void helpAsd(Game &g) {
	CreateConsoleMsg("HELP - asd");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Actives godmode, noclip, wireframe and");
	CreateConsoleMsg("sets fog distance to 20 near, 30 far");
	CreateConsoleMsg("******************************");
}

static void helpCamerafog(Game &g) {
	CreateConsoleMsg("HELP - camerafog");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Sets the draw distance of the fog.");
	CreateConsoleMsg("The fog begins generating at 'CameraFogNear' units");
	CreateConsoleMsg("away from the camera and becomes completely opaque");
	CreateConsoleMsg("at 'CameraFogFar' units away from the camera.");
	CreateConsoleMsg("Example: camerafog 20 40");
	CreateConsoleMsg("******************************");
}

static void helpGamma(Game &g) {
	CreateConsoleMsg("HELP - gamma");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Sets the gamma correction.");
	CreateConsoleMsg("Should be set to a value between 0.0 and 2.0.");
	CreateConsoleMsg("Default is 1.0.");
	CreateConsoleMsg("******************************");
}

static void helpNoclip(Game &g) {
	CreateConsoleMsg("HELP - noclip");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Toggles noclip, unless a valid parameter");
	CreateConsoleMsg("is specified (on/off).");
	CreateConsoleMsg("Allows the camera to move in any direction while");
	CreateConsoleMsg("bypassing collision.");
	CreateConsoleMsg("******************************");
}

static void helpGodmode(Game &g) {
	CreateConsoleMsg("HELP - godmode");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Toggles godmode, unless a valid parameter");
	CreateConsoleMsg("is specified (on/off).");
	CreateConsoleMsg("Prevents player death under normal circumstances.");
	CreateConsoleMsg("******************************");
}

static void helpWireframe(Game &g) {
	CreateConsoleMsg("HELP - wireframe");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Toggles wireframe, unless a valid parameter");
	CreateConsoleMsg("is specified (on/off).");
	CreateConsoleMsg("Allows only the edges of geometry to be rendered,");
	CreateConsoleMsg("making everything else transparent.");
	CreateConsoleMsg("******************************");
}

static void helpSpawnitem(Game &g) {
	CreateConsoleMsg("HELP - spawnitem");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Spawns an item at the player's location.");
	CreateConsoleMsg("Any name that can appear in your inventory");
	CreateConsoleMsg("is a valid parameter.");
	CreateConsoleMsg("Example: spawnitem Key Card Omni");
	CreateConsoleMsg("******************************");
}

static void helpSpawn(Game &g) {
	CreateConsoleMsg("HELP - spawn");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Spawns an NPC at the player's location.");
	CreateConsoleMsg("Valid parameters are:");
	CreateConsoleMsg("008zombie / 049 / 049-2 / 066 / 096 / 106 / 173");
	CreateConsoleMsg("/ 178-1 / 372 / 513-1 / 966 / 1499-1 / class-d");
	CreateConsoleMsg("/ guard / mtf / apache / tentacle");
	CreateConsoleMsg("******************************");
}

static void helpRevive(Game &g) {
	CreateConsoleMsg("HELP - revive");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Resets the player's death timer after the dying");
	CreateConsoleMsg("animation triggers.");
	CreateConsoleMsg("Does not affect injury, blood loss");
	CreateConsoleMsg("or 008 infection values.");
	CreateConsoleMsg("******************************");
}

static void helpTeleport(Game &g) {
	CreateConsoleMsg("HELP - teleport");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Teleports the player to the first instance");
	CreateConsoleMsg("of the specified room. Any room that appears");
	CreateConsoleMsg("in rooms.ini is a valid parameter.");
	CreateConsoleMsg("******************************");
}

static void helpStopsound(Game &g) {
	CreateConsoleMsg("HELP - stopsound");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Stops all currently playing sounds.");
	CreateConsoleMsg("******************************");
}

static void helpCamerapick(Game &g) {
	CreateConsoleMsg("HELP - camerapick");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Prints the texture name and coordinates of");
	CreateConsoleMsg("the model the camera is pointing at.");
	CreateConsoleMsg("******************************");
}

static void helpStatus(Game &g) {
	CreateConsoleMsg("HELP - status");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Prints player, camera, and room information.");
	CreateConsoleMsg("******************************");
}

static void helpWeed(Game &g) {
	CreateConsoleMsg("HELP - 420");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Generates dank memes.");
	CreateConsoleMsg("******************************");
}

static void helpPlaymusic(Game &g) {
	CreateConsoleMsg("HELP - playmusic");
	CreateConsoleMsg("******************************");
	CreateConsoleMsg("Will play tracks in .ogg/.wav format");
	CreateConsoleMsg("from " + Chr(34) + "SFX\\Music\\Custom\\" + Chr(34) + ".");
	CreateConsoleMsg("******************************");
}

// Not moved from UpdateConsole: the page "help mods" and the help pages of mod commands (M38).
std::function<void(Game &g)> helpFromLines(const std::vector<std::string> &lines) {
	return [lines](Game &) {
		for (const std::string &line : lines) CreateConsoleMsg(line);
	};
}

std::vector<std::string> modsHelpPage(const core::Registry<ConsoleCommand> &commands) {
	std::vector<std::string> listed;
	for (const ConsoleCommand &c : commands)
		if (c.run && !c.usage.empty()) listed.push_back("- " + c.usage);
	std::vector<std::string> page{"HELP - mods", "******************************", "Lists the active mods and their versions,",
	    "then the disabled mods and why.", listed.empty() ? "No mod adds console commands." : "Commands that mods add:"};
	page.insert(page.end(), listed.begin(), listed.end());
	page.push_back("******************************");
	return page;
}

static void helpMods(Game &g) {
	helpFromLines(modsHelpPage(g.reg.console))(g);
}

static void registerHelp(core::Registry<ConsoleCommand> &reg) {
	setHelp(reg, "1", helpPage1);
	setHelp(reg, "", helpPage1);
	setHelp(reg, "2", helpPage2);
	setHelp(reg, "3", helpPage3);
	setHelp(reg, "asd", helpAsd);
	setHelp(reg, "camerafog", helpCamerafog);
	setHelp(reg, "gamma", helpGamma);
	setHelp(reg, "noclip", helpNoclip);
	setHelp(reg, "fly", helpNoclip);
	setHelp(reg, "godmode", helpGodmode);
	setHelp(reg, "god", helpGodmode);
	setHelp(reg, "wireframe", helpWireframe);
	setHelp(reg, "spawnitem", helpSpawnitem);
	setHelp(reg, "spawn", helpSpawn);
	setHelp(reg, "revive", helpRevive);
	setHelp(reg, "undead", helpRevive);
	setHelp(reg, "resurrect", helpRevive);
	setHelp(reg, "teleport", helpTeleport);
	setHelp(reg, "stopsound", helpStopsound);
	setHelp(reg, "stfu", helpStopsound);
	setHelp(reg, "camerapick", helpCamerapick);
	setHelp(reg, "status", helpStatus);
	setHelp(reg, "weed", helpWeed);
	setHelp(reg, "scp-420-j", helpWeed);
	setHelp(reg, "420", helpWeed);
	setHelp(reg, "playmusic", helpPlaymusic);
	setHelp(reg, "mods", helpMods);
}

static void runHelp(Game &g, ConsoleScratch &s) {
	std::string &StrTemp = s.StrTemp;
	if (Instr(ConsoleInput, " ") != 0) {
		StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
	} else {
		StrTemp = "";
	}
	ConsoleR = 0;
	ConsoleG = 255;
	ConsoleB = 255;

	if (const ConsoleCommand *page = g.reg.console.find(Lower(StrTemp)); page != nullptr && page->help) {
		page->help(g);
	} else {
		CreateConsoleMsg("There is no help available for that command.", 255, 150, 0);
	}
}

static void runAsd(Game &g, ConsoleScratch &s) {
	WireFrame(1);
	WireframeState = 1;
	GodMode = 1;
	NoClip = 1;
	CameraFogNear = 15.0f;
	CameraFogFar = 20.0f;
}

static void runStatus(Game &g, ConsoleScratch &s) {
	bbRef<Event> &ev = s.ev;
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

	CreateConsoleMsg("Room: " + PlayerRoom->roomTemplate->Name);
	for (ev = bbFirst<Event>(); ev != nullptr; ev = bbAfter(ev)) {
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
}

static void runCamerapick(Game &g, ConsoleScratch &s) {
	int &c = s.c;
	int &sf = s.sf;
	int &b = s.b;
	int &t = s.t;
	std::string &texname = s.texname;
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
}

static void runHidedistance(Game &g, ConsoleScratch &s) {
	HideDistance = bbFloat(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
	CreateConsoleMsg("Hidedistance set to " + bbStr(HideDistance));
}

static void runEnding(Game &g, ConsoleScratch &s) {
	SelectedEnding = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
	KillTimer = -0.1f;
	// EndingTimer = -0.1
}

static void runNoclipspeed(Game &g, ConsoleScratch &s) {
	std::string &StrTemp = s.StrTemp;
	StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

	NoClipSpeed = bbFloat(StrTemp);
}

static void runInjure(Game &g, ConsoleScratch &s) {
	std::string &StrTemp = s.StrTemp;
	StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

	Injuries = bbFloat(StrTemp);
}

static void runInfect(Game &g, ConsoleScratch &s) {
	std::string &StrTemp = s.StrTemp;
	StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

	Infect = bbFloat(StrTemp);
}

static void runHeal(Game &g, ConsoleScratch &s) {
	Injuries = 0.0f;
	Bloodloss = 0.0f;
}

static void runTeleport(Game &g, ConsoleScratch &s) {
	std::string &StrTemp = s.StrTemp;
	bbRef<Room> &r = s.r;
	bbRef<Item> &it = s.it;
	StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

	if (StrTemp == "895" || StrTemp == "scp-895") {
		StrTemp = "coffin";
	} else if (StrTemp == "scp-914") {
		StrTemp = "914";
	} else if (StrTemp == "offices" || StrTemp == "office") {
		StrTemp = "room2offices";
	}

	for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
		if (r->roomTemplate->Name == StrTemp) {
			// PositionEntity (Collider, EntityX(r\obj), 0.7, EntityZ(r\obj))
			PositionEntity(Collider, EntityX(r->obj), EntityY(r->obj) + 0.7f, EntityZ(r->obj));
			ResetEntity(Collider);
			UpdateDoors();
			UpdateRooms();
			for (it = bbFirst<Item>(); it != nullptr; it = bbAfter(it)) {
				it->disttimer = 0.0f;
			}
			PlayerRoom = r;
			break;
		}
	}

	if (PlayerRoom->roomTemplate->Name != StrTemp) CreateConsoleMsg("Room not found.", 255, 150, 0);
}

static void runSpawnitem(Game &g, ConsoleScratch &s) {
	bbRef<ItemTemplate> &itt = s.itt;
	std::string &StrTemp = s.StrTemp;
	int &temp = s.temp;
	bbRef<Item> &it = s.it;
	StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
	temp = 0;
	for (itt = bbFirst<ItemTemplate>(); itt != nullptr; itt = bbAfter(itt)) {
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
}

static void runWireframe(Game &g, ConsoleScratch &s) {
	std::string &StrTemp = s.StrTemp;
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
}

static void run173speed(Game &g, ConsoleScratch &s) {
	std::string &StrTemp = s.StrTemp;
	StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
	Curr173->Speed = bbFloat(StrTemp);
	CreateConsoleMsg("173's speed set to " + StrTemp);
}

static void run106speed(Game &g, ConsoleScratch &s) {
	std::string &StrTemp = s.StrTemp;
	StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
	Curr106->Speed = bbFloat(StrTemp);
	CreateConsoleMsg("106's speed set to " + StrTemp);
}

static void run173state(Game &g, ConsoleScratch &s) {
	CreateConsoleMsg("SCP-173");
	CreateConsoleMsg("Position: " + bbStr(EntityX(Curr173->obj)) + ", " + bbStr(EntityY(Curr173->obj)) + ", " + bbStr(EntityZ(Curr173->obj)));
	CreateConsoleMsg("Idle: " + bbStr(Curr173->Idle));
	CreateConsoleMsg("State: " + bbStr(Curr173->State));
}

static void run106state(Game &g, ConsoleScratch &s) {
	CreateConsoleMsg("SCP-106");
	CreateConsoleMsg("Position: " + bbStr(EntityX(Curr106->obj)) + ", " + bbStr(EntityY(Curr106->obj)) + ", " + bbStr(EntityZ(Curr106->obj)));
	CreateConsoleMsg("Idle: " + bbStr(Curr106->Idle));
	CreateConsoleMsg("State: " + bbStr(Curr106->State));
}

static void runReset096(Game &g, ConsoleScratch &s) {
	bbRef<Npc> &n = s.n;
	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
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
}

static void runDisable173(Game &g, ConsoleScratch &s) {
	Curr173->Idle = 3.0f; // This phenominal comment is brought to you by PolyFox. His absolute wisdom in this fatigue of knowledge brought about a new era of 173 state checks.
	HideEntity(Curr173->obj);
	HideEntity(Curr173->Collider);
}

static void runEnable173(Game &g, ConsoleScratch &s) {
	Curr173->Idle = 0.0f;
	ShowEntity(Curr173->obj);
	ShowEntity(Curr173->Collider);
}

static void runDisable106(Game &g, ConsoleScratch &s) {
	Curr106->Idle = 1.0f;
	Curr106->State = 200000.0f;
	Contained106 = 1;
}

static void runEnable106(Game &g, ConsoleScratch &s) {
	Curr106->Idle = 0.0f;
	Contained106 = 0;
	ShowEntity(Curr106->Collider);
	ShowEntity(Curr106->obj);
}

static void runHalloween(Game &g, ConsoleScratch &s) {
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
}

static void runSanic(Game &g, ConsoleScratch &s) {
	SuperMan = !SuperMan;
	if (SuperMan == 1) {
		CreateConsoleMsg("GOTTA GO FAST");
	} else {
		CreateConsoleMsg("WHOA SLOW DOWN");
	}
}

static void runScp420J(Game &g, ConsoleScratch &s) {
	int &i = s.i;
	bbRef<Item> &it = s.it;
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
}

static void runGodmode(Game &g, ConsoleScratch &s) {
	std::string &StrTemp = s.StrTemp;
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
}

static void runRevive(Game &g, ConsoleScratch &s) {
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
}

static void runNoclip(Game &g, ConsoleScratch &s) {
	std::string &StrTemp = s.StrTemp;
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
}

static void runShowfps(Game &g, ConsoleScratch &s) {
	ShowFPS = !ShowFPS;
	CreateConsoleMsg("ShowFPS: " + bbStr(ShowFPS));
}

static void run096state(Game &g, ConsoleScratch &s) {
	bbRef<Npc> &n = s.n;
	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
		if (n->NPCtype == NPCtype096) {
			CreateConsoleMsg("SCP-096");
			CreateConsoleMsg("Position: " + bbStr(EntityX(n->obj)) + ", " + bbStr(EntityY(n->obj)) + ", " + bbStr(EntityZ(n->obj)));
			CreateConsoleMsg("Idle: " + bbStr(n->Idle));
			CreateConsoleMsg("State: " + bbStr(n->State));
			break;
		}
	}
	if (n == nullptr) CreateConsoleMsg("SCP-096 has not spawned."); // the loop ran to its end
}

static void runDebughud(Game &g, ConsoleScratch &s) {
	std::string &StrTemp = s.StrTemp;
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
}

static void runStopsound(Game &g, ConsoleScratch &s) {
	bbRef<Sound> &snd = s.snd;
	bbRef<Event> &e = s.e;
	int &i = s.i;
	for (snd = bbFirst<Sound>(); snd != nullptr; snd = bbAfter(snd)) {
		for (i = 0; i <= 31; i++) {
			if (snd->channels[i] != 0) {
				StopChannel(snd->channels[i]);
			}
		}
	}

	for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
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
}

static void runCamerafog(Game &g, ConsoleScratch &s) {
	std::string &args = s.args;
	args = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
	CameraFogNear = bbFloat(Piece(args, 1));
	CameraFogFar = bbFloat(Piece(args, 2));
	CreateConsoleMsg("Near set to: " + bbStr(CameraFogNear) + ", far set to: " + bbStr(CameraFogFar));
}

static void runGamma(Game &g, ConsoleScratch &s) {
	std::string &StrTemp = s.StrTemp;
	StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
	ScreenGamma = bbFloat(StrTemp);
	CreateConsoleMsg("Gamma set to " + bbStr(ScreenGamma));
}

static void runSpawn(Game &g, ConsoleScratch &s) {
	std::string &args = s.args;
	std::string &StrTemp2 = s.StrTemp2;
	std::string &StrTemp = s.StrTemp;
	args = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
	StrTemp = Piece(args, 1);
	StrTemp2 = Piece(args, 2);

	// Hacky fix for when the user doesn't input a second parameter.
	if (StrTemp != StrTemp2) {
		Console_SpawnNPC(StrTemp, StrTemp2);
	} else {
		Console_SpawnNPC(StrTemp);
	}
	// new Console Commands in SCP:CB 1.3 - ENDSHN
}

static void runInfinitestamina(Game &g, ConsoleScratch &s) {
	std::string &StrTemp = s.StrTemp;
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
}

static void runAsd2(Game &g, ConsoleScratch &s) {
	GodMode = 1;
	InfiniteStamina = 1;
	Curr173->Idle = 3.0f;
	Curr106->Idle = 1.0f;
	Curr106->State = 200000.0f;
	Contained106 = 1;
}

static void runToggleWarheadLever(Game &g, ConsoleScratch &s) {
	bbRef<Event> &e = s.e;
	for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
		if (e->EventName == "room2nuke") {
			e->EventState = float(bbEq(e->EventState, 0.0f));
			break;
		}
	}
}

static void runUnlockexits(Game &g, ConsoleScratch &s) {
	bbRef<Event> &e = s.e;
	std::string &StrTemp = s.StrTemp;
	StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

	if (StrTemp == "a") {
		for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
			if (e->EventName == "gateaentrance") {
				e->EventState3 = 1.0f;
				e->room->RoomDoors[1]->open = 1;
				break;
			}
		}
		CreateConsoleMsg("Gate A is now unlocked.");
	} else if (StrTemp == "b") {
		for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
			if (e->EventName == "exit1") {
				e->EventState3 = 1.0f;
				e->room->RoomDoors[4]->open = 1;
				break;
			}
		}
		CreateConsoleMsg("Gate B is now unlocked.");
	} else {
		for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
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
}

static void runKill(Game &g, ConsoleScratch &s) {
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
}

static void runPlaymusic(Game &g, ConsoleScratch &s) {
	std::string &StrTemp = s.StrTemp;
	// I think this might be broken since the FMod library streaming was added. -Mark
	// It was: MusicCHN holds the music stream, not a channel. The custom music now has its own channel,
	// and the stream stops while it plays (UpdateMusic starts the normal music again afterwards).
	int &customChn = game().music.customMusicChn;
	if (Instr(ConsoleInput, " ") != 0) {
		StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
	} else {
		StrTemp = "";
	}

	if (StrTemp != "" && FileType("SFX\\Music\\Custom\\" + StrTemp) != 1) {
		// v1.3.11 meant to fall back to the normal music when LoadSound_Strict below returned 0, but it never
		// does (it loads on the first play), so custom music stayed on and wrote two errors every frame.
		CreateConsoleMsg("Track not found.", 255, 150, 0);
		StrTemp = ""; // as without a track: custom music off, the normal music plays on
	}

	if (StrTemp != "") {
		PlayCustomMusic = 1;
		if (CustomMusic != 0) {
			FreeSound_Strict(CustomMusic);
			CustomMusic = 0;
		}
		if (customChn != 0) StopChannel(customChn);
		customChn = 0;
		SwitchMusicStream(66); // with PlayCustomMusic set: the stream stops, as after a fade to silence
		CustomMusic = LoadSound_Strict("SFX\\Music\\Custom\\" + StrTemp);
	} else {
		PlayCustomMusic = 0;
		if (CustomMusic != 0) {
			FreeSound_Strict(CustomMusic);
			CustomMusic = 0;
		}
		if (customChn != 0) StopChannel(customChn);
		customChn = 0;
	}
}

static void runTp(Game &g, ConsoleScratch &s) {
	bbRef<Npc> &n = s.n;
	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
		if (n->NPCtype == NPCtypeMTF) {
			if (n->MTFLeader == nullptr) {
				PositionEntity(Collider, EntityX(n->Collider), EntityY(n->Collider) + 5.0f, EntityZ(n->Collider));
				ResetEntity(Collider);
				break;
			}
		}
	}
}

static void runTele(Game &g, ConsoleScratch &s) {
	std::string &args = s.args;
	std::string &StrTemp2 = s.StrTemp2;
	std::string &StrTemp3 = s.StrTemp3;
	std::string &StrTemp = s.StrTemp;
	args = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
	StrTemp = Piece(args, 1, " ");
	StrTemp2 = Piece(args, 2, " ");
	StrTemp3 = Piece(args, 3, " ");
	PositionEntity(Collider, bbFloat(StrTemp), bbFloat(StrTemp2), bbFloat(StrTemp3));
	PositionEntity(Camera, bbFloat(StrTemp), bbFloat(StrTemp2), bbFloat(StrTemp3));
	ResetEntity(Collider);
	ResetEntity(Camera);
	CreateConsoleMsg("Teleported to coordinates (X|Y|Z): " + bbStr(EntityX(Collider)) + "|" + bbStr(EntityY(Collider)) + "|" + bbStr(EntityZ(Collider)));
}

static void runNotarget(Game &g, ConsoleScratch &s) {
	std::string &StrTemp = s.StrTemp;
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
}

static void runSpawnradio(Game &g, ConsoleScratch &s) {
	bbRef<Item> &it = s.it;
	it = CreateItem("Radio Transceiver", "fineradio", EntityX(Collider), EntityY(Camera, 1), EntityZ(Collider));
	EntityType(it->collider, HIT_ITEM);
	it->state = 101.0f;
}

static void runSpawnnvg(Game &g, ConsoleScratch &s) {
	bbRef<Item> &it = s.it;
	it = CreateItem("Night Vision Goggles", "nvgoggles", EntityX(Collider), EntityY(Camera, 1), EntityZ(Collider));
	EntityType(it->collider, HIT_ITEM);
	it->state = 1000.0f;
}

static void runSpawnpumpkin(Game &g, ConsoleScratch &s) {
	CreateConsoleMsg("What pumpkin?");
}

static void runSpawnnav(Game &g, ConsoleScratch &s) {
	bbRef<Item> &it = s.it;
	it = CreateItem("S-NAV Navigator Ultimate", "nav", EntityX(Collider), EntityY(Camera, 1), EntityZ(Collider));
	EntityType(it->collider, HIT_ITEM);
	it->state = 101.0f;
}

static void runTeleport173(Game &g, ConsoleScratch &s) {
	PositionEntity(Curr173->Collider, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
	ResetEntity(Curr173->Collider);
}

static void runSeteventstate(Game &g, ConsoleScratch &s) {
	std::string &args = s.args;
	std::string &StrTemp2 = s.StrTemp2;
	std::string &StrTemp3 = s.StrTemp3;
	bbRef<Event> &e = s.e;
	std::string &StrTemp = s.StrTemp;
	args = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
	StrTemp = Piece(args, 1, " ");
	StrTemp2 = Piece(args, 2, " ");
	StrTemp3 = Piece(args, 3, " ");
	int pl_room_found = 0;
	if (StrTemp == "" || StrTemp2 == "" || StrTemp3 == "") {
		CreateConsoleMsg("Too few parameters. This command requires 3.", 255, 150, 0);
	} else {
		for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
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
}

static void runSpawnparticles(Game &g, ConsoleScratch &s) {
	std::string &StrTemp = s.StrTemp;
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
}

static void runGiveachievement(Game &g, ConsoleScratch &s) {
	std::string &StrTemp = s.StrTemp;
	if (Instr(ConsoleInput, " ") != 0) {
		StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
	} else {
		StrTemp = "";
	}

	if (bbInt(StrTemp) >= 0 && bbInt(StrTemp) < kBaseAchievementCount) {
		Achievements(bbInt(StrTemp)) = 1;
		CreateConsoleMsg("Achievemt " + baseAchievement(bbInt(StrTemp)).title + " unlocked.");
	} else {
		CreateConsoleMsg("Achievement with ID " + bbStr(bbInt(StrTemp)) + " doesn't exist.", 255, 150, 0);
	}
}

static void run427state(Game &g, ConsoleScratch &s) {
	std::string &StrTemp = s.StrTemp;
	StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

	I_427->Timer = bbFloat(StrTemp) * 70.0f;
}

static void runTeleport106(Game &g, ConsoleScratch &s) {
	Curr106->State = 0.0f;
	Curr106->Idle = 0.0f;
}

static void runSetblinkeffect(Game &g, ConsoleScratch &s) {
	std::string &args = s.args;
	args = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
	BlinkEffect = bbFloat(Piece(args, 1));
	BlinkEffectTimer = bbFloat(Piece(args, 2));
	CreateConsoleMsg("Set BlinkEffect to: " + bbStr(BlinkEffect) + "and BlinkEffect timer: " + bbStr(BlinkEffectTimer));
}

static void runJorge(Game &g, ConsoleScratch &s) {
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
}

static void runMods(Game &g, ConsoleScratch &s) {
	const ModList &mods = game().mods;
	if (mods.active.empty() && mods.disabled.empty()) CreateConsoleMsg("No mods are installed.");
	for (const ModInfo &m : mods.active) {
		CreateConsoleMsg(m.id + ": " + m.name + (m.version.empty() ? "" : " " + m.version));
	}
	for (const ModInfo &m : mods.disabled) CreateConsoleMsg(m.id + " is disabled: " + m.disabledReason, 255, 150, 0);
}

static void registerCommands(core::Registry<ConsoleCommand> &reg) {
	content::add(reg, "help", {.run = runHelp});
	content::add(reg, "asd", {.run = runAsd});
	content::add(reg, "status", {.run = runStatus});
	content::add(reg, "camerapick", {.run = runCamerapick});
	content::add(reg, "hidedistance", {.run = runHidedistance});
	content::add(reg, "ending", {.run = runEnding});
	content::add(reg, "noclipspeed", {.run = runNoclipspeed});
	content::add(reg, "injure", {.run = runInjure});
	content::add(reg, "infect", {.run = runInfect});
	content::add(reg, "heal", {.run = runHeal});
	content::add(reg, "teleport", {.run = runTeleport});
	content::add(reg, "spawnitem", {.run = runSpawnitem});
	content::add(reg, "wireframe", {.run = runWireframe});
	content::add(reg, "173speed", {.run = run173speed});
	content::add(reg, "106speed", {.run = run106speed});
	content::add(reg, "173state", {.run = run173state});
	content::add(reg, "106state", {.run = run106state});
	content::add(reg, "reset096", {.run = runReset096});
	content::add(reg, "disable173", {.run = runDisable173});
	content::add(reg, "enable173", {.run = runEnable173});
	content::add(reg, "disable106", {.run = runDisable106});
	content::add(reg, "enable106", {.run = runEnable106});
	content::add(reg, "halloween", {.run = runHalloween});
	content::add(reg, "sanic", {.run = runSanic});
	content::add(reg, "scp-420-j", {.run = runScp420J});
	content::alias(reg, "420", "scp-420-j");
	content::alias(reg, "weed", "scp-420-j");
	content::add(reg, "godmode", {.run = runGodmode});
	content::alias(reg, "god", "godmode");
	content::add(reg, "revive", {.run = runRevive});
	content::alias(reg, "undead", "revive");
	content::alias(reg, "resurrect", "revive");
	content::add(reg, "noclip", {.run = runNoclip});
	content::alias(reg, "fly", "noclip");
	content::add(reg, "showfps", {.run = runShowfps});
	content::add(reg, "096state", {.run = run096state});
	content::add(reg, "debughud", {.run = runDebughud});
	content::add(reg, "stopsound", {.run = runStopsound});
	content::alias(reg, "stfu", "stopsound");
	content::add(reg, "camerafog", {.run = runCamerafog});
	content::add(reg, "gamma", {.run = runGamma});
	content::add(reg, "spawn", {.run = runSpawn});
	content::add(reg, "infinitestamina", {.run = runInfinitestamina});
	content::alias(reg, "infstam", "infinitestamina");
	content::add(reg, "asd2", {.run = runAsd2});
	content::add(reg, "toggle_warhead_lever", {.run = runToggleWarheadLever});
	content::add(reg, "unlockexits", {.run = runUnlockexits});
	content::add(reg, "kill", {.run = runKill});
	content::alias(reg, "suicide", "kill");
	content::add(reg, "playmusic", {.run = runPlaymusic});
	content::add(reg, "tp", {.run = runTp});
	content::add(reg, "tele", {.run = runTele});
	content::add(reg, "notarget", {.run = runNotarget});
	content::add(reg, "spawnradio", {.run = runSpawnradio});
	content::add(reg, "spawnnvg", {.run = runSpawnnvg});
	content::add(reg, "spawnpumpkin", {.run = runSpawnpumpkin});
	content::alias(reg, "pumpkin", "spawnpumpkin");
	content::add(reg, "spawnnav", {.run = runSpawnnav});
	content::add(reg, "teleport173", {.run = runTeleport173});
	content::add(reg, "seteventstate", {.run = runSeteventstate});
	content::add(reg, "spawnparticles", {.run = runSpawnparticles});
	content::add(reg, "giveachievement", {.run = runGiveachievement});
	content::add(reg, "427state", {.run = run427state});
	content::add(reg, "teleport106", {.run = runTeleport106});
	content::add(reg, "setblinkeffect", {.run = runSetblinkeffect});
	content::add(reg, "jorge", {.run = runJorge});
	content::add(reg, "mods", {.run = runMods});
}

void content::registerConsole(Registries &reg) {
	registerCommands(reg.console);
	registerHelp(reg.console); // after the commands: a help page goes on the entry of its command
}
