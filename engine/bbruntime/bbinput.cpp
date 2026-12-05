
#include "std.h"
#include "bbsys.h"

gxInput *gx_input;
gxDevice *gx_mouse;
gxDevice *gx_keyboard;

static int mouse_x,mouse_y,mouse_z;

bool input_create(){
	if( gx_input=gx_runtime->openInput( 0 ) ){
		if( gx_keyboard=gx_input->getKeyboard() ){
			if( gx_mouse=gx_input->getMouse() ){
				mouse_x=mouse_y=mouse_z=0;
				return true;
			}
		}
		gx_runtime->closeInput( gx_input );
		gx_input=0;
	}
	return false;
}

bool input_destroy(){
	gx_runtime->closeInput( gx_input );
	gx_input=0;
	return true;
}

int bbKeyDown( int n ){
	return gx_keyboard->keyDown( n );
}

int bbKeyHit( int n ){
	return gx_keyboard->keyHit( n );
}

int bbGetKey(){
	return gx_input->toAscii( gx_keyboard->getKey() );
}

int bbWaitKey(){
	for(;;){
		if( !gx_runtime->idle() ) RTEX( 0 );
		if( int key=gx_keyboard->getKey( ) ){
			if( key=gx_input->toAscii( key ) ) return key;
		}
		gx_runtime->delay( 20 );
	}
}

void bbFlushKeys(){
	gx_keyboard->flush();
}

int bbMouseDown( int n ){
	return gx_mouse->keyDown( n );
}

int bbMouseHit( int n ){
	return gx_mouse->keyHit( n );
}

int bbGetMouse(){
	return gx_mouse->getKey();
}

int bbWaitMouse(){
	for(;;){
		if( !gx_runtime->idle() ) RTEX( 0 );
		if( int key=gx_mouse->getKey() ) return key;
		gx_runtime->delay( 20 );
	}
}

int bbMouseWait(){
	return bbWaitMouse();
}

int bbMouseX(){
	return gx_mouse->getAxisState( 0 );
}

int bbMouseY(){
	return gx_mouse->getAxisState( 1 );
}

int bbMouseZ(){
	return gx_mouse->getAxisState( 2 )/120;
}

int bbMouseXSpeed(){
	int dx=bbMouseX()-mouse_x;
	mouse_x+=dx;
	return dx;
}

int bbMouseYSpeed(){
	int dy=bbMouseY()-mouse_y;
	mouse_y+=dy;
	return dy;
}

int bbMouseZSpeed(){
	int dz=bbMouseZ()-mouse_z;
	mouse_z+=dz;
	return dz;
}

void bbFlushMouse(){
	gx_mouse->flush();
}

void bbMoveMouse( int x,int y ){
	gx_input->moveMouse( mouse_x=x,mouse_y=y );
}

void  bbEnableDirectInput( int enable ){
	gx_runtime->enableDirectInput( !!enable );
}

int  bbDirectInputEnabled(){
	return gx_runtime->directInputEnabled();
}

#include "../api/bbcall.h"
#include "../api/glue/bbinput.inc"
