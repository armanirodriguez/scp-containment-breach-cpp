// 3D renderer test. The numeric part renders small scenes and compares back buffer pixels with what the
// Direct3D 7 fixed function pipeline computes for them (placement, culling, texture orientation, per vertex
// lighting, blending, fog, the half pixel rule ...). Then five pages are shown for screenshots
// (build/scene_test/page1..5.png), driven by a script the test writes for itself.
// Run from the repo root: prints "scene_test: PASS" and exits 0.
// With BB_AUTOMATION already set that script is used instead (space: next page, escape: end).
#include "bbapi.h"
#include "bbrun.h"

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define CHECK( x ) do{ if( !(x) ) bbFatal( std::string( "scene_test FAILED: " )+#x+" (line "+std::to_string( __LINE__ )+")" ); }while(0)

namespace fs=std::filesystem;

extern "C" void SetWindowSize( int width,int height );
extern "C" __declspec( dllimport ) unsigned __stdcall glGetError();

static const char *dir="build/scene_test";
static const int PAGES=5;

static bool passed;
static int cam;

static void log( const std::string &t ){ DebugLog( "scene_test: "+t ); }

// A pixel of the back buffer; the first read after rendering fetches the whole frame.
static unsigned back( int x,int y ){ return ReadPixelFast( x,y,BackBuffer() ) & 0xffffff; }

static void pix( int line,int x,int y,int r,int g,int b,int tol=2 ){
	unsigned c=back( x,y );
	int cr=c>>16 & 255,cg=c>>8 & 255,cb=c & 255;
	if( abs( cr-r )<=tol && abs( cg-g )<=tol && abs( cb-b )<=tol ) return;
	char buf[200];
	sprintf( buf,"scene_test FAILED (line %d): pixel %d,%d is %d,%d,%d, expected %d,%d,%d",line,x,y,cr,cg,cb,r,g,b );
	bbFatal( buf );
}
#define PIX( ... ) pix( __LINE__,__VA_ARGS__ )

// The pixel a world position is seen at by cam.
static void pix3( int line,float x,float y,float z,int r,int g,int b,int tol=2 ){
	CameraProject( cam,x,y,z );
	pix( line,int( ProjectedX() ),int( ProjectedY() ),r,g,b,tol );
}
#define PIX3( ... ) pix3( __LINE__,__VA_ARGS__ )

// A w x h quad facing -z (a camera looking down +z sees its front), u,v 0,0 at its top left.
static int quad( float x,float y,float z,float w=2,float h=2 ){
	int m=CreateMesh(),s=CreateSurface( m );
	AddVertex( s,-w/2,h/2,0,0,0 );AddVertex( s,w/2,h/2,0,1,0 );AddVertex( s,-w/2,-h/2,0,0,1 );AddVertex( s,w/2,-h/2,0,1,1 );
	AddTriangle( s,0,1,2 );AddTriangle( s,3,2,1 );
	for( int k=0;k<4;++k ) VertexNormal( s,k,0,0,-1 );
	PositionEntity( m,x,y,z );
	return m;
}

// An n x n grid in the xz plane facing up, so that per vertex lighting has vertices to work with.
static int grid( int n,float size,float tiles ){
	int m=CreateMesh(),s=CreateSurface( m );
	for( int z=0;z<=n;++z ) for( int x=0;x<=n;++x ){
		AddVertex( s,(float( x )/n-.5f)*size,0,(.5f-float( z )/n)*size,float( x )/n*tiles,float( z )/n*tiles );
		VertexNormal( s,z*(n+1)+x,0,1,0 );
	}
	for( int z=0;z<n;++z ) for( int x=0;x<n;++x ){
		int v=z*(n+1)+x;
		AddTriangle( s,v,v+1,v+n+1 );AddTriangle( s,v+n+2,v+n+1,v+1 );
	}
	return m;
}

static int solid( int r,int g,int b,int flags=1 ){
	int t=CreateTexture( 16,16,flags );
	SetBuffer( TextureBuffer( t ) );
	ClsColor( r,g,b );Cls();
	SetBuffer( BackBuffer() );
	return t;
}

// Red top left, green top right, blue bottom left, yellow bottom right.
static int quadrants(){
	int t=CreateTexture( 64,64,1 );
	SetBuffer( TextureBuffer( t ) );
	Color( 255,0,0 );Rect( 0,0,32,32 );
	Color( 0,255,0 );Rect( 32,0,32,32 );
	Color( 0,0,255 );Rect( 0,32,32,32 );
	Color( 255,255,0 );Rect( 32,32,32,32 );
	SetBuffer( BackBuffer() );
	return t;
}

// Every texel the same argb, alpha included.
static int filled( unsigned argb,int flags ){
	int t=CreateTexture( 16,16,flags ),buf=TextureBuffer( t );
	LockBuffer( buf );
	for( int y=0;y<16;++y ) for( int x=0;x<16;++x ) WritePixelFast( x,y,(int)argb,buf );
	UnlockBuffer( buf );
	return t;
}

static void numericTests(){
	const int BG=10*65536+20*256+30;
	cam=CreateCamera();
	CameraClsColor( cam,10,20,30 );
	CameraRange( cam,.1f,100 );
	AmbientLight( 40,40,40 );
	int tex=quadrants();

	//---- placement, texture orientation, culling: the quad covers 320..479 x 220..379 ----
	int q=quad( 0,0,5 ),s=GetSurface( q,1 );
	EntityFX( q,1 );EntityTexture( q,tex );
	RenderWorld();
	CHECK( TrisRendered()==2 );
	PIX( 360,260,255,0,0 );PIX( 440,260,0,255,0 );PIX( 360,340,0,0,255 );PIX( 440,340,255,255,0 );
	PIX( 325,225,255,0,0 );PIX( 474,374,255,255,0 );
	//its edges are on pixel centres (Direct3D's, at whole coordinates): left and top are drawn, right and bottom not
	CHECK( back( 320,300 )!=BG && back( 319,300 )==BG && back( 479,300 )!=BG && back( 480,300 )==BG );
	CHECK( back( 400,220 )!=BG && back( 400,219 )==BG && back( 400,379 )!=BG && back( 400,380 )==BG );
	PIX3( -.5f,.5f,5,255,0,0 );PIX3( .5f,-.5f,5,255,255,0 );
	RotateEntity( q,0,180,0 );RenderWorld();PIX( 360,260,10,20,30 );				//its back: culled
	EntityFX( q,1+16 );RenderWorld();PIX( 360,260,0,255,0 );PIX( 440,340,0,0,255 );	//two sided: seen mirrored
	RotateEntity( q,0,0,0 );EntityFX( q,1 );

	//---- texture matrix ----
	ScaleTexture( tex,2,2 );RenderWorld();PIX( 360,260,255,0,0 );PIX( 440,340,255,0,0 );
	ScaleTexture( tex,1,1 );PositionTexture( tex,.25f,0 );RenderWorld();
	PIX( 420,260,255,0,0 );PIX( 460,260,0,255,0 );PIX( 340,260,0,255,0 );
	PositionTexture( tex,0,0 );RotateTexture( tex,90 );RenderWorld();
	PIX( 360,260,0,255,0 );PIX( 440,260,255,255,0 );PIX( 360,340,255,0,0 );PIX( 440,340,0,0,255 );
	RotateTexture( tex,0 );

	//---- second coordinate set (mirrored), and a changed surface reaching GL ----
	VertexTexCoords( s,0,1,0,1,1 );VertexTexCoords( s,1,0,0,1,1 );VertexTexCoords( s,2,1,1,1,1 );VertexTexCoords( s,3,0,1,1,1 );
	TextureCoords( tex,1 );RenderWorld();PIX( 360,260,0,255,0 );PIX( 440,340,0,0,255 );
	TextureCoords( tex,0 );RenderWorld();PIX( 360,260,255,0,0 );

	//---- the game's bump layer (blend 6): its red (du) and green (dv), through TextureBumpEnvMat, move the layer after it ----
	int bump=filled( 0xffff0000,1 );
	TextureBlend( bump,6 );
	EntityTexture( q,bump,0,0 );EntityTexture( q,tex,0,1 );
	RenderWorld();PIX( 360,260,255,0,0 );PIX( 440,340,255,255,0 );		//no matrix: nothing moves, and the layer adds no colour
	TextureBumpEnvMat( bump,0,0,.5f );RenderWorld();PIX( 360,260,0,255,0 );PIX( 440,260,255,0,0 );		//u+.5*du
	TextureBumpEnvMat( bump,0,0,0 );TextureBumpEnvMat( bump,0,1,.5f );RenderWorld();PIX( 360,260,0,0,255 );PIX( 360,340,255,0,0 );	//v+.5*du
	TextureBumpEnvMat( bump,0,1,0 );TextureBumpEnvMat( bump,1,0,.5f );RenderWorld();PIX( 360,260,255,0,0 );	//dv is 0
	TextureBumpEnvOffset( bump,.5f );TextureBumpEnvScale( bump,1 );
	FreeEntity( q );

	//---- TextureLodBias: a one texel checkerboard, magnified, is black and white; three mip levels down it is grey ----
	int checker=CreateTexture( 64,64,1+8 ),cbuf=TextureBuffer( checker );
	LockBuffer( cbuf );
	for( int y=0;y<64;++y ) for( int x=0;x<64;++x ) WritePixelFast( x,y,(x^y)&1 ? -1 : 0xff000000,cbuf );
	UnlockBuffer( cbuf );
	q=quad( 0,0,5 );
	EntityFX( q,1 );EntityTexture( q,checker );
	auto contrast=[]{
		RenderWorld();
		int lo=255,hi=0;
		for( int y=300;y<305;++y ) for( int x=340;x<345;++x ){ int v=back( x,y )&255;lo=v<lo ? v : lo;hi=v>hi ? v : hi; }
		return hi-lo;
	};
	CHECK( contrast()>120 );		//2.5 pixels a texel: the best placed pixels are 82% one texel
	TextureLodBias( 3 );CHECK( contrast()<30 );
	TextureLodBias( 0 );CHECK( contrast()>120 );
	FreeEntity( q );
	log( "placement, culling, texture coordinates ok" );

	//---- per vertex lighting: directional ----
	q=quad( 0,0,5 );s=GetSurface( q,1 );
	int light=CreateLight( 1 );
	LightColor( light,100,150,200 );
	RenderWorld();PIX( 400,300,140,190,240 );
	EntityColor( q,200,100,50 );RenderWorld();PIX( 400,300,110,75,47 );
	EntityColor( q,255,255,255 );RotateEntity( q,0,60,0 );RenderWorld();PIX( 400,300,90,115,140 );
	//normals go through the inverse transpose: (1,0,-1) under a scale of 3,1,1 becomes (1/3,0,-1)
	RotateEntity( q,0,0,0 );ScaleEntity( q,3,1,1 );
	for( int k=0;k<4;++k ) VertexNormal( s,k,.7071f,0,-.7071f );
	RenderWorld();PIX( 400,300,135,182,230 );
	ScaleEntity( q,1,1,1 );
	for( int k=0;k<4;++k ) VertexNormal( s,k,0,0,-1 );
	FreeEntity( light );

	//---- point light 2 in front of the centre: at the corners d=sqrt(6), N.L=2/d, attenuation range/d ----
	light=CreateLight( 2 );
	PositionEntity( light,0,0,3 );LightColor( light,200,200,200 );
	LightRange( light,3 );RenderWorld();PIX( 400,300,240,240,240 );
	LightRange( light,1 );RenderWorld();PIX( 400,300,107,107,107 );
	FreeEntity( light );

	//---- spot light there: the corners are 35.3 degrees off its axis ----
	light=CreateLight( 3 );
	PositionEntity( light,0,0,3 );LightColor( light,200,200,200 );LightRange( light,1 );
	LightConeAngles( light,0,90 );RenderWorld();PIX( 400,300,65,65,65 );
	LightConeAngles( light,0,60 );RenderWorld();PIX( 400,300,40,40,40 );
	LightConeAngles( light,90,90 );RenderWorld();PIX( 400,300,107,107,107 );
	FreeEntity( light );

	//---- specular: white, (N.H)^(128*shininess) at the corners, added after texturing ----
	light=CreateLight( 1 );
	LightColor( light,100,100,100 );
	EntityShininess( q,1 );RenderWorld();PIX( 400,300,215,215,215,3 );
	EntityShininess( q,.5f );RenderWorld();PIX( 400,300,209,209,209,3 );
	EntityShininess( q,0 );

	//---- flat shading takes the colour of each triangle's first vertex ----
	for( int k=1;k<4;++k ) VertexNormal( s,k,0,1,0 );
	RenderWorld();PIX3( -.3f,.3f,5,70,70,70 );
	EntityFX( q,4 );RenderWorld();PIX3( -.3f,.3f,5,140,140,140 );PIX3( -.8f,-.2f,5,140,140,140 );PIX3( .3f,-.3f,5,40,40,40 );
	FreeEntity( q );

	//---- sprites: full bright unless told otherwise, and without a normal only ambient reaches them ----
	int spr=CreateSprite();
	PositionEntity( spr,0,0,4 );EntityColor( spr,255,128,0 );
	RenderWorld();PIX( 400,300,255,128,0 );
	EntityFX( spr,0 );RenderWorld();PIX( 400,300,40,20,0 );
	//Direct3D got the ambient, fog and clear colours as one 0xRRGGBB number: what a channel has above 255
	//carries into the channel above it. 40,296,40 is 41,40,40
	AmbientLight( 40,296,40 );RenderWorld();PIX( 400,300,41,20,0,1 );
	AmbientLight( 40,40,40 );
	EntityFX( spr,1 );EntityColor( spr,255,255,255 );EntityTexture( spr,tex );RenderWorld();
	PIX( 350,250,255,0,0 );PIX( 450,250,0,255,0 );PIX( 350,350,0,0,255 );PIX( 450,350,255,255,0 );
	FreeEntity( spr );
	FreeEntity( light );
	log( "lighting ok" );

	//---- linear fog by depth, not by distance ----
	q=quad( 0,0,5 );EntityFX( q,1 );
	CameraFogMode( cam,1 );CameraFogRange( cam,2,10 );CameraFogColor( cam,255,0,0 );
	RenderWorld();PIX( 400,300,255,159,159 );PIX3( .9f,.9f,5,255,159,159 );
	EntityFX( q,1+8 );RenderWorld();PIX( 400,300,255,255,255 );
	//the game's forest sky before its monster exists, 98,133,162 times 2: 196,266,324 is 197,11,68
	EntityFX( q,1 );CameraClsColor( cam,196,266,324 );CameraFogColor( cam,196,266,324 );
	RenderWorld();PIX( 5,5,197,11,68,0 );PIX( 400,300,233,164,185 );
	CameraClsColor( cam,10,20,30 );
	CameraFogMode( cam,0 );
	FreeEntity( q );

	//---- entity blends, depth, order ----
	int wall=quad( 0,0,6,4,4 );EntityFX( wall,1 );EntityColor( wall,100,100,100 );
	q=quad( 0,0,5,1,1 );EntityFX( q,1 );EntityColor( q,200,50,0 );EntityAlpha( q,.5f );
	RenderWorld();PIX( 400,300,150,75,50 );
	EntityBlend( q,3 );RenderWorld();PIX( 400,300,200,125,100 );
	EntityBlend( q,2 );RenderWorld();PIX( 400,300,78,20,0 );
	EntityBlend( q,1 );PositionEntity( q,0,0,7 );RenderWorld();PIX( 400,300,100,100,100 );	//behind the wall
	EntityOrder( q,-1 );RenderWorld();PIX( 400,300,150,75,50 );								//drawn last, no depth test
	EntityOrder( q,0 );PositionEntity( q,0,0,5 );EntityAlpha( q,1 );EntityColor( q,255,255,255 );

	//---- texture layers ----
	int ta=solid( 200,100,50 ),tb=solid( 128,128,128 ),tc=solid( 255,255,128 );
	EntityTexture( q,ta,0,0 );EntityTexture( q,tb,0,1 );
	RenderWorld();PIX( 400,300,100,50,25 );						//multiply
	TextureBlend( tb,3 );RenderWorld();PIX( 400,300,255,228,178 );	//add
	TextureBlend( tb,5 );RenderWorld();PIX( 400,300,201,100,50 );	//multiply 2x
	TextureBlend( tb,1 );RenderWorld();PIX( 400,300,128,128,128 );	//alpha, of a texture without
	TextureBlend( tb,0 );RenderWorld();PIX( 400,300,200,100,50 );	//layer off
	TextureBlend( tc,4 );EntityTexture( q,tc,0,1 );RenderWorld();PIX( 400,300,89,89,89,3 );	//dot3
	FreeEntity( q );

	//---- masked and alpha textures ----
	int tm=CreateTexture( 16,16,1+4 ),buf=TextureBuffer( tm );
	LockBuffer( buf );
	for( int y=0;y<16;++y ) for( int x=0;x<16;++x ) WritePixelFast( x,y,x<8 ? (int)0xffff0000 : 0,buf );
	UnlockBuffer( buf );
	q=quad( 0,0,5 );EntityFX( q,1 );EntityTexture( q,tm );
	RenderWorld();PIX3( -.5f,0,5,255,0,0 );PIX3( .5f,0,5,100,100,100 );
	EntityTexture( q,filled( 0x80ff0000,1+2 ) );
	RenderWorld();PIX( 400,300,178,50,50 );
	FreeEntity( q );
	FreeEntity( wall );

	//---- vertex colours ----
	q=quad( 0,0,5 );s=GetSurface( q,1 );
	VertexColor( s,0,255,0,0 );VertexColor( s,1,0,255,0 );VertexColor( s,2,0,0,255 );VertexColor( s,3,255,255,255 );
	EntityFX( q,1+2 );RenderWorld();PIX3( -.9f,.9f,5,229,13,13,4 );PIX( 400,300,0,127,127,3 );
	EntityAlpha( q,.5f );RenderWorld();PIX( 400,300,0,127,127,3 );			//the vertex alpha counts, not the entity's
	EntityAlpha( q,1 );
	for( int k=0;k<3;++k ) VertexColor( s,k,k==0 ? 255 : 0,k==1 ? 255 : 0,k==2 ? 255 : 0,.5f );
	EntityFX( q,1+2+32 );RenderWorld();PIX( 400,300,5,74,79,3 );
	EntityFX( q,2 );RenderWorld();PIX( 400,300,0,20,20,3 );					//lit: ambient times vertex colour
	FreeEntity( q );
	log( "fog, blending, textures, vertex colours ok" );

	//---- a second camera, drawn after the first: its viewport, clearing only inside of it ----
	q=quad( 0,0,5 );EntityFX( q,1 );EntityColor( q,0,200,0 );
	int cam2=CreateCamera();
	CameraViewport( cam2,600,400,200,200 );CameraClsColor( cam2,0,0,255 );EntityOrder( cam2,-1 );
	RenderWorld();
	PIX( 610,410,0,0,255 );PIX( 790,590,0,0,255 );PIX( 597,500,10,20,30 );PIX( 700,397,10,20,30 );
	PIX( 700,500,0,200,0 );PIX( 400,300,0,200,0 );
	//a viewport that does not fit the back buffer (the game's 512x512 security camera at 640x480): Direct3D 7
	//refused it and kept the one before, here the first camera's whole screen, which the second camera then
	//clears and fills with its own, square picture: the quad is 160 x 120 pixels
	CameraViewport( cam2,700,500,200,200 );RenderWorld();
	PIX( 5,5,0,0,255 );PIX( 400,230,0,0,255 );PIX( 400,245,0,200,0 );PIX( 325,300,0,200,0 );PIX( 315,300,0,0,255 );
	CameraViewport( cam2,-10,0,100,100 );RenderWorld();PIX( 5,5,0,0,255 );
	CameraViewport( cam2,600,400,200,200 );
	CameraClsMode( cam2,0,1 );RenderWorld();PIX( 610,410,10,20,30 );PIX( 700,500,0,200,0 );
	FreeEntity( cam2 );

	//---- 2D after 3D lands on top and covers the screen again; 3D after 2D is not disturbed ----
	RenderWorld();
	Color( 255,0,255 );Rect( 390,290,20,20,1 );
	Color( 255,255,255 );Text( 330,230,"2D over 3D" );
	PIX( 400,300,255,0,255 );PIX( 380,300,0,200,0 );
	ClsColor( 1,2,3 );Cls();PIX( 5,5,1,2,3 );PIX( 795,595,1,2,3 );
	Text( 330,230,"2D before 3D" );
	RenderWorld();PIX( 400,300,0,200,0 );PIX( 300,300,10,20,30 );PIX( 5,5,10,20,30 );

	//---- wireframe ----
	WireFrame( 1 );RenderWorld();
	PIX( 360,260,10,20,30 );
	int edge=0;
	for( int x=317;x<=323;++x ) edge+=back( x,250 )==200*256;
	CHECK( edge>=1 && edge<=2 );
	WireFrame( 0 );

	//---- antialias does nothing in a window, as in the original (the window is multisampled, for fullscreen) ----
	auto mixed=[=]{
		int n=0;
		for( int y=200;y<400;++y ) for( int x=300;x<500;++x ) n+=back( x,y )!=BG && back( x,y )!=200*256;
		return n;
	};
	RotateEntity( q,0,0,10 );
	RenderWorld();CHECK( mixed()==0 );
	AntiAlias( 1 );RenderWorld();CHECK( mixed()==0 );
	AntiAlias( 0 );
	FreeEntity( q );

	//---- the game's full screen pass (ScaleRender): a texture shown texel on pixel, which works out only
	//     with Direct3D 7's pixel centres, half a pixel off GL's ----
	int big=CreateTexture( 1024,1024,1+256 );
	buf=TextureBuffer( big );
	auto texel=[]( int x,int y ){ return 0xff000000|((x*37+y*17) & 255)<<16|(((x^y) & 1)*255)<<8|((x*5+y*29) & 255); };
	LockBuffer( buf );
	for( int y=0;y<1024;++y ) for( int x=0;x<1024;++x ) WritePixelFast( x,y,(int)texel( x,y ),buf );
	UnlockBuffer( buf );
	CameraProjMode( cam,0 );
	int ocam=CreateCamera();
	CameraProjMode( ocam,2 );CameraZoom( ocam,.1f );CameraClsMode( ocam,0,0 );CameraRange( ocam,.1f,1.5f );
	MoveEntity( ocam,0,0,-10000 );
	q=CreateMesh( ocam );s=CreateSurface( q );
	AddVertex( s,-1,1,0,0,0 );AddVertex( s,1,1,0,1,0 );AddVertex( s,-1,-1,0,0,1 );AddVertex( s,1,-1,0,1,1 );
	AddTriangle( s,0,1,2 );AddTriangle( s,3,2,1 );
	EntityFX( q,17 );EntityOrder( q,-100001 );EntityBlend( q,1 );EntityTexture( q,big );
	ScaleEntity( q,1024.0f/800,1024.0f/800,1 );
	PositionEntity( q,-1.0f/800,1.0f/800,1.0001f );
	RenderWorld();
	for( int y=1;y<600;y+=13 ) for( int x=0;x<800;x+=7 ){
		unsigned t=texel( x+112,y+212 );
		PIX( x,y,t>>16 & 255,t>>8 & 255,t & 255,2 );
	}
	FreeEntity( ocam );
	FreeTexture( big );
	CameraProjMode( cam,1 );
	log( "viewports, 2D with 3D, wireframe, antialias, texel exact full screen pass ok" );

	//---- an animated, boned mesh: another animation time is another picture ----
	int npc=LoadAnimMesh( "GFX\\npcs\\classd.b3d" );
	CHECK( npc );
	float k=1.8f/MeshHeight( npc );
	ScaleEntity( npc,k,k,k );PositionEntity( npc,0,-.9f,3 );RotateEntity( npc,0,180,0 );
	std::vector<unsigned> a;
	int drawn=0,moved=0,n=0;
	SetAnimTime( npc,1 );RenderWorld();
	for( int y=0;y<600;y+=4 ) for( int x=0;x<800;x+=4 ){ a.push_back( back( x,y ) );drawn+=a.back()!=BG; }
	SetAnimTime( npc,250 );RenderWorld();
	for( int y=0;y<600;y+=4 ) for( int x=0;x<800;x+=4 ) moved+=a[n++]!=back( x,y );
	log( "class D: animation length "+std::to_string( AnimLength( npc ) )+", "+std::to_string( drawn )+" of 30000 samples drawn, "+std::to_string( moved )+" differ between two animation times" );
	CHECK( drawn>500 && moved>300 );
	int ms=MilliSecs();
	for( int k=0;k<100;++k ){ SetAnimTime( npc,k );RenderWorld(); }
	log( "100 frames of it, skinned anew each time: "+std::to_string( MilliSecs()-ms )+" ms" );

	ClearWorld();
	CHECK( !glGetError() );
}

// A second Graphics3D (new scene, new meshes), in a window twice the size of the back buffer.
static void scaledTests(){
	Graphics3D( 400,300,0,3 );
	SetWindowSize( 800,600 );
	SetBuffer( BackBuffer() );
	cam=CreateCamera();
	CameraClsColor( cam,10,20,30 );
	int q=quad( 0,0,5 );
	EntityFX( q,1 );EntityTexture( q,quadrants() );
	int cam2=CreateCamera();
	CameraViewport( cam2,300,200,100,100 );CameraClsColor( cam2,0,0,255 );EntityOrder( cam2,-1 );
	RenderWorld();
	PIX( 180,130,255,0,0 );PIX( 220,130,0,255,0 );PIX( 180,170,0,0,255 );PIX( 220,170,255,255,0 );
	PIX( 158,150,10,20,30 );PIX( 241,150,10,20,30 );
	PIX( 303,203,0,0,255 );PIX( 297,203,10,20,30 );PIX( 303,197,10,20,30 );PIX( 397,297,0,0,255 );
	Color( 255,0,255 );Rect( 0,0,10,10,1 );
	PIX( 5,5,255,0,255 );PIX( 15,5,10,20,30 );
	CHECK( !glGetError() );
}

/////////////////////////////
// PAGES FOR THE SCREENSHOT //
/////////////////////////////
static int inset;	//page 5's second camera

static void fit( int mesh,float height ){
	float k=height/MeshHeight( mesh );
	ScaleEntity( mesh,k,k,k );
}

// 1: lit, textured cube and sphere, a point light above the floor between them, ambient.
static void page1(){
	AmbientLight( 50,50,60 );
	cam=CreateCamera();
	PositionEntity( cam,0,3,-6 );RotateEntity( cam,22,0,0 );CameraClsColor( cam,20,24,32 );
	int light=CreateLight( 2 );
	PositionEntity( light,0,2.5f,-.5f );LightRange( light,2.5f );LightColor( light,255,235,200 );
	int bulb=CreateSphere( 8,light );
	ScaleEntity( bulb,.08f,.08f,.08f );EntityFX( bulb,1 );EntityColor( bulb,255,235,200 );

	int cube=CreateCube();
	PositionEntity( cube,-2,1,0 );RotateEntity( cube,0,-30,0 );
	EntityTexture( cube,LoadTexture( "GFX\\KeyPadHUD.jpg" ) );
	int sphere=CreateSphere( 24 );
	PositionEntity( sphere,2,1,0 );
	EntityTexture( sphere,LoadTexture( "GFX\\map\\dirtymetal.jpg" ) );EntityShininess( sphere,.6f );
	int floor=grid( 24,12,6 );
	EntityTexture( floor,LoadTexture( "GFX\\map\\concretefloor.jpg" ) );
}

// 2: a static mesh, the same boned NPC at two animation times, an .x mesh.
static void page2(){
	AmbientLight( 90,90,90 );
	cam=CreateCamera();
	PositionEntity( cam,0,1.1f,-4.4f );CameraClsColor( cam,40,44,52 );
	int light=CreateLight( 1 );
	RotateEntity( light,30,35,0 );

	int statue=LoadMesh( "GFX\\npcs\\173_2.b3d" );
	CHECK( statue );
	fit( statue,2 );PositionEntity( statue,-2.6f,0,0 );RotateEntity( statue,0,20,0 );
	for( int k=0;k<2;++k ){
		int npc=LoadAnimMesh( "GFX\\npcs\\classd.b3d" );
		CHECK( npc );
		fit( npc,1.8f );PositionEntity( npc,-.9f+k*1.4f,0,0 );
		SetAnimTime( npc,k ? 250 : 1 );
	}
	int door=LoadMesh( "GFX\\map\\Door01.x" );
	CHECK( door );
	fit( door,2.1f );PositionEntity( door,2.6f,0,.5f );RotateEntity( door,0,25,0 );
	int floor=grid( 8,12,6 );
	EntityTexture( floor,LoadTexture( "GFX\\map\\concretefloor.jpg" ) );
}

// 3: a lightmapped room mesh as the loader sets it up (texture x2 times lightmap on the second coordinate
// set), and the layer blends side by side.
static void page3(){
	AmbientLight( 255,255,255 );
	int room=LoadMesh( "GFX\\map\\173_2.b3d" );
	CHECK( room );
	float x0=1e9f,x1=-1e9f,y0=1e9f,y1=-1e9f,z0=1e9f,z1=-1e9f;
	for( int k=1;k<=CountSurfaces( room );++k ){
		int s=GetSurface( room,k );
		for( int v=0;v<CountVertices( s );++v ){
			x0=fminf( x0,VertexX( s,v ) );x1=fmaxf( x1,VertexX( s,v ) );
			y0=fminf( y0,VertexY( s,v ) );y1=fmaxf( y1,VertexY( s,v ) );
			z0=fminf( z0,VertexZ( s,v ) );z1=fmaxf( z1,VertexZ( s,v ) );
		}
	}
	log( "room: "+std::to_string( CountSurfaces( room ) )+" surfaces, x "+std::to_string( x0 )+".."+std::to_string( x1 )+
		" y "+std::to_string( y0 )+".."+std::to_string( y1 )+" z "+std::to_string( z0 )+".."+std::to_string( z1 ) );
	cam=CreateCamera();
	CameraViewport( cam,0,0,520,600 );CameraClsColor( cam,0,0,0 );
	CameraRange( cam,(y1-y0)*.01f,(x1-x0+z1-z0)*2 );
	PositionEntity( cam,x0+(x1-x0)*.5f,y0+(y1-y0)*.5f,z0+(z1-z0)*.1f );

	//the panel: a camera far away from the room, five quads. The lightmap is a spot of light on the second
	//coordinate set, which covers the quad once; the first set repeats the texture twice
	int spot=CreateTexture( 64,64,1 ),buf=TextureBuffer( spot );
	LockBuffer( buf );
	for( int y=0;y<64;++y ) for( int x=0;x<64;++x ){
		int v=int( 255*fmaxf( 0,1-hypotf( x-31.5f,y-31.5f )/32 ) );
		WritePixelFast( x,y,int( 0xff000000|v<<16|v*9/10<<8|v*7/10 ),buf );
	}
	UnlockBuffer( buf );
	TextureCoords( spot,1 );
	int pcam=CreateCamera();
	CameraViewport( pcam,520,0,280,600 );CameraClsColor( pcam,30,30,40 );CameraProjMode( pcam,2 );CameraZoom( pcam,.306f );
	PositionEntity( pcam,0,100000,0 );
	for( int k=0;k<5;++k ){
		int q=quad( 0,0,5,2.1f,2.1f ),s=GetSurface( q,1 );
		EntityParent( q,pcam,0 );PositionEntity( q,0,5.2f-k*2.6f,5 );
		EntityFX( q,1 );
		VertexTexCoords( s,1,2,0 );VertexTexCoords( s,2,0,2 );VertexTexCoords( s,3,2,2 );
		VertexTexCoords( s,0,0,0,1,1 );VertexTexCoords( s,1,1,0,1,1 );VertexTexCoords( s,2,0,1,1,1 );VertexTexCoords( s,3,1,1,1,1 );
		int base=LoadTexture( "GFX\\map\\metalpanels2.jpg" );
		if( k==0 ) EntityTexture( q,base );
		if( k==1 ) EntityTexture( q,spot );
		if( k>=2 ){ EntityTexture( q,spot,0,0 );EntityTexture( q,base,0,1 ); }
		if( k==3 ) TextureBlend( base,3 );
		if( k==4 ) TextureBlend( base,5 );
	}
}

// 4: alpha and additive sprites over and behind geometry, a masked texture, a vertex coloured full bright mesh.
static void page4(){
	AmbientLight( 110,110,110 );
	cam=CreateCamera();
	PositionEntity( cam,0,1.6f,-6 );RotateEntity( cam,8,0,0 );CameraClsColor( cam,50,60,80 );
	int light=CreateLight( 1 );
	RotateEntity( light,35,-30,0 );
	int floor=grid( 8,14,7 );
	EntityTexture( floor,LoadTexture( "GFX\\map\\concretefloor.jpg" ) );
	int metal=LoadTexture( "GFX\\map\\dirtymetal.jpg" );
	for( int k=0;k<2;++k ){
		int cube=CreateCube();
		PositionEntity( cube,-2.6f+k*2.6f,1,1 );RotateEntity( cube,0,20,0 );EntityTexture( cube,metal );
	}

	//alpha blended: one in front of the left cube, one half behind it
	int blood=LoadTexture( "GFX\\bloodsprite.png",1+2 );
	int s1=CreateSprite();
	PositionEntity( s1,-2.6f,1.2f,-.6f );ScaleSprite( s1,.9f,.9f );EntityTexture( s1,blood );
	int s2=CreateSprite();
	PositionEntity( s2,-1.2f,1.6f,2.4f );ScaleSprite( s2,1.3f,1.3f );EntityTexture( s2,blood );
	//additive: a light flare in front of the right cube, one behind its edge
	int flare=LoadTexture( "GFX\\light1.jpg",1 );
	int s3=CreateSprite();
	PositionEntity( s3,.3f,1.5f,-.4f );ScaleSprite( s3,.9f,.9f );EntityTexture( s3,flare );EntityBlend( s3,3 );
	int s4=CreateSprite();
	PositionEntity( s4,1.5f,2.1f,2.4f );ScaleSprite( s4,1.2f,1.2f );EntityTexture( s4,flare );EntityBlend( s4,3 );

	//masked: black is cut out, the cube behind shows through, edges stay hard
	int masked=quad( 2.9f,1.3f,-.2f,2.2f,2.2f );
	EntityFX( masked,1+16 );RotateEntity( masked,0,-20,0 );
	EntityTexture( masked,LoadTexture( "GFX\\ButtonDown.png",1+4 ) );
	int behind=CreateCube();
	PositionEntity( behind,3.4f,.6f,2 );ScaleEntity( behind,.6f,.6f,.6f );EntityTexture( behind,metal );

	//vertex colours, full bright
	int vc=grid( 6,2.4f,1 ),s=GetSurface( vc,1 );
	for( int v=0;v<CountVertices( s );++v ){
		float h=v%7/6.0f*6.2832f,f=1-v/7/6.0f*.8f;
		VertexColor( s,v,255*f*(.5f+.5f*cosf( h )),255*f*(.5f+.5f*cosf( h-2.094f )),255*f*(.5f+.5f*cosf( h+2.094f )) );
	}
	EntityFX( vc,1+2 );RotateEntity( vc,-90,0,0 );PositionEntity( vc,-4.2f,2.9f,2 );
}

// 5: linear fog over a row of cubes (one of them told to ignore it), and a second camera's viewport, in wireframe.
static void page5(){
	AmbientLight( 100,100,100 );
	cam=CreateCamera();
	PositionEntity( cam,0,1.7f,-3 );RotateEntity( cam,6,0,0 );
	CameraClsColor( cam,120,130,150 );CameraFogColor( cam,120,130,150 );CameraFogMode( cam,1 );CameraFogRange( cam,3,34 );CameraRange( cam,.1f,60 );
	int light=CreateLight( 1 );
	RotateEntity( light,40,30,0 );
	int floor=grid( 16,80,40 );
	EntityTexture( floor,LoadTexture( "GFX\\map\\concretefloor.jpg" ) );
	int metal=LoadTexture( "GFX\\map\\dirtymetal.jpg" );
	for( int k=0;k<10;++k ) for( int side=-1;side<=1;side+=2 ){
		int cube=CreateCube();
		PositionEntity( cube,side*2.2f,1,k*4 );EntityTexture( cube,metal );
	}
	int pink=CreateCube();
	PositionEntity( pink,0,1,30 );EntityTexture( pink,metal );EntityFX( pink,8 );EntityColor( pink,255,160,160 );
	inset=CreateCamera();
	CameraViewport( inset,540,20,240,180 );CameraClsColor( inset,0,0,40 );CameraRange( inset,.1f,200 );
	PositionEntity( inset,9,9,-4 );PointEntity( inset,pink );
	CameraProjMode( inset,0 );
}

static const char *titles[PAGES]={
	"1: lit textured cube and sphere, point light (the small sphere), ambient",
	"2: static .b3d, boned NPC at animation time 1 and 250, .x mesh",
	"3: lightmapped room (texture x2 * lightmap)    layers: base / lightmap / multiply / add / multiply 2x",
	"4: alpha and additive sprites with depth, masked texture, vertex colours",
	"5: linear fog (the pink cube ignores it), second camera viewport in wireframe"
};

static void build( int page ){
	ClearWorld();
	inset=0;
	if( page==0 ) page1();else if( page==1 ) page2();else if( page==2 ) page3();else if( page==3 ) page4();else page5();
}

static void draw( int page ){
	RenderWorld();
	if( inset ){
		CameraProjMode( cam,0 );CameraProjMode( inset,1 );
		WireFrame( 1 );
		RenderWorld();
		WireFrame( 0 );
		CameraProjMode( cam,1 );CameraProjMode( inset,0 );
		Color( 255,255,0 );Rect( 539,19,242,182,0 );
	}
	//2D over the 3D frame
	Color( 0,0,0 );Rect( 0,0,StringWidth( titles[page] )+16,22,1 );
	Color( 255,255,255 );Text( 8,4,titles[page] );
	Color( 255,255,0 );Text( 8,580,"triangles: "+std::to_string( TrisRendered() ) );
	CHECK( !glGetError() );
}

static void program(){
	AppTitle( "scene_test" );
	Graphics3D( 800,600,0,2 );
	SetBuffer( BackBuffer() );

	numericTests();
	log( "numeric tests passed" );

	int page=0;
	build( page );
	while( !KeyHit( 1 ) ){
		if( KeyHit( 57 ) ) build( page=(page+1)%PAGES );
		draw( page );
		Flip();
	}

	scaledTests();
	log( "scaled window tests passed" );
	passed=true;
}

int main( int argc,char **argv ){
	fs::create_directories( dir );
	bool self_test=!getenv( "BB_AUTOMATION" );
	auto shot=[]( int k ){ return std::string( dir )+"/page"+std::to_string( k )+".png"; };
	if( self_test ){
		std::ofstream script( std::string( dir )+"/script.txt" );
		script<<"# written by scene_test\n";
		for( int k=1;k<=PAGES;++k ){
			script<<"frames 4\nshot "<<shot( k )<<"\nkey "<<(k<PAGES ? 57 : 1)<<" tap\n";
			remove( shot( k ).c_str() );
		}
		script<<"frames 100\n";
		script.close();
		_putenv( "BB_AUTOMATION=build/scene_test/script.txt" );
	}
	int rc=bbRun( argc,argv,program );
	if( !self_test ) return rc;

	bool ok=rc==0 && passed;
	for( int k=1;k<=PAGES;++k ) ok=ok && fs::exists( shot( k ) );
	printf( ok ? "scene_test: PASS\n" : "scene_test: FAIL\n" );
	return ok ? 0 : 1;
}
