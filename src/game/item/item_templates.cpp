#include "game.h"

#include <algorithm>
#include <charconv>
#include <set>

bbRef<ItemTemplate> CreateItemTemplate(std::string name, std::string tempname, std::string objpath, std::string invimgpath, std::string imgpath, float scale, std::string texturepath, std::string invimgpath2, int Anim, int texflags) {
	bbRef<ItemTemplate> it2;
	bbRef<ItemTemplate> it = bbNew<ItemTemplate>();
	int n = 0;

	// if another item shares the same object, copy it
	for (it2 = bbFirst<ItemTemplate>(); it2 != nullptr; it2 = bbAfter(it2)) {
		if (it2->objpath == objpath && it2->obj != 0) {
			it->obj = CopyEntity(it2->obj);
			it->parentobjpath = it2->objpath;
			break;
		}
	}

	if (it->obj == 0) { // it\obj = LoadMesh(objpath)
		if (Anim != 0) {
			it->obj = LoadAnimMesh_Strict(objpath);
			it->isAnim = 1;
		} else {
			it->obj = LoadMesh_Strict(objpath);
			it->isAnim = 0;
		}
		it->objpath = objpath;
	}
	it->objpath = objpath;

	int texture = 0;

	if (texturepath != "") {
		for (it2 = bbFirst<ItemTemplate>(); it2 != nullptr; it2 = bbAfter(it2)) {
			if (it2->texpath == texturepath && it2->tex != 0) {
				texture = it2->tex;
				break;
			}
		}
		if (texture == 0) { // : DebugLog texturepath
			texture = LoadTexture_Strict(texturepath, texflags);
			it->texpath = texturepath;
		}
		EntityTexture(it->obj, texture);
		it->tex = texture;
	}

	it->scale = scale;
	ScaleEntity(it->obj, scale, scale, scale, 1);

	// if another item shares the same object, copy it
	for (it2 = bbFirst<ItemTemplate>(); it2 != nullptr; it2 = bbAfter(it2)) {
		if (it2->invimgpath == invimgpath && it2->invimg != 0) {
			it->invimg = it2->invimg; // CopyImage()
			if (it2->invimg2 != 0) {
				it->invimg2 = it2->invimg2; // CopyImage()
			}
			break;
		}
	}
	if (it->invimg == 0) {
		it->invimg = LoadImage_Strict(invimgpath);
		it->invimgpath = invimgpath;
		MaskImage(it->invimg, 255, 0, 255);
	}

	if (invimgpath2 != "") {
		if (it->invimg2 == 0) {
			it->invimg2 = LoadImage_Strict(invimgpath2);
			MaskImage(it->invimg2, 255, 0, 255);
		}
	} else {
		it->invimg2 = 0;
	}

	it->imgpath = imgpath;

	// If imgpath<>"" Then
	//	it\img=LoadImage(imgpath)
	//
	//	;DebugLog imgpath
	//
	//	If it\img<>0 Then ResizeImage(it\img, ImageWidth(it\img) * MenuScale, ImageHeight(it\img) * MenuScale)
	// EndIf

	it->tempname = tempname;
	it->name = name;

	it->sound = 1;

	HideEntity(it->obj);

	return it;
}

void InitItemTemplates() {
	bbRef<ItemTemplate> it, it2;

	it = CreateItemTemplate("Some SCP-420-J", "420", "GFX\\items\\420.x", "GFX\\items\\INV420.jpg", "", 0.0005f);
	it->sound = 2;

	CreateItemTemplate("Level 1 Key Card", "key1", "GFX\\items\\keycard.x", "GFX\\items\\INVkey1.jpg", "", 0.0004f, "GFX\\items\\keycard1.jpg");
	CreateItemTemplate("Level 2 Key Card", "key2", "GFX\\items\\keycard.x", "GFX\\items\\INVkey2.jpg", "", 0.0004f, "GFX\\items\\keycard2.jpg");
	CreateItemTemplate("Level 3 Key Card", "key3", "GFX\\items\\keycard.x", "GFX\\items\\INVkey3.jpg", "", 0.0004f, "GFX\\items\\keycard3.jpg");
	CreateItemTemplate("Level 4 Key Card", "key4", "GFX\\items\\keycard.x", "GFX\\items\\INVkey4.jpg", "", 0.0004f, "GFX\\items\\keycard4.jpg");
	CreateItemTemplate("Level 5 Key Card", "key5", "GFX\\items\\keycard.x", "GFX\\items\\INVkey5.jpg", "", 0.0004f, "GFX\\items\\keycard5.jpg");
	CreateItemTemplate("Playing Card", "misc", "GFX\\items\\keycard.x", "GFX\\items\\INVcard.jpg", "", 0.0004f, "GFX\\items\\card.jpg");
	CreateItemTemplate("Mastercard", "misc", "GFX\\items\\keycard.x", "GFX\\items\\INVmastercard.jpg", "", 0.0004f, "GFX\\items\\mastercard.jpg");
	CreateItemTemplate("Key Card Omni", "key6", "GFX\\items\\keycard.x", "GFX\\items\\INVkeyomni.jpg", "", 0.0004f, "GFX\\items\\keycardomni.jpg");

	it = CreateItemTemplate("SCP-860", "scp860", "GFX\\items\\key.b3d", "GFX\\items\\INVkey.jpg", "", 0.001f);
	it->sound = 3;

	it = CreateItemTemplate("Document SCP-079", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc079.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-895", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc895.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-860", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc860.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-860-1", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc8601.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("SCP-093 Recovered Materials", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc093rm.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-106", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc106.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Dr. Allok's Note", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc106_2.jpg", 0.0025f);
	it->sound = 0;
	it = CreateItemTemplate("Recall Protocol RP-106-N", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\docRP.jpg", 0.0025f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-682", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc682.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-173", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc173.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-372", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc372.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-049", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc049.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-096", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc096.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-008", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc008.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-012", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc012.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-500", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc500.png", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-714", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc714.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-513", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc513.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-035", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc035.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("SCP-035 Addendum", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc035ad.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-939", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc939.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-966", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc966.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-970", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc970.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-1048", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc1048.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-1123", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc1123.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-1162", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc1162.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document SCP-1499", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc1499.png", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Incident Report SCP-1048-A", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc1048a.jpg", 0.003f);
	it->sound = 0;

	// A child's drawing until room3pit1048 picks one at random. It was doc1048.jpg, the SCP-1048 document, which a
	// Drawing from SCP-1162 or from a game loaded from the menu showed.
	it = CreateItemTemplate("Drawing", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\1048\\1048_1.jpg", 0.003f);
	it->sound = 0;

	it = CreateItemTemplate("Leaflet", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\leaflet.jpg", 0.003f, "GFX\\items\\notetexture.jpg");
	it->sound = 0;

	it = CreateItemTemplate("Dr. L's Note", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVnote.jpg", "GFX\\items\\docL1.jpg", 0.0025f, "GFX\\items\\notetexture.jpg");
	it->sound = 0;
	it = CreateItemTemplate("Dr L's Note", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVnote.jpg", "GFX\\items\\docL2.jpg", 0.0025f, "GFX\\items\\notetexture.jpg");
	it->sound = 0;
	it = CreateItemTemplate("Blood-stained Note", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVnote.jpg", "GFX\\items\\docL3.jpg", 0.0025f, "GFX\\items\\notetexture.jpg");
	it->sound = 0;
	it = CreateItemTemplate("Dr. L's Burnt Note", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVbn.jpg", "GFX\\items\\docL4.jpg", 0.0025f, "GFX\\items\\BurntNoteTexture.jpg");
	it->sound = 0;
	it = CreateItemTemplate("Dr L's Burnt Note", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVbn.jpg", "GFX\\items\\docL5.jpg", 0.0025f, "GFX\\items\\BurntNoteTexture.jpg");
	it->sound = 0;
	it = CreateItemTemplate("Scorched Note", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVbn.jpg", "GFX\\items\\docL6.jpg", 0.0025f, "GFX\\items\\BurntNoteTexture.jpg");
	it->sound = 0;

	it = CreateItemTemplate("Journal Page", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\docGonzales.jpg", 0.0025f);
	it->sound = 0;

	it = CreateItemTemplate("Log #1", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\f4.jpg", 0.004f, "GFX\\items\\f4.jpg");
	it->sound = 0;
	it = CreateItemTemplate("Log #2", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\f5.jpg", 0.004f, "GFX\\items\\f4.jpg");
	it->sound = 0;
	it = CreateItemTemplate("Log #3", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\f6.jpg", 0.004f, "GFX\\items\\f4.jpg");
	it->sound = 0;

	it = CreateItemTemplate("Strange Note", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVnote.jpg", "GFX\\items\\docStrange.jpg", 0.0025f, "GFX\\items\\notetexture.jpg");
	it->sound = 0;

	it = CreateItemTemplate("Nuclear Device Document", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\docNDP.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Class D Orientation Leaflet", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\docORI.jpg", 0.003f);
	it->sound = 0;

	it = CreateItemTemplate("Note from Daniel", "paper", "GFX\\items\\note.x", "GFX\\items\\INVnote2.jpg", "GFX\\items\\docdan.jpg", 0.0025f);
	it->sound = 0;

	it = CreateItemTemplate("Burnt Note", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVbn.jpg", "GFX\\items\\bn.it", 0.003f, "GFX\\items\\BurntNoteTexture.jpg");
	it->img = BurntNote;
	it->sound = 0;

	it = CreateItemTemplate("Mysterious Note", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVnote.jpg", "GFX\\items\\sn.it", 0.003f, "GFX\\items\\notetexture.jpg");
	it->sound = 0;

	it = CreateItemTemplate("Mobile Task Forces", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\docMTF.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Security Clearance Levels", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\docSC.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Object Classes", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\docOBJC.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Document", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\docRAND3.jpg", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Addendum: 5/14 Test Log", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVnote.jpg", "GFX\\items\\docRAND2.jpg", 0.003f, "GFX\\items\\notetexture.jpg");
	it->sound = 0;
	it = CreateItemTemplate("Notification", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVnote.jpg", "GFX\\items\\docRAND1.jpg", 0.003f, "GFX\\items\\notetexture.jpg");
	it->sound = 0;
	it = CreateItemTemplate("Incident Report SCP-106-0204", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\docIR106.jpg", 0.003f);
	it->sound = 0;

	it = CreateItemTemplate("Ballistic Vest", "vest", "GFX\\items\\vest.x", "GFX\\items\\INVvest.jpg", "", 0.02f, "GFX\\items\\Vest.png");
	it->sound = 2;
	it = CreateItemTemplate("Heavy Ballistic Vest", "finevest", "GFX\\items\\vest.x", "GFX\\items\\INVvest.jpg", "", 0.022f, "GFX\\items\\Vest.png");
	it->sound = 2;
	it = CreateItemTemplate("Bulky Ballistic Vest", "veryfinevest", "GFX\\items\\vest.x", "GFX\\items\\INVvest.jpg", "", 0.025f, "GFX\\items\\Vest.png");
	it->sound = 2;

	it = CreateItemTemplate("Hazmat Suit", "hazmatsuit", "GFX\\items\\hazmat.b3d", "GFX\\items\\INVhazmat.jpg", "", 0.013f);
	it->sound = 2;
	it = CreateItemTemplate("Hazmat Suit", "hazmatsuit2", "GFX\\items\\hazmat.b3d", "GFX\\items\\INVhazmat.jpg", "", 0.013f);
	it->sound = 2;
	it = CreateItemTemplate("Heavy Hazmat Suit", "hazmatsuit3", "GFX\\items\\hazmat.b3d", "GFX\\items\\INVhazmat.jpg", "", 0.013f);
	it->sound = 2;

	it = CreateItemTemplate("cup", "cup", "GFX\\items\\cup.x", "GFX\\items\\INVcup.jpg", "", 0.04f);
	it->sound = 2;

	it = CreateItemTemplate("Empty Cup", "emptycup", "GFX\\items\\cup.x", "GFX\\items\\INVcup.jpg", "", 0.04f);
	it->sound = 2;

	it = CreateItemTemplate("SCP-500-01", "scp500", "GFX\\items\\pill.b3d", "GFX\\items\\INVpill.jpg", "", 0.0001f);
	it->sound = 2;
	EntityColor(it->obj, 255.0f, 0.0f, 0.0f);

	it = CreateItemTemplate("First Aid Kit", "firstaid", "GFX\\items\\firstaid.x", "GFX\\items\\INVfirstaid.jpg", "", 0.05f);
	it = CreateItemTemplate("Small First Aid Kit", "finefirstaid", "GFX\\items\\firstaid.x", "GFX\\items\\INVfirstaid.jpg", "", 0.03f);
	it = CreateItemTemplate("Blue First Aid Kit", "firstaid2", "GFX\\items\\firstaid.x", "GFX\\items\\INVfirstaid2.jpg", "", 0.03f, "GFX\\items\\firstaidkit2.jpg");
	it = CreateItemTemplate("Strange Bottle", "veryfinefirstaid", "GFX\\items\\eyedrops.b3d", "GFX\\items\\INVbottle.jpg", "", 0.002f, "GFX\\items\\bottle.jpg");

	it = CreateItemTemplate("Gas Mask", "gasmask", "GFX\\items\\gasmask.b3d", "GFX\\items\\INVgasmask.jpg", "", 0.02f);
	it->sound = 2;
	it = CreateItemTemplate("Gas Mask", "supergasmask", "GFX\\items\\gasmask.b3d", "GFX\\items\\INVgasmask.jpg", "", 0.021f);
	it->sound = 2;
	it = CreateItemTemplate("Heavy Gas Mask", "gasmask3", "GFX\\items\\gasmask.b3d", "GFX\\items\\INVgasmask.jpg", "", 0.021f);
	it->sound = 2;

	it = CreateItemTemplate("Origami", "misc", "GFX\\items\\origami.b3d", "GFX\\items\\INVorigami.jpg", "", 0.003f);
	it->sound = 0;

	CreateItemTemplate("Electronical components", "misc", "GFX\\items\\electronics.x", "GFX\\items\\INVelectronics.jpg", "", 0.0011f);

	it = CreateItemTemplate("Metal Panel", "scp148", "GFX\\items\\metalpanel.x", "GFX\\items\\INVmetalpanel.jpg", "", RoomScale);
	it->sound = 2;
	it = CreateItemTemplate("SCP-148 Ingot", "scp148ingot", "GFX\\items\\scp148.x", "GFX\\items\\INVscp148.jpg", "", RoomScale);
	it->sound = 2;

	CreateItemTemplate("S-NAV 300 Navigator", "nav", "GFX\\items\\navigator.x", "GFX\\items\\INVnavigator.jpg", "GFX\\items\\navigator.png", 0.0008f);
	CreateItemTemplate("S-NAV Navigator", "nav", "GFX\\items\\navigator.x", "GFX\\items\\INVnavigator.jpg", "GFX\\items\\navigator.png", 0.0008f);
	CreateItemTemplate("S-NAV Navigator Ultimate", "nav", "GFX\\items\\navigator.x", "GFX\\items\\INVnavigator.jpg", "GFX\\items\\navigator.png", 0.0008f);
	CreateItemTemplate("S-NAV 310 Navigator", "nav", "GFX\\items\\navigator.x", "GFX\\items\\INVnavigator.jpg", "GFX\\items\\navigator.png", 0.0008f);

	CreateItemTemplate("Radio Transceiver", "radio", "GFX\\items\\radio.x", "GFX\\items\\INVradio.jpg", "GFX\\items\\radioHUD.png", 1.0f); // 0.0010)
	CreateItemTemplate("Radio Transceiver", "fineradio", "GFX\\items\\radio.x", "GFX\\items\\INVradio.jpg", "GFX\\items\\radioHUD.png", 1.0f);
	CreateItemTemplate("Radio Transceiver", "veryfineradio", "GFX\\items\\radio.x", "GFX\\items\\INVradio.jpg", "GFX\\items\\radioHUD.png", 1.0f);
	CreateItemTemplate("Radio Transceiver", "18vradio", "GFX\\items\\radio.x", "GFX\\items\\INVradio.jpg", "GFX\\items\\radioHUD.png", 1.02f);

	it = CreateItemTemplate("Cigarette", "cigarette", "GFX\\items\\420.x", "GFX\\items\\INV420.jpg", "", 0.0004f);
	it->sound = 2;

	it = CreateItemTemplate("Joint", "420s", "GFX\\items\\420.x", "GFX\\items\\INV420.jpg", "", 0.0004f);
	it->sound = 2;

	it = CreateItemTemplate("Smelly Joint", "420s", "GFX\\items\\420.x", "GFX\\items\\INV420.jpg", "", 0.0004f);
	it->sound = 2;

	it = CreateItemTemplate("Severed Hand", "hand", "GFX\\items\\severedhand.b3d", "GFX\\items\\INVhand.jpg", "", 0.04f);
	it->sound = 2;
	it = CreateItemTemplate("Black Severed Hand", "hand2", "GFX\\items\\severedhand.b3d", "GFX\\items\\INVhand2.jpg", "", 0.04f, "GFX\\items\\shand2.png");
	it->sound = 2;

	CreateItemTemplate("9V Battery", "bat", "GFX\\items\\Battery\\Battery.x", "GFX\\items\\Battery\\INVbattery9v.jpg", "", 0.008f);
	CreateItemTemplate("18V Battery", "18vbat", "GFX\\items\\Battery\\Battery.x", "GFX\\items\\Battery\\INVbattery18v.jpg", "", 0.01f, "GFX\\items\\Battery\\Battery 18V.jpg");
	CreateItemTemplate("Strange Battery", "killbat", "GFX\\items\\Battery\\Battery.x", "GFX\\items\\Battery\\INVbattery22900.jpg", "", 0.01f, "GFX\\items\\Battery\\Strange Battery.jpg");

	CreateItemTemplate("Eyedrops", "fineeyedrops", "GFX\\items\\eyedrops.b3d", "GFX\\items\\INVeyedrops.jpg", "", 0.0012f, "GFX\\items\\eyedrops.jpg");
	CreateItemTemplate("Eyedrops", "supereyedrops", "GFX\\items\\eyedrops.b3d", "GFX\\items\\INVeyedrops.jpg", "", 0.0012f, "GFX\\items\\eyedrops.jpg");
	CreateItemTemplate("ReVision Eyedrops", "eyedrops", "GFX\\items\\eyedrops.b3d", "GFX\\items\\INVeyedrops.jpg", "", 0.0012f, "GFX\\items\\eyedrops.jpg");
	CreateItemTemplate("RedVision Eyedrops", "eyedrops", "GFX\\items\\eyedrops.b3d", "GFX\\items\\INVeyedropsred.jpg", "", 0.0012f, "GFX\\items\\eyedropsred.jpg");

	it = CreateItemTemplate("SCP-714", "scp714", "GFX\\items\\scp714.b3d", "GFX\\items\\INV714.jpg", "", 0.3f);
	it->sound = 3;

	it = CreateItemTemplate("SCP-1025", "scp1025", "GFX\\items\\scp1025.b3d", "GFX\\items\\INV1025.jpg", "", 0.1f);
	it->sound = 0;

	it = CreateItemTemplate("SCP-513", "scp513", "GFX\\items\\513.x", "GFX\\items\\INV513.jpg", "", 0.1f);
	it->sound = 2;

	// BoH items

	it = CreateItemTemplate("Clipboard", "clipboard", "GFX\\items\\clipboard.b3d", "GFX\\items\\INVclipboard.jpg", "", 0.003f, "", "GFX\\items\\INVclipboard2.jpg", 1);

	it = CreateItemTemplate("SCP-1123", "1123", "GFX\\items\\HGIB_Skull1.b3d", "GFX\\items\\inv1123.jpg", "", 0.015f);
	it->sound = 2;

	// it = CreateItemTemplate("Document SCP-1074", "paper", "GFX\items\paper.x", "GFX\items\INVpaper.jpg", "GFX\items\doc1074.jpg", 0.003) : it\sound = 0
	// it = CreateItemTemplate("SCP-1074 Containment Notice", "paper", "GFX\items\paper.x", "GFX\items\INVpaper.jpg", "GFX\items\doc_arce.jpg", 0.003) : it\sound = 0

	it = CreateItemTemplate("Night Vision Goggles", "supernv", "GFX\\items\\NVG.b3d", "GFX\\items\\INVsupernightvision.jpg", "", 0.02f);
	it->sound = 2;
	it = CreateItemTemplate("Night Vision Goggles", "nvgoggles", "GFX\\items\\NVG.b3d", "GFX\\items\\INVnightvision.jpg", "", 0.02f);
	it->sound = 2;
	it = CreateItemTemplate("Night Vision Goggles", "finenvgoggles", "GFX\\items\\NVG.b3d", "GFX\\items\\INVveryfinenightvision.jpg", "", 0.02f);
	it->sound = 2;

	it = CreateItemTemplate("Syringe", "syringe", "GFX\\items\\Syringe\\syringe.b3d", "GFX\\items\\Syringe\\inv.png", "", 0.005f);
	it->sound = 2;
	it = CreateItemTemplate("Syringe", "finesyringe", "GFX\\items\\Syringe\\syringe.b3d", "GFX\\items\\Syringe\\inv.png", "", 0.005f);
	it->sound = 2;
	it = CreateItemTemplate("Syringe", "veryfinesyringe", "GFX\\items\\Syringe\\syringe.b3d", "GFX\\items\\Syringe\\inv.png", "", 0.005f);
	it->sound = 2;

	// .........

	// new Items in SCP:CB 1.3 - ENDSHN
	it = CreateItemTemplate("SCP-1499", "scp1499", "GFX\\items\\SCP-1499.b3d", "GFX\\items\\INVscp1499.jpg", "", 0.023f);
	it->sound = 2;
	it = CreateItemTemplate("SCP-1499", "super1499", "GFX\\items\\SCP-1499.b3d", "GFX\\items\\INVscp1499.jpg", "", 0.023f);
	it->sound = 2;
	CreateItemTemplate("Emily Ross' Badge", "badge", "GFX\\items\\badge.x", "GFX\\items\\INVbadge.jpg", "GFX\\items\\badge1.jpg", 0.0001f, "GFX\\items\\badge1_tex.jpg");
	it = CreateItemTemplate("Lost Key", "key", "GFX\\items\\key.b3d", "GFX\\items\\INV1162_1.jpg", "", 0.001f, "GFX\\items\\key2.png", "", 0, 1 + 2 + 8);
	it->sound = 3;
	it = CreateItemTemplate("Disciplinary Hearing DH-S-4137-17092", "oldpaper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\dh.s", 0.003f);
	it->sound = 0;
	it = CreateItemTemplate("Coin", "coin", "GFX\\items\\key.b3d", "GFX\\items\\INVcoin.jpg", "", 0.0005f, "GFX\\items\\coin.png", "", 0, 1 + 2 + 8);
	it->sound = 3;
	it = CreateItemTemplate("Movie Ticket", "ticket", "GFX\\items\\key.b3d", "GFX\\items\\INVticket.jpg", "GFX\\items\\ticket.png", 0.002f, "GFX\\items\\tickettexture.png", "", 0, 1 + 2 + 8);
	it->sound = 0;
	CreateItemTemplate("Old Badge", "badge", "GFX\\items\\badge.x", "GFX\\items\\INVoldbadge.jpg", "GFX\\items\\badge2.png", 0.0001f, "GFX\\items\\badge2_tex.png", "", 0, 1 + 2 + 8);

	it = CreateItemTemplate("Quarter", "25ct", "GFX\\items\\key.b3d", "GFX\\items\\INVcoin.jpg", "", 0.0005f, "GFX\\items\\coin.png", "", 0, 1 + 2 + 8);
	it->sound = 3;
	it = CreateItemTemplate("Wallet", "wallet", "GFX\\items\\wallet.b3d", "GFX\\items\\INVwallet.jpg", "", 0.0005f, "", "", 1);
	it->sound = 2;

	CreateItemTemplate("SCP-427", "scp427", "GFX\\items\\427.b3d", "GFX\\items\\INVscp427.jpg", "", 0.001f);
	it = CreateItemTemplate("Upgraded pill", "scp500death", "GFX\\items\\pill.b3d", "GFX\\items\\INVpill.jpg", "", 0.0001f);
	it->sound = 2;
	EntityColor(it->obj, 255.0f, 0.0f, 0.0f);
	it = CreateItemTemplate("Pill", "pill", "GFX\\items\\pill.b3d", "GFX\\items\\INVpillwhite.jpg", "", 0.0001f);
	it->sound = 2;
	EntityColor(it->obj, 255.0f, 255.0f, 255.0f);

	it = CreateItemTemplate("Sticky Note", "paper", "GFX\\items\\note.x", "GFX\\items\\INVnote2.jpg", "GFX\\items\\note682.jpg", 0.0025f);
	it->sound = 0;
	it = CreateItemTemplate("The Modular Site Project", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\docMSP.jpg", 0.003f);
	it->sound = 0;

	it = CreateItemTemplate("Research Sector-02 Scheme", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\docmap.jpg", 0.003f);
	it->sound = 0;

	it = CreateItemTemplate("Document SCP-427", "paper", "GFX\\items\\paper.x", "GFX\\items\\INVpaper.jpg", "GFX\\items\\doc427.jpg", 0.003f);
	it->sound = 0;

	for (it = bbFirst<ItemTemplate>(); it != nullptr; it = bbAfter(it)) {
		if (it->tex != 0) {
			if (it->texpath != "") {
				for (it2 = bbFirst<ItemTemplate>(); it2 != nullptr; it2 = bbAfter(it2)) {
					if (it2 != it && it2->tex == it->tex) {
						it2->tex = 0;
					}
				}
			}
			FreeTexture(it->tex);
			it->tex = 0;
		}
	}
}

std::vector<ItemTemplateSpec> parseItemTemplates(std::string_view text, std::string &error) {
	const auto trim = [](std::string_view s) {
		const size_t first = s.find_first_not_of(" \t\r");
		if (first == std::string_view::npos) return std::string_view{};
		return s.substr(first, s.find_last_not_of(" \t\r") - first + 1);
	};
	// The whole value is the number, read as from_chars reads it: a float rounds once, like a literal.
	const auto number = [](std::string_view s, auto &out) {
		const auto [end, ec] = std::from_chars(s.data(), s.data() + s.size(), out);
		return ec == std::errc{} && end == s.data() + s.size();
	};

	std::vector<ItemTemplateSpec> specs;
	std::set<std::string, std::less<>> sections, keys; // keys: those the current section has given
	std::string problem;
	int lineNo = 0, problemLine = 0, sectionLine = 0;
	// The keys without a default; on a problem, problemLine is the section's line.
	const auto complete = [&] {
		for (std::string_view key : {"name", "tempname", "model", "invimg", "scale"}) {
			if (!keys.contains(key)) {
				problem = "the section that starts here has no " + std::string(key);
				problemLine = sectionLine;
				return false;
			}
		}
		return true;
	};

	for (size_t pos = 0; pos < text.size() && problem.empty();) {
		const size_t end = std::min(text.find('\n', pos), text.size());
		const std::string_view line = trim(text.substr(pos, end - pos));
		pos = end + 1;
		problemLine = ++lineNo;
		if (line.empty() || line.front() == ';') continue;

		if (line.front() == '[') {
			if (line.back() != ']') {
				problem = "a section name must end with ]";
			} else if (specs.empty() || complete()) {
				if (!sections.emplace(line.substr(1, line.size() - 2)).second) {
					problem = "the section " + std::string(line) + " is there twice";
				} else {
					specs.emplace_back();
					keys.clear();
					sectionLine = lineNo;
				}
			}
			continue;
		}

		const size_t eq = line.find('=');
		if (eq == std::string_view::npos) {
			problem = "a line must be [section], key = value or a ; comment";
			continue;
		}
		if (specs.empty()) {
			problem = "a key before the first section";
			continue;
		}
		const std::string_view key = trim(line.substr(0, eq)), value = trim(line.substr(eq + 1));
		ItemTemplateSpec &s = specs.back();
		bool ok = true;
		if (key == "name")
			s.name = value;
		else if (key == "tempname")
			s.tempname = value;
		else if (key == "model")
			s.model = value;
		else if (key == "invimg")
			s.invimg = value;
		else if (key == "img")
			s.img = value;
		else if (key == "scale")
			ok = number(value, s.scale);
		else if (key == "tex")
			s.tex = value;
		else if (key == "invimg2")
			s.invimg2 = value;
		else if (key == "anim")
			ok = number(value, s.anim);
		else if (key == "texflags")
			ok = number(value, s.texflags);
		else if (key == "sound")
			ok = number(value, s.sound);
		else if (key == "color") { // r, g, b: three numbers with commas between them
			s.color.clear();
			for (std::string_view rest = value; ok;) {
				const size_t comma = rest.find(',');
				ok = number(trim(rest.substr(0, comma)), s.color.emplace_back());
				if (comma == std::string_view::npos) break;
				rest.remove_prefix(comma + 1);
			}
			ok = ok && s.color.size() == 3;
		} else {
			problem = "unknown key " + std::string(key);
			continue;
		}
		if (!ok)
			problem = "the value of " + std::string(key) + " is not " + (key == "color" ? "r, g, b" : "a number");
		else if (!keys.emplace(key).second)
			problem = "the key " + std::string(key) + " is there twice";
	}
	if (problem.empty() && !specs.empty()) complete();
	if (problem.empty()) return specs;
	error = "line " + bbStr(problemLine) + ": " + problem;
	return {};
}
