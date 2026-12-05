
#include "std.h"

#include "bbblitz3d.h"
#include "bbgraphics.h"
#include "../blitz3d/world.h"
#include "../blitz3d/texture.h"
#include "../blitz3d/brush.h"
#include "../blitz3d/camera.h"
#include "../blitz3d/sprite.h"
#include "../blitz3d/meshmodel.h"
#include "../blitz3d/loader_x.h"
#include "../blitz3d/loader_b3d.h"
#include "../blitz3d/meshutil.h"
#include "../blitz3d/pivot.h"
#include "../blitz3d/planemodel.h"
#include "../blitz3d/cachedtexture.h"
#include "../api/bbcall.h"

#include <unordered_set>

gxScene *gx_scene;
extern gxFileSystem *gx_filesys;

static int tri_count;
static World *world;

static set<Brush*> brush_set;
static set<Texture*> texture_set;
static unordered_set<Entity*> entity_set;	//every entity command looks its handle up here; never iterated
//Measured in the start room (21600 entities): about 1000 lookups a frame at 4 ns each when replayed, so some
//microseconds of a 0.7 ms frame. A direct-mapped table of handles already found made a lookup 1 ns and no
//difference to the frame rate, so there is none. (The shipped runtime paid for a std::set in the same place.)

//converts 0...255 color to 0...1
static const float ctof=1.0f/255.0f;

//degrees to radians and back
static const float dtor=0.0174532925199432957692369076848861f;
static const float rtod=1/dtor;

static Vector projected,tformed;

static ObjCollision picked;

extern float stats3d[10];

static Loader_X loader_x;
static Loader_B3D loader_b3d;

static map<string,Transform> loader_mat_map;

//The game shipped on the "MAV-less" Blitz3D build (mavless_bin.zip). Outside debug mode its runtime checks
//every handle and index all the same: a bad one adds "<Command>: <reason>" to the list the game reads with
//ErrorLog() and the command is skipped, returning 0 (bbCheckFailed, bbsys.h). Which command checks what, the
//texts and the results are those of its runtime.dll. A command without a check here (AddVertex, VertexCoords,
//CountVertices, DeltaYaw, AlignToVector ...) has none there either, and no command validates a surface handle.
static inline bool debug3d( const char *fn ){
	return gx_scene || bbCheckFailed( fn,"3D Graphics mode not set" );
}
static inline bool debugTexture( Texture *t,const char *fn ){
	return texture_set.count( t ) || bbCheckFailed( fn,"Texture does not exist" );
}
static inline bool debugBrush( Brush *b,const char *fn ){
	return brush_set.count( b ) || bbCheckFailed( fn,"Brush does not exist" );
}
static inline bool debugEntity( Entity *e,const char *fn ){
	return entity_set.count( e ) || bbCheckFailed( fn,"Entity does not exist" );
}
static inline bool debugParent( Entity *e,const char *fn ){
	return debug3d( fn ) && ( !e || entity_set.count( e ) || bbCheckFailed( fn,"Parent entity does not exist" ) );
}
static inline bool debugMesh( MeshModel *m,const char *fn ){
	return debugEntity( m,fn ) && ( m->getMeshModel() || bbCheckFailed( fn,"Entity is not a mesh" ) );
}
static inline bool debugObject( Object *o,const char *fn ){
	return debugEntity( o,fn ) && ( o->getObject() || bbCheckFailed( fn,"Entity is not an object" ) );
}
static inline bool debugColl( Object *o,int index,const char *fn ){
	return debugObject( o,fn ) && ( ( index>=1 && index<=o->getCollisions().size() ) || bbCheckFailed( fn,"Collision index out of range" ) );
}
static inline bool debugCamera( Camera *c,const char *fn ){
	return debugEntity( c,fn ) && ( c->getCamera() || bbCheckFailed( fn,"Entity is not a camera" ) );
}
static inline bool debugLight( Light *l,const char *fn ){
	return debugEntity( l,fn ) && ( l->getLight() || bbCheckFailed( fn,"Entity is not a light" ) );
}
static inline bool debugModel( Model *m,const char *fn ){
	return debugEntity( m,fn ) && ( m->getModel() || bbCheckFailed( fn,"Entity is not a model" ) );
}
static inline bool debugSprite( Sprite *s,const char *fn ){
	return debugModel( s,fn ) && ( s->getSprite() || bbCheckFailed( fn,"Entity is not a sprite" ) );
}
static inline bool debugSegs( int n,int min,int max,const char *fn ){
	return ( n>=min && n<=max ) || bbCheckFailed( fn,"Illegal number of segments" );
}
static inline bool debugVertex( Surface *s,int n,const char *fn ){
	return debug3d( fn ) && ( ( n>=0 && n<s->numVertices() ) || bbCheckFailed( fn,"Vertex index out of range" ) );
}
static inline bool debugVertex( Surface *s,int n,int t,const char *fn ){
	return debugVertex( s,n,fn ) && ( ( t>=0 && t<=1 ) || bbCheckFailed( fn,"Texture coordinate set out of range" ) );
}

static Entity *loadEntity( string t,int hint ){
	t=tolower(t);
	int n=t.rfind( "." );if( n==string::npos ) return 0;
	string ext=t.substr( n+1 );
	MeshLoader *l;

	if( ext=="x" ) l=&loader_x;
	else if( ext=="b3d" ) l=&loader_b3d;
	else return 0;

	const Transform &conv=loader_mat_map[ext];

	CachedTexture::setPath( filenamepath( t ) );
	Entity *e=l->load( t,conv,hint );
	CachedTexture::setPath( "" );
	return e;
}

static void collapseMesh( MeshModel *mesh,Entity *e ){
	while( e->children() ){
		collapseMesh( mesh,e->children() );
	}
	if( Model *p=e->getModel() ){
		if( MeshModel *t=p->getMeshModel() ){
			t->transform( e->getWorldTform() );
			mesh->add( *t );
		}
	}
	delete e;
}

static void insert( Entity *e ){
	entity_set.insert( e );
	e->setVisible(true);
	e->setEnabled(true);
	e->getObject()->reset();
	for( Entity *p=e->children();p;p=p->successor() ){
		insert( p );
	}
}

static Entity *insertEntity( Entity *e,Entity *p ){
	e->setParent( p );
	insert( e );
	return e;
}

static void erase( Entity *e ){
	for( Entity *p=e->children();p;p=p->successor() ){
		erase( p );
	}
	entity_set.erase( e );
	bbapi::forget( e );
}

static Entity *findChild( Entity *e,const string &t ){
	if( e->getName()==t ) return e;
	for( Entity *p=e->children();p;p=p->successor() ){
		if( Entity *q=findChild(p,t) ) return q;
	}
	return 0;
}

///////////////////////////
// GLOBAL WORLD COMMANDS //
///////////////////////////
void  bbLoaderMatrix( BBStr *ext,float xx,float xy,float xz,float yx,float yy,float yz,float zx,float zy,float zz ){
	loader_mat_map.erase( *ext );
	loader_mat_map[*ext]=Transform(Matrix(Vector(xx,xy,xz),Vector(yx,yy,yz),Vector(zx,zy,zz)));
	delete ext;
}

int   bbHWTexUnits(){
	if( !debug3d("HWTexUnits") ) return 0;
	return gx_scene->hwTexUnits();
}

int	  bbGfxDriverCaps3D(){
	if( !debug3d("GfxDriverCaps3D") ) return 0;
	return gx_scene->gfxDriverCaps3D();
}

void  bbHWMultiTex( int enable ){
	if( !debug3d("HWMultiTex") ) return;
	gx_scene->setHWMultiTex( !!enable );
}

void  bbWBuffer( int enable ){
	if( !debug3d("WBuffer") ) return;
	gx_scene->setWBuffer( !!enable );
}

void  bbDither( int enable ){
	if( !debug3d("Dither") ) return;
	gx_scene->setDither( !!enable );
}

void  bbAntiAlias( int enable ){
	if( !debug3d("AntiAlias") ) return;
	gx_scene->setAntialias( !!enable );
}

void  bbWireFrame( int enable ){
	if( !debug3d("WireFrame") ) return;
	gx_scene->setWireframe( !!enable );
}

void  bbAmbientLight( float r,float g,float b ){
	if( !debug3d("AmbientLight") ) return;
	Vector t( r*ctof,g*ctof,b*ctof );
	gx_scene->setAmbient( &(t.x) );
}

void  bbClearCollisions(){
	if( !debug3d("ClearCollisions") ) return;
	world->clearCollisions();
}

void  bbCollisions( int src_type,int dest_type,int method,int response ){
	if( !debug3d("Collisions") ) return;
	world->addCollision( src_type,dest_type,method,response );
}

void  bbUpdateWorld( float elapsed ){
	if( !debug3d("UpdateWorld") ) return;

	world->update( elapsed );
}

void  bbCaptureWorld(){
	if( !debug3d("CaptureWorld") ) return;
	world->capture();
}

void  bbRenderWorld( float tween ){
	if( !debug3d("RenderWorld") ) return;

	tri_count=gx_scene->getTrianglesDrawn();
	world->render( tween );
	tri_count=gx_scene->getTrianglesDrawn()-tri_count;
}

int  bbTrisRendered(){
	return tri_count;
}

float  bbStats3D( int n ){
	return stats3d[n];
}

//////////////////////
// TEXTURE COMMANDS //
//////////////////////

//Note: modify canvas->backup() to NOT release backup image!
//
Texture *  bbLoadTexture( BBStr *file,int flags ){
	if( !debug3d("LoadTexture") ){ delete file;return 0; }
	Texture *t=d_new Texture( *file,flags );delete file;
	if( !t->getCanvas(0) ){ delete t;return 0; }
	texture_set.insert( t );
	return t;
}

Texture *  bbLoadAnimTexture( BBStr *file,int flags,int w,int h,int first,int cnt ){
	if( !debug3d("LoadAnimTexture") ){ delete file;return 0; }
	Texture *t=d_new Texture( *file,flags,w,h,first,cnt );
	delete file;
	if( !t->getCanvas(0) ){
		delete t;
		return 0; 
	}
	texture_set.insert( t );
	return t;
}

Texture *  bbCreateTexture( int w,int h,int flags,int frames ){
	if( !debug3d("CreateTexture") ) return 0;
	if( frames<=0 ) bbCheckFailed( "CreateTexture","Illegal number of texture frames" );	//reported, then created all the same
	Texture *t=d_new Texture( w,h,flags,frames );
	texture_set.insert( t );
	return t;
}

void  bbFreeTexture( Texture *t ){
	if( !t ) return;
	if( !debugTexture(t,"FreeTexture") ) return;
	if( !texture_set.erase( t ) ) return;
	bbapi::forget( t );
	delete t;
}

void  bbTextureBlend( Texture *t,int blend ){
	if( !debugTexture(t,"TextureBlend") ) return;
	t->setBlend( blend );
}

//The three TextureBumpEnv* commands and TextureLodBias are additions of the Blitz3D build the game was made with.
void  bbTextureBumpEnvMat( Texture *t,int x,int y,float v ){
	if( !debugTexture(t,"TextureBumpEnvMat") ) return;
	t->setBumpEnvMat( x,y,v );
}

//luminance scale and offset only apply to D3DTOP_BUMPENVMAPLUMINANCE, which blend 6 never selects
void  bbTextureBumpEnvScale( Texture *t,float scale ){
	if( !debugTexture(t,"TextureBumpEnvScale") ) return;
}

void  bbTextureBumpEnvOffset( Texture *t,float offset ){
	if( !debugTexture(t,"TextureBumpEnvOffset") ) return;
}

void  bbTextureLodBias( float bias ){
	if( !debug3d("TextureLodBias") ) return;
	gx_scene->setTextureLodBias( bias );
}

void  bbTextureCoords( Texture *t,int flags ){
	if( !debugTexture(t,"TextureCoords") ) return;
	t->setFlags( flags );
}

void  bbScaleTexture( Texture *t,float u_scale,float v_scale ){
	if( !debugTexture(t,"ScaleTexture") ) return;
	t->setScale( 1/u_scale,1/v_scale );
}

void  bbRotateTexture( Texture *t,float angle ){
	if( !debugTexture(t,"RotateTexture") ) return;
	t->setRotation( -angle*dtor );
}

void  bbPositionTexture( Texture *t,float u_pos,float v_pos ){
	if( !debugTexture(t,"PositionTexture") ) return;
	t->setPosition( -u_pos,-v_pos );
}

int  bbTextureWidth( Texture *t ){
	if( !debugTexture(t,"TextureWidth") ) return 0;
	return t->getCanvas(0)->getWidth();
}

int  bbTextureHeight( Texture *t ){
	if( !debugTexture(t,"TextureHeight") ) return 0;
	return t->getCanvas(0)->getHeight();
}

BBStr *bbTextureName( Texture *t ){
	if( !debugTexture(t,"TextureName") ) return d_new BBStr();
	CachedTexture *c=t->getCachedTexture();
	return c ? d_new BBStr( c->getName().c_str() ) : d_new BBStr("");
}

void bbSetCubeFace( Texture *t,int face ){
	if( !debugTexture(t,"SetCubeFace") ) return;
	if( gxCanvas *c=t->getCanvas( 0 ) ){
		c->setCubeFace(face);
	}
}

void bbSetCubeMode( Texture *t,int mode ){
	if( !debugTexture(t,"SetCubeMode") ) return;
	if( gxCanvas *c=t->getCanvas( 0 ) ){
		c->setCubeMode( mode );
	}
}

gxCanvas *bbTextureBuffer( Texture *t,int frame ){
	//v1.04
	if( !debugTexture(t,"TextureBuffer") ) return 0;
	if( gxCanvas *c=t->getCanvas( frame ) ){
		if( c->getDepth() ) return c;
	}
	return 0;
	/*
	//v1.03  crashes if t->getCanvas returns null!
	debugTexture(t);
	gxCanvas *c=t->getCanvas( frame );
	if( c->getDepth() ) return c;
	return 0;
	*/
}

void  bbClearTextureFilters(){
	if( !debug3d("ClearTextureFilters") ) return;
	Texture::clearFilters();
}

void  bbTextureFilter( BBStr *t,int flags ){
	if( !debug3d("TextureFilter") ){ delete t;return; }
	Texture::addFilter( *t,flags );
	delete t;
}

////////////////////
// BRUSH COMMANDS //
////////////////////
Brush *  bbCreateBrush( float r,float g,float b ){
	if( !debug3d("CreateBrush") ) return 0;
	Brush *br=d_new Brush();
	br->setColor( Vector( r*ctof,g*ctof,b*ctof ) );
	brush_set.insert( br );
	return br;
}

Brush *  bbLoadBrush( BBStr *file,int flags,float u_scale,float v_scale ){
	if( !debug3d("LoadBrush") ){ delete file;return 0; }
	Texture t( *file,flags );
	delete file;if( !t.getCanvas(0) ) return 0;
	if( u_scale!=1 || v_scale!=1 ) t.setScale( 1/u_scale,1/v_scale );
	Brush *br=bbCreateBrush( 255,255,255 );
	br->setTexture( 0,t,0 );
	return br;
}

void  bbFreeBrush( Brush *b ){
	if( !b ) return;
	if( !debugBrush(b,"FreeBrush") ) return;
	if( !brush_set.erase( b ) ) return;
	bbapi::forget( b );
	delete b;
}

void  bbBrushColor( Brush *br,float r,float g,float b ){
	if( !debugBrush(br,"BrushColor") ) return;
	br->setColor( Vector( r*ctof,g*ctof,b*ctof ) );
}

void  bbBrushAlpha( Brush *b,float alpha ){
	if( !debugBrush(b,"BrushAlpha") ) return;
	b->setAlpha( alpha );
}

void  bbBrushShininess( Brush *b,float n ){
	if( !debugBrush(b,"BrushShininess") ) return;
	b->setShininess( n );
}

void  bbBrushTexture( Brush *b,Texture *t,int frame,int index ){
	if( !debugBrush(b,"BrushTexture") ) return;
	if( !debugTexture(t,"BrushTexture") ) return;
	b->setTexture( index,*t,frame );
}

Texture *bbGetBrushTexture( Brush *b,int index ){
	if( !debugBrush(b,"GetBrushTexture") ) return 0;
	Texture *tex=d_new Texture(b->getTexture(index));
	texture_set.insert( tex );
	return tex;
}

void  bbBrushBlend( Brush *b,int blend ){
	if( !debugBrush(b,"BrushBlend") ) return;
	b->setBlend( blend );
}

void  bbBrushFX( Brush *b,int fx ){
	if( !debugBrush(b,"BrushFX") ) return;
	b->setFX( fx );
}

///////////////////
// MESH COMMANDS //
///////////////////
Entity *  bbCreateMesh( Entity *p ){
	if( !debugParent(p,"CreateMesh") ) return 0;
	MeshModel *m=d_new MeshModel();
	return insertEntity( m,p );
}

Entity *  bbLoadMesh( BBStr *f,Entity *p ){
	if( !debugParent(p,"LoadMesh") ){ delete f;return 0; }
	Entity *e=loadEntity( f->c_str(),MeshLoader::HINT_COLLAPSE );
	delete f;

	if( !e ) return 0;
	MeshModel *m=d_new MeshModel();
	collapseMesh( m,e );
	return insertEntity( m,p );
}

Entity *  bbLoadAnimMesh( BBStr *f,Entity *p ){
	if( !debugParent(p,"LoadAnimMesh") ){ delete f;return 0; }
	Entity *e=loadEntity( f->c_str(),0 );
	delete f;

	if( !e ) return 0;
	if( Animator *anim=e->getObject()->getAnimator() ){
		anim->animate( 1,0,0,0 );
	}
	return insertEntity( e,p );
}

Entity *  bbCreateCube( Entity *p ){
	if( !debugParent(p,"CreateCube") ) return 0;
	Entity *e=MeshUtil::createCube( Brush() );
	return insertEntity( e,p );
}

Entity *  bbCreateSphere( int segs,Entity *p ){
	if( !debugParent(p,"CreateSphere") || !debugSegs(segs,2,100,"CreateSphere") ) return 0;
	Entity *e=MeshUtil::createSphere( Brush(),segs );
	return insertEntity( e,p );
}

Entity *  bbCreateCylinder( int segs,int solid,Entity *p ){
	if( !debugParent(p,"CreateCylinder") || !debugSegs(segs,3,100,"CreateCylinder") ) return 0;
	Entity *e=MeshUtil::createCylinder( Brush(),segs,!!solid );
	return insertEntity( e,p );
}

Entity *  bbCreateCone( int segs,int solid,Entity *p ){
	if( !debugParent(p,"CreateCone") || !debugSegs(segs,3,100,"CreateCone") ) return 0;
	Entity *e=MeshUtil::createCone( Brush(),segs,!!solid );
	return insertEntity( e,p );
}

Entity *  bbCopyMesh( MeshModel *m,Entity *p ){
	if( !debugMesh(m,"CopyMesh") ) return 0;
	if( !debugParent(p,"CopyMesh") ) return 0;

	MeshModel *t=d_new MeshModel();
	t->add( *m );
	return insertEntity( t,p );
}

void  bbScaleMesh( MeshModel *m,float x,float y,float z ){
	if( !debugMesh(m,"ScaleMesh") ) return;
	m->transform( scaleMatrix(x,y,z) );
}

void  bbRotateMesh( MeshModel *m,float x,float y,float z ){
	if( !debugMesh(m,"RotateMesh") ) return;
	m->transform( rotationMatrix(x*dtor,y*dtor,z*dtor) );
}

void  bbPositionMesh( MeshModel *m,float x,float y,float z ){
	if( !debugMesh(m,"PositionMesh") ) return;
	m->transform( Vector(x,y,z) );
}

void  bbFitMesh( MeshModel *m,float x,float y,float z,float w,float h,float d,int uniform ){
	if( !debugMesh(m,"FitMesh") ) return;
	Box box( Vector(x,y,z) );
	box.update( Vector(x+w,y+h,z+d) );
	const Box &curr_box=m->getBox();
	float x_scale=box.width()/curr_box.width();
	float y_scale=box.height()/curr_box.height();
	float z_scale=box.depth()/curr_box.depth();
	Transform t;
	if( uniform ){
		if( x_scale<y_scale && x_scale<z_scale ){
			y_scale=z_scale=x_scale;
		}else if( y_scale<x_scale && y_scale<z_scale ){
			x_scale=z_scale=y_scale;
		}else{
			x_scale=y_scale=z_scale;
		}
	}
	t.m.i.x=x_scale;
	t.m.j.y=y_scale;
	t.m.k.z=z_scale;
	t.v=box.centre() - t.m * curr_box.centre();
	m->transform( t );
}

void  bbFlipMesh( MeshModel *m ){
	if( !debugMesh(m,"FlipMesh") ) return;
	m->flipTriangles();
}

void  bbPaintMesh( MeshModel *m,Brush *b ){
	if( !debugMesh(m,"PaintMesh") || !debugBrush(b,"PaintMesh") ) return;
	m->paint( *b );
}

void  bbAddMesh( MeshModel *src,MeshModel *dest ){
	if( !debugMesh(src,"AddMesh (src)") || !debugMesh(dest,"AddMesh (dest)") ) return;
	if( src==dest ){ bbCheckFailed( "AddMesh","A mesh cannot be added to itself" );return; }

	dest->add( *src );
}

void  bbUpdateNormals( MeshModel *m ){
	if( !debugMesh(m,"UpdateNormals") ) return;
	m->updateNormals();
}

void  bbLightMesh( MeshModel *m,float r,float g,float b,float range,float x,float y,float z ){
	if( !debugMesh(m,"LightMesh") ) return;
	MeshUtil::lightMesh( m,Vector(x,y,z),Vector(r*ctof,g*ctof,b*ctof),range );
}

float  bbMeshWidth( MeshModel *m ){
	if( !debugMesh(m,"MeshWidth") ) return 0;
	return m->getBox().width();
}

float  bbMeshHeight( MeshModel *m ){
	if( !debugMesh(m,"MeshHeight") ) return 0;
	return m->getBox().height();
}

float  bbMeshDepth( MeshModel *m ){
	if( !debugMesh(m,"MeshDepth") ) return 0;
	return m->getBox().depth();
}

int  bbMeshesIntersect( MeshModel *a,MeshModel *b ){
	if( !debugMesh(a,"MeshesIntersect (a)") || !debugMesh(b,"MeshesIntersect (b)") ) return 0;
	return a->intersects( *b );
}

int  bbCountSurfaces( MeshModel *m ){
	if( !debugMesh(m,"CountSurfaces") ) return 0;
	return m->getSurfaces().size();
}

Surface *  bbGetSurface( MeshModel *m,int index ){
	if( !debugMesh(m,"GetSurface") ) return 0;
	if( index<1 || index>m->getSurfaces().size() ){
		bbCheckFailed( "GetSurface","Surface Index out of range" );return 0;
	}
	return m->getSurfaces()[index-1];
}

void bbMeshCullBox( MeshModel *m,float x,float y,float z,float width,float height,float depth ){
	if( !debugMesh(m,"MeshCullBox") ) return;
	m->setCullBox( Box( Vector(x,y,z),Vector(x+width,y+height,z+depth) ) );
}


//////////////////////
// SURFACE COMMANDS //
//////////////////////
Surface *  bbFindSurface( MeshModel *m,Brush *b ){
	if( !debugMesh(m,"FindSurface") || !debugBrush(b,"FindSurface") ) return 0;
	return m->findSurface(*b);
}

Surface *  bbCreateSurface( MeshModel *m,Brush *b ){
	if( !debugMesh(m,"CreateSurface") || ( b && !debugBrush(b,"CreateSurface") ) ) return 0;
	Surface *s=b ? m->createSurface( *b ) : m->createSurface( Brush() );
	return s;
}

Brush *bbGetSurfaceBrush( Surface *s ){
	Brush *br=d_new Brush( s->getBrush() );
	brush_set.insert( br );
	return br;
}

Brush *bbGetEntityBrush( Model *m ){
	if( !debugModel(m,"GetEntityBrush") ) return 0;
	Brush *br=d_new Brush( m->getBrush() );
	brush_set.insert( br );
	return br;
}

void  bbClearSurface( Surface *s,int verts,int tris ){
	s->clear( !!verts,!!tris );
}

void  bbPaintSurface( Surface *s,Brush *b ){
	if( !debugBrush(b,"PaintSurface") ) return;
	s->setBrush(*b);
}

int  bbAddVertex( Surface *s,float x,float y,float z,float tu,float tv,float tw ){
	Surface::Vertex v;
	v.coords=Vector(x,y,z);
	v.color=0xffffffff;
	v.tex_coords[0][0]=v.tex_coords[1][0]=tu;
	v.tex_coords[0][1]=v.tex_coords[1][1]=tv;
	s->addVertex( v );
	return s->numVertices()-1;
}

int  bbAddTriangle( Surface *s,int v0,int v1,int v2 ){
	Surface::Triangle t;
	t.verts[0]=v0;t.verts[1]=v1;t.verts[2]=v2;
	s->addTriangle( t );
	return s->numTriangles()-1;
}

void  bbVertexCoords( Surface *s,int n,float x,float y,float z ){
	s->setCoords( n,Vector(x,y,z) );
}

void  bbVertexNormal( Surface *s,int n,float x,float y,float z ){
	s->setNormal( n,Vector(x,y,z) );
}

void  bbVertexColor( Surface *s,int n,float r,float g,float b,float a ){
	if(r<0)r=0;else if(r>255)r=255;
	if(g<0)g=0;else if(g>255)g=255;
	if(b<0)b=0;else if(b>255)b=255;
	a*=255;if(a<0)a=0;else if(a>255)a=255;
	s->setColor( n,(int(a)<<24)|(int(r)<<16)|(int(g)<<8)|int(b) );
}

void  bbVertexTexCoords( Surface *s,int n,float u,float v,float w,int set ){
	s->setTexCoords( n,Vector(u,v,w),set );
}

int  bbCountVertices( Surface *s ){
	return s->numVertices();
}

int  bbCountTriangles( Surface *s ){
	return s->numTriangles();
}

float  bbVertexX( Surface *s,int n ){
	if( !debugVertex(s,n,"VertexX") ) return 0;
	return s->getVertex(n).coords.x;
}
float  bbVertexY( Surface *s,int n ){
	if( !debugVertex(s,n,"VertexY") ) return 0;
	return s->getVertex(n).coords.y;
}
float  bbVertexZ( Surface *s,int n ){
	if( !debugVertex(s,n,"VertexZ") ) return 0;
	return s->getVertex(n).coords.z;
}
float  bbVertexNX( Surface *s,int n ){
	if( !debugVertex(s,n,"VertexNX") ) return 0;
	return s->getVertex(n).normal.x;
}
float  bbVertexNY( Surface *s,int n ){
	if( !debugVertex(s,n,"VertexNY") ) return 0;
	return s->getVertex(n).normal.y;
}
float  bbVertexNZ( Surface *s,int n ){
	if( !debugVertex(s,n,"VertexNZ") ) return 0;
	return s->getVertex(n).normal.z;
}
float  bbVertexRed( Surface *s,int n ){
	if( !debugVertex(s,n,"VertexRed") ) return 0;
	return (s->getVertex(n).color&0xff0000)>>16;
}
float  bbVertexGreen( Surface *s,int n ){
	if( !debugVertex(s,n,"VertexGreen") ) return 0;
	return (s->getVertex(n).color&0xff00)>>8;
}
float  bbVertexBlue( Surface *s,int n ){
	if( !debugVertex(s,n,"VertexBlue") ) return 0;
	return s->getVertex(n).color&0xff;
}
float  bbVertexAlpha( Surface *s,int n ){
	if( !debugVertex(s,n,"VertexAlpha") ) return 0;
	return ((s->getVertex(n).color&0xff000000)>>24)/255.0f;
}
float  bbVertexU( Surface *s,int n,int t ){
	if( !debugVertex(s,n,t,"VertexU") ) return 0;
	return s->getVertex(n).tex_coords[t][0];
}
float  bbVertexV( Surface *s,int n,int t ){
	if( !debugVertex(s,n,t,"VertexV") ) return 0;
	return s->getVertex(n).tex_coords[t][1];
}
float  bbVertexW( Surface *s,int n,int t ){
	if( !debugVertex(s,n,t,"VertexW") ) return 0;
	return 1;
}
int  bbTriangleVertex( Surface *s,int n,int v ){
	return s->getTriangle(n).verts[v];
}

/////////////////////
// CAMERA COMMANDS //
/////////////////////
Entity *  bbCreateCamera( Entity *p ){
	if( !debugParent(p,"CreateCamera") ) return 0;
	int x,y,w,h;
	gx_canvas->getViewport( &x,&y,&w,&h );
	Camera *c=d_new Camera();
	c->setViewport( x,y,w,h );
	return insertEntity( c,p );
}

void  bbCameraZoom( Camera *c,float zoom ){
	if( !debugCamera(c,"CameraZoom") ) return;
	c->setZoom( zoom );
}

void  bbCameraRange( Camera *c,float nr,float fr ){
	if( !debugCamera(c,"CameraRange") ) return;
	c->setRange( nr,fr );
}

void  bbCameraClsColor( Camera *c,float r,float g,float b ){
	if( !debugCamera(c,"CameraClsColor") ) return;
	c->setClsColor( Vector( r*ctof,g*ctof,b*ctof ) );
}

void  bbCameraClsMode( Camera *c,int cls_color,int cls_zbuffer ){
	if( !debugCamera(c,"CameraClsMode") ) return;
	c->setClsMode( cls_color ? true : false,cls_zbuffer ? true : false );
}

void  bbCameraProjMode( Camera *c,int mode ){
	if( !debugCamera(c,"CameraProjMode") ) return;
	c->setProjMode( mode );
}

void  bbCameraViewport( Camera *c,int x,int y,int w,int h ){
	if( !debugCamera(c,"CameraViewport") ) return;
	c->setViewport( x,y,w,h );
}

void  bbCameraFogRange( Camera *c,float nr,float fr ){
	if( !debugCamera(c,"CameraFogRange") ) return;
	c->setFogRange( nr,fr );
}

void  bbCameraFogColor( Camera *c,float r,float g,float b ){
	if( !debugCamera(c,"CameraFogColor") ) return;
	c->setFogColor( Vector( r*ctof,g*ctof,b*ctof ) );
}

void  bbCameraFogMode( Camera *c,int mode ){
	if( !debugCamera(c,"CameraFogMode") ) return;
	c->setFogMode( mode );
}

int  bbCameraProject( Camera *c,float x,float y,float z ){
	if( !debugCamera(c,"CameraProject") ) return 0;
	Vector v=-c->getWorldTform()*Vector(x,y,z);
	const Frustum &f=c->getFrustum();
	if( c->getProjMode()==Camera::PROJ_ORTHO ){
		int vp_x,vp_y,vp_w,vp_h;
		c->getViewport( &vp_x,&vp_y,&vp_w,&vp_h );
		float nr=c->getFrustumNear();
		float fr=c->getFrustumFar();
		float nr_w=c->getFrustumWidth();
		float nr_h=c->getFrustumHeight();
		::projected=Vector( (v.x/nr_w+.5f)*vp_w,(.5f-v.y/nr_h)*vp_h,nr );
		return 1;
	}
	if( v.z>0 ){
		float fr=+f.getPlane( Frustum::PLANE_FAR ).d;
		if( v.z<=fr ){
			int vp_x,vp_y,vp_w,vp_h;
			c->getViewport( &vp_x,&vp_y,&vp_w,&vp_h );
			float nr=c->getFrustumNear();
			float fr=c->getFrustumFar();
			float nr_w=c->getFrustumWidth();
			float nr_h=c->getFrustumHeight();
			::projected=Vector( 
				(v.x*nr/v.z/nr_w+.5f)*vp_w,
				(.5f-v.y*nr/v.z/nr_h)*vp_h,nr );
			return 1;
		}
	}
	::projected=Vector();
	return 0;
}

float  bbProjectedX(){
	return ::projected.x;
}

float  bbProjectedY(){
	return ::projected.y;
}

float  bbProjectedZ(){
	return ::projected.z;
}

static Object *doPick( const Line &l,float radius ){
	picked.collision.time=1;
	return world->traceRay( l,radius,&picked );
}

Entity *  bbCameraPick( Camera *c,float x,float y ){
	if( !debugCamera(c,"CameraPick") ) return 0;

	int vp_x,vp_y,vp_w,vp_h;
	c->getViewport( &vp_x,&vp_y,&vp_w,&vp_h );
	float nr=c->getFrustumNear();
	float fr=c->getFrustumFar();
	float nr_w=c->getFrustumWidth();
	float nr_h=c->getFrustumHeight();

	x=((x/vp_w)-.5f)*nr_w;
	y=(.5f-(y/vp_h))*nr_h;

	Line l;
	if( c->getProjMode()==Camera::PROJ_ORTHO ){
		l=c->getWorldTform() * Line( Vector(x,y,0),Vector(0,0,fr) );	//x,y,fr) );
	}else{
		x/=nr;y/=nr;
		l=c->getWorldTform() * Line( Vector(),Vector( x*fr,y*fr,fr ) );
	}

	return doPick( l,0 );
}

Entity *  bbLinePick( float x,float y,float z,float dx,float dy,float dz,float radius ){
	if( !debug3d("LinePick") ) return 0;

	Line l( Vector( x,y,z ),Vector( dx,dy,dz ) );

	return doPick( l,radius );
}

Entity *  bbEntityPick( Object *src,float range ){
	if( !debugEntity(src,"EntityPick") ) return 0;

	Line l( src->getWorldPosition(),src->getWorldTform().m.k * range );

	return doPick( l,0 );
}

int  bbEntityVisible( Object *src,Object *dest ){
	if( !debugObject(src,"EntityVisible (src)") || !debugObject(dest,"EntityVisible (dest)") ) return 0;

	return world->checkLOS( src,dest ) ? 1 : 0;
}

int  bbEntityInView( Entity *e,Camera *c ){
	if( !debugEntity(e,"EntityInView") || !debugCamera(c,"EntityInView") ) return 0;
	if( Model *p=e->getModel() ){
		if( MeshModel *m=p->getMeshModel() ){
			const Box &b=m->getBox();
			Transform t=-c->getWorldTform() * e->getWorldTform();
			Vector p[]={ 
				t*b.corner(0),t*b.corner(1),t*b.corner(2),t*b.corner(3),
				t*b.corner(4),t*b.corner(5),t*b.corner(6),t*b.corner(7)
			};
			return c->getFrustum().cull( p,8 );
		}
	}
	Vector p[]={ -c->getWorldTform() * e->getWorldPosition() };
	return c->getFrustum().cull( p,1 );
}

float  bbPickedX(){
	return picked.coords.x;
}

float  bbPickedY(){
	return picked.coords.y;
}

float  bbPickedZ(){
	return picked.coords.z;
}

float  bbPickedNX(){
	return picked.collision.normal.x;
}

float  bbPickedNY(){
	return picked.collision.normal.y;
}

float  bbPickedNZ(){
	return picked.collision.normal.z;
}

float  bbPickedTime(){
	return picked.collision.time;
}

Object * bbPickedEntity(){
	return picked.with;
}

Surface * bbPickedSurface(){
	return (Surface*)picked.collision.surface;
}

int  bbPickedTriangle(){
	return picked.collision.index;
}

////////////////////
// LIGHT COMMANDS //
////////////////////
Entity *  bbCreateLight( int type,Entity *p ){
	if( !debugParent(p,"CreateLight") ) return 0;
	Light *t=d_new Light( type );
	return insertEntity( t,p );
}

void  bbLightColor( Light *light,float r,float g,float b ){
	if( !debugLight(light,"LightColor") ) return;
	light->setColor( Vector(r*ctof,g*ctof,b*ctof) );
}

void  bbLightRange( Light *light,float range ){
	if( !debugLight(light,"LightRange") ) return;
	light->setRange( range );
}

void  bbLightConeAngles( Light *light,float inner,float outer ){
	if( !debugLight(light,"LightConeAngles") ) return;
	inner*=dtor;
	outer*=dtor;
	if( inner<0 ) inner=0;
	else if( inner>PI ) inner=PI;
	if( outer<inner ) outer=inner;
	else if( outer>PI ) outer=PI;
	light->setConeAngles( inner,outer );
}

////////////////////
// PIVOT COMMANDS //
////////////////////
Entity *  bbCreatePivot( Entity *p ){
	if( !debugParent(p,"CreatePivot") ) return 0;
	Pivot *t=d_new Pivot();
	return insertEntity( t,p );
}

/////////////////////
// SPRITE COMMANDS //
/////////////////////
Entity *  bbCreateSprite( Entity *p ){
	if( !debugParent(p,"CreateSprite") ) return 0;
	Sprite *s=d_new Sprite();
	s->setFX( gxScene::FX_FULLBRIGHT );
	return insertEntity( s,p );
}

Entity *  bbLoadSprite( BBStr *file,int flags,Entity *p ){
	if( !debugParent(p,"LoadSprite") ){ delete file;return 0; }
	Texture t( *file,flags );
	delete file;if( !t.getCanvas(0) ) return 0;
	Sprite *s=d_new Sprite();
	s->setTexture( 0,t,0 );
	s->setFX( gxScene::FX_FULLBRIGHT );

	if( flags & gxCanvas::CANVAS_TEX_MASK ) s->setBlend( gxScene::BLEND_REPLACE );
	else if( flags & gxCanvas::CANVAS_TEX_ALPHA ) s->setBlend( gxScene::BLEND_ALPHA );
	else s->setBlend( gxScene::BLEND_ADD );

	return insertEntity( s,p );
}

void  bbRotateSprite( Sprite *s,float angle ){
	if( !debugSprite(s,"RotateSprite") ) return;
	s->setRotation( angle*dtor );
}

void  bbScaleSprite( Sprite *s,float x,float y ){
	if( !debugSprite(s,"ScaleSprite") ) return;
	s->setScale( x,y );
}

void  bbHandleSprite( Sprite *s,float x,float y ){
	if( !debugSprite(s,"HandleSprite") ) return;
	s->setHandle( x,y );
}

void  bbSpriteViewMode( Sprite *s,int mode ){
	if( !debugSprite(s,"SpriteViewMode") ) return;
	s->setViewmode( mode );
}

////////////////////
// PLANE COMMANDS //
////////////////////
Entity *  bbCreatePlane( int segs,Entity *p ){
	if( !debugParent(p,"CreatePlane") || !debugSegs(segs,1,20,"CreatePlane") ) return 0;
	PlaneModel *t=d_new PlaneModel( segs );
	return insertEntity( t,p );
}

/////////////////////
// ENTITY COMMANDS //
/////////////////////
Entity *  bbCopyEntity( Entity *e,Entity *p ){
	if( !debugEntity(e,"CopyEntity") || !debugParent(p,"CopyEntity") ) return 0;
	Entity *t=e->getObject()->copy();
	if( !t ) return 0;
	return insertEntity( t,p );
}

void  bbFreeEntity( Entity *e ){
	if( !e ) return;
	if( !debugEntity(e,"FreeEntity") ) return;	//also a handle that was freed before, or a child freed with its parent
	erase(e);
	delete e;
}

void  bbHideEntity( Entity *e ){
	if( !debugEntity(e,"HideEntity") ) return;
	e->setEnabled(false);
	e->setVisible(false);
}

void  bbShowEntity( Entity *e ){
	if( !debugEntity(e,"ShowEntity") ) return;
	e->setVisible(true);
	e->setEnabled(true);
	e->getObject()->reset();
}

void  bbEntityParent( Entity *e,Entity *p,int global ){
	if( !debugEntity(e,"EntityParent") || !debugParent(p,"EntityParent") ) return;
	for( Entity *t=p;t;t=t->getParent() ){
		if( t==e ){ bbCheckFailed( "EntityParent","Entity cannot be parented to itself!" );return; }
	}

	if( e->getParent()==p ) return;

	if( global ){
		Transform t=e->getWorldTform();
		e->setParent( p );
		e->setWorldTform( t );
	}else{
		e->setParent( p );
		e->getObject()->reset();
	}
}

int  bbCountChildren( Entity *e ){
	if( !debugEntity(e,"CountChildren") ) return 0;
	int n=0;
	for( Entity *p=e->children();p;p=p->successor() ) ++n;
	return n;
}

Entity *  bbGetChild( Entity *e,int index ){
	if( !debugEntity(e,"GetChild") ) return 0;
	Entity *p=e->children();
	while( --index && p ) p=p->successor();
	return p;
}

Entity *  bbFindChild( Entity *e,BBStr *t ){
	if( !debugEntity(e,"FindChild") ){ delete t;return 0; }
	e=findChild( e,*t );
	delete t;
	return e;
}

////////////////////////
// ANIMATION COMMANDS //
////////////////////////
int  bbLoadAnimSeq( Object *o,BBStr *f ){
	if( !debugObject(o,"LoadAnimSeq") ){ delete f;return 0; }
	if( Animator *anim=o->getAnimator() ){
		Entity *t=loadEntity( f->c_str(),MeshLoader::HINT_ANIMONLY );
		delete f;
		if( t ){
			if( Animator *p=t->getObject()->getAnimator() ){
				anim->addSeqs( p );
			}
			delete t;
		}
		return anim->numSeqs()-1;
	}else{
		delete f;
	}
	return -1;
}

void  bbSetAnimTime( Object *o,float time,int seq ){
	if( !debugObject(o,"SetAnimTime") ) return;
	if( Animator *anim=o->getAnimator() ){
		anim->setAnimTime( time,seq );
	}else{
		bbCheckFailed( "SetAnimTime","Entity has no animation" );
	}
}

void  bbAnimate( Object *o,int mode,float speed,int seq,float trans ){
	if( !debugObject(o,"Animate") ) return;
	if( Animator *anim=o->getAnimator() ){
		anim->animate( mode,speed,seq,trans );
	}else{
		bbCheckFailed( "Animate","Entity has no animation" );
	}
}

void  bbSetAnimKey( Object *o,int frame,int pos_key,int rot_key,int scl_key ){
	if( !debugObject(o,"SetAnimKey") ) return;
	Animation anim=o->getAnimation();
	if( pos_key ) anim.setPositionKey( frame,o->getLocalPosition() );
	if( rot_key ) anim.setRotationKey( frame,o->getLocalRotation() );
	if( scl_key ) anim.setScaleKey( frame,o->getLocalScale() );
	o->setAnimation( anim );
}

int  bbExtractAnimSeq( Object *o,int first,int last,int seq ){
	if( !debugObject(o,"ExtractAnimSeq") ) return 0;
	if( Animator *anim=o->getAnimator() ){
		anim->extractSeq( first,last,seq );
		return anim->numSeqs()-1;
	}
	return -1;
}

int  bbAddAnimSeq( Object *o,int length ){
	if( !debugObject(o,"AddAnimSeq") ) return 0;
	Animator *anim=o->getAnimator();
	if( anim ){
		anim->addSeq( length );
	}else{
		anim=d_new Animator( o,length );
		o->setAnimator( anim );
	}
	return anim->numSeqs()-1;
}

int  bbAnimSeq( Object *o ){
	if( !debugObject(o,"AnimSeq") ) return 0;
	if( Animator *anim=o->getAnimator() ) return anim->animSeq();
	return -1;
}

float  bbAnimTime( Object *o ){
	if( !debugObject(o,"AnimTime") ) return 0;
	if( Animator *anim=o->getAnimator() ) return anim->animTime();
	return -1;
}

int  bbAnimLength( Object *o ){
	if( !debugObject(o,"AnimLength") ) return 0;
	if( Animator *anim=o->getAnimator() ) return anim->animLen();
	return -1;
}

int  bbAnimating( Object *o ){
	if( !debugObject(o,"Animating") ) return 0;
	if( Animator *anim=o->getAnimator() ) return anim->animating();
	return 0;
}

////////////////////////////////
// ENTITY SPECIAL FX COMMANDS //
////////////////////////////////
void  bbPaintEntity( Model *m,Brush *b ){
	if( !debugModel(m,"PaintEntity") || !debugBrush(b,"PaintEntity") ) return;
	m->setBrush( *b );
}

void  bbEntityColor( Model *m,float r,float g,float b ){
	if( !debugModel(m,"EntityColor") ) return;
	m->setColor( Vector( r*ctof,g*ctof,b*ctof ) );
}

void  bbEntityAlpha( Model *m,float alpha ){
	if( !debugModel(m,"EntityAlpha") ) return;
	m->setAlpha( alpha );
}

void  bbEntityShininess( Model *m,float shininess ){
	if( !debugModel(m,"EntityShininess") ) return;
	m->setShininess( shininess );
}

void  bbEntityTexture( Model *m,Texture *t,int frame,int index ){
	if( !debugModel(m,"EntityTexture") ) return;
	if( !debugTexture(t,"EntityTexture") ) return;
	m->setTexture( index,*t,frame );
}

void  bbEntityBlend( Model *m,int blend ){
	if( !debugModel(m,"EntityBlend") ) return;
	m->setBlend( blend );
}

void  bbEntityFX( Model *m,int fx ){
	if( !debugModel(m,"EntityFX") ) return;
	m->setFX( fx );
}

void  bbEntityAutoFade( Model *m,float nr,float fr ){
	if( !debugModel(m,"EntityAutoFade") ) return;
	m->setAutoFade( nr,fr );
}

void  bbEntityOrder( Object *o,int n ){
	if( !debugEntity(o,"EntityOrder") ) return;
	if( !o->getModel() && !o->getCamera() ){
		bbCheckFailed( "EntityOrder","Entity is not a model or camera" );return;
	}
	o->setOrder( n );
}

//////////////////////////////
// ENTITY PROPERTY COMMANDS //
//////////////////////////////
float  bbEntityX( Entity *e,int global ){
	if( !debugEntity(e,"EntityX") ) return 0;
	return global ? e->getWorldPosition().x : e->getLocalPosition().x;
}

float  bbEntityY( Entity *e,int global ){
	if( !debugEntity(e,"EntityY") ) return 0;
	return global ? e->getWorldPosition().y : e->getLocalPosition().y;
}

float  bbEntityZ( Entity *e,int global ){
	if( !debugEntity(e,"EntityZ") ) return 0;
	return global ? e->getWorldPosition().z : e->getLocalPosition().z;
}

float  bbEntityPitch( Entity *e,int global ){
	if( !debugEntity(e,"EntityPitch") ) return 0;
	return quatPitch( global ? e->getWorldRotation() : e->getLocalRotation() ) * rtod;
}

float  bbEntityYaw( Entity *e,int global ){
	if( !debugEntity(e,"EntityYaw") ) return 0;
	return quatYaw( global ? e->getWorldRotation() : e->getLocalRotation() ) * rtod;
}

float  bbEntityRoll( Entity *e,int global ){
	if( !debugEntity(e,"EntityRoll") ) return 0;
	return quatRoll( global ? e->getWorldRotation() : e->getLocalRotation() ) * rtod;
}

float  bbGetMatElement( Entity *e,int row,int col ){
	if( !debugEntity(e,"GetMatElement") ) return 0;
	return row<3 ? e->getWorldTform().m[row][col] : e->getWorldTform().v[col];
}

void  bbTFormPoint( float x,float y,float z,Entity *src,Entity *dest ){
	if( src && !debugEntity(src,"TFormPoint (src)") ) return;
	if( dest && !debugEntity(dest,"TFormPoint (dest)") ) return;
	tformed=Vector( x,y,z );
	if( src ) tformed=src->getWorldTform() * tformed;
	if( dest ) tformed=-dest->getWorldTform() * tformed;
}

void  bbTFormVector( float x,float y,float z,Entity *src,Entity *dest ){
	if( src && !debugEntity(src,"TFormVector (src)") ) return;
	if( dest && !debugEntity(dest,"TFormVector (dest)") ) return;
	tformed=Vector( x,y,z );
	if( src ) tformed=src->getWorldTform().m * tformed;
	if( dest ) tformed=-dest->getWorldTform().m * tformed;
}

void  bbTFormNormal( float x,float y,float z,Entity *src,Entity *dest ){
	if( src && !debugEntity(src,"TFormNormal (src)") ) return;
	if( dest && !debugEntity(dest,"TFormNormal (dest)") ) return;
	tformed=Vector( x,y,z );
	if( src ) tformed=(src->getWorldTform().m).cofactor() * tformed;
	if( dest ) tformed=(-dest->getWorldTform().m).cofactor() * tformed;
	tformed.normalize();
}

float  bbTFormedX(){
	return tformed.x;
}

float  bbTFormedY(){
	return tformed.y;
}

float  bbTFormedZ(){
	return tformed.z;
}

float  bbVectorYaw( float x,float y,float z ){
	return Vector(x,y,z).yaw() * rtod;
}

float  bbVectorPitch( float x,float y,float z ){
	return Vector(x,y,z).pitch() * rtod;
}

float  bbDeltaYaw( Entity *src,Entity *dest ){
	float x=src->getWorldTform().m.k.yaw();
	float y=(dest->getWorldTform().v-src->getWorldTform().v).yaw();
	float d=y-x;
	if( d<-PI ) d+=TWOPI;
	else if( d>=PI ) d-=TWOPI;
	return d*rtod;
}

float  bbDeltaPitch( Entity *src,Entity *dest ){
	float x=src->getWorldTform().m.k.pitch();
	float y=(dest->getWorldTform().v-src->getWorldTform().v).pitch();
	float d=y-x;
	if( d<-PI ) d+=TWOPI;
	else if( d>=PI ) d-=TWOPI;
	return d*rtod;
}

///////////////////////////////
// ENTITY COLLISION COMMANDS //
///////////////////////////////
void  bbResetEntity( Object *o ){
	if( !debugObject(o,"ResetEntity") ) return;
	o->reset();
}

static void entityType( Entity *e,int type ){
	e->getObject()->setCollisionType(type);
	e->getObject()->reset();
	for( Entity *p=e->children();p;p=p->successor() ){
		entityType( p,type );
	}
}

void  bbEntityType( Object *o,int type,int recurs ){
	if( !debugObject(o,"EntityType") ) return;
	if( type<0 || type>999 ){
		if( debug ) RTEX( "EntityType ID must be in the range 0...999" );
		bbCheckFailed( "EntityType","ID must be in the range 0...999" );return;
	}
	if( recurs ) entityType( o,type );
	else{
		o->setCollisionType(type);
		o->reset();
	}
}

void  bbEntityPickMode( Object *o,int mode,int obs ){
	if( !debugObject(o,"EntityPickMode") ) return;
	o->setPickGeometry( mode );
	o->setObscurer( !!obs );
}

Entity *  bbGetParent( Entity *e ){
	if( !debugEntity(e,"GetParent") ) return 0;
	return e->getParent();
}

int  bbGetEntityType( Object *o ){
	if( !debugObject(o,"GetEntityType") ) return 0;
	return o->getCollisionType();
}

void  bbEntityRadius( Object *o,float x_radius,float y_radius ){
	if( !debugObject(o,"EntityRadius") ) return;
	Vector radii( x_radius,y_radius ? y_radius : x_radius,x_radius );
	o->setCollisionRadii( radii );
}

void  bbEntityBox( Object *o,float x,float y,float z,float w,float h,float d ){
	if( !debugObject(o,"EntityBox") ) return;
	Box b( Vector(x,y,z) );
	b.update( Vector( x+w,y+h,z+d ) );
	o->setCollisionBox( b );
}

Object *  bbEntityCollided( Object *o,int type ){
	if( !debugObject(o,"EntityCollided") ) return 0;
	Object::Collisions::const_iterator it;
	const Object::Collisions &c=o->getCollisions();
	for( it=c.begin();it!=c.end();++it ){
		const ObjCollision *c=*it;
		if( c->with->getCollisionType()==type ) return c->with;
	}
	return 0;
}

int  bbCountCollisions( Object *o ){
	if( !debugObject(o,"CountCollisions") ) return 0;
	return o->getCollisions().size();
}

float  bbCollisionX( Object *o,int index ){
	if( !debugColl(o,index,"CollisionX") ) return 0;
	return o->getCollisions()[index-1]->coords.x;
}

float  bbCollisionY( Object *o,int index ){
	if( !debugColl(o,index,"CollisionY") ) return 0;
	return o->getCollisions()[index-1]->coords.y;
}

float  bbCollisionZ( Object *o,int index ){
	if( !debugColl(o,index,"CollisionZ") ) return 0;
	return o->getCollisions()[index-1]->coords.z;
}

float  bbCollisionNX( Object *o,int index ){
	if( !debugColl(o,index,"CollisionNX") ) return 0;
	return o->getCollisions()[index-1]->collision.normal.x;
}

float  bbCollisionNY( Object *o,int index ){
	if( !debugColl(o,index,"CollisionNY") ) return 0;
	return o->getCollisions()[index-1]->collision.normal.y;
}

float  bbCollisionNZ( Object *o,int index ){
	if( !debugColl(o,index,"CollisionNZ") ) return 0;
	return o->getCollisions()[index-1]->collision.normal.z;
}

float  bbCollisionTime( Object *o,int index ){
	if( !debugColl(o,index,"CollisionTime") ) return 0;
	return o->getCollisions()[index-1]->collision.time;
}

Object *  bbCollisionEntity( Object *o,int index ){
	if( !debugColl(o,index,"CollisionEntity") ) return 0;
	return o->getCollisions()[index-1]->with;
}

Surface *  bbCollisionSurface( Object *o,int index ){
	if( !debugColl(o,index,"CollisionSurface") ) return 0;
	return (Surface*)o->getCollisions()[index-1]->collision.surface;
}

int  bbCollisionTriangle( Object *o,int index ){
	if( !debugColl(o,index,"CollisionTriangle") ) return 0;
	return o->getCollisions()[index-1]->collision.index;
}

float  bbEntityDistance( Entity *src,Entity *dest ){
	if( !debugEntity(src,"EntityDistance (src)") ) return 0;
	if( !debugEntity(dest,"EntityDistance (dest)") ) return 0;
	return src->getWorldPosition().distance( dest->getWorldPosition() );
}

////////////////////////////////////
// ENTITY TRANSFORMATION COMMANDS //
////////////////////////////////////
void  bbMoveEntity( Entity *e,float x,float y,float z ){
	if( !debugEntity(e,"MoveEntity") ) return;
	e->setLocalPosition( e->getLocalPosition()+e->getLocalRotation()*Vector(x,y,z) );
}

void  bbTurnEntity( Entity *e,float p,float y,float r,int global ){
	if( !debugEntity(e,"TurnEntity") ) return;
	global?
	e->setWorldRotation( rotationQuat( p*dtor,y*dtor,r*dtor )*e->getWorldRotation() ):
	e->setLocalRotation( e->getLocalRotation()*rotationQuat( p*dtor,y*dtor,r*dtor ) );
}

void  bbTranslateEntity( Entity *e,float x,float y,float z,int global ){
	if( !debugEntity(e,"TranslateEntity") ) return;
	global?
	e->setWorldPosition( e->getWorldPosition()+Vector( x,y,z ) ):
	e->setLocalPosition( e->getLocalPosition()+Vector( x,y,z ) );
}

void  bbPositionEntity( Entity *e,float x,float y,float z,int global ){
	if( !debugEntity(e,"PositionEntity") ) return;
	global?
	e->setWorldPosition(Vector(x,y,z)):
	e->setLocalPosition(Vector(x,y,z));
}

void  bbScaleEntity( Entity *e,float x,float y,float z,int global ){
	if( !debugEntity(e,"ScaleEntity") ) return;
	global?
	e->setWorldScale(Vector(x,y,z)):
	e->setLocalScale(Vector(x,y,z));
}

void  bbRotateEntity( Entity *e,float p,float y,float r,int global ){
	if( !debugEntity(e,"RotateEntity") ) return;
	global?
	e->setWorldRotation( rotationQuat( p*dtor,y*dtor,r*dtor ) ):
	e->setLocalRotation( rotationQuat( p*dtor,y*dtor,r*dtor ) );
}

void  bbPointEntity( Entity *e,Entity *t,float roll ){
	if( !debugEntity(e,"PointEntity (src)") || !debugEntity(t,"PointEntity (dest)") ) return;
	Vector v=t->getWorldTform().v-e->getWorldTform().v;
	e->setWorldRotation( rotationQuat( v.pitch(),v.yaw(),roll*dtor ) );
}

void  bbAlignToVector( Entity *e,float nx,float ny,float nz,int axis,float rate ){
	Vector ax( nx,ny,nz );
	float l=ax.length();
	if( l<=EPSILON ) return;
	ax/=l;

	Quat q=e->getWorldRotation();
	Vector tv=(axis==1) ? q.i() : (axis==2 ? q.j() : q.k());

	float dp=ax.dot( tv );

	if( dp>=1-EPSILON ) return;

	if( dp<=-1+EPSILON ){
		float an=PI*rate/2;
		Vector cp=(axis==1) ? q.j() : (axis==2 ? q.k() : q.i());
		e->setWorldRotation( Quat( cosf(an),cp*sinf(an) ) * q );
		return;
	}

	float an=acosf( dp )*rate/2;
	Vector cp=ax.cross( tv ).normalized();
	e->setWorldRotation( Quat( cosf(an),cp*sinf(an) ) * q );
}

//////////////////////////
// ENTITY MISC COMMANDS //
//////////////////////////
void  bbNameEntity( Entity *e,BBStr *t ){
	if( !debugEntity(e,"NameEntity") ){ delete t;return; }
	e->setName( *t );
	delete t;
}

BBStr *  bbEntityName( Entity *e ){
	if( !debugEntity(e,"EntityName") ) return d_new BBStr();
	return d_new BBStr( e->getName() );
}

BBStr *bbEntityClass( Entity *e ){
	if( !debugEntity(e,"EntityClass") ) return d_new BBStr();
	const char *p="Pivot";
	if( e->getLight() ) p="Light";
	else if( e->getCamera() ) p="Camera";
	else if( Model *t=e->getModel() ){
		if( t->getSprite() ) p="Sprite";
		else if( t->getPlaneModel() ) p="Plane";
		else if( t->getMeshModel() ) p="Mesh";
	}
	return new BBStr(p);
}

void  bbClearWorld( int e,int b,int t ){
	if( e ){
		while( Entity::orphans() ) bbFreeEntity( Entity::orphans() );
	}
	if( b ){
		while( brush_set.size() ) bbFreeBrush( *brush_set.begin() );
	}
	if( t ){
		while( texture_set.size() ) bbFreeTexture( *texture_set.begin() );
	}
}

extern int active_texs;

int  bbActiveTextures(){
	return active_texs;
}

void blitz3d_open(){
	gx_scene=gx_graphics->createScene( 0 );
	if( !gx_scene ) RTEX( "Unable to create 3D Scene" );
	world=d_new World();
	::projected=Vector();
	picked.collision=Collision();
	picked.with=0;picked.coords=Vector();
	Texture::clearFilters();
	Texture::addFilter( "",gxCanvas::CANVAS_TEX_RGB|gxCanvas::CANVAS_TEX_MIPMAP );
	loader_mat_map.clear();
	loader_mat_map["x"]=Transform();
}

void blitz3d_close(){
	if( !gx_scene ) return;
	bbClearWorld( 1,1,1 );
	Texture::clearFilters();
	loader_mat_map.clear();
	delete world;
	gx_graphics->freeScene( gx_scene );
	gx_scene=0;
}

bool blitz3d_create(){
	tri_count=0;
	gx_scene=0;world=0;
	return true;
}

bool blitz3d_destroy(){
	blitz3d_close();
	return true;
}

//every entity handle travels as an Entity* (see ../api/bbcall.h)
Entity *bbHandleRoot( Entity* );

#include "../api/bbcall.h"
#include "../api/glue/bbblitz3d.inc"
