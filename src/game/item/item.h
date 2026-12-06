#pragma once

// ---- Items.bb

constexpr int MaxItemAmount = 10;

// ---- Items.bb

struct ItemTemplates : bbObj {
	std::string name;
	std::string tempname;

	int sound = 0;

	int found = 0;

	int obj = 0;
	std::string objpath, parentobjpath;
	int invimg = 0, invimg2 = 0;
	std::string invimgpath;
	std::string imgpath;
	int img = 0;

	int isAnim = 0;

	float scale = 0.0f;
	// Field bumptex%
	int tex = 0;
	std::string texpath;
};

struct Items : bbObj {
	std::string name;
	int collider = 0, model = 0;
	bbRef<ItemTemplates> itemtemplate;
	float DropSpeed = 0.0f;

	int r = 0, g = 0, b = 0;
	float a = 0.0f;

	int level = 0;

	int SoundChn = 0;

	float dist = 0.0f, disttimer = 0.0f;

	float state = 0.0f, state2 = 0.0f;

	int Picked = 0, Dropped = 0;

	int invimg = 0;
	int WontColl = 0; // Blitz3D ignores the Field initialiser "= 0"
	float xspeed = 0.0f, zspeed = 0.0f;
	bbVec<bbRef<Items>, 21> SecondInv;
	int ID = 0;
	int invSlots = 0;
};

extern int BurntNote;
extern int ItemAmount;
extern bbArray<bbRef<Items>> Inventory;
extern int InvSelect;
extern bbRef<Items> SelectedItem;
extern bbRef<Items> ClosestItem;
extern int LastItemID;

bbRef<ItemTemplates> CreateItemTemplate(std::string name, std::string tempname, std::string objpath, std::string invimgpath, std::string imgpath, float scale, std::string texturepath = "", std::string invimgpath2 = "", int Anim = 0, int texflags = 9);
void InitItemTemplates();
bbRef<Items> CreateItem(std::string name, std::string tempname, float x, float y, float z, int r = 0, int g = 0, int b = 0, float a = 1.0f, int invSlots = 0);
void RemoveItem(bbRef<Items> i);
void UnwearMissingItems();
void UpdateItems();
void PickItem(bbRef<Items> item);
void DropItem(bbRef<Items> item, int playdropsound = 1);
void Update294();
void bbInclude_Items();
void Use914(bbRef<Items> item, std::string setting, float x, float y, float z);
void Use294();
int IsItemGoodFor1162(bbRef<ItemTemplates> itt);
int CanUseItem(int canUseWithHazmat, int canUseWithGasMask, int canUseWithEyewear);
