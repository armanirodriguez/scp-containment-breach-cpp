// Audio on raylib's raudio module: raudio opens the device and decodes the files, and the voices are mixed
// here, inside its device callback, the way FMOD 3.75 (the sound library of the original) mixed them.
// raudio's own voices cannot stand in for FMOD channels: a Sound cannot loop, a paused buffer cannot be
// stopped, panning is a fixed non-linear law with left and right swapped, and Music must be pumped by the
// main thread (silence whenever the game loads) and drops the end of a stream.
// Channel semantics follow the Blitz3D gxaudio.cpp / gxsound.cpp (zlib licence, see ../LICENSE-blitz3d.txt).
#include "gxaudio.h"
#include "gxruntime.h"
#include "gxtrace.h"
#include "../api/bbcall.h"
#include "../api/bbpath.h"

#include <raylib.h>
#define STB_VORBIS_HEADER_ONLY
#include "external/stb_vorbis.c"	//declarations of the Ogg decoder raudio is built with

#include <algorithm>
#include <atomic>
#include <cmath>
#include <mutex>
#include <set>
#include <unordered_set>
#include <vector>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef std::lock_guard<std::mutex> Lock;

static std::mutex mix_lock;		//the device thread mixes while the program changes voices
static int device_rate;
// Sounds load and play: there is a device, or the run is deterministic (gxruntime.h), which opens none and mixes
// on the main thread instead, at DET_RATE (FMOD's own rate: no resampling for most of the game's files).
static bool ready;
enum{ DET_RATE=44100 };

// What FSOUND_Init set up. The original runtime asked for 1024 channels and sound whether or not the window is
// in front; the game asks again, for 64 and without that (see gxAudio::init).
// ponytail: before init there is no limit where the original had 1024; nothing plays that many sounds.
static int max_channels=0x7fffffff;
static bool global_focus=true;
static std::atomic<bool> muted;

// What FMOD makes of the 0..1 floats Blitz hands it: 0..255, truncated.
static int unit( float v ){
	return v>0 ? (v<1 ? int( v*255.0f ) : 255) : 0;
}

// An FMOD channel: a voice of a loaded sound, or a stream.
// Volume and pan are in FMOD's units, 0..255. Pan 0 is left, 255 right; -1 (FSOUND_STEREOPAN, what a stereo
// sample starts with) plays both sides at full volume. Otherwise a side gets vol*T[pan]/255 with FMOD's table
// T[i]=min(255,floor(16*sqrt(i))) (fmod.dll's software mixer), which is about constant power: 180/255 a side
// at the centre, not half.
struct Voice : public gxChannel{
	enum{ WINDOW=4096 };

	const short *pcm=0;			//frame 0 of the data; frames -1 to frames+1 exist for the interpolation
	int frames=0,channels=1,rate=0;
	stb_vorbis *ogg=0;			//a stream: the data is a window of the file, decoded as it plays
	std::vector<short> window;
	double pos=0,step=0;		//in frames; step is frames per output frame
	int vol=255,pan=128;
	float gain[2]={};			//what was mixed last, to reach a new volume or pan without a click
	bool loop=false,playing=false,paused=false,fresh=false;

	// FMOD's volume of the left (0) or right (1) side, 0..255.
	int side( int c ) const{
		return pan<0 ? vol : vol*std::min( 255,int( 16*sqrtf( float( c ? pan : 255-pan ) ) ) )/255;
	}
	int level() const{	//what FMOD compares to find the quietest channel
		return (side( 0 )+side( 1 ))/2;
	}

	// mix_lock held. A channel starts unpaused at the start of its data.
	void start( int hz,int volume,int panning ){
		pos=0;step=double( hz )/device_rate;vol=volume;pan=panning;
		fresh=playing=true;paused=false;
	}

	// Device thread: slides the window of a stream. Its last three frames stay as the interpolation's neighbours.
	// ponytail: the file is read and decoded here, on the device thread, so a disk that stalls stalls the
	// whole mix. Decode ahead on a worker thread if that is ever heard.
	bool decode(){
		short *buf=window.data(),*dst=buf+3*channels;
		memmove( buf,buf+frames*channels,3*channels*sizeof(short) );
		frames=stb_vorbis_get_samples_short_interleaved( ogg,channels,dst,WINDOW*channels );
		if( !frames && loop ){
			stb_vorbis_seek_start( ogg );
			frames=stb_vorbis_get_samples_short_interleaved( ogg,channels,dst,WINDOW*channels );
		}
		return frames>0;
	}

	// Device thread: adds n frames of this voice to the stereo float mix.
	// FMOD mixed at 44100 Hz, the rate of nearly all the game's files, with linear interpolation. The device
	// here usually runs at 48000 Hz, so every voice is resampled; 4 point (Catmull-Rom) interpolation halves
	// what that costs in treble (-1.6 dB at 15 kHz).
	// ponytail: images of the top octave remain at about -27 dB; a polyphase filter is the upgrade.
	void mix( float *out,unsigned n ){
		float to[2]={ side( 0 )/(255*32768.0f),side( 1 )/(255*32768.0f) };
		if( fresh ){ gain[0]=to[0];gain[1]=to[1];fresh=false; }
		float ramp[2]={ (to[0]-gain[0])/n,(to[1]-gain[1])/n };

		for( ;n--;out+=2,pos+=step ){
			while( pos>=frames ){	//off the end of the data: the next piece of the file, the loop, or the end
				int played=frames;
				if( ogg ? !decode() : !loop ){ playing=false;return; }
				pos-=played;
			}
			int p=int( pos ),i[4]={ p-1,p,p+1,p+2 };
			if( loop && !ogg ) for( int &k:i ) k=(k+frames)%frames;	//the neighbours across the seam of a loop
			float t=float( pos-p );
			for( int c=0;c<2;++c ){
				int o=c*(channels-1);
				float a=pcm[i[0]*channels+o],b=pcm[i[1]*channels+o],d=pcm[i[2]*channels+o],e=pcm[i[3]*channels+o];
				out[c]+=( b+.5f*t*( d-a+t*( 2*a-5*b+4*d-e+t*( 3*(b-d)+e-a ) ) ) )*(gain[c]+=ramp[c]);
			}
		}
		gain[0]=to[0];gain[1]=to[1];
	}

	/***** GX INTERFACE *****/
	// A channel that ended, or whose handle is stale, is a voice that is not playing: these do no harm to it.
	void stop(){
		Lock l( mix_lock );
		playing=paused=false;
	}
	void setPaused( bool p ){
		Lock l( mix_lock );
		if( playing ) paused=p;	//a paused channel still counts as playing, as in FMOD
	}
	void setPitch( int hz ){
		Lock l( mix_lock );
		if( hz>=100 && hz<=705600 ) step=double( hz )/device_rate;	//FMOD's range; it could also play backwards
	}
	void setVolume( float v ){
		Lock l( mix_lock );
		vol=unit( v );
	}
	void setPan( float p ){
		Lock l( mix_lock );
		pan=p<-1 ? -1 : unit( (p+1)*.5f );	//below -1 the original's arithmetic arrived at FSOUND_STEREOPAN
	}
	bool isPlaying(){
		Lock l( mix_lock );
		return playing;
	}
};

static std::set<gxSound*> sound_set;
static std::vector<Voice*> voices;	//everything the device thread may mix: the sound channels and the open streams
static std::vector<Voice*> pool;	//the sound channels
static std::unordered_set<gxChannel*> channel_set;	//the voices again, for verifyChannel (main thread only)
static int next_chan;

// TEST FACILITY, not used by the game: BB_AUDIO_CAPTURE=<file.wav> records the whole run's stereo mix (32 bit
// float at the device's rate) as it is before the focus mute below and before the mute of an automated run, so
// that the sound of a scripted run, which nobody hears, can be measured. "audio capture: started" on stdout
// marks frame 0 of the file for whoever timestamps the program's output, and "audio capture: N frames at R Hz"
// its end (a file shorter than the time between the two lines means the device dropped out).
static FILE *capture;
static unsigned capture_frames;

static void captureHeader(){
	unsigned bytes=capture_frames*8;
	unsigned h[11]={ 0x46464952,36+bytes,0x45564157,0x20746d66,16,0x20003,(unsigned)device_rate,(unsigned)device_rate*8,0x200008,0x61746164,bytes };
	fseek( capture,0,SEEK_SET );
	fwrite( h,4,11,capture );	//RIFF WAVE, fmt: IEEE float, 2 channels, 8 bytes a frame
}

static void mixVoices( void *out,unsigned frames ){
	Lock l( mix_lock );
	for( Voice *v:voices ) if( v->playing && !v->paused ) v->mix( (float*)out,frames );
	if( capture ){
		if( !capture_frames ){ printf( "audio capture: started\n" );fflush( stdout ); }
		capture_frames+=fwrite( out,8,frames,capture );
	}
	//DirectSound without global focus: everything plays on, unheard (nothing but these voices is in the mix)
	if( muted ) memset( out,0,frames*2*sizeof(float) );
}

// mix_lock held. FMOD's channels are shared by sounds and streams. When all are busy, the new sound takes the
// channel of the quietest sound playing (paused ones included); a stream never gives way.
// ponytail: among equally quiet sounds FMOD took the first in its own channel order, this takes the first here;
// and with every channel held by a stream FMOD played nothing new, this plays it anyway.
static void makeRoom(){
	int busy=0;
	for( Voice *v:voices ) busy+=v->playing;
	if( busy<max_channels ) return;
	Voice *quietest=0;
	for( Voice *v:voices ){
		if( v->playing && !v->ogg && (!quietest || v->level()<quietest->level()) ) quietest=v;
	}
	if( quietest ) quietest->playing=quietest->paused=false;
}

// A sound channel that is not playing, chosen as the original chose it: round robin through a pool that
// only grows when every channel is busy. The handle of a finished sound thus stays dead for the next 4095
// plays before it comes to mean another sound.
static Voice *allocVoice(){
	for( size_t k=0;k<pool.size();++k ){
		Voice *&v=pool[next_chan];
		next_chan=(next_chan+1)%pool.size();
		if( !v ){
			v=new Voice;
			channel_set.insert( v );
			Lock l( mix_lock );
			voices.push_back( v );
			return v;
		}
		if( !v->isPlaying() ) return v;
	}
	next_chan=pool.size();
	pool.resize( pool.size()*2 );
	return allocVoice();
}

gxAudio::gxAudio( gxRuntime *r ):runtime(r){
	if( gxRuntime::deterministic() ){
		device_rate=DET_RATE;
	}else{
		InitAudioDevice();
		if( !IsAudioDeviceReady() ) return;
		short silence=0;	//raudio tells the device's rate only through a sound converted to it
		Sound probe=LoadSoundFromWave( Wave{ 1,8000,16,1,&silence } );
		device_rate=probe.stream.sampleRate;
		UnloadSound( probe );
	}
	ready=true;

	next_chan=0;
	pool.assign( 4096,0 );
	if( const char *f=getenv( "BB_AUDIO_CAPTURE" ) ){
		capture_frames=0;
		if( (capture=fopen( f,"wb" )) ) captureHeader();
	}
	if( gxRuntime::deterministic() ) return;
	AttachAudioMixedProcessor( mixVoices );

	//an automated run (BB_AUTOMATION) is not there to be heard: everything is mixed, nothing reaches the speakers
	if( getenv( "BB_AUTOMATION" ) ) SetMasterVolume( 0 );
}

// Deterministic mode: the presented frame's share of sound, mixed here rather than by the device. Nothing hears it.
unsigned long long gxAudio::mixFrame(){
	static std::vector<float> mix;
	if( !ready ) return 0;
	mix.assign( DET_RATE/gxRuntime::DET_HZ*2,0.0f );
	mixVoices( mix.data(),DET_RATE/gxRuntime::DET_HZ );
	return gxHash( mix.data(),mix.size()*sizeof(float) );
}

gxAudio::~gxAudio(){
	ready=false;
	if( IsAudioDeviceReady() ){
		DetachAudioMixedProcessor( mixVoices );
		CloseAudioDevice();
	}
	if( capture ){
		captureHeader();
		fclose( capture );
		capture=0;
		printf( "audio capture: %u frames at %d Hz\n",capture_frames,device_rate );fflush( stdout );	//against the clock: dropouts
	}
	while( sound_set.size() ) freeSound( *sound_set.begin() );
	for( Voice *v:voices ){
		if( v->ogg ) stb_vorbis_close( v->ogg );
		delete v;
	}
	voices.clear();
	pool.clear();
	channel_set.clear();
}

void gxAudio::update(){
	muted=!global_focus && IsWindowReady() && !IsWindowFocused() && !gxRuntime::deterministic();
}

void gxAudio::init( int channels,bool focus ){
	{
		Lock l( mix_lock );
		max_channels=channels;
	}
	global_focus=focus;
	update();
}

gxSound *gxAudio::loadSound( const std::string &f,bool use3d ){
	if( !ready ) return 0;

	std::string file=bbResolvePath( f );
	int size=0;
	unsigned char *data=LoadFileData( file.c_str(),&size );
	if( !data ) return 0;
	//FMOD went by a file's content and raudio goes by its name: the game has Ogg files called .cwm
	const char *type=TextToLower( GetFileExtension( file.c_str() ) );	//wav, ogg, mp3, qoa
	if( size>=4 && !memcmp( data,"OggS",4 ) ) type=".ogg";
	else if( size>=4 && !memcmp( data,"RIFF",4 ) ) type=".wav";
	Wave w=LoadWaveFromMemory( type,data,size );
	UnloadFileData( data );
	if( w.data && (w.sampleSize!=16 || w.channels>2) ) WaveFormat( &w,w.sampleRate,16,std::min( (int)w.channels,2 ) );
	if( !w.data || !w.frameCount ){
		UnloadWave( w );
		return 0;
	}

	gxSound *s=new gxSound( this );
	s->frames=w.frameCount;s->channels=w.channels;s->rate=s->def_freq=w.sampleRate;
	s->def_pan=w.channels==2 ? -1 : 128;
	s->pcm=new short[(s->frames+3)*s->channels]();
	memcpy( s->pcm+s->channels,w.data,s->frames*s->channels*sizeof(short) );
	UnloadWave( w );
	sound_set.insert( s );
	return s;
}

gxSound *gxAudio::verifySound( gxSound *s ){
	return sound_set.count( s ) ? s : 0;
}

void gxAudio::freeSound( gxSound *s ){
	if( !sound_set.erase( s ) ) return;
	bbapi::forget( s );
	delete s;
}

bool gxAudio::verifyChannel( gxChannel *c ){
	return channel_set.count( c )!=0;
}

void gxAudio::setPaused( bool paused ){
	Lock l( mix_lock );
	for( Voice *v:voices ) if( v->playing ) v->paused=paused;
}

void gxAudio::setVolume( float volume ){
}

gxChannel *gxAudio::play( gxSound *s ){
	Voice *v=allocVoice();
	Lock l( mix_lock );
	makeRoom();
	v->pcm=s->pcm+s->channels;v->frames=s->frames;v->channels=s->channels;v->loop=s->loop;
	bool valid=s->def_freq>=100 && s->def_freq<=705600;
	v->start( valid ? s->def_freq : s->rate,std::clamp( s->def_vol,0,255 ),std::clamp( s->def_pan,-1,255 ) );
	return v;
}

void gxAudio::stop( gxSound *s ){
	Lock l( mix_lock );
	for( Voice *v:voices ) if( v->pcm==s->pcm+s->channels ) v->playing=v->paused=false;
}

gxChannel *gxAudio::openStream( const std::string &f,bool loop ){
	if( !ready ) return 0;

	// ponytail: Ogg Vorbis only, which is what every stream of the game is. Another format needs its
	// decoder next to stb_vorbis in Voice::decode.
	stb_vorbis *ogg=stb_vorbis_open_filename( bbResolvePath( f ).c_str(),0,0 );
	if( !ogg ) return 0;
	stb_vorbis_info info=stb_vorbis_get_info( ogg );

	Voice *v=new Voice;
	v->ogg=ogg;v->loop=loop;v->rate=info.sample_rate;v->channels=std::min( info.channels,2 );
	v->window.resize( (Voice::WINDOW+3)*v->channels );
	v->pcm=v->window.data()+v->channels;
	channel_set.insert( v );
	Lock l( mix_lock );
	voices.push_back( v );
	return v;
}

void gxAudio::playStream( gxChannel *stream ){
	Voice *v=static_cast<Voice*>( stream );
	Lock l( mix_lock );
	v->playing=false;	//a stream that is played again goes on using its own channel
	makeRoom();
	stb_vorbis_seek_start( v->ogg );
	std::fill( v->window.begin(),v->window.end(),0 );
	v->frames=0;
	v->start( v->rate,255,v->channels==2 ? -1 : 128 );
}

void gxAudio::closeStream( gxChannel *stream ){
	Voice *v=static_cast<Voice*>( stream );
	channel_set.erase( v );
	{
		Lock l( mix_lock );
		voices.erase( std::find( voices.begin(),voices.end(),v ) );
	}
	stb_vorbis_close( v->ogg );
	delete v;
}
