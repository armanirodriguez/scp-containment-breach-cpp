// Platform backend test: timers, system properties, graphics modes, the mod overlay for directory listings and,
// through an automation script it writes for itself, keyboard, text, mouse, screenshot and quit.
// Run from the repo root:
//   platform_test.exe          self-test; prints "platform_test: PASS" and exits 0
//   platform_test.exe fatal    a runtime error: prints "Runtime error: platform_test fatal", exits 1
//   platform_test.exe crash    a null write: prints "Runtime error: Memory access violation", exits 1
// With BB_AUTOMATION already set it runs that script instead and only logs the input it receives (until Escape).
#include "bbapi.h"
#include "bbrun.h"

#include <filesystem>
#include <fstream>
#include <io.h>
#include <vector>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" __declspec(dllimport) int __stdcall PostMessageA( void *hwnd,unsigned msg,uintptr_t wparam,intptr_t lparam );

#define CHECK( x ) do{ if( !(x) ) bbFatal( std::string( "platform_test FAILED: " )+#x ); }while(0)

namespace fs=std::filesystem;

static const char *shot="build/platform_test.png";
static const std::string typed="The quick brown fox jumps over the lazy dog 0123456789";	//longer than the 32 entry key queue

static const std::string script=
	"# written by platform_test\n"
	"frames 60\n"				//past the start-up frames, into the event loop
	"log script start\n"
	"key 57 tap\n"				//space
	"key 28 down\n"				//enter, held for two frames
	"frames 2\n"
	"key 28 up\n"
	"key 200 tap\n"				//cursor up
	"key 211 tap\n"				//delete
	"key 42 down\n"				//shift changes what GetKey makes of key 30
	"key 30 tap\n"
	"key 42 up\n"
	"key 30 tap\n"
	"text "+typed+"\n"
	"mousemove 100 50\n"
	"mouse 1 click\n"
	"mouse 2 down\n"
	"mousemove 300 200\n"
	"frames 1\n"
	"mouse 2 up\n"
	"mouse 3 click\n"
	"texts\n"					//prints the Text of exactly one frame
	"wheel -2\n"
	"wait 50\n"
	"key 1 tap\n"				//escape ends the event loop
	"shot "+shot+"\n"
	"bogus command\n"
	"quit\n";

// What that script must produce, frame by frame.
static const char *expected=
	"hit 57|down 57|"
	"hit 28|down 28|up 57|"
	"up 28|hit 200|down 200|"
	"up 200|hit 211|down 211|"
	"hit 30|down 30|hit 42|down 42|up 211|"
	"hit 30|up 42|"				//released and pressed again between two frames: a hit, still down
	"up 30|"
	"mouse 100,50|speed -300,-250|mhit 1|mdown 1|"
	"mouse 300,200|speed 200,150|mup 1|mhit 2|mdown 2|"
	"mup 2|mhit 3|mdown 3|"
	"mup 3|"
	"wheel -2|"
	"hit 1|down 1|";

static bool self_test,verified;
static std::string events;
static std::vector<int> chars;

static void ev( const std::string &t ){
	events+=t+"|";
	DebugLog( t );
}

// Logs every change of the input devices since the last call; true once Escape was hit.
static bool pollInput(){
	static bool key_down[256],mouse_down[4];
	static int mx=400,my=300;
	bool esc=false;

	for( int k=1;k<256;++k ){
		if( KeyHit( k ) ){
			ev( "hit "+std::to_string( k ) );
			if( k==1 ) esc=true;
		}
		if( !!KeyDown( k )!=key_down[k] ) ev( ((key_down[k]=!key_down[k]) ? "down " : "up ")+std::to_string( k ) );
	}
	for( int k=0;k<40;++k ){	//GetKey answers 0 for a key without a character too, so the queue is read to its full length
		if( int c=GetKey() ){
			chars.push_back( c );
			DebugLog( "char "+std::to_string( c ) );
		}
	}
	if( MouseX()!=mx || MouseY()!=my ){
		mx=MouseX();my=MouseY();
		ev( "mouse "+std::to_string( mx )+","+std::to_string( my ) );
		int dx=MouseXSpeed(),dy=MouseYSpeed();
		ev( "speed "+std::to_string( dx )+","+std::to_string( dy ) );
	}
	for( int b=1;b<=3;++b ){
		if( MouseHit( b ) ) ev( "mhit "+std::to_string( b ) );
		if( !!MouseDown( b )!=mouse_down[b] ) ev( ((mouse_down[b]=!mouse_down[b]) ? "mdown " : "mup ")+std::to_string( b ) );
	}
	if( int dz=MouseZSpeed() ) ev( "wheel "+std::to_string( dz ) );
	return esc;
}

static void program(){
	if( CommandLine()=="fatal" ) bbFatal( "platform_test fatal" );
	if( CommandLine()=="crash" ) *(volatile int*)0=1;

	//time
	int t0=MilliSecs();
	Delay( 100 );
	int dt=MilliSecs()-t0;
	DebugLog( "Delay(100) took "+std::to_string( dt )+"ms" );
	CHECK( dt>=100 && dt<400 );

	int timer=CreateTimer( 50 ),ticks=0;
	t0=MilliSecs();
	for( int k=0;k<10;++k ) ticks+=WaitTimer( timer );
	dt=MilliSecs()-t0;
	FreeTimer( timer );
	DebugLog( "10 waits on a 50Hz timer took "+std::to_string( dt )+"ms, "+std::to_string( ticks )+" ticks" );
	CHECK( ticks>=10 && dt>=180 && dt<600 );

	//system
	std::string dir=SystemProperty( "AppDir" ),hwnd=SystemProperty( "AppHWND" );
	DebugLog( "appdir "+dir+" apphwnd "+hwnd+" tempdir "+SystemProperty( "tempdir" ) );
	CHECK( dir.size() && dir.back()=='\\' && FileType( dir )==2 );
	CHECK( atoi( hwnd.c_str() )!=0 );		//the start-up window exists before the first Graphics
	CHECK( FileType( SystemProperty( "TEMPDIR" ) )==2 );
	CHECK( SystemProperty( "no such property" )=="" );
	AppTitle( "platform_test" );

	//graphics modes
	CHECK( CountGfxDrivers()==1 && GfxDriverName( 1 ).size() );
	CHECK( Windowed3D() );
	int modes=CountGfxModes3D();
	std::string list;
	for( int k=1;k<=modes;++k ) list+=" "+std::to_string( GfxModeWidth( k ) )+"x"+std::to_string( GfxModeHeight( k ) );
	DebugLog( "driver "+GfxDriverName( 1 )+", modes"+list );
	CHECK( modes>0 && GfxModeDepth( 1 )==32 && GfxMode3DExists( 640,480,32 ) );

	//a mod adds files to a directory listing
	fs::create_directories( "build/platform_test_dir" );
	fs::create_directories( "mods/!platform_test/build/platform_test_dir" );
	std::ofstream( "build/platform_test_dir/base.txt" )<<"base";
	std::ofstream( "mods/!platform_test/build/platform_test_dir/base.txt" )<<"overridden";
	std::ofstream( "mods/!platform_test/build/platform_test_dir/added.txt" )<<"added";
	list="";
	int d=ReadDir( "build\\platform_test_dir\\" );
	bool listed=d!=0;
	for( std::string f;listed && (f=NextFile( d )).size(); ) list+=f+"|";
	if( listed ) CloseDir( d );
	bool missing=!ReadDir( "build\\no such dir" );
	std::error_code ec;
	fs::remove_all( "build/platform_test_dir",ec );
	fs::remove_all( "mods/!platform_test",ec );
	fs::remove( "mods",ec );	//only if this test created it: remove() refuses a directory with content
	DebugLog( "listing "+list );
	CHECK( listed && missing && list==".|..|base.txt|added.txt|" );

	//window
	Graphics3D( 800,600,0,2 );
	CHECK( GraphicsWidth()==800 && GraphicsHeight()==600 );
	CHECK( SystemProperty( "apphwnd" )==hwnd );		//one window for the whole run
	SetBuffer( BackBuffer() );

	//Alt+F4 must not end the program: the original kept key messages from Windows, which turns this one into a
	//close request. The messages are posted to this window only; the real keyboard is not involved.
	void *win=(void*)(intptr_t)atoi( hwnd.c_str() );
	PostMessageA( win,0x104,0x12,0x20380001 );	//WM_SYSKEYDOWN VK_MENU
	PostMessageA( win,0x104,0x73,0x203E0001 );	//WM_SYSKEYDOWN VK_F4 with Alt held
	PostMessageA( win,0x112,0xF060,0 );	//WM_SYSCOMMAND SC_CLOSE: what Windows makes of that, but only for an active window
	for( int k=0;k<3;++k ) Flip();	//without the guard in the runtime the program ends here, and the test fails
	PostMessageA( win,0x105,0x73,0xE03E0001 );	//WM_SYSKEYUP VK_F4
	PostMessageA( win,0x101,0x12,0xC0380001 );	//WM_KEYUP VK_MENU
	Flip();

	MoveMouse( 400,300 );
	CHECK( MouseX()==400 && MouseY()==300 );
	MouseXSpeed();MouseYSpeed();
	FlushKeys();FlushMouse();

	//input, as the script injects it
	for(;;){
		ClsColor( 40,80,160 );Cls();
		Color( 255,255,0 );Rect( 100,100,200,150 );
		Text( 10,20,"platform_test" );
		if( pollInput() ) break;
		Flip();
	}

	if( self_test ){
		CHECK( events==expected );
		//GetKey: space, enter, cursor up, delete, then key 30 with and without shift, the text, escape
		CHECK( chars.size()==7+typed.size() );
		CHECK( chars[0]==32 && chars[1]==13 && chars[2]==28 && chars[3]==4 );
		CHECK( chars[4] && chars[5] && chars[4]!=chars[5] );
		for( size_t k=0;k<typed.size();++k ) CHECK( chars[6+k]==(unsigned char)typed[k] );
		CHECK( chars.back()==27 );
		verified=true;
		DebugLog( "input verified" );
		for( int k=0;k<600;++k ) Flip();	//the script takes its screenshot and quits
		bbFatal( "platform_test FAILED: the script's quit did not end the program" );
	}
}

static bool isPng( const char *file,int w,int h ){
	unsigned char b[24]={};
	std::ifstream( file,std::ios::binary ).read( (char*)b,sizeof(b) );
	return !memcmp( b,"\x89PNG\r\n\x1a\n",8 ) && ((b[16]<<24)|(b[17]<<16)|(b[18]<<8)|b[19])==w && ((b[20]<<24)|(b[21]<<16)|(b[22]<<8)|b[23])==h;
}

int main( int argc,char **argv ){
	self_test=!getenv( "BB_AUTOMATION" );
	if( self_test ){
		std::ofstream( "build/platform_test.script" )<<script;
		_putenv( "BB_AUTOMATION=build/platform_test.script" );
		remove( shot );
	}
	int out=-1;
	if( self_test && argc==1 ){	//stdout passes through a file, to check what the script's "texts" printed
		fflush( stdout );out=_dup( 1 );
		freopen( "build/platform_test.out","w",stdout );
	}
	int rc=bbRun( argc,argv,program );
	if( !self_test || argc>1 ) return rc;

	fflush( stdout );_dup2( out,1 );
	std::ifstream in( "build/platform_test.out" );
	std::string log( (std::istreambuf_iterator<char>( in )),{} ),line="text 10,20: platform_test\n";
	fputs( log.c_str(),stdout );
	size_t at=log.find( line );
	bool texts=at!=std::string::npos && log.find( line,at+1 )==std::string::npos;
	if( !texts ) printf( "platform_test: \"texts\" did not print the Text of exactly one frame\n" );

	bool ok=rc==0 && verified && texts && isPng( shot,800,600 );
	if( !isPng( shot,800,600 ) ) printf( "platform_test: %s is not an 800x600 png\n",shot );
	printf( ok ? "platform_test: PASS\n" : "platform_test: FAIL\n" );
	return ok ? 0 : 1;
}
