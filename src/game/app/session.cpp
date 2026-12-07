#include "game.h"

void resetSession(int playbuttonsfx) {
	bbRef<Prop> pr;
	bbRef<Decal> de;
	bbRef<Npc> n;
	bbRef<SecurityCam> sc;
	bbRef<Emitter> em;
	bbRef<Particle> p;
	bbRef<RoomTemplate> rt;
	CatchErrors("Uncaught (NullGame)");
	int i = 0, x = 0, y = 0, lvl = 0;
	bbRef<ItemTemplate> itt;
	bbRef<Screen> s;
	bbRef<LightTemplate> lt;
	bbRef<Door> d;
	bbRef<Material> m_;
	bbRef<WayPoint> wp;
	bbRef<TempWayPoint> twp;
	bbRef<Room> r;
	bbRef<Item> it;

	KillSounds();
	if (playbuttonsfx) PlaySound_Strict(ButtonSFX);

	FreeParticles();

	ClearTextureCache();

	DebugHUD = 0;

	UnableToMove = 0;

	QuickLoadPercent = -1;
	QuickLoadPercent_DisplayTimer = 0.0f;
	QuickLoad_CurrEvent = nullptr;

	DeathMSG = "";

	SelectedMap = "";

	UsedConsole = 0;

	DoorTempID = 0;
	RoomTempID = 0;

	GameSaved = 0;

	HideDistance = 15.0f;

	for (lvl = 0; lvl <= 0; lvl++) {
		for (x = 0; x <= MapWidth + 1; x++) {
			for (y = 0; y <= MapHeight + 1; y++) {
				MapTemp(x, y) = 0;
				MapFound(x, y) = 0;
			}
		}
	}

	for (itt = bbFirst<ItemTemplate>(); itt != nullptr; itt = bbAfter(itt)) {
		itt->found = 0;
	}

	DropSpeed = 0.0f;
	Shake = 0.0f;
	CurrSpeed = 0.0f;

	DeathTimer = 0.0f;

	HeartBeatVolume = 0.0f;

	StaminaEffect = 1.0f;
	StaminaEffectTimer = 0.0f;
	BlinkEffect = 1.0f;
	BlinkEffectTimer = 0.0f;

	Bloodloss = 0.0f;
	Injuries = 0.0f;
	Infect = 0.0f;

	for (i = 0; i <= 5; i++) {
		SCP1025state[i] = 0.0f;
	}

	SelectedEnding = "";
	EndingTimer = 0.0f;
	ExplosionTimer = 0.0f;

	CameraShake = 0.0f;
	Shake = 0.0f;
	LightFlash = 0.0f;

	GodMode = 0;
	NoClip = 0;
	WireframeState = 0;
	WireFrame(0);
	WearingGasMask = 0;
	WearingHazmat = 0;
	WearingVest = 0;
	Wearing714 = 0;
	if (WearingNightVision) {
		CameraFogFar = StoredCameraFogFar;
		WearingNightVision = 0;
	}
	I_427->Using = 0;
	I_427->Timer = 0.0f;

	ForceMove = 0.0f;
	ForceAngle = 0.0f;
	Playable = 1;

	CoffinDistance = 100.0f;

	Contained106 = 0;
	if (Curr173 != nullptr) Curr173->Idle = 0.0f;

	MTFtimer = 0.0f;
	for (i = 0; i <= 9; i++) {
		MTFrooms[i] = nullptr;
		MTFroomState[i] = 0;
	}

	for (s = bbFirst<Screen>(); s != nullptr; s = bbAfter(s)) {
		if (s->img != 0) {
			FreeImage(s->img);
			s->img = 0;
		}
		bbDelete(s);
	}

	for (i = 0; i <= kBaseAchievementCount - 1; i++) {
		Achievements(i) = 0;
	}
	game().mods.achievements.clear(); // the mod achievements (GiveAchievement by key)
	RefinedItems = 0;

	ConsoleInput = "";
	ConsoleOpen = 0;

	EyeIrritation = 0.0f;
	EyeStuck = 0.0f;

	ShouldPlay = 0;

	KillTimer = 0.0f;
	FallTimer = 0.0f;
	Stamina = 100.0f;
	BlurTimer = 0.0f;
	SuperMan = 0;
	SuperManTimer = 0.0f;
	Sanity = 0.0f;
	RestoreSanity = 1;
	Crouch = 0;
	CrouchState = 0.0f;
	LightVolume = 0.0f;
	Vomit = 0;
	VomitTimer = 0.0f;
	SecondaryLightOn = 1.0f;
	PrevSecondaryLightOn = 1.0f;
	RemoteDoorOn = 1;
	SoundTransmission = 0;

	InfiniteStamina = 0;

	Msg = "";
	MsgTimer = 0.0f;

	SelectedItem = nullptr;

	for (i = 0; i <= MaxItemAmount - 1; i++) {
		Inventory(i) = nullptr;
	}
	SelectedItem = nullptr;

	ClosestButton = 0;

	for (d = bbFirst<Door>(); d != nullptr; d = bbAfter(d)) {
		bbDelete(d);
	}

	// ClearWorld

	for (lt = bbFirst<LightTemplate>(); lt != nullptr; lt = bbAfter(lt)) {
		bbDelete(lt);
	}

	for (m_ = bbFirst<Material>(); m_ != nullptr; m_ = bbAfter(m_)) {
		bbDelete(m_);
	}

	for (wp = bbFirst<WayPoint>(); wp != nullptr; wp = bbAfter(wp)) {
		bbDelete(wp);
	}

	for (twp = bbFirst<TempWayPoint>(); twp != nullptr; twp = bbAfter(twp)) {
		bbDelete(twp);
	}

	for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
		bbDelete(r);
	}

	for (itt = bbFirst<ItemTemplate>(); itt != nullptr; itt = bbAfter(itt)) {
		bbDelete(itt);
	}

	for (it = bbFirst<Item>(); it != nullptr; it = bbAfter(it)) {
		bbDelete(it);
	}

	for (pr = bbFirst<Prop>(); pr != nullptr; pr = bbAfter(pr)) {
		bbDelete(pr);
	}

	for (de = bbFirst<Decal>(); de != nullptr; de = bbAfter(de)) {
		bbDelete(de);
	}

	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
		bbDelete(n);
	}
	Curr173 = nullptr;
	Curr106 = nullptr;
	Curr096 = nullptr;
	for (i = 0; i <= 6; i++) {
		MTFrooms[i] = nullptr;
	}
	ForestNPC = 0;
	ForestNPCTex = 0;

	bbRef<Event> e;
	for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) {
		if (e->Sound != 0) FreeSound_Strict(e->Sound);
		if (e->Sound2 != 0) FreeSound_Strict(e->Sound2);
		bbDelete(e);
	}

	for (sc = bbFirst<SecurityCam>(); sc != nullptr; sc = bbAfter(sc)) {
		bbDelete(sc);
	}

	for (em = bbFirst<Emitter>(); em != nullptr; em = bbAfter(em)) {
		bbDelete(em);
	}

	for (p = bbFirst<Particle>(); p != nullptr; p = bbAfter(p)) {
		bbDelete(p);
	}

	for (rt = bbFirst<RoomTemplate>(); rt != nullptr; rt = bbAfter(rt)) {
		rt->obj = 0;
	}

	for (i = 0; i <= 5; i++) {
		if (ChannelPlaying(RadioCHN(i))) StopChannel(RadioCHN(i));
	}

	NTF_1499PrevX = 0.0f;
	NTF_1499PrevY = 0.0f;
	NTF_1499PrevZ = 0.0f;
	NTF_1499PrevRoom = nullptr;
	NTF_1499X = 0.0f;
	NTF_1499Y = 0.0f;
	NTF_1499Z = 0.0f;
	Wearing1499 = 0;
	DeleteChunks();

	DeleteElevatorObjects();

	DeleteDevilEmitters();

	NoTarget = 0;
	StopHidingTimer = 0.0f;

	OptionsMenu = -1;
	QuitMSG = -1;
	AchievementsMenu = -1;

	MusicVolume = PrevMusicVolume;
	SFXVolume = PrevSFXVolume;
	DeafPlayer = 0;
	DeafTimer = 0.0f;

	IsZombie = 0;

	bbDeleteEach<AchievementMsg>();
	CurrAchvMSGID = 0;

	// DeInitExt

	ClearWorld();
	ReloadAAFont();
	Camera = 0;
	ark_blur_cam = 0;
	Collider = 0;
	Sky = 0;
	InitFastResize();

	CatchErrors("NullGame");
}
