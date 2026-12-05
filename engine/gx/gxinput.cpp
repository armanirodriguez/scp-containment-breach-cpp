// Input devices. gxRuntime feeds them (window events or the automation script); this file only holds the
// devices and the scancode -> character translation, which is the original's (Blitz3D gxinput.cpp, zlib licence).
#include "gxinput.h"
#include "gxruntime.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

//DirectInput scancodes
enum{
	DIK_LCONTROL=0x1D,DIK_LSHIFT=0x2A,DIK_RSHIFT=0x36,DIK_LMENU=0x38,DIK_RCONTROL=0x9D,DIK_RMENU=0xB8,
	DIK_HOME=0xC7,DIK_UP=0xC8,DIK_PGUP=0xC9,DIK_LEFT=0xCB,DIK_RIGHT=0xCD,DIK_END=0xCF,DIK_DOWN=0xD0,
	DIK_PGDN=0xD1,DIK_INSERT=0xD2,DIK_DELETE=0xD3
};

gxInput::gxInput( gxRuntime *rt ):runtime(rt),mouse(new gxDevice()),keyboard(new gxDevice()){
}

gxInput::~gxInput(){
	delete mouse;
	delete keyboard;
}

void gxInput::moveMouse( int x,int y ){
	mouse->axis_states[0]=x;
	mouse->axis_states[1]=y;
	runtime->moveMouse( x,y );
}

gxDevice *gxInput::getMouse()const{
	return mouse;
}

gxDevice *gxInput::getKeyboard()const{
	return keyboard;
}

int gxInput::toAscii( int scan )const{
	if( scan&0x100 ) return scan&0xff;	//gxDevice::charEvent
	switch( scan ){
	case DIK_INSERT:return ASC_INSERT;
	case DIK_DELETE:return ASC_DELETE;
	case DIK_HOME:return ASC_HOME;
	case DIK_END:return ASC_END;
	case DIK_PGUP:return ASC_PAGEUP;
	case DIK_PGDN:return ASC_PAGEDOWN;
	case DIK_UP:return ASC_UP;
	case DIK_DOWN:return ASC_DOWN;
	case DIK_LEFT:return ASC_LEFT;
	case DIK_RIGHT:return ASC_RIGHT;
	}
	scan&=0x7f;
	int virt=MapVirtualKeyA( scan,1 );
	if( !virt ) return 0;

	static unsigned char mat[256];
	mat[VK_LSHIFT]=keyboard->keyDown( DIK_LSHIFT ) ? 0x80 : 0;
	mat[VK_RSHIFT]=keyboard->keyDown( DIK_RSHIFT ) ? 0x80 : 0;
	mat[VK_SHIFT]=mat[VK_LSHIFT]|mat[VK_RSHIFT];
	mat[VK_LCONTROL]=keyboard->keyDown( DIK_LCONTROL ) ? 0x80 : 0;
	mat[VK_RCONTROL]=keyboard->keyDown( DIK_RCONTROL ) ? 0x80 : 0;
	mat[VK_CONTROL]=mat[VK_LCONTROL]|mat[VK_RCONTROL];
	mat[VK_LMENU]=keyboard->keyDown( DIK_LMENU ) ? 0x80 : 0;
	mat[VK_RMENU]=keyboard->keyDown( DIK_RMENU ) ? 0x80 : 0;
	mat[VK_MENU]=mat[VK_LMENU]|mat[VK_RMENU];

	WORD ch;
	if( ToAscii( virt,scan,mat,&ch,0 )!=1 ) return 0;
	return ch & 255;
}
