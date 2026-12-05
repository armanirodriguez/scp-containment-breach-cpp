// A loaded sample and the defaults its voices start with. Loading and playing are in gxaudio.cpp.
#include "gxsound.h"
#include "gxaudio.h"

gxSound::gxSound( gxAudio *a ):audio(a){
}

gxSound::~gxSound(){
	audio->stop( this );
	delete[] pcm;
}

gxChannel *gxSound::play(){
	return audio->play( this );
}

void gxSound::setLoop( bool l ){
	loop=l;
}

void gxSound::setPitch( int hertz ){
	def_freq=hertz;
}

void gxSound::setVolume( float volume ){
	def_vol=volume*255.0f;
}

void gxSound::setPan( float pan ){
	def_pan=(pan+1.0f)*127.5f;
}
