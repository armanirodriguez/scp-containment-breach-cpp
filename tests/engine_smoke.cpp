// Engine regression check: one scene that uses the engine the way the game does - a room with the game's
// four texture layers (ambient, bump, lightmap on the second coordinate set, diffuse), an animated boned
// NPC, .x models, sprites, fog, a point light, a sliding sphere collider, picks, a security camera copied
// from the back buffer into a texture, a 2D HUD over the 3D frame, a sound and a stream, file and bank IO,
// and a texture replaced by a mod (a temporary mods/test, removed again).
// Whatever has a number is asserted; the rest is in build/engine_smoke/scene.png.
// Run from the repo root: prints "engine_smoke: PASS" and exits 0.
// With BB_AUTOMATION already set that script is used instead (escape ends the scene).
#include "bbapi.h"
#include "bbrun.h"
#include "userlibs.h"

#include <filesystem>
#include <fstream>
#include <string>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

namespace fs=std::filesystem;

#define CHECK( x ) do{ if( !(x) ) bbFatal( std::string( "engine_smoke FAILED: " )+#x+" (line "+std::to_string( __LINE__ )+")" ); }while(0)

static void close_( int line,const char *what,float a,float b,float tol ){
	if( fabsf( a-b )<=tol ) return;
	char buf[300];
	sprintf( buf,"engine_smoke FAILED (line %d): %s is %g, expected %g",line,what,a,b );
	bbFatal( buf );
}
#define CLOSE( a,b,tol ) close_( __LINE__,#a,a,b,tol )

static void log( const std::string &t ){ DebugLog( "engine_smoke: "+t ); }

static const char *shot="build/engine_smoke/scene.png";
static const int HIT_PLAYER=1,HIT_MAP=2;
static const int MAGENTA=0xff00ff,YELLOW=0xffff00;
static bool passed;

static int rgb( int x,int y,int buffer ){ return ReadPixel( x,y,buffer ) & 0xffffff; }

//---------------------------------------------------------------- files and banks
static void fileAndBankIO(){
	const std::string name="build\\engine_smoke\\io.dat";
	int bank=CreateBank( 16 );
	PokeInt( bank,0,0x12345678 );PokeFloat( bank,4,-2.5f );PokeShort( bank,8,65535 );PokeByte( bank,10,200 );
	CHECK( BankSize( bank )==16 && PeekInt( bank,0 )==0x12345678 && PeekFloat( bank,4 )==-2.5f );
	CHECK( PeekShort( bank,8 )==65535 && PeekByte( bank,10 )==200 && PeekByte( bank,0 )==0x78 );

	int f=WriteFile( name );
	CHECK( f );
	WriteInt( f,-7 );WriteFloat( f,1.5f );WriteString( f,"room2closets" );WriteLine( f,"a line" );
	WriteByte( f,255 );WriteShort( f,40000 );
	CHECK( WriteBytes( bank,f,0,16 )==16 );
	CloseFile( f );
	CHECK( FileType( name )==1 && FileSize( name )==4+4+(4+12)+(6+2)+1+2+16 );

	int back=CreateBank( 4 );
	ResizeBank( back,16 );
	f=ReadFile( name );
	CHECK( f );
	CHECK( ReadInt( f )==-7 && ReadFloat( f )==1.5f && ReadString( f )=="room2closets" && ReadLine( f )=="a line" );
	CHECK( ReadByte( f )==255 && ReadShort( f )==40000 && !Eof( f ) );
	CHECK( ReadBytes( back,f,0,16 )==16 && Eof( f ) );
	CloseFile( f );
	for( int k=0;k<16;++k ) CHECK( PeekByte( back,k )==PeekByte( bank,k ) );
	FreeBank( bank );FreeBank( back );
	DeleteFile( name );
	CHECK( FileType( name )==0 );

	//the game's own data, addressed the way the game does
	CHECK( FileType( "GFX\\map" )==2 && FileType( "Data\\rooms.ini" )==1 );
	f=OpenFile( "Data\\rooms.ini" );
	CHECK( f );
	bool section=false;
	while( !Eof( f ) && !section ) section=Left( Trim( ReadLine( f ) ),1 )=="[";
	CloseFile( f );
	CHECK( section );
	log( "file and bank IO ok" );
}

//---------------------------------------------------------------- the mod overlay
// Returns the floor texture, which mods/test replaces: magenta and yellow squares instead of concrete.
static int modOverlay(){
	const std::string name="GFX\\map\\concretefloor.jpg";
	int t=LoadTexture( name );
	CHECK( t );
	int before=rgb( 8,8,TextureBuffer( t ) );
	CHECK( before!=MAGENTA );
	FreeTexture( t );

	int img=CreateImage( 256,256 );
	SetBuffer( ImageBuffer( img ) );
	for( int y=0;y<4;++y ) for( int x=0;x<4;++x ){
		if( (x^y)&1 ) Color( 255,255,0 );else Color( 255,0,255 );
		Rect( x*64,y*64,64,64 );
	}
	Color( 0,0,0 );
	for( int k=0;k<4;++k ) Text( 32+(k&1)*128,32+(k>>1)*128,"MOD",1,1 );
	SetBuffer( BackBuffer() );
	//a .bmp by content: the loaders go by what is in the file, not by its extension
	CHECK( SaveImage( img,"mods\\test\\"+name ) );
	FreeImage( img );

	t=LoadTexture( name );
	CHECK( t && TextureWidth( t )==256 );
	CHECK( rgb( 8,8,TextureBuffer( t ) )==MAGENTA && rgb( 72,8,TextureBuffer( t ) )==YELLOW );
	log( "mod overlay ok: "+name+" comes from mods/test" );
	return t;
}

//---------------------------------------------------------------- the room
// An 8 x 8 grid on a face: corner o, edges a (u) and b (v), seen from the side a x b points to.
// Coordinate set 0 tiles the texture, set 1 runs 0..1 over the face for the lightmap.
static void face( int s,float ox,float oy,float oz,float ax,float ay,float az,float bx,float by,float bz,float tu,float tv ){
	const int n=8;
	float nx=ay*bz-az*by,ny=az*bx-ax*bz,nz=ax*by-ay*bx,l=sqrtf( nx*nx+ny*ny+nz*nz );
	int first=CountVertices( s );
	for( int j=0;j<=n;++j ) for( int i=0;i<=n;++i ){
		float u=float( i )/n,v=float( j )/n;
		int k=AddVertex( s,ox+ax*u+bx*v,oy+ay*u+by*v,oz+az*u+bz*v );
		VertexTexCoords( s,k,u*tu,v*tv,0,0 );
		VertexTexCoords( s,k,u,v,0,1 );
		VertexNormal( s,k,nx/l,ny/l,nz/l );
		VertexColor( s,k,255,255,255 );
	}
	for( int j=0;j<n;++j ) for( int i=0;i<n;++i ){
		int k=first+j*(n+1)+i;
		AddTriangle( s,k,k+1,k+n+1 );AddTriangle( s,k+n+2,k+n+1,k+1 );
	}
}

// The brush LoadRMesh in MapSystem.bb builds: ambient colour, bump, lightmap, diffuse.
static int roomSurface( int mesh,int ambient,const std::string &bump_file,int lightmap,int diffuse ){
	int bump=LoadTexture( bump_file );
	CHECK( bump );
	TextureBlend( bump,6 );
	TextureBumpEnvMat( bump,0,0,-.012f );TextureBumpEnvMat( bump,0,1,-.012f );
	TextureBumpEnvMat( bump,1,0,.012f );TextureBumpEnvMat( bump,1,1,.012f );
	TextureBumpEnvOffset( bump,.5f );TextureBumpEnvScale( bump,1 );
	TextureBlend( diffuse,5 );
	int brush=CreateBrush();
	BrushTexture( brush,ambient,0,0 );BrushTexture( brush,bump,0,1 );
	BrushTexture( brush,lightmap,0,2 );BrushTexture( brush,diffuse,0,3 );
	int s=CreateSurface( mesh,brush );
	FreeBrush( brush );
	return s;
}

// x -3..3, y 0..3, z -4..4, seen from inside. Returns the invisible copy the game collides and picks with.
static int buildRoom( int floor_tex ){
	int ambient=CreateTexture( 2,2,257 );
	TextureBlend( ambient,5 );
	SetBuffer( TextureBuffer( ambient ) );
	ClsColor( 28,28,34 );Cls();
	SetBuffer( BackBuffer() );

	//a lightmap: one warm pool of light per face
	int lm=CreateTexture( 64,64,1 ),buf=TextureBuffer( lm );
	LockBuffer( buf );
	for( int y=0;y<64;++y ) for( int x=0;x<64;++x ){
		float d=sqrtf( (x-31.5f)*(x-31.5f)+(y-31.5f)*(y-31.5f) )/32,f=d<1 ? (1-d)*(1-d) : 0;
		WritePixelFast( x,y,0xff000000|int( 150*f )<<16|int( 135*f )<<8|int( 110*f ),buf );
	}
	UnlockBuffer( buf );
	TextureCoords( lm,1 );TextureBlend( lm,3 );

	int wall_tex=LoadTexture( "GFX\\map\\concretewall.jpg" );
	CHECK( wall_tex );

	int room=CreateMesh();
	int s=roomSurface( room,ambient,"GFX\\map\\concretefloorbump.jpg",lm,floor_tex );
	face( s,-3,0,4, 6,0,0, 0,0,-8, 3,4 );			//floor
	s=roomSurface( room,ambient,"GFX\\map\\concretewallbump.jpg",lm,wall_tex );
	face( s,-3,3,-4, 6,0,0, 0,0,8, 3,4 );			//ceiling
	face( s,3,3,4, 0,0,-8, 0,-3,0, 4,1.5f );		//x=3
	face( s,-3,3,-4, 0,0,8, 0,-3,0, 4,1.5f );		//x=-3
	face( s,-3,3,4, 6,0,0, 0,-3,0, 3,1.5f );		//z=4
	face( s,3,3,-4, -6,0,0, 0,-3,0, 3,1.5f );		//z=-4
	EntityFX( room,3 );
	CHECK( CountSurfaces( room )==2 && CountTriangles( GetSurface( room,2 ) )==5*128 );
	CLOSE( MeshWidth( room ),6,1e-4f );CLOSE( MeshHeight( room ),3,1e-4f );CLOSE( MeshDepth( room ),8,1e-4f );

	int coll=CopyMesh( room );
	EntityAlpha( coll,0 );
	EntityType( coll,HIT_MAP );
	EntityPickMode( coll,2 );
	return coll;
}

//---------------------------------------------------------------- collisions and picks
static void collisionsAndPicks( int coll,int crate,int cam ){
	//the player: a sphere of radius .3 that falls onto the floor, then walks into the x=3 wall and slides along it
	int player=CreatePivot();
	EntityRadius( player,.3f );
	EntityType( player,HIT_PLAYER );
	Collisions( HIT_PLAYER,HIT_MAP,2,2 );
	PositionEntity( player,-1,1,2.5f );
	ResetEntity( player );
	for( int k=0;k<30;++k ){ TranslateEntity( player,0,-.1f,0 );UpdateWorld(); }
	CLOSE( EntityY( player ),.3f,.01f );CLOSE( EntityX( player ),-1,.001f );CLOSE( EntityZ( player ),2.5f,.001f );
	CHECK( CountCollisions( player )==1 && CollisionEntity( player,1 )==coll && EntityCollided( player,HIT_MAP )==coll );
	CLOSE( CollisionNY( player,1 ),1,.001f );CLOSE( CollisionY( player,1 ),0,.01f );

	bool wall=false;
	for( int k=0;k<60;++k ){
		TranslateEntity( player,.1f,-.05f,-.04f );
		UpdateWorld();
		for( int c=1;c<=CountCollisions( player );++c ) wall=wall || CollisionNX( player,c )<-.99f;
	}
	//without the wall it would be at x=5; along the wall nothing holds it back
	CLOSE( EntityX( player ),2.7f,.01f );CLOSE( EntityZ( player ),.1f,.01f );CLOSE( EntityY( player ),.3f,.01f );
	CHECK( wall );
	char buf[100];
	sprintf( buf,"collider slid to %.4f,%.4f,%.4f",EntityX( player ),EntityY( player ),EntityZ( player ) );
	log( buf );

	//a line against the wall
	CHECK( LinePick( 0,1.5f,0, 10,0,0 )==coll && PickedEntity()==coll );
	CLOSE( PickedX(),3,.001f );CLOSE( PickedY(),1.5f,.001f );CLOSE( PickedZ(),0,.001f );
	CLOSE( PickedNX(),-1,.001f );CLOSE( PickedTime(),.3f,.001f );
	CHECK( !LinePick( 0,1.5f,0, 2,0,0 ) );

	//the crate is a cube from 1.1,0,-2.1 to 2.1,1,-1.1; eye looks along +z at it
	int eye=CreatePivot();
	PositionEntity( eye,1.6f,.5f,-3.5f );
	CHECK( EntityPick( eye,10 )==crate );
	CLOSE( PickedZ(),-2.1f,.001f );CLOSE( PickedNZ(),-1,.001f );
	CHECK( !EntityPick( eye,1 ) );
	int behind=CreatePivot(),beside=CreatePivot();
	PositionEntity( behind,1.6f,.5f,0 );PositionEntity( beside,-1,.5f,0 );
	CHECK( !EntityVisible( eye,behind ) && EntityVisible( eye,beside ) );
	CameraProject( cam,1.6f,1,-1.6f );
	CHECK( CameraPick( cam,ProjectedX(),ProjectedY() )==crate );
	CLOSE( PickedY(),1,.01f );
	FreeEntity( eye );FreeEntity( behind );FreeEntity( beside );
	log( "collisions and picks ok" );
}

//---------------------------------------------------------------- animation
static float spread( int e ){
	float t=fabsf( EntityX( e,1 ) )+fabsf( EntityY( e,1 ) )+fabsf( EntityZ( e,1 ) );
	for( int k=1;k<=CountChildren( e );++k ) t+=spread( GetChild( e,k ) );
	return t;
}

static void program(){
	AppTitle( "engine_smoke" );
	Graphics3D( 800,600,0,2 );
	SetBuffer( BackBuffer() );
	CHECK( GraphicsWidth()==800 && GraphicsHeight()==600 );

	fileAndBankIO();

	//---- sound: a looping sample and a stream, as the game plays its effects and its music
	CHECK( FileType( "SFX\\Step\\Step1.ogg" )==1 && FileType( "SFX\\Music\\Menu.ogg" )==1 );
	FSOUND_Init( 44100,64,0 );
	int snd=LoadSound( "SFX\\Step\\Step1.ogg" ),chn=0,stream=0,stream_chn=0;
	if( snd ){
		LoopSound( snd );
		chn=PlaySound( snd );
		ChannelVolume( chn,.5f );ChannelPan( chn,-.5f );
		stream=FSOUND_Stream_Open( "SFX\\Music\\Menu.ogg",2,0 );
		CHECK( stream );
		stream_chn=FSOUND_Stream_Play( -1,stream );
		FSOUND_SetVolume( stream_chn,128 );
		CHECK( ChannelPlaying( chn ) && FSOUND_IsPlaying( stream_chn ) );
	}else{
		log( "NO AUDIO DEVICE - sound checks skipped" );
	}

	//---- the scene
	int coll=buildRoom( modOverlay() );

	AmbientLight( 70,70,80 );
	int light=CreateLight( 2 );
	PositionEntity( light,0,2.6f,0 );LightRange( light,5 );LightColor( light,255,230,190 );
	int flare=LoadSprite( "GFX\\light1.jpg",1 );
	CHECK( flare );
	PositionEntity( flare,0,2.6f,0 );ScaleSprite( flare,.45f,.45f );EntityBlend( flare,3 );EntityFX( flare,1+8 );

	int cam=CreateCamera();
	PositionEntity( cam,-2.6f,1.9f,-3.6f );RotateEntity( cam,12,-38,0 );
	CameraRange( cam,.05f,60 );
	CameraFogMode( cam,1 );CameraFogRange( cam,1,13 );CameraFogColor( cam,8,8,12 );CameraClsColor( cam,8,8,12 );

	int npc=LoadAnimMesh( "GFX\\npcs\\classd.b3d" );
	CHECK( npc && AnimLength( npc )==554 && CountChildren( npc )>0 );
	float k=1.8f/MeshHeight( npc );
	ScaleEntity( npc,k,k,k );PositionEntity( npc,-.4f,0,.4f );RotateEntity( npc,0,-35,0 );
	SetAnimTime( npc,1 );
	float pose1=spread( npc );
	SetAnimTime( npc,250 );
	CHECK( AnimTime( npc )==250 && fabsf( spread( npc )-pose1 )>.05f );

	int keypad=LoadMesh( "GFX\\map\\ButtonCode.x" );
	CHECK( keypad && CountSurfaces( keypad )==1 && CountTriangles( GetSurface( keypad,1 ) )==172 );
	CLOSE( MeshWidth( keypad ),2.76401f,1e-4f );CLOSE( MeshHeight( keypad ),5.04473f,1e-4f );
	ScaleEntity( keypad,.14f,.14f,.14f );PositionEntity( keypad,-.2f,1.4f,3.9f );
	int door=LoadMesh( "GFX\\map\\Door01.x" );
	CHECK( door );
	k=2.1f/MeshHeight( door );
	ScaleEntity( door,k,k,k );PositionEntity( door,-1.6f,0,3.95f );

	int crate=CreateCube();
	ScaleEntity( crate,.5f,.5f,.5f );PositionEntity( crate,1.6f,.5f,-1.6f );
	int metal=LoadTexture( "GFX\\map\\dirtymetal.jpg" );
	CHECK( metal );
	EntityTexture( crate,metal );
	EntityType( crate,HIT_MAP );EntityPickMode( crate,2 );

	//a decal as the game makes them: a sprite lying on the floor
	int decal=LoadSprite( "GFX\\decal1.png",1+2 );
	CHECK( decal );
	SpriteViewMode( decal,2 );RotateEntity( decal,90,0,0 );PositionEntity( decal,-.9f,.01f,-1.5f );ScaleSprite( decal,.6f,.6f );

	//the security camera and its monitor on the x=3 wall (UpdateSecurityCams in MapSystem.bb)
	int screen=CreateTexture( 256,256,1+256 );
	int monitor=CreateMesh();
	face( CreateSurface( monitor ),2.95f,2.3f,1.4f, 0,0,-1.6f, 0,-1.2f,0, 1,1 );
	EntityTexture( monitor,screen );EntityFX( monitor,1+8 );
	int cam2=CreateCamera();
	PositionEntity( cam2,2.5f,2.6f,3.5f );PointEntity( cam2,npc );TurnEntity( cam2,-12,0,0 );
	CameraViewport( cam2,0,0,256,256 );CameraRange( cam2,.05f,60 );
	HideEntity( cam2 );

	collisionsAndPicks( coll,crate,cam );

	//---- the HUD
	int font=LoadFont( "GFX\\font\\cour\\Courier New.ttf",18 );
	CHECK( font );
	SetFont( font );
	CHECK( FontHeight()==18 && StringWidth( "Hello" )==50 );
	int meter=LoadImage( "GFX\\BlinkMeter.jpg" ),icon=LoadImage( "GFX\\BlinkIcon.png" );
	CHECK( meter && icon && ImageWidth( meter )>0 && ImageWidth( icon )>0 );

	int frame=0;
	do{
		SetAnimTime( npc,236+frame%24 );
		UpdateWorld();

		HideEntity( cam );ShowEntity( cam2 );
		RenderWorld();
		int seen[3];
		if( !frame ) for( int n=0;n<3;++n ) seen[n]=rgb( 40+n*80,128,BackBuffer() );
		CopyRect( 0,0,256,256,0,0,BackBuffer(),TextureBuffer( screen ) );
		HideEntity( cam2 );ShowEntity( cam );
		if( !frame ){
			//what the security camera drew is in the texture, the same way up, and it is not just the clear colour
			for( int n=0;n<3;++n ) CHECK( rgb( 40+n*80,128,TextureBuffer( screen ) )==seen[n] );
			CHECK( seen[0]!=seen[1] || seen[1]!=seen[2] );
		}

		RenderWorld();
		CHECK( TrisRendered()>1000 );

		Color( 0,0,0 );Rect( 0,0,800,26 );
		Color( 255,255,255 );
		Text( 8,4,"engine_smoke   frame "+std::to_string( frame )+"   triangles "+std::to_string( TrisRendered() ) );
		Text( 400,560,"floor texture: mods/test override",1 );
		int x=80,y=555;
		Rect( x,y,204,20,0 );
		for( int n=0;n<14;++n ) DrawImage( meter,x+3+10*n,y+3 );
		Color( 0,0,0 );Rect( x-50,y,30,30 );
		DrawImage( icon,x-50,y );
		if( !frame ){
			CHECK( rgb( 700,10,BackBuffer() )==0 && rgb( x,y,BackBuffer() )==0xffffff );
			DrawBlock( meter,300,300 );
			CHECK( rgb( 302,302,BackBuffer() )==rgb( 2,2,ImageBuffer( meter ) ) );
			//the 3D frame is under the HUD: the monitor shows a picture, the floor shows the mod's colours
			CameraProject( cam,2.95f,1.7f,.6f );
			CHECK( rgb( ProjectedX(),ProjectedY(),BackBuffer() )!=0x08080c );
			CameraProject( cam,.25f,0,-1.75f );	//the middle of one of the mod texture's squares
			int c=rgb( ProjectedX(),ProjectedY(),BackBuffer() ),r=c>>16,g=c>>8&255,b=c&255;
			CHECK( r>60 && (g<r/3 || b<r/3) );	//magenta or yellow, not concrete grey
		}else{
			Flip();
		}
	}while( ++frame && !KeyHit( 1 ) );

	if( snd ){
		CHECK( ChannelPlaying( chn ) && FSOUND_IsPlaying( stream_chn ) );
		StopChannel( chn );
		FSOUND_Stream_Stop( stream );FSOUND_Stream_Close( stream );
		CHECK( !ChannelPlaying( chn ) && !FSOUND_IsPlaying( stream_chn ) );
		FreeSound( snd );
	}
	FreeFont( font );
	passed=true;
}

int main( int argc,char **argv ){
	if( fs::exists( "mods/test" ) ){
		printf( "engine_smoke: mods/test exists; this test needs that name for itself\n" );
		return 1;
	}
	bool had_mods=fs::exists( "mods" );
	fs::create_directories( "mods/test/GFX/map" );
	fs::create_directories( "build/engine_smoke" );

	bool self_test=!getenv( "BB_AUTOMATION" );
	if( self_test ){
		remove( shot );
		std::ofstream( "build/engine_smoke/script.txt" )<<"# written by engine_smoke\nframes 8\nshot "<<shot<<"\nkey 1 tap\nframes 100\n";
		_putenv( "BB_AUTOMATION=build/engine_smoke/script.txt" );
	}
	int rc=bbRun( argc,argv,program );

	fs::remove_all( "mods/test" );
	if( !had_mods ) fs::remove( "mods" );	//only goes if it is empty

	bool ok=rc==0 && passed && (!self_test || fs::exists( shot ));
	printf( ok ? "engine_smoke: PASS\n" : "engine_smoke: FAIL\n" );
	return ok ? 0 : 1;
}
