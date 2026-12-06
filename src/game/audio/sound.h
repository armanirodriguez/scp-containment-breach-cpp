#pragma once

// ======== functions
void bbInclude_FMod();
int LoadImage_Strict(const std::string &file);
void AutoReleaseSounds();
int PlaySound_Strict(int sndHandle);
int LoadSound_Strict(std::string file);
void FreeSound_Strict(int sndHandle);
int StreamSound_Strict(std::string file, float volume = 1.0f, int custommode = 2);
void StopStream_Strict(int streamHandle);
void SetStreamVolume_Strict(int streamHandle, float volume);
void SetStreamPaused_Strict(int streamHandle, int paused);
int IsStreamPlaying_Strict(int streamHandle);
void SetStreamPan_Strict(int streamHandle, float pan);
void UpdateStreamSoundOrigin(int streamHandle, int cam, int entity, float range = 10.0f, float volume = 1.0f);
int LoadMesh_Strict(const std::string &File, int parent = 0);
int LoadAnimMesh_Strict(const std::string &File, int parent = 0);
int LoadTexture_Strict(const std::string &File, int flags = 1);
int LoadBrush_Strict(const std::string &file, int flags, float u = 1.0f, float v = 1.0f);
int LoadFont_Strict(const std::string &file = "Tahoma", int height = 13, int bold = 0, int italic = 0, int underline = 0);
void LoadAllSounds();
int PlaySound2(int SoundHandle, int cam, int entity, float range = 10.0f, float volume = 1.0f);
int LoopSound2(int SoundHandle, int Chn, int cam, int entity, float range = 10.0f, float volume = 1.0f);
int LoadTempSound(std::string file);
int LoadEventSound(bbRef<Events> e, std::string file, int num = 0);
void UpdateMusic();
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
