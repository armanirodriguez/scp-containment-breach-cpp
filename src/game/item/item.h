#pragma once

// ---- Items.bb

constexpr int MaxItemAmount = 10;

// ---- Items.bb

struct ItemTemplate : bbObj {
	std::string name;
	std::string tempname;

	int sound = 0;

	int found = 0;

	eng::Entity obj;
	std::string objpath, parentobjpath;
	eng::Image invimg, invimg2;
	std::string invimgpath;
	std::string imgpath;
	eng::Image img;

	int isAnim = 0;

	float scale = 0.0f;
	// Field bumptex%
	eng::Texture tex;
	std::string texpath;
};

// A section of Data/items.ini: the arguments of CreateItemTemplate, whose defaults the members repeat, and what
// InitItemTemplates does with the new template right after the call.
struct ItemTemplateSpec {
	std::string name, tempname, model, invimg, img;
	float scale = 0.0f;
	std::string tex, invimg2;
	int anim = 0, texflags = 9;
	int sound = 1; // it->sound; 1 is what CreateItemTemplate sets
	std::vector<float> color; // r, g, b for EntityColor(it->obj, ...), or empty
};

struct Item : bbObj {
	std::string name;
	eng::Entity collider, model;
	bbRef<ItemTemplate> itemtemplate;
	float DropSpeed = 0.0f;

	int r = 0, g = 0, b = 0;
	float a = 0.0f;

	int level = 0;

	eng::Channel SoundChn;

	float dist = 0.0f, disttimer = 0.0f;

	float state = 0.0f, state2 = 0.0f;

	int Picked = 0, Dropped = 0;

	eng::Image invimg;
	int WontColl = 0; // Blitz3D ignores the Field initialiser "= 0"
	float xspeed = 0.0f, zspeed = 0.0f;
	bbVec<bbRef<Item>, 21> SecondInv;
	int ID = 0;
	int invSlots = 0;
};

bbRef<ItemTemplate> CreateItemTemplate(std::string name, std::string tempname, std::string objpath, std::string invimgpath, std::string imgpath, float scale, std::string texturepath = "", std::string invimgpath2 = "", int Anim = 0, int texflags = 9);
void InitItemTemplates();
// The templates of an items.ini text, in file order. On a malformed line it returns nothing and the reason, such
// as "line 12: unknown key foo", in error, and on a text without any section "no item templates"; error is left
// empty on success. A leading UTF-8 byte order mark is skipped. No engine calls.
std::vector<ItemTemplateSpec> parseItemTemplates(std::string_view text, std::string &error);
bbRef<Item> CreateItem(std::string name, std::string tempname, float x, float y, float z, int r = 0, int g = 0, int b = 0, float a = 1.0f, int invSlots = 0);
void RemoveItem(bbRef<Item> i);
void UnwearMissingItems();
void UpdateItems();
void PickItem(bbRef<Item> item);
void DropItem(bbRef<Item> item, int playdropsound = 1);
void Update294();
void bbInclude_Items();
void Use914(bbRef<Item> item, std::string setting, float x, float y, float z);
void Use294();
int IsItemGoodFor1162(bbRef<ItemTemplate> itt);
int CanUseItem(int canUseWithHazmat, int canUseWithGasMask, int canUseWithEyewear);
