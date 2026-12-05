// Checks the .x mesh reader. Run from the repo root:
//   build\bin\xloader_test.exe                  parses every .x under GFX/ and checks the totals (no window)
//   build\bin\xloader_test.exe a.x b.x          parses the given files only (is my model readable?)
//   build\bin\xloader_test.exe view a.x [yaw]   render check: shows a.x as LoadMesh builds it, until Esc
#include "../engine/blitz3d/std.h"
#include "../engine/blitz3d/loader_x.h"
#include "bbapi.h"
#include "bbrun.h"

#include <algorithm>
#include <filesystem>

struct Counts{ int frames,meshes,verts,tris,mats; };

//false if the vertex and face lists of a mesh do not account for exactly the numbers it holds
static bool count( const XObj *o,Counts &c ){
	if( o->type=="Frame" ) ++c.frames;
	else if( o->type=="Material" ) ++c.mats;
	else if( o->type=="Mesh" ){
		const vector<double> &n=o->nums;
		size_t verts=n.size() ? n[0] : 0,k=1+verts*3;
		if( k>=n.size() ) return false;
		size_t faces=n[k++];
		for( ;faces && k<n.size();--faces ){
			int cnt=n[k];
			if( cnt>=3 ) c.tris+=cnt-2;		//the loader turns a polygon into a fan
			k+=cnt+1;
		}
		if( faces || k!=n.size() ) return false;
		++c.meshes;c.verts+=verts;
	}
	for( const XObj::Kid &kid:o->kids ){
		if( !kid.ref && !count( kid.obj,c ) ) return false;
	}
	return true;
}

static string view_file;
static float view_yaw;

//Seen from the front (-z), lit from the upper left, the model must look solid and its texture must not be mirrored.
static void view(){
	Graphics3D( 800,600,0,2 );
	int mesh=LoadMesh( view_file );
	if( !mesh ) bbFatal( "LoadMesh failed: "+view_file );
	int tris=0;
	for( int k=1;k<=CountSurfaces( mesh );++k ) tris+=CountTriangles( GetSurface( mesh,k ) );
	printf( "%s: %d surfaces, %d triangles, size %g x %g x %g\n",view_file.c_str(),CountSurfaces( mesh ),tris,MeshWidth( mesh ),MeshHeight( mesh ),MeshDepth( mesh ) );

	FitMesh( mesh,-1,-1,-1,2,2,2,true );
	RotateEntity( mesh,0,view_yaw,0 );
	int camera=CreateCamera();
	CameraClsColor( camera,40,60,90 );
	CameraZoom( camera,2 );
	PositionEntity( camera,0,1,-3 );
	PointEntity( camera,mesh );
	RotateEntity( CreateLight(),30,-45,0 );
	while( !KeyHit( 1 ) ){
		RenderWorld();
		Flip();
	}
}

int main( int argc,char **argv ){
	if( argc>2 && !strcmp( argv[1],"view" ) ){
		view_file=argv[2];
		view_yaw=argc>3 ? atof( argv[3] ) : 0;
		return bbRun( 1,argv,view );
	}

	vector<string> files( argv+1,argv+argc );
	bool all=files.empty();
	if( all ){
		std::error_code ec;		//no GFX folder: no files, and the totals fail
		string gfx="GFX";		//where the working directory lacks the game's files they are in BB_BASEDIR
		if( !std::filesystem::exists( gfx ) && getenv( "BB_BASEDIR" ) ) gfx=getenv( "BB_BASEDIR" )+("/"+gfx);
		for( const auto &e:std::filesystem::recursive_directory_iterator( gfx,ec ) ){
			if( tolower( e.path().extension().string() )==".x" ) files.push_back( e.path().generic_string() );
		}
		sort( files.begin(),files.end() );
	}

	Counts total={};
	int failed=0,errors=0;
	for( const string &f:files ){
		XFile x;
		Counts c={};
		bool ok=x.load( f );
		for( XObj *o:x.top ) ok=ok && count( o,c );
		printf( "%-34s frames %2d  meshes %2d  verts %4d  tris %4d  materials %2d%s%s\n",f.c_str(),
			c.frames,c.meshes,c.verts,c.tris,c.mats,ok ? "" : "  FAILED",x.error.size() ? ("  ("+x.error+")").c_str() : "" );
		if( !ok ) ++failed;
		if( x.error.size() ) ++errors;
		total.frames+=c.frames;total.meshes+=c.meshes;total.verts+=c.verts;total.tris+=c.tris;total.mats+=c.mats;
	}
	printf( "%d files: frames %d  meshes %d  verts %d  tris %d  materials %d  syntax errors %d\n",(int)files.size(),
		total.frames,total.meshes,total.verts,total.tris,total.mats,errors );

	if( all ){
		//The game's files as an independent parser (python, zlib) counts them. 16 of them have a stray '}' behind
		//their frames, which ends the list of objects; nothing but an AnimationSet follows it, and LoadMesh reads
		//none. An error that costs a frame, mesh or material changes the totals.
		if( files.size()!=56 || total.frames!=182 || total.meshes!=268 || total.verts!=21550 || total.tris!=18445 ||
			total.mats!=160 || errors!=16 ) ++failed;
	}else failed+=errors;

	printf( failed ? "xloader_test: FAILED\n" : "xloader_test: PASS\n" );
	return failed ? 1 : 0;
}
