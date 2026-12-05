#ifndef GXAUDIO_H
#define GXAUDIO_H

#include <string>

#include "gxsound.h"

class gxRuntime;

// Created and destroyed only by gxRuntime::openAudio/closeAudio (the core opens it at startup;
// a null gxAudio is legal and makes every sound call a no-op).
// Without an audio device it still exists, but no sound loads and no stream opens.
class gxAudio{
public:
	gxRuntime *runtime;

	gxAudio( gxRuntime *runtime );
	~gxAudio();

	// Called from gxRuntime::idle(). Voices are mixed on the audio device's thread, so sound keeps playing
	// while the program is busy loading; this only notes whether the window is in front (see init).
	void update();

	// Deterministic mode only (gxruntime.h), by gxRuntime::presented: mixes the next 1/DET_HZ s on this thread
	// and returns its gxHash. No device is opened in that mode, so nothing is heard; BB_AUDIO_CAPTURE still records.
	unsigned long long mixFrame();

	// What the game's FSOUND_Init sets up: the number of channels that sounds and streams share (when all are
	// busy, a new sound stops the quietest one playing), and whether sound is heard while the window is not
	// the focused one. Until it is called there is no limit and sound is always heard.
	void init( int channels,bool global_focus );

	/***** GX INTERFACE *****/
	// loadSound resolves the file name with bbResolvePath. use_3d is always false (3D sound was removed).
	gxSound *loadSound( const std::string &filename,bool use_3d );
	gxSound *verifySound( gxSound *sound );
	void freeSound( gxSound *sound );

	// Whether c is a channel that play() or openStream() returned (and closeStream has not closed). The channel
	// of a sound that has ended remains one.
	bool verifyChannel( gxChannel *c );

	void setPaused( bool paused );	//pauses / resumes every playing channel, streams included
	void setVolume( float volume );	//master volume: did nothing in the original either

	// Streams, for the FSOUND_* userlib functions (the game's music): an Ogg Vorbis file decoded while it
	// plays. The file name goes through bbResolvePath. The channel is created stopped and is the caller's
	// until closeStream; 0 if the file cannot be streamed.
	gxChannel *openStream( const std::string &filename,bool loop );
	void playStream( gxChannel *stream );	//from the start of the file, at full volume
	void closeStream( gxChannel *stream );

private:
	friend class gxSound;

	gxChannel *play( gxSound *sound );
	void stop( gxSound *sound );	//ends the voices of a sound that is going away
};

#endif
