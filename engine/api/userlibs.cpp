// The game's userlib functions without their DLLs: FMOD streams on the engine's mixer, the window calls on
// raylib's window, and the startup movies skipped.
#include "userlibs.h"
#include "bbcall.h"
#include "../bbruntime/bbaudio.h"
#include "../bbruntime/bbbank.h"
#include "../gx/gxruntime.h"

#include <raylib.h>

#include <algorithm>
#include <map>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// windows.h and raylib.h cannot share a file, so the Win32 calls are declared by hand (as gxruntime.cpp does).
extern "C"{
__declspec(dllimport) void *__stdcall GetDesktopWindow( void );
__declspec(dllimport) int __stdcall GetClientRect( void *hwnd,void *rect );
__declspec(dllimport) void *__stdcall GetFocus( void );
__declspec(dllimport) int __stdcall GlobalMemoryStatusEx( void *status );
}

enum{
	GWL_STYLE=-16,WS_CAPTION=0xC00000,SWP_NOSIZE=1,SWP_NOMOVE=2,FSOUND_LOOP_NORMAL=2,FSOUND_INIT_GLOBALFOCUS=2
};

static void *toWindow( int hwnd ){
	return (void*)(intptr_t)hwnd;	//a window handle is 32 significant bits
}

static int appWindow(){
	return (int)(intptr_t)GetWindowHandle();	//the value of SystemProperty( "AppHWND" )
}

//////////
// FMOD //
//////////
// A stream and the channel it plays on share one id, as the game plays every stream once.
static std::map<int,gxChannel*> streams;
static int last_stream;
static bool movie_playing;

static gxChannel *stream( int id ){
	auto it=streams.find( id );
	return gx_audio && it!=streams.end() ? it->second : 0;
}

// The game's fmod.dll was the runtime's own, so this call set the sound system up a second time: with the
// game's 64 channels instead of 1024, and without the flag that keeps sound on while the window is not in front.
// It also closed FMOD first, which freed every sound; the game calls it before it loads any.
int FSOUND_Init( int freq,int channels,int flags ){
	if( freq<4000 || freq>65535 || channels<0 || channels>1024 ) return 0;
	if( gx_audio ) gx_audio->init( channels,(flags & FSOUND_INIT_GLOBALFOCUS)!=0 );
	return 1;
}

int FSOUND_Stream_Open( const std::string &filename,int mode,int memlength ){
	gxChannel *c=gx_audio ? gx_audio->openStream( filename,(mode & FSOUND_LOOP_NORMAL)!=0 ) : 0;
	if( !c ) return 0;
	streams[++last_stream]=c;
	return last_stream;
}

int FSOUND_Stream_Play( int channel,int id ){
	gxChannel *c=stream( id );
	if( !c ) return -1;
	if( movie_playing ) movie_playing=false;	//a movie's soundtrack: see BlitzMovie below
	else gx_audio->playStream( c );
	return id;
}

int FSOUND_Stream_Stop( int id ){
	if( gxChannel *c=stream( id ) ) c->stop();
	return 1;
}

int FSOUND_Stream_Close( int id ){
	if( gxChannel *c=stream( id ) ){
		gx_audio->closeStream( c );
		streams.erase( id );
	}
	return 1;
}

// The +.5 survives the engine's float interface: the channel truncates back to exactly vol and pan.
void FSOUND_SetVolume( int channel,int vol ){
	if( gxChannel *c=stream( channel ) ) c->setVolume( (vol+.5f)/255.0f );
}

int FSOUND_SetPan( int channel,int pan ){
	if( gxChannel *c=stream( channel ) ) c->setPan( pan<0 ? -2 : (pan+.5f)/127.5f-1 );	//-1 is FSOUND_STEREOPAN
	return 1;
}

void FSOUND_SetPaused( int channel,int paused ){
	if( gxChannel *c=stream( channel ) ) c->setPaused( paused!=0 );
}

void FSOUND_StopSound( int channel ){
	if( gxChannel *c=stream( channel ) ) c->stop();
}

int FSOUND_IsPlaying( int channel ){
	gxChannel *c=stream( channel );
	return c && c->isPlaying();
}

////////////////
// BlitzMovie //
////////////////
// There is no video decoder in the port. The game makes an image of the movie's size, starts the movie and
// its soundtrack (an FSOUND stream), and shows the image until a key is hit or the soundtrack ends. A stream
// played while a movie is "playing" is therefore taken for its soundtrack and left stopped: the game sees
// the soundtrack as over and moves on after one black frame.
int BlitzMovie_Open( const std::string &strName ){
	return 0;
}

int BlitzMovie_OpenDecodeToImage( const std::string &strName,int buffer,int looping ){
	return 0;
}

int BlitzMovie_GetWidth(){
	return 16;	//the image the game creates from this must exist
}

int BlitzMovie_GetHeight(){
	return 16;
}

int BlitzMovie_Play(){
	movie_playing=true;
	return 0;
}

int BlitzMovie_Stop(){
	movie_playing=false;
	return 0;
}

void BlitzMovie_Close(){
	movie_playing=false;
}

////////////
// user32 //
////////////
int api_GetDesktopWindow(){
	return (int)(intptr_t)GetDesktopWindow();
}

int api_GetClientRect( int hwnd,int lpRect ){
	bbBank *b=bbapi::fromHandle<bbBank>( lpRect );
	if( !b || b->size<16 ) return 0;
	if( gxRuntime::deterministic() && hwnd==api_GetDesktopWindow() ){	//the fixed desktop of gxruntime.cpp
		int r[4]={ 0,0,1920,1080 };
		memcpy( b->data,r,16 );
		return 1;
	}
	return GetClientRect( toWindow( hwnd ),b->data );
}

int api_GetFocus(){
	//an automated run never takes the focus, and the game pauses itself without it
	return getenv( "BB_AUTOMATION" ) || GetFocus()==GetWindowHandle() ? appWindow() : 0;
}

// The game makes its window borderless by changing the style and then the position (fullscreen_window_fix.bb,
// Main.bb). The window is raylib's, so the same is asked of raylib rather than done behind its back.
int api_SetWindowLong( int hwnd,int nIndex,int dwNewLong ){
	if( hwnd!=appWindow() || nIndex!=GWL_STYLE ) return 0;
	if( dwNewLong & WS_CAPTION ) ClearWindowState( FLAG_WINDOW_UNDECORATED );
	else SetWindowState( FLAG_WINDOW_UNDECORATED );
	return 1;
}

int api_SetWindowPos( int hwnd,int hWndInsertAfter,int x,int y,int cx,int cy,int wFlags ){
	if( hwnd!=appWindow() ) return 0;
	if( !(wFlags & SWP_NOSIZE) ) SetWindowSize( cx,cy );
	if( !(wFlags & SWP_NOMOVE) ) SetWindowPosition( x,y );
	return 1;
}

//////////////
// kernel32 //
//////////////
void GlobalMemoryStatus( int buffer ){
	bbBank *b=bbapi::fromHandle<bbBank>( buffer );
	if( !b || b->size<32 ) return;

	struct{ unsigned length,load;unsigned long long sizes[7]; }m={ 64 };	//MEMORYSTATUSEX
	if( gxRuntime::deterministic() ){	//the debug HUD shows it: fixed 8 GB, half free
		m.load=50;
		for( int k=0;k<6;++k ) m.sizes[k]=(k & 1 ? 4ull : 8ull)<<30;
	}else{
		GlobalMemoryStatusEx( &m );
	}

	// The 32 bit MEMORYSTATUS the game declares cannot hold today's sizes: they stop at 2 GB - 1
	// (the original's numbers went negative there).
	int out[8]={ 32,(int)m.load };
	for( int k=0;k<6;++k ) out[k+2]=(int)std::min( m.sizes[k],0x7fffffffull );
	memcpy( b->data,out,32 );
}
