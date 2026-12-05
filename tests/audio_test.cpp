// Audio backend and userlib test: sound channels (volume, pan, pitch, pause, loop, natural end, stale handles),
// FSOUND streams, the skipped startup movies, the mod overlay for sound files and the user32/kernel32 shims.
// It cannot listen, so it taps raudio's final mix and measures what would reach the speakers.
// Run from the repo root: audio_test.exe prints "audio_test: PASS" and exits 0. It runs as an automated run
// (it sets BB_AUTOMATION itself if needed), which the engine keeps silent.
#include "bbapi.h"
#include "bbrun.h"
#include "userlibs.h"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <set>
#include <string>
#include <vector>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK( x ) do{ if( !(x) ) bbFatal( std::string( "audio_test FAILED line " )+std::to_string( __LINE__ )+": "+#x ); }while(0)

namespace fs=std::filesystem;

extern "C"{	//raudio's tap on the final mix (stereo float frames at the device's rate); tests see no raylib header
void AttachAudioMixedProcessor( void (*process)( void *buffer,unsigned int frames ) );
void DetachAudioMixedProcessor( void (*process)( void *buffer,unsigned int frames ) );
}

static std::mutex tap_lock;
static struct Tap{ double sum[2],frames;int crossings;float step,last; }tap;
static std::vector<float> tape;
static bool recording;
static bool ran;	//the program got to its end with a device
static float tone_cross;	//zero crossings per frame of the 441 Hz tone: 882 / device rate

static void tapMix( void *buffer,unsigned frames ){
	std::lock_guard<std::mutex> l( tap_lock );
	const float *f=(const float*)buffer;
	if( recording ) tape.insert( tape.end(),f,f+frames*2 );
	for( unsigned i=0;i<frames;++i,f+=2 ){
		float v=f[0]+f[1];
		if( (v>0)!=(tap.last>0) ) ++tap.crossings;
		tap.step=std::max( tap.step,fabsf( v-tap.last ) );
		tap.last=v;
		tap.sum[0]+=f[0]*f[0];tap.sum[1]+=f[1]*f[1];
	}
	tap.frames+=frames;
}

// RMS level of each side, zero crossings per frame (pitch) and the largest jump between two frames (clicks).
struct Level{ float l,r,cross,step; };

static Level measure( int ms ){
	Delay( 60 );	//past the short ramp to a new volume or pan
	{
		std::lock_guard<std::mutex> l( tap_lock );
		float last=tap.last;
		tap=Tap();tap.last=last;
	}
	Delay( ms );
	std::lock_guard<std::mutex> l( tap_lock );
	CHECK( tap.frames>0 );
	Level v={ (float)sqrt( tap.sum[0]/tap.frames ),(float)sqrt( tap.sum[1]/tap.frames ),float( tap.crossings/tap.frames ),tap.step };
	printf( "    level L %.4f R %.4f, crossings/frame %.5f, max step %.4f\n",v.l,v.r,v.cross,v.step );
	return v;
}

// Tapes the mix. recorded() ends that and returns the tape from its first to its last frame that is not silent.
static void record(){
	std::lock_guard<std::mutex> l( tap_lock );
	tape.clear();
	recording=true;
}

static std::vector<float> recorded(){
	Delay( 50 );
	std::lock_guard<std::mutex> l( tap_lock );
	recording=false;
	size_t a=0,b=tape.size();
	while( a<b && !tape[a] ) ++a;
	while( b>a && !tape[b-1] ) --b;
	return std::vector<float>( tape.begin()+(a&~1),tape.begin()+b );
}

static bool about( float a,float b,float tol=.02f ){
	return fabsf( a-b )<=tol*fabsf( b )+1e-4f;
}

// Time until the channel stops playing.
static int playedFor( int chn,int start ){
	while( ChannelPlaying( chn ) ){
		CHECK( MilliSecs()-start<20000 );
		Delay( 5 );
	}
	return MilliSecs()-start;
}

// One second of a 441 Hz sine at half scale (a whole number of cycles, so it loops seamlessly);
// in stereo the right side is half as loud as the left.
static void writeTone( const std::string &file,int channels ){
	const int rate=44100,frames=44100;
	std::ofstream f( file,std::ios::binary );
	auto put=[&]( unsigned v,int n ){ f.write( (const char*)&v,n ); };
	f<<"RIFF";put( 36+frames*channels*2,4 );f<<"WAVEfmt ";put( 16,4 );put( 1,2 );put( channels,2 );
	put( rate,4 );put( rate*channels*2,4 );put( channels*2,2 );put( 16,2 );f<<"data";put( frames*channels*2,4 );
	for( int i=0;i<frames;++i ){
		double s=16384*sin( i*2*3.14159265358979/100 );
		put( (unsigned)(int)lround( s ),2 );
		if( channels==2 ) put( (unsigned)(int)lround( s/2 ),2 );
	}
}

static const float A=.5f/1.41421356f;	//RMS of the tone

static void soundChannels(){
	printf( "looping mono tone\n" );
	int loop=LoadSound( "build\\audio_test\\mono.wav" );
	CHECK( loop );
	LoopSound( loop );
	CHECK( measure( 100 ).l==0 );	//nothing plays yet
	int c=PlaySound( loop );
	CHECK( c && ChannelPlaying( c ) );
	Level m=measure( 1200 );	//crosses the loop's seam
	//a mono channel starts at pan 128, and FMOD's pan table min(255,floor(16*sqrt(i))) gives 180 and 181 of 255 there
	CHECK( about( m.l,A*180/255 ) && about( m.r,A*181/255 ) );
	CHECK( m.step<=(m.l+m.r)*1.41421356f*3.14159265f*m.cross*1.15f );	//no click, at the seam or anywhere
	float cross=tone_cross=m.cross;

	ChannelVolume( c,.5f );	//FMOD volume 127
	m=measure( 300 );
	CHECK( about( m.l,A*127/255*180/255 ) && about( m.r,A*127/255*181/255 ) );
	ChannelVolume( c,1 );
	ChannelPan( c,-1 );
	m=measure( 300 );
	CHECK( about( m.l,A ) && m.r==0 );	//all left
	ChannelPan( c,1 );
	m=measure( 300 );
	CHECK( m.l==0 && about( m.r,A ) );	//all right
	ChannelPan( c,0 );	//FMOD pan 127
	m=measure( 300 );
	CHECK( about( m.l,A*181/255 ) && about( m.r,A*180/255 ) );
	ChannelPan( c,-.5f );	//FMOD pan 63: the table's entries 192 and 63
	m=measure( 300 );
	CHECK( about( m.l,A*221/255 ) && about( m.r,A*126/255 ) );
	ChannelPan( c,0 );

	ChannelPitch( c,88200 );
	CHECK( about( measure( 300 ).cross,cross*2 ) );
	ChannelPitch( c,22050 );
	CHECK( about( measure( 300 ).cross,cross/2 ) );
	ChannelPitch( c,44100 );

	PauseChannel( c );
	m=measure( 200 );
	CHECK( m.l==0 && m.r==0 && ChannelPlaying( c ) );	//paused still counts as playing
	ResumeChannel( c );
	CHECK( about( measure( 200 ).l,A*181/255 ) );
	CHECK( ChannelPlaying( c ) );	//several loops later
	StopChannel( c );
	CHECK( !ChannelPlaying( c ) && measure( 100 ).l==0 );

	printf( "one-shot mono tone\n" );
	int tone=LoadSound( "build\\audio_test\\mono.wav" );
	int t=MilliSecs();
	c=PlaySound( tone );
	t=playedFor( c,t );
	printf( "    1 s tone played for %d ms\n",t );
	CHECK( t>=900 && t<=1100 );

	//the handle of a finished sound is harmless
	ChannelVolume( c,1 );ChannelPan( c,1 );ChannelPitch( c,10000 );PauseChannel( c );ResumeChannel( c );StopChannel( c );
	CHECK( !ChannelPlaying( c ) && measure( 100 ).r==0 );

	t=MilliSecs();
	c=PlaySound( tone );
	ChannelPitch( c,88200 );
	t=playedFor( c,t );
	printf( "    at double pitch: %d ms\n",t );
	CHECK( t>=420 && t<=580 );

	t=MilliSecs();
	c=PlaySound( tone );
	Delay( 200 );
	PauseChannel( c );
	Delay( 300 );
	CHECK( ChannelPlaying( c ) );
	ResumeChannel( c );
	t=playedFor( c,t );
	printf( "    paused for 300 ms: %d ms\n",t );
	CHECK( t>=1200 && t<=1400 );

	int c1=PlaySound( tone ),c2=PlaySound( tone );	//independent channels
	CHECK( c1 && c2 && c1!=c2 && ChannelPlaying( c1 ) && ChannelPlaying( c2 ) );
	StopChannel( c1 );
	CHECK( !ChannelPlaying( c1 ) && ChannelPlaying( c2 ) );
	StopChannel( c2 );

	printf( "sound defaults\n" );
	SoundVolume( tone,.5f );SoundPan( tone,-1 );SoundPitch( tone,88200 );
	t=MilliSecs();
	c=PlaySound( tone );
	m=measure( 200 );
	CHECK( about( m.l,A*127/255 ) && m.r==0 && about( m.cross,cross*2 ) );
	t=playedFor( c,t );
	CHECK( t>=420 && t<=580 );

	printf( "stereo tone\n" );
	int stereo=LoadSound( "build\\audio_test\\stereo.wav" );
	CHECK( stereo );
	c=PlaySound( stereo );
	m=measure( 300 );
	CHECK( about( m.l,A ) && about( m.r,A/2 ) );	//a stereo channel starts with both sides at full volume
	ChannelPan( c,0 );
	m=measure( 300 );
	CHECK( about( m.l,A*181/255 ) && about( m.r,A/2*180/255 ) );
	c=PlaySound( stereo );
	FreeSound( stereo );	//ends its channels
	CHECK( !ChannelPlaying( c ) );
	FreeSound( tone );FreeSound( loop );

	printf( "game sounds\n" );
	CHECK( !LoadSound( "SFX\\no such sound.ogg" ) );
	t=MilliSecs();
	int step=LoadSound( "SFX\\Step\\Step1.ogg" );	//0.84 s, 48000 Hz mono
	int chatter=LoadSound( "SFX\\Radio\\Chatter2.ogg" );	//71.6 s, 44100 Hz stereo
	printf( "    both loaded in %d ms\n",MilliSecs()-t );
	CHECK( step && chatter );
	int cwm=LoadSound( "SFX\\SCP\\990\\cwm1.cwm" );	//an Ogg file by content, not by name
	CHECK( cwm );
	FreeSound( cwm );
	t=MilliSecs();
	c=PlaySound( step );
	CHECK( ChannelPlaying( c ) );
	t=playedFor( c,t );
	printf( "    Step1.ogg (0.84 s) played for %d ms\n",t );
	CHECK( t>=740 && t<=940 );
	c=PlaySound( chatter );
	m=measure( 1000 );
	CHECK( m.l>0 && m.r>0 && ChannelPlaying( c ) );
	StopChannel( c );
	CHECK( !ChannelPlaying( c ) );
	FreeSound( step );FreeSound( chatter );
}

// The channel pool of the original: 4096 channels handed out in turn, more only when all of them are busy.
static void channelPool(){
	printf( "channel pool\n" );
	int snd=LoadSound( "build\\audio_test\\mono.wav" );
	int first=PlaySound( snd );
	StopChannel( first );
	for( int k=1;k<4096;++k ){
		int c=PlaySound( snd );
		CHECK( c && c!=first );
		StopChannel( c );
	}
	CHECK( PlaySound( snd )==first );	//only now does the stale handle come to mean another sound
	StopChannel( first );

	std::set<int> busy;	//paused channels are in use
	for( int k=0;k<5000;++k ){
		int c=PlaySound( snd );
		PauseChannel( c );
		busy.insert( c );
	}
	CHECK( busy.size()==5000 );
	for( int c:busy ) CHECK( ChannelPlaying( c ) );
	FreeSound( snd );
	for( int c:busy ) CHECK( !ChannelPlaying( c ) );
}

// The game calls FSOUND_Init again (FMod.bb): 64 channels for sounds and streams together instead of the
// runtime's 1024, and no FSOUND_INIT_GLOBALFOCUS, so nothing is heard while the window is not in front.
static void fmodInit(){
	printf( "FSOUND_Init\n" );
	int snd=LoadSound( "build\\audio_test\\mono.wav" );
	LoopSound( snd );
	CHECK( !FSOUND_Init( 44100,1025,0 ) && !FSOUND_Init( 3999,64,0 ) );	//refused, as FMOD did
	CHECK( FSOUND_Init( 44100,4,2 ) );
	int st=FSOUND_Stream_Open( "SFX\\Music\\Menu.ogg",2,0 );
	int ch=FSOUND_Stream_Play( -1,st );
	FSOUND_SetVolume( ch,10 );	//a stream holds a channel and is never the one to give way, however quiet
	const float vol[4]={ .9f,.2f,.5f,.7f };
	int c[4];
	for( int k=0;k<3;++k ){
		c[k]=PlaySound( snd );
		ChannelVolume( c[k],vol[k] );
	}
	PauseChannel( c[2] );	//a paused channel is as busy as any
	for( int k=0;k<3;++k ) CHECK( ChannelPlaying( c[k] ) );
	c[3]=PlaySound( snd );	//all four channels are busy: the quietest sound gives way
	ChannelVolume( c[3],vol[3] );
	CHECK( ChannelPlaying( c[0] ) && !ChannelPlaying( c[1] ) && ChannelPlaying( c[2] ) && ChannelPlaying( c[3] ) && FSOUND_IsPlaying( ch ) );
	int c4=PlaySound( snd );	//and again: now the paused one at .5
	CHECK( ChannelPlaying( c[0] ) && !ChannelPlaying( c[2] ) && ChannelPlaying( c[3] ) && ChannelPlaying( c4 ) && FSOUND_IsPlaying( ch ) );
	FSOUND_Stream_Close( st );
	StopChannel( c[3] );StopChannel( c4 );

	CHECK( measure( 200 ).l>0 );
	CHECK( FSOUND_Init( 44100,64,0 ) );	//as the game does; the window of an automated run never has the focus
	Level m=measure( 200 );
	CHECK( m.l==0 && m.r==0 && ChannelPlaying( c[0] ) );	//playing on, unheard
	CHECK( FSOUND_Init( 44100,1024,2 ) );
	CHECK( measure( 200 ).l>0 );
	FreeSound( snd );
}

static void streams(){
	printf( "music stream\n" );
	int st=FSOUND_Stream_Open( "SFX\\Music\\Menu.ogg",2,0 );	//96000 Hz stereo
	CHECK( st>0 );
	int ch=FSOUND_Stream_Play( -1,st );
	CHECK( ch>0 );
	FSOUND_SetVolume( ch,255 );
	FSOUND_SetPaused( ch,0 );
	CHECK( FSOUND_IsPlaying( ch ) );
	Level m=measure( 1500 );
	CHECK( m.l>0 && m.r>0 );
	FSOUND_SetVolume( ch,128 );
	Level half=measure( 1500 );
	CHECK( half.l>0 && half.l<m.l*.9f );	//music is not a steady signal: only "clearly quieter"
	FSOUND_SetVolume( ch,255 );
	CHECK( FSOUND_SetPan( ch,0 ) );
	m=measure( 500 );
	CHECK( m.l>0 && m.r==0 );
	FSOUND_SetPan( ch,255 );
	m=measure( 500 );
	CHECK( m.l==0 && m.r>0 );
	FSOUND_SetPan( ch,-1 );	//FSOUND_STEREOPAN: both sides again
	m=measure( 500 );
	CHECK( m.l>0 && m.r>0 );
	FSOUND_SetPaused( ch,1 );
	m=measure( 300 );
	CHECK( m.l==0 && m.r==0 && FSOUND_IsPlaying( ch ) );
	FSOUND_SetPaused( ch,0 );
	CHECK( measure( 500 ).r>0 );
	FSOUND_StopSound( ch );
	CHECK( !FSOUND_IsPlaying( ch ) && measure( 100 ).r==0 );
	FSOUND_Stream_Stop( st );
	CHECK( FSOUND_Stream_Close( st ) );

	//stale and unknown ids
	FSOUND_SetVolume( ch,100 );FSOUND_SetPan( ch,0 );FSOUND_SetPaused( ch,0 );FSOUND_StopSound( ch );
	FSOUND_Stream_Stop( st );FSOUND_Stream_Close( st );FSOUND_Stream_Stop( 0 );FSOUND_StopSound( -1 );
	CHECK( !FSOUND_IsPlaying( ch ) && !FSOUND_IsPlaying( 0 ) && !FSOUND_IsPlaying( 12345 ) );
	CHECK( FSOUND_Stream_Play( -1,st )==-1 );
	CHECK( !FSOUND_Stream_Open( "SFX\\no such stream.ogg",0,0 ) );

	printf( "one-shot and looping stream\n" );
	int t=MilliSecs();
	st=FSOUND_Stream_Open( "SFX\\Door\\DoorOpen1.ogg",0,0 );	//2.248 s
	ch=FSOUND_Stream_Play( -1,st );
	CHECK( ch>0 && FSOUND_IsPlaying( ch ) );
	while( FSOUND_IsPlaying( ch ) ){
		CHECK( MilliSecs()-t<20000 );
		Delay( 5 );
	}
	t=MilliSecs()-t;
	printf( "    DoorOpen1.ogg (2.248 s) streamed for %d ms\n",t );
	CHECK( t>=2150 && t<=2350 );
	FSOUND_Stream_Close( st );

	st=FSOUND_Stream_Open( "SFX\\Door\\DoorOpen1.ogg",2,0 );
	ch=FSOUND_Stream_Play( -1,st );
	Delay( 5000 );
	CHECK( FSOUND_IsPlaying( ch ) );	//into its third round
	FSOUND_Stream_Close( st );	//closing a playing stream ends it
	CHECK( !FSOUND_IsPlaying( ch ) );

	// A file at the device's own rate is mixed without resampling, so the samples of a stream (decoded window by
	// window) must be exactly those of the same file loaded whole.
	int rate=int( 882/tone_cross+.5f );
	const char *file=abs( rate-48000 )<200 ? "SFX\\Step\\Step1.ogg" : abs( rate-44100 )<200 ? "SFX\\Door\\DoorOpen1.ogg" : 0;
	printf( "stream against loaded sound (device at about %d Hz)\n",rate );
	if( file ){
		int snd=LoadSound( file );
		record();
		playedFor( PlaySound( snd ),MilliSecs() );
		std::vector<float> whole=recorded();
		FreeSound( snd );
		st=FSOUND_Stream_Open( file,0,0 );
		record();
		ch=FSOUND_Stream_Play( -1,st );
		while( FSOUND_IsPlaying( ch ) ) Delay( 5 );
		std::vector<float> streamed=recorded();
		FSOUND_Stream_Close( st );
		printf( "    %d and %d samples\n",(int)whole.size(),(int)streamed.size() );
		size_t n=std::min( whole.size(),streamed.size() );
		CHECK( n>20000 && std::max( whole.size(),streamed.size() )-n<=8 );	//a stream ends two frames early
		CHECK( !memcmp( whole.data(),streamed.data(),n*sizeof(float) ) );
	}else printf( "    skipped: no test file at that rate\n" );

	printf( "startup movie\n" );
	BlitzMovie_Open( "GFX\\menu\\startup_Undertow.avi" );
	CHECK( BlitzMovie_GetWidth()>0 && BlitzMovie_GetHeight()>0 );
	BlitzMovie_Close();
	BlitzMovie_OpenDecodeToImage( "GFX\\menu\\startup_Undertow.avi",0,0 );
	BlitzMovie_Play();
	st=FSOUND_Stream_Open( "GFX\\menu\\startup_Undertow.ogg",0,0 );
	ch=FSOUND_Stream_Play( -1,st );
	FSOUND_SetVolume( ch,255 );
	FSOUND_SetPaused( ch,0 );
	CHECK( st>0 && ch>0 && !FSOUND_IsPlaying( ch ) );	//the soundtrack is over at once: the game skips the movie
	FSOUND_StopSound( ch );FSOUND_Stream_Stop( st );FSOUND_Stream_Close( st );
	BlitzMovie_Stop();
	BlitzMovie_Close();
	st=FSOUND_Stream_Open( "GFX\\menu\\startup_Undertow.ogg",0,0 );	//48000 Hz stereo
	ch=FSOUND_Stream_Play( -1,st );
	CHECK( FSOUND_IsPlaying( ch ) );	//streams play again once the movie is closed
	FSOUND_Stream_Close( st );
}

// A sound and a stream that exist only in a mod.
static void modOverlay(){
	printf( "mod overlay\n" );
	bool had_mods=fs::exists( "mods" );
	fs::create_directories( "mods/!audio_test/SFX" );
	fs::copy_file( "build/audio_test/mono.wav","mods/!audio_test/SFX/audio_test_only.wav",fs::copy_options::overwrite_existing );
	std::string ogg="SFX/Step/Step1.ogg";	//where the working directory lacks the game's files they are in BB_BASEDIR
	if( !fs::exists( ogg ) && getenv( "BB_BASEDIR" ) ) ogg=getenv( "BB_BASEDIR" )+("/"+ogg);
	fs::copy_file( ogg,"mods/!audio_test/SFX/audio_test_only.ogg",fs::copy_options::overwrite_existing );
	int snd=LoadSound( "SFX\\audio_test_only.wav" );
	int st=FSOUND_Stream_Open( "SFX\\audio_test_only.ogg",0,0 );
	FreeSound( snd );
	FSOUND_Stream_Close( st );
	fs::remove_all( "mods/!audio_test" );
	if( !had_mods ) fs::remove( "mods" );
	CHECK( snd && st );
}

static void systemCalls(){
	printf( "user32 / kernel32\n" );
	int w=0,h=0;	//the largest graphics mode is the desktop
	for( int k=1;k<=CountGfxModes();++k ){
		if( GfxModeWidth( k )>=w && GfxModeHeight( k )>=h ){ w=GfxModeWidth( k );h=GfxModeHeight( k ); }
	}
	int rect=CreateBank( 16 );
	CHECK( api_GetDesktopWindow() && api_GetClientRect( api_GetDesktopWindow(),rect ) );
	printf( "    desktop %d x %d\n",PeekInt( rect,8 )-PeekInt( rect,0 ),PeekInt( rect,12 )-PeekInt( rect,4 ) );
	CHECK( PeekInt( rect,8 )-PeekInt( rect,0 )==w && PeekInt( rect,12 )-PeekInt( rect,4 )==h );

	int hwnd=atoi( SystemProperty( "AppHWND" ).c_str() );
	CHECK( hwnd && api_GetFocus()==hwnd );	//an automated run always "has" the focus

	//the game's borderless window calls, here with a size that is easy to recognise and without moving the window
	CHECK( api_SetWindowLong( hwnd,-16,(int)0x80000000 ) );	//GWL_STYLE, WS_POPUP
	CHECK( api_SetWindowPos( hwnd,0,0,0,320,240,0x40|2 ) );	//SWP_SHOWWINDOW|SWP_NOMOVE
	CHECK( api_GetClientRect( hwnd,rect ) );
	CHECK( PeekInt( rect,8 )-PeekInt( rect,0 )==320 && PeekInt( rect,12 )-PeekInt( rect,4 )==240 );
	CHECK( !api_SetWindowLong( hwnd+4,-16,0 ) && !api_SetWindowPos( hwnd+4,0,0,0,1,1,0 ) );	//not the app window
	FreeBank( rect );

	int mem=CreateBank( 32 );
	GlobalMemoryStatus( mem );
	printf( "    memory: %d%% used, %d MB of %d MB free\n",PeekInt( mem,4 ),PeekInt( mem,12 )>>20,PeekInt( mem,8 )>>20 );
	CHECK( PeekInt( mem,0 )==32 && PeekInt( mem,4 )>=0 && PeekInt( mem,4 )<=100 );
	CHECK( PeekInt( mem,8 )>0 && PeekInt( mem,12 )>0 && PeekInt( mem,12 )<=PeekInt( mem,8 ) );
	FreeBank( mem );
}

// BB_AUDIO_CAPTURE (the test facility in gxaudio.cpp) records the mix before the focus mute: the tap, which
// comes after it, hears nothing of this tone, and captured() finds it at the end of the file.
static void captureTone(){
	printf( "capture\n" );
	int snd=LoadSound( "build\\audio_test\\mono.wav" );
	LoopSound( snd );
	CHECK( FSOUND_Init( 44100,64,0 ) );	//as the game does: silent without the focus
	int c=PlaySound( snd );
	Level m=measure( 400 );
	CHECK( m.l==0 && m.r==0 && ChannelPlaying( c ) );
	FreeSound( snd );
}

// After the run: the file is a float WAVE whose sizes are right, and its last sound is that tone at its level.
static bool captured(){
	std::ifstream f( "build/audio_test/capture.wav",std::ios::binary );
	std::vector<char> d( (std::istreambuf_iterator<char>( f )),std::istreambuf_iterator<char>() );
	unsigned h[11]={};
	if( d.size()<44 ) return false;
	memcpy( h,d.data(),44 );
	if( h[0]!=0x46464952 || h[1]!=d.size()-8 || h[5]!=0x20003 || h[10]!=d.size()-44 ) return false;
	const float *s=(const float*)(d.data()+44);
	size_t n=h[10]/8,rate=h[6];
	while( n && !s[n*2-2] && !s[n*2-1] ) --n;
	if( n<rate/2 ) return false;
	double sum[2]={};
	size_t a=n-rate/4,b=n-rate/20;
	for( size_t k=a;k<b;++k ){ sum[0]+=s[k*2]*s[k*2];sum[1]+=s[k*2+1]*s[k*2+1]; }
	float l=(float)sqrt( sum[0]/(b-a) ),r=(float)sqrt( sum[1]/(b-a) );
	printf( "    captured %d frames at %d Hz, the muted tone at L %.4f R %.4f\n",(int)(h[10]/8),(int)rate,l,r );
	return about( l,A*180/255 ) && about( r,A*181/255 );
}

static void program(){
	fs::create_directories( "build/audio_test" );
	writeTone( "build/audio_test/mono.wav",1 );
	writeTone( "build/audio_test/stereo.wav",2 );

	int probe=LoadSound( "build\\audio_test\\mono.wav" );
	if( !probe ){	//the engine runs without sound then, as the original did
		printf( "audio_test: SKIPPED, no audio device\n" );
		return;
	}
	FreeSound( probe );

	AttachAudioMixedProcessor( tapMix );
	systemCalls();
	soundChannels();
	channelPool();
	fmodInit();
	streams();
	modOverlay();
	captureTone();
	DetachAudioMixedProcessor( tapMix );
	ran=true;
}

int main( int argc,char **argv ){
	setvbuf( stdout,0,_IONBF,0 );
	if( !getenv( "BB_AUTOMATION" ) ){	//a script that just outlasts the test
		fs::create_directories( "build" );
		std::ofstream( "build/audio_test.script" )<<"wait 600000\n";
		_putenv( "BB_AUTOMATION=build/audio_test.script" );
	}
	fs::create_directories( "build/audio_test" );
	_putenv( "BB_AUDIO_CAPTURE=build/audio_test/capture.wav" );
	int r=bbRun( argc,argv,program );
	if( !r && ran ){
		if( !captured() ){ printf( "audio_test FAILED: capture\n" );return 1; }
		printf( "audio_test: PASS\n" );
	}
	return r;
}
