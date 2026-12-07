#include "game.h"
#include "content/register_base.h"

// The update handler of the event room2servers, SCP-096 in the server room (docs/ARCHITECTURE.md 7.5), in a file of
// its own because it is over about 300 lines. extract.py moves it here from the event chain in
// event/update_events.cpp with the job tools/refactor/jobs/M24/room2servers.json. The handler is the body of its
// branch, token for token.

static EventFlow updateRoom2servers(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Decal> &de = s.de;
	int &i = s.i;
	int &temp = s.temp;
	float &x = s.x;
	float &z = s.z;
	if (bbEq(e->EventState, 0.0f)) {
		if (PlayerRoom == e->room) {
			// close the doors when the player enters the room
			UseDoor(e->room->RoomDoors[0], 0);
			e->room->RoomDoors[0]->locked = 1;
			UseDoor(e->room->RoomDoors[1], 0);
			e->room->RoomDoors[1]->locked = 1;

			if (Curr096 == nullptr) {
				Curr096 = CreateNPC(NPCtype096, EntityX(e->room->Objects[6], 1), EntityY(e->room->Objects[6], 1) + 0.1f, EntityZ(e->room->Objects[6], 1));
			} else {
				PositionEntity(Curr096->Collider, EntityX(e->room->Objects[6], 1), EntityY(e->room->Objects[6], 1) + 0.1f, EntityZ(e->room->Objects[6], 1), 1);
			}

			RotateEntity(Curr096->Collider, 0.0f, float(e->room->angle + 270), 0.0f, 1);
			ResetEntity(Curr096->Collider);
			Curr096->State = 6.0f;
			Curr096->State2 = 700.0f;

			LoadEventSound(e, "SFX\\Character\\Guard\\096ServerRoom1.ogg");
			e->SoundCHN = PlaySound_Strict(e->Sound);

			e->room->NPC[0] = CreateNPC(NPCtypeGuard, EntityX(e->room->Objects[7], 1), EntityY(e->room->Objects[7], 1), EntityZ(e->room->Objects[7], 1));

			GiveAchievement(Achv::Scp096);

			e->EventState = 1.0f;
		}
	} else if (e->EventState < 3150.0f) {
		if (Rand(200) < 5 && PlayerRoom == e->room) {
			LightBlink = Rnd(1.0f, 2.0f);
			if (Rand(5) == 1) {
				float tmp5 = Rnd(0.1f, 0.3f);
				PlaySound2(IntroSFX(Rand(10, 12)), Camera, e->room->obj, 8.0f, tmp5);
			}
		}

		e->EventState = Min(e->EventState + FPSfactor, 3010.0f);

		if (e->room->NPC[0] != nullptr) {
			//						If e\EventState < 70*13 Then
			//
			//							If e\EventState > 70*8 Then
			//								Curr096\State=Min(Max(2,Curr096\State),3)
			//								Curr096\State2=70*10
			//							Else
			//								Curr096\State = 5
			//								PointEntity Curr096\Collider, e\room\Objects[9]
			//								RotateEntity Curr096\Collider, 0, EntityYaw(Curr096\Collider,True),0,True
			//								If EntityDistance(Curr096\Collider, e\room\Objects[8])<2.4 Then
			//									Curr096\State2 = 0
			//								Else
			//									Curr096\State2 = 1001
			//								EndIf
			//							EndIf
			//
			//							e\room\NPC[0]\State=13
			//							;SetAnimTime e\room\NPC[0]\obj, 115
			//							PointEntity e\room\NPC[0]\Collider, Curr096\Collider
			//						ElseIf e\EventState-FPSfactor =< 70*15 Then ;walk to the doorway
			//							If e\EventState > 70*15 Then
			//								e\room\NPC[0]\State=14
			//								;e\room\NPC[0]\PathStatus = FindPath(e\room\NPC[0], EntityX(e\room\Objects[8],True),0.5,EntityZ(e\room\Objects[8],True))
			//								e\room\NPC[0]\PathStatus = FindPath(e\room\NPC[0], EntityX(Curr096\Collider,True),0.4,EntityZ(Curr096\Collider,True))
			//								e\room\NPC[0]\PathTimer=300
			//							EndIf
			//						ElseIf e\EventState<70*20 Then
			//							If e\room\NPC[0]\PathStatus=0 Then
			//								e\room\RoomDoors[2]\open = False
			//
			//								e\room\NPC[0]\State=13
			//								;SetAnimTime e\room\NPC[0]\obj, 115
			//								PointEntity e\room\NPC[0]\obj, Curr096\Collider
			//								RotateEntity (e\room\NPC[0]\Collider, 0, CurveAngle(EntityYaw(e\room\NPC[0]\obj),EntityYaw(e\room\NPC[0]\Collider),30),0)
			//
			//							EndIf
			//						Else ;start walking away
			//
			//							If Curr096\State = 4 Then ;shoot at 096 when it starts attacking
			//								Curr096\LastSeen=1
			//
			//								e\room\NPC[0]\State = 2
			//								PointEntity e\room\NPC[0]\obj, Curr096\Collider
			//								RotateEntity (e\room\NPC[0]\Collider, 0, CurveAngle(EntityYaw(e\room\NPC[0]\obj),EntityYaw(e\room\NPC[0]\Collider),30),0)
			//								If PlayerRoom = e\room Then LightBlink = (e\room\NPC[0]\Reload)+Rnd(0.5,2.0)
			//								Curr096\Target = e\room\NPC[0]
			//							Else
			//								If e\EventState>70*22 Then Curr096\State = 4
			//								If e\room\NPC[0]\State=13 Then
			//									e\room\NPC[0]\State=14
			//									e\room\NPC[0]\PathStatus = FindPath(e\room\NPC[0], EntityX(e\room\obj,True),0.4,EntityZ(e\room\obj,True))
			//									e\room\NPC[0]\PathTimer=300
			//									e\room\NPC[0]\Speed = e\room\NPC[0]\Speed*1.8 ;Making the guard walking a bit faster
			//								EndIf
			//							EndIf
			//						EndIf
			//
			//						Curr096\Target = e\room\NPC[0]
			//						If AnimTime(Curr096\obj)>25 And AnimTime(Curr096\obj)<150 Then
			//							FreeSound_Strict e\Sound : e\Sound = 0
			//							e\Sound=LoadSound_Strict("SFX\Character\Guard\096ServerRoom2.ogg")
			//							e\SoundCHN=PlaySound_Strict(e\Sound)
			//
			//							Curr096\CurrSpeed = 0
			//
			//							For i = 0 To 6
			//								If e\room\angle = 0 Or e\room\angle = 180 Then
			//									de.Decals = CreateDecal(Rand(2,3), e\room\x-Rnd(197,199)*Cos(e\room\angle)*RoomScale, 1.0, e\room\z+(140.0*(i-3))*RoomScale,0,e\room\angle+90,Rnd(360))
			//									de\size = Rnd(0.8,0.85) : de\sizechange = 0.001
			//									de.Decals = CreateDecal(Rand(2,3), e\room\x-Rnd(197,199)*Cos(e\room\angle)*RoomScale, 1.0, e\room\z+(140.0*(i-3))*RoomScale,0,e\room\angle-90,Rnd(360))
			//									de\size = Rnd(0.8,0.85) : de\sizechange = 0.001
			//								Else
			//									de.Decals = CreateDecal(Rand(2,3), e\room\x+(140.0*(i-3))*RoomScale, 1.0, e\room\z-Rnd(197,199)*Sin(e\room\angle)*RoomScale-Rnd(0.001,0.003),0,e\room\angle+90,Rnd(360))
			//									de\size = Rnd(0.8,0.85) : de\sizechange = 0.001
			//									de.Decals = CreateDecal(Rand(2,3), e\room\x+(140.0*(i-3))*RoomScale, 1.0, e\room\z-Rnd(197,199)*Sin(e\room\angle)*RoomScale-Rnd(0.001,0.003),0,e\room\angle-90,Rnd(360))
			//									de\size = Rnd(0.8,0.85) : de\sizechange = 0.001
			//								EndIf
			//								de.Decals = CreateDecal(Rand(2,3), EntityX(e\room\NPC[0]\Collider)+Rnd(-2,2),Rnd(0.001,0.003),EntityZ(e\room\NPC[0]\Collider)+Rnd(-2,2),90,Rnd(360),0)
			//
			//							Next
			//							de\Size = Rnd(0.5,0.7)
			//							ScaleSprite(de\obj, de\Size,de\Size)
			//
			//							Curr096\State=5
			//
			//							RemoveNPC(e\room\NPC[0])
			//							e\room\NPC[0]=Null
			//
			//						EndIf

			Curr096->Target = e->room->NPC[0];

			if (e->EventState < 560.0f) {
				AnimateNPC(Curr096, 472.0f, 520.0f, 0.25f);
				PointEntity(e->room->NPC[0]->Collider, Curr096->Collider);
			} else if (e->EventState >= 560.0f && e->EventState < 700.0f) {
				// Checking at which side the player is
				if (EntityDistance(Collider, e->room->RoomDoors[0]->frameobj) < EntityDistance(Collider, e->room->RoomDoors[1]->frameobj)) {
					AnimateNPC(Curr096, 521.0f, 555.0f, 0.25f, 0);
					if (Curr096->Frame >= 554.5f) {
						e->EventState = 700.0f;
						Curr096->Frame = 677.0f;
						SetNPCFrame(Curr096, Curr096->Frame);
						Curr096->State = 1.0f;
						TurnEntity(Curr096->Collider, 0.0f, 180.0f, 0.0f);
						MoveEntity(Curr096->Collider, 0.0f, 0.0f, 0.3f);
					}
				} else {
					AnimateNPC(Curr096, 556.0f, 590.0f, 0.25f, 0);
					if (Curr096->Frame >= 589.5f) {
						e->EventState = 700.0f;
						Curr096->Frame = 677.0f;
						SetNPCFrame(Curr096, Curr096->Frame);
						Curr096->State = 1.0f;
						TurnEntity(Curr096->Collider, 0.0f, 180.0f, 0.0f);
						MoveEntity(Curr096->Collider, 0.0f, 0.0f, 0.3f);
					}
				}
				PointEntity(e->room->NPC[0]->Collider, Curr096->Collider);
			} else if (e->EventState >= 700.0f && e->EventState < 1400.0f) {
				Curr096->State = Min(Max(1.0f, Curr096->State), 3.0f);
				Curr096->State2 = Max(Curr096->State2, 840.0f);
				if (e->EventState - FPSfactor <= 1050.0f) { // walk to the doorway
					if (e->EventState > 1050.0f) {
						e->room->NPC[0]->State = 14.0f;
						e->room->NPC[0]->PathStatus = FindPath(e->room->NPC[0], EntityX(Curr096->Collider, 1), 0.4f, EntityZ(Curr096->Collider, 1));
						e->room->NPC[0]->PathTimer = 300.0f;
					} else {
						PointEntity(e->room->NPC[0]->Collider, Curr096->Collider);
					}
				}
				// If e\room\NPC[0]\PathStatus=0 Then
				if (EntityVisible(e->room->NPC[0]->Collider, Curr096->Collider)) {
					e->room->RoomDoors[2]->open = 0;
					e->room->NPC[0]->State = 13.0f;
					PointEntity(e->room->NPC[0]->obj, Curr096->Collider);
					RotateEntity(e->room->NPC[0]->Collider, 0.0f, CurveAngle(EntityYaw(e->room->NPC[0]->obj), EntityYaw(e->room->NPC[0]->Collider), 30.0f), 0.0f);
				}
			} else {
				if (bbEq(Curr096->State, 4.0f)) { // shoot at 096 when it starts attacking
					Curr096->LastSeen = 1;
					e->room->NPC[0]->State = 2.0f;
					PointEntity(e->room->NPC[0]->obj, Curr096->Collider);
					RotateEntity(e->room->NPC[0]->Collider, 0.0f, CurveAngle(EntityYaw(e->room->NPC[0]->obj), EntityYaw(e->room->NPC[0]->Collider), 30.0f), 0.0f);
					if (PlayerRoom == e->room) LightBlink = e->room->NPC[0]->Reload + Rnd(0.5f, 2.0f);
					Curr096->Target = e->room->NPC[0];
				} else {
					if (e->EventState > 1540.0f) Curr096->State = 4.0f;
					if (bbEq(e->room->NPC[0]->State, 13.0f)) {
						e->room->NPC[0]->State = 14.0f;
						e->room->NPC[0]->PathStatus = FindPath(e->room->NPC[0], EntityX(e->room->obj, 1), 0.4f, EntityZ(e->room->obj, 1));
						e->room->NPC[0]->PathTimer = 300.0f;
						e->room->NPC[0]->Speed *= 1.8f; // Making the guard walking a bit faster
					}
				}
			}

			if ((AnimTime(Curr096->obj) > 25.0f) & (AnimTime(Curr096->obj) < 150.0f)) {
				FreeSound_Strict(e->Sound);
				e->Sound = {};
				e->Sound = LoadSound_Strict("SFX\\Character\\Guard\\096ServerRoom2.ogg");
				e->SoundCHN = PlaySound_Strict(e->Sound);

				Curr096->CurrSpeed = 0.0f;

				for (i = 0; i <= 6; i++) {
					if (e->room->angle == 0 || e->room->angle == 180) {
						float tmp6 = Rnd(360.0f);
						float tmp7 = Rnd(197.0f, 199.0f);
						de = CreateDecal(Rand(2, 3), e->room->x - tmp7 * Cos(float(e->room->angle)) * RoomScale, 1.0f, e->room->z + 140.0f * float(i - 3) * RoomScale, 0.0f, float(e->room->angle + 90), tmp6);
						de->Size = Rnd(0.8f, 0.85f);
						de->SizeChange = 0.001f;
						float tmp8 = Rnd(360.0f);
						float tmp9 = Rnd(197.0f, 199.0f);
						de = CreateDecal(Rand(2, 3), e->room->x - tmp9 * Cos(float(e->room->angle)) * RoomScale, 1.0f, e->room->z + 140.0f * float(i - 3) * RoomScale, 0.0f, float(e->room->angle - 90), tmp8);
						de->Size = Rnd(0.8f, 0.85f);
						de->SizeChange = 0.001f;
					} else {
						float tmp10 = Rnd(197.0f, 199.0f);
						float tmp11 = Rnd(0.001f, 0.003f);
						float tmp12 = Rnd(360.0f);
						de = CreateDecal(Rand(2, 3), e->room->x + 140.0f * float(i - 3) * RoomScale, 1.0f, e->room->z - tmp10 * Sin(float(e->room->angle)) * RoomScale - tmp11, 0.0f, float(e->room->angle + 90), tmp12);
						de->Size = Rnd(0.8f, 0.85f);
						de->SizeChange = 0.001f;
						float tmp13 = Rnd(197.0f, 199.0f);
						float tmp14 = Rnd(0.001f, 0.003f);
						float tmp15 = Rnd(360.0f);
						de = CreateDecal(Rand(2, 3), e->room->x + 140.0f * float(i - 3) * RoomScale, 1.0f, e->room->z - tmp13 * Sin(float(e->room->angle)) * RoomScale - tmp14, 0.0f, float(e->room->angle - 90), tmp15);
						de->Size = Rnd(0.8f, 0.85f);
						de->SizeChange = 0.001f;
					}
					float tmp16 = Rnd(-2.0f, 2.0f);
					float tmp17 = Rnd(-2.0f, 2.0f);
					float tmp18 = Rnd(360.0f);
					float tmp19 = Rnd(0.001f, 0.003f);
					de = CreateDecal(Rand(2, 3), EntityX(e->room->NPC[0]->Collider) + tmp16, tmp19, EntityZ(e->room->NPC[0]->Collider) + tmp17, 90.0f, tmp18, 0.0f);
				}
				de->Size = Rnd(0.5f, 0.7f);
				ScaleSprite(de->obj, de->Size, de->Size);

				Curr096->State = 5.0f;
				StopStream_Strict(Curr096->SoundChn);
				Curr096->SoundChn = {};

				RemoveNPC(e->room->NPC[0]);
				e->room->NPC[0] = nullptr;
			}
		} else {
			if (e->EventState >= 2800.0f && e->EventState - FPSfactor < 2800.0f) { // open them again to let the player in
				e->room->RoomDoors[0]->locked = 0;
				e->room->RoomDoors[1]->locked = 0;
				UseDoor(e->room->RoomDoors[0], 0);
				UseDoor(e->room->RoomDoors[1], 0);
				FreeSound_Strict(e->Sound);
				e->Sound = {};
				e->room->RoomDoors[0]->locked = 1;
				e->room->RoomDoors[1]->locked = 1;
			}

			if (PlayerRoom == e->room) {
				if (e->SoundCHN != 0) {
					if (ChannelPlaying(e->SoundCHN)) {
						LightBlink = Rnd(0.5f, 6.0f);
						if (Rand(50) == 1) {
							float tmp20 = Rnd(0.1f, 0.3f);
							PlaySound2(IntroSFX(Rand(10, 12)), Camera, e->room->obj, 8.0f, tmp20);
						}
					}
				}

				if (e->room->angle == 0 || e->room->angle == 180) { // lock the player inside
					if (bbAbs(EntityX(Collider) - EntityX(e->room->obj, 1)) > 1.3f) {
						e->EventState = 3500.0f;
						e->Sound = {};
					}
				} else {
					if (bbAbs(EntityZ(Collider) - EntityZ(e->room->obj, 1)) > 1.3f) {
						e->EventState = 3500.0f;
						e->Sound = {};
					}
				}
			}
		}

	} else if (PlayerRoom == e->room) {
		temp = UpdateLever(e->room->Objects[1]); // power switch
		x = float(UpdateLever(e->room->Objects[3])); // fuel pump
		z = float(UpdateLever(e->room->Objects[5])); // generator

		// fuel pump on
		if (bbInt(x)) {
			e->EventState2 = Min(1.0f, e->EventState2 + FPSfactor / 350.0f);

			// generator on
			if (bbInt(z)) {
				if (e->Sound2 == 0) LoadEventSound(e, "SFX\\General\\GeneratorOn.ogg", 1);
				e->EventState3 = Min(1.0f, e->EventState3 + FPSfactor / 450.0f);
			} else {
				e->EventState3 = Max(0.0f, e->EventState3 - FPSfactor / 450.0f);
			}
		} else {
			e->EventState2 = Max(0.0f, e->EventState2 - FPSfactor / 350.0f);
			e->EventState3 = Max(0.0f, e->EventState3 - FPSfactor / 450.0f);
		}

		if (e->EventState2 > 0.0f) e->SoundCHN = LoopSound2(RoomAmbience[8], e->SoundCHN, Camera, e->room->Objects[3], 5.0f, e->EventState2 * 0.8f);
		if (e->EventState3 > 0.0f) e->SoundCHN2 = LoopSound2(e->Sound2, e->SoundCHN2, Camera, e->room->Objects[5], 6.0f, e->EventState3);

		if (int(temp == 0) & bbInt(x) & bbInt(z)) {
			e->room->RoomDoors[0]->locked = 0;
			e->room->RoomDoors[1]->locked = 0;
		} else {
			if (Rand(200) < 5) LightBlink = Rnd(0.5f, 1.0f);

			if (e->room->RoomDoors[0]->open) {
				e->room->RoomDoors[0]->locked = 0;
				UseDoor(e->room->RoomDoors[0], 0);
			}
			if (e->room->RoomDoors[1]->open) {
				e->room->RoomDoors[1]->locked = 0;
				UseDoor(e->room->RoomDoors[1], 0);
			}
			e->room->RoomDoors[0]->locked = 1;
			e->room->RoomDoors[1]->locked = 1;
		}
	}

	return EventFlow::Next;
}

static void registerUpdates(core::Registry<EventType> &reg) {
	content::add(reg, "room2servers", {.update = updateRoom2servers});
}

void content::registerEventsRoom2servers(Registries &reg) {
	registerUpdates(reg.events);
}
