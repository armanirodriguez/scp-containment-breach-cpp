#include "game.h"

// -------------------------------------------------------------------------------------------------------

bbRef<Screens> SelectedScreen;

bbRef<Screens> CreateScreen(float x, float y, float z, std::string imgpath, bbRef<Rooms> r) {
	bbRef<Screens> s;
	s = bbNew<Screens>();
	s->obj = CreatePivot();
	EntityPickMode(s->obj, 1);
	EntityRadius(s->obj, 0.1f);

	PositionEntity(s->obj, x, y, z);
	s->imgpath = imgpath;
	s->room = r;
	EntityParent(s->obj, r->obj);

	return s;
}

void UpdateScreens() {
	bbRef<Screens> s;
	if (SelectedScreen != nullptr) return;
	if (SelectedDoor != nullptr) return;

	for (s = bbFirst<Screens>(); s != nullptr; s = bbAfter(s)) {
		if (s->room == PlayerRoom) {
			if (EntityDistance(Collider, s->obj) < 1.2f) {
				EntityPick(Camera, 1.2f);
				if (PickedEntity() == s->obj && s->imgpath != "") {
					DrawHandIcon = 1;
					if (MouseUp1) {
						SelectedScreen = s;
						s->img = LoadImage_Strict("GFX\\screens\\" + s->imgpath);
						s->img = ResizeImage2(s->img, bbInt(float(ImageWidth(s->img)) * MenuScale), bbInt(float(ImageHeight(s->img)) * MenuScale));
						MaskImage(s->img, 255, 0, 255);
						PlaySound_Strict(ButtonSFX);
						MouseUp1 = 0;
					}
				}
			}
		}
	}
}
