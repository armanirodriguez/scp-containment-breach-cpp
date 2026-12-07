#pragma once

// ======== functions
void bbInclude_FMod();
void AutoReleaseSounds();
eng::Channel PlaySound_Strict(int sndHandle);
audio::SoundId LoadSound_Strict(std::string file);
void FreeSound_Strict(int sndHandle);
int StreamSound_Strict(std::string file, float volume = 1.0f, int custommode = 2);
void StopStream_Strict(int streamHandle);
void SetStreamVolume_Strict(int streamHandle, float volume);
void SetStreamPaused_Strict(int streamHandle, int paused);
int IsStreamPlaying_Strict(int streamHandle);
void SetStreamPan_Strict(int streamHandle, float pan);
void UpdateStreamSoundOrigin(int streamHandle, int cam, int entity, float range = 10.0f, float volume = 1.0f);
void LoadAllSounds();
eng::Channel PlaySound2(int SoundHandle, int cam, int entity, float range = 10.0f, float volume = 1.0f);
eng::Channel LoopSound2(int SoundHandle, int Chn, int cam, int entity, float range = 10.0f, float volume = 1.0f);
int LoadTempSound(std::string file);
audio::SoundId LoadEventSound(bbRef<Event> e, std::string file, int num = 0);
void UpdateMusic();
void SwitchMusicStream(int track, float volume = 0.0f, int mode = 0);
void PauseSounds();
void ResumeSounds();
void KillSounds();
int GetStepSound(int entity);
void UpdateSoundOrigin2(int Chn, int cam, int entity, float range = 10.0f, float volume = 1.0f);
void UpdateSoundOrigin(int Chn, int cam, int entity, float range = 10.0f, float volume = 1.0f);
void ControlSoundVolume();
void UpdateDeafPlayer();
void PlayAnnouncement(std::string file);
void UpdateStreamSounds();
