#include "game.h"
#include "content/register_base.h"

// Item use hooks (docs/ARCHITECTURE.md 7.7): the documents, key cards and badges, which the player looks at.
// extract.py moves them here from the selected-item chain of DrawGUI (ui/hud.cpp) with
// tools/refactor/jobs/M29/use_documents.json. Each handler is the body of its branch, token for token.

static UseResult useKey1(core::Ref<Item> &item, Game &g, HudScratch &s) {
	DrawImage(SelectedItem->itemtemplate->invimg, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->invimg) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->invimg) >> 1));
	return UseResult::Next;
}

static UseResult usePaper(core::Ref<Item> &item, Game &g, HudScratch &s) {
	int &temp = s.temp;
	if (SelectedItem->itemtemplate->img == 0) {
		if (SelectedItem->itemtemplate->name == "Burnt Note") {
			SelectedItem->itemtemplate->img = LoadImage_Strict("GFX\\items\\bn.it");
			SetBuffer(ImageBuffer(SelectedItem->itemtemplate->img));
			Color(0, 0, 0);
			AAText(277, 469, bbStr(AccessCode), 1, 1);
			Color(255, 255, 255);
			SetBuffer(BackBuffer());
		} else if (SelectedItem->itemtemplate->name == "Document SCP-372") {
			SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);
			SelectedItem->itemtemplate->img = ResizeImage2(SelectedItem->itemtemplate->img, bbInt(float(ImageWidth(SelectedItem->itemtemplate->img)) * MenuScale), bbInt(float(ImageHeight(SelectedItem->itemtemplate->img)) * MenuScale));

			SetBuffer(ImageBuffer(SelectedItem->itemtemplate->img));
			Color(37, 45, 137);
			AASetFont(Font5);
			temp = AccessCode * 3 % 10000;
			if (temp < 1000) temp += 1000;
			AAText(bbInt(383.0f * MenuScale), bbInt(734.0f * MenuScale), bbStr(temp), 1, 1);
			Color(255, 255, 255);
			SetBuffer(BackBuffer());
		} else if (SelectedItem->itemtemplate->name == "Movie Ticket") {
			// don't resize because it messes up the masking
			SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);

			if (bbEq(SelectedItem->state, 0.0f)) {
				Msg = Chr(34) + "Hey, I remember this movie!" + Chr(34);
				MsgTimer = 700.0f;
				PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\NostalgiaCancer" + bbStr(Rand(1, 5)) + ".ogg"));
				SelectedItem->state = 1.0f;
			}
		} else {
			SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);
			SelectedItem->itemtemplate->img = ResizeImage2(SelectedItem->itemtemplate->img, bbInt(float(ImageWidth(SelectedItem->itemtemplate->img)) * MenuScale), bbInt(float(ImageHeight(SelectedItem->itemtemplate->img)) * MenuScale));
		}

		MaskImage(SelectedItem->itemtemplate->img, 255, 0, 255);
	}

	DrawImage(SelectedItem->itemtemplate->img, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->img) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->img) >> 1));
	return UseResult::Next;
}

static UseResult useBadge(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (SelectedItem->itemtemplate->img == 0) {
		SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);
		// SelectedItem\itemtemplate\img = ResizeImage2(SelectedItem\itemtemplate\img, ImageWidth(SelectedItem\itemtemplate\img) * MenuScale, ImageHeight(SelectedItem\itemtemplate\img) * MenuScale)

		MaskImage(SelectedItem->itemtemplate->img, 255, 0, 255);
	}

	DrawImage(SelectedItem->itemtemplate->img, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->img) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->img) >> 1));

	if (bbEq(SelectedItem->state, 0.0f)) {
		PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\NostalgiaCancer" + bbStr(Rand(6, 10)) + ".ogg"));
		if (SelectedItem->itemtemplate->name == "Old Badge") {
			Msg = Chr(34) + "Huh? This guy looks just like me!" + Chr(34);
			MsgTimer = 700.0f;
		}

		SelectedItem->state = 1.0f;
	}
	return UseResult::Next;
}

static UseResult useOldpaper(core::Ref<Item> &item, Game &g, HudScratch &s) {
	if (SelectedItem->itemtemplate->img == 0) {
		SelectedItem->itemtemplate->img = LoadImage_Strict(SelectedItem->itemtemplate->imgpath);
		SelectedItem->itemtemplate->img = ResizeImage2(SelectedItem->itemtemplate->img, bbInt(float(ImageWidth(SelectedItem->itemtemplate->img)) * MenuScale), bbInt(float(ImageHeight(SelectedItem->itemtemplate->img)) * MenuScale));

		MaskImage(SelectedItem->itemtemplate->img, 255, 0, 255);
	}

	DrawImage(SelectedItem->itemtemplate->img, (GraphicWidth >> 1) - (ImageWidth(SelectedItem->itemtemplate->img) >> 1), (GraphicHeight >> 1) - (ImageHeight(SelectedItem->itemtemplate->img) >> 1));

	if (bbEq(SelectedItem->state, 0.0f)) {
		if (SelectedItem->itemtemplate->name == "Disciplinary Hearing DH-S-4137-17092") {
			BlurTimer = 1000.0f;

			Msg = Chr(34) + "Why does this seem so familiar?" + Chr(34);
			MsgTimer = 700.0f;
			PlaySound_Strict(LoadTempSound("SFX\\SCP\\1162\\NostalgiaCancer" + bbStr(Rand(6, 10)) + ".ogg"));
			SelectedItem->state = 1.0f;
		}
	}
	return UseResult::Next;
}

static void registerDocuments(core::Registry<ItemKind> &reg) {
	content::add(reg, "key1", {.use = useKey1});
	content::add(reg, "key2", {.use = useKey1});
	content::add(reg, "key3", {.use = useKey1});
	content::add(reg, "key4", {.use = useKey1});
	content::add(reg, "key5", {.use = useKey1});
	content::add(reg, "key6", {.use = useKey1});
	content::add(reg, "keyomni", {.use = useKey1});
	content::add(reg, "scp860", {.use = useKey1});
	content::add(reg, "hand", {.use = useKey1});
	content::add(reg, "hand2", {.use = useKey1});
	content::add(reg, "25ct", {.use = useKey1});
	content::add(reg, "paper", {.use = usePaper});
	content::add(reg, "ticket", {.use = usePaper});
	content::add(reg, "badge", {.use = useBadge});
	content::add(reg, "oldpaper", {.use = useOldpaper});
}

void content::registerItemsDocuments(Registries &reg) {
	registerDocuments(reg.itemKinds);
}
