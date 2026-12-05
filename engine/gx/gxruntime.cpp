// Platform runtime on raylib 5.5 (rcore): the one window and GL context of the process, the event pump that
// feeds the input devices, system services and the BB_AUTOMATION script.
// Behaviour follows the Blitz3D gxruntime.cpp (zlib licence, see ../LICENSE-blitz3d.txt).
#include "gxruntime.h"
#include "gxtrace.h"

#include <raylib.h>
#include <rlgl.h>

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <thread>
#include <ctype.h>
#include <io.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// windows.h and raylib.h cannot share a file (CloseWindow, ShowCursor, Rectangle...), so the few Win32 and
// GL 1.0 entry points raylib does not wrap are declared by hand, the way raylib's rcore.c declares its own.
extern "C"{
__declspec(dllimport) int __stdcall MessageBoxA( void *hwnd,const char *text,const char *caption,unsigned type );
__declspec(dllimport) void *__stdcall ShellExecuteA( void *hwnd,const char *op,const char *file,const char *params,const char *dir,int show );
__declspec(dllimport) const unsigned char *__stdcall glGetString( unsigned name );
__declspec(dllimport) void __stdcall glGetIntegerv( unsigned name,int *params );
__declspec(dllimport) void __stdcall glReadBuffer( unsigned mode );

// raylib's polled input keeps one state per button and one wheel step per poll, so a click or wheel notch
// that begins and ends between two Flips (a touchpad tap, any click during a slow frame) is lost. The devices
// are therefore fed from the callbacks of the GLFW that rcore is built on; each one chains to raylib's own.
struct GLFWwindow;
typedef void (*GLFWkeyfun)( GLFWwindow*,int key,int scancode,int action,int mods );
typedef void (*GLFWmousebuttonfun)( GLFWwindow*,int button,int action,int mods );
typedef void (*GLFWscrollfun)( GLFWwindow*,double x,double y );
GLFWwindow *glfwGetCurrentContext( void );
GLFWkeyfun glfwSetKeyCallback( GLFWwindow*,GLFWkeyfun );
GLFWmousebuttonfun glfwSetMouseButtonCallback( GLFWwindow*,GLFWmousebuttonfun );
GLFWscrollfun glfwSetScrollCallback( GLFWwindow*,GLFWscrollfun );
}

enum{
	GL_FRONT=0x0404,GL_BACK=0x0405,GL_RENDERER=0x1F01,GL_READ_FRAMEBUFFER_BINDING=0x8CAA,
	MB_OKCANCEL=1,MB_ICONWARNING=0x30,MB_SETFOREGROUND=0x10000,MB_TOPMOST=0x40000,IDOK=1,SW_SHOW=5
};

static gxRuntime *runtime;
static std::string app_title,app_close;
static bool run_flag,pointer_visible;
static std::string driver_name="OpenGL";
static std::vector<std::pair<int,int>> gfx_modes;
static Vector2 mouse_pos;	//window position the mouse axes were last taken from

// BB_DETERMINISTIC (see gxruntime.h). The virtual clock counts 1/(1000*DET_HZ) s: a frame is 1000 of them and a
// millisecond DET_HZ, so neither ever rounds.
static bool det;
static long long vclock;

// BB_AUTOMATION: a script drives the program instead of the user (see automate).
static struct{
	bool on;
	std::ifstream script;
	int frames;					//idle() calls by the program so far: one per Flip
	int resume_frame,resume_time;	//the script continues at this frame / time
	bool waiting,typing;
	int text_frame;				//frame of the last progress of a "text" command
	std::string text;			//its characters not queued yet
	gxDevice *held;int held_key;	//key or button a tap/click releases one frame later
}automation;

static void say( const std::string &t ){
	printf( "%s\n",t.c_str() );fflush( stdout );
}

// A message box would block an automated run, or one whose output is captured, forever.
static bool interactive(){
	int fd=_fileno( stdout );
	return !automation.on && (fd<0 || _isatty( fd ));
}

///////////
// INPUT //
///////////
// raylib (GLFW) key -> DirectInput scancode, as the original's WM_KEYDOWN path produced them: the low 7
// bits of the hardware scancode plus 0x80 for extended keys. That path swaps Pause and Num Lock
// relative to the DIK_ names; kept, since it is what Blitz programs actually saw.
static const struct{ short key;unsigned char dik; } key_map[]={
	{KEY_ESCAPE,1},{KEY_ONE,2},{KEY_TWO,3},{KEY_THREE,4},{KEY_FOUR,5},{KEY_FIVE,6},{KEY_SIX,7},{KEY_SEVEN,8},
	{KEY_EIGHT,9},{KEY_NINE,10},{KEY_ZERO,11},{KEY_MINUS,12},{KEY_EQUAL,13},{KEY_BACKSPACE,14},
	{KEY_TAB,15},{KEY_Q,16},{KEY_W,17},{KEY_E,18},{KEY_R,19},{KEY_T,20},{KEY_Y,21},{KEY_U,22},{KEY_I,23},
	{KEY_O,24},{KEY_P,25},{KEY_LEFT_BRACKET,26},{KEY_RIGHT_BRACKET,27},{KEY_ENTER,28},
	{KEY_LEFT_CONTROL,29},{KEY_A,30},{KEY_S,31},{KEY_D,32},{KEY_F,33},{KEY_G,34},{KEY_H,35},{KEY_J,36},
	{KEY_K,37},{KEY_L,38},{KEY_SEMICOLON,39},{KEY_APOSTROPHE,40},{KEY_GRAVE,41},
	{KEY_LEFT_SHIFT,42},{KEY_BACKSLASH,43},{KEY_Z,44},{KEY_X,45},{KEY_C,46},{KEY_V,47},{KEY_B,48},{KEY_N,49},
	{KEY_M,50},{KEY_COMMA,51},{KEY_PERIOD,52},{KEY_SLASH,53},{KEY_RIGHT_SHIFT,54},
	{KEY_KP_MULTIPLY,55},{KEY_LEFT_ALT,56},{KEY_SPACE,57},{KEY_CAPS_LOCK,58},
	{KEY_F1,59},{KEY_F2,60},{KEY_F3,61},{KEY_F4,62},{KEY_F5,63},{KEY_F6,64},{KEY_F7,65},{KEY_F8,66},
	{KEY_F9,67},{KEY_F10,68},{KEY_PAUSE,69},{KEY_SCROLL_LOCK,70},
	{KEY_KP_7,71},{KEY_KP_8,72},{KEY_KP_9,73},{KEY_KP_SUBTRACT,74},{KEY_KP_4,75},{KEY_KP_5,76},{KEY_KP_6,77},
	{KEY_KP_ADD,78},{KEY_KP_1,79},{KEY_KP_2,80},{KEY_KP_3,81},{KEY_KP_0,82},{KEY_KP_DECIMAL,83},
	{162,86},	//GLFW_KEY_WORLD_2: the extra key next to left shift on ISO keyboards
	{KEY_F11,87},{KEY_F12,88},{KEY_KP_EQUAL,89},
	{KEY_KP_ENTER,156},{KEY_RIGHT_CONTROL,157},{KEY_KP_DIVIDE,181},{KEY_PRINT_SCREEN,183},{KEY_RIGHT_ALT,184},
	{KEY_NUM_LOCK,197},{KEY_HOME,199},{KEY_UP,200},{KEY_PAGE_UP,201},{KEY_LEFT,203},{KEY_RIGHT,205},
	{KEY_END,207},{KEY_DOWN,208},{KEY_PAGE_DOWN,209},{KEY_INSERT,210},{KEY_DELETE,211},
	{KEY_LEFT_SUPER,219},{KEY_RIGHT_SUPER,220},{KEY_KB_MENU,221}
};

static GLFWkeyfun rl_key;
static GLFWmousebuttonfun rl_button;
static GLFWscrollfun rl_scroll;

static void onKey( GLFWwindow *w,int key,int scancode,int action,int mods ){
	rl_key( w,key,scancode,action,mods );
	if( !runtime->input || action>1 ) return;	//2 is auto repeat, which the original ignored too
	for( const auto &m:key_map ){
		if( m.key!=key ) continue;
		if( action ) runtime->input->getKeyboard()->downEvent( m.dik );
		else runtime->input->getKeyboard()->upEvent( m.dik );
		return;
	}
}

static void onButton( GLFWwindow *w,int button,int action,int mods ){
	rl_button( w,button,action,mods );
	if( !runtime->input || button>2 ) return;	//GLFW left,right,middle = Blitz 1,2,3
	if( action ) runtime->input->getMouse()->downEvent( button+1 );
	else runtime->input->getMouse()->upEvent( button+1 );
}

static void onScroll( GLFWwindow *w,double x,double y ){
	rl_scroll( w,x,y );
	if( runtime->input ) runtime->input->getMouse()->axis_states[2]+=(float)(y*120);
}

// The mouse is reported in back buffer coordinates whatever the size of the window showing it.
static void readMouse( gxRuntime *rt ){
	Vector2 p=GetMousePosition();
	if( p.x==mouse_pos.x && p.y==mouse_pos.y ) return;	//so that the echo of MoveMouse cannot round the cursor off its target
	mouse_pos=p;
	int w=rt->graphics->getWidth(),h=rt->graphics->getHeight();
	gxDevice *m=rt->input->getMouse();
	m->axis_states[0]=std::clamp( (int)p.x*w/std::max( GetRenderWidth(),1 ),0,w-1 );
	m->axis_states[1]=std::clamp( (int)p.y*h/std::max( GetRenderHeight(),1 ),0,h-1 );
}

void gxRuntime::moveMouse( int x,int y ){
	if( automation.on || !graphics || !IsWindowReady() ) return;
	SetMousePosition( x*GetRenderWidth()/graphics->getWidth(),y*GetRenderHeight()/graphics->getHeight() );
	mouse_pos=GetMousePosition();
}

////////////////
// AUTOMATION //
////////////////
// The frame the last Flip presented is in the front buffer; the back buffer is undefined after a swap.
// ponytail: relies on the driver keeping the front buffer readable (true under DWM); if a setup returns
// black, capture inside gxGraphics::flip before SwapScreenBuffer instead.
static void screenshot( const std::string &file ){
	if( !IsWindowReady() ) return;
	int w=GetRenderWidth(),h=GetRenderHeight(),fbo=0;
	glGetIntegerv( GL_READ_FRAMEBUFFER_BINDING,&fbo );
	rlBindFramebuffer( RL_READ_FRAMEBUFFER,0 );
	glReadBuffer( GL_FRONT );
	Image image={ rlReadScreenPixels( w,h ),w,h,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
	glReadBuffer( GL_BACK );
	rlBindFramebuffer( RL_READ_FRAMEBUFFER,fbo );

	std::error_code ec;
	std::filesystem::create_directories( std::filesystem::path( file ).parent_path(),ec );
	if( !ExportImage( image,file.c_str() ) ) say( "automation: cannot write "+file );
	UnloadImage( image );
}

// Runs script commands until one has to wait. frame: the program just finished a frame (Flip).
// One command per line, '#' starts a comment line, the end of the script quits:
//   wait <ms>                      frames <n>                    quit
//   key <scancode> down|up|tap     mouse <1-3> down|up|click     mousemove <x> <y>   (back buffer coordinates)
//   text <chars>                   read by the program through GetKey; waits until it has read them
//   shot <file.png>                the frame on screen           log <msg>   (stdout and the BB_TRACE file)
//   texts                          prints every Text the program draws in the next frame: "text x,y: string"
//   wheel <notches>                mouse wheel, positive away from the user
static void automate( gxRuntime *rt,bool frame ){
	auto &a=automation;
	if( frame ) ++a.frames;
	if( !rt->input ) return;
	gxDevice *kb=rt->input->getKeyboard(),*mouse=rt->input->getMouse();

	while( run_flag ){
		if( a.frames<a.resume_frame || (a.waiting && rt->getMilliSecs()-a.resume_time<0) ) return;
		a.waiting=false;
		gxCanvas::log_text=false;
		if( a.held ){ a.held->upEvent( a.held_key );a.held=0; }
		if( a.typing ){
			//feed the key queue as the program empties it, then wait until it has read everything
			while( a.text.size() && kb->charEvent( (unsigned char)a.text[0] ) ){
				a.text.erase( 0,1 );
				a.text_frame=a.frames;
			}
			if( a.frames-a.text_frame>300 ){	//do not hang the script on a program that is not reading keys
				say( "automation: text was not read (the program is not calling GetKey)" );
				a.text.clear();
			}else if( a.text.size() || !kb->queueEmpty() ) return;
			a.typing=false;
		}

		std::string line,cmd,arg;
		if( !std::getline( a.script,line ) ){ run_flag=false;return; }	//the end of the script quits too
		std::istringstream in( line );
		in>>cmd;
		std::getline( in>>std::ws,arg );
		while( arg.size() && isspace( (unsigned char)arg.back() ) ) arg.pop_back();
		int n=atoi( arg.c_str() );

		if( cmd.empty() || cmd[0]=='#' ){
		}else if( cmd=="wait" ){
			a.waiting=true;
			a.resume_time=rt->getMilliSecs()+n;
		}else if( cmd=="frames" ){
			a.resume_frame=a.frames+n;
		}else if( cmd=="shot" ){
			screenshot( arg );
		}else if( cmd=="log" ){
			say( arg );
			gxTrace::note( arg );
		}else if( cmd=="wheel" ){
			mouse->axis_states[2]+=n*120;
		}else if( cmd=="texts" ){
			gxCanvas::log_text=true;
			a.resume_frame=a.frames+1;
		}else if( cmd=="text" ){
			a.text=arg;
			a.typing=true;
			a.text_frame=a.frames;
		}else if( cmd=="mousemove" ){
			int x=0,y=0;
			sscanf( arg.c_str(),"%d %d",&x,&y );
			if( rt->graphics ){
				x=std::clamp( x,0,rt->graphics->getWidth()-1 );
				y=std::clamp( y,0,rt->graphics->getHeight()-1 );
			}
			mouse->axis_states[0]=x;
			mouse->axis_states[1]=y;
		}else if( cmd=="key" || cmd=="mouse" ){
			gxDevice *dev=cmd=="key" ? kb : mouse;
			char how[8]="";
			sscanf( arg.c_str(),"%*d %7s",how );
			std::string t=how;
			if( n<1 || n>(dev==kb ? 255 : 3) || (t!="down" && t!="up" && t!="tap" && t!="click") ){
				say( "automation: bad command: "+line );
			}else if( t=="up" ){
				dev->upEvent( n );
			}else{
				dev->downEvent( n );
				if( t!="down" ){	//held for one whole frame, so that the program sees it down as well as hit
					a.held=dev;
					a.held_key=n;
					a.resume_frame=a.frames+(frame ? 1 : 2);
				}
			}
		}else if( cmd=="quit" ){
			run_flag=false;
		}else{
			say( "automation: unknown command: "+line );
		}
	}
}

// One pass of the event loop. frame: called by the program (once per Flip) rather than from inside Delay.
// ponytail: the original also pumped on every KeyDown/MouseX call, so a loop polling input without Flip or
// Delay sees no events here; give the devices an update() that pumps (throttled) if a program needs that.
static bool pump( gxRuntime *rt,bool frame ){
	if( IsWindowReady() ){
		PollInputEvents();
		//Alt+F4 closes nothing: the original kept key messages from Windows, which makes a close request of it
		bool alt_f4=(IsKeyDown( KEY_LEFT_ALT ) || IsKeyDown( KEY_RIGHT_ALT )) && IsKeyDown( KEY_F4 );
		if( WindowShouldClose() && !alt_f4 ){
			if( app_close.empty() || !interactive() || MessageBoxA( GetWindowHandle(),app_close.c_str(),app_title.c_str(),
				MB_OKCANCEL|MB_ICONWARNING|MB_SETFOREGROUND|MB_TOPMOST )==IDOK ) run_flag=false;
		}
		if( !automation.on && rt->input && rt->graphics ) readMouse( rt );
	}
	if( rt->audio ) rt->audio->update();
	if( automation.on ) automate( rt,frame );
	return run_flag;
}

/////////////
// RUNTIME //
/////////////
gxRuntime::gxRuntime( const std::string &cmd ):
audio(0),input(0),graphics(0),fileSystem(0),cmd_line(cmd){
}

gxRuntime::~gxRuntime(){
	closeAudio( audio );
	closeGraphics( graphics );
	closeInput( input );
	closeFileSystem( fileSystem );
	if( IsWindowReady() ) CloseWindow();
}

gxRuntime *gxRuntime::openRuntime( const std::string &cmd_line ){
	if( runtime ) return 0;
	run_flag=pointer_visible=true;
	const char *p=getenv( "BB_AUTOMATION" );
	if( p && *p ){
		automation.on=true;
		automation.script.open( p );
		if( !automation.script ) say( std::string( "automation: cannot open " )+p );
	}
	const char *d=getenv( "BB_DETERMINISTIC" );
	det=d && !strcmp( d,"1" );
	vclock=0;
	gxTrace::open();
	return runtime=new gxRuntime( cmd_line );
}

void gxRuntime::closeRuntime( gxRuntime *r ){
	if( !runtime || runtime!=r ) return;
	delete runtime;
	runtime=0;
	gxTrace::close();
}

bool gxRuntime::deterministic(){
	return det;
}

void gxRuntime::presented(){
	unsigned long long sound=0;
	if( det ){
		if( audio ) sound=audio->mixFrame();
		vclock+=1000;
	}
	gxTrace::frame( sound );
}

bool gxRuntime::idle(){
	return pump( this,true );
}

bool gxRuntime::delay( int ms ){
	if( det ){
		if( ms>0 ) vclock+=(long long)ms*DET_HZ;
		return pump( this,false );
	}
	int t=getMilliSecs()+ms;
	for(;;){
		if( !pump( this,false ) ) return false;
		int d=t-getMilliSecs();	//how long left to wait
		if( d<=0 ) return true;
		if( d>100 ) d=100;
		std::this_thread::sleep_for( std::chrono::milliseconds( d ) );
	}
}

bool gxRuntime::execute( const std::string &cmd_line ){
	if( !cmd_line.size() ) return false;

	//convert cmd_line to cmd and params
	std::string cmd=cmd_line,params;
	while( cmd.size() && cmd[0]==' ' ) cmd=cmd.substr( 1 );
	if( cmd.find( '\"' )==0 ){
		size_t n=cmd.find( '\"',1 );
		if( n!=std::string::npos ){
			params=cmd.substr( n+1 );
			cmd=cmd.substr( 1,n-1 );
		}
	}else{
		size_t n=cmd.find( ' ' );
		if( n!=std::string::npos ){
			params=cmd.substr( n+1 );
			cmd=cmd.substr( 0,n );
		}
	}
	while( params.size() && params[0]==' ' ) params=params.substr( 1 );
	while( params.size() && params[params.size()-1]==' ' ) params=params.substr( 0,params.size()-1 );

	if( automation.on ){	//an automated run opens nothing on the user's desktop
		say( "ExecFile: "+cmd_line );
		return true;
	}
	return (intptr_t)ShellExecuteA( 0,0,cmd.c_str(),params.size() ? params.c_str() : 0,0,SW_SHOW )>32;
}

void gxRuntime::setTitle( const std::string &t,const std::string &e ){
	app_title=t;
	app_close=e;
	if( IsWindowReady() ) SetWindowTitle( app_title.c_str() );	//raylib keeps the pointer: app_title outlives the window
}

// Milliseconds since boot, wrapping like the original's timeGetTime.
int gxRuntime::getMilliSecs(){
	if( det ) return DET_START+(int)(vclock/DET_HZ);
	using namespace std::chrono;
	return (int)duration_cast<milliseconds>( steady_clock::now().time_since_epoch() ).count();
}

// The system pointer as the original had it: never shown in fullscreen (exclusive mode), where a program draws
// its own, and in a window hidden over the window only and not confined.
static void showPointer(){
	if( automation.on || !IsWindowReady() ) return;
	if( pointer_visible && !IsWindowFullscreen() ) ShowCursor();
	else HideCursor();
}

void gxRuntime::setPointerVisible( bool vis ){
	if( pointer_visible==vis ) return;
	pointer_visible=vis;
	showPointer();
}

std::string gxRuntime::commandLine(){
	return cmd_line;
}

static std::string toDir( std::string t ){
	if( t.size() && t[t.size()-1]!='\\' ) t+='\\';
	return t;
}

std::string gxRuntime::systemProperty( const std::string &p ){
	std::string t=p;
	std::transform( t.begin(),t.end(),t.begin(),[]( unsigned char c ){ return (char)tolower( c ); } );
	if( t=="cpu" ){
		return "Intel";
	}else if( t=="appdir" ){
		return toDir( GetApplicationDirectory() );
	}else if( t=="apphwnd" ){
		//a window handle is 32 significant bits, so the int converts back with (HWND)(intptr_t)
		if( IsWindowReady() ) return std::to_string( (int)(intptr_t)GetWindowHandle() );
	}else if( t=="windowsdir" || t=="systemdir" ){
		const char *root=getenv( "SystemRoot" );
		if( root ) return toDir( root )+(t=="systemdir" ? "System32\\" : "");
	}else if( t=="tempdir" ){
		std::error_code ec;
		return toDir( std::filesystem::temp_directory_path( ec ).string() );
	}
	//"os" answers "" as the original does from Windows 8 on; the DirectX object properties are gone
	return "";
}

void gxRuntime::debugStop(){
}

void gxRuntime::debugInfo( const char *t ){
	say( t );
}

void gxRuntime::debugError( const char *t ){
	say( std::string( "Runtime error: " )+t );
	if( interactive() ) MessageBoxA( 0,t,"Error!",MB_TOPMOST|MB_SETFOREGROUND );
}

void gxRuntime::debugLog( const char *t ){
	say( t );
}

//////////////
// GRAPHICS //
//////////////
int gxRuntime::numGraphicsDrivers(){
	return 1;
}

void gxRuntime::graphicsDriverInfo( int driver,std::string *name,int *caps ){
	*name=driver_name;
	*caps=GFXMODECAPS_3D;
}

int gxRuntime::numGraphicsModes( int driver ){
	return gfx_modes.size();
}

void gxRuntime::graphicsModeInfo( int driver,int mode,int *w,int *h,int *d,int *caps ){
	*w=gfx_modes[mode].first;
	*h=gfx_modes[mode].second;
	*d=32;
	*caps=GFXMODECAPS_3D;
}

void gxRuntime::windowedModeInfo( int *caps ){
	*caps=GFXMODECAPS_3D;
}

static bool openWindow( int w,int h ){
	SetTraceLogLevel( LOG_WARNING );
	//ALWAYS_RUN: the game deals with losing focus itself. UNFOCUSED: an automated run leaves the user's focus alone.
	SetConfigFlags( FLAG_MSAA_4X_HINT|FLAG_WINDOW_ALWAYS_RUN|(automation.on ? FLAG_WINDOW_UNFOCUSED : 0) );
	InitWindow( w,h,app_title.c_str() );
	if( !IsWindowReady() ) return false;
	SetExitKey( KEY_NULL );

	if( !automation.on ){	//an automated run ignores the real keyboard and mouse
		GLFWwindow *win=glfwGetCurrentContext();
		rl_key=glfwSetKeyCallback( win,onKey );
		rl_button=glfwSetMouseButtonCallback( win,onButton );
		rl_scroll=glfwSetScrollCallback( win,onScroll );
	}

	const unsigned char *t=glGetString( GL_RENDERER );
	if( t && !det ) driver_name=(const char*)t;

	// raylib does not expose the display's mode list: offer the usual sizes that fit the desktop, and the desktop.
	// No more than the launcher's mode grid has room for. A deterministic run pretends a 1920x1080 desktop.
	static const int sizes[][2]={
		{640,480},{800,600},{1024,768},{1280,720},{1280,800},{1280,960},{1280,1024},{1366,768},{1440,900},
		{1600,900},{1600,1200},{1680,1050},{1920,1080},{1920,1200},{2560,1440},{2560,1600},{3840,2160} };
	int m=GetCurrentMonitor(),dw=det ? 1920 : GetMonitorWidth( m ),dh=det ? 1080 : GetMonitorHeight( m );
	gfx_modes.assign( 1,std::make_pair( dw,dh ) );
	for( const auto &s:sizes ){
		if( s[0]<=dw && s[1]<=dh && (s[0]!=dw || s[1]!=dh) ) gfx_modes.push_back( std::make_pair( s[0],s[1] ) );
	}
	std::sort( gfx_modes.begin(),gfx_modes.end() );
	return true;
}

gxGraphics *gxRuntime::openGraphics( int w,int h,int d,int driver,int flags ){
	if( graphics ) return 0;
	if( !IsWindowReady() && !openWindow( w,h ) ) return 0;

	//an automated run never takes over the display
	bool windowed=(flags & gxGraphics::GRAPHICS_WINDOWED) || automation.on;

	if( IsWindowFullscreen() ) ToggleFullscreen();
	if( flags & gxGraphics::GRAPHICS_SCALED ) SetWindowState( FLAG_WINDOW_RESIZABLE );
	else ClearWindowState( FLAG_WINDOW_RESIZABLE );

	int m=GetCurrentMonitor(),mw=GetMonitorWidth( m ),mh=GetMonitorHeight( m );
	Vector2 mp=GetMonitorPosition( m );
	// Windows shrinks a framed window that is as large as the screen, which would leave less than w x h to
	// draw to: such a window goes borderless (what the game's "borderless windowed" option asks for next anyway).
	bool whole=w>=mw && h>=mh;
	if( whole ) SetWindowState( FLAG_WINDOW_UNDECORATED );
	else ClearWindowState( FLAG_WINDOW_UNDECORATED );
	SetWindowSize( w,h );
	if( !windowed ){
		ToggleFullscreen();	//switches the display to the mode closest to w x h, as the original did
	}else if( whole ){
		SetWindowPosition( (int)mp.x,(int)mp.y );
	}else{
		//centred, but not above the top of the screen (32: room for the title bar)
		SetWindowPosition( (int)mp.x+(mw-w)/2,(int)mp.y+std::max( (mh-h)/2,32 ) );
	}
	showPointer();

	return graphics=new gxGraphics( this,w,h,d,flags );
}

void gxRuntime::closeGraphics( gxGraphics *g ){
	if( !graphics || graphics!=g ) return;
	delete graphics;	//the window and GL context stay until the runtime closes
	graphics=0;
}

bool gxRuntime::graphicsLost(){
	return false;
}

///////////////////////
// AUDIO, INPUT, ETC //
///////////////////////
gxAudio *gxRuntime::openAudio( int flags ){
	if( audio ) return 0;
	return audio=new gxAudio( this );
}

void gxRuntime::closeAudio( gxAudio *a ){
	if( !audio || audio!=a ) return;
	delete audio;
	audio=0;
}

gxInput *gxRuntime::openInput( int flags ){
	if( input ) return 0;
	return input=new gxInput( this );
}

void gxRuntime::closeInput( gxInput *i ){
	if( !input || input!=i ) return;
	delete input;
	input=0;
}

gxFileSystem *gxRuntime::openFileSystem( int flags ){
	if( fileSystem ) return 0;
	return fileSystem=new gxFileSystem();
}

void gxRuntime::closeFileSystem( gxFileSystem *f ){
	if( !fileSystem || fileSystem!=f ) return;
	delete fileSystem;
	fileSystem=0;
}

gxTimer *gxRuntime::createTimer( int hertz ){
	return new gxTimer( this,hertz );
}

void gxRuntime::freeTimer( gxTimer *t ){
	delete t;
}

void gxRuntime::enableDirectInput( bool use ){
}

int gxRuntime::directInputEnabled(){
	return 0;
}
