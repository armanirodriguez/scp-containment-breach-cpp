#ifndef GXSOUND_H
#define GXSOUND_H

#include "gxchannel.h"

class gxAudio;

// A loaded sample. Created through gxAudio::loadSound.
class gxSound{
public:
	gxAudio *audio;

	gxSound( gxAudio *audio );
	~gxSound();

	/***** GX INTERFACE *****/
	//actions
	// Starts a new voice with the sound's current defaults. The returned channel is owned by
	// gxAudio and stays valid until closeAudio: the game keeps polling channels long after they stop.
	gxChannel *play();

	//modifiers: defaults for voices started afterwards (pitch in hertz, volume 0..1, pan -1..1)
	void setLoop( bool loop );
	void setPitch( int hertz );
	void setVolume( float volume );
	void setPan( float pan );

private:
	friend class gxAudio;

	short *pcm=0;		//the whole file decoded: 16 bit interleaved frames, one silent frame before and two after
	int frames=0,channels=1,rate=0;
	bool loop=false;
	int def_freq=0,def_vol=255,def_pan=128;	//FMOD units, as the original kept them (see Voice in gxaudio.cpp)
};

#endif
