// Machine-translated from StrictLoads.bb of SCP - Containment Breach v1.3.11 (Blitz3D BASIC), now maintained as C++.
#include "game.h"

// ID: 2975
// Author: RifRaf, further modified by MonocleBios
// Date: 2012-09-11 11:44:22
// Title: Safe Loads (b3d) ;strict loads sounds more appropriate IMO
// Description: Get the missing filename reported

// safe loads for mav trapping media issues

// basic wrapper functions that check to make sure that the file exists before attempting to load it, raises an RTE if it doesn't
// more informative alternative to MAVs outside of debug mode, makes it immiediately obvious whether or not someone is loading resources
// likely to cause more crashes than 'clean' CB, as this prevents anyone from loading any assets that don't exist, regardless if they are ever used
// added zero checks since blitz load functions return zero sometimes even if the filetype exists
int LoadImage_Strict(const std::string &file) {
	int tmp = 0, tmp2 = 0;
	if (FileType(file) != 1) RuntimeError("Image " + Chr(34) + file + Chr(34) + " missing. ");
	tmp = LoadImage(file);
	return tmp;
	// attempt to load the image again
	if (tmp == 0) tmp2 = LoadImage(file);
	DebugLog("Attempting to load again: " + file);
	return tmp2;
}

void AutoReleaseSounds() {
	int i = 0;
	bbRef<Sound> snd;
	for (snd = bbFirst<Sound>(); snd != nullptr; snd = bbAfter(snd)) {
		int tryRelease = 1;
		for (i = 0; i <= 31; i++) {
			if (snd->channels[i] != 0) {
				if (ChannelPlaying(snd->channels[i])) {
					tryRelease = 0;
					snd->releaseTime = MilliSecs2() + 5000;
					break;
				}
			}
		}
		if (tryRelease) {
			if (snd->releaseTime < MilliSecs2()) {
				if (snd->internalHandle != 0) {
					FreeSound(snd->internalHandle);
					snd->internalHandle = 0;
				}
			}
		}
	}
}

int PlaySound_Strict(int sndHandle) {
	int i = 0;
	bbRef<Sound> snd = bbObject<Sound>(sndHandle);
	if (snd != nullptr) {
		int shouldPlay = 1;
		for (i = 0; i <= 31; i++) {
			if (snd->channels[i] != 0) {
				if (!ChannelPlaying(snd->channels[i])) {
					if (snd->internalHandle == 0) {
						if (FileType(snd->name) != 1) {
							CreateConsoleMsg("Sound " + Chr(34) + snd->name + Chr(34) + " not found.");
							if (ConsoleOpening) {
								ConsoleOpen = 1;
							}
						} else {
							if (EnableSFXRelease) snd->internalHandle = LoadSound(snd->name);
						}
						if (snd->internalHandle == 0) {
							CreateConsoleMsg("Failed to load Sound: " + Chr(34) + snd->name + Chr(34));
							if (ConsoleOpening) {
								ConsoleOpen = 1;
							}
						}
					}
					if (ConsoleFlush) {
						snd->channels[i] = PlaySound(ConsoleFlushSnd);
					} else {
						snd->channels[i] = PlaySound(snd->internalHandle);
					}
					ChannelVolume(snd->channels[i], SFXVolume);
					snd->releaseTime = MilliSecs2() + 5000; // release after 5 seconds
					return snd->channels[i];
				}
			} else {
				if (snd->internalHandle == 0) {
					if (FileType(snd->name) != 1) {
						CreateConsoleMsg("Sound " + Chr(34) + snd->name + Chr(34) + " not found.");
						if (ConsoleOpening) {
							ConsoleOpen = 1;
						}
					} else {
						if (EnableSFXRelease) snd->internalHandle = LoadSound(snd->name);
					}

					if (snd->internalHandle == 0) {
						CreateConsoleMsg("Failed to load Sound: " + Chr(34) + snd->name + Chr(34));
						if (ConsoleOpening) {
							ConsoleOpen = 1;
						}
					}
				}
				if (ConsoleFlushSnd) {
					snd->channels[i] = PlaySound(ConsoleFlushSnd);
				} else {
					snd->channels[i] = PlaySound(snd->internalHandle);
				}
				ChannelVolume(snd->channels[i], SFXVolume);
				snd->releaseTime = MilliSecs2() + 5000; // release after 5 seconds
				return snd->channels[i];
			}
		}
	}

	return 0;
}

int LoadSound_Strict(std::string file) {
	bbRef<Sound> snd = bbNew<Sound>();
	snd->name = file;
	snd->internalHandle = 0;
	snd->releaseTime = 0;
	if (!EnableSFXRelease) {
		if (snd->internalHandle == 0) {
			snd->internalHandle = LoadSound(snd->name);
		}
	}

	return bbHandle(snd);
}

void FreeSound_Strict(int sndHandle) {
	bbRef<Sound> snd = bbObject<Sound>(sndHandle);
	if (snd != nullptr) {
		if (snd->internalHandle != 0) {
			FreeSound(snd->internalHandle);
			snd->internalHandle = 0;
		}
		bbDelete(snd);
	}
}

int StreamSound_Strict(std::string file, float volume, int custommode) {
	if (FileType(file) != 1) {
		CreateConsoleMsg("Sound " + Chr(34) + file + Chr(34) + " not found.");
		if (ConsoleOpening) {
			ConsoleOpen = 1;
		}
		return 0;
	}

	bbRef<Stream> st = bbNew<Stream>();
	st->sfx = FSOUND_Stream_Open(file, custommode, 0);

	if (st->sfx == 0) {
		CreateConsoleMsg("Failed to stream Sound (returned 0): " + Chr(34) + file + Chr(34));
		if (ConsoleOpening) {
			ConsoleOpen = 1;
		}
		return 0;
	}

	st->chn = FSOUND_Stream_Play(FreeChannel, st->sfx);

	if (st->chn == -1) {
		CreateConsoleMsg("Failed to stream Sound (returned -1): " + Chr(34) + file + Chr(34));
		if (ConsoleOpening) {
			ConsoleOpen = 1;
		}
		return -1;
	}

	FSOUND_SetVolume(st->chn, bbInt(volume * 255.0f));
	FSOUND_SetPaused(st->chn, 0);

	return bbHandle(st);
}

void StopStream_Strict(int streamHandle) {
	bbRef<Stream> st = bbObject<Stream>(streamHandle);

	if (st == nullptr) {
		CreateConsoleMsg("Failed to stop stream Sound: Unknown Stream");
		return;
	}
	if (st->chn == 0 || st->chn == -1) {
		CreateConsoleMsg("Failed to stop stream Sound: Return value " + bbStr(st->chn));
		return;
	}

	FSOUND_StopSound(st->chn);
	FSOUND_Stream_Stop(st->sfx);
	FSOUND_Stream_Close(st->sfx);
	bbDelete(st);
}

void SetStreamVolume_Strict(int streamHandle, float volume) {
	bbRef<Stream> st = bbObject<Stream>(streamHandle);

	if (st == nullptr) {
		CreateConsoleMsg("Failed to set stream Sound volume: Unknown Stream");
		return;
	}
	if (st->chn == 0 || st->chn == -1) {
		CreateConsoleMsg("Failed to set stream Sound volume: Return value " + bbStr(st->chn));
		return;
	}

	FSOUND_SetVolume(st->chn, bbInt(volume * 255.0f));
	FSOUND_SetPaused(st->chn, 0);
}

void SetStreamPaused_Strict(int streamHandle, int paused) {
	bbRef<Stream> st = bbObject<Stream>(streamHandle);

	if (st == nullptr) {
		CreateConsoleMsg("Failed to pause/unpause stream Sound: Unknown Stream");
		return;
	}
	if (st->chn == 0 || st->chn == -1) {
		CreateConsoleMsg("Failed to pause/unpause stream Sound: Return value " + bbStr(st->chn));
		return;
	}

	FSOUND_SetPaused(st->chn, paused);
}

int IsStreamPlaying_Strict(int streamHandle) {
	bbRef<Stream> st = bbObject<Stream>(streamHandle);

	if (st == nullptr) {
		CreateConsoleMsg("Failed to find stream Sound: Unknown Stream");
		return 0;
	}
	if (st->chn == 0 || st->chn == -1) {
		CreateConsoleMsg("Failed to find stream Sound: Return value " + bbStr(st->chn));
		return 0;
	}

	return FSOUND_IsPlaying(st->chn);
}

void SetStreamPan_Strict(int streamHandle, float pan) {
	bbRef<Stream> st = bbObject<Stream>(streamHandle);

	if (st == nullptr) {
		CreateConsoleMsg("Failed to find stream Sound: Unknown Stream");
		return;
	}
	if (st->chn == 0 || st->chn == -1) {
		CreateConsoleMsg("Failed to find stream Sound: Return value " + bbStr(st->chn));
		return;
	}

	// -1 = Left = 0
	// 0 = Middle = 127.5 (127)
	// 1 = Right = 255
	int fmod_pan = 0;
	fmod_pan = bbInt(255.0f / 2.0f + 255.0f / 2.0f * pan);
	FSOUND_SetPan(st->chn, fmod_pan);
}

void UpdateStreamSoundOrigin(int streamHandle, int cam, int entity, float range, float volume) {
	// Local st.Stream = Object.Stream(streamHandle)
	range = Max(range, 1.0f);

	if (volume > 0.0f) {
		float dist = EntityDistance(cam, entity) / range;
		if (1.0f - dist > 0.0f && 1.0f - dist < 1.0f) {
			float panvalue = Sin(-DeltaYaw(cam, entity));

			SetStreamVolume_Strict(streamHandle, volume * (1.0f - dist) * SFXVolume);
			SetStreamPan_Strict(streamHandle, panvalue);
		} else {
			SetStreamVolume_Strict(streamHandle, 0.0f);
		}
	} else {
		if (streamHandle != 0) {
			SetStreamVolume_Strict(streamHandle, 0.0f);
		}
	}
}

int LoadMesh_Strict(const std::string &File, int parent) {
	int tmp = 0;
	if (FileType(File) != 1) RuntimeError("3D Mesh " + File + " not found.");
	tmp = LoadMesh(File, parent);
	if (tmp == 0) RuntimeError("Failed to load 3D Mesh: " + File);
	return tmp;
}

int LoadAnimMesh_Strict(const std::string &File, int parent) {
	int tmp = 0;
	DebugLog(File);
	if (FileType(File) != 1) RuntimeError("3D Animated Mesh " + File + " not found.");
	tmp = LoadAnimMesh(File, parent);
	if (tmp == 0) RuntimeError("Failed to load 3D Animated Mesh: " + File);
	return tmp;
}

// don't use in LoadRMesh, as Reg does this manually there. If you wanna fuck around with the logic in that function, be my guest
int LoadTexture_Strict(const std::string &File, int flags) {
	int tmp = 0;
	if (FileType(File) != 1) RuntimeError("Texture " + File + " not found.");
	tmp = LoadTexture(File, flags + 256 * int(EnableVRam == 1));
	if (tmp == 0) RuntimeError("Failed to load Texture: " + File);
	return tmp;
}

int LoadBrush_Strict(const std::string &file, int flags, float u, float v) {
	int tmp = 0;
	if (FileType(file) != 1) RuntimeError("Brush Texture " + file + "not found.");
	tmp = LoadBrush(file, flags, u, v);
	if (tmp == 0) RuntimeError("Failed to load Brush: " + file);
	return tmp;
}

int LoadFont_Strict(const std::string &file, int height, int bold, int italic, int underline) {
	int tmp = 0;
	if (FileType(file) != 1) RuntimeError("Font " + file + " not found.");
	tmp = LoadFont(file, height, bold, italic, underline);
	if (tmp == 0) RuntimeError("Failed to load Font: " + file);
	return tmp;
}

// --------------------------------------- music & sounds ----------------------------------------------

int PlaySound2(int SoundHandle, int cam, int entity, float range, float volume) {
	range = Max(range, 1.0f);
	int soundchn = 0;

	if (volume > 0.0f) {
		float dist = EntityDistance(cam, entity) / range;
		if (1.0f - dist > 0.0f && 1.0f - dist < 1.0f) {
			float panvalue = Sin(-DeltaYaw(cam, entity));
			soundchn = PlaySound_Strict(SoundHandle);

			ChannelVolume(soundchn, volume * (1.0f - dist) * SFXVolume);
			ChannelPan(soundchn, panvalue);
		}
	}

	return soundchn;
}

int LoopSound2(int SoundHandle, int Chn, int cam, int entity, float range, float volume) {
	range = Max(range, 1.0f);

	if (volume > 0.0f) {
		float dist = EntityDistance(cam, entity) / range;
		// If 1 - dist# > 0 And 1 - dist# < 1 Then

		float panvalue = Sin(-DeltaYaw(cam, entity));

		if (Chn == 0) {
			Chn = PlaySound_Strict(SoundHandle);
		} else {
			if (!ChannelPlaying(Chn)) Chn = PlaySound_Strict(SoundHandle);
		}

		ChannelVolume(Chn, volume * (1.0f - dist) * SFXVolume);
		ChannelPan(Chn, panvalue);
		// EndIf
	} else {
		if (Chn != 0) {
			ChannelVolume(Chn, 0.0f);
		}
	}

	return Chn;
}

int LoadTempSound(std::string file) {
	int TempSound = 0;
	if (TempSounds[TempSoundIndex] != 0) FreeSound_Strict(TempSounds[TempSoundIndex]);
	TempSound = LoadSound_Strict(file);
	TempSounds[TempSoundIndex] = TempSound;

	TempSoundIndex = (TempSoundIndex + 1) % 10;

	return TempSound;
}

int LoadEventSound(bbRef<Events> e, std::string file, int num) {
	if (num == 0) {
		if (e->Sound != 0) {
			FreeSound_Strict(e->Sound);
			e->Sound = 0;
		}
		e->Sound = LoadSound_Strict(file);
		return e->Sound;
	} else if (num == 1) {
		if (e->Sound2 != 0) {
			FreeSound_Strict(e->Sound2);
			e->Sound2 = 0;
		}
		e->Sound2 = LoadSound_Strict(file);
		return e->Sound2;
	}
	return 0;
}

void PauseSounds() {
	bbRef<Events> e;
	bbRef<NPCs> n;
	bbRef<Doors> d;
	bbRef<DevilEmitters> dem;
	for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
		if (e->SoundCHN != 0) {
			if (!e->SoundCHN_isStream) {
				if (ChannelPlaying(e->SoundCHN)) PauseChannel(e->SoundCHN);
			} else {
				SetStreamPaused_Strict(e->SoundCHN, 1);
			}
		}
		if (e->SoundCHN2 != 0) {
			if (!e->SoundCHN2_isStream) {
				if (ChannelPlaying(e->SoundCHN2)) PauseChannel(e->SoundCHN2);
			} else {
				SetStreamPaused_Strict(e->SoundCHN2, 1);
			}
		}
	}

	for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
		if (n->SoundChn != 0) {
			if (!n->SoundChn_IsStream) {
				if (ChannelPlaying(n->SoundChn)) PauseChannel(n->SoundChn);
			} else {
				if (n->SoundChn_IsStream == 1) {
					SetStreamPaused_Strict(n->SoundChn, 1);
				}
			}
		}
		if (n->SoundChn2 != 0) {
			if (!n->SoundChn2_IsStream) {
				if (ChannelPlaying(n->SoundChn2)) PauseChannel(n->SoundChn2);
			} else {
				if (n->SoundChn2_IsStream == 1) {
					SetStreamPaused_Strict(n->SoundChn2, 1);
				}
			}
		}
	}

	for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
		if (d->SoundCHN != 0) {
			if (ChannelPlaying(d->SoundCHN)) PauseChannel(d->SoundCHN);
		}
	}

	for (dem = bbFirst<DevilEmitters>(); dem != nullptr; dem = bbAfter(dem)) {
		if (dem->SoundCHN != 0) {
			if (ChannelPlaying(dem->SoundCHN)) PauseChannel(dem->SoundCHN);
		}
	}

	if (AmbientSFXCHN != 0) {
		if (ChannelPlaying(AmbientSFXCHN)) PauseChannel(AmbientSFXCHN);
	}

	if (BreathCHN != 0) {
		if (ChannelPlaying(BreathCHN)) PauseChannel(BreathCHN);
	}

	if (IntercomStreamCHN != 0) {
		SetStreamPaused_Strict(IntercomStreamCHN, 1);
	}
}

void ResumeSounds() {
	bbRef<Events> e;
	bbRef<NPCs> n;
	bbRef<Doors> d;
	bbRef<DevilEmitters> dem;
	for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
		if (e->SoundCHN != 0) {
			if (!e->SoundCHN_isStream) {
				if (ChannelPlaying(e->SoundCHN)) ResumeChannel(e->SoundCHN);
			} else {
				SetStreamPaused_Strict(e->SoundCHN, 0);
			}
		}
		if (e->SoundCHN2 != 0) {
			if (!e->SoundCHN2_isStream) {
				if (ChannelPlaying(e->SoundCHN2)) ResumeChannel(e->SoundCHN2);
			} else {
				SetStreamPaused_Strict(e->SoundCHN2, 0);
			}
		}
	}

	for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
		if (n->SoundChn != 0) {
			if (!n->SoundChn_IsStream) {
				if (ChannelPlaying(n->SoundChn)) ResumeChannel(n->SoundChn);
			} else {
				if (n->SoundChn_IsStream == 1) {
					SetStreamPaused_Strict(n->SoundChn, 0);
				}
			}
		}
		if (n->SoundChn2 != 0) {
			if (!n->SoundChn2_IsStream) {
				if (ChannelPlaying(n->SoundChn2)) ResumeChannel(n->SoundChn2);
			} else {
				if (n->SoundChn2_IsStream == 1) {
					SetStreamPaused_Strict(n->SoundChn2, 0);
				}
			}
		}
	}

	for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
		if (d->SoundCHN != 0) {
			if (ChannelPlaying(d->SoundCHN)) ResumeChannel(d->SoundCHN);
		}
	}

	for (dem = bbFirst<DevilEmitters>(); dem != nullptr; dem = bbAfter(dem)) {
		if (dem->SoundCHN != 0) {
			if (ChannelPlaying(dem->SoundCHN)) ResumeChannel(dem->SoundCHN);
		}
	}

	if (AmbientSFXCHN != 0) {
		if (ChannelPlaying(AmbientSFXCHN)) ResumeChannel(AmbientSFXCHN);
	}

	if (BreathCHN != 0) {
		if (ChannelPlaying(BreathCHN)) ResumeChannel(BreathCHN);
	}

	if (IntercomStreamCHN != 0) {
		SetStreamPaused_Strict(IntercomStreamCHN, 0);
	}
}

void KillSounds() {
	int i = 0;
	bbRef<Events> e;
	bbRef<NPCs> n;
	bbRef<Doors> d;
	bbRef<DevilEmitters> dem;
	bbRef<Sound> snd;

	for (i = 0; i <= 9; i++) {
		if (TempSounds[i] != 0) {
			FreeSound_Strict(TempSounds[i]);
			TempSounds[i] = 0;
		}
	}
	for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
		if (e->SoundCHN != 0) {
			if (!e->SoundCHN_isStream) {
				if (ChannelPlaying(e->SoundCHN)) StopChannel(e->SoundCHN);
			} else {
				StopStream_Strict(e->SoundCHN);
			}
		}
		if (e->SoundCHN2 != 0) {
			if (!e->SoundCHN2_isStream) {
				if (ChannelPlaying(e->SoundCHN2)) StopChannel(e->SoundCHN2);
			} else {
				StopStream_Strict(e->SoundCHN2);
			}
		}
	}
	for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
		if (n->SoundChn != 0) {
			if (!n->SoundChn_IsStream) {
				if (ChannelPlaying(n->SoundChn)) StopChannel(n->SoundChn);
			} else {
				StopStream_Strict(n->SoundChn);
			}
		}
		if (n->SoundChn2 != 0) {
			if (!n->SoundChn2_IsStream) {
				if (ChannelPlaying(n->SoundChn2)) StopChannel(n->SoundChn2);
			} else {
				StopStream_Strict(n->SoundChn2);
			}
		}
	}
	for (d = bbFirst<Doors>(); d != nullptr; d = bbAfter(d)) {
		if (d->SoundCHN != 0) {
			if (ChannelPlaying(d->SoundCHN)) StopChannel(d->SoundCHN);
		}
	}
	for (dem = bbFirst<DevilEmitters>(); dem != nullptr; dem = bbAfter(dem)) {
		if (dem->SoundCHN != 0) {
			if (ChannelPlaying(dem->SoundCHN)) StopChannel(dem->SoundCHN);
		}
	}
	if (AmbientSFXCHN != 0) {
		if (ChannelPlaying(AmbientSFXCHN)) StopChannel(AmbientSFXCHN);
	}
	if (BreathCHN != 0) {
		if (ChannelPlaying(BreathCHN)) StopChannel(BreathCHN);
	}
	if (IntercomStreamCHN != 0) {
		StopStream_Strict(IntercomStreamCHN);
		IntercomStreamCHN = 0;
	}
	if (EnableSFXRelease) {
		for (snd = bbFirst<Sound>(); snd != nullptr; snd = bbAfter(snd)) {
			if (snd->internalHandle != 0) {
				FreeSound(snd->internalHandle);
				snd->internalHandle = 0;
				snd->releaseTime = 0;
			}
		}
	}

	for (snd = bbFirst<Sound>(); snd != nullptr; snd = bbAfter(snd)) {
		for (i = 0; i <= 31; i++) {
			if (snd->channels[i] != 0) {
				StopChannel(snd->channels[i]);
			}
		}
	}

	DebugLog("Terminated all sounds");
}

int GetStepSound(int entity) {
	int picker = 0, brush = 0, texture = 0;
	std::string name;
	bbRef<Materials> mat;

	picker = LinePick(EntityX(entity), EntityY(entity), EntityZ(entity), 0.0f, -1.0f, 0.0f);
	if (picker != 0) {
		if (GetEntityType(picker) != HIT_MAP) return 0;
		brush = GetSurfaceBrush(GetSurface(picker, CountSurfaces(picker)));
		if (brush != 0) {
			texture = GetBrushTexture(brush, 3);
			if (texture != 0) {
				name = StripPath(TextureName(texture));
				if (name != "") FreeTexture(texture);
				for (mat = bbFirst<Materials>(); mat != nullptr; mat = bbAfter(mat)) {
					if (mat->name == name) {
						if (mat->StepSound > 0) {
							FreeBrush(brush);
							return mat->StepSound - 1;
						}
						break;
					}
				}
			}
			texture = GetBrushTexture(brush, 2);
			if (texture != 0) {
				name = StripPath(TextureName(texture));
				if (name != "") FreeTexture(texture);
				for (mat = bbFirst<Materials>(); mat != nullptr; mat = bbAfter(mat)) {
					if (mat->name == name) {
						if (mat->StepSound > 0) {
							FreeBrush(brush);
							return mat->StepSound - 1;
						}
						break;
					}
				}
			}
			texture = GetBrushTexture(brush, 1);
			if (texture != 0) {
				name = StripPath(TextureName(texture));
				if (name != "") FreeTexture(texture);
				FreeBrush(brush);
				for (mat = bbFirst<Materials>(); mat != nullptr; mat = bbAfter(mat)) {
					if (mat->name == name) {
						if (mat->StepSound > 0) {
							return mat->StepSound - 1;
						}
						break;
					}
				}
			}
		}
	}

	return 0;
}

void UpdateSoundOrigin2(int Chn, int cam, int entity, float range, float volume) {
	range = Max(range, 1.0f);

	if (volume > 0.0f) {
		float dist = EntityDistance(cam, entity) / range;
		if (1.0f - dist > 0.0f && 1.0f - dist < 1.0f) {
			float panvalue = Sin(-DeltaYaw(cam, entity));

			ChannelVolume(Chn, volume * (1.0f - dist));
			ChannelPan(Chn, panvalue);
		}
	} else {
		if (Chn != 0) {
			ChannelVolume(Chn, 0.0f);
		}
	}
}

void UpdateSoundOrigin(int Chn, int cam, int entity, float range, float volume) {
	range = Max(range, 1.0f);

	if (volume > 0.0f) {
		float dist = EntityDistance(cam, entity) / range;
		if (1.0f - dist > 0.0f && 1.0f - dist < 1.0f) {
			float panvalue = Sin(-DeltaYaw(cam, entity));

			ChannelVolume(Chn, volume * (1.0f - dist) * SFXVolume);
			ChannelPan(Chn, panvalue);
		}
	} else {
		if (Chn != 0) {
			ChannelVolume(Chn, 0.0f);
		}
	}
}

void ControlSoundVolume() {
	bbRef<Sound> snd;
	int i = 0;

	for (snd = bbFirst<Sound>(); snd != nullptr; snd = bbAfter(snd)) {
		for (i = 0; i <= 31; i++) {
			// If snd\channels[i]<>0 Then
			//	ChannelVolume snd\channels[i],SFXVolume#
			// Else
			ChannelVolume(snd->channels[i], SFXVolume);
			// EndIf
		}
	}
}

void UpdateDeafPlayer() {
	if (DeafTimer > 0.0f) {
		DeafTimer -= FPSfactor;
		SFXVolume = 0.0f;
		if (SFXVolume > 0.0f) {
			ControlSoundVolume();
		}
		DebugLog(bbStr(DeafTimer));
	} else {
		DeafTimer = 0.0f;
		// If SFXVolume# < PrevSFXVolume#
		//	SFXVolume# = Min(SFXVolume# + (0.001*PrevSFXVolume)*FPSfactor,PrevSFXVolume#)
		//	ControlSoundVolume()
		// Else
		SFXVolume = PrevSFXVolume;
		if (DeafPlayer) ControlSoundVolume();
		DeafPlayer = 0;
		// EndIf
	}
}

void PlayAnnouncement(std::string file) { // This function streams the announcement currently playing

	if (IntercomStreamCHN != 0) {
		StopStream_Strict(IntercomStreamCHN);
		IntercomStreamCHN = 0;
	}

	IntercomStreamCHN = StreamSound_Strict(file, SFXVolume, 0);
}

void UpdateStreamSounds() {
	bbRef<Events> e;

	if (FPSfactor > 0.0f) {
		if (IntercomStreamCHN != 0) {
			SetStreamVolume_Strict(IntercomStreamCHN, SFXVolume);
		}
		for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
			if (e->SoundCHN != 0) {
				if (e->SoundCHN_isStream) {
					SetStreamVolume_Strict(e->SoundCHN, SFXVolume);
				}
			}
			if (e->SoundCHN2 != 0) {
				if (e->SoundCHN2_isStream) {
					SetStreamVolume_Strict(e->SoundCHN2, SFXVolume);
				}
			}
		}
	}

	if (!PlayerInReachableRoom()) {
		if (PlayerRoom->RoomTemplate->Name != "exit1" && PlayerRoom->RoomTemplate->Name != "gatea") {
			if (IntercomStreamCHN != 0) {
				StopStream_Strict(IntercomStreamCHN);
				IntercomStreamCHN = 0;
			}
			if (PlayerRoom->RoomTemplate->Name != "dimension1499") {
				for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
					if (int(e->SoundCHN != 0) & e->SoundCHN_isStream) {
						StopStream_Strict(e->SoundCHN);
						e->SoundCHN = 0;
						e->SoundCHN_isStream = 0;
					}
					if (int(e->SoundCHN2 != 0) & e->SoundCHN2_isStream) {
						StopStream_Strict(e->SoundCHN2);
						e->SoundCHN = 0;
						e->SoundCHN_isStream = 0;
					}
				}
			}
		}
	}
}
