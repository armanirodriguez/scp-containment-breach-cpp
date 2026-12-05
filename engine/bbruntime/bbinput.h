
#ifndef BBINPUT_H
#define BBINPUT_H

#include <vector>

#include "bbsys.h"
#include "../gx/gxinput.h"

extern gxInput *gx_input;
extern gxDevice *gx_mouse;
extern gxDevice *gx_keyboard;

//keyboard
int   bbKeyDown( int n );
int   bbKeyHit( int n );
int   bbGetKey();
int   bbWaitKey();
void  bbFlushKeys();

//mouse
int   bbMouseDown( int n );
int   bbMouseHit( int n );
int   bbGetMouse();
int   bbWaitMouse();
int   bbMouseX();
int   bbMouseY();
int   bbMouseXSpeed();
int   bbMouseYSpeed();
void  bbMoveMouse( int x,int y );
void  bbFlushMouse();

#endif