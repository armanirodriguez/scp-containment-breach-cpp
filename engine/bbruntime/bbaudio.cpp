
#include "std.h"
#include "bbaudio.h"

gxAudio *gx_audio;

//Checked outside debug mode too, as the runtime the game shipped with does: see bbCheckFailed (bbsys.h).
//Which command checks, the text and the result of a skipped command (0) are those of its runtime.dll.
static inline bool debugSound( gxSound *s,const char *fn ){
	return ( gx_audio && gx_audio->verifySound( s ) ) || bbCheckFailed( fn,"Sound does not exist" );
}

//[C++ port] The original never checked a channel: 0 did nothing and anything else was called through, so a
//value that never was a channel ended the program with "Memory access violation". Here such a value is
//reported like the other bad handles and the command is skipped. The channel of a sound that has ended
//stays valid, as it did there (see allocVoice, ../gx/gxaudio.cpp).
static inline bool debugChannel( gxChannel *c,const char *fn ){
	return ( gx_audio && gx_audio->verifyChannel( c ) ) || bbCheckFailed( fn,"Channel does not exist" );
}

static gxSound *loadSound( BBStr *f,bool use_3d ){
	string t=*f;delete f;
	return gx_audio ? gx_audio->loadSound( t,use_3d ) : 0;
}

gxSound *bbLoadSound( BBStr *f ){
	return loadSound( f,false );
}

void bbFreeSound( gxSound *sound ){
	if( !sound ) return;
	if( !debugSound( sound,"FreeSound" ) ) return;
	gx_audio->freeSound( sound );
}

void bbLoopSound( gxSound *sound ){
	if( !sound ) return;
	if( !debugSound( sound,"LoopSound" ) ) return;
	sound->setLoop( true );
}

void bbSoundPitch( gxSound *sound,int pitch ){
	if( !sound ) return;
	if( !debugSound( sound,"SoundPitch" ) ) return;
	sound->setPitch( pitch );
}

void bbSoundVolume( gxSound *sound,float volume ){
	if( !sound ) return;
	if( !debugSound( sound,"SoundVolume" ) ) return;
	sound->setVolume( volume );
}

void bbSoundPan( gxSound *sound,float pan ){
	if( !sound ) return;
	if( !debugSound( sound,"SoundPan" ) ) return;
	sound->setPan( pan );
}

gxChannel *bbPlaySound( gxSound *sound ){
	if( !sound ) return 0;
	if( !debugSound( sound,"PlaySound" ) ) return 0;
	return sound->play();
}

void bbStopChannel( gxChannel *channel ){
	if( !channel || !debugChannel( channel,"StopChannel" ) ) return;
	channel->stop();
}

void bbPauseChannel( gxChannel *channel ){
	if( !channel || !debugChannel( channel,"PauseChannel" ) ) return;
	channel->setPaused( true );
}

void bbResumeChannel( gxChannel *channel ){
	if( !channel || !debugChannel( channel,"ResumeChannel" ) ) return;
	channel->setPaused( false );
}

void bbChannelPitch( gxChannel *channel,int pitch ){
	if( !channel || !debugChannel( channel,"ChannelPitch" ) ) return;
	channel->setPitch( pitch );
}

void bbChannelVolume( gxChannel *channel,float volume ){
	if( !channel || !debugChannel( channel,"ChannelVolume" ) ) return;
	channel->setVolume( volume );
}

void bbChannelPan( gxChannel *channel,float pan ){
	if( !channel || !debugChannel( channel,"ChannelPan" ) ) return;
	channel->setPan( pan );
}

int bbChannelPlaying( gxChannel *channel ){
	if( !channel || !debugChannel( channel,"ChannelPlaying" ) ) return 0;
	return channel->isPlaying();
}

bool audio_create(){
	gx_audio=gx_runtime->openAudio( 0 );
	return true;
}

bool audio_destroy(){
	if( gx_audio ) gx_runtime->closeAudio( gx_audio );
	gx_audio=0;
	return true;
}

#include "../api/bbcall.h"
#include "../api/glue/bbaudio.inc"
