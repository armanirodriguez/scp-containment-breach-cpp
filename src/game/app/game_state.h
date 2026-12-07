#pragma once

// The state of the game: every global variable of the Blitz program, grouped by owner (docs/ARCHITECTURE.md 6).
// "was X" names the global that held the value until M14. app/legacy_globals.h keeps the old names alive as
// references to these members until M44-M48 have rewritten their uses.

struct Options {
	int aaTextEnable = 0; // was AATextEnable
	int aaTextEnablePrev = 0; // was AATextEnable_Prev
	int achvMsgEnabled = 0; // was AchvMSGenabled
	int introEnabled = 0; // was IntroEnabled
	bbArray<std::string> keyName; // was KeyName
	std::string optionFile; // was OptionFile
	int enableSfxRelease = 0; // was EnableSFXRelease
	int enableSfxReleasePrev = 0; // was EnableSFXRelease_Prev
	int canOpenConsole = 0; // was CanOpenConsole
	int launcherWidth = 0; // was LauncherWidth
	int launcherHeight = 0; // was LauncherHeight
	int launcherEnabled = 0; // was LauncherEnabled
	int graphicWidth = 0; // was GraphicWidth
	int graphicHeight = 0; // was GraphicHeight
	int depth = 0; // was Depth
	int fullscreen = 0; // was Fullscreen
	int selectedGfxDriver = 0; // was SelectedGFXDriver
	int showFps = 0; // was ShowFPS
	int borderlessWindowed = 0; // was BorderlessWindowed
	int enableRoomLights = 0; // was EnableRoomLights
	int textureDetails = 0; // was TextureDetails
	float textureFloat = 0.0f; // was TextureFloat
	int consoleOpening = 0; // was ConsoleOpening
	float sfxVolume = 0.0f; // was SFXVolume
	int bit16Mode = 0; // was Bit16Mode
	int frameLimit = 0; // was Framelimit
	int vsync = 0; // was Vsync
	int antiAlias = 0; // was Opt_AntiAlias
	float currFrameLimit = 0.0f; // was CurrFrameLimit
	float screenGamma = 0.0f; // was ScreenGamma
	int keyRight = 0; // was KEY_RIGHT
	int keyLeft = 0; // was KEY_LEFT
	int keyUp = 0; // was KEY_UP
	int keyDown = 0; // was KEY_DOWN
	int keyBlink = 0; // was KEY_BLINK
	int keySprint = 0; // was KEY_SPRINT
	int keyInv = 0; // was KEY_INV
	int keyCrouch = 0; // was KEY_CROUCH
	int keySave = 0; // was KEY_SAVE
	int keyConsole = 0; // was KEY_CONSOLE
	float mouseSmooth = 0.0f; // was MouseSmooth
	int invertMouse = 0; // was InvertMouse
	int bumpEnabled = 0; // was BumpEnabled
	int hudEnabled = 0; // was HUDenabled
	int brightness = 0; // was Brightness
	float mouseSens = 0.0f; // was MouseSens
	int enableVRam = 0; // was EnableVRam
	float musicVolume = 0.0f; // was MusicVolume
	int enableUserTracks = 0; // was EnableUserTracks
	int userTrackMode = 0; // was UserTrackMode
	float prevMusicVolume = 0.0f; // was PrevMusicVolume
	float prevSfxVolume = 0.0f; // was PrevSFXVolume
	int particleAmount = 0; // was ParticleAmount

	void load(); // the options.ini reads at start-up (bbMain)
	void save(); // was the body of SaveOptionsINI
};

struct Clock {
	int curTime = 0; // was CurTime
	int prevTime = 0; // was PrevTime
	int loopDelay = 0; // was LoopDelay
	float fpsFactor = 0.0f; // was FPSfactor
	float fpsFactor2 = 0.0f; // was FPSfactor2
	float prevFpsFactor = 0.0f; // was PrevFPSFactor
	int checkFps = 0; // was CheckFPS
	int elapsedLoops = 0; // was ElapsedLoops
	float elapsedTime = 0.0f; // was ElapsedTime
	int fps = 0; // was FPS
};

struct InputState {
	// - -Viewport.
	int viewportCenterX = 0; // was viewport_center_x
	int viewportCenterY = 0; // was viewport_center_y
	// -- Mouselook.
	// This sets both the sensitivity and direction (+/-) of the mouse on the X axis.
	float mouselookXInc = 0.0f; // was mouselook_x_inc
	// This sets both the sensitivity and direction (+/-) of the mouse on the Y axis.
	float mouselookYInc = 0.0f; // was mouselook_y_inc
	// Used to limit the mouse movement to within a certain number of pixels (250 is used here) from the center of the screen. This produces smoother mouse movement than continuously moving the mouse back to the center each loop.
	int mouseLeftLimit = 0; // was mouse_left_limit
	int mouseRightLimit = 0; // was mouse_right_limit
	// As above.
	int mouseTopLimit = 0; // was mouse_top_limit
	int mouseBottomLimit = 0; // was mouse_bottom_limit
	float mouseXSpeed1 = 0.0f; // was mouse_x_speed_1
	float mouseYSpeed1 = 0.0f; // was mouse_y_speed_1
	int grabbedEntity = 0; // was GrabbedEntity
	int mouseHit1 = 0; // was MouseHit1
	int mouseDown1 = 0; // was MouseDown1
	int mouseHit2 = 0; // was MouseHit2
	int doubleClick = 0; // was DoubleClick
	int lastMouseHit1 = 0; // was LastMouseHit1
	int mouseUp1 = 0; // was MouseUp1
	float inputResetTime = 0.0f; // was Input_ResetTime
};

struct Player {
	int itemAmount = 0; // was ItemAmount
	bbArray<bbRef<Item>> inventory; // was Inventory
	int invSelect = 0; // was InvSelect
	bbRef<Item> selectedItem; // was SelectedItem
	bbArray<int> achievements; // was Achievements
	// player stats -------------------------------------------------------------------------------------------------------
	float killTimer = 0.0f; // was KillTimer
	int killAnim = 0; // was KillAnim
	float fallTimer = 0.0f; // was FallTimer
	float deathTimer = 0.0f; // was DeathTimer
	float sanity = 0.0f; // was Sanity
	float forceMove = 0.0f; // was ForceMove
	float forceAngle = 0.0f; // was ForceAngle
	int restoreSanity = 0; // was RestoreSanity
	int playable = 0; // was Playable
	float blinkFreq = 0.0f; // was BLINKFREQ
	float blinkTimer = 0.0f; // was BlinkTimer
	float eyeIrritation = 0.0f; // was EyeIrritation
	float eyeStuck = 0.0f; // was EyeStuck
	float blinkEffect = 0.0f; // was BlinkEffect
	float blinkEffectTimer = 0.0f; // was BlinkEffectTimer
	float stamina = 0.0f; // was Stamina
	float staminaEffect = 0.0f; // was StaminaEffect
	float staminaEffectTimer = 0.0f; // was StaminaEffectTimer
	float cameraShakeTimer = 0.0f; // was CameraShakeTimer
	int vomit = 0; // was Vomit
	float vomitTimer = 0.0f; // was VomitTimer
	int regurgitate = 0; // was Regurgitate
	bbVec<float, 7> scp1025State; // was SCP1025state
	float heartBeatRate = 0.0f; // was HeartBeatRate
	float heartBeatTimer = 0.0f; // was HeartBeatTimer
	float heartBeatVolume = 0.0f; // was HeartBeatVolume
	int wearingGasMask = 0; // was WearingGasMask
	int wearingHazmat = 0; // was WearingHazmat
	int wearingVest = 0; // was WearingVest
	int wearing714 = 0; // was Wearing714
	int wearingNightVision = 0; // was WearingNightVision
	float nvTimer = 0.0f; // was NVTimer
	int superMan = 0; // was SuperMan
	float superManTimer = 0.0f; // was SuperManTimer
	float injuries = 0.0f; // was Injuries
	float bloodloss = 0.0f; // was Bloodloss
	float infect = 0.0f; // was Infect
	float healTimer = 0.0f; // was HealTimer
	int refinedItems = 0; // was RefinedItems
	// player coordinates, angle, speed, movement etc ---------------------------------------------------------------------
	float dropSpeed = 0.0f; // was DropSpeed
	float headDropSpeed = 0.0f; // was HeadDropSpeed
	float currSpeed = 0.0f; // was CurrSpeed
	float userCameraPitch = 0.0f; // was user_camera_pitch
	float side = 0.0f; // was side
	int crouch = 0; // was Crouch
	float crouchState = 0.0f; // was CrouchState
	int godMode = 0; // was GodMode
	int noClip = 0; // was NoClip
	float noClipSpeed = 0.0f; // was NoClipSpeed
	float playerSoundVolume = 0.0f; // was PlayerSoundVolume
	// camera/lighting effects (blur, camera shake, etc)-------------------------------------------------------------------
	float shake = 0.0f; // was Shake
	int infiniteStamina = 0; // was InfiniteStamina
	int isNvgBlinking = 0; // was IsNVGBlinking
	float blurVolume = 0.0f; // was BlurVolume
	float blurTimer = 0.0f; // was BlurTimer
	int camera = 0; // was Camera
	float cameraShake = 0.0f; // was CameraShake
	float currCameraZoom = 0.0f; // was CurrCameraZoom
	int currStepSfx = 0; // was CurrStepSFX
	float prevInjuries = 0.0f; // was PrevInjuries
	float prevBloodloss = 0.0f; // was PrevBloodloss
	int noTarget = 0; // was NoTarget
	int wearing1499 = 0; // was Wearing1499
	int deafPlayer = 0; // was DeafPlayer
	float deafTimer = 0.0f; // was DeafTimer
	int isZombie = 0; // was IsZombie
	int collider = 0; // was Collider
	int head = 0; // was Head
	int unableToMove = 0; // was UnableToMove
	float playerFallingPickDistance = 0.0f; // was PlayerFallingPickDistance
	bbRef<SCP427> scp427; // was I_427
};

struct Hud {
	bbRef<Screen> selectedScreen; // was SelectedScreen
	bbRef<SecurityCam> selectedMonitor; // was SelectedMonitor
	int achievementsMenu = 0; // was AchievementsMenu
	bbArray<int> achvImg; // was AchvIMG
	int achvLocked = 0; // was AchvLocked
	int currAchvMsgId = 0; // was CurrAchvMSGID
	std::string errorFile; // was ErrorFile
	float menuScale = 0.0f; // was MenuScale
	// menus, GUI ---------------------------------------------------------------------------------------------------------
	int mainMenuOpen = 0; // was MainMenuOpen
	int menuOpen = 0; // was MenuOpen
	float stopHidingTimer = 0.0f; // was StopHidingTimer
	int invOpen = 0; // was InvOpen
	bbRef<Item> otherOpen; // was OtherOpen
	std::string selectedEnding; // was SelectedEnding
	int endingScreen = 0; // was EndingScreen
	float endingTimer = 0.0f; // was EndingTimer
	float msgTimer = 0.0f; // was MsgTimer
	std::string msg; // was Msg
	std::string deathMsg; // was DeathMSG
	std::string keypadInput; // was KeypadInput
	float keypadTimer = 0.0f; // was KeypadTimer
	std::string keypadMsg; // was KeypadMSG
	int drawHandIcon = 0; // was DrawHandIcon
	bbArray<int> drawArrowIcon; // was DrawArrowIcon
	bbArray<float> radioState; // was RadioState
	bbArray<int> radioState3; // was RadioState3
	bbArray<int> radioState4; // was RadioState4
	int debugHud = 0; // was DebugHUD
	int optionsMenu = 0; // was OptionsMenu
	int quitMsg = 0; // was QuitMSG
	int using294 = 0; // was Using294
	std::string input294; // was Input294
	bbRef<Door> selectedDoor; // was SelectedDoor
	bbRef<MEMORYSTATUS> memoryStatus; // was m
	float creditsTimer = 0.0f; // was CreditsTimer
	int creditsScreen = 0; // was CreditsScreen
	int errorFileInd = 0; // was ErrorFileInd
};

struct WorldState {
	bbRef<Npc> curr173; // was Curr173
	bbRef<Npc> curr106; // was Curr106
	bbRef<Npc> curr096; // was Curr096
	bbRef<Npc> curr5131; // was Curr5131
	int burntNote = 0; // was BurntNote
	bbRef<Item> closestItem; // was ClosestItem
	int lastItemId = 0; // was LastItemID
	int roomTempId = 0; // was RoomTempID
	float roomScale = 0.0f; // was RoomScale
	int mapWidth = 0; // was MapWidth
	int mapHeight = 0; // was MapHeight
	bbArray<int> mapTemp; // was MapTemp
	bbArray<int> mapFound; // was MapFound
	bbVec<int, 21> roomAmbience; // was RoomAmbience
	int sky = 0; // was Sky
	float hideDistance = 0.0f; // was HideDistance
	float secondaryLightOn = 0.0f; // was SecondaryLightOn
	float prevSecondaryLightOn = 0.0f; // was PrevSecondaryLightOn
	int remoteDoorOn = 0; // was RemoteDoorOn
	int contained106 = 0; // was Contained106
	float lightVolume = 0.0f; // was LightVolume
	float tempLightVolume = 0.0f; // was TempLightVolume
	bbArray<int> mapF; // was MapF
	bbArray<int> mapG; // was MapG
	bbArray<int> mapH; // was MapH
	bbArray<int> mapState; // was MapState
	bbArray<int> mapParent; // was MapParent
	bbArray<std::string> mapName; // was MapName
	bbArray<int> mapRoomId; // was MapRoomID
	bbArray<std::string> mapRoom; // was MapRoom
	bbRef<SecurityCam> coffinCam; // was CoffinCam
	int currRoom2slRenderCam = 0; // was CurrRoom2slRenderCam
	float updateRoomLightsTimer = 0.0f; // was UpdateRoomLightsTimer
	bbArray<int> chunkData; // was CHUNKDATA
	int particleCam = 0; // was ParticleCam
	int particlePiv = 0; // was ParticlePiv
	int inSmoke = 0; // was InSmoke
	float smokeDelay = 0.0f; // was SmokeDelay
	std::string randomSeed; // was RandomSeed
	bbArray<bbRef<Difficulty>> difficulties; // was difficulties
	bbRef<Difficulty> selectedDifficulty; // was SelectedDifficulty
	int halloweenTex = 0; // was HalloweenTex
	float meshMinX = 0.0f; // was Mesh_MinX
	float meshMinY = 0.0f; // was Mesh_MinY
	float meshMinZ = 0.0f; // was Mesh_MinZ
	float meshMaxX = 0.0f; // was Mesh_MaxX
	float meshMaxY = 0.0f; // was Mesh_MaxY
	float meshMaxZ = 0.0f; // was Mesh_MaxZ
	float meshMagX = 0.0f; // was Mesh_MagX
	float meshMagY = 0.0f; // was Mesh_MagY
	float meshMagZ = 0.0f; // was Mesh_MagZ
	int playerZone = 0; // was PlayerZone
	bbRef<Room> playerRoom; // was PlayerRoom
	float coffinDistance = 0.0f; // was CoffinDistance
	float explosionTimer = 0.0f; // was ExplosionTimer
	int lightsOn = 0; // was LightsOn
	int soundTransmission = 0; // was SoundTransmission
	int accessCode = 0; // was AccessCode
	float mtfTimer = 0.0f; // was MTFtimer
	bbVec<bbRef<Room>, 11> mtfRooms; // was MTFrooms
	bbVec<int, 11> mtfRoomState; // was MTFroomState
	float lightBlink = 0.0f; // was LightBlink
	float lightFlash = 0.0f; // was LightFlash
	float cameraFogNear = 0.0f; // was CameraFogNear
	float cameraFogFar = 0.0f; // was CameraFogFar
	float storedCameraFogFar = 0.0f; // was StoredCameraFogFar
	bbArray<int> commotionState; // was CommotionState
	float monitorTimer = 0.0f; // was MonitorTimer
	float monitorTimer2 = 0.0f; // was MonitorTimer2
	int updateCheckpoint1 = 0; // was UpdateCheckpoint1
	int updateCheckpoint2 = 0; // was UpdateCheckpoint2
	// This variable is for when a camera detected the player
	// False: Player is not seen (will be set after every call of the Main Loop
	// True: The Player got detected by a camera
	int playerDetected = 0; // was PlayerDetected
	int ambientLightRoomVal = 0; // was AmbientLightRoomVal
	float ntf1499PrevX = 0.0f; // was NTF_1499PrevX
	float ntf1499PrevY = 0.0f; // was NTF_1499PrevY
	float ntf1499PrevZ = 0.0f; // was NTF_1499PrevZ
	bbRef<Room> ntf1499PrevRoom; // was NTF_1499PrevRoom
	float ntf1499X = 0.0f; // was NTF_1499X
	float ntf1499Y = 0.0f; // was NTF_1499Y
	float ntf1499Z = 0.0f; // was NTF_1499Z
	int ntf1499Sky = 0; // was NTF_1499Sky
	int inFacility = 0; // was InFacility
	int room2gwBrokenDoor = 0; // was room2gw_brokendoor
	float room2gwX = 0.0f; // was room2gw_x
	float room2gwZ = 0.0f; // was room2gw_z
	int forestNpc = 0; // was ForestNPC
	int forestNpcTex = 0; // was ForestNPCTex
	bbVec<float, 4> forestNpcData; // was ForestNPCData
	// -------------------------------------  Doors --------------------------------------------------------------
	int closestButton = 0; // was ClosestButton
	bbRef<Door> closestDoor; // was ClosestDoor
	float updateDoorsTimer = 0.0f; // was UpdateDoorsTimer
	int doorTempId = 0; // was DoorTempID
	int shouldEntitiesFall = 0; // was ShouldEntitiesFall
	float mtfCameraCheckTimer = 0.0f; // was MTF_CameraCheckTimer
	int mtfCameraCheckDetected = 0; // was MTF_CameraCheckDetected
	float updateParticlesTime = 0.0f; // was UpdateParticles_Time
	bbRef<MapZone> mapZones; // was I_Zone
};

struct Assets {
	bbArray<int> gorePics; // was GorePics
	bbVec<int, 3> screenTexs; // was ScreenTexs
	int room2slCam = 0; // was Room2slCam
	bbArray<int> particleTextures; // was ParticleTextures
	int updaterFont = 0; // was UpdaterFont
	int font1 = 0; // was Font1
	int font2 = 0; // was Font2
	int font3 = 0; // was Font3
	int font4 = 0; // was Font4
	int font5 = 0; // was Font5
	int consoleFont = 0; // was ConsoleFont
	int cursorImg = 0; // was CursorIMG
	int creditsFont = 0; // was CreditsFont
	int creditsFont2 = 0; // was CreditsFont2
	bbArray<int> oldAiPics; // was OldAiPics
	int nvBlink = 0; // was NVBlink
	bbArray<int> lightSpriteTex; // was LightSpriteTex
	int soundEmitter = 0; // was SoundEmitter
	int monitor2 = 0; // was Monitor2
	int monitor3 = 0; // was Monitor3
	int monitorTexture2 = 0; // was MonitorTexture2
	int monitorTexture3 = 0; // was MonitorTexture3
	int monitorTexture4 = 0; // was MonitorTexture4
	int monitorTextureOff = 0; // was MonitorTextureOff
	int nvgImages = 0; // was NVGImages
	int ambientLightRoomTex = 0; // was AmbientLightRoomTex
	bbArray<int> navImages; // was NavImages
	int navBg = 0; // was NavBG
	int lightConeModel = 0; // was LightConeModel
	bbVec<int, 11> particleEffect; // was ParticleEffect
	bbVec<int, 9> dTextures; // was DTextures
	int npc049Obj = 0; // was NPC049OBJ
	int npc0492Obj = 0; // was NPC0492OBJ
	int clerkObj = 0; // was ClerkOBJ
	// -----------------------------------------  Images ----------------------------------------------------------
	int pauseMenuImg = 0; // was PauseMenuIMG
	int sprintIcon = 0; // was SprintIcon
	int blinkIcon = 0; // was BlinkIcon
	int crouchIcon = 0; // was CrouchIcon
	int handIcon = 0; // was HandIcon
	int handIcon2 = 0; // was HandIcon2
	int staminaMeterImg = 0; // was StaminaMeterIMG
	int keypadHud = 0; // was KeypadHUD
	int panel294 = 0; // was Panel294
	bbArray<int> bigDoorObj; // was BigDoorOBJ
	bbArray<int> heavyDoorObj; // was HeavyDoorObj
	bbArray<int> objTunnel; // was OBJTunnel
	// ----------------------------------- meshes and textures ----------------------------------------------------------------
	int fogTexture = 0; // was FogTexture
	int fog = 0; // was Fog
	int gasMaskTexture = 0; // was GasMaskTexture
	int gasMaskOverlay = 0; // was GasMaskOverlay
	int infectTexture = 0; // was InfectTexture
	int infectOverlay = 0; // was InfectOverlay
	int darkTexture = 0; // was DarkTexture
	int dark = 0; // was Dark
	int fogNvTexture = 0; // was FogNVTexture
	int nvTexture = 0; // was NVTexture
	int nvOverlay = 0; // was NVOverlay
	int teslaTexture = 0; // was TeslaTexture
	int lightTexture = 0; // was LightTexture
	int light = 0; // was Light
	int doorObj = 0; // was DoorOBJ
	int doorFrameObj = 0; // was DoorFrameOBJ
	int leverObj = 0; // was LeverOBJ
	int leverBaseObj = 0; // was LeverBaseOBJ
	int doorColl = 0; // was DoorColl
	int buttonObj = 0; // was ButtonOBJ
	int buttonKeyObj = 0; // was ButtonKeyOBJ
	int buttonCodeObj = 0; // was ButtonCodeOBJ
	int buttonScannerObj = 0; // was ButtonScannerOBJ
	bbArray<int> decalTextures; // was DecalTextures
	int monitor = 0; // was Monitor
	int monitorTexture = 0; // was MonitorTexture
	int camBaseObj = 0; // was CamBaseOBJ
	int camObj = 0; // was CamOBJ
	int liquidObj = 0; // was LiquidObj
	int mtfObj = 0; // was MTFObj
	int guardObj = 0; // was GuardObj
	int classDObj = 0; // was ClassDObj
	int apacheObj = 0; // was ApacheObj
	int apacheRotorObj = 0; // was ApacheRotorObj
};

struct Sfx {
	int hissSfx = 0; // was HissSFX
	int buttonSfx = 0; // was ButtonSFX
	int explosionSfx = 0; // was ExplosionSFX
	bbArray<int> radioChn; // was RadioCHN
	// ----------------------------------------------  Sounds -----------------------------------------------------
	bbVec<int, 11> tempSounds; // was TempSounds
	int tempSoundChn = 0; // was TempSoundCHN
	int tempSoundIndex = 0; // was TempSoundIndex
	bbArray<int> openDoorSfx; // was OpenDoorSFX
	bbArray<int> closeDoorSfx; // was CloseDoorSFX
	int keyCardSfx1 = 0; // was KeyCardSFX1
	int keyCardSfx2 = 0; // was KeyCardSFX2
	int buttonSfx2 = 0; // was ButtonSFX2
	int scannerSfx1 = 0; // was ScannerSFX1
	int scannerSfx2 = 0; // was ScannerSFX2
	int openDoorFastSfx = 0; // was OpenDoorFastSFX
	int cautionSfx = 0; // was CautionSFX
	int nuclearSirenSfx = 0; // was NuclearSirenSFX
	int cameraSfx = 0; // was CameraSFX
	int stoneDragSfx = 0; // was StoneDragSFX
	int gunshotSfx = 0; // was GunshotSFX
	int gunshot2Sfx = 0; // was Gunshot2SFX
	int gunshot3Sfx = 0; // was Gunshot3SFX
	int bullethitSfx = 0; // was BullethitSFX
	int teslaIdleSfx = 0; // was TeslaIdleSFX
	int teslaActivateSfx = 0; // was TeslaActivateSFX
	int teslaPowerUpSfx = 0; // was TeslaPowerUpSFX
	int magnetUpSfx = 0; // was MagnetUpSFX
	int magnetDownSfx = 0; // was MagnetDownSFX
	int femurBreakerSfx = 0; // was FemurBreakerSFX
	int endBreathChn = 0; // was EndBreathCHN
	int endBreathSfx = 0; // was EndBreathSFX
	bbArray<int> decaySfx; // was DecaySFX
	int burstSfx = 0; // was BurstSFX
	bbArray<int> rustleSfx; // was RustleSFX
	int use914Sfx = 0; // was Use914SFX
	int death914Sfx = 0; // was Death914SFX
	bbArray<int> dripSfx; // was DripSFX
	int leverSfx = 0; // was LeverSFX
	int lightSfx = 0; // was LightSFX
	int buttGhostSfx = 0; // was ButtGhostSFX
	bbArray<int> radioSfx; // was RadioSFX
	int radioSquelch = 0; // was RadioSquelch
	int radioStatic = 0; // was RadioStatic
	int radioBuzz = 0; // was RadioBuzz
	int elevatorBeepSfx = 0; // was ElevatorBeepSFX
	int elevatorMoveSfx = 0; // was ElevatorMoveSFX
	bbArray<int> pickSfx; // was PickSFX
	bbArray<int> ambientSfxAmount; // was AmbientSFXAmount
	bbArray<int> ambientSfx; // was AmbientSFX
	bbArray<int> oldManSfx; // was OldManSFX
	bbArray<int> scp173Sfx; // was Scp173SFX
	bbArray<int> horrorSfx; // was HorrorSFX
	bbArray<int> introSfx; // was IntroSFX
	// IntroSFX(13) = LoadSound_Strict("SFX\intro\shoot1.ogg")
	// IntroSFX(14) = LoadSound_Strict("SFX\intro\shoot2.ogg")
	bbArray<int> alarmSfx; // was AlarmSFX
	int heartBeatSfx = 0; // was HeartBeatSFX
	int vomitSfx = 0; // was VomitSFX
	bbArray<int> breathSfx; // was BreathSFX
	int breathChn = 0; // was BreathCHN
	bbArray<int> neckSnapSfx; // was NeckSnapSFX
	bbArray<int> damageSfx; // was DamageSFX
	bbArray<int> mtfSfx; // was MTFSFX
	bbArray<int> coughSfx; // was CoughSFX
	int coughChn = 0; // was CoughCHN
	int vomitChn = 0; // was VomitCHN
	int machineSfx = 0; // was MachineSFX
	int apacheSfx = 0; // was ApacheSFX
	// (normal/metal, walk/run, id)
	bbArray<int> stepSfx; // was StepSFX
	bbArray<int> step2Sfx; // was Step2SFX
};

struct MusicState {
	int consoleFlush = 0; // was ConsoleFlush
	int consoleFlushSnd = 0; // was ConsoleFlushSnd
	int consoleMusFlush = 0; // was ConsoleMusFlush
	int consoleMusPlay = 0; // was ConsoleMusPlay
	// The Music now has to be pre-defined, as the new system uses streaming instead of the usual sound loading system Blitz3D has
	bbArray<std::string> trackNames; // was Music
	// Global MusicCHN% = StreamSound_Strict("SFX\Music\"+Music(2)+".ogg", MusicVolume, CurrMusicStream)
	int currMusicStream = 0; // was CurrMusicStream
	int musicChn = 0; // was MusicCHN
	float currMusicVolume = 0.0f; // was CurrMusicVolume
	int nowPlaying = 0; // was NowPlaying
	int shouldPlay = 0; // was ShouldPlay
	int currMusic = 0; // was CurrMusic
	int ambientSfxChn = 0; // was AmbientSFXCHN
	int currAmbientSfx = 0; // was CurrAmbientSFX
	// New Sounds and Meshes/Other things in SCP:CB 1.3 - ENDSHN
	// Global NTF_1499EnterSFX% = LoadSound_Strict("SFX\SCP\1499\Enter.ogg")
	// Global NTF_1499LeaveSFX% = LoadSound_Strict("SFX\SCP\1499\Exit.ogg")
	int playCustomMusic = 0; // was PlayCustomMusic
	int customMusic = 0; // was CustomMusic
	int customMusicChn = 0; // the custom music's channel; v1.3.11 kept it in MusicCHN, which holds the music stream
	int userTrackCheck = 0; // was UserTrackCheck
	int userTrackCheck2 = 0; // was UserTrackCheck2
	int userTrackMusicAmount = 0; // was UserTrackMusicAmount
	int currUserTrack = 0; // was CurrUserTrack
	int userTrackFlag = 0; // was UserTrackFlag
	bbArray<std::string> userTrackName; // was UserTrackName
	int intercomStreamChn = 0; // was IntercomStreamCHN
};

struct ConsoleState {
	int usedConsole = 0; // was UsedConsole
	// ----------------------------------------------  Console -----------------------------------------------------
	int consoleOpen = 0; // was ConsoleOpen
	std::string consoleInput; // was ConsoleInput
	float consoleScroll = 0.0f; // was ConsoleScroll
	int consoleScrollDragging = 0; // was ConsoleScrollDragging
	int consoleMouseMem = 0; // was ConsoleMouseMem
	bbRef<ConsoleMsg> consoleReissue; // was ConsoleReissue
	int consoleR = 0; // was ConsoleR
	int consoleG = 0; // was ConsoleG
	int consoleB = 0; // was ConsoleB
};

struct MenuState {
	int menuBack = 0; // was MenuBack
	int menuText = 0; // was MenuText
	int menu173 = 0; // was Menu173
	int quickLoadIcon = 0; // was QuickLoadIcon
	bbArray<int> menuBlinkTimer; // was MenuBlinkTimer
	bbArray<int> menuBlinkDuration; // was MenuBlinkDuration
	std::string menuStr; // was MenuStr
	int menuStrX = 0; // was MenuStrX
	int menuStrY = 0; // was MenuStrY
	int mainMenuTab = 0; // was MainMenuTab
	int selectedInputBox = 0; // was SelectedInputBox
	std::string saveToDelete; // was SaveMSG
	int saveGameAmount = 0; // was SaveGameAmount
	bbArray<std::string> saveGames; // was SaveGames
	bbArray<std::string> saveGameTime; // was SaveGameTime
	bbArray<std::string> saveGameDate; // was SaveGameDate
	bbArray<std::string> saveGameVersion; // was SaveGameVersion
	int savedMapsAmount = 0; // was SavedMapsAmount
	bbArray<std::string> savedMaps; // was SavedMaps
	bbArray<std::string> savedMapsAuthor; // was SavedMapsAuthor
	std::string selectedMap; // was SelectedMap
	int currLoadGamePage = 0; // was CurrLoadGamePage
	int onSliderId = 0; // was OnSliderID
	int onBar = 0; // was OnBar
	float scrollBarY = 0.0f; // was ScrollBarY
	float scrollMenuHeight = 0.0f; // was ScrollMenuHeight
	std::string versionNumber; // was VersionNumber
	int menuWhite = 0; // was MenuWhite
	int menuBlack = 0; // was MenuBlack
	bbArray<int> arrowImg; // was ArrowIMG
	int launcherImg = 0; // was LauncherIMG
	int selectedGfxMode = 0; // was SelectedGFXMode
	int totalGfxModes = 0; // was TotalGFXModes
	int gfxModes = 0; // was GFXModes
	bbArray<int> gfxModeWidths; // was GfxModeWidths
	bbArray<int> gfxModeHeights; // was GfxModeHeights
	bbRef<LoadingScreen> selectedLoadingScreen; // was SelectedLoadingScreen
	int loadingScreenAmount = 0; // was LoadingScreenAmount
	int loadingScreenText = 0; // was LoadingScreenText
	int loadingBack = 0; // was LoadingBack
	int blinkMeterImg = 0; // was BlinkMeterIMG
	int menuTestImg = 0; // was Menu_TestIMG
	float menuRoomScale = 0.0f; // was menuroomscale
	std::string currMenuTestImg; // was CurrMenu_TestIMG
	// Countdown to the next grey menu string. MenuBlinkTimer(1) did this as an int, and the rounded
	// MenuBlinkTimer(1) - FPSfactor never moved above 140 FPS (FPSfactor below 0.5), so the strings never showed.
	float menuStrTimer = 0.0f; // was MenuStrTimer
};

struct SaveState {
	std::string savePath; // was SavePath
	// nykyisen tallennuksen nimi ja samalla missa kansiossa tallennustiedosto sijaitsee saves-kansiossa
	std::string currSave; // was CurrSave
	int quickLoadPercent = 0; // was QuickLoadPercent
	float quickLoadPercentDisplayTimer = 0.0f; // was QuickLoadPercent_DisplayTimer
	bbRef<Event> quickLoadCurrEvent; // was QuickLoad_CurrEvent
	// Only change this if the version given isn't working with the current build version - ENDSHN
	std::string compatibleNumber; // was CompatibleNumber
	int gameSaved = 0; // was GameSaved
	int canSave = 0; // was CanSave
	int playTime = 0; // was PlayTime
	std::string saveMsg; // was Save_MSG
	float saveMsgTimer = 0.0f; // was Save_MSG_Timer
	float saveMsgY = 0.0f; // was Save_MSG_Y
};

struct Display {
	int aaSelectedFont = 0; // was AASelectedFont
	int aaTextCam = 0; // was AATextCam
	bbVec<int, 151> aaTextSprite; // was AATextSprite
	int aaCharW = 0; // was AACharW
	int aaCharH = 0; // was AACharH
	int aaCamViewW = 0; // was AACamViewW
	int aaCamViewH = 0; // was AACamViewH
	// -- Get the width and height of the desktop and place them into these globals.
	int desktopScreenWidth = 0; // was G_desktop_screen_width
	int desktopScreenHeight = 0; // was G_desktop_screen_height
	int viewportX = 0; // was G_viewport_x
	int viewportY = 0; // was G_viewport_y
	int viewportWidth = 0; // was G_viewport_width
	int viewportHeight = 0; // was G_viewport_height
	// -- Get the OS handle of the app window.
	int appHandle = 0; // was G_app_handle
	int arkBlurImage = 0; // was ark_blur_image
	int arkBlurTexture = 0; // was ark_blur_texture
	int arkSw = 0; // was ark_sw
	int arkSh = 0; // was ark_sh
	int arkBlurCam = 0; // was ark_blur_cam
	int fresizeImage = 0; // was fresize_image
	int fresizeTexture = 0; // was fresize_texture
	int fresizeTexture2 = 0; // was fresize_texture2
	int fresizeCam = 0; // was fresize_cam
	int wireframeState = 0; // was WireframeState
	int realGraphicWidth = 0; // was RealGraphicWidth
	int realGraphicHeight = 0; // was RealGraphicHeight
	float aspectRatioRatio = 0.0f; // was AspectRatioRatio
	int currTrisAmount = 0; // was CurrTrisAmount
};

// The content registries (ARCHITECTURE.md 7.2). Each content step adds its registry here.
struct Registries {
	core::Registry<AchievementDef> achievements; // key "s<index>" for the base achievements
	core::Registry<ConsoleCommand> console; // key = lower-case command name; the other names through alias()
	core::Registry<RoomType> rooms; // key = room template name (the section of Data/rooms.ini)
	core::Registry<ItemKind> itemKinds; // key = tempname; a branch of several tempnames has an entry for each
	core::OrderedRules<CombineRule> combine; // dragging one item onto another in the inventory; first match wins
	core::Registry<Refine914> refineByName; // key = item template name; SCP-914's recipes, an entry for each name
	core::Registry<Refine914> refineByKind; // key = tempname; asked when no name matches
	core::Registry<NpcType> npcTypes; // key = the NpcKind name in lower case ("scp173"); findNpcType by NPCtype number
	core::Registry<EventType> events; // key = event name
	core::Registry<ModSaveHooks> saveHooks; // key = mod id: the mod's data in the sidecar of a save (save/save.h)
};

struct Game {
	Options options; // options.ini values and key binds
	Clock clock; // frame time and the FPS counter
	InputState input; // the mouse as sampled each frame, mouse-look limits
	Player player; // collider, head and camera, condition, what is worn, inventory, cheats
	Hud hud; // messages, what is open, keypad, ending and credits screens
	WorldState world; // the current room, map grids, the SCPs, MTF and 1499 state, lights, sky, id counters
	Assets assets; // meshes, textures, images and fonts
	Sfx sfx; // sound handles and effect channels
	MusicState music; // music, ambience and user tracks
	ConsoleState console; // the console's own state
	MenuState menu; // main menu, launcher, loading screens, save list
	SaveState saves; // current save, save messages, quick-load state
	Display display; // window and viewport metrics, post-processing and AA text
	Registries reg; // content registries
	ModList mods; // the mods, active ones in priority order (mod/mod_manager.h)
};

extern Game gGame; // defined in app/game_state.cpp
inline Game &game() {
	return gGame;
}
