// Machine-translated from Items.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

int BurntNote;
int ItemAmount;
bbArray<bbRef<Items>> Inventory;
int InvSelect; bbRef<Items> SelectedItem;

bbRef<Items> ClosestItem;

int LastItemID;

bbRef<ItemTemplates> CreateItemTemplate(std::string name, std::string tempname, std::string objpath, std::string invimgpath, std::string imgpath, float scale, std::string texturepath, std::string invimgpath2, int Anim, int texflags) {
	bbRef<ItemTemplates> it2;
	bbRef<ItemTemplates> it = bbNew<ItemTemplates>();
	int n = 0;

	// if another item shares the same object, copy it
	for (it2 = bbFirst<ItemTemplates>(); it2 != nullptr; it2 = bbAfter(it2)) {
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
		for (it2 = bbFirst<ItemTemplates>(); it2 != nullptr; it2 = bbAfter(it2)) {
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
	for (it2 = bbFirst<ItemTemplates>(); it2 != nullptr; it2 = bbAfter(it2)) {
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
	bbRef<ItemTemplates> it, it2;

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

	for (it = bbFirst<ItemTemplates>(); it != nullptr; it = bbAfter(it)) {
		if (it->tex != 0) {
			if (it->texpath != "") {
				for (it2 = bbFirst<ItemTemplates>(); it2 != nullptr; it2 = bbAfter(it2)) {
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

bbRef<Items> CreateItem(std::string name, std::string tempname, float x, float y, float z, int r, int g, int b, float a, int invSlots) {
	CatchErrors("Uncaught (CreateItem)");

	bbRef<Items> i = bbNew<Items>();
	bbRef<ItemTemplates> it;

	name = Lower(name);
	tempname = Lower(tempname);

	for (it = bbFirst<ItemTemplates>(); it != nullptr; it = bbAfter(it)) {
		if (Lower(it->name) == name) {
			if (Lower(it->tempname) == tempname) {
				i->itemtemplate = it;
				i->collider = CreatePivot();
				EntityRadius(i->collider, 0.01f);
				EntityPickMode(i->collider, 1, 0);
				i->model = CopyEntity(it->obj, i->collider);
				i->name = it->name;
				ShowEntity(i->collider);
				ShowEntity(i->model);
			}
		}
	}

	i->WontColl = 0;

	if (i->itemtemplate == nullptr) RuntimeError("Item template not found (" + name + ", " + tempname + ")");

	ResetEntity(i->collider);
	PositionEntity(i->collider, x, y, z, 1);
	RotateEntity(i->collider, 0.0f, float(Rand(360)), 0.0f);
	i->dist = EntityDistance(Collider, i->collider);
	i->DropSpeed = 0.0f;

	if (tempname == "cup") {
		i->r = r;
		i->g = g;
		i->b = b;
		i->a = a;

		int liquid = CopyEntity(LiquidObj);
		ScaleEntity(liquid, i->itemtemplate->scale, i->itemtemplate->scale, i->itemtemplate->scale, 1);
		PositionEntity(liquid, EntityX(i->collider, 1), EntityY(i->collider, 1), EntityZ(i->collider, 1));
		EntityParent(liquid, i->model);
		EntityColor(liquid, float(r), float(g), float(b));

		if (a < 0.0f) {
			EntityFX(liquid, 1);
			EntityAlpha(liquid, bbAbs(a));
		} else {
			EntityAlpha(liquid, bbAbs(a));
		}

		EntityShininess(liquid, 1.0f);
	}

	i->invimg = i->itemtemplate->invimg;
	if (tempname == "clipboard" && invSlots == 0) {
		invSlots = 10;
		SetAnimTime(i->model, 17.0f);
		i->invimg = i->itemtemplate->invimg2;
	} else if (tempname == "wallet" && invSlots == 0) {
		invSlots = 10;
		SetAnimTime(i->model, 0.0f);
	}

	i->invSlots = invSlots;

	i->ID = LastItemID + 1;
	LastItemID = i->ID;

	CatchErrors("CreateItem");
	return i;
}

void RemoveItem(bbRef<Items> i) {
	CatchErrors("Uncaught (RemoveItem)");
	int n = 0;
	FreeEntity(i->model);
	FreeEntity(i->collider);
	i->collider = 0;

	for (n = 0; n <= MaxItemAmount - 1; n++) {
		if (Inventory(n) == i) {
			DebugLog("Removed " + i->itemtemplate->name + " from slot " + bbStr(n));
			Inventory(n) = nullptr;
			ItemAmount--;
			break;
		}
	}
	if (SelectedItem == i) {
		if (SelectedItem->itemtemplate->tempname == "nvgoggles" || SelectedItem->itemtemplate->tempname == "supernv") {
			WearingNightVision = 0;
		} else if (SelectedItem->itemtemplate->tempname == "gasmask" || SelectedItem->itemtemplate->tempname == "supergasmask" || SelectedItem->itemtemplate->tempname == "gasmask2" || SelectedItem->itemtemplate->tempname == "gasmask3") {
			WearingGasMask = 0;
		} else if (SelectedItem->itemtemplate->tempname == "vest" || SelectedItem->itemtemplate->tempname == "finevest" || SelectedItem->itemtemplate->tempname == "veryfinevest") {
			WearingVest = 0;
		} else if (SelectedItem->itemtemplate->tempname == "hazmatsuit" || SelectedItem->itemtemplate->tempname == "hazmatsuit2" || SelectedItem->itemtemplate->tempname == "hazmatsuit3") {
			WearingHazmat = 0;
		} else if (SelectedItem->itemtemplate->tempname == "scp714") {
			Wearing714 = 0;
		} else if (SelectedItem->itemtemplate->tempname == "scp1499" || SelectedItem->itemtemplate->tempname == "super1499") {
			Wearing1499 = 0;
		} else if (SelectedItem->itemtemplate->tempname == "scp427") {
			I_427->Using = 0;
		}

		SelectedItem = nullptr;
	}
	if (i->itemtemplate->img != 0) {
		FreeImage(i->itemtemplate->img);
		i->itemtemplate->img = 0;
	}
	bbDelete(i);

	CatchErrors("RemoveItem");
}

// Ends the effect of a worn item that left the inventory without being dropped (SCP-1162 and SCP-970 take a random
// slot; RemoveItem only resets the selected item, and a worn one never is), unless one of its kind is still carried.
// Not part of RemoveItem: the save loaders remove every item after reading the Wearing flags.
void UnwearMissingItems() {
	auto carried = [](const std::string &tempname) {
		for (int n = 0; n <= MaxItemAmount - 1; n++) {
			if (Inventory(n) != nullptr && Inventory(n)->itemtemplate->tempname == tempname) return true;
		}
		return false;
	};
	const char *gasMask[] = {"", "gasmask", "supergasmask", "gasmask3"};
	const char *hazmat[] = {"", "hazmatsuit", "hazmatsuit2", "hazmatsuit3"};
	const char *vest[] = {"", "vest", "finevest"};
	const char *nvg[] = {"", "nvgoggles", "supernv", "finenvgoggles"};
	const char *scp1499[] = {"", "scp1499", "super1499"};
	if (WearingGasMask >= 1 && WearingGasMask <= 3 && !carried(gasMask[WearingGasMask])) WearingGasMask = 0;
	if (WearingHazmat >= 1 && WearingHazmat <= 3 && !carried(hazmat[WearingHazmat])) WearingHazmat = 0;
	if (WearingVest >= 1 && WearingVest <= 2 && !carried(vest[WearingVest])) WearingVest = 0;
	if (WearingNightVision >= 1 && WearingNightVision <= 3 && !carried(nvg[WearingNightVision])) {
		CameraFogFar = StoredCameraFogFar;
		WearingNightVision = 0;
	}
	if (Wearing1499 >= 1 && Wearing1499 <= 2 && !carried(scp1499[Wearing1499])) Wearing1499 = 0;
	if (Wearing714 == 1 && !carried("scp714")) Wearing714 = 0;
	if (I_427->Using == 1 && !carried("scp427")) I_427->Using = 0;
}

void UpdateItems() {
	float ed = 0.0f;
	CatchErrors("Uncaught (UpdateItems)");
	int n = 0;
	bbRef<Items> i, i2;
	float xtemp = 0.0f, ytemp = 0.0f, ztemp = 0.0f;
	int temp = 0;
	bbRef<NPCs> np;
	int pick = 0;

	int HideDist = bbInt(HideDistance * 0.5f);
	int deletedItem = 0;

	ClosestItem = nullptr;
	for (i = bbFirst<Items>(); i != nullptr; i = bbAfter(i)) {
		i->Dropped = 0;

		if (!i->Picked) {
			if (i->disttimer < double(MilliSecs2())) {
				i->dist = EntityDistance(Camera, i->collider);
				i->disttimer = float(MilliSecs2() + 700);
				if (i->dist < double(HideDist)) ShowEntity(i->collider);
			}

			if (i->dist < double(HideDist)) {
				ShowEntity(i->collider);

				if (i->dist < 1.2f) {
					if (ClosestItem == nullptr) {
						if (EntityInView(i->model, Camera)) {
							if (EntityVisible(i->collider, Camera)) {
								ClosestItem = i;
							}
						}
					} else if ((ClosestItem == i) | (i->dist < EntityDistance(Camera, ClosestItem->collider))) {
						if (EntityInView(i->model, Camera)) {
							if (EntityVisible(i->collider, Camera)) {
								ClosestItem = i;
							}
						}
					}
				}

				if (EntityCollided(i->collider, HIT_MAP)) {
					i->DropSpeed = 0.0f;
					i->xspeed = 0.0f;
					i->zspeed = 0.0f;
				} else {
					if (ShouldEntitiesFall) {
						pick = LinePick(EntityX(i->collider), EntityY(i->collider), EntityZ(i->collider), 0.0f, -10.0f, 0.0f);
						if (pick) {
							i->DropSpeed -= 0.0004f * FPSfactor;
							TranslateEntity(i->collider, i->xspeed * FPSfactor, i->DropSpeed * FPSfactor, i->zspeed * FPSfactor);
							if (i->WontColl) ResetEntity(i->collider);
						} else {
							i->DropSpeed = 0.0f;
							i->xspeed = 0.0f;
							i->zspeed = 0.0f;
						}
					} else {
						i->DropSpeed = 0.0f;
						i->xspeed = 0.0f;
						i->zspeed = 0.0f;
					}
				}

				if (i->dist < float(HideDist) * 0.2f) {
					for (i2 = bbFirst<Items>(); i2 != nullptr; i2 = bbAfter(i2)) {
						if (i != i2 && !i2->Picked && i2->dist < float(HideDist) * 0.2f) {
							xtemp = EntityX(i2->collider, 1) - EntityX(i->collider, 1);
							ytemp = EntityY(i2->collider, 1) - EntityY(i->collider, 1);
							ztemp = EntityZ(i2->collider, 1) - EntityZ(i->collider, 1);

							ed = xtemp * xtemp + ztemp * ztemp;
							if (ed < 0.07f && bbAbs(ytemp) < 0.25f) {
								// items are too close together, push away
								if (PlayerRoom->RoomTemplate->Name != "room2storage") {
									xtemp *= 0.07f - ed;
									ztemp *= 0.07f - ed;

									while (bbAbs(xtemp) + bbAbs(ztemp) < 0.001f) {
										xtemp += Rnd(-0.002f, 0.002f);
										ztemp += Rnd(-0.002f, 0.002f);
									}

									TranslateEntity(i2->collider, xtemp, 0.0f, ztemp);
									TranslateEntity(i->collider, -xtemp, 0.0f, -ztemp);
								}
							}
						}
					}
				}

				if (EntityY(i->collider) < -35.0f) {
					DebugLog("remove: " + i->itemtemplate->name);
					RemoveItem(i);
					deletedItem = 1;
				}
			} else {
				HideEntity(i->collider);
			}
		} else {
			i->DropSpeed = 0.0f;
			i->xspeed = 0.0f;
			i->zspeed = 0.0f;
		}

		if (!deletedItem) {
			CatchErrors(Chr(34) + i->itemtemplate->name + Chr(34) + " item");
		}
		deletedItem = 0;
	}

	if (ClosestItem != nullptr) {
		// DrawHandIcon = True

		if (MouseHit1) PickItem(ClosestItem);
	}

}

void PickItem(bbRef<Items> item) {
	bbRef<Events> e;
	int z = 0;
	int n = 0;
	int canpickitem = 1;
	int fullINV = 1;

	for (n = 0; n <= MaxItemAmount - 1; n++) {
		if (Inventory(n) == nullptr) {
			fullINV = 0;
			break;
		}
	}

	if (WearingHazmat > 0) {
		Msg = "You cannot pick up any items while wearing a hazmat suit.";
		MsgTimer = 350.0f;
		return;
	}

	CatchErrors("Uncaught (PickItem)");
	if (!fullINV) {
		for (n = 0; n <= MaxItemAmount - 1; n++) {
			if (Inventory(n) == nullptr) {
				if (item->itemtemplate->tempname == "1123") {
					if (!(Wearing714 == 1)) {
						if (PlayerRoom->RoomTemplate->Name != "room1123") {
							ShowEntity(Light);
							LightFlash = 7.0f;
							PlaySound_Strict(LoadTempSound("SFX\\SCP\\1123\\Touch.ogg"));
							DeathMSG = "Subject D-9341 was shot dead after attempting to attack a member of Nine-Tailed Fox. Surveillance tapes show that the subject had been ";
							DeathMSG = DeathMSG + "wandering around the site approximately 9 minutes prior, shouting the phrase " + Chr(34) + "get rid of the four pests" + Chr(34);
							DeathMSG += " in chinese. SCP-1123 was found in [REDACTED] nearby, suggesting the subject had come into physical contact with it. How ";
							DeathMSG += "exactly SCP-1123 was removed from its containment chamber is still unknown.";
							Kill();
						}
						for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
							if (e->EventName == "room1123") {
								if (bbEq(e->EventState, 0.0f)) {
									ShowEntity(Light);
									LightFlash = 3.0f;
									PlaySound_Strict(LoadTempSound("SFX\\SCP\\1123\\Touch.ogg"));
								}
								e->EventState = Max(1.0f, e->EventState);

								break;
							}
						}
					}

					return;
				} else if (item->itemtemplate->tempname == "killbat") {
					ShowEntity(Light);
					LightFlash = 1.0f;
					PlaySound_Strict(IntroSFX(11));
					DeathMSG = "Subject D-9341 found dead inside SCP-914's output booth next to what appears to be an ordinary nine-volt battery. The subject is covered in severe ";
					DeathMSG += "electrical burns, and assumed to be killed via an electrical shock caused by the battery. The battery has been stored for further study.";
					Kill();
				} else if (item->itemtemplate->tempname == "scp148") {
					GiveAchievement(Achv148);
				} else if (item->itemtemplate->tempname == "scp513") {
					GiveAchievement(Achv513);
				} else if (item->itemtemplate->tempname == "scp860") {
					GiveAchievement(Achv860);
				} else if (item->itemtemplate->tempname == "key6") {
					GiveAchievement(AchvOmni);
				} else if (item->itemtemplate->tempname == "veryfinevest") {
					Msg = "The vest is too heavy to pick up.";
					MsgTimer = 420.0f;
					break;
				} else if (item->itemtemplate->tempname == "firstaid" || item->itemtemplate->tempname == "finefirstaid" || item->itemtemplate->tempname == "veryfinefirstaid" || item->itemtemplate->tempname == "firstaid2") {
					item->state = 0.0f;
				} else if (item->itemtemplate->tempname == "navigator" || item->itemtemplate->tempname == "nav") {
					if (item->itemtemplate->name == "S-NAV Navigator Ultimate") GiveAchievement(AchvSNAV);
				} else if (item->itemtemplate->tempname == "hazmatsuit" || item->itemtemplate->tempname == "hazmatsuit2" || item->itemtemplate->tempname == "hazmatsuit3") {
					canpickitem = 1;
					for (z = 0; z <= MaxItemAmount - 1; z++) {
						if (Inventory(z) != nullptr) {
							if (Inventory(z)->itemtemplate->tempname == "hazmatsuit" || Inventory(z)->itemtemplate->tempname == "hazmatsuit2" || Inventory(z)->itemtemplate->tempname == "hazmatsuit3") {
								canpickitem = 0;
								break;
							} else if (Inventory(z)->itemtemplate->tempname == "vest" || Inventory(z)->itemtemplate->tempname == "finevest") {
								canpickitem = 2;
								break;
							}
						}
					}

					if (canpickitem == 0) {
						Msg = "You are not able to wear two hazmat suits at the same time.";
						MsgTimer = 350.0f;
						return;
					} else if (canpickitem == 2) {
						Msg = "You are not able to wear a vest and a hazmat suit at the same time.";
						MsgTimer = 350.0f;
						return;
					} else {
						// TakeOffStuff(1+16)
						SelectedItem = item;
					}
				} else if (item->itemtemplate->tempname == "vest" || item->itemtemplate->tempname == "finevest") {
					canpickitem = 1;
					for (z = 0; z <= MaxItemAmount - 1; z++) {
						if (Inventory(z) != nullptr) {
							if (Inventory(z)->itemtemplate->tempname == "vest" || Inventory(z)->itemtemplate->tempname == "finevest") {
								canpickitem = 0;
								break;
							} else if (Inventory(z)->itemtemplate->tempname == "hazmatsuit" || Inventory(z)->itemtemplate->tempname == "hazmatsuit2" || Inventory(z)->itemtemplate->tempname == "hazmatsuit3") {
								canpickitem = 2;
								break;
							}
						}
					}

					if (canpickitem == 0) {
						Msg = "You are not able to wear two vests at the same time.";
						MsgTimer = 350.0f;
						return;
					} else if (canpickitem == 2) {
						Msg = "You are not able to wear a vest and a hazmat suit at the same time.";
						MsgTimer = 350.0f;
						return;
					} else {
						// TakeOffStuff(2)
						SelectedItem = item;
					}
				}

				if (item->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(item->itemtemplate->sound));
				item->Picked = 1;
				item->Dropped = -1;

				item->itemtemplate->found = 1;
				ItemAmount++;

				Inventory(n) = item;
				HideEntity(item->collider);
				break;
			}
		}
	} else {
		Msg = "You cannot carry any more items.";
		MsgTimer = 350.0f;
	}
	CatchErrors("PickItem");
}

void DropItem(bbRef<Items> item, int playdropsound) {
	int z = 0;
	if (WearingHazmat > 0) {
		Msg = "You cannot drop any items while wearing a hazmat suit.";
		MsgTimer = 350.0f;
		return;
	}

	CatchErrors("Uncaught (DropItem)");
	if (playdropsound) {
		if (item->itemtemplate->sound != 66) PlaySound_Strict(PickSFX(item->itemtemplate->sound));
	}

	item->Dropped = 1;

	ShowEntity(item->collider);
	PositionEntity(item->collider, EntityX(Camera), EntityY(Camera), EntityZ(Camera));
	RotateEntity(item->collider, EntityPitch(Camera), EntityYaw(Camera) + Rnd(-20.0f, 20.0f), 0.0f);
	MoveEntity(item->collider, 0.0f, -0.1f, 0.1f);
	RotateEntity(item->collider, 0.0f, EntityYaw(Camera) + Rnd(-110.0f, 110.0f), 0.0f);

	ResetEntity(item->collider);

	item->Picked = 0;
	for (z = 0; z <= MaxItemAmount - 1; z++) {
		if (Inventory(z) == item) Inventory(z) = nullptr;
	}
	if (item->itemtemplate->tempname == "gasmask" || item->itemtemplate->tempname == "supergasmask" || item->itemtemplate->tempname == "gasmask3") {
		WearingGasMask = 0;
	} else if (item->itemtemplate->tempname == "hazmatsuit" || item->itemtemplate->tempname == "hazmatsuit2" || item->itemtemplate->tempname == "hazmatsuit3") {
		WearingHazmat = 0;
	} else if (item->itemtemplate->tempname == "vest" || item->itemtemplate->tempname == "finevest") {
		WearingVest = 0;
	} else if (item->itemtemplate->tempname == "nvgoggles") {
		if (WearingNightVision == 1) {
			CameraFogFar = StoredCameraFogFar;
			WearingNightVision = 0;
		}
	} else if (item->itemtemplate->tempname == "supernv") {
		if (WearingNightVision == 2) {
			CameraFogFar = StoredCameraFogFar;
			WearingNightVision = 0;
		}
	} else if (item->itemtemplate->tempname == "finenvgoggles") {
		if (WearingNightVision == 3) {
			CameraFogFar = StoredCameraFogFar;
			WearingNightVision = 0;
		}
	} else if (item->itemtemplate->tempname == "scp714") {
		Wearing714 = 0;
	} else if (item->itemtemplate->tempname == "scp1499" || item->itemtemplate->tempname == "super1499") {
		Wearing1499 = 0;
	} else if (item->itemtemplate->tempname == "scp427") {
		I_427->Using = 0;
	}

	CatchErrors("DropItem");

}

// Update any ailments inflicted by SCP-294 drinks.
void Update294() {
	int pvt = 0;
	bbRef<Decals> de;
	CatchErrors("Uncaught (Update294)");

	if (CameraShakeTimer > 0.0f) {
		CameraShakeTimer -= FPSfactor / 70.0f;
		CameraShake = 2.0f;
	}

	if (VomitTimer > 0.0f) {
		DebugLog(bbStr(VomitTimer));
		VomitTimer -= FPSfactor / 70.0f;

		if (MilliSecs2() % 1600 < Rand(200, 400)) {
			if (bbEq(BlurTimer, 0.0f)) BlurTimer = Rnd(10.0f, 20.0f) * 70.0f;
			CameraShake = Rnd(0.0f, 2.0f);
		}

		//		If (MilliSecs2() Mod 1000) < Rand(1200) Then

		if ((Rand(50) == 50) & (MilliSecs2() % 4000 < 200)) PlaySound_Strict(CoughSFX(Rand(0, 2)));

		// Regurgitate when timer is below 10 seconds. (ew)
		if ((VomitTimer < 10.0f) & (Rnd(0.0f, 500.0f * VomitTimer) < 2.0f)) {
			if (!ChannelPlaying(VomitCHN) && !Regurgitate) {
				VomitCHN = PlaySound_Strict(LoadTempSound("SFX\\SCP\\294\\Retch" + bbStr(Rand(1, 2)) + ".ogg"));
				Regurgitate = MilliSecs2() + 50;
			}
		}

		if (Regurgitate > MilliSecs2() && Regurgitate != 0) {
			mouse_y_speed_1 += 1.0f;
		} else {
			Regurgitate = 0;
		}

	} else if (VomitTimer < 0.0f) { // vomit
		VomitTimer -= FPSfactor / 70.0f;

		if (VomitTimer > -5.0f) {
			if (MilliSecs2() % 400 < 50) CameraShake = 4.0f;
			mouse_x_speed_1 = 0.0f;
			Playable = 0;
		} else {
			Playable = 1;
		}

		if (!Vomit) {
			BlurTimer = 2800.0f;
			VomitSFX = LoadSound_Strict("SFX\\SCP\\294\\Vomit.ogg");
			VomitCHN = PlaySound_Strict(VomitSFX);
			PrevInjuries = Injuries;
			PrevBloodloss = Bloodloss;
			Injuries = 1.5f;
			Bloodloss = 70.0f;
			EyeIrritation = 630.0f;

			pvt = CreatePivot();
			PositionEntity(pvt, EntityX(Camera), EntityY(Collider) - 0.05f, EntityZ(Camera));
			TurnEntity(pvt, 90.0f, 0.0f, 0.0f);
			EntityPick(pvt, 0.3f);
			de = CreateDecal(5, PickedX(), PickedY() + 0.005f, PickedZ(), 90.0f, 180.0f, 0.0f);
			de->Size = 0.001f;
			de->SizeChange = 0.001f;
			de->MaxSize = 0.6f;
			EntityAlpha(de->obj, 1.0f);
			EntityColor(de->obj, 0.0f, Rnd(200.0f, 255.0f), 0.0f);
			ScaleSprite(de->obj, de->Size, de->Size);
			FreeEntity(pvt);
			Vomit = 1;
		}

		UpdateDecals();

		mouse_y_speed_1 += Max(1.0f + VomitTimer / 10.0f, 0.0f);

		if (VomitTimer < -15.0f) {
			FreeSound_Strict(VomitSFX);
			VomitTimer = 0.0f;
			if (KillTimer >= 0.0f) {
				PlaySound_Strict(BreathSFX(0, 0));
			}
			Injuries = PrevInjuries;
			Bloodloss = PrevBloodloss;
			Vomit = 0;
		}
	}

	CatchErrors("Update294");
}

// ~IDEal Editor Parameters:
// ~F#B#1E
// ~C#Blitz3D

// Top-level statements of Items.bb, in program order.
void bbInclude_Items() {
	Inventory.dim(MaxItemAmount + 1);
}
