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
			ConsoleScratch s{c, sf, b, t, texname, args, StrTemp2, StrTemp3, itt, n, snd, e, StrTemp, temp, i, ev, r, it};
			if (const ConsoleCommand *cmd = g.reg.console.find(Lower(StrTemp)); cmd != nullptr && cmd->run) {
				cmd->run(g, s);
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
