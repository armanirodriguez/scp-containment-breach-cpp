// Links against the whole engine API and checks the parts that need no window contents:
// strings, banks, the random generator, files, the mod overlay, the .x mesh reader, and what a bad handle does.
// Run from the repo root: build\bin\link_check.exe
#include "bbapi.h"
#include "bbpath.h"
#include "bbrun.h"
#include "../engine/lang/bblang.h"	//bbErrorLog(): what the game's ErrorLog() is

#include <direct.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK( x ) do{ if( !(x) ) bbFatal( std::string( "link_check FAILED: " )+#x ); }while(0)

static int triangles( int mesh ){
	int n=0;
	for( int k=1;k<=CountSurfaces( mesh );++k ) n+=CountTriangles( GetSurface( mesh,k ) );
	return n;
}

static bool debug_mode;	//-debug: a failed check ends the program instead of being logged

//the newest ErrorLog() entry is msg (taken off the log)
static bool logged( const char *msg ){
	return bbErrorLog()==msg;
}

//Outside debug mode a bad handle or index is logged as "<Command>: <reason>" and the command skipped with a
//zero result - the behaviour of the runtime the game shipped with, which the game reads back with ErrorLog().
static void badHandles(){
	CHECK( bbErrorLog()=="" );	//nothing so far

	//streams, files, directories
	CHECK( ReadLine( 0 )=="" && logged( "ReadLine: Stream does not exist" ) );
	CHECK( ReadInt( 0 )==0 && logged( "ReadInt: Stream does not exist" ) );
	CHECK( Eof( 0 )==0 && logged( "Eof: Stream does not exist" ) );
	WriteLine( 0,"x" );
	CHECK( logged( "WriteLine: Stream does not exist" ) );
	CloseFile( 0 );
	CHECK( logged( "CloseFile: File does not exist" ) );
	int closed=ReadFile( "Data\\rooms.ini" );
	CloseFile( closed );
	CHECK( bbErrorLog()=="" );
	CloseFile( closed );	//closed twice
	CHECK( logged( "CloseFile: File does not exist" ) );
	int dir=ReadDir( "no such folder" );	//what the game does when "Map Creator\Maps" is missing
	CHECK( !dir && NextFile( dir )=="" && logged( "NextFile: Directory does not exist" ) );
	CloseDir( dir );
	CHECK( logged( "CloseDir: Directory does not exist" ) );

	//banks: the offset of the last byte touched must be inside (Poke only checks the first)
	int bank=CreateBank( 4 );
	PokeInt( bank,0,0x01020304 );
	CHECK( PeekInt( bank,1 )==0 && logged( "PeekInt: Offset out of range" ) );
	CHECK( PeekShort( bank,3 )==0 && logged( "PeekShort: Offset out of range" ) );
	PokeByte( bank,4,1 );
	CHECK( logged( "PokeByte: Offset out of range" ) );
	FreeBank( bank );
	CHECK( BankSize( bank )==0 && logged( "BankSize: bbBank does not exist" ) );
	FreeBank( bank );	//not checked at all
	FreeBank( 0 );
	CHECK( bbErrorLog()=="" );

	//entities
	int p=CreatePivot();
	int c=CreatePivot( p );
	CHECK( EntityX( c )==0 && bbErrorLog()=="" );	//a handle that has been looked up must still die with its entity
	FreeEntity( p );
	FreeEntity( c );	//went with its parent
	CHECK( logged( "FreeEntity: Entity does not exist" ) );
	CHECK( EntityX( c )==0 && logged( "EntityX: Entity does not exist" ) );
	FreeEntity( p );	//freed twice
	CHECK( logged( "FreeEntity: Entity does not exist" ) );
	FreeEntity( 0 );	//0 is fine
	CHECK( bbErrorLog()=="" );
	CHECK( EntityX( p )==0 && logged( "EntityX: Entity does not exist" ) );
	HideEntity( 0 );
	CHECK( logged( "HideEntity: Entity does not exist" ) );
	CHECK( EntityName( 0 )=="" && logged( "EntityName: Entity does not exist" ) );
	CHECK( !CopyEntity( 0 ) && logged( "CopyEntity: Entity does not exist" ) );
	CHECK( !CreatePivot( p ) && logged( "CreatePivot: Parent entity does not exist" ) );
	p=CreatePivot();
	PositionEntity( p,3,4,0 );
	CHECK( EntityDistance( 0,p )==0 && logged( "EntityDistance (src): Entity does not exist" ) );
	CHECK( EntityDistance( p,0 )==0 && logged( "EntityDistance (dest): Entity does not exist" ) );
	PointEntity( p,0 );
	CHECK( logged( "PointEntity (dest): Entity does not exist" ) );
	TFormPoint( 0,0,0,p,0 );	//0 is the world here
	CHECK( TFormedX()==3 && TFormedY()==4 && bbErrorLog()=="" );
	EntityTexture( p,0 );
	CHECK( logged( "EntityTexture: Entity is not a model" ) );
	CameraZoom( p,1 );
	CHECK( logged( "CameraZoom: Entity is not a camera" ) );

	//indices, parents, animation
	int cube=CreateCube();
	CHECK( !GetSurface( cube,0 ) && logged( "GetSurface: Surface Index out of range" ) );
	CHECK( !GetSurface( cube,2 ) && logged( "GetSurface: Surface Index out of range" ) );
	int surf=GetSurface( cube,1 );
	CHECK( surf && CountVertices( surf )==24 );
	CHECK( VertexX( surf,24 )==0 && logged( "VertexX: Vertex index out of range" ) );
	CHECK( VertexU( surf,0,2 )==0 && logged( "VertexU: Texture coordinate set out of range" ) );
	CHECK( CollisionX( cube,1 )==0 && logged( "CollisionX: Collision index out of range" ) );
	EntityTexture( cube,0 );
	CHECK( logged( "EntityTexture: Texture does not exist" ) );
	EntityParent( p,cube );
	EntityParent( cube,cube );
	CHECK( logged( "EntityParent: Entity cannot be parented to itself!" ) && !GetParent( cube ) );
	EntityParent( cube,p );	//its own child
	CHECK( logged( "EntityParent: Entity cannot be parented to itself!" ) && !GetParent( cube ) );
	SetAnimTime( cube,1 );
	CHECK( logged( "SetAnimTime: Entity has no animation" ) );
	Animate( cube );
	CHECK( logged( "Animate: Entity has no animation" ) );
	EntityType( cube,1000 );
	CHECK( logged( "EntityType: ID must be in the range 0...999" ) && GetEntityType( cube )==0 );

	//textures and brushes
	int tex=CreateTexture( 16,16 );
	FreeTexture( tex );
	FreeTexture( tex );
	CHECK( logged( "FreeTexture: Texture does not exist" ) );
	CHECK( TextureWidth( tex )==0 && logged( "TextureWidth: Texture does not exist" ) );
	CHECK( !TextureBuffer( 0 ) && logged( "TextureBuffer: Texture does not exist" ) );
	BrushColor( 0,1,2,3 );
	CHECK( logged( "BrushColor: Brush does not exist" ) );
	FreeTexture( 0 );	//0 is fine for both
	FreeBrush( 0 );
	CHECK( bbErrorLog()=="" );
	int brush=CreateBrush();
	FreeBrush( brush );
	FreeBrush( brush );
	CHECK( logged( "FreeBrush: Brush does not exist" ) );

	FreeEntity( cube );	//takes p along
	CHECK( bbErrorLog()=="" );

	//sounds: 0 is skipped in silence, another bad handle is reported
	FreeSound( 0 );
	LoopSound( 0 );
	SoundVolume( 0,1 );
	CHECK( !PlaySound( 0 ) && bbErrorLog()=="" );
	//channels: 0 does nothing. The original checked nothing else and went down on a value that never was a
	//channel; here that is reported.
	StopChannel( 0 );
	PauseChannel( 0 );
	ResumeChannel( 0 );
	ChannelPitch( 0,22050 );
	ChannelVolume( 0,1 );
	ChannelPan( 0,0 );
	CHECK( !ChannelPlaying( 0 ) && bbErrorLog()=="" );
	bank=CreateBank( 4 );	//a handle, but no sound, channel, image, buffer or font
	CHECK( !ChannelPlaying( bank ) && logged( "ChannelPlaying: Channel does not exist" ) );
	StopChannel( bank );
	CHECK( logged( "StopChannel: Channel does not exist" ) );
	ChannelVolume( bank,1 );
	CHECK( logged( "ChannelVolume: Channel does not exist" ) );
	CHECK( !PlaySound( bank ) && logged( "PlaySound: Sound does not exist" ) );
	if( int snd=LoadSound( "SFX\\Step\\Step1.ogg" ) ){	//0 without an audio device
		int chn=PlaySound( snd );
		CHECK( chn && ChannelPlaying( chn ) );
		FreeSound( snd );	//ends its channels; a channel that has ended stays a good handle
		CHECK( !ChannelPlaying( chn ) );
		StopChannel( chn );
		PauseChannel( chn );
		ResumeChannel( chn );
		ChannelPitch( chn,22050 );
		ChannelVolume( chn,.5f );
		ChannelPan( chn,-1 );
		CHECK( !ChannelPlaying( chn ) && bbErrorLog()=="" );
		FreeSound( snd );
		CHECK( logged( "FreeSound: Sound does not exist" ) );
		LoopSound( snd );
		CHECK( logged( "LoopSound: Sound does not exist" ) );
		SoundPitch( snd,22050 );
		CHECK( logged( "SoundPitch: Sound does not exist" ) );
		SoundVolume( snd,1 );
		CHECK( logged( "SoundVolume: Sound does not exist" ) );
		SoundPan( snd,0 );
		CHECK( logged( "SoundPan: Sound does not exist" ) );
		CHECK( !PlaySound( snd ) && logged( "PlaySound: Sound does not exist" ) );
	}

	//images: FreeImage alone is not checked
	int img=CreateImage( 8,4,2 );
	CHECK( ImageWidth( img )==8 && ImageBuffer( img,1 ) && bbErrorLog()=="" );
	CHECK( !ImageBuffer( img,2 ) && logged( "ImageBuffer: Image frame out of range" ) );
	DrawImage( img,0,0,-1 );
	CHECK( logged( "DrawImage: Image frame out of range" ) );
	CHECK( !ImagesCollide( img,0,0,0,img,0,0,2 ) && logged( "ImagesCollide (i2): Image frame out of range" ) );
	FreeImage( img );
	FreeImage( img );
	FreeImage( 0 );
	CHECK( bbErrorLog()=="" );
	CHECK( ImageWidth( img )==0 && logged( "ImageWidth: Image does not exist" ) );
	CHECK( ImageHeight( 0 )==0 && logged( "ImageHeight: Image does not exist" ) );
	CHECK( !ImageBuffer( 0 ) && logged( "ImageBuffer: Image does not exist" ) );
	CHECK( !CopyImage( 0 ) && logged( "CopyImage: Image does not exist" ) );
	DrawImage( 0,0,0 );
	CHECK( logged( "DrawImage: Image does not exist" ) );
	DrawBlockRect( bank,0,0,0,0,1,1 );
	CHECK( logged( "DrawBlockRect: Image does not exist" ) );
	MaskImage( 0,255,0,255 );
	CHECK( logged( "MaskImage: Image does not exist" ) );
	ResizeImage( 0,2,2 );
	CHECK( logged( "ResizeImage: Image does not exist" ) );
	CHECK( !ImagesOverlap( 0,0,0,0,0,0 ) && logged( "ImagesOverlap (i1): Image does not exist" ) );
	CHECK( !SaveImage( 0,"build/link_check.bmp" ) && logged( "SaveImage: Image does not exist" ) );

	//buffers: 0 is the current one where a buffer is optional
	int buffer=GraphicsBuffer();
	SetBuffer( 0 );
	CHECK( logged( "SetBuffer: Buffer does not exist" ) && GraphicsBuffer()==buffer );
	LockBuffer();
	UnlockBuffer();
	CHECK( ReadPixel( 0,0 )==ReadPixel( 0,0,buffer ) && bbErrorLog()=="" );
	LockBuffer( bank );
	CHECK( logged( "LockBuffer: Buffer does not exist" ) );
	UnlockBuffer( bank );
	CHECK( logged( "UnlockBuffer: Buffer does not exist" ) );
	CHECK( ReadPixel( 0,0,bank )==0 && logged( "ReadPixel: Buffer does not exist" ) );
	WritePixel( 0,0,-1,bank );
	CHECK( logged( "WritePixel: Buffer does not exist" ) );
	CopyRect( 0,0,1,1,0,0,bank,0 );
	CHECK( logged( "CopyRect (src): Buffer does not exist" ) );
	CopyRect( 0,0,1,1,0,0,0,bank );
	CHECK( logged( "CopyRect (dest): Buffer does not exist" ) );
	BufferDirty( 0 );
	CHECK( logged( "BufferDirty: Buffer does not exist" ) );
	CHECK( !SaveBuffer( 0,"build/link_check.bmp" ) && logged( "SaveBuffer: Buffer does not exist" ) );
	CHECK( !LoadBuffer( 0,"GFX/menu/back.jpg" ) && logged( "LoadBuffer: Buffer does not exist" ) );

	//fonts: 0 is no font, not the current one
	SetFont( 0 );
	CHECK( logged( "SetFont: Font does not exist" ) );
	FreeFont( 0 );
	CHECK( logged( "FreeFont: Font does not exist" ) );
	if( int font=LoadFont( "Courier New",16 ) ){
		SetFont( font );
		FreeFont( font );	//the current font: the default one takes over
		CHECK( StringWidth( "x" )>0 && bbErrorLog()=="" );
		FreeFont( font );
		CHECK( logged( "FreeFont: Font does not exist" ) );
		SetFont( font );
		CHECK( logged( "SetFont: Font does not exist" ) );
	}

	//graphics drivers and modes count from 1
	CHECK( GfxDriverName( 0 )=="" && logged( "GfxDriverName: Illegal graphics driver index" ) );
	CHECK( !GfxDriver3D( CountGfxDrivers()+1 ) && logged( "GfxDriver3D: Illegal graphics driver index" ) );
	SetGfxDriver( 0 );
	CHECK( logged( "SetGfxDriver: Illegal graphics driver index" ) );
	int modes=CountGfxModes();
	CHECK( modes>0 && GfxModeWidth( modes )>0 && bbErrorLog()=="" );
	CHECK( !GfxModeWidth( 0 ) && logged( "GfxModeWidth: Illegal graphics mode index" ) );
	CHECK( !GfxModeHeight( modes+1 ) && logged( "GfxModeHeight: Illegal graphics mode index" ) );
	CHECK( !GfxModeDepth( -1 ) && logged( "GfxModeDepth: Illegal graphics mode index" ) );
	CHECK( !GfxMode3D( 0 ) && logged( "GfxMode3D: Illegal graphics mode index" ) );

	FreeBank( bank );
	CHECK( bbErrorLog()=="" );
}

static void program(){
	//strings
	CHECK( Left( "Hello",2 )=="He" );
	CHECK( Mid( "Hello",2,3 )=="ell" );
	CHECK( Instr( "Hello","l" )==3 );
	CHECK( Upper( "abc" )=="ABC" );
	CHECK( Replace( "a-b-c","-","+" )=="a+b+c" );
	CHECK( Hex( 255 )=="000000FF" );
	//Trim strips blanks, control characters and bytes above 0x7F - except the 33 high bytes the game's runtime took
	//for printable (bbstring.cpp)
	CHECK( Trim( " \t a b \r\n" )=="a b" );
	CHECK( Trim( "\xe4 a\xe4\xff " )=="a" );
	CHECK( Trim( " \xfc a\xfc " )=="\xfc a\xfc" );
	{
		int kept=0;
		for( int k=128;k<256;++k ) kept+=(int)Trim( std::string( 1,(char)k ) ).size();
		CHECK( kept==33 );
	}

	//banks
	int bank=CreateBank( 16 );
	PokeInt( bank,4,0x12345678 );
	CHECK( PeekInt( bank,4 )==0x12345678 );
	CHECK( PeekByte( bank,4 )==0x78 );
	CHECK( BankSize( bank )==16 );
	FreeBank( bank );

	//Random numbers, worked out by hand from bbmath.cpp:
	//  state=48271*(state%44488)-3399*(state/44488); rnd=((state&65535)+.5)/65536
	//  1234 -> 59566414 (low word 59726) -> 1997250508 (low word 40908)
	SeedRnd( 1234 );
	CHECK( Rand( 1,100 )==92 );					//int( 59726.5/65536*100 )+1
	CHECK( Rnd( 0,1 )==81817.0f/131072.0f );	//40908.5/65536
	CHECK( RndSeed()==1997250508 );

	//reading
	CHECK( FileType( "options.ini" )==1 );
	CHECK( FileType( "GFX" )==2 );
	CHECK( FileType( "no such file" )==0 );
	CHECK( FileSize( "options.ini" )>0 );
	int file=ReadFile( "options.ini" );
	CHECK( file );
	CHECK( ReadLine( file )=="[options]" );
	CHECK( !Eof( file ) );
	CloseFile( file );
	CHECK( !ReadFile( "no such file" ) );

	//writing
	const std::string tmp="build/link_check.tmp";
	file=WriteFile( tmp );
	CHECK( file );
	WriteLine( file,"first line" );
	WriteInt( file,-123456 );
	WriteFloat( file,1.5f );
	WriteString( file,"str" );
	CloseFile( file );
	CHECK( FileSize( tmp )==12+4+4+7 );
	file=ReadFile( tmp );
	CHECK( ReadLine( file )=="first line" );
	CHECK( ReadInt( file )==-123456 );
	CHECK( ReadFloat( file )==1.5f );
	CHECK( ReadString( file )=="str" );
	CHECK( Eof( file ) );
	CloseFile( file );
	//a string whose length field is negative reads as "" and takes only the four length bytes
	file=WriteFile( tmp );
	WriteInt( file,-1 );
	WriteInt( file,77 );
	CloseFile( file );
	file=ReadFile( tmp );
	CHECK( ReadString( file )=="" );
	CHECK( ReadInt( file )==77 );
	CloseFile( file );
	DeleteFile( tmp );
	CHECK( FileType( tmp )==0 );

	//mod overlay: the first mods/<mod>/<path> that exists replaces <path> for reading
	//(run from a sandbox folder, a file that folder lacks is found under BB_BASEDIR)
	std::string back=bbResolvePath( "GFX\\menu\\back.jpg" );
	CHECK( back=="GFX/menu/back.jpg" || ( bbBaseDir().size() && back==bbBaseDir()+"/GFX/menu/back.jpg" ) );
	bool had_mods=FileType( "mods" )==2;
	const std::string mod="mods/!link_check";	//'!' sorts in front of any real mod
	if( !had_mods ) CreateDir( "mods" );
	CreateDir( mod );
	file=WriteFile( mod+"/options.ini" );
	CHECK( file );
	WriteLine( file,"from the mod" );
	CloseFile( file );
	bool resolved=bbResolvePath( "options.ini" )==mod+"/options.ini";
	file=ReadFile( "options.ini" );
	std::string line=file ? ReadLine( file ) : "";
	if( file ) CloseFile( file );
	DeleteFile( mod+"/options.ini" );
	DeleteDir( mod );
	if( !had_mods ) DeleteDir( "mods" );
	CHECK( resolved );
	CHECK( line=="from the mod" );
	CHECK( FileType( mod )==0 );
	CHECK( bbResolvePath( "options.ini" )=="options.ini" );

	//.x meshes: text, text with object names that start with a digit, MSZIP compressed binary.
	//The numbers come from an independent parse of the files (python, zlib).
	Graphics3D( 640,480,0,2 );
	int mesh=LoadMesh( "GFX/items/420.x" );
	CHECK( mesh && triangles( mesh )==124 );
	mesh=LoadMesh( "GFX/map/294.x" );
	CHECK( mesh && triangles( mesh )==1840 );
	mesh=LoadMesh( "GFX/items/Battery/Battery.x" );
	CHECK( mesh && triangles( mesh )==44 );
	CHECK( fabsf( MeshWidth( mesh )-8.719f )<.001f && fabsf( MeshHeight( mesh )-4 )<.001f && fabsf( MeshDepth( mesh )-6 )<.001f );
	CHECK( !LoadMesh( "GFX/no such mesh.x" ) );

	if( !debug_mode ) badHandles();

	printf( "link_check: PASS\n" );
}

int main( int argc,char **argv ){
	for( int k=1;k<argc;++k ) if( !strcmp( argv[k],"-debug" ) ) debug_mode=true;
	if( !getenv( "BB_AUTOMATION" ) ){	//a script that just outlasts the test: an automated window leaves the desktop alone
		_mkdir( "build" );	//a fresh working directory has none, and without the script the run ends at once, exit 0, nothing checked
		if( FILE *f=fopen( "build/link_check.script","w" ) ){ fputs( "wait 600000\n",f );fclose( f ); }
		_putenv( "BB_AUTOMATION=build/link_check.script" );
	}
	return bbRun( argc,argv,program );
}
