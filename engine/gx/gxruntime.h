// gx backend interface, derived from the Blitz3D gxruntime (zlib licence, see ../LICENSE-blitz3d.txt).
// The vendored core (../bbruntime, ../blitz3d) only talks to the platform through the gx* classes.
// No header in this directory may include raylib.h or windows.h: backends keep such state in their .cpp.
#ifndef GXRUNTIME_H
#define GXRUNTIME_H

#include <string>
#include <vector>

#include "gxaudio.h"
#include "gxinput.h"
#include "gxgraphics.h"
#include "gxfilesystem.h"
#include "gxtimer.h"

class gxRuntime{
public:
	gxAudio *audio;
	gxInput *input;
	gxGraphics *graphics;
	gxFileSystem *fileSystem;

	// One runtime per process, created by bbRun (entry.cpp) before bbruntime_run.
	static gxRuntime *openRuntime( const std::string &cmd_line );
	static void closeRuntime( gxRuntime *runtime );

	/***** GX INTERFACE *****/
	enum{
		GFXMODECAPS_3D=1
	};

	// Pumps window events (PollInputEvents), updates the input devices, calls audio->update() when audio
	// is open and runs the automation script (BB_AUTOMATION). Returns false when the window was closed /
	// the program should end; the core then unwinds with RTEX( 0 ).
	// Called by the core after every Flip, VWait, WaitTimer, Graphics and before the program starts; each
	// such call is one "frame" to the automation script.
	bool idle();
	// Sleeps ms milliseconds while pumping like idle() (not counted as frames); false means quit.
	// In deterministic mode it advances the virtual clock by ms and pumps once.
	bool delay( int ms );

	// Used by gxInput::moveMouse: warps the real cursor to x,y (back buffer coordinates). Does nothing in
	// automation mode, where only the virtual cursor (the mouse device's axis_states) moves.
	void moveMouse( int x,int y );

	// BB_DETERMINISTIC=1, for scripted runs (BB_AUTOMATION) that must give the same frames, sound and files every
	// time, on any machine state:
	//  - getMilliSecs is a virtual clock: it starts at DET_START and advances 1000/DET_HZ ms per presented frame
	//    (exactly, without drift) and by ms per delay(), which does not sleep; timers follow it.
	//  - the audio is mixed on the main thread, 1/DET_HZ s of it per presented frame (gxAudio::mixFrame);
	//  - vsync is off, CurrentDate/CurrentTime, the memory status, the desktop size and the driver name are fixed.
	enum{ DET_HZ=60,DET_START=10000000 };
	static bool deterministic();
	// Called by gxGraphics::flip with the finished frame still in the back buffer, just before it is presented:
	// mixes the frame's sound and advances the clock (deterministic mode), and writes the trace (gxtrace.h).
	void presented();

	bool execute( const std::string &cmd );
	void setTitle( const std::string &title,const std::string &close );
	int  getMilliSecs();
	void setPointerVisible( bool vis );

	std::string commandLine();

	std::string systemProperty( const std::string &t );

	// debugError: a runtime error is being raised (RuntimeError, bbFatal, failed debug check);
	// debugInfo: a message for the user; debugLog: DebugLog output. All three go to stdout.
	void debugStop();
	void debugInfo( const char *t );
	void debugError( const char *t );
	void debugLog( const char *t );

	int numGraphicsDrivers();
	void graphicsDriverInfo( int driver,std::string *name,int *caps );

	int numGraphicsModes( int driver );
	void graphicsModeInfo( int driver,int mode,int *w,int *h,int *d,int *caps );

	void windowedModeInfo( int *caps );

	gxAudio *openAudio( int flags );
	void closeAudio( gxAudio *audio );

	gxInput *openInput( int flags );
	void closeInput( gxInput *input );

	// openGraphics creates the single raylib window on first use; later calls resize/reconfigure
	// that same window and GL context. It constructs the gxGraphics; closeGraphics deletes it.
	// The window's framebuffer (GetRenderWidth/Height) is w x h except in a scaled window, after the user
	// or the game resized the window, or when fullscreen had to take the closest display mode.
	// All canvases, fonts, scenes and meshes of a gxGraphics die with it, as in the original.
	// The core calls openGraphics( 400,300,0,0,GRAPHICS_WINDOWED ) at startup (graphics_create) and
	// closeGraphics+openGraphics again for every Graphics/Graphics3D/EndGraphics.
	gxGraphics *openGraphics( int w,int h,int d,int driver,int flags );
	void closeGraphics( gxGraphics *graphics );
	bool graphicsLost();

	gxFileSystem *openFileSystem( int flags );
	void closeFileSystem( gxFileSystem *filesys );

	gxTimer *createTimer( int hertz );
	void freeTimer( gxTimer *timer );

	void enableDirectInput( bool use );
	int  directInputEnabled();

private:
	gxRuntime( const std::string &cmd_line );
	~gxRuntime();

	std::string cmd_line;
};

#endif
