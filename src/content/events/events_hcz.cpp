#include "game.h"
#include "content/register_base.h"

// The update handlers of the small events whose rooms rooms.ini lists in the Heavy Containment Zone
// (docs/ARCHITECTURE.md 7.5). extract.py moves them here from the event chain in event/update_events.cpp with the
// jobs in tools/refactor/jobs/M21. Each handler is the body of its branch, token for token.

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
							e->room->Objects[2] = 0;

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
					e->room->Objects[7] = 0;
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
}

void content::registerEventsHcz(Registries &reg) {
	registerUpdates(reg.events);
}
