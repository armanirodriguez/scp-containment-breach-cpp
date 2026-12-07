#include "game.h"
#include "content/register_base.h"

// Item use hooks (docs/ARCHITECTURE.md 7.7): the S-NAV navigators.
// extract.py moves them here from the selected-item chain of DrawGUI (ui/hud.cpp) with
// tools/refactor/jobs/M29/use_navigator.json. Each handler is the body of its branch, token for token.

static UseResult useNavigator(core::Ref<Item> &item, Game &g, HudScratch &s) {
	int &width = s.width;
	int &height = s.height;
	int &x1 = s.x1;
	int &y1 = s.y1;
	int &x3 = s.x3;
	int &y3 = s.y3;
	bbRef<Npc> &np = s.np;
	float &dist = s.dist;
	int &x = s.x;
	int &y = s.y;
	int &i = s.i;
	float &yawvalue = s.yawvalue;
	float &x2 = s.x2;
	float &y2 = s.y2;
	float &z2 = s.z2;
	int &xtemp = s.xtemp;
	int &ytemp = s.ytemp;
	bbRef<Event> &e = s.e;

	if (SelectedItem->itemtemplate->img == 0) {
		SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);
		MaskImage(SelectedItem->itemtemplate->img, 255, 0, 255);
	}

	if (SelectedItem->state <= 100.0f) SelectedItem->state = Max(0.0f, SelectedItem->state - FPSfactor * 0.005f);

	x = bbInt(float(GraphicWidth) - float(ImageWidth(SelectedItem->itemtemplate->img)) * 0.5f + 20.0f);
	y = bbInt(float(GraphicHeight) - float(ImageHeight(SelectedItem->itemtemplate->img)) * 0.4f - 85.0f);
	width = 287;
	height = 256;

	int PlayerX = 0, PlayerZ = 0;

	DrawImage(SelectedItem->itemtemplate->img, x - (ImageWidth(SelectedItem->itemtemplate->img) >> 1), y - (ImageHeight(SelectedItem->itemtemplate->img) >> 1) + 85);

	AASetFont(Font3);

	int NavWorks = 1;
	if (PlayerRoom->roomTemplate->Name == "pocketdimension" || PlayerRoom->roomTemplate->Name == "dimension1499") {
		NavWorks = 0;
	} else if (PlayerRoom->roomTemplate->Name == "room860") {
		for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
			if (e->EventName == "room860") {
				if (bbEq(e->EventState, 1.0f)) {
					NavWorks = 0;
				}
				break;
			}
		}
	}

	if (!NavWorks) {
		if (MilliSecs2() % 1000 > 300) {
			Color(200, 0, 0);
			AAText(x, y + (height >> 1) - 80, "ERROR 06", 1);
			AAText(x, y + (height >> 1) - 60, "LOCATION UNKNOWN", 1);
		}
	} else {
		if ((SelectedItem->state > 0.0f) & (Rnd(CoffinDistance + 15.0f) > 1.0f || PlayerRoom->roomTemplate->Name != "coffin")) {
			PlayerX = bbInt(Floor((EntityX(PlayerRoom->obj) + 8.0f) / 8.0f + 0.5f));
			PlayerZ = bbInt(Floor((EntityZ(PlayerRoom->obj) + 8.0f) / 8.0f + 0.5f));

			SetBuffer(ImageBuffer(NavBG));
			int xx = x - (ImageWidth(SelectedItem->itemtemplate->img) >> 1);
			int yy = y - (ImageHeight(SelectedItem->itemtemplate->img) >> 1) + 85;
			DrawImage(SelectedItem->itemtemplate->img, xx, yy);

			x = bbInt(float(x - 12) + std::fmod(EntityX(Collider) - 4.0f + 8.0f, 8.0f) * 3.0f);
			y = bbInt(float(y + 12) - std::fmod(EntityZ(Collider) - 4.0f + 8.0f, 8.0f) * 3.0f);
			for (x2 = Max(0.0f, float(PlayerX - 6)); x2 <= Min(float(MapWidth), float(PlayerX + 6)); x2 += 1.0f) {
				for (z2 = Max(0.0f, float(PlayerZ - 6)); z2 <= Min(float(MapHeight), float(PlayerZ + 6)); z2 += 1.0f) {
					if ((CoffinDistance > 16.0f) | (Rnd(16.0f) < CoffinDistance)) {
						if (MapTemp(bbInt(x2), bbInt(z2)) > 0 && (MapFound(bbInt(x2), bbInt(z2)) > 0 || SelectedItem->itemtemplate->name == "S-NAV 310 Navigator" || SelectedItem->itemtemplate->name == "S-NAV Navigator Ultimate")) {
							int drawx = bbInt(float(x) + (float(PlayerX - 1) - x2) * 24.0f), drawy = bbInt(float(y) - (float(PlayerZ - 1) - z2) * 24.0f);

							if (x2 + 1.0f <= double(MapWidth)) {
								if (MapTemp(bbInt(x2 + 1.0f), bbInt(z2)) == 0) {
									DrawImage(NavImages(3), drawx - 12, drawy - 12);
								}
							} else {
								DrawImage(NavImages(3), drawx - 12, drawy - 12);
							}
							if (x2 - 1.0f >= 0.0f) {
								if (MapTemp(bbInt(x2 - 1.0f), bbInt(z2)) == 0) {
									DrawImage(NavImages(1), drawx - 12, drawy - 12);
								}
							} else {
								DrawImage(NavImages(1), drawx - 12, drawy - 12);
							}
							if (z2 - 1.0f >= 0.0f) {
								if (MapTemp(bbInt(x2), bbInt(z2 - 1.0f)) == 0) {
									DrawImage(NavImages(0), drawx - 12, drawy - 12);
								}
							} else {
								DrawImage(NavImages(0), drawx - 12, drawy - 12);
							}
							if (z2 + 1.0f <= double(MapHeight)) {
								if (MapTemp(bbInt(x2), bbInt(z2 + 1.0f)) == 0) {
									DrawImage(NavImages(2), drawx - 12, drawy - 12);
								}
							} else {
								DrawImage(NavImages(2), drawx - 12, drawy - 12);
							}
						}
					}
				}
			}

			SetBuffer(BackBuffer());
			DrawImageRect(NavBG, xx + 80, yy + 70, xx + 80, yy + 70, 270, 230);
			Color(30, 30, 30);
			if (SelectedItem->itemtemplate->name == "S-NAV Navigator") Color(100, 0, 0);
			Rect(xx + 80, yy + 70, 270, 230, 0);

			x = bbInt(float(GraphicWidth) - float(ImageWidth(SelectedItem->itemtemplate->img)) * 0.5f + 20.0f);
			y = bbInt(float(GraphicHeight) - float(ImageHeight(SelectedItem->itemtemplate->img)) * 0.4f - 85.0f);

			if (SelectedItem->itemtemplate->name == "S-NAV Navigator") {
				Color(100, 0, 0);
			} else {
				Color(30, 30, 30);
			}
			if (MilliSecs2() % 1000 > 300) {
				if (SelectedItem->itemtemplate->name != "S-NAV 310 Navigator" && SelectedItem->itemtemplate->name != "S-NAV Navigator Ultimate") {
					AAText(x - (width >> 1) + 10, y - (height >> 1) + 10, "MAP DATABASE OFFLINE");
				}

				yawvalue = EntityYaw(Collider) - 90.0f;
				x1 = bbInt(float(x) + Cos(yawvalue) * 6.0f);
				y1 = bbInt(float(y) - Sin(yawvalue) * 6.0f);
				x2 = float(x) + Cos(yawvalue - 140.0f) * 5.0f;
				y2 = float(y) - Sin(yawvalue - 140.0f) * 5.0f;
				x3 = bbInt(float(x) + Cos(yawvalue + 140.0f) * 5.0f);
				y3 = bbInt(float(y) - Sin(yawvalue + 140.0f) * 5.0f);

				Line(x1, y1, bbInt(x2), bbInt(y2));
				Line(x1, y1, x3, y3);
				Line(bbInt(x2), bbInt(y2), x3, y3);
			}

			int SCPs_found = 0;
			if ((SelectedItem->itemtemplate->name == "S-NAV Navigator Ultimate") & (MilliSecs2() % 600 < 400)) {
				if (Curr173 != nullptr) {
					dist = EntityDistance(Camera, Curr173->obj);
					dist = Ceil(dist / 8.0f) * 8.0f;
					if (dist < 8.0f * 4.0f) {
						Color(100, 0, 0);
						Oval(bbInt(float(x) - dist * 3.0f), bbInt(float(y - 7) - dist * 3.0f), bbInt(dist * 3.0f * 2.0f), bbInt(dist * 3.0f * 2.0f), 0);
						AAText(x - (width >> 1) + 10, y - (height >> 1) + 30, "SCP-173");
						SCPs_found++;
					}
				}
				if (Curr106 != nullptr) {
					dist = EntityDistance(Camera, Curr106->obj);
					if (dist < 8.0f * 4.0f) {
						Color(100, 0, 0);
						Oval(bbInt(float(x) - dist * 1.5f), bbInt(float(y - 7) - dist * 1.5f), bbInt(dist * 3.0f), bbInt(dist * 3.0f), 0);
						AAText(x - (width >> 1) + 10, y - (height >> 1) + 30 + 20 * SCPs_found, "SCP-106");
						SCPs_found++;
					}
				}
				if (Curr096 != nullptr) {
					dist = EntityDistance(Camera, Curr096->obj);
					if (dist < 8.0f * 4.0f) {
						Color(100, 0, 0);
						Oval(bbInt(float(x) - dist * 1.5f), bbInt(float(y - 7) - dist * 1.5f), bbInt(dist * 3.0f), bbInt(dist * 3.0f), 0);
						AAText(x - (width >> 1) + 10, y - (height >> 1) + 30 + 20 * SCPs_found, "SCP-096");
						SCPs_found++;
					}
				}
				for (np = bbFirst<Npc>(); np != nullptr; np = bbAfter(np)) {
					if (np->NPCtype == NPCtype049) {
						dist = EntityDistance(Camera, np->obj);
						if (dist < 8.0f * 4.0f) {
							if (!np->HideFromNVG) {
								Color(100, 0, 0);
								Oval(bbInt(float(x) - dist * 1.5f), bbInt(float(y - 7) - dist * 1.5f), bbInt(dist * 3.0f), bbInt(dist * 3.0f), 0);
								AAText(x - (width >> 1) + 10, y - (height >> 1) + 30 + 20 * SCPs_found, "SCP-049");
								SCPs_found++;
							}
						}
						break;
					}
				}
				if (PlayerRoom->roomTemplate->Name == "coffin") {
					if (CoffinDistance < 8.0f) {
						dist = Rnd(4.0f, 8.0f);
						Color(100, 0, 0);
						Oval(bbInt(float(x) - dist * 1.5f), bbInt(float(y - 7) - dist * 1.5f), bbInt(dist * 3.0f), bbInt(dist * 3.0f), 0);
						AAText(x - (width >> 1) + 10, y - (height >> 1) + 30 + 20 * SCPs_found, "SCP-895");
					}
				}
			}

			Color(30, 30, 30);
			if (SelectedItem->itemtemplate->name == "S-NAV Navigator") Color(100, 0, 0);
			if (SelectedItem->state <= 100.0f) {
				// AAText (x - width/2 + 10, y - height/2 + 10, "BATTERY")
				// xtemp = x - width/2 + 10
				// ytemp = y - height/2 + 30
				// Line xtemp, ytemp, xtemp+20, ytemp
				// Line xtemp, ytemp+100, xtemp+20, ytemp+100
				// Line xtemp, ytemp, xtemp, ytemp+100
				// Line xtemp+20, ytemp, xtemp+20, ytemp+100
				//
				// AASetFont Font4
				// For i = 1 To Ceil(SelectedItem\state / 10.0)
				//	AAText (xtemp+11, ytemp+i*10-26, "-", True)
				//	;Rect(x - width/2, y+i*15, 40 - i * 6, 5, Ceil(SelectedItem\state / 20.0) > 4 - i)
				// Next
				// AASetFont Font3

				xtemp = x - (width >> 1) + 196;
				ytemp = y - (height >> 1) + 10;
				Rect(xtemp, ytemp, 80, 20, 0);

				for (i = 1; i <= bbInt(Ceil(SelectedItem->state / 10.0f)); i++) {
					DrawImage(NavImages(4), xtemp + i * 8 - 6, ytemp + 4);
				}

				AASetFont(Font3);
			}
		}
	}
	// new Items in SCP:CB 1.3
	return UseResult::Next;
}

static void registerNavigator(core::Registry<ItemKind> &reg) {
	content::add(reg, "navigator", {.use = useNavigator});
	content::add(reg, "nav", {.use = useNavigator});
}

void content::registerItemsNavigator(Registries &reg) {
	registerNavigator(reg.itemKinds);
}
