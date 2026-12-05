#ifndef GXINPUT_H
#define GXINPUT_H

#include "gxdevice.h"

class gxRuntime;

// Created and destroyed only by gxRuntime::openInput/closeInput.
// Keyboard keys are DirectInput scancodes (1..255); mouse buttons are keys 1..3 of the mouse device;
// mouse axis_states[0],[1] are the cursor position in back buffer pixels, [2] the wheel (120 per notch).
// gxRuntime::idle feeds both devices (downEvent/upEvent/setDownState, axis_states).
class gxInput{
public:
	gxRuntime *runtime;

	gxInput( gxRuntime *runtime );
	~gxInput();

	/***** GX INTERFACE *****/
	enum{
		ASC_HOME=1,ASC_END=2,ASC_INSERT=3,ASC_DELETE=4,
		ASC_PAGEUP=5,ASC_PAGEDOWN=6,
		ASC_UP=28,ASC_DOWN=29,ASC_RIGHT=30,ASC_LEFT=31
	};

	// Warps the cursor (back buffer coordinates). In automation mode only the virtual cursor moves.
	void moveMouse( int x,int y );

	gxDevice *getMouse()const;
	gxDevice *getKeyboard()const;
	// Scancode -> character for GetKey/Input, honouring the current shift state; 0 if none.
	int toAscii( int key )const;

private:
	gxDevice *mouse,*keyboard;
};

#endif
