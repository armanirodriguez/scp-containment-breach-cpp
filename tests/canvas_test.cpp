// 2D graphics test: primitives, text, images, pixel access, copies between buffers and clipping.
// The numeric part compares what GL drew on the back buffer with what the software canvas drew, pixel by pixel;
// then three pages are shown for screenshots (build/canvas_test/page1..3.png), driven by a script the test
// writes for itself. Run from the repo root: prints "canvas_test: PASS" and exits 0.
// With BB_AUTOMATION already set that script is used instead (space: next page, escape: end).
#include "bbapi.h"
#include "bbrun.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <string>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define CHECK( x ) do{ if( !(x) ) bbFatal( std::string( "canvas_test FAILED: " )+#x+" (line "+std::to_string( __LINE__ )+")" ); }while(0)

namespace fs=std::filesystem;

static const char *dir="build/canvas_test";

static const std::string script=
	"# written by canvas_test\n"
	"frames 5\n"
	"shot build/canvas_test/page1.png\n"
	"key 57 tap\n"
	"frames 5\n"
	"shot build/canvas_test/page2.png\n"
	"key 57 tap\n"
	"frames 5\n"
	"shot build/canvas_test/page3.png\n"
	"key 1 tap\n"
	"frames 100\n";

static bool passed;
static int font_cour,font_digi,font_blitz,font_bold,font_default;
static int img_pattern,img_battery,img_made,img_scaled,img_rotated,img_scene,img_grab,img_launcher,tex_grab;

// A pixel of the back buffer. The first of these after something was drawn reads the whole frame back, the
// following ones are served from it (ReadPixel instead would go to the GPU for every single pixel).
static unsigned back( int x,int y ){ return ReadPixelFast( x,y,BackBuffer() ); }

static void log( const std::string &t ){ DebugLog( "canvas_test: "+t ); }

// Everything 2D at once, in a 320x200 area and partly outside of it. Drawn to an image and to the back buffer.
static void scene(){
	ClsColor( 30,40,60 );Cls();
	Color( 255,0,0 );Rect( 5,5,60,40,1 );
	Color( 0,255,0 );Rect( 10,10,60,40,0 );
	Color( 0,0,255 );Oval( 80,5,70,50,1 );
	Color( 255,255,0 );Oval( 85,10,60,40,0 );
	Color( 255,0,255 );Oval( 160,5,31,47,0 );Oval( 200,5,9,9,1 );Oval( 215,5,10,10,0 );Oval( 230,5,3,2,1 );
	Color( 0,255,255 );Oval( 280,-20,80,60,1 );Oval( -30,170,70,50,0 );Rect( 300,180,50,50,0 );
	Color( 255,255,255 );
	for( int k=0;k<16;++k ) Line( 250,110,250+int( 60*cos( k*.3927f ) ),110+int( 60*sin( k*.3927f ) ) );
	Color( 255,128,0 );
	Line( -50,100,400,120 );Line( 160,-30,170,260 );Line( 0,199,319,199 );
	for( int k=0;k<20;++k ) Plot( 5+k*3,55+k%4 );
	Plot( -1,5 );Plot( 320,5 );

	DrawBlock( img_pattern,20,70 );
	DrawImage( img_pattern,80,70 );
	DrawImageRect( img_pattern,140,70,8,4,30,20 );
	DrawImage( img_pattern,300,90 );DrawBlock( img_pattern,-20,150 );DrawImage( img_pattern,100,190 );

	SetFont( font_cour );
	Color( 255,255,255 );Text( 10,110,"The quick brown fox 0123" );
	Color( 0,0,0 );Text( 10,130,"black text" );
	Color( 255,255,0 );Text( -30,150,"clipped on the left" );Text( 230,170,"clipped on the right" );
	Text( 160,196,"clipped below",1,1 );
	SetFont( font_digi );
	Color( 0,255,0 );Text( 100,150,"12:34 SCP" );
}

static void numericTests(){
	int bb=BackBuffer();
	CHECK( GraphicsWidth()==800 && GraphicsHeight()==600 && GraphicsDepth()==32 );
	CHECK( TotalVidMem()>0 && AvailVidMem()>0 );

	//---- fonts ----
	int def_h=FontHeight(),def_w=StringWidth( "default" );
	log( "default font: height "+std::to_string( def_h )+", width of 'default' "+std::to_string( def_w ) );
	CHECK( def_h>0 && def_w>0 );

	font_cour=LoadFont( "GFX\\font\\cour\\Courier New.ttf",18 );
	font_digi=LoadFont( "GFX\\font\\DS-DIGI\\DS-Digital.ttf",22 );
	font_blitz=LoadFont( "Blitz",20 );		//no such font: GDI's pick, as in the original
	font_bold=LoadFont( "GFX\\font\\cour\\Courier New.ttf",18,1,1,1 );
	font_default=LoadFont( "courier",12 );		//what the default font is
	CHECK( font_cour && font_digi && font_blitz && font_bold && font_default );
	SetFont( font_default );
	CHECK( FontHeight()==def_h && StringWidth( "default" )==def_w );

	SetFont( font_cour );
	log( "Courier New 18: height "+std::to_string( FontHeight() )+", widest "+std::to_string( FontWidth() )+
		", 'Hello' "+std::to_string( StringWidth( "Hello" ) ) );
	CHECK( FontHeight()==18 && StringHeight( "x" )==18 );			//the height asked for is the cell height
	CHECK( StringWidth( "iiii" )==StringWidth( "WWWW" ) );			//monospaced
	CHECK( StringWidth( "Hello" )==5*StringWidth( "H" ) && StringWidth( "" )==0 );
	CHECK( FontWidth()>=StringWidth( "W" ) );
	SetFont( font_digi );
	log( "DS-Digital 22: height "+std::to_string( FontHeight() )+", widest "+std::to_string( FontWidth() )+
		", '12:34' "+std::to_string( StringWidth( "12:34" ) ) );
	CHECK( FontHeight()==22 );
	CHECK( StringWidth( "12:34" )==StringWidth( "1" )+StringWidth( "2" )+StringWidth( ":" )+StringWidth( "3" )+StringWidth( "4" ) );
	CHECK( StringWidth( "1" )!=StringWidth( ":" ) );				//proportional

	//text stays inside its StringWidth x FontHeight box
	SetFont( font_cour );
	ClsColor( 0,0,0 );Cls();
	Color( 255,255,255 );
	int tw=StringWidth( "Hg|_W" ),th=FontHeight(),inside=0,outside=0;
	Text( 100,100,"Hg|_W" );
	for( int y=90;y<110+th;++y ){
		for( int x=90;x<110+tw;++x ){
			unsigned p=back( x,y );
			CHECK( p==0xff000000 || p==0xffffffff );				//not antialiased
			if( p==0xff000000 ) continue;
			if( x>=100 && x<100+tw && y>=100 && y<100+th ) ++inside;else ++outside;
		}
	}
	log( "text pixels inside the box "+std::to_string( inside )+", outside "+std::to_string( outside ) );
	CHECK( inside>50 && outside==0 );

	//---- pixel access on an image and on textures ----
	img_pattern=CreateImage( 48,32 );
	int pb=ImageBuffer( img_pattern );
	CHECK( ReadPixel( 0,0,pb )==(int)0xff000000 );					//a new image is black, alpha reads 255
	LockBuffer( pb );
	for( int y=0;y<32;++y ){
		for( int x=0;x<48;++x ){
			//blocks of the mask colour (black) between coloured ones
			int argb=((x/8+y/8)&1) ? 0 : (0x40+x*4)<<16|(0x40+y*5)<<8|(x*y & 0xff)|1;
			WritePixelFast( x,y,argb,pb );
		}
	}
	for( int y=0;y<32;++y ){
		for( int x=0;x<48;++x ){
			int argb=((x/8+y/8)&1) ? 0 : (0x40+x*4)<<16|(0x40+y*5)<<8|(x*y & 0xff)|1;
			CHECK( ReadPixelFast( x,y,pb )==(argb|(int)0xff000000) );
		}
	}
	UnlockBuffer( pb );
	WritePixel( 100,100,0x123456,pb );								//outside: ignored
	CHECK( ReadPixel( 47,31,pb )==ReadPixelFast( 47,31,pb ) );

	int tex_a=CreateTexture( 60,30,1+2 ),tex_c=CreateTexture( 64,64,1 );
	CHECK( TextureWidth( tex_a )==64 && TextureHeight( tex_a )==32 );	//power of two
	LockBuffer( TextureBuffer( tex_a ) );
	WritePixelFast( 3,4,0x80112233,TextureBuffer( tex_a ) );
	CHECK( ReadPixelFast( 3,4,TextureBuffer( tex_a ) )==(int)0x80112233 );	//alpha is kept by an alpha texture
	UnlockBuffer( TextureBuffer( tex_a ) );
	WritePixelFast( 3,4,0x80112233,TextureBuffer( tex_c ) );
	CHECK( ReadPixelFast( 3,4,TextureBuffer( tex_c ) )==(int)0xff112233 );	//and not by a colour texture
	CopyPixel( 0,0,pb,5,5,TextureBuffer( tex_c ) );
	CHECK( ReadPixel( 5,5,TextureBuffer( tex_c ) )==ReadPixel( 0,0,pb ) );
	FreeTexture( tex_a );FreeTexture( tex_c );

	//---- loading: what the flags make of a file ----
	img_battery=LoadImage( "GFX\\battery.png" );						//palette png, magenta background
	CHECK( img_battery && ImageWidth( img_battery )==128 && ImageHeight( img_battery )==64 );
	CHECK( ReadPixel( 0,0,ImageBuffer( img_battery ) )==(int)0xffff00ff );
	CHECK( ReadPixel( 20,20,ImageBuffer( img_battery ) )==(int)0xff50c439 );
	MaskImage( img_battery,255,0,255 );
	CHECK( !LoadImage( "GFX\\no such file.png" ) );

	//The particle smoke must keep its alpha (it was re-saved as grey+alpha in 2017, which the old PNG rules flatten
	//into an invisible texture; the RGBA original is back in GFX).
	int smoke=LoadTexture( "GFX\\smoke.png",1+2 );
	CHECK( smoke );
	LockBuffer( TextureBuffer( smoke ) );
	int smoke_alpha=0;
	for( int y=0;y<TextureHeight( smoke );++y ){
		for( int x=0;x<TextureWidth( smoke );++x ) smoke_alpha=std::max( smoke_alpha,(int)((unsigned)ReadPixelFast( x,y,TextureBuffer( smoke ) )>>24) );
	}
	UnlockBuffer( TextureBuffer( smoke ) );
	FreeTexture( smoke );
	CHECK( smoke_alpha>=200 );

	img_launcher=LoadImage( "GFX\\menu\\launcher.jpg" );
	CHECK( img_launcher && ImageWidth( img_launcher )==640 && ImageHeight( img_launcher )==480 );
	//A jpg comes out as the original's libjpeg decoded it: quick IDCT, chroma repeated instead of smoothed. The
	//numbers are libjpeg-turbo's in those settings (an accurate decode gives 050608, ecec7a and 171717 below).
	CHECK( ReadPixel( 454,101,ImageBuffer( img_launcher ) )==(int)0xff010302 );	//4:4:4, progressive
	CHECK( ReadPixel( 532,103,ImageBuffer( img_launcher ) )==(int)0xff3d3c38 );
	int jpg=LoadImage( "GFX\\items\\INVkey1.jpg" );						//4:2:0
	CHECK( jpg && ReadPixel( 6,46,ImageBuffer( jpg ) )==(int)0xfff9fc33 && ReadPixel( 48,36,ImageBuffer( jpg ) )==(int)0xfff2f218 );
	CHECK( ReadPixel( 6,23,ImageBuffer( jpg ) )==(int)0xffbfc192 );
	FreeImage( jpg );
	jpg=LoadImage( "GFX\\menu\\achievements\\Achv035.jpg" );				//grey, progressive
	CHECK( jpg && ReadPixel( 46,26,ImageBuffer( jpg ) )==(int)0xff131313 );
	FreeImage( jpg );

	int t=LoadTexture( "GFX\\bloodsprite.png",1+2 );					//rgba png: its own alpha
	CHECK( t && TextureWidth( t )==256 && TextureHeight( t )==256 );
	CHECK( ReadPixelFast( 128,128,TextureBuffer( t ) )==(int)0xf6650000 && ReadPixelFast( 0,0,TextureBuffer( t ) )==0 );
	FreeTexture( t );
	t=LoadTexture( "GFX\\bloodsprite.png",1 );						//colour only: opaque
	CHECK( ReadPixelFast( 128,128,TextureBuffer( t ) )==(int)0xff650000 && ReadPixelFast( 0,0,TextureBuffer( t ) )==(int)0xff000000 );
	FreeTexture( t );
	t=LoadTexture( "GFX\\bloodsprite.png",1+4 );						//masked: black is transparent
	CHECK( ReadPixelFast( 128,128,TextureBuffer( t ) )==(int)0xff650000 && ReadPixelFast( 0,0,TextureBuffer( t ) )==0 );
	FreeTexture( t );
	t=LoadTexture( "GFX\\menu\\launcher.jpg",1+2 );					//no alpha in the file: alpha is the brightness
	CHECK( t && TextureWidth( t )==1024 && TextureHeight( t )==512 );	//640x480 stretched to a power of two
	for( int k=0;k<200;++k ){
		unsigned p=ReadPixelFast( k*5,k*2,TextureBuffer( t ) );
		CHECK( p>>24==((p>>16 & 255)+(p>>8 & 255)+(p & 255))/3 );
	}
	//the stretch takes the nearest pixel
	CHECK( (ReadPixelFast( 1000,300,TextureBuffer( t ) ) & 0xffffff)==(ReadPixel( 1000*640/1024,300*480/512,ImageBuffer( img_launcher ) ) & 0xffffff) );
	FreeTexture( t );
	t=LoadTexture( "GFX\\menu\\launcher.jpg",2 );						//alpha without colour: white
	CHECK( (ReadPixelFast( 500,250,TextureBuffer( t ) ) & 0xffffff)==0xffffff );
	FreeTexture( t );
	t=LoadTexture( "GFX\\map\\forest\\detail\\tree1.dds",1+2 );		//dxt5
	CHECK( t && TextureWidth( t )==1024 && TextureHeight( t )==1024 );
	int clear=0,solid=0;
	for( int k=0;k<1024;++k ){
		unsigned a=(unsigned)ReadPixelFast( k,(k*7)&1023,TextureBuffer( t ) )>>24;
		if( a<16 ) ++clear;else if( a>240 ) ++solid;
	}
	log( "tree1.dds: "+std::to_string( clear )+" clear and "+std::to_string( solid )+" solid of 1024 samples" );
	CHECK( clear>50 && solid>50 );
	FreeTexture( t );
	//frames cut from a sheet keep the alpha (the sheet is loaded with the texture flags, but not as a texture)
	t=LoadAnimTexture( "GFX\\npcs\\AgentIJ.AIJ",1+2,140,410,0,4 );		//rgba png, 4 frames: the forest figure
	CHECK( t && TextureWidth( t )==256 && TextureHeight( t )==512 );
	CHECK( ReadPixelFast( 0,0,TextureBuffer( t,3 ) )==(int)0x00ffffff && ReadPixelFast( 128,256,TextureBuffer( t,0 ) )==(int)0x2b555555 );
	FreeTexture( t );
	t=LoadAnimTexture( "GFX\\bloodsprite.png",1+4,128,128,0,4 );		//masked: black is transparent
	CHECK( t && ReadPixelFast( 0,0,TextureBuffer( t,0 ) )==0 && ReadPixelFast( 0,0,TextureBuffer( t,3 ) )==(int)0xff650000 );
	FreeTexture( t );
	t=LoadAnimTexture( "GFX\\bloodsprite.png",1,128,128,0,4 );			//colour only: opaque
	CHECK( t && ReadPixelFast( 0,0,TextureBuffer( t,0 ) )==(int)0xff000000 );
	FreeTexture( t );

	//---- a png as the original's reader gave it (expected values computed apart from the engine, in python) ----
	//tests/data holds the 2017 re-encodings of five game images: the cases the old reader treated differently.
	t=LoadTexture( "tests\\data\\smoke2_grey_alpha.png",1+2 );							//grey+alpha: flattened onto black, alpha lost,
	int sb=TextureBuffer( t );										//so flag 2 makes alpha the brightness
	CHECK( ReadPixelFast( 64,64,sb )==(int)0xd7d7d7d7 && ReadPixelFast( 90,70,sb )==(int)0x3f3f3f3f && ReadPixelFast( 0,0,sb )==0 );
	FreeTexture( t );
	t=LoadTexture( "tests\\data\\smoke_grey_alpha.png",1+2 );			//black with alpha: nothing is left of it
	unsigned most=0;
	for( int y=0;y<128;++y ) for( int x=0;x<128;++x ) most=std::max( most,(unsigned)ReadPixelFast( x,y,TextureBuffer( t ) ) );
	CHECK( most==0x04040404 );
	FreeTexture( t );
	t=LoadTexture( "tests\\data\\coin_grey_alpha_bkgd.png",1+2+8 );					//grey+alpha with a white bKGD: flattened onto white
	sb=TextureBuffer( t );
	CHECK( ReadPixelFast( 0,0,sb )==(int)0xffffffff && ReadPixelFast( 32,32,sb )==(int)0xb7b7b7b7 && ReadPixelFast( 25,0,sb )==(int)0xe6e6e6e6 );
	FreeTexture( t );
	t=LoadTexture( "tests\\data\\blooddrop1_palette_trns.png",1+2 );						//palette with tRNS: colours flattened onto white, alpha kept
	sb=TextureBuffer( t );
	CHECK( ReadPixelFast( 4,0,sb )==(int)0x00ffffff && ReadPixelFast( 79,9,sb )==(int)0x69b99d9d && ReadPixelFast( 54,21,sb )==(int)0xff561010 );
	FreeTexture( t );
	int quick=LoadImage( "tests\\data\\quickloading_grey_alpha.png" );				//grey+alpha as an image: white on black, edges smooth
	CHECK( ReadPixel( 32,0,ImageBuffer( quick ) )==(int)0xff626262 && ReadPixel( 45,42,ImageBuffer( quick ) )==(int)0xff1d1d1d );
	FreeImage( quick );
	int sneak=LoadImage( "GFX\\sneakicon.png" );						//grey with gAMA 0.57596: 5 becomes 11, 156 becomes 173
	CHECK( ReadPixel( 3,15,ImageBuffer( sneak ) )==(int)0xff0b0b0b && ReadPixel( 12,15,ImageBuffer( sneak ) )==(int)0xffadadad );
	CHECK( ReadPixel( 9,15,ImageBuffer( sneak ) )==(int)0xff000000 );
	FreeImage( sneak );

	//the mod overlay: a file in mods/<mod>/ replaces the game's
	bool had_mods=fs::exists( "mods" );
	fs::create_directories( "mods/!canvas_test/build/canvas_test" );
	int red=CreateImage( 8,8 ),green=CreateImage( 8,8 );
	SetBuffer( ImageBuffer( red ) );ClsColor( 255,0,0 );Cls();
	SetBuffer( ImageBuffer( green ) );ClsColor( 0,255,0 );Cls();
	SetBuffer( bb );
	CHECK( SaveImage( red,"build\\canvas_test\\over.bmp" ) && SaveImage( green,"mods\\!canvas_test\\build\\canvas_test\\over.bmp" ) );
	int over=LoadImage( "build\\canvas_test\\over.bmp" );
	unsigned over_rgb=over ? ReadPixel( 4,4,ImageBuffer( over ) ) : 0;
	std::error_code ec;
	fs::remove_all( "mods/!canvas_test",ec );
	if( !had_mods ) fs::remove( "mods",ec );
	CHECK( over_rgb==0xff00ff00 );
	over=LoadImage( "build\\canvas_test\\over.bmp" );
	CHECK( over && ReadPixel( 4,4,ImageBuffer( over ) )==(int)0xffff0000 );
	FreeImage( red );FreeImage( green );FreeImage( over );

	//---- primitives on the back buffer, pixel exact ----
	ClsColor( 10,20,30 );Cls();
	const unsigned bg=0xff0a141e;
	CHECK( back( 0,0 )==bg && back( 799,599 )==bg && back( 400,300 )==bg );
	CHECK( ReadPixel( 0,0,bb )==(int)bg && ReadPixel( 799,599,bb )==(int)bg && ReadPixel( 800,0,bb )==(int)0xff000000 );
	Color( 255,0,0 );Rect( 10,10,20,10,1 );
	CHECK( back( 10,10 )==0xffff0000 && back( 29,19 )==0xffff0000 && back( 30,19 )==bg && back( 9,10 )==bg && back( 10,20 )==bg && back( 10,9 )==bg );
	Color( 0,255,0 );Rect( 40,10,20,10,0 );
	CHECK( back( 40,10 )==0xff00ff00 && back( 59,19 )==0xff00ff00 && back( 59,10 )==0xff00ff00 && back( 45,15 )==bg && back( 60,15 )==bg );
	Color( 0,0,255 );Line( 70,10,89,29 );
	CHECK( back( 70,10 )==0xff0000ff && back( 80,20 )==0xff0000ff && back( 89,29 )==0xff0000ff && back( 90,30 )==bg && back( 71,10 )==bg );
	Line( 99,40,70,40 );
	CHECK( back( 70,40 )==0xff0000ff && back( 99,40 )==0xff0000ff && back( 100,40 )==bg && back( 69,40 )==bg );
	Color( 255,255,0 );Plot( 110,10 );
	CHECK( back( 110,10 )==0xffffff00 && back( 111,10 )==bg && back( 110,11 )==bg && back( 109,10 )==bg );
	Color( 255,0,255 );Oval( 120,10,40,20,1 );
	CHECK( back( 140,20 )==0xffff00ff && back( 120,10 )==bg && back( 159,29 )==bg && back( 121,20 )==0xffff00ff );
	Origin( 20,10 );Plot( 150,30 );Origin( 0,0 );
	CHECK( back( 170,40 )==0xffff00ff );
	GetColor( 15,15 );
	CHECK( ColorRed()==255 && ColorGreen()==0 && ColorBlue()==0 );

	//pixels written to the back buffer
	WritePixel( 200,10,0x123456,bb );
	CHECK( ReadPixel( 200,10,bb )==(int)0xff123456 && ReadPixel( 201,10,bb )==(int)bg && ReadPixel( 15,15,bb )==(int)0xffff0000 );
	LockBuffer( bb );
	CHECK( ReadPixelFast( 200,10,bb )==(int)0xff123456 && ReadPixelFast( 15,15,bb )==(int)0xffff0000 );
	for( int k=0;k<10;++k ) WritePixelFast( 210+k,10+k,0xabcdef,bb );
	UnlockBuffer( bb );
	CHECK( back( 210,10 )==0xffabcdef && back( 219,19 )==0xffabcdef && back( 211,10 )==bg && back( 15,15 )==0xffff0000 );

	//drawing an image: all of it, masked, part of it
	DrawBlock( img_pattern,300,10 );
	DrawImage( img_pattern,400,10 );
	DrawImageRect( img_pattern,500,10,16,16,8,8 );
	for( int y=0;y<32;++y ){
		for( int x=0;x<48;++x ){
			unsigned p=ReadPixelFast( x,y,pb );
			CHECK( back( 300+x,10+y )==p );
			CHECK( back( 400+x,10+y )==(p==0xff000000 ? bg : p) );
		}
	}
	CHECK( back( 500,10 )==(unsigned)ReadPixelFast( 16,16,pb ) && back( 507,17 )==(unsigned)ReadPixelFast( 23,23,pb ) && back( 508,17 )==bg && back( 499,10 )==bg );

	//---- copies between buffers, all four directions ----
	img_grab=CreateImage( 150,60 );
	CopyRect( 0,0,150,60,0,0,bb,ImageBuffer( img_grab ) );				//back buffer -> image
	for( int y=0;y<60;y+=3 ) for( int x=0;x<150;++x ) CHECK( (unsigned)ReadPixelFast( x,y,ImageBuffer( img_grab ) )==back( x,y ) );
	CopyRect( 0,0,150,60,300,300,ImageBuffer( img_grab ),bb );			//image -> back buffer
	for( int y=0;y<60;y+=3 ) for( int x=0;x<150;++x ) CHECK( back( 300+x,300+y )==back( x,y ) );
	CopyRect( 0,0,150,60,500,300,bb,bb );								//back buffer -> back buffer
	for( int y=0;y<60;y+=3 ) for( int x=0;x<150;++x ) CHECK( back( 500+x,300+y )==back( x,y ) );
	CopyRect( 100,0,50,60,0,0,ImageBuffer( img_grab ),ImageBuffer( img_grab ) );	//within one image
	CHECK( (unsigned)ReadPixelFast( 10,10,ImageBuffer( img_grab ) )==back( 110,10 ) );
	GrabImage( img_grab,0,0 );

	//back buffer -> texture: on the GPU, top row first
	tex_grab=CreateTexture( 256,256,1+256 );
	int tb=TextureBuffer( tex_grab );
	WritePixelFast( 0,0,0x445566,tb );
	CopyRect( 0,0,200,150,28,53,bb,tb );
	CHECK( ReadPixelFast( 0,0,tb )==(int)0xff445566 );					//what was drawn in memory before is still there
	CHECK( ReadPixelFast( 27,53,tb )==(int)0xff000000 && ReadPixelFast( 228,202,tb )==(int)0xff000000 );
	for( int y=0;y<150;++y ) for( int x=0;x<200;++x ) CHECK( (unsigned)ReadPixelFast( 28+x,53+y,tb )==back( x,y ) );
	CopyRect( 28,53,200,150,300,400,tb,bb );							//texture -> back buffer
	for( int y=0;y<150;y+=2 ) for( int x=0;x<200;++x ) CHECK( back( 300+x,400+y )==back( x,y ) );
	//a texture that only lives on the GPU: cleared and copied to every frame
	int t0=MilliSecs();
	for( int k=0;k<200;++k ){
		SetBuffer( tb );ClsColor( 1,2,3 );Cls();SetBuffer( bb );
		CopyRect( 0,0,200,150,28,53,bb,tb );
	}
	log( "200 x cls + copy back buffer to texture: "+std::to_string( MilliSecs()-t0 )+"ms" );
	CHECK( ReadPixelFast( 0,0,tb )==(int)0xff010203 && ReadPixelFast( 255,255,tb )==(int)0xff010203 );
	CHECK( (unsigned)ReadPixelFast( 28+15,53+15,tb )==back( 15,15 ) );
	SetBuffer( tb );ClsColor( 9,8,7 );Cls();							//while its pixels are in memory too
	Color( 255,255,255 );Rect( 10,10,5,5,1 );SetBuffer( bb );
	CHECK( ReadPixelFast( 0,0,tb )==(int)0xff090807 && ReadPixelFast( 12,12,tb )==(int)0xffffffff );
	CopyRect( 0,0,256,256,0,300,tb,bb );
	CHECK( back( 0,300 )==0xff090807 && back( 12,312 )==0xffffffff && back( 255,555 )==0xff090807 );
	CopyRect( 0,0,200,150,28,53,bb,tb );

	//---- an image made in memory, drawn to, scaled and rotated ----
	img_made=CreateImage( 128,96 );
	SetBuffer( ImageBuffer( img_made ) );
	Color( 60,60,160 );Rect( 4,4,120,88,1 );
	Color( 255,200,0 );Oval( 20,20,88,56,1 );
	Color( 255,255,255 );Rect( 4,4,120,88,0 );Line( 4,4,123,91 );
	SetFont( font_cour );Color( 0,0,0 );Text( 64,48,"image",1,1 );
	SetBuffer( bb );
	img_scaled=CopyImage( img_made );
	ScaleImage( img_scaled,1.5f,1.5f );
	CHECK( ImageWidth( img_scaled )==192 && ImageHeight( img_scaled )==144 );
	img_rotated=CopyImage( img_made );
	MidHandle( img_rotated );
	RotateImage( img_rotated,30 );
	log( "128x96 rotated by 30 degrees: "+std::to_string( ImageWidth( img_rotated ) )+"x"+std::to_string( ImageHeight( img_rotated ) ) );
	CHECK( ImageWidth( img_rotated )>128 && ImageHeight( img_rotated )>96 );

	//collisions
	int ia=CreateImage( 10,10 ),ib=CreateImage( 10,10 );
	WritePixel( 0,0,0xffffff,ImageBuffer( ia ) );
	WritePixel( 9,9,0xffffff,ImageBuffer( ib ) );
	CHECK( ImagesCollide( ia,9,9,0,ib,0,0,0 ) && !ImagesCollide( ia,8,9,0,ib,0,0,0 ) && ImagesOverlap( ia,8,9,ib,0,0 ) );
	CHECK( !ImagesOverlap( ia,10,0,ib,0,0 ) );
	CHECK( ImageRectCollide( ia,5,5,0,5,5,1,1 ) && !ImageRectCollide( ia,5,5,0,6,5,3,3 ) );
	FreeImage( ia );FreeImage( ib );

	//---- the same scene by GL and in software ----
	img_scene=CreateImage( 320,200 );
	SetBuffer( ImageBuffer( img_scene ) );
	scene();
	SetBuffer( bb );
	ClsColor( 0,0,0 );Cls();
	Viewport( 400,300,320,200 );Origin( 400,300 );
	scene();
	Origin( 0,0 );Viewport( 0,0,800,600 );
	int diff=0;
	LockBuffer( bb );
	for( int y=0;y<200;++y ){
		for( int x=0;x<320;++x ){
			if( ReadPixelFast( 400+x,300+y,bb )!=ReadPixelFast( x,y,ImageBuffer( img_scene ) ) ) ++diff;
		}
	}
	//and nothing outside of the viewport
	int spill=0;
	for( int x=390;x<730;++x ) spill+=ReadPixelFast( x,299,bb )!=(int)0xff000000 || ReadPixelFast( x,500,bb )!=(int)0xff000000;
	for( int y=290;y<510;++y ) spill+=ReadPixelFast( 399,y,bb )!=(int)0xff000000 || ReadPixelFast( 720,y,bb )!=(int)0xff000000;
	UnlockBuffer( bb );
	log( "scene by GL against the software canvas: "+std::to_string( diff )+" of 64000 pixels differ, "+std::to_string( spill )+" outside the viewport" );
	CHECK( diff==0 && spill==0 );
	//black text is 0x000010, the trace the original's way of drawing text left
	int black=0;
	for( int y=130;y<148;++y ) for( int x=10;x<120;++x ) black+=ReadPixelFast( x,y,ImageBuffer( img_scene ) )==(int)0xff000010;
	CHECK( black>50 );
	//a line that is one point: the original adds the origin twice
	Origin( 3,2 );Color( 255,255,255 );Line( 700,100,700,100 );Origin( 0,0 );
	CHECK( back( 706,104 )==0xffffffff && back( 703,102 )==0xff000000 );

	//saving and loading a buffer
	CHECK( SaveBuffer( bb,"build\\canvas_test\\back.bmp" ) );
	int saved=LoadImage( "build\\canvas_test\\back.bmp" );
	CHECK( saved && ImageWidth( saved )==800 && ImageHeight( saved )==600 );
	for( int k=0;k<200;++k ) CHECK( (unsigned)ReadPixel( 400+k,300+k,ImageBuffer( saved ) )==back( 400+k,300+k ) );
	FreeImage( saved );
}

// raylib's; here in place of somebody dragging the edge of a scaled window.
extern "C" void SetWindowSize( int width,int height );
extern "C" int GetRenderWidth( void );

// Graphics set a second time, as the game does after its launcher, and in a window that shows the back buffer
// stretched: at twice the size each of its pixels is 2x2 of the window's, so everything stays exact.
static void scaledTests(){
	Graphics3D( 400,300,0,3 );
	SetWindowSize( 800,600 );
	int bb=BackBuffer();
	SetBuffer( bb );
	CHECK( GraphicsWidth()==400 && GraphicsHeight()==300 && GetRenderWidth()==800 );
	const unsigned bg=0xff0a141e;
	ClsColor( 10,20,30 );Cls();
	Color( 255,0,0 );Rect( 10,10,20,10,1 );
	Color( 0,255,0 );Line( 399,0,399,299 );Plot( 0,299 );
	Viewport( 100,100,50,50 );ClsColor( 0,0,255 );Cls();Viewport( 0,0,400,300 );
	Color( 255,255,255 );Text( 40,40,"scaled" );
	CHECK( ReadPixel( 10,10,bb )==(int)0xffff0000 && ReadPixel( 30,19,bb )==(int)bg );
	CHECK( back( 10,10 )==0xffff0000 && back( 29,19 )==0xffff0000 && back( 30,19 )==bg && back( 9,10 )==bg && back( 10,20 )==bg );
	CHECK( back( 399,0 )==0xff00ff00 && back( 399,299 )==0xff00ff00 && back( 398,299 )==bg && back( 0,299 )==0xff00ff00 && back( 1,299 )==bg );
	CHECK( back( 100,100 )==0xff0000ff && back( 149,149 )==0xff0000ff && back( 150,149 )==bg && back( 99,100 )==bg );

	//text as on an image
	int img=CreateImage( 100,80 );
	SetBuffer( ImageBuffer( img ) );
	ClsColor( 10,20,30 );Cls();
	Color( 255,0,0 );Rect( 10,10,20,10,1 );
	Color( 255,255,255 );Text( 40,40,"scaled" );
	SetBuffer( bb );
	int white=0;
	for( int y=0;y<80;++y ) for( int x=0;x<100;++x ){
		CHECK( (unsigned)ReadPixelFast( x,y,ImageBuffer( img ) )==back( x,y ) );
		white+=back( x,y )==0xffffffff;
	}
	CHECK( white>30 );

	//copies
	int grab=CreateImage( 100,80 ),tex=CreateTexture( 128,128,1+256 );
	CopyRect( 0,0,100,80,0,0,bb,ImageBuffer( grab ) );
	CopyRect( 0,0,100,80,5,7,bb,TextureBuffer( tex ) );
	CopyRect( 0,0,100,80,200,150,ImageBuffer( grab ),bb );
	CopyRect( 0,0,100,80,200,10,bb,bb );
	for( int y=0;y<80;++y ) for( int x=0;x<100;++x ){
		unsigned p=back( x,y );
		CHECK( (unsigned)ReadPixelFast( x,y,ImageBuffer( grab ) )==p && (unsigned)ReadPixelFast( 5+x,7+y,TextureBuffer( tex ) )==p );
		CHECK( back( 200+x,150+y )==p && back( 200+x,10+y )==p );
	}
	LockBuffer( bb );
	WritePixelFast( 300,200,0x123456,bb );
	UnlockBuffer( bb );
	CHECK( ReadPixel( 300,200,bb )==(int)0xff123456 && ReadPixel( 301,200,bb )==(int)bg && ReadPixel( 10,10,bb )==(int)0xffff0000 );
}

static void box( int x,int y,const std::string &t ){
	Text( x,y,t );
	int r=ColorRed(),g=ColorGreen(),b=ColorBlue();
	Color( 255,0,0 );Rect( x-1,y-1,StringWidth( t )+2,FontHeight()+2,0 );
	Color( r,g,b );
}

static void label( int x,int y,const std::string &t ){
	SetFont( font_cour );Color( 255,255,255 );Text( x,y,t );
}

static void page1(){
	ClsColor( 40,60,90 );Cls();
	label( 20,8,"primitives" );
	Color( 255,0,0 );Rect( 20,40,120,80,1 );
	Color( 0,255,0 );Rect( 40,60,120,80,0 );
	Color( 0,0,255 );Oval( 190,40,140,90,1 );
	Color( 255,255,0 );Oval( 210,50,100,70,0 );
	Color( 255,0,255 );Oval( 350,40,60,90,0 );
	Color( 0,255,255 );Oval( 430,40,90,90,1 );
	Color( 255,255,255 );
	for( int k=0;k<24;++k ) Line( 620,90,620+int( 80*cos( k*.2618f ) ),90+int( 80*sin( k*.2618f ) ) );
	for( int y=0;y<10;++y ) for( int x=0;x<20;++x ){ Color( x*12,255-y*25,128 );Plot( 720+x*3,50+y*3 ); }
	for( int k=0;k<8;++k ){ Color( 255,k*32,0 );Line( 20,150+k*4,520,150+k*6 ); }

	label( 20,200,"text, with a box of StringWidth x FontHeight around each" );
	SetFont( font_cour );Color( 255,255,255 );box( 20,230,"Courier New 18: The quick brown fox jumps over the lazy dog" );
	SetFont( font_digi );Color( 0,255,0 );box( 20,260,"DS-Digital 22: 0123456789 SCP-173 12:34:56" );
	SetFont( font_bold );Color( 255,255,0 );box( 20,292,"Courier New 18 bold italic underline" );
	SetFont( font_blitz );Color( 255,255,255 );box( 20,320,"LoadFont( \"Blitz\",20 ): the font GDI picks" );
	SetFont( font_default );Color( 255,255,255 );box( 20,350,"the default font (courier 12)" );
	SetFont( font_cour );Color( 0,0,0 );box( 420,350,"black text" );
	Color( 255,255,255 );Text( 700,362,"centred",1,1 );Color( 255,0,0 );Plot( 700,362 );
	Color( 255,255,255 );box( 420,292,"\xc4\xd6\xdc\xe4\xf6\xfc\xdf \xa9 \x80 1252" );

	label( 20,385,"viewport 40,410 220x150: everything below is drawn larger than it" );
	Viewport( 40,410,220,150 );
	ClsColor( 255,255,255 );Cls();
	Color( 255,0,0 );Oval( 0,380,300,300,1 );
	Color( 0,0,200 );Rect( 200,500,400,400,0 );Line( 0,0,800,1000 );Line( 0,600,300,400 );
	SetFont( font_cour );Color( 0,0,0 );
	Text( 0,420,"cut on the left side" );Text( 180,450,"cut on the right" );Text( 60,552,"cut below" );Text( 60,400,"cut above" );
	DrawImage( img_battery,-30,480 );DrawImage( img_battery,200,520 );
	Viewport( 0,0,800,600 );
	Color( 255,255,0 );Rect( 39,409,222,152,0 );

	label( 300,410,"origin 300,440" );
	Origin( 300,440 );
	Color( 0,255,0 );Rect( 0,0,100,50,0 );Oval( 0,0,100,50,0 );Line( 0,0,99,49 );
	SetFont( font_digi );Text( 110,10,"0,0 is here" );
	DrawImage( img_pattern,0,60 );
	Origin( 0,0 );
}

static void page2(){
	//a background that shows what is transparent
	for( int y=0;y<600;y+=20 ) for( int x=0;x<800;x+=20 ){
		int c=((x/20+y/20)&1) ? 70 : 100;
		Color( c,c,c+20 );Rect( x,y,20,20,1 );
	}
	label( 20,4,"battery.png: DrawBlock, DrawImage (mask 255,0,255), DrawImageRect 32,16 64x32" );
	DrawBlock( img_battery,20,30 );
	DrawImage( img_battery,170,30 );
	DrawImageRect( img_battery,320,30,32,16,64,32 );
	label( 420,30,"launcher.jpg, a part" );
	DrawImageRect( img_launcher,420,50,200,60,360,150 );

	label( 20,104,"image made in memory, drawn to with SetBuffer" );
	DrawImage( img_made,20,128 );
	label( 20,230,"ScaleImage 1.5" );
	DrawImage( img_scaled,20,250 );
	label( 230,230,"RotateImage 30" );
	DrawImage( img_rotated,320,330 );
	Color( 255,0,0 );Plot( 320,330 );

	label( 440,210,"WritePixelFast pattern, DrawBlock / DrawImage" );
	DrawBlock( img_pattern,440,232 );
	DrawImage( img_pattern,500,232 );
	label( 440,280,"TileImage in a viewport" );
	Viewport( 440,300,200,90 );
	TileImage( img_pattern,10,10 );
	Viewport( 0,0,800,600 );

	label( 20,410,"CopyRect of the top left of this page: to an image and back / to a texture and back" );
	CopyRect( 20,30,150,60,0,0,BackBuffer(),ImageBuffer( img_grab ) );
	CopyRect( 0,0,150,60,20,440,ImageBuffer( img_grab ),BackBuffer() );
	CopyRect( 20,30,256,110,0,0,BackBuffer(),TextureBuffer( tex_grab ) );
	CopyRect( 0,0,256,110,190,440,TextureBuffer( tex_grab ),BackBuffer() );
	label( 470,440,"back buffer to itself" );
	CopyRect( 170,30,128,64,470,460,BackBuffer(),BackBuffer() );
	label( 470,530,"locked WritePixelFast" );
	LockBuffer( BackBuffer() );
	for( int y=0;y<40;++y ) for( int x=0;x<256;++x ) WritePixelFast( 470+x,552+y,x<<16|(y*6)<<8|(255-x),BackBuffer() );
	UnlockBuffer( BackBuffer() );
}

static void page3(){
	ClsColor( 0,0,0 );Cls();
	label( 40,20,"the same scene: software canvas (an image)" );
	DrawBlock( img_scene,40,50 );
	label( 440,20,"drawn by GL on the back buffer" );
	Viewport( 440,50,320,200 );Origin( 440,50 );
	scene();
	Origin( 0,0 );Viewport( 0,0,800,600 );
	label( 40,270,"x2 (ScaleImage)" );
	static int big;
	if( !big ){
		big=CopyImage( img_scene );
		TFormFilter( 0 );
		ScaleImage( big,2,1.5f );
		TFormFilter( 1 );
	}
	DrawBlock( big,40,292 );
}

static void program(){
	AppTitle( "canvas_test" );
	Graphics3D( 800,600,0,2 );
	SetBuffer( BackBuffer() );

	numericTests();
	log( "numeric tests passed" );

	int page=0;
	while( !KeyHit( 1 ) ){
		if( KeyHit( 57 ) ) page=(page+1)%3;
		if( page==0 ) page1();else if( page==1 ) page2();else page3();
		Flip();
	}

	scaledTests();
	log( "scaled window tests passed" );
	passed=true;
}

int main( int argc,char **argv ){
	fs::create_directories( dir );
	bool self_test=!getenv( "BB_AUTOMATION" );
	if( self_test ){
		std::ofstream( "build/canvas_test/script.txt" )<<script;
		_putenv( "BB_AUTOMATION=build/canvas_test/script.txt" );
		for( int k=1;k<=3;++k ) remove( (std::string( dir )+"/page"+std::to_string( k )+".png").c_str() );
	}
	int rc=bbRun( argc,argv,program );
	if( !self_test ) return rc;

	bool ok=rc==0 && passed;
	for( int k=1;k<=3;++k ) ok=ok && fs::exists( std::string( dir )+"/page"+std::to_string( k )+".png" );
	printf( ok ? "canvas_test: PASS\n" : "canvas_test: FAIL\n" );
	return ok ? 0 : 1;
}
