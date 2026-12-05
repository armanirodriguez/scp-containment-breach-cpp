// The userlib (.decls) functions the game calls, provided by the engine in place of the original DLLs
// (fmod.dll, BlitzMovie.dll, user32.dll, kernel32.dll). Names and parameter names are those of the .decls
// files at the repo root; a '*' (bank) parameter is a bank handle.
#ifndef USERLIBS_H
#define USERLIBS_H

#include <string>

// fmod.decls - FMOD 3.75 streams, the game's music and long voice lines. Streams are Ogg Vorbis files.
// Stream and channel ids are positive and never reused; an unknown or stale id is ignored.
// mode bit 2 (FSOUND_LOOP_NORMAL) loops; volume and pan are 0..255 (pan 0 left, 255 right, -1 both sides at
// full volume, which is how a stereo stream starts).
int FSOUND_Init( int freq,int channels,int flags );	//channels: for sounds and streams together; flag 2: heard without focus
void FSOUND_SetVolume( int channel,int vol );
void FSOUND_SetPaused( int channel,int paused );
void FSOUND_StopSound( int channel );
int FSOUND_Stream_Play( int channel,int stream );	//the stream's channel, -1 on failure
int FSOUND_Stream_Stop( int stream );
int FSOUND_Stream_Close( int stream );
int FSOUND_Stream_Open( const std::string &filename,int mode,int memlength );	//0 on failure
int FSOUND_IsPlaying( int channel );	//still 1 while paused
int FSOUND_SetPan( int channel,int pan );

// BlitzMovie.decls - the port plays no video: the game's startup movies are skipped (see userlibs.cpp).
int BlitzMovie_Open( const std::string &strName );
void BlitzMovie_Close();
int BlitzMovie_GetWidth();
int BlitzMovie_GetHeight();
int BlitzMovie_Play();
int BlitzMovie_Stop();
int BlitzMovie_OpenDecodeToImage( const std::string &strName,int buffer,int looping );

// user32.decls - hwnd values are what SystemProperty( "AppHWND" ) and api_GetDesktopWindow return.
int api_GetClientRect( int hwnd,int lpRect );	//fills a 16 byte bank: left, top, right, bottom
int api_GetDesktopWindow();
int api_GetFocus();	//the app window while it has the focus (always, in an automated run), else 0
int api_SetWindowLong( int hwnd,int nIndex,int dwNewLong );	//GWL_STYLE of the app window only: with or without a frame
int api_SetWindowPos( int hwnd,int hWndInsertAfter,int x,int y,int cx,int cy,int wFlags );	//moves and sizes the app window

// kernel32.decls - fills a 32 byte bank laid out as the 32 bit MEMORYSTATUS.
void GlobalMemoryStatus( int buffer );

#endif
