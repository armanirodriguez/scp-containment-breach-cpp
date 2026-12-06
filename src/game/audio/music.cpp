#include "game.h"

void UpdateMusic() {
	if (ConsoleFlush) {
		if (!ChannelPlaying(ConsoleMusPlay)) ConsoleMusPlay = PlaySound(ConsoleMusFlush);
	} else if (!PlayCustomMusic) {
		if (NowPlaying != ShouldPlay) { // playing the wrong clip, fade out
			CurrMusicVolume = Max(CurrMusicVolume - FPSfactor / 250.0f, 0.0f);
			if (bbEq(CurrMusicVolume, 0.0f)) {
				if (NowPlaying < 66) {
					StopStream_Strict(MusicCHN);
				}
				NowPlaying = ShouldPlay;
				MusicCHN = 0;
				CurrMusic = 0;
			}
		} else { // playing the right clip
			CurrMusicVolume += (MusicVolume - CurrMusicVolume) * (0.1f * FPSfactor);
		}

		if (NowPlaying < 66) {
			if (CurrMusic == 0) {
				MusicCHN = StreamSound_Strict("SFX\\Music\\" + Music(NowPlaying) + ".ogg", 0.0f, Mode);
				CurrMusic = 1;
			}
			SetStreamVolume_Strict(MusicCHN, CurrMusicVolume);
		}
	} else {
		if (FPSfactor > 0.0f || OptionsMenu == 2) {
			// CurrMusicVolume = 1.0
			int &customChn = game().music.customMusicChn;
			if (!ChannelPlaying(customChn)) customChn = PlaySound_Strict(CustomMusic);
			ChannelVolume(customChn, 1.0f * MusicVolume);
		}
	}
}

// Cuts the music to `track` at once, outside UpdateMusic's fades, as the intro, the ending and the credits do; track
// 66 (silence) only stops the stream. The old stream is stopped if there is one, and MusicCHN, NowPlaying and
// CurrMusic end up as UpdateMusic leaves them for that track, so that it neither touches a freed stream nor starts
// the track a second time. While custom music plays (playmusic), no stream starts and the state is that of a fade-out
// to silence, so that once the custom music ends, UpdateMusic fades the track that is due in from its start.
void SwitchMusicStream(int track, float volume, int mode) {
	if (MusicCHN != 0) StopStream_Strict(MusicCHN);
	MusicCHN = 0;
	CurrMusic = 0;
	NowPlaying = 66;
	if (PlayCustomMusic) {
		CurrMusicVolume = 0.0f;
	} else if (track < 66) {
		MusicCHN = StreamSound_Strict("SFX\\Music\\" + Music(track) + ".ogg", volume, mode);
		NowPlaying = track;
		CurrMusic = 1;
	}
}
