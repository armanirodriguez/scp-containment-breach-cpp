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

// Stops the music stream at once and leaves what a fade-out to silence (track 66) leaves, so that once no custom
// music plays, UpdateMusic fades the track that is due in from its start.
void StopMusicStream() {
	if (NowPlaying < 66) StopStream_Strict(MusicCHN);
	NowPlaying = 66;
	MusicCHN = 0;
	CurrMusic = 0;
	CurrMusicVolume = 0.0f;
}
