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

// ~IDEal Editor Parameters:
// ~F#F#34#3B
// ~C#Blitz3D
