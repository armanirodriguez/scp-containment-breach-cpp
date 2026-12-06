#include "game.h"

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
	Game &g = game(); // what the console handlers receive
	int inBar = 0, inBox = 0, mouseScroll = 0, c = 0, sf = 0, b = 0, t = 0;
	std::string texname, args, StrTemp2, StrTemp3;
	bbRef<ItemTemplate> itt;
	bbRef<Npc> n;
	bbRef<Sound> snd;
	bbRef<Event> e;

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
		bbRef<Event> ev;
		bbRef<Room> r;
		bbRef<Item> it;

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

			if (core::coverage::on()) core::coverage::hit("console", Lower(StrTemp));
			if (std::string sel = Lower(StrTemp); sel == "help") {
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

			} else if (sel == "asd") {
				WireFrame(1);
				WireframeState = 1;
				GodMode = 1;
				NoClip = 1;
				CameraFogNear = 15.0f;
				CameraFogFar = 20.0f;
			} else if (sel == "status") {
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
			} else if (sel == "camerapick") {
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
			} else if (sel == "hidedistance") {
				HideDistance = bbFloat(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				CreateConsoleMsg("Hidedistance set to " + bbStr(HideDistance));
			} else if (sel == "ending") {
				SelectedEnding = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				KillTimer = -0.1f;
				// EndingTimer = -0.1
			} else if (sel == "noclipspeed") {
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

				NoClipSpeed = bbFloat(StrTemp);
			} else if (sel == "injure") {
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

				Injuries = bbFloat(StrTemp);
			} else if (sel == "infect") {
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

				Infect = bbFloat(StrTemp);
			} else if (sel == "heal") {
				Injuries = 0.0f;
				Bloodloss = 0.0f;
			} else if (sel == "teleport") {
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
			} else if (sel == "spawnitem") {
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
			} else if (sel == "wireframe") {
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
			} else if (sel == "173speed") {
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				Curr173->Speed = bbFloat(StrTemp);
				CreateConsoleMsg("173's speed set to " + StrTemp);
			} else if (sel == "106speed") {
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				Curr106->Speed = bbFloat(StrTemp);
				CreateConsoleMsg("106's speed set to " + StrTemp);
			} else if (sel == "173state") {
				CreateConsoleMsg("SCP-173");
				CreateConsoleMsg("Position: " + bbStr(EntityX(Curr173->obj)) + ", " + bbStr(EntityY(Curr173->obj)) + ", " + bbStr(EntityZ(Curr173->obj)));
				CreateConsoleMsg("Idle: " + bbStr(Curr173->Idle));
				CreateConsoleMsg("State: " + bbStr(Curr173->State));
			} else if (sel == "106state") {
				CreateConsoleMsg("SCP-106");
				CreateConsoleMsg("Position: " + bbStr(EntityX(Curr106->obj)) + ", " + bbStr(EntityY(Curr106->obj)) + ", " + bbStr(EntityZ(Curr106->obj)));
				CreateConsoleMsg("Idle: " + bbStr(Curr106->Idle));
				CreateConsoleMsg("State: " + bbStr(Curr106->State));
			} else if (sel == "reset096") {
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
			} else if (sel == "disable173") {
				Curr173->Idle = 3.0f; // This phenominal comment is brought to you by PolyFox. His absolute wisdom in this fatigue of knowledge brought about a new era of 173 state checks.
				HideEntity(Curr173->obj);
				HideEntity(Curr173->Collider);
			} else if (sel == "enable173") {
				Curr173->Idle = 0.0f;
				ShowEntity(Curr173->obj);
				ShowEntity(Curr173->Collider);
			} else if (sel == "disable106") {
				Curr106->Idle = 1.0f;
				Curr106->State = 200000.0f;
				Contained106 = 1;
			} else if (sel == "enable106") {
				Curr106->Idle = 0.0f;
				Contained106 = 0;
				ShowEntity(Curr106->Collider);
				ShowEntity(Curr106->obj);
			} else if (sel == "halloween") {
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
			} else if (sel == "sanic") {
				SuperMan = !SuperMan;
				if (SuperMan == 1) {
					CreateConsoleMsg("GOTTA GO FAST");
				} else {
					CreateConsoleMsg("WHOA SLOW DOWN");
				}
			} else if (sel == "scp-420-j" || sel == "420" || sel == "weed") {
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
			} else if (sel == "godmode" || sel == "god") {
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
			} else if (sel == "revive" || sel == "undead" || sel == "resurrect") {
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
			} else if (sel == "noclip" || sel == "fly") {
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
			} else if (sel == "showfps") {
				ShowFPS = !ShowFPS;
				CreateConsoleMsg("ShowFPS: " + bbStr(ShowFPS));
			} else if (sel == "096state") {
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
			} else if (sel == "debughud") {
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
			} else if (sel == "stopsound" || sel == "stfu") {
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
			} else if (sel == "camerafog") {
				args = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				CameraFogNear = bbFloat(Piece(args, 1));
				CameraFogFar = bbFloat(Piece(args, 2));
				CreateConsoleMsg("Near set to: " + bbStr(CameraFogNear) + ", far set to: " + bbStr(CameraFogFar));
			} else if (sel == "gamma") {
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				ScreenGamma = bbFloat(StrTemp);
				CreateConsoleMsg("Gamma set to " + bbStr(ScreenGamma));
			} else if (sel == "spawn") {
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
			} else if (sel == "infinitestamina" || sel == "infstam") {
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
			} else if (sel == "asd2") {
				GodMode = 1;
				InfiniteStamina = 1;
				Curr173->Idle = 3.0f;
				Curr106->Idle = 1.0f;
				Curr106->State = 200000.0f;
				Contained106 = 1;
			} else if (sel == "toggle_warhead_lever") {
				for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
					if (e->EventName == "room2nuke") {
						e->EventState = float(bbEq(e->EventState, 0.0f));
						break;
					}
				}
			} else if (sel == "unlockexits") {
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
			} else if (sel == "kill" || sel == "suicide") {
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
			} else if (sel == "playmusic") {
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
			} else if (sel == "tp") {
				for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
					if (n->NPCtype == NPCtypeMTF) {
						if (n->MTFLeader == nullptr) {
							PositionEntity(Collider, EntityX(n->Collider), EntityY(n->Collider) + 5.0f, EntityZ(n->Collider));
							ResetEntity(Collider);
							break;
						}
					}
				}
			} else if (sel == "tele") {
				args = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				StrTemp = Piece(args, 1, " ");
				StrTemp2 = Piece(args, 2, " ");
				StrTemp3 = Piece(args, 3, " ");
				PositionEntity(Collider, bbFloat(StrTemp), bbFloat(StrTemp2), bbFloat(StrTemp3));
				PositionEntity(Camera, bbFloat(StrTemp), bbFloat(StrTemp2), bbFloat(StrTemp3));
				ResetEntity(Collider);
				ResetEntity(Camera);
				CreateConsoleMsg("Teleported to coordinates (X|Y|Z): " + bbStr(EntityX(Collider)) + "|" + bbStr(EntityY(Collider)) + "|" + bbStr(EntityZ(Collider)));
			} else if (sel == "notarget") {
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
			} else if (sel == "spawnradio") {
				it = CreateItem("Radio Transceiver", "fineradio", EntityX(Collider), EntityY(Camera, 1), EntityZ(Collider));
				EntityType(it->collider, HIT_ITEM);
				it->state = 101.0f;
			} else if (sel == "spawnnvg") {
				it = CreateItem("Night Vision Goggles", "nvgoggles", EntityX(Collider), EntityY(Camera, 1), EntityZ(Collider));
				EntityType(it->collider, HIT_ITEM);
				it->state = 1000.0f;
			} else if (sel == "spawnpumpkin" || sel == "pumpkin") {
				CreateConsoleMsg("What pumpkin?");
			} else if (sel == "spawnnav") {
				it = CreateItem("S-NAV Navigator Ultimate", "nav", EntityX(Collider), EntityY(Camera, 1), EntityZ(Collider));
				EntityType(it->collider, HIT_ITEM);
				it->state = 101.0f;
			} else if (sel == "teleport173") {
				PositionEntity(Curr173->Collider, EntityX(Collider), EntityY(Collider) + 0.2f, EntityZ(Collider));
				ResetEntity(Curr173->Collider);
			} else if (sel == "seteventstate") {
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
			} else if (sel == "spawnparticles") {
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
			} else if (sel == "giveachievement") {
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
			} else if (sel == "427state") {
				StrTemp = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));

				I_427->Timer = bbFloat(StrTemp) * 70.0f;
			} else if (sel == "teleport106") {
				Curr106->State = 0.0f;
				Curr106->Idle = 0.0f;
			} else if (sel == "setblinkeffect") {
				args = Lower(Right(ConsoleInput, Len(ConsoleInput) - Instr(ConsoleInput, " ")));
				BlinkEffect = bbFloat(Piece(args, 1));
				BlinkEffectTimer = bbFloat(Piece(args, 2));
				CreateConsoleMsg("Set BlinkEffect to: " + bbStr(BlinkEffect) + "and BlinkEffect timer: " + bbStr(BlinkEffectTimer));
			} else if (sel == "jorge") {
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
			} else if (sel == "mods") {
				const ModList &mods = game().mods;
				if (mods.active.empty() && mods.disabled.empty()) CreateConsoleMsg("No mods are installed.");
				for (const ModInfo &m : mods.active) {
					CreateConsoleMsg(m.id + ": " + m.name + (m.version.empty() ? "" : " " + m.version));
				}
				for (const ModInfo &m : mods.disabled) CreateConsoleMsg(m.id + " is disabled: " + m.disabledReason, 255, 150, 0);
			} else {
				CreateConsoleMsg("Command not found.", 255, 0, 0);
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
