#include "game.h"
#include "content/register_base.h"

// The update handlers of the events under about 300 lines whose rooms rooms.ini lists in the Heavy Containment Zone
// (docs/ARCHITECTURE.md 7.5). extract.py moves them here from the event chain in event/update_events.cpp with the
// jobs in tools/refactor/jobs/M21 and M22. Each handler is the body of its branch, token for token.

static EventFlow updateRoom2nuke(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &tex = s.tex;
	bbRef<Npc> &n = s.n;
	if (PlayerRoom == e->room) {
		e->EventState2 = UpdateElevators(e->EventState2, e->room->RoomDoors[0], e->room->RoomDoors[1], e->room->Objects[4], e->room->Objects[5], e);

		e->EventState = float(UpdateLever(e->room->Objects[1]));
		UpdateLever(e->room->Objects[3]);
	}

	if (bbEq(e->EventState3, 0.0f)) {
		n = CreateNPC(NPCtypeD, EntityX(e->room->Objects[6], 1), 0.5f, EntityZ(e->room->Objects[6], 1));
		RotateEntity(n->Collider, 0.0f, float(e->room->angle + 90), 0.0f);
		n->State = 3.0f;
		SetNPCFrame(n, 40.0f);
		n->IsDead = 1;
		n->texture = "GFX\\npcs\\body2.jpg";
		tex = LoadTexture_Strict(n->texture);
		EntityTexture(n->obj, tex);
		FreeTexture(tex);
		e->EventState3 = 1.0f;
	}
	return EventFlow::Next;
}

static EventFlow updateRoom2pipes106(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Decal> &d = s.d;
	int &pvt = s.pvt;
	if (!Contained106) {
		if (bbEq(e->EventState, 0.0f)) {
			if (PlayerRoom == e->room) e->EventState = 1.0f;
		} else {
			e->EventState += FPSfactor * 0.7f;
			// 0-50 = walk to the middle
			// 50-200 = look around
			// 200-250 = leave
			if (e->EventState < 50.0f) {
				Curr106->Idle = 1.0f;
				PositionEntity(Curr106->Collider, EntityX(e->room->Objects[0], 1), EntityY(Collider) - 0.15f, EntityZ(e->room->Objects[0], 1));
				PointEntity(Curr106->Collider, e->room->Objects[1]);
				MoveEntity(Curr106->Collider, 0.0f, 0.0f, EntityDistance(e->room->Objects[0], e->room->Objects[1]) * 0.5f * (e->EventState / 50.0f));
				AnimateNPC(Curr106, 284.0f, 333.0f, 0.02f * 35.0f);
			} else if (e->EventState < 200.0f) {
				Curr106->Idle = 1.0f;
				AnimateNPC(Curr106, 334.0f, 494.0f, 0.2f);

				PositionEntity(Curr106->Collider, (EntityX(e->room->Objects[0], 1) + EntityX(e->room->Objects[1], 1)) / 2.0f, EntityY(Collider) - 0.15f, (EntityZ(e->room->Objects[0], 1) + EntityZ(e->room->Objects[1], 1)) / 2.0f);
				// MoveEntity(Curr106\Collider, 0, 0, EntityDistance(e\room\Objects[0], e\room\Objects[1])*0.5)
				RotateEntity(Curr106->Collider, 0.0f, CurveValue(e->EventState, EntityYaw(Curr106->Collider), 30.0f), 0.0f, 1);
				if (EntityDistance(Curr106->Collider, Collider) < 4.0f) {
					pvt = CreatePivot();
					PositionEntity(pvt, EntityX(Curr106->Collider), EntityY(Curr106->Collider), EntityZ(Curr106->Collider));
					PointEntity(pvt, Collider);
					if (WrapAngle(EntityYaw(pvt) - EntityYaw(Curr106->Collider)) < 80.0f) {
						Curr106->State = -11.0f;
						Curr106->Idle = 0.0f;
						PlaySound_Strict(HorrorSFX(10));
						e->EventState = 260.0f;
					}
					FreeEntity(pvt);
				}
			} else if (e->EventState < 250.0f) {
				Curr106->Idle = 1.0f;
				PositionEntity(Curr106->Collider, EntityX(e->room->Objects[0], 1), EntityY(Collider) - 0.15f, EntityZ(e->room->Objects[0], 1));
				PointEntity(Curr106->Collider, e->room->Objects[1]);
				// 200-250     (- 150)      50-100
				MoveEntity(Curr106->Collider, 0.0f, 0.0f, EntityDistance(e->room->Objects[0], e->room->Objects[1]) * ((e->EventState - 150.0f) / 100.0f));
				AnimateNPC(Curr106, 284.0f, 333.0f, 0.02f * 35.0f);
			}
			ResetEntity(Curr106->Collider);

			PositionEntity(Curr106->obj, EntityX(Curr106->Collider), EntityY(Curr106->Collider) - 0.15f, EntityZ(Curr106->Collider));
			RotateEntity(Curr106->obj, 0.0f, EntityYaw(Curr106->Collider), 0.0f);

			// PositionEntity(Curr106\Collider, EntityX(Curr106\Collider), EntityY(Collider) - 0.20, EntityZ(Curr106\Collider))

			if (e->EventState / 250.0f > 0.3f && (e->EventState - FPSfactor * 0.7f) / 250.0f <= 0.3f) {
				e->SoundCHN = PlaySound_Strict(HorrorSFX(6));
				BlurTimer = 800.0f;
				d = CreateDecal(0, EntityX(e->room->Objects[2], 1), EntityY(e->room->Objects[2], 1), EntityZ(e->room->Objects[2], 1), 0.0f, float(e->room->angle - 90), Rnd(360.0f)); // 90, Rnd(360), 0
				d->Timer = 90000.0f;
				d->Alpha = 0.01f;
				d->AlphaChange = 0.005f;
				d->Size = 0.1f;
				d->SizeChange = 0.003f;
			}

			if (e->EventState / 250.0f > 0.65f && (e->EventState - FPSfactor * 0.7f) / 250.0f <= 0.65f) {
				d = CreateDecal(0, EntityX(e->room->Objects[3], 1), EntityY(e->room->Objects[3], 1), EntityZ(e->room->Objects[3], 1), 0.0f, float(e->room->angle + 90), Rnd(360.0f));
				d->Timer = 90000.0f;
				d->Alpha = 0.01f;
				d->AlphaChange = 0.005f;
				d->Size = 0.1f;
				d->SizeChange = 0.003f;
			}

			if (e->EventState > 250.0f) {
				Curr106->Idle = 0.0f;
				RemoveEvent(e);
			}
		}
	}
	return EventFlow::Next;
}

static EventFlow updateRoom2pit106(bbRef<Event> &e, Game &g, EventScratch &s) {
	if (!Contained106 && Curr106->State > 0.0f) {
		if (bbEq(e->EventState, 0.0f)) {
			if (PlayerRoom == e->room) e->EventState = 1.0f;
		} else {
			e->EventState += 1.0f;
			PositionEntity(Curr106->Collider, EntityX(e->room->Objects[7], 1), EntityY(e->room->Objects[7], 1), EntityZ(e->room->Objects[7], 1));
			ResetEntity(Curr106->Collider);

			PointEntity(Curr106->Collider, Camera);
			TurnEntity(Curr106->Collider, 0.0f, Sin(float(MilliSecs2() / 20)) * 6.0f, 0.0f, 1);
			MoveEntity(Curr106->Collider, 0.0f, 0.0f, Sin(float(MilliSecs2() / 15)) * 0.06f);
			PositionEntity(Curr106->obj, EntityX(Curr106->Collider), EntityY(Curr106->Collider) - 0.15f, EntityZ(Curr106->Collider));

			RotateEntity(Curr106->obj, 0.0f, EntityYaw(Curr106->Collider), 0.0f);
			Curr106->Idle = 1.0f;
			AnimateNPC(Curr106, 334.0f, 494.0f, 0.3f);
			if (e->EventState > 800.0f) {
				if (BlinkTimer < -5.0f) {
					Curr106->Idle = 0.0f;
					RemoveEvent(e);
				}
			}
		}
	}
	return EventFlow::Next;
}

static EventFlow updateRoom2pit(bbRef<Event> &e, Game &g, EventScratch &s) {
	if (bbEq(Curr173->Idle, 0.0f)) {
		if (e->room->dist < 8.0f && e->room->dist > 0.0f) {
			if (!EntityVisible(Curr173->Collider, Camera) & !EntityVisible(e->room->Objects[6], Camera)) {
				PositionEntity(Curr173->Collider, EntityX(e->room->Objects[6], 1), 0.5f, EntityZ(e->room->Objects[6], 1));
				ResetEntity(Curr173->Collider);
				RemoveEvent(e);
			}
		}
	}
	return EventFlow::Next;
}

static EventFlow updateRoom3pitduck(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &tex = s.tex;
	if (PlayerRoom == e->room) {
		if (e->room->Objects[2] == 0) {
			e->room->Objects[2] = LoadMesh_Strict("GFX\\npcs\\duck_low_res.b3d");
			ScaleEntity(e->room->Objects[2], 0.07f, 0.07f, 0.07f);
			tex = LoadTexture_Strict("GFX\\npcs\\duck1.png");
			EntityTexture(e->room->Objects[2], tex);
			FreeTexture(tex);
			PositionEntity(e->room->Objects[2], EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1));
			PointEntity(e->room->Objects[2], e->room->obj);
			RotateEntity(e->room->Objects[2], 0.0f, EntityYaw(e->room->Objects[2], 1), 0.0f, 1);

			LoadEventSound(e, "SFX\\SCP\\Joke\\Saxophone.ogg");
		} else {
			if (EntityInView(e->room->Objects[2], Camera) == 0) {
				e->EventState += FPSfactor;
				if (Rand(200) == 1 && e->EventState > 300.0f) {
					e->EventState = 0.0f;
					e->SoundCHN = PlaySound2(e->Sound, Camera, e->room->Objects[2], 6.0f);
				}
			} else {
				if (e->SoundCHN != 0) {
					if (ChannelPlaying(e->SoundCHN)) StopChannel(e->SoundCHN);
				}
			}
		}
	}
	return EventFlow::Next;
}

static EventFlow updateRoom3pit1048(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &tex = s.tex;
	int &sf = s.sf;
	int &b = s.b;
	int &t = s.t;
	std::string &texname = s.texname;
	bbRef<ItemTemplate> &itt = s.itt;
	int &i = s.i;
	if (PlayerRoom == e->room) {
		if (e->room->Objects[2] == 0) {
			e->room->Objects[2] = LoadAnimMesh_Strict("GFX\\npcs\\scp-1048pp.b3d");
			ScaleEntity(e->room->Objects[2], 0.05f, 0.05f, 0.05f);
			SetAnimTime(e->room->Objects[2], 414.0f);

			std::string imgPath = "GFX\\items\\1048\\1048_" + bbStr(Rand(1, 20)) + ".jpg";

			for (itt = bbFirst<ItemTemplate>(); itt != nullptr; itt = bbAfter(itt)) {
				if (itt->name == "Drawing") {
					if (itt->img != 0) FreeImage(itt->img);
					itt->img = LoadImage_Strict(imgPath);
					MaskImage(itt->img, 255, 0, 255);
					itt->imgpath = imgPath;

					break;
				}
			}

			tex = LoadTexture_Strict(imgPath);
			int brush = LoadBrush_Strict(imgPath, 1);

			for (i = 1; i <= CountSurfaces(e->room->Objects[2]); i++) {
				sf = GetSurface(e->room->Objects[2], i);
				b = GetSurfaceBrush(sf);
				t = GetBrushTexture(b, 0);
				texname = StripPath(TextureName(t));
				DebugLog("texname: " + texname);
				if (Lower(texname) == "1048_1.jpg") {
					PaintSurface(sf, brush);
				}
				// MAV???
				// If texname<>"" Then FreeTexture t
				FreeBrush(b);
			}

			FreeTexture(tex);
			FreeBrush(brush);

			PositionEntity(e->room->Objects[2], EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1));

			// e\Sound = LoadSound_Strict("SFX\SCP\Joke\Saxophone.ogg")
		} else {
			PointEntity(e->room->Objects[2], Collider);
			RotateEntity(e->room->Objects[2], -90.0f, EntityYaw(e->room->Objects[2], 1), 0.0f, 1);

			if (bbEq(e->EventState, 0.0f)) {
				if (EntityDistance(Collider, e->room->Objects[2]) < 3.0f) {
					if (EntityInView(e->room->Objects[2], Camera)) {
						e->EventState = 1.0f;
						GiveAchievement(Achv::Scp1048);
					}
				}
			} else if (bbEq(e->EventState, 1.0f)) {
				Animate2(e->room->Objects[2], AnimTime(e->room->Objects[2]), 1, 205, 0.5f, 0);
				if (bbEq(AnimTime(e->room->Objects[2]), 205.0f)) e->EventState = 2.0f;
			} else if (bbEq(e->EventState, 2.0f)) {
				Animate2(e->room->Objects[2], AnimTime(e->room->Objects[2]), 205, 353, 1.0f);
				if (EntityDistance(Collider, e->room->Objects[2]) < 1.5f) {
					DrawHandIcon = 1;

					if (MouseHit1) {
						if (ItemAmount >= MaxItemAmount) {
							Msg = "You cannot carry any more items.";
							MsgTimer = 350.0f;
						} else {
							SelectedItem = CreateItem("Drawing", "paper", 0.0f, 0.0f, 0.0f);
							EntityType(SelectedItem->collider, HIT_ITEM);

							PickItem(SelectedItem);

							FreeEntity(e->room->Objects[2]);
							e->room->Objects[2] = {};

							e->EventState = 3.0f;
							RemoveEvent(e);
						}
					}
				}
			}
		}
	}
	return EventFlow::Next;
}

static EventFlow updateRoom3tunnel(bbRef<Event> &e, Game &g, EventScratch &s) {
	if (bbEq(e->EventState, 0.0f)) {
		e->room->NPC[0] = CreateNPC(NPCtypeGuard, EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1) + 0.5f, EntityZ(e->room->Objects[0], 1));
		PointEntity(e->room->NPC[0]->Collider, e->room->obj);
		RotateEntity(e->room->NPC[0]->Collider, 0.0f, EntityYaw(e->room->NPC[0]->Collider) + Rnd(-20.0f, 20.0f), 0.0f, 1);
		SetNPCFrame(e->room->NPC[0], 288.0f);
		e->room->NPC[0]->State = 8.0f;

		e->EventState = 1.0f;
		RemoveEvent(e);
	}
	return EventFlow::Next;
}

static EventFlow updateRoom966(bbRef<Event> &e, Game &g, EventScratch &s) {
	if (PlayerRoom == e->room) {
		if (bbEq(e->EventState, 0.0f)) {
			// a dirty workaround to hide the pause when loading 966 model
			if (QuickLoadPercent == -1) {
				// LightBlink = 5.0
				e->EventState = 1.0f;
				// PlaySound_Strict LightSFX
				QuickLoadPercent = 0;
				QuickLoad_CurrEvent = e;
			}
		} else if (bbEq(e->EventState, 2.0f)) {
			e->EventState = 2.0f;
			RemoveEvent(e);
		}
	}
	return EventFlow::Next;
}

static EventFlow updateTestroom(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &i = s.i;
	int &temp = s.temp;
	bbRef<Emitter> &em = s.em;
	if (e != nullptr) {
		if (PlayerRoom == e->room) {
			if (bbEq(e->EventState, 0.0f)) {
				e->room->Objects[7] = LoadAnimMesh_Strict("GFX\\npcs\\scp-1048.b3d");
				ScaleEntity(e->room->Objects[7], 0.05f, 0.05f, 0.05f);

				TFormPoint(EntityX(Collider), EntityY(Collider), EntityZ(Collider), 0, e->room->obj);
				if (bbEq(TFormedZ(), 0.0f)) {
					temp = -1;
				} else {
					temp = bbInt(-bbSgn(TFormedZ()));
				}
				TFormPoint(-720.0f, 0.0f, float(816 * temp), e->room->obj, 0);
				PositionEntity(e->room->Objects[7], TFormedX(), 0.0f, TFormedZ());

				RotateEntity(e->room->Objects[7], -90.0f, float(e->room->angle - 90), 0.0f);
				SetAnimTime(e->room->Objects[7], 297.0f);
				e->EventState = 1.0f;
			}
			if (EntityDistance(Collider, e->room->Objects[6]) < 2.5f && e->EventState > 0.0f) {
				PlaySound_Strict(LoadTempSound("SFX\\SCP\\079\\TestroomWarning.ogg"));
				for (i = 0; i <= 5; i++) {
					em = CreateEmitter(EntityX(e->room->Objects[i], 1), EntityY(e->room->Objects[i], 1), EntityZ(e->room->Objects[i], 1), 0);
					TurnEntity(em->Obj, 90.0f, 0.0f, 0.0f, 1);
					// entityParent(em\obj, e\room\obj)
					em->RandAngle = 5.0f;
					em->Speed = 0.042f;
					em->SizeChange = 0.0025f;
				}
				// Delete e
				e->EventState *= -1.0f;
			}
			if (e->room->Objects[7] != 0) {
				Animate2(e->room->Objects[7], AnimTime(e->room->Objects[7]), 284, 295, 0.3f);
				MoveEntity(e->room->Objects[7], 0.0f, -0.008f * FPSfactor, 0.0f);
				TFormPoint(EntityX(e->room->Objects[7]), EntityY(e->room->Objects[7]), EntityZ(e->room->Objects[7]), 0, e->room->obj);

				if (bbAbs(TFormedX()) > 725.0f) {
					FreeEntity(e->room->Objects[7]);
					e->room->Objects[7] = {};
					e->EventState *= 2.0f;
				}
			}
			if (bbEq(e->EventState, -2.0f)) RemoveEvent(e);
		}
	}
	return EventFlow::Next;
}

static EventFlow updateTunnel2smoke(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &i = s.i;
	bbRef<Particle> &p = s.p;
	bbRef<Emitter> &em = s.em;
	float &z = s.z;
	if (PlayerRoom == e->room) {
		if (e->room->dist < 3.5f) {
			PlaySound2(BurstSFX, Camera, e->room->obj);
			for (i = 0; i <= 1; i++) {
				em = CreateEmitter(EntityX(e->room->Objects[i], 1), EntityY(e->room->Objects[i], 1), EntityZ(e->room->Objects[i], 1), 0);
				TurnEntity(em->Obj, 90.0f, 0.0f, 0.0f, 1);
				EntityParent(em->Obj, e->room->obj);
				em->Size = 0.05f;
				em->RandAngle = 10.0f;
				em->Speed = 0.06f;
				em->SizeChange = 0.007f;
				// EntityParent(em\Obj, e\room\obj)

				for (z = 0.0f; z <= Ceil(3.3333f * float(ParticleAmount + 1)); z += 1.0f) {
					p = CreateParticle(EntityX(em->Obj, 1), 448.0f * RoomScale, EntityZ(em->Obj, 1), Rand(em->MinImage, em->MaxImage), em->Size, em->Gravity, em->LifeTime);
					p->speed = em->Speed;
					float tmp23 = Rnd(360.0f);
					RotateEntity(p->pvt, Rnd(360.0f), tmp23, 0.0f, 1);
					p->size = 0.05f;
					p->SizeChange = 0.008f;
				}
			}
			RemoveEvent(e);
		}
	}

	return EventFlow::Next;
}

static EventFlow updateTunnel2(bbRef<Event> &e, Game &g, EventScratch &s) {
	if (PlayerRoom == e->room) {
		if (Curr173->Idle > 1.0f) {
			RemoveEvent(e);
			return EventFlow::StopAll;
		} else {
			if (bbEq(e->EventState, 0.0f)) {
				if (Distance(EntityX(Collider), EntityZ(Collider), EntityX(e->room->obj), EntityZ(e->room->obj)) < 3.5f) {
					PlaySound_Strict(LightSFX);

					LightBlink = Rnd(0.0f, 1.0f) * (e->EventState / 200.0f);
					e->EventState = 1.0f;
				}
			}
		}
	}

	if (e->EventState > 0.0f && e->EventState < 200.0f) {
		BlinkTimer = -10.0f;
		if (e->EventState > 30.0f) {
			LightBlink = 1.0f;
			if (e->EventState - FPSfactor <= 30.0f) {
				PlaySound_Strict(LoadTempSound("SFX\\ambient\\general\\ambient3.ogg"));
			}
		}
		if (e->EventState - FPSfactor <= 100.0f && e->EventState > 100.0f) {
			PlaySound_Strict(LoadTempSound("SFX\\ambient\\general\\ambient6.ogg"));
			PositionEntity(Curr173->Collider, EntityX(e->room->obj), 0.6f, EntityZ(e->room->obj));
			ResetEntity(Curr173->Collider);
			Curr173->Idle = 1.0f;
		}
		LightBlink = 1.0f;
		e->EventState += FPSfactor;
	} else if (bbNe(e->EventState, 0.0f)) {
		BlinkTimer = BLINKFREQ;

		Curr173->Idle = 0.0f;
		RemoveEvent(e);
	}
	return EventFlow::Next;
}

static EventFlow updateTunnel106(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Decal> &de = s.de;
	bbRef<Decal> &d = s.d;
	if (bbEq(e->EventState, 0.0f)) {
		if (e->room->dist < 5.0f && e->room->dist > 0.0f) {
			if (Curr106->State >= 0.0f) {
				e->EventState = 1.0f;
			} else {
				if ((Curr106->State <= -10.0f) & (EntityDistance(Curr106->Collider, Collider) > 5.0f) & int(!EntityInView(Curr106->obj, Camera))) {
					e->EventState = 1.0f;
					e->EventState2 = 1.0f;
				}
			}
		} else if (Contained106) {
			RemoveEvent(e);
		}
	} else if (bbEq(e->EventState, 1.0f)) {
		if ((e->room->dist < 3.0f) | (Rand(7000) == 1)) {
			e->EventState = 2.0f;
			d = CreateDecal(0, EntityX(e->room->obj), 445.0f * RoomScale, EntityZ(e->room->obj), -90.0f, float(Rand(360)), 0.0f);
			d->Size = Rnd(0.5f, 0.7f);
			EntityAlpha(d->obj, 0.7f);
			d->ID = 1;
			ScaleSprite(d->obj, d->Size, d->Size);
			EntityAlpha(d->obj, Rnd(0.7f, 0.85f));

			PlaySound_Strict(HorrorSFX(10));
		} else if (e->room->dist > 8.0f) {
			if (Rand(5) == 1) {
				Curr106->Idle = 0.0f;
				RemoveEvent(e);
			} else {
				Curr106->Idle = 0.0f;
				Curr106->State = -10000.0f;
				RemoveEvent(e);
			}
		}
	} else {
		if (bbEq(e->EventState2, 1.0f)) {
			ShouldPlay = 10;
		}
		e->EventState += FPSfactor;
		if (e->EventState <= 180.0f) {
			PositionEntity(Curr106->Collider, EntityX(e->room->obj, 1), EntityY(Collider) + 1.0f - Min(Sin(e->EventState) * 1.5f, 1.1f), EntityZ(e->room->obj, 1), 1);
			PointEntity(Curr106->Collider, Camera);
			AnimateNPC(Curr106, 55.0f, 104.0f, 0.1f);
			Curr106->Idle = 1.0f;
			Curr106->State = 1.0f;
			ResetEntity(Curr106->Collider);
			Curr106->DropSpeed = 0.0f;
			PositionEntity(Curr106->obj, EntityX(Curr106->Collider), EntityY(Curr106->Collider) - 0.15f, EntityZ(Curr106->Collider));
			RotateEntity(Curr106->obj, 0.0f, EntityYaw(Curr106->Collider), 0.0f);
			ShowEntity(Curr106->obj);
		} else if (e->EventState > 180.0f && e->EventState < 300.0f) {
			Curr106->Idle = 0.0f;
			Curr106->State = -10.0f;
			PositionEntity(Curr106->Collider, EntityX(e->room->obj, 1), -3.0f, EntityZ(e->room->obj, 1), 1);
			Curr106->PathTimer = 700.0f;
			Curr106->PathStatus = 0;
			Curr106->PathLocation = 0;
			de = CreateDecal(0, EntityX(e->room->obj, 1), 0.01f, EntityZ(e->room->obj, 1), 90.0f, float(Rand(360)), 0.0f);
			de->Size = 0.05f;
			de->SizeChange = 0.01f;
			EntityAlpha(de->obj, 0.8f);
			UpdateDecals();
			e->EventState = 300.0f;
		} else if (e->EventState < 800.0f) {
			if (EntityY(Curr106->Collider) >= EntityY(Collider) - 0.05f) {
				RemoveEvent(e);
			} else {
				TranslateEntity(Curr106->Collider, 0.0f, (EntityY(Collider, 1) - 0.11f - EntityY(Curr106->Collider)) / 50.0f, 0.0f);
				if (EntityY(Curr106->Collider) < -0.1f) {
					Curr106->CurrSpeed = 0.0f;
				}
			}
		} else {
			RemoveEvent(e);
		}
	}

	return EventFlow::Next;
}

static EventFlow update008(bbRef<Event> &e, Game &g, EventScratch &s) {
	float &dist = s.dist;
	bbRef<Particle> &p = s.p;
	if (PlayerRoom == e->room) {
		GiveAchievement(Achv::Scp008); // Blitz: GiveAchievement(Achv008)=True, a comparison as a statement
		// container open
		if (bbEq(e->EventState, 0.0f)) {
			if ((Curr173->Idle < 2.0f) & (EntityDistance(Curr173->Collider, Collider) > HideDistance)) { // Just making sure that 173 is far away enough to spawn him to this room
				PositionEntity(Curr173->Collider, EntityX(e->room->Objects[3], 1), 0.5f, EntityZ(e->room->Objects[3], 1), 1);
				ResetEntity(Curr173->Collider);
			}
			e->EventState = 1.0f;
		} else if (bbEq(e->EventState, 1.0f)) {
			e->SoundCHN = LoopSound2(AlarmSFX(0), e->SoundCHN, Camera, e->room->Objects[0], 5.0f);

			if (MilliSecs2() % 1000 < 500) {
				ShowEntity(e->room->Objects[5]);
			} else {
				HideEntity(e->room->Objects[5]);
			}

			dist = EntityDistance(Collider, e->room->Objects[0]);
			if (dist < 2.0f) {
				e->room->RoomDoors[0]->locked = 1;
				e->room->RoomDoors[1]->locked = 1;

				if (bbEq(e->EventState2, 0.0f)) {
					ShowEntity(e->room->Objects[2]);
					if (EntityDistance(Curr173->Collider, e->room->Objects[4]) < 3.0f) {
						if ((BlinkTimer < -10.0f) | !EntityInView(Curr173->obj, Camera) && bbEq(Curr173->Idle, 0.0f)) {
							PositionEntity(Curr173->Collider, EntityX(e->room->Objects[4], 1), 0.5f, EntityZ(e->room->Objects[4], 1), 1);
							ResetEntity(Curr173->Collider);

							HideEntity(e->room->Objects[2]);

							if (!WearingHazmat) {
								Injuries += 0.1f;
								if (bbEq(Infect, 0.0f)) Infect = 1.0f;
								Msg = "The window shattered and a piece of glass cut your arm.";
								MsgTimer = 560.0f;
							}

							PlaySound2(LoadTempSound("SFX\\General\\GlassBreak.ogg"), Camera, e->room->Objects[0]);

							e->EventState2 = 1.0f;
						}
					}
				}

				if (dist < 1.0f) {
					if (EntityInView(e->room->Objects[0], Camera)) {
						DrawHandIcon = 1;

						if (MouseDown1) {
							DrawArrowIcon(2) = 1;
							RotateEntity(e->room->Levers[0], Max(Min(EntityPitch(e->room->Levers[0]) + Max(Min(-mouse_y_speed_1, 10.0f), -10.0f), 89.0f), 35.0f), EntityYaw(e->room->Levers[0]), 0.0f);
						}
					}
				}

				if (!WearingHazmat && Bloodloss > 0.0f) {
					if (bbEq(Infect, 0.0f)) {
						Infect = 1.0f;
						DebugLog("Infected player");
					}
				}
			}

			if (EntityPitch(e->room->Levers[0], 1) < 40.0f) {
				e->EventState = 2.0f;
				PlaySound_Strict(LeverSFX);
			} else {
				p = CreateParticle(EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1), 6, 0.02f, -0.12f);
				RotateEntity(p->pvt, -90.0f, 0.0f, 0.0f, 1);
				float tmp24 = Rnd(-26.0f, 26.0f);
				float tmp25 = Rnd(360.0f);
				TurnEntity(p->pvt, Rnd(-26.0f, 26.0f), tmp24, tmp25);

				p->SizeChange = 0.012f;
				p->Achange = -0.015f;
			}
		} else {
			HideEntity(e->room->Objects[5]);
			e->room->RoomDoors[0]->locked = 0;
			e->room->RoomDoors[1]->locked = 0;
			e->room->RoomDoors[2]->locked = 0;

			RotateEntity(e->room->Levers[0], CurveAngle(1.0f, EntityPitch(e->room->Levers[0], 1), 15.0f), EntityYaw(e->room->Levers[0], 1), 0.0f, 1);

			if (EntityPitch(e->room->Levers[0], 1) <= 1.0f) {
				RemoveEvent(e);
			}
		}
	}
	return EventFlow::Next;
}

static EventFlow update682roar(bbRef<Event> &e, Game &g, EventScratch &s) {
	if (bbEq(e->EventState, 0.0f)) {
		if (PlayerRoom == e->room) e->EventState = float(70 * Rand(300, 1000));
	} else if (PlayerRoom->roomTemplate->Name != "pocketdimension" && PlayerRoom->roomTemplate->Name != "room860" && PlayerRoom->roomTemplate->Name != "room1123" && PlayerRoom->roomTemplate->Name != "dimension1499") {
		e->EventState -= FPSfactor;

		if (e->EventState < 1190.0f) {
			if (e->EventState + FPSfactor >= 1190.0f) { // e\Sound = LoadSound_Strict("SFX\SCP\682\Roar.ogg")
				LoadEventSound(e, "SFX\\SCP\\682\\Roar.ogg");
				e->SoundCHN = PlaySound_Strict(e->Sound);
			}
			if (e->EventState > 980.0f) CameraShake = 0.5f;
			if (e->EventState < 1190.0f - 7.5f * 70.0f && e->EventState > 420.0f) CameraShake = 2.0f;
			if (e->EventState < 70.0f) {
				if (e->Sound != 0) FreeSound_Strict(e->Sound);
				RemoveEvent(e);
			}
		}
	}

	return EventFlow::Next;
}

static EventFlow updateRoom4tunnels(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &tex = s.tex;
	if (e->room->dist < 10.0f && e->room->dist > 0.0f) {
		e->room->NPC[0] = CreateNPC(NPCtypeD, EntityX(e->room->obj, 1) + 1.0f, 0.5f, EntityZ(e->room->obj, 1) + 1.0f);
		e->room->NPC[0]->texture = "GFX\\npcs\\body1.jpg";
		tex = LoadTexture_Strict(e->room->NPC[0]->texture);
		EntityTexture(e->room->NPC[0]->obj, tex);
		FreeTexture(tex);
		// EntityTexture e\room\NPC[0]\obj,NTF_BodyTextures(0)

		RotateEntity(e->room->NPC[0]->Collider, 0.0f, EntityYaw(e->room->obj) - float(Rand(20, 60)), 0.0f, 1);

		SetNPCFrame(e->room->NPC[0], 19.0f);
		e->room->NPC[0]->State = 8.0f;

		// Delete e
		RemoveEvent(e);
	}
	return EventFlow::Next;
}

static EventFlow updateRoom2shaft(bbRef<Event> &e, Game &g, EventScratch &s) {
	if (bbEq(e->EventState, 0.0f)) {
		e->room->NPC[0] = CreateNPC(NPCtypeGuard, EntityX(e->room->Objects[1], 1), EntityY(e->room->Objects[1], 1) + 0.5f, EntityZ(e->room->Objects[1], 1));
		RotateEntity(e->room->NPC[0]->Collider, 0.0f, float(e->room->angle + 180), 0.0f, 1);

		SetNPCFrame(e->room->NPC[0], 286.0f);
		e->room->NPC[0]->State = 8.0f;

		e->EventState = 1.0f;
	}

	if (PlayerRoom == e->room) {
		UpdateButton(e->room->Objects[2]);
		if (int(ClosestButton == e->room->Objects[2]) & MouseHit1) {
			Msg = "The elevator appears to be broken.";
			PlaySound2(ButtonSFX2, Camera, e->room->Objects[2]);
			MsgTimer = 350.0f;
			MouseHit1 = 0;
		}
	}
	return EventFlow::Next;
}

static EventFlow updateCoffin(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Decal> &de = s.de;
	float &fdir = s.fdir;
	float &tempF = s.tempF;
	float &tempF2 = s.tempF2;
	float &tempF3 = s.tempF3;
	float &dist = s.dist;
	int &i = s.i;
	bbRef<SecurityCam> &sc = s.sc;

	if (e->EventState < double(MilliSecs2())) {
		// SCP-079 starts broadcasting 895 camera feed on monitors after leaving the first zone
		if (PlayerZone > 0) {
			if (EntityPitch(e->room->Levers[0], 1) > 0.0f) { // camera feed on
				for (sc = bbFirst<SecurityCam>(); sc != nullptr; sc = bbAfter(sc)) {
					if (sc->CoffinEffect == 0 && sc->room->roomTemplate->Name != "room106" && sc->room->roomTemplate->Name != "room205") sc->CoffinEffect = 2;
					if (sc->room == e->room) sc->screen = 1;
				}
			} else { // camera feed off
				for (sc = bbFirst<SecurityCam>(); sc != nullptr; sc = bbAfter(sc)) {
					if (sc->CoffinEffect != 1) sc->CoffinEffect = 0;
					if (sc->room == e->room) sc->screen = 0;
				}
			}
		}

		e->EventState = float(MilliSecs2() + 3000);
	}

	if (PlayerRoom == e->room) {
		CoffinDistance = EntityDistance(Collider, e->room->Objects[1]);
		if (CoffinDistance < 1.5f) {
			GiveAchievement(Achv::Scp895);
			if (!Contained106 && e->EventName == "coffin106" && bbEq(e->EventState2, 0.0f)) {
				de = CreateDecal(0, EntityX(e->room->Objects[1], 1), -1531.0f * RoomScale, EntityZ(e->room->Objects[1], 1), 90.0f, float(Rand(360)), 0.0f);
				de->Size = 0.05f;
				de->SizeChange = 0.001f;
				EntityAlpha(de->obj, 0.8f);
				UpdateDecals();

				if (Curr106->State > 0.0f) {
					PositionEntity(Curr106->Collider, EntityX(e->room->Objects[1], 1), -10240.0f * RoomScale, EntityZ(e->room->Objects[1], 1));
					Curr106->State = -0.1f;
					ShowEntity(Curr106->obj);
					e->EventState2 = 1.0f;
				}
			}
		} else if (CoffinDistance < 3.0f) {
			if (e->room->NPC[0] == nullptr) {
				e->room->NPC[0] = CreateNPC(NPCtypeGuard, e->room->x, e->room->y, e->room->z);
				RotateEntity(e->room->NPC[0]->Collider, 0.0f, float(e->room->angle + 90), 0.0f);
				e->room->NPC[0]->State = 8.0f;
				// 270, 286, 0.4, False
				SetNPCFrame(e->room->NPC[0], 270.0f);
				e->room->NPC[0]->GravityMult = 0.0f;
				e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\Room\\895Chamber\\GuardIdle" + bbStr(Rand(1, 3)) + ".ogg");
				e->room->NPC[0]->SoundChn = PlaySound2(e->room->NPC[0]->Sound, Camera, e->room->NPC[0]->Collider);
				e->room->NPC[0]->IsDead = 1;
				e->room->NPC[0]->FallingPickDistance = 0.0f;
			}
		} else if (CoffinDistance > 5.0f) {
			if (e->room->NPC[0] != nullptr) {
				if (e->room->NPC[0]->PrevState == 0) {
					if (ChannelPlaying(e->room->NPC[0]->SoundChn)) {
						StopChannel(e->room->NPC[0]->SoundChn);
					}
					FreeSound_Strict(e->room->NPC[0]->Sound);
					e->room->NPC[0]->Sound = LoadSound_Strict("SFX\\Room\\895Chamber\\GuardScream" + bbStr(Rand(1, 3)) + ".ogg");
					e->room->NPC[0]->SoundChn = PlaySound2(e->room->NPC[0]->Sound, Camera, e->room->NPC[0]->Collider, 100.0f);
					e->room->NPC[0]->PrevState = 1;
					e->room->NPC[0]->State2 = 0.0f;
				}
			}
		}

		if (e->room->NPC[0] != nullptr) {
			UpdateSoundOrigin(e->room->NPC[0]->SoundChn, Camera, e->room->NPC[0]->Collider, 100.0f);
			if (e->room->NPC[0]->PrevState == 0) {
				e->room->NPC[0]->GravityMult = 0.0f;
			} else if (e->room->NPC[0]->PrevState == 1) {
				if (e->room->NPC[0]->State2 < 70.0f) {
					e->room->NPC[0]->State2 += FPSfactor;
					e->room->NPC[0]->GravityMult = 0.0f;
				} else {
					e->room->NPC[0]->GravityMult = 1.0f;
				}
				if (EntityY(e->room->NPC[0]->Collider) > -1531.0f * RoomScale + 0.35f) {
					dist = EntityDistance(Collider, e->room->NPC[0]->Collider);
					if (dist < 0.8f) { // get the player out of the way
						fdir = point_direction(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(e->room->NPC[0]->Collider, 1), EntityZ(e->room->NPC[0]->Collider, 1));
						TranslateEntity(Collider, Cos(-fdir + 90.0f) * (dist - 0.8f) * (dist - 0.8f), 0.0f, Sin(-fdir + 90.0f) * (dist - 0.8f) * (dist - 0.8f));
					}

					if (EntityY(e->room->NPC[0]->Collider) > 0.6f) EntityType(e->room->NPC[0]->Collider, 0);
				} else {
					e->EventState += FPSfactor;
					AnimateNPC(e->room->NPC[0], 270.0f, 286.0f, 0.4f, 0);
					if (e->Sound == 0) {
						LoadEventSound(e, "SFX\\General\\BodyFall.ogg");
						e->SoundCHN = PlaySound_Strict(e->Sound);

						de = CreateDecal(3, EntityX(e->room->obj), -1531.0f * RoomScale, EntityZ(e->room->obj), 90.0f, float(Rand(360)), 0.0f);
						de->Size = 0.4f;
						ScaleSprite(de->obj, de->Size, de->Size);
						UpdateDecals();
					}
					if (bbEq(e->room->NPC[0]->Frame, 286.0f)) {
						e->room->NPC[0]->PrevState = 2;
					}
				}
				if (e->room->NPC[0]->SoundChn2 == 0) {
					e->room->NPC[0]->Sound2 = LoadSound_Strict("SFX\\Room\\895Chamber\\GuardRadio.ogg");
					e->room->NPC[0]->SoundChn2 = LoopSound2(e->room->NPC[0]->Sound2, e->room->NPC[0]->SoundChn2, Camera, e->room->NPC[0]->Collider, 5.0f);
				}
			} else if (e->room->NPC[0]->PrevState == 2) {
				if (!ChannelPlaying(e->SoundCHN) && e->Sound != 0) {
					FreeSound_Strict(e->Sound);
					e->Sound = {};
					e->SoundCHN = {};
				}
				if (!ChannelPlaying(e->room->NPC[0]->SoundChn) && e->room->NPC[0]->Sound != 0) {
					FreeSound_Strict(e->room->NPC[0]->Sound);
					e->room->NPC[0]->Sound = {};
					e->room->NPC[0]->SoundChn = {};
				}
				if (e->room->NPC[0]->Sound2 == 0) {
					e->room->NPC[0]->Sound2 = LoadSound_Strict("SFX\\Room\\895Chamber\\GuardRadio.ogg");
				}
				e->room->NPC[0]->SoundChn2 = LoopSound2(e->room->NPC[0]->Sound2, e->room->NPC[0]->SoundChn2, Camera, e->room->NPC[0]->Collider, 5.0f);
			}
		}

		if (WearingNightVision > 0) {
			int hasBatteryFor895 = 0;
			for (i = 0; i <= MaxItemAmount - 1; i++) {
				if (Inventory(i) != nullptr) {
					if ((WearingNightVision == 1 && Inventory(i)->itemtemplate->tempname == "nvgoggles") || (WearingNightVision == 2 && Inventory(i)->itemtemplate->tempname == "supernv") || (WearingNightVision == 3 && Inventory(i)->itemtemplate->tempname == "finenvgoggles")) {
						if (Inventory(i)->state > 0.0f || WearingNightVision == 3) {
							hasBatteryFor895 = 1;
							break;
						}
					}
				}
			}
			if (int(CoffinDistance < 4.0f) & hasBatteryFor895 & int(!Wearing714)) {
				tempF = point_direction(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(e->room->Objects[1], 1), EntityZ(e->room->Objects[1], 1));
				tempF2 = EntityYaw(Collider);
				tempF3 = angleDist(tempF + 90.0f + Sin(WrapAngle(e->EventState3 / 10.0f)), tempF2);
				TurnEntity(Collider, 0.0f, tempF3 / 4.0f, 0.0f, 1);
				tempF = bbAbs(point_distance(EntityX(Collider, 1), EntityZ(Collider, 1), EntityX(e->room->Objects[1], 1), EntityZ(e->room->Objects[1], 1)));
				tempF2 = -60.0f * Min(Max((2.0f - tempF) / 2.0f, 0.0f), 1.0f);
				user_camera_pitch = user_camera_pitch * 0.8f + tempF2 * 0.2f;

				Sanity -= FPSfactor * 1.1f / float(WearingNightVision);
				RestoreSanity = 0;
				BlurTimer = Sin(float(MilliSecs2() / 10)) * bbAbs(Sanity);

				if (VomitTimer < 0.0f) {
					RestoreSanity = 0;
					Sanity = -1010.0f;
				}

				if (Sanity < -1000.0f) {
					if (WearingNightVision > 1) {
						DeathMSG = Chr(34) + "Class D viewed SCP-895 through a pair of digital night vision goggles, presumably enhanced by SCP-914. It might be possible that the subject ";
						DeathMSG = DeathMSG + "was able to resist the memetic effects partially through these goggles. The goggles have been stored for further study." + Chr(34);
					} else {
						DeathMSG = Chr(34) + "Class D viewed SCP-895 through a pair of digital night vision goggles, killing him." + Chr(34);
					}
					EntityTexture(NVOverlay, NVTexture);
					if (VomitTimer < -10.0f) {
						Kill();
					}
				} else if (Sanity < -800.0f) {
					if (Rand(3) == 1) EntityTexture(NVOverlay, NVTexture);
					if (Rand(6) < 5) {
						EntityTexture(NVOverlay, GorePics(Rand(0, 5)));
						for (i = 0; i <= MaxItemAmount - 1; i++) {
							if (Inventory(i) != nullptr) {
								if ((WearingNightVision == 1 && Inventory(i)->itemtemplate->tempname == "nvgoggles") || (WearingNightVision == 2 && Inventory(i)->itemtemplate->tempname == "supernv") || (WearingNightVision == 3 && Inventory(i)->itemtemplate->tempname == "finenvgoggles")) {
									if (bbEq(Inventory(i)->state2, 1.0f)) PlaySound_Strict(HorrorSFX(1));
									Inventory(i)->state2 = 2.0f;
									break;
								}
							}
						}
					}
					BlurTimer = 1000.0f;
					if (bbEq(VomitTimer, 0.0f)) {
						VomitTimer = 1.0f;
					}
				} else if (Sanity < -500.0f) {
					if (Rand(7) == 1) EntityTexture(NVOverlay, NVTexture);
					if (Rand(50) == 1) {
						EntityTexture(NVOverlay, GorePics(Rand(0, 5)));
						for (i = 0; i <= MaxItemAmount - 1; i++) {
							if (Inventory(i) != nullptr) {
								if ((WearingNightVision == 1 && Inventory(i)->itemtemplate->tempname == "nvgoggles") || (WearingNightVision == 2 && Inventory(i)->itemtemplate->tempname == "supernv") || (WearingNightVision == 3 && Inventory(i)->itemtemplate->tempname == "finenvgoggles")) {
									if (bbEq(Inventory(i)->state2, 0.0f)) PlaySound_Strict(HorrorSFX(0));
									Inventory(i)->state2 = 1.0f;
									break;
								}
							}
						}
					}
				} else {
					EntityTexture(NVOverlay, NVTexture);
					for (i = 0; i <= MaxItemAmount - 1; i++) {
						if (Inventory(i) != nullptr) {
							if ((WearingNightVision == 1 && Inventory(i)->itemtemplate->tempname == "nvgoggles") || (WearingNightVision == 2 && Inventory(i)->itemtemplate->tempname == "supernv") || (WearingNightVision == 3 && Inventory(i)->itemtemplate->tempname == "finenvgoggles")) {
								Inventory(i)->state2 = 0.0f;
							}
						}
					}
				}
			}
		}

		if (e->EventState3 > 0.0f) e->EventState3 = Max(e->EventState3 - FPSfactor, 0.0f);
		if (bbEq(e->EventState3, 0.0f)) {
			e->EventState3 = -1.0f;
			EntityTexture(NVOverlay, NVTexture);
			if (WearingNightVision == 1) {
				EntityColor(NVOverlay, 0.0f, 255.0f, 0.0f);
			} else if (WearingNightVision == 2) {
				EntityColor(NVOverlay, 0.0f, 100.0f, 255.0f);
			}
		}

		ShouldPlay = 66;

		if (UpdateLever(e->room->Levers[0])) {
			for (sc = bbFirst<SecurityCam>(); sc != nullptr; sc = bbAfter(sc)) {
				if (sc->CoffinEffect == 0 && sc->room->roomTemplate->Name != "room106" && sc->room->roomTemplate->Name != "room205") sc->CoffinEffect = 2;
				if (sc->CoffinEffect == 1) EntityBlend(sc->ScrOverlay, 3);
				if (sc->room == e->room) sc->screen = 1;
			}
		} else {
			for (sc = bbFirst<SecurityCam>(); sc != nullptr; sc = bbAfter(sc)) {
				if (sc->CoffinEffect != 1) sc->CoffinEffect = 0;
				if (sc->CoffinEffect == 1) EntityBlend(sc->ScrOverlay, 0);
				if (sc->room == e->room) sc->screen = 0;
			}
		}
	} else {
		CoffinDistance = e->room->dist;
	}
	return EventFlow::Next;
}

static EventFlow updateRoom049(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &prevGenLever = s.prevGenLever;
	int &i = s.i;
	int &temp = s.temp;
	int &pvt = s.pvt;
	bbRef<Npc> &n = s.n;
	bbRef<Item> &it = s.it;
	float &x = s.x;
	if (PlayerRoom == e->room) {
		if (EntityY(Collider) > -2848.0f * RoomScale) {
			e->EventState2 = UpdateElevators(e->EventState2, e->room->RoomDoors[0], e->room->RoomDoors[1], e->room->Objects[0], e->room->Objects[1], e);
			e->EventState3 = UpdateElevators(e->EventState3, e->room->RoomDoors[2], e->room->RoomDoors[3], e->room->Objects[2], e->room->Objects[3], e);
		} else {
			ShouldPlay = 25;

			if (bbEq(e->EventState, 0.0f)) {
				if (e->EventStr == "" && QuickLoadPercent == -1) {
					QuickLoadPercent = 0;
					QuickLoad_CurrEvent = e;
					e->EventStr = "load0";
				}
				PlaySound_Strict(LoadTempSound("SFX\\Room\\Blackout.ogg"));
				if (EntityDistance(e->room->Objects[11], Collider) < EntityDistance(e->room->Objects[12], Collider)) {
					it = CreateItem("Research Sector-02 Scheme", "paper", EntityX(e->room->Objects[11], 1), EntityY(e->room->Objects[11], 1), EntityZ(e->room->Objects[11], 1));
					EntityType(it->collider, HIT_ITEM);
				} else {
					it = CreateItem("Research Sector-02 Scheme", "paper", EntityX(e->room->Objects[12], 1), EntityY(e->room->Objects[12], 1), EntityZ(e->room->Objects[12], 1));
					EntityType(it->collider, HIT_ITEM);
				}
			} else if (e->EventState > 0.0f) {
				if (EntityPitch(e->room->Objects[9], 1) > 0.0f) {
					prevGenLever = 1;
				} else {
					prevGenLever = 0;
				}
				temp = !UpdateLever(e->room->Objects[7]); // power feed
				x = float(UpdateLever(e->room->Objects[9])); // generator

				e->room->RoomDoors[1]->locked = 1;
				e->room->RoomDoors[3]->locked = 1;
				e->room->RoomDoors[1]->IsElevatorDoor = 0;
				e->room->RoomDoors[3]->IsElevatorDoor = 0;

				if (bbNe(double(prevGenLever), x)) {
					if (bbEq(x, 0.0f)) {
						PlaySound_Strict(LightSFX);
					} else {
						PlaySound_Strict(TeslaPowerUpSFX);
					}
				}

				if (e->EventState >= 70.0f) {
					if (bbInt(x)) {
						ShouldPlay = 8;
						e->EventState = Max(e->EventState, 12600.0f);
						SecondaryLightOn = CurveValue(1.0f, SecondaryLightOn, 10.0f);
						if (e->Sound2 == 0) LoadEventSound(e, "SFX\\Ambient\\Room ambience\\fuelpump.ogg", 1);
						e->SoundCHN2 = LoopSound2(e->Sound2, e->SoundCHN2, Camera, e->room->Objects[10], 6.0f);
						for (i = 4; i <= 6; i++) {
							e->room->RoomDoors[i]->locked = 0;
						}
					} else {
						SecondaryLightOn = CurveValue(0.0f, SecondaryLightOn, 10.0f);
						if (ChannelPlaying(e->SoundCHN2)) {
							StopChannel(e->SoundCHN2);
						}
						for (i = 4; i <= 6; i++) {
							e->room->RoomDoors[i]->locked = 1;
						}
					}
				} else {
					e->EventState = Min(e->EventState + FPSfactor, 70.0f);
				}

				if (temp & bbInt(x)) {
					e->room->RoomDoors[1]->locked = 0;
					e->room->RoomDoors[3]->locked = 0;
					e->EventState2 = UpdateElevators(e->EventState2, e->room->RoomDoors[0], e->room->RoomDoors[1], e->room->Objects[0], e->room->Objects[1], e);
					e->EventState3 = UpdateElevators(e->EventState3, e->room->RoomDoors[2], e->room->RoomDoors[3], e->room->Objects[2], e->room->Objects[3], e);

					if (e->room->NPC[0]->Idle > 0.0f) {
						i = 0;
						if (EntityDistance(Collider, e->room->RoomDoors[1]->frameobj) < 3.0f) {
							i = 1;
						} else if (EntityDistance(Collider, e->room->RoomDoors[3]->frameobj) < 3.0f) {
							i = 3;
						}
						if (i > 0) {
							PositionEntity(e->room->NPC[0]->Collider, EntityX(e->room->Objects[i], 1), EntityY(e->room->Objects[i], 1), EntityZ(e->room->Objects[i], 1));
							ResetEntity(e->room->NPC[0]->Collider);
							PlaySound2(ElevatorBeepSFX, Camera, e->room->Objects[i], 4.0f);
							e->room->RoomDoors[i]->locked = 0;
							UseDoor(e->room->RoomDoors[i], 0, 1);
							e->room->RoomDoors[i - 1]->open = 0;
							e->room->RoomDoors[i]->open = 1;
							e->room->NPC[0]->PathStatus = FindPath(e->room->NPC[0], EntityX(Collider), EntityY(Collider), EntityZ(Collider));
							if (e->room->NPC[0]->Sound2 != 0) FreeSound_Strict(e->room->NPC[0]->Sound2);
							e->room->NPC[0]->Sound2 = LoadSound_Strict("SFX\\SCP\\049\\DetectedInChamber.ogg");
							e->room->NPC[0]->SoundChn2 = LoopSound2(e->room->NPC[0]->Sound2, e->room->NPC[0]->SoundChn2, Camera, e->room->NPC[0]->obj);
							e->room->NPC[0]->Idle = 0.0f;
							e->room->NPC[0]->HideFromNVG = 0;
							e->room->NPC[0]->PrevState = 2;
							e->room->NPC[0]->State = 2.0f;
						}
					}
				}

				if (e->EventState < 13300.0f) {
					if (e->EventState >= 12600.0f) {
						e->room->RoomDoors[1]->open = 0;
						e->room->RoomDoors[3]->open = 0;
						e->room->RoomDoors[0]->open = 1;
						e->room->RoomDoors[2]->open = 1;

						e->EventState = 13300.0f;
					}
				} else if (e->EventState < 16800.0f) {
					for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) { // awake the zombies
						if (n->NPCtype == NPCtypeZombie && bbEq(n->State, 0.0f)) {
							n->State = 1.0f;
							SetNPCFrame(n, 155.0f);
						}
					}
					e->EventState = 16870.0f;
				}
			}
		}
	} else {
		e->EventState2 = UpdateElevators(e->EventState2, e->room->RoomDoors[0], e->room->RoomDoors[1], e->room->Objects[0], e->room->Objects[1], e);
		e->EventState3 = UpdateElevators(e->EventState3, e->room->RoomDoors[2], e->room->RoomDoors[3], e->room->Objects[2], e->room->Objects[3], e);
	}

	if (e->EventState < 0.0f) {
		if (e->EventState > -280.0f) {
			Infect = 0.0f;
			if (FallTimer >= 0.0f) {
				FallTimer = Min(-1.0f, FallTimer);
				PositionEntity(Head, EntityX(Camera, 1), EntityY(Camera, 1), EntityZ(Camera, 1), 1);
				ResetEntity(Head);
				RotateEntity(Head, 0.0f, EntityYaw(Camera) + float(Rand(-45, 45)), 0.0f);
			} else if (FallTimer < -230.0f) {
				FallTimer = -231.0f;
				BlinkTimer = 0.0f;
				e->EventState -= FPSfactor;

				if (e->EventState <= -280.0f) {
					UpdateDoorsTimer = 0.0f;
					UpdateDoors();
					UpdateRooms();
					ShowEntity(Collider);
					DropSpeed = 0.0f;
					BlinkTimer = -10.0f;
					FallTimer = 0.0f;
					PositionEntity(Collider, EntityX(e->room->obj, 1), EntityY(e->room->Objects[5], 1) + 0.2f, EntityZ(e->room->obj, 1));
					ResetEntity(Collider);

					PositionEntity(e->room->NPC[0]->Collider, EntityX(e->room->Objects[0], 1), EntityY(e->room->Objects[0], 1), EntityZ(e->room->Objects[0], 1), 1);
					ResetEntity(e->room->NPC[0]->Collider);

					for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
						if (n->NPCtype == NPCtypeZombie) {
							PositionEntity(n->Collider, EntityX(e->room->Objects[4], 1), EntityY(e->room->Objects[4], 1), EntityZ(e->room->Objects[4], 1), 1);
							ResetEntity(n->Collider);
							n->State = 4.0f;
							DebugLog("moving zombie");
						}
					}

					n = CreateNPC(NPCtypeMTF, EntityX(e->room->Objects[5], 1), EntityY(e->room->Objects[5], 1) + 0.2f, EntityZ(e->room->Objects[5], 1));
					n->State = 6.0f;
					n->Reload = 420.0f;
					PointEntity(n->Collider, Collider);
					e->room->NPC[1] = n;

					n = CreateNPC(NPCtypeMTF, EntityX(e->room->Objects[5], 1), EntityY(e->room->Objects[5], 1) + 0.2f, EntityZ(e->room->Objects[5], 1));
					n->State = 6.0f;
					n->Reload = 420.0f + Rnd(15.0f, 30.0f);
					RotateEntity(n->Collider, 0.0f, EntityYaw(e->room->NPC[1]->Collider), 0.0f);
					MoveEntity(n->Collider, 0.5f, 0.0f, 0.0f);
					PointEntity(n->Collider, Collider);

					n = CreateNPC(NPCtypeMTF, EntityX(e->room->Objects[5], 1), EntityY(e->room->Objects[5], 1) + 0.2f, EntityZ(e->room->Objects[5], 1));
					n->State = 6.0f;
					n->Reload = 420.0f + Rnd(15.0f, 30.0f);
					RotateEntity(n->Collider, 0.0f, EntityYaw(e->room->NPC[1]->Collider), 0.0f);
					n->State2 = EntityYaw(n->Collider);
					MoveEntity(n->Collider, -0.65f, 0.0f, 0.0f);

					MoveEntity(e->room->NPC[1]->Collider, 0.0f, 0.0f, 0.1f);
					PointEntity(Collider, e->room->NPC[1]->Collider);

					PlaySound_Strict(LoadTempSound("SFX\\Character\\MTF\\049\\Player0492_1.ogg"));

					LoadEventSound(e, "SFX\\SCP\\049\\0492Breath.ogg");

					IsZombie = 1;
				}
			}
		} else {
			BlurTimer = 800.0f;
			ForceMove = 0.5f;
			Injuries = Max(2.0f, Injuries);
			Bloodloss = 0.0f;
			Infect = 0.0f;

			// Msg = ""

			//						If e\room\NPC[2]\State = 7
			//							If e\room\NPC[2]\State3 < 70*1.75
			//								e\room\NPC[2]\State3 = e\room\NPC[2]\State3 + FPSfactor
			//							Else
			//								e\room\NPC[2]\State = 6
			//								e\room\NPC[2]\Reload = e\room\NPC[1]\Reload+Rnd(5,10)
			//							EndIf
			//						ElseIf e\room\NPC[2]\State = 6 And e\room\NPC[2]\Reload > 70*4
			//							If e\room\NPC[2]\State3 > -(70*4)
			//								e\room\NPC[2]\State3 = e\room\NPC[2]\State3 - FPSfactor
			//							Else
			//								e\room\NPC[2]\State3 = 0.0
			//								e\room\NPC[2]\Reload = 45
			//								e\room\NPC[2]\State = 7
			//							EndIf
			//						EndIf

			pvt = CreatePivot();
			PositionEntity(pvt, EntityX(e->room->NPC[1]->Collider), EntityY(e->room->NPC[1]->Collider) + 0.2f, EntityZ(e->room->NPC[1]->Collider));

			PointEntity(Collider, e->room->NPC[1]->Collider);
			PointEntity(Camera, pvt, EntityRoll(Camera));

			FreeEntity(pvt);

			if (KillTimer < 0.0f) {
				PlaySound_Strict(LoadTempSound("SFX\\Character\\MTF\\049\\Player0492_2.ogg"));
				RemoveEvent(e);
			} else {
				if (e->SoundCHN == 0) {
					e->SoundCHN = PlaySound_Strict(e->Sound);
				} else {
					if (!ChannelPlaying(e->SoundCHN)) e->SoundCHN = PlaySound_Strict(e->Sound);
				}
			}
		}
	}
	return EventFlow::Next;
}

static EventFlow updateRoom106(bbRef<Event> &e, Game &g, EventScratch &s) {
	bbRef<Decal> &d = s.d;
	int &temp = s.temp;
	bbRef<Event> &e2 = s.e2;

	// eventstate2 = are the magnets on

	if (SoundTransmission) {
		if (bbEq(e->EventState, 1.0f)) {
			e->EventState3 = Min(e->EventState3 + FPSfactor, 4000.0f);
		}
		if (ChannelPlaying(e->SoundCHN) == 0) e->SoundCHN = PlaySound_Strict(RadioStatic);
	}

	if (e->room->NPC[0] == nullptr) { // add the lure subject
		TFormPoint(1088.0f, 1096.0f, 1728.0f, e->room->obj, 0);
		e->room->NPC[0] = CreateNPC(NPCtypeD, TFormedX(), TFormedY(), TFormedZ());
		TurnEntity(e->room->NPC[0]->Collider, 0.0f, float(e->room->angle + 90), 0.0f, 1);
		e->room->NPC[0]->HideFromNVG = 1;
	}

	if (PlayerRoom == e->room && e->room->NPC[0] != nullptr) {
		// ShowEntity e\room\NPC[0]\obj

		ShouldPlay = 66;

		e->room->NPC[0]->State = 6.0f;
		if (bbEq(e->room->NPC[0]->Idle, 0.0f)) {
			AnimateNPC(e->room->NPC[0], 17.0f, 19.0f, 0.01f, 0);
			if (bbEq(e->room->NPC[0]->Frame, 19.0f)) e->room->NPC[0]->Idle = 1.0f;
		} else {
			AnimateNPC(e->room->NPC[0], 19.0f, 17.0f, -0.01f, 0);
			if (bbEq(e->room->NPC[0]->Frame, 17.0f)) e->room->NPC[0]->Idle = 0.0f;
		}

		PositionEntity(e->room->NPC[0]->Collider, EntityX(e->room->Objects[5], 1), EntityY(e->room->Objects[5], 1) + 0.1f, EntityZ(e->room->Objects[5], 1), 1);
		RotateEntity(e->room->NPC[0]->Collider, EntityPitch(e->room->Objects[5], 1), EntityYaw(e->room->Objects[5], 1), 0.0f, 1);
		ResetEntity(e->room->NPC[0]->Collider);

		temp = bbInt(e->EventState2);

		int leverstate = UpdateLever(e->room->Objects[1], (EntityY(e->room->Objects[6], 1) < -990.0f * RoomScale) & (EntityY(e->room->Objects[6], 1) > -1275.0f * RoomScale));
		if (GrabbedEntity == e->room->Objects[1] && DrawHandIcon == 1) e->EventState2 = float(leverstate);

		if (bbNe(e->EventState2, double(temp))) {
			if (bbEq(e->EventState2, 0.0f)) {
				PlaySound_Strict(MagnetDownSFX);
			} else {
				PlaySound_Strict(MagnetUpSFX);
			}
		}

		if (e->EventState3 > 3200.0f || e->EventState3 < 2500.0f || bbNe(e->EventState, 1.0f)) {
			SoundTransmission = UpdateLever(e->room->Objects[3]);
		}
		if (!SoundTransmission) {
			if (e->SoundCHN2 != 0) {
				if (ChannelPlaying(e->SoundCHN2)) StopChannel(e->SoundCHN2);
			}
			if (e->SoundCHN != 0) {
				if (ChannelPlaying(e->SoundCHN)) StopChannel(e->SoundCHN);
			}
		}

		if (bbEq(e->EventState, 0.0f)) {
			if (SoundTransmission & int(Rand(100) == 1)) {
				if (e->SoundCHN2 == 0) {
					LoadEventSound(e, "SFX\\Character\\LureSubject\\Idle" + bbStr(Rand(1, 6)) + ".ogg", 1);
					e->SoundCHN2 = PlaySound_Strict(e->Sound2);
				}
				if (ChannelPlaying(e->SoundCHN2) == 0) {
					LoadEventSound(e, "SFX\\Character\\LureSubject\\Idle" + bbStr(Rand(1, 6)) + ".ogg", 1);
					e->SoundCHN2 = PlaySound_Strict(e->Sound2);
				}
			}

			if (SoundTransmission) {
				UpdateButton(e->room->Objects[4]);
				if (int(ClosestButton == e->room->Objects[4]) & MouseHit1) {
					e->EventState = 1.0f; // start the femur breaker
					if (SoundTransmission == 1) { // only play sounds if transmission is on
						if (e->SoundCHN2 != 0) {
							if (ChannelPlaying(e->SoundCHN2)) StopChannel(e->SoundCHN2);
						}
						FemurBreakerSFX = LoadSound_Strict("SFX\\Room\\106Chamber\\FemurBreaker.ogg");
						e->SoundCHN2 = PlaySound_Strict(FemurBreakerSFX);
					}
				}
			}
		} else if (bbEq(e->EventState, 1.0f)) { // bone broken
			if (SoundTransmission & int(e->EventState3 < 2000.0f)) {
				if (e->SoundCHN2 == 0) {
					LoadEventSound(e, "SFX\\Character\\LureSubject\\Sniffling.ogg", 1);
					e->SoundCHN2 = PlaySound_Strict(e->Sound2);
				}
				if (ChannelPlaying(e->SoundCHN2) == 0) {
					LoadEventSound(e, "SFX\\Character\\LureSubject\\Sniffling.ogg", 1);
					e->SoundCHN2 = PlaySound_Strict(e->Sound2);
				}
			}

			if (e->EventState3 >= 2500.0f) {
				if (bbEq(e->EventState2, 1.0f) && e->EventState3 - FPSfactor < 2500.0f) {
					PositionEntity(Curr106->Collider, EntityX(e->room->Objects[6], 1), EntityY(e->room->Objects[6], 1), EntityZ(e->room->Objects[6], 1));
					Contained106 = 0;
					ShowEntity(Curr106->obj);
					Curr106->Idle = 0.0f;
					Curr106->State = -11.0f;
					e->EventState = 2.0f;
					return EventFlow::StopAll;
				}

				ShouldPlay = 10;

				PositionEntity(Curr106->Collider, EntityX(e->room->Objects[5], 1), (700.0f + 108.0f * (Min(e->EventState3 - 2500.0f, 800.0f) / 320.0f)) * RoomScale, EntityZ(e->room->Objects[5], 1));
				HideEntity(Curr106->obj2);

				// PointEntity(Curr106\Collider, Camera)
				RotateEntity(Curr106->Collider, 0.0f, EntityYaw(e->room->Objects[5], 1) + 180.0f, 0.0f, 1);
				Curr106->State = -11.0f;
				AnimateNPC(Curr106, 206.0f, 250.0f, 0.1f);
				Curr106->Idle = 1.0f;

				if (e->EventState3 - FPSfactor < 2500.0f) {
					d = CreateDecal(0, EntityX(e->room->Objects[5], 1), 936.0f * RoomScale, EntityZ(e->room->Objects[5], 1), 90.0f, 0.0f, Rnd(360.0f));
					d->Timer = 90000.0f;
					d->Alpha = 0.01f;
					d->AlphaChange = 0.005f;
					d->Size = 0.1f;
					d->SizeChange = 0.003f;

					if (e->SoundCHN2 != 0) {
						if (ChannelPlaying(e->SoundCHN2)) StopChannel(e->SoundCHN2);
					}
					LoadEventSound(e, "SFX\\Character\\LureSubject\\106Bait.ogg", 1);
					e->SoundCHN2 = PlaySound_Strict(e->Sound2);
				} else if (e->EventState3 - FPSfactor < 2900.0f && e->EventState3 >= 2900.0f) {
					if (FemurBreakerSFX != 0) {
						FreeSound_Strict(FemurBreakerSFX);
						FemurBreakerSFX = {};
					}

					d = CreateDecal(0, EntityX(e->room->Objects[7], 1), EntityY(e->room->Objects[7], 1), EntityZ(e->room->Objects[7], 1), 0.0f, 0.0f, 0.0f);
					RotateEntity(d->obj, EntityPitch(e->room->Objects[7], 1) + float(Rand(10, 20)), EntityYaw(e->room->Objects[7], 1) + 30.0f, EntityRoll(d->obj));
					MoveEntity(d->obj, 0.0f, 0.05f, 0.2f); // 0.15
					RotateEntity(d->obj, EntityPitch(e->room->Objects[7], 1), EntityYaw(e->room->Objects[7], 1), EntityRoll(d->obj));

					EntityParent(d->obj, e->room->Objects[7]);
					// TurnEntity (d\obj, 0, 180, 0)

					d->Timer = 90000.0f;
					d->Alpha = 0.01f;
					d->AlphaChange = 0.005f;
					d->Size = 0.05f;
					d->SizeChange = 0.002f;
				} else if (e->EventState3 > 3200.0f) {
					// PositionEntity e\room\Objects[8], 0, 1000.0, 0, True
					// PositionEntity e\room\Objects[7], 0, 1000.0, 0, True

					if (bbEq(e->EventState2, 1.0f)) { // magnets off -> 106 caught
						Contained106 = 1;
					} else { // magnets off -> 106 comes out and attacks
						PositionEntity(Curr106->Collider, EntityX(e->room->Objects[6], 1), EntityY(e->room->Objects[6], 1), EntityZ(e->room->Objects[6], 1));

						Contained106 = 0;
						ShowEntity(Curr106->obj);
						Curr106->Idle = 0.0f;
						Curr106->State = -11.0f;

						e->EventState = 2.0f;
						return EventFlow::StopAll;
					}
				}
			}
		}

		if (bbInt(e->EventState2)) {
			PositionEntity(e->room->Objects[6], EntityX(e->room->Objects[6], 1), CurveValue(-980.0f * RoomScale + Sin(float(MilliSecs2()) * 0.04f) * 0.07f, EntityY(e->room->Objects[6], 1), 200.0f), EntityZ(e->room->Objects[6], 1), 1);
			RotateEntity(e->room->Objects[6], Sin(float(MilliSecs2()) * 0.03f), EntityYaw(e->room->Objects[6], 1), -Sin(float(MilliSecs2()) * 0.025f), 1);
		} else {
			PositionEntity(e->room->Objects[6], EntityX(e->room->Objects[6], 1), CurveValue(-1280.0f * RoomScale, EntityY(e->room->Objects[6], 1), 200.0f), EntityZ(e->room->Objects[6], 1), 1);
			RotateEntity(e->room->Objects[6], 0.0f, EntityYaw(e->room->Objects[6], 1), 0.0f, 1);
		}
	} else {
		if (PlayerRoom->roomTemplate->Name == "pocketdimension" || PlayerRoom->roomTemplate->Name == "dimension1499") {
			if (e->SoundCHN2 != 0) {
				if (ChannelPlaying(e->SoundCHN2)) StopChannel(e->SoundCHN2);
			}
			if (e->SoundCHN != 0) {
				if (ChannelPlaying(e->SoundCHN)) StopChannel(e->SoundCHN);
			}
		} else if (PlayerRoom->roomTemplate->Name == "room860") {
			for (e2 = bbFirst<Event>(); e2 != nullptr; e2 = bbAfter(e2)) {
				if (e2->EventName == "room860") {
					if (bbEq(e2->EventState, 1.0f)) {
						if (e->SoundCHN2 != 0) {
							if (ChannelPlaying(e->SoundCHN2)) StopChannel(e->SoundCHN2);
						}
						if (e->SoundCHN != 0) {
							if (ChannelPlaying(e->SoundCHN)) StopChannel(e->SoundCHN);
						}
					}
					break;
				}
			}
		}
	}
	return EventFlow::Next;
}

static EventFlow update096spawn(bbRef<Event> &e, Game &g, EventScratch &s) {
	int &place = s.place;
	float &xspawn = s.xspawn;
	float &zspawn = s.zspawn;
	int &pvt = s.pvt;
	bbRef<Room> &r = s.r;
	bbRef<Event> &e2 = s.e2;
	if (e->room->dist < HideDistance) {
		// Checking some statements in order to determine if SCP-096 can spawn in this room
		if (bbNe(e->EventState, 2.0f)) {
			if (Curr096 != nullptr) {
				if (EntityDistance(Curr096->Collider, Collider) < 40.0f) {
					e->EventState = 2.0f;
					DebugLog("Failed to spawn SCP-096 in room " + e->room->roomTemplate->Name);
					DebugLog("- SCP-096 too close to player");
				}

				for (e2 = bbFirst<Event>(); e2 != nullptr; e2 = bbAfter(e2)) {
					if (e2->EventName == "room2servers") {
						if (e2->EventState > 0.0f && e2->room->NPC[0] != nullptr) {
							e->EventState = 2.0f;
							DebugLog("Failed to spawn SCP-096 in room " + e->room->roomTemplate->Name);
							DebugLog("- room2servers event still in progress");
							break;
						}
					}
				}

				for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) {
					if (r->roomTemplate->Name == "checkpoint1") {
						if (r->dist < 10.0f) {
							e->EventState = 2.0f;
							DebugLog("Failed to spawn SCP-096 in room " + e->room->roomTemplate->Name);
							DebugLog("- too close to checkpoint1");
							break;
						}
					}
				}

				if (bbNe(Curr096->State, 5.0f)) {
					e->EventState = 2.0f;
					DebugLog("Failed to spawn SCP-096 in room " + e->room->roomTemplate->Name);
					DebugLog("- SCP-096 enraged");
				}

				if (EntityDistance(Curr096->Collider, e->room->obj) > EntityDistance(Curr096->Collider, Collider)) {
					e->EventState = 2.0f;
					DebugLog("Failed to spawn SCP-096 in room " + e->room->roomTemplate->Name);
					DebugLog("- Room is too far away");
				}
			}
			for (e2 = bbFirst<Event>(); e2 != nullptr; e2 = bbAfter(e2)) {
				if (e2->EventName == "room2servers") {
					if (bbEq(e2->EventState, 0.0f)) { // And (Abs(e2\room\dist-e\room\dist)<HideDistance)
						e->EventState = 2.0f;
						DebugLog("Failed to spawn SCP-096 in room " + e->room->roomTemplate->Name);
						DebugLog("- room2servers event not activated + room is too close to room2servers");
						break;
					}
				}
			}
			if (PlayerRoom == e->room) e->EventState = 2.0f;
		}


		if (bbEq(e->EventState, 0.0f)) {
			if (e->room->roomTemplate->Name == "room4pit" || e->room->roomTemplate->Name == "room3pit" || e->room->roomTemplate->Name == "room3z2" || e->room->roomTemplate->Name == "room4tunnels" || e->room->roomTemplate->Name == "room3tunnel") {
				if (e->room->roomTemplate->Name == "room4pit" || e->room->roomTemplate->Name == "room4tunnels") {
					place = Rand(0, 3);
				} else {
					place = Rand(0, 2);
				}

				if (place == 0) {
					xspawn = -608.0f;
					zspawn = 0.0f;
				} else if (place == 1) {
					xspawn = 0.0f;
					zspawn = -608.0f;
				} else if (place == 2) {
					xspawn = 608.0f;
					zspawn = 0.0f;
				} else {
					xspawn = 0.0f;
					zspawn = 608.0f;
				}
			} else {
				xspawn = Rnd(-100.0f, 100.0f);
				zspawn = Rnd(-100.0f, 100.0f);
			}
			pvt = CreatePivot(e->room->obj);
			PositionEntity(pvt, xspawn, 0.0f, zspawn);
			if (Curr096 == nullptr) {
				Curr096 = CreateNPC(NPCtype096, EntityX(pvt, 1), e->room->y + 0.5f, EntityZ(pvt, 1));
				DebugLog(bbStr(EntityY(Curr096->Collider)));
			} else {
				PositionEntity(Curr096->Collider, EntityX(pvt, 1), e->room->y + 0.5f, EntityZ(pvt, 1));
				ResetEntity(Curr096->Collider);
			}
			PointEntity(Curr096->Collider, Collider);
			RotateEntity(Curr096->Collider, 0.0f, EntityYaw(Curr096->Collider) + 180.0f, 0.0f);
			FreeEntity(pvt);
			Curr096->State = 5.0f;

			DebugLog("SCP-096 successfully placed in " + Chr(34) + e->room->roomTemplate->Name + Chr(34));
			e->EventState = 1.0f;
		} else if (bbEq(e->EventState, 1.0f)) {
			PointEntity(Curr096->Collider, Collider);
			RotateEntity(Curr096->Collider, 0.0f, EntityYaw(Curr096->Collider) + 180.0f, 0.0f);

			if (EntityDistance(Curr096->Collider, Collider) < HideDistance * 0.5f) {
				if (EntityVisible(Curr096->Collider, Camera)) {
					PointEntity(Curr096->Collider, Collider);
					RotateEntity(Curr096->Collider, 0.0f, EntityYaw(Curr096->Collider) + Rnd(170.0f, 190.0f), 0.0f);
					e->EventState = 2.0f;
				}
			}
		} else if (bbEq(e->EventState, 3.0f)) {
			e->EventState = 2.0f;
		}
	} else {
		if (bbEq(e->EventState, 2.0f)) {
			if (Rand(-1, 1 + 2 * SelectedDifficulty->aggressiveNPCs) > 0) {
				e->EventState = 0.0f;
			} else {
				e->EventState = 3.0f;
			}
		}
	}
	return EventFlow::Next;
}

static void registerUpdates(core::Registry<EventType> &reg) {
	content::add(reg, "room2nuke", {.update = updateRoom2nuke});
	content::add(reg, "room2pipes106", {.update = updateRoom2pipes106});
	content::add(reg, "room2pit106", {.update = updateRoom2pit106});
	content::add(reg, "room2pit", {.update = updateRoom2pit});
	content::add(reg, "room3pitduck", {.update = updateRoom3pitduck});
	content::add(reg, "room3pit1048", {.update = updateRoom3pit1048});
	content::add(reg, "room3tunnel", {.update = updateRoom3tunnel});
	content::add(reg, "room966", {.update = updateRoom966});
	content::add(reg, "testroom", {.update = updateTestroom});
	content::add(reg, "tunnel2smoke", {.update = updateTunnel2smoke});
	content::add(reg, "tunnel2", {.update = updateTunnel2});
	content::add(reg, "tunnel106", {.update = updateTunnel106});
	content::add(reg, "008", {.update = update008});
	content::add(reg, "682roar", {.update = update682roar});
	content::add(reg, "room4tunnels", {.update = updateRoom4tunnels});
	content::add(reg, "room2shaft", {.update = updateRoom2shaft});
	content::add(reg, "coffin", {.update = updateCoffin});
	content::alias(reg, "coffin106", "coffin");
	content::add(reg, "room049", {.update = updateRoom049});
	content::add(reg, "room106", {.update = updateRoom106});
	content::add(reg, "096spawn", {.update = update096spawn});
}

void content::registerEventsHcz(Registries &reg) {
	registerUpdates(reg.events);
}
