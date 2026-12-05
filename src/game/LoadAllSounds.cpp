// Machine-translated from LoadAllSounds.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

void LoadAllSounds() {
	int i = 0;
	// Dim OpenDoorSFX%(3,3), CloseDoorSFX%(3,3)
	for (i = 0; i <= 2; i++) {
		OpenDoorSFX(0, i) = LoadSound_Strict("SFX\\Door\\DoorOpen" + bbStr(i + 1) + ".ogg");
		CloseDoorSFX(0, i) = LoadSound_Strict("SFX\\Door\\DoorClose" + bbStr(i + 1) + ".ogg");
		OpenDoorSFX(2, i) = LoadSound_Strict("SFX\\Door\\Door2Open" + bbStr(i + 1) + ".ogg");
		CloseDoorSFX(2, i) = LoadSound_Strict("SFX\\Door\\Door2Close" + bbStr(i + 1) + ".ogg");
		OpenDoorSFX(3, i) = LoadSound_Strict("SFX\\Door\\ElevatorOpen" + bbStr(i + 1) + ".ogg");
		CloseDoorSFX(3, i) = LoadSound_Strict("SFX\\Door\\ElevatorClose" + bbStr(i + 1) + ".ogg");
	}
	for (i = 0; i <= 1; i++) {
		OpenDoorSFX(1, i) = LoadSound_Strict("SFX\\Door\\BigDoorOpen" + bbStr(i + 1) + ".ogg");
		CloseDoorSFX(1, i) = LoadSound_Strict("SFX\\Door\\BigDoorClose" + bbStr(i + 1) + ".ogg");
	}

	KeyCardSFX1 = LoadSound_Strict("SFX\\Interact\\KeyCardUse1.ogg");
	KeyCardSFX2 = LoadSound_Strict("SFX\\Interact\\KeyCardUse2.ogg");
	ButtonSFX2 = LoadSound_Strict("SFX\\Interact\\Button2.ogg");
	ScannerSFX1 = LoadSound_Strict("SFX\\Interact\\ScannerUse1.ogg");
	ScannerSFX2 = LoadSound_Strict("SFX\\Interact\\ScannerUse2.ogg");

	OpenDoorFastSFX = LoadSound_Strict("SFX\\Door\\DoorOpenFast.ogg");
	CautionSFX = LoadSound_Strict("SFX\\Room\\LockroomSiren.ogg");

	// NuclearSirenSFX%

	CameraSFX = LoadSound_Strict("SFX\\General\\Camera.ogg");

	StoneDragSFX = LoadSound_Strict("SFX\\SCP\\173\\StoneDrag.ogg");

	GunshotSFX = LoadSound_Strict("SFX\\General\\Gunshot.ogg");
	Gunshot2SFX = LoadSound_Strict("SFX\\General\\Gunshot2.ogg");
	Gunshot3SFX = LoadSound_Strict("SFX\\General\\BulletMiss.ogg");
	BullethitSFX = LoadSound_Strict("SFX\\General\\BulletHit.ogg");

	TeslaIdleSFX = LoadSound_Strict("SFX\\Room\\Tesla\\Idle.ogg");
	TeslaActivateSFX = LoadSound_Strict("SFX\\Room\\Tesla\\WindUp.ogg");
	TeslaPowerUpSFX = LoadSound_Strict("SFX\\Room\\Tesla\\PowerUp.ogg");

	MagnetUpSFX = LoadSound_Strict("SFX\\Room\\106Chamber\\MagnetUp.ogg");
	MagnetDownSFX = LoadSound_Strict("SFX\\Room\\106Chamber\\MagnetDown.ogg");
	// FemurBreakerSFX%
	// EndBreathCHN%
	// EndBreathSFX%

	// Dim DecaySFX%(5)
	for (i = 0; i <= 3; i++) {
		DecaySFX(i) = LoadSound_Strict("SFX\\SCP\\106\\Decay" + bbStr(i) + ".ogg");
	}

	BurstSFX = LoadSound_Strict("SFX\\Room\\TunnelBurst.ogg");

	// DrawLoading(20, True)

	// Dim RustleSFX%(3)
	for (i = 0; i <= 2; i++) {
		RustleSFX(i) = LoadSound_Strict("SFX\\SCP\\372\\Rustle" + bbStr(i) + ".ogg");
	}

	Death914SFX = LoadSound_Strict("SFX\\SCP\\914\\PlayerDeath.ogg");
	Use914SFX = LoadSound_Strict("SFX\\SCP\\914\\PlayerUse.ogg");

	// Dim DripSFX%(4)
	for (i = 0; i <= 3; i++) {
		DripSFX(i) = LoadSound_Strict("SFX\\Character\\D9341\\BloodDrip" + bbStr(i) + ".ogg");
	}

	LeverSFX = LoadSound_Strict("SFX\\Interact\\LeverFlip.ogg");
	LightSFX = LoadSound_Strict("SFX\\General\\LightSwitch.ogg");

	ButtGhostSFX = LoadSound_Strict("SFX\\SCP\\Joke\\789J.ogg");

	// Dim RadioSFX(5,10)
	RadioSFX(1, 0) = LoadSound_Strict("SFX\\Radio\\RadioAlarm.ogg");
	RadioSFX(1, 1) = LoadSound_Strict("SFX\\Radio\\RadioAlarm2.ogg");
	for (i = 0; i <= 8; i++) {
		RadioSFX(2, i) = LoadSound_Strict("SFX\\Radio\\scpradio" + bbStr(i) + ".ogg");
	}
	RadioSquelch = LoadSound_Strict("SFX\\Radio\\squelch.ogg");
	RadioStatic = LoadSound_Strict("SFX\\Radio\\static.ogg");
	RadioBuzz = LoadSound_Strict("SFX\\Radio\\buzz.ogg");

	ElevatorBeepSFX = LoadSound_Strict("SFX\\General\\Elevator\\Beep.ogg");
	ElevatorMoveSFX = LoadSound_Strict("SFX\\General\\Elevator\\Moving.ogg");

	// Dim PickSFX%(10)
	for (i = 0; i <= 3; i++) {
		PickSFX(i) = LoadSound_Strict("SFX\\Interact\\PickItem" + bbStr(i) + ".ogg");
	}

	// AmbientSFXCHN%
	// CurrAmbientSFX%
	// Dim AmbientSFXAmount(6)
	// 0 = light containment, 1 = heavy containment, 2 = entrance
	AmbientSFXAmount(0) = 11;
	AmbientSFXAmount(1) = 11;
	AmbientSFXAmount(2) = 12;
	// 3 = general, 4 = pre-breach
	AmbientSFXAmount(3) = 15;
	AmbientSFXAmount(4) = 5;
	// 5 = forest
	AmbientSFXAmount(5) = 10;

	// Dim AmbientSFX%(6, 15)

	// Dim OldManSFX%(6)
	for (i = 0; i <= 2; i++) {
		OldManSFX(i) = LoadSound_Strict("SFX\\SCP\\106\\Corrosion" + bbStr(i + 1) + ".ogg");
	}
	OldManSFX(3) = LoadSound_Strict("SFX\\SCP\\106\\Laugh.ogg");
	OldManSFX(4) = LoadSound_Strict("SFX\\SCP\\106\\Breathing.ogg");
	OldManSFX(5) = LoadSound_Strict("SFX\\Room\\PocketDimension\\Enter.ogg");
	for (i = 0; i <= 2; i++) {
		OldManSFX(6 + i) = LoadSound_Strict("SFX\\SCP\\106\\WallDecay" + bbStr(i + 1) + ".ogg");
	}

	// Dim Scp173SFX%(3)
	for (i = 0; i <= 2; i++) {
		Scp173SFX(i) = LoadSound_Strict("SFX\\SCP\\173\\Rattle" + bbStr(i + 1) + ".ogg");
	}

	// Dim HorrorSFX%(20)
	for (i = 0; i <= 11; i++) {
		HorrorSFX(i) = LoadSound_Strict("SFX\\Horror\\Horror" + bbStr(i) + ".ogg");
	}
	for (i = 14; i <= 15; i++) {
		HorrorSFX(i) = LoadSound_Strict("SFX\\Horror\\Horror" + bbStr(i) + ".ogg");
	}

	// DrawLoading(25, True)

	// Dim IntroSFX%(20)

	for (i = 7; i <= 9; i++) {
		IntroSFX(i) = LoadSound_Strict("SFX\\Room\\Intro\\Bang" + bbStr(i - 6) + ".ogg");
	}
	for (i = 10; i <= 12; i++) {
		IntroSFX(i) = LoadSound_Strict("SFX\\Room\\Intro\\Light" + bbStr(i - 9) + ".ogg");
	}
	// IntroSFX(13) = LoadSound_Strict("SFX\intro\shoot1.ogg")
	// IntroSFX(14) = LoadSound_Strict("SFX\intro\shoot2.ogg")
	IntroSFX(15) = LoadSound_Strict("SFX\\Room\\Intro\\173Vent.ogg");

	// Dim AlarmSFX%(5)
	AlarmSFX(0) = LoadSound_Strict("SFX\\Alarm\\Alarm.ogg");
	// AlarmSFX(1) = LoadSound_Strict("SFX\Alarm\Alarm2.ogg")
	AlarmSFX(2) = LoadSound_Strict("SFX\\Alarm\\Alarm3.ogg");

	// room_gw alarms
	AlarmSFX(3) = LoadSound_Strict("SFX\\Alarm\\Alarm4.ogg");
	AlarmSFX(4) = LoadSound_Strict("SFX\\Alarm\\Alarm5.ogg");

	// Dim CommotionState%(23)

	HeartBeatSFX = LoadSound_Strict("SFX\\Character\\D9341\\Heartbeat.ogg");

	// VomitSFX%

	// Dim BreathSFX(2,5)
	// BreathCHN%
	for (i = 0; i <= 4; i++) {
		BreathSFX(0, i) = LoadSound_Strict("SFX\\Character\\D9341\\breath" + bbStr(i) + ".ogg");
		BreathSFX(1, i) = LoadSound_Strict("SFX\\Character\\D9341\\breath" + bbStr(i) + "gas.ogg");
	}

	// Dim NeckSnapSFX(3)
	for (i = 0; i <= 2; i++) {
		NeckSnapSFX(i) = LoadSound_Strict("SFX\\SCP\\173\\NeckSnap" + bbStr(i + 1) + ".ogg");
	}

	// Dim DamageSFX%(9)
	for (i = 0; i <= 8; i++) {
		DamageSFX(i) = LoadSound_Strict("SFX\\Character\\D9341\\Damage" + bbStr(i + 1) + ".ogg");
	}

	// Dim MTFSFX%(8)

	// Dim CoughSFX%(3)
	// CoughCHN%
	// VomitCHN%
	for (i = 0; i <= 2; i++) {
		CoughSFX(i) = LoadSound_Strict("SFX\\Character\\D9341\\Cough" + bbStr(i + 1) + ".ogg");
	}

	MachineSFX = LoadSound_Strict("SFX\\SCP\\914\\Refining.ogg");

	ApacheSFX = LoadSound_Strict("SFX\\Character\\Apache\\Propeller.ogg");

	// CurrStepSFX
	// Dim StepSFX%(4, 2, 8) ;(normal/metal, walk/run, id)
	for (i = 0; i <= 7; i++) {
		StepSFX(0, 0, i) = LoadSound_Strict("SFX\\Step\\Step" + bbStr(i + 1) + ".ogg");
		StepSFX(1, 0, i) = LoadSound_Strict("SFX\\Step\\StepMetal" + bbStr(i + 1) + ".ogg");
		StepSFX(0, 1, i) = LoadSound_Strict("SFX\\Step\\Run" + bbStr(i + 1) + ".ogg");
		StepSFX(1, 1, i) = LoadSound_Strict("SFX\\Step\\RunMetal" + bbStr(i + 1) + ".ogg");
		if (i < 3) {
			StepSFX(2, 0, i) = LoadSound_Strict("SFX\\Character\\MTF\\Step" + bbStr(i + 1) + ".ogg");
			StepSFX(3, 0, i) = LoadSound_Strict("SFX\\SCP\\049\\Step" + bbStr(i + 1) + ".ogg");
		}
		if (i < 4) {
			StepSFX(4, 0, i) = LoadSound_Strict("SFX\\Step\\SCP\\StepSCP" + bbStr(i + 1) + ".ogg"); // new one 1.3.9
		}
	}

	// Dim Step2SFX(6)
	for (i = 0; i <= 2; i++) {
		Step2SFX(i) = LoadSound_Strict("SFX\\Step\\StepPD" + bbStr(i + 1) + ".ogg");
		Step2SFX(i + 3) = LoadSound_Strict("SFX\\Step\\StepForest" + bbStr(i + 1) + ".ogg");
	}
}

// ~IDEal Editor Parameters:
// ~F#0
// ~C#Blitz3D
