// The 3D renderer on OpenGL 3.3: one shader program that computes what the Direct3D 7 fixed function pipeline
// computed from the state the Blitz3D gxscene.cpp set (zlib licence, see ../LICENSE-blitz3d.txt). The comments
// name the Direct3D state each part stands for. Shader layout after blitz3d-ng's blitz3d.gl/default.glsl (zlib licence).
//
// Coordinates stay Direct3D's all the way: world and view matrices are used as given, the projection is the
// original's with only clip z remapped from 0..w to GL's -w..w, and "clockwise is front" is set with glFrontFace.
// Nothing is mirrored, texture v runs down as in the canvases.
//
// GL state: begin() sets everything 3D needs and relies on nothing; end() puts back what 2D drawing (gxcanvas.cpp)
// does not set for itself.
#include "gxscene.h"
#include "gxgraphics.h"

#include <raylib.h>
#include <rlgl.h>
#include <external/glad.h>

#include <algorithm>
#include <math.h>
#include <string.h>

static const char *vertex_shader=R"(#version 330
layout(location=0) in vec3 aCoords;
layout(location=1) in vec3 aNormal;
layout(location=2) in vec4 aColor;
layout(location=3) in vec4 aTexCoords;

uniform mat4 uProj,uWorldView;
uniform mat3 uNormal;
uniform vec2 uHalfPixel;
uniform mat4 uLights[8];	//columns: position and type, direction and 1/range, colour, cos(inner/2) cos(outer/2)
uniform ivec2 uLighting;	//lights in use; 1 to leave directional lights out
uniform vec3 uAmbient;
uniform vec4 uColor;
uniform vec2 uSpecular;		//material specular, power
uniform int uVertexColor;	//0 material colour, 1 vertex colour in its place, 2 vertex colour as emissive

out vec4 vColor;
flat out vec4 vFlatColor;
out vec3 vSpecular;
flat out vec3 vFlatSpecular;
out vec4 vTexCoords;
out vec2 vSphere;
out float vFogZ;

void main(){
	vec4 eye=uWorldView*vec4( aCoords,1.0 );
	gl_Position=uProj*eye;
	gl_Position.xy+=uHalfPixel*gl_Position.w;

	//D3DRENDERSTATE_NORMALIZENORMALS; sprites have no normal at all
	vec3 n=uNormal*aNormal;
	float len=length( n );
	n=len>0.0 ? n/len : vec3( 0.0 );

	vec4 mat=uVertexColor==1 ? aColor : uColor;
	vec3 diffuse=vec3( 0.0 ),specular=vec3( 0.0 );
	for( int i=0;i<uLighting.x;++i ){
		mat4 l=uLights[i];
		vec3 dir;
		float att=1.0;
		if( l[0].w==1.0 ){
			if( uLighting.y!=0 ) continue;
			dir=-l[1].xyz;
		}else{
			dir=l[0].xyz-eye.xyz;
			float d=length( dir );
			if( d<=0.0 ) continue;
			dir/=d;
			att=1.0/(l[1].w*d);		//dvAttenuation1 only
			if( l[0].w==3.0 ){
				float rho=dot( -dir,l[1].xyz );
				if( rho<=l[3].y ) att=0.0;
				else if( rho<=l[3].x ) att*=(rho-l[3].y)/(l[3].x-l[3].y);	//dvFalloff 1
			}
		}
		float nd=dot( n,dir );
		diffuse+=clamp( nd,0.0,1.0 )*att*l[2].rgb;
		if( uSpecular.x>0.0 && nd>0.0 ){
			//D3DRENDERSTATE_LOCALVIEWER; the specular colour of every light is white
			float t=dot( n,normalize( dir-normalize( eye.xyz ) ) );
			if( t>0.0 ) specular+=vec3( pow( t,uSpecular.y )*att );
		}
	}
	vec4 c=vec4( (uAmbient+diffuse)*mat.rgb,mat.a );
	if( uVertexColor==2 ) c.rgb+=aColor.rgb;
	vColor=vFlatColor=clamp( c,0.0,1.0 );
	vSpecular=vFlatSpecular=clamp( specular*uSpecular.x,0.0,1.0 );

	vTexCoords=aTexCoords;
	vSphere=vec2( 0.5+0.5*n.x,0.5-0.5*n.y );	//D3DTSS_TCI_CAMERASPACENORMAL through the original's sphere_mat
	vFogZ=eye.z;
}
)";

static const char *fragment_shader=R"(#version 330
uniform sampler2D uTex[8];
uniform ivec3 uTexMode[8];	//blend; coordinates: 0,1 vertex set, 2 sphere map; 1 if the texture's alpha counts
uniform mat3x2 uTexMat[8];
uniform vec4 uBump[8];
uniform int uTexCount;
uniform int uFlat;
uniform float uAlphaRef;	//negative: no alpha test
uniform vec4 uFogColor;		//a: 1 when fog is on
uniform vec2 uFogRange;
uniform float uLodBias;

in vec4 vColor;
flat in vec4 vFlatColor;
in vec3 vSpecular;
flat in vec3 vFlatSpecular;
in vec4 vTexCoords;
in vec2 vSphere;
in float vFogZ;

out vec4 oColor;

vec2 shift=vec2( 0.0 );		//what a bump layer adds to the coordinates of the layer after it

vec2 coords( int i ){
	int src=uTexMode[i].y;
	vec2 tc=uTexMat[i]*vec3( src==2 ? vSphere : src==1 ? vTexCoords.zw : vTexCoords.xy,1.0 )+shift;
	shift=vec2( 0.0 );
	return tc;
}

//D3DTSS_COLOROP with arg1 the texture and arg2 the result so far, D3DTSS_ALPHAOP modulate or keep
vec4 layer( int i,vec4 c,vec4 t ){
	int blend=uTexMode[i].x;
	vec3 r=c.rgb;
	if( blend==1 ) r=mix( c.rgb,t.rgb,t.a );
	else if( blend==2 ) r=c.rgb*t.rgb;
	else if( blend==3 ) r=c.rgb+t.rgb;
	else if( blend==4 ) r=vec3( 4.0*dot( t.rgb-0.5,c.rgb-0.5 ) );
	else if( blend==5 ) r=c.rgb*t.rgb*2.0;
	else if( blend==6 ) shift=vec2( dot( uBump[i].xz,t.rg ),dot( uBump[i].yw,t.rg ) );
	return vec4( clamp( r,0.0,1.0 ),uTexMode[i].z!=0 ? c.a*t.a : c.a );
}

#define LAYER( i ) if( i<uTexCount ) c=layer( i,c,texture( uTex[i],coords( i ),uLodBias ) );

void main(){
	vec4 c=uFlat!=0 ? vFlatColor : vColor;
	LAYER( 0 )
	LAYER( 1 )
	LAYER( 2 )
	LAYER( 3 )
	LAYER( 4 )
	LAYER( 5 )
	LAYER( 6 )
	LAYER( 7 )
	//D3DRENDERSTATE_ALPHAFUNC greater, on 8 bit alpha
	if( uAlphaRef>=0.0 && floor( c.a*255.0+0.5 )<=uAlphaRef ) discard;
	c.rgb=min( c.rgb+(uFlat!=0 ? vFlatSpecular : vSpecular),1.0 );
	//fog by camera space depth, per pixel (the original's table fog with D3DPRASTERCAPS_WFOG)
	if( uFogColor.a!=0.0 ) c.rgb=mix( uFogColor.rgb,c.rgb,clamp( (uFogRange.y-vFogZ)/(uFogRange.y-uFogRange.x),0.0,1.0 ) );
	oColor=c;
}
)";

enum{
	U_PROJ,U_WORLDVIEW,U_NORMAL,U_HALFPIXEL,U_LIGHTS,U_LIGHTING,U_AMBIENT,U_COLOR,U_SPECULAR,U_VERTEXCOLOR,
	U_TEX,U_TEXMODE,U_TEXMAT,U_BUMP,U_TEXCOUNT,U_FLAT,U_ALPHAREF,U_FOGCOLOR,U_FOGRANGE,U_LODBIAS,
	U_COUNT
};
static const char *uniform_names[U_COUNT]={
	"uProj","uWorldView","uNormal","uHalfPixel","uLights","uLighting","uAmbient","uColor","uSpecular","uVertexColor",
	"uTex","uTexMode","uTexMat","uBump","uTexCount","uFlat","uAlphaRef","uFogColor","uFogRange","uLodBias"
};

enum{
	D_RASTER=1,		//viewport, z mode, wireframe, antialias
	D_PROJ=2,
	D_VIEW=4,		//view matrix and the lights, which go to the shader in camera space
	D_WORLD=8,
	D_STATE=16		//the render state and what it is combined with: ambient, fog, flipped triangles
};

// Direct3D took these colours as one 0xRRGGBB number: each channel cut off to a whole number, not rounded, and
// not limited to 8 bit, so what a channel has above 255 lands in the channel above it (and a negative one fills
// them). The forest's sky of 196,266,324 is 197,11,68.
static void color8( const float rgb[3],float out[3] ){
	unsigned n=(unsigned( int( rgb[0]*255.0f ) )<<16)|(unsigned( int( rgb[1]*255.0f ) )<<8)|unsigned( int( rgb[2]*255.0f ) );
	for( int k=0;k<3;++k ) out[k]=(n>>(16-8*k) & 255)/255.0f;
}

// A 4x3 matrix (rows: i,j,k,translation) as the 4x4 GL wants.
static void matrix4( const gxScene::Matrix &m,float out[16] ){
	for( int r=0;r<4;++r ){
		memcpy( out+r*4,m.elements[r],12 );
		out[r*4+3]=r==3;
	}
}

// v through m; w is 1 for a position, 0 for a direction.
static void transform( const gxScene::Matrix &m,const float v[3],float w,float out[3] ){
	for( int c=0;c<3;++c ) out[c]=v[0]*m.elements[0][c]+v[1]*m.elements[1][c]+v[2]*m.elements[2][c]+w*m.elements[3][c];
}

static void cross( const float a[3],const float b[3],float s,float out[3] ){
	out[0]=s*(a[1]*b[2]-a[2]*b[1]);
	out[1]=s*(a[2]*b[0]-a[0]*b[2]);
	out[2]=s*(a[0]*b[1]-a[1]*b[0]);
}

gxScene::gxScene( gxGraphics *g,gxCanvas *t ):graphics(g),target(t),tris_drawn(0),
antialias(false),wireframe(false),flipped(false),ortho_proj(false),
ambient{},ambient2{},fogcolor{},fogrange_nr(1),fogrange_fr(1000),lod_bias(0),
fogmode(FOG_NONE),zmode(ZMODE_NORMAL),
vp_x(0),vp_y(0),vp_w(t->getWidth()),vp_h(t->getHeight()),
frustum_nr(1),frustum_fr(1000),frustum_w(1),frustum_h(1),
program(0),dirty(~0),active(false){
	static const float gray[]={.5f,.5f,.5f};
	setAmbient( gray );
	setViewMatrix( 0 );
	setWorldMatrix( 0 );
	memset( &rs,0,sizeof(rs) );
	rs.color[0]=rs.color[1]=rs.color[2]=rs.alpha=1;

	//raylib logs what the compiler says and returns 0 or its own default shader on failure
	program=rlLoadShaderCode( vertex_shader,fragment_shader );
	if( program && glGetUniformLocation( program,"uWorldView" )<0 ) program=0;
	if( !program ) return;
	for( int k=0;k<U_COUNT;++k ) locs[k]=glGetUniformLocation( program,uniform_names[k] );
	static const int units[]={0,1,2,3,4,5,6,7};
	glUseProgram( program );
	glUniform1iv( locs[U_TEX],MAX_TEXTURES,units );
	glUseProgram( 0 );
}

gxScene::~gxScene(){
	while( _allLights.size() ) freeLight( *_allLights.begin() );
	if( program ) glDeleteProgram( program );
}

// All 8 layers are always there, in one pass; the game's "bump mapping" layer included.
int  gxScene::hwTexUnits(){ return MAX_TEXTURES; }
int  gxScene::gfxDriverCaps3D(){ return 110; }

void gxScene::setWBuffer( bool enable ){}
void gxScene::setHWMultiTex( bool enable ){}
void gxScene::setDither( bool enable ){}

// Antialiasing is the window's 4x multisampling, in fullscreen only (see flush).
void gxScene::setAntialias( bool n ){
	antialias=n;dirty|=D_RASTER;
}

void gxScene::setWireframe( bool n ){
	wireframe=n;dirty|=D_RASTER;
}

void gxScene::setFlippedTris( bool n ){
	flipped=n;dirty|=D_STATE;
}

void gxScene::setAmbient( const float rgb[3] ){
	color8( rgb,ambient );dirty|=D_STATE;
}

void gxScene::setAmbient2( const float rgb[3] ){
	color8( rgb,ambient2 );dirty|=D_STATE;
}

void gxScene::setFogColor( const float rgb[3] ){
	color8( rgb,fogcolor );dirty|=D_STATE;
}

void gxScene::setFogRange( float nr,float fr ){
	fogrange_nr=nr;fogrange_fr=fr;dirty|=D_STATE;
}

void gxScene::setFogMode( int n ){
	fogmode=n;dirty|=D_STATE;
}

void gxScene::setZMode( int n ){
	zmode=n;dirty|=D_RASTER;
}

// Direct3D 7 refuses a viewport that does not lie within the render target (IDirect3DDevice7::SetViewport
// returns E_INVALIDARG, tried on all three device types) and keeps the one it has; the original never looked
// at the result. So the game's 512x512 security camera on a 640x480 back buffer draws to, and clears, whatever
// viewport was set before it, with its own projection.
// ponytail: a negative size whose far edge is still inside the target (10,10,-2,10) passed Direct3D's test as
// a viewport 4 billion pixels wide; it is refused here like the others. Nothing sane asks for one.
void gxScene::setViewport( int x,int y,int w,int h ){
	if( x<0 || y<0 || w<0 || h<0 || w>target->getWidth()-x || h>target->getHeight()-y ) return;
	vp_x=x;vp_y=y;vp_w=w;vp_h=h;dirty|=D_RASTER;
}

void gxScene::setOrthoProj( float nr,float fr,float w,float h ){
	frustum_nr=nr;frustum_fr=fr;frustum_w=w;frustum_h=h;ortho_proj=true;dirty|=D_PROJ;
}

void gxScene::setPerspProj( float nr,float fr,float w,float h ){
	frustum_nr=nr;frustum_fr=fr;frustum_w=w;frustum_h=h;ortho_proj=false;dirty|=D_PROJ;
}

static const gxScene::Matrix identity={ {{1,0,0},{0,1,0},{0,0,1},{0,0,0}} };

void gxScene::setViewMatrix( const Matrix *m ){
	viewmatrix=m ? *m : identity;dirty|=D_VIEW;
}

void gxScene::setWorldMatrix( const Matrix *m ){
	worldmatrix=m ? *m : identity;dirty|=D_WORLD;
}

// The brushes hand over the same state for run after run of surfaces. Within one RenderWorld neither the
// texture matrices behind the pointers nor the canvases' pixels can change, so equal bytes mean equal state.
void gxScene::setRenderState( const RenderState &state ){
	if( !(dirty & D_STATE) && !memcmp( &rs,&state,sizeof(rs) ) ) return;
	memcpy( &rs,&state,sizeof(rs) );
	dirty|=D_STATE;
}

void gxScene::setTextureLodBias( float bias ){
	lod_bias=bias;
}

// The Direct3D viewport in back buffer pixels, on a window that may show the back buffer stretched (the same
// mapping as the 2D clip rect in gxcanvas.cpp). Direct3D drew nothing outside of it and cleared only inside.
void gxScene::setViewportGL(){
	int fw=GetRenderWidth(),fh=GetRenderHeight(),w=target->getWidth(),h=target->getHeight();
	int x0=vp_x*fw/w,x1=(vp_x+vp_w)*fw/w,y0=vp_y*fh/h,y1=(vp_y+vp_h)*fh/h;
	glViewport( x0,fh-y1,x1-x0,y1-y0 );
	glScissor( x0,fh-y1,x1-x0,y1-y0 );
}

void gxScene::setZModeGL(){
	if( zmode==ZMODE_DISABLE ) glDisable( GL_DEPTH_TEST );
	else glEnable( GL_DEPTH_TEST );
	glDepthMask( zmode==ZMODE_NORMAL );
}

// Brings GL up to the recorded state.
void gxScene::flush(){
	if( dirty & D_RASTER ){
		setViewportGL();
		setZModeGL();
		glPolygonMode( GL_FRONT_AND_BACK,wireframe ? GL_LINE : GL_FILL );
		// The original only set D3DRENDERSTATE_ANTIALIAS, on a render target made without the antialiasing hint:
		// nothing happened in a window ("This option only takes effect in fullscreen", the game's options menu),
		// and in fullscreen it was up to the driver.
		if( antialias && IsWindowFullscreen() ) glEnable( GL_MULTISAMPLE );
		else glDisable( GL_MULTISAMPLE );
		// Direct3D 7 has its pixel centres on whole coordinates, GL half a pixel further right and down. The
		// game knows: it draws its full screen passes half a pixel up and left to land texels on pixels, and
		// its blur lives off not doing so.
		// Vertically the shift stops 1/128 pixel short (as Wine does it): an edge exactly on a row of pixel
		// centres belongs to the triangle below it in Direct3D, but to the one above it in GL, whose rows count
		// upwards. Horizontally both agree.
		// ponytail: that 1/128 pixel shows as up to 2/255 of the row above in a texel on pixel pass. Move the
		// texture coordinates back by dFdy/128 in the shader if that ever matters.
		glUniform2f( locs[U_HALFPIXEL],1.0f/vp_w,-63.0f/64/vp_h );
	}
	if( dirty & D_PROJ ){
		//the original's projection matrices, with z'=2z-w
		float m[16]={},nr=frustum_nr,fr=frustum_fr;
		if( ortho_proj ){
			float Q=1/(fr-nr);
			m[0]=2/frustum_w;m[5]=2/frustum_h;m[10]=2*Q;m[14]=-2*Q*nr-1;m[15]=1;
		}else{
			float Q=fr/(fr-nr);
			m[0]=2*nr/frustum_w;m[5]=2*nr/frustum_h;m[10]=2*Q-1;m[11]=1;m[14]=-2*Q*nr;
		}
		glUniformMatrix4fv( locs[U_PROJ],1,GL_FALSE,m );
	}
	if( dirty & D_VIEW ){
		float l[8][16]={};
		for( int k=0;k<_curLights.size();++k ){
			const gxLight *t=_curLights[k];
			float *p=l[k];
			transform( viewmatrix,t->position,1,p );
			p[3]=t->type;
			transform( viewmatrix,t->direction,0,p+4 );
			float d=sqrtf( p[4]*p[4]+p[5]*p[5]+p[6]*p[6] );
			if( d>0 ){ p[4]/=d;p[5]/=d;p[6]/=d; }
			p[7]=1/t->range;
			memcpy( p+8,t->color,12 );
			p[12]=cosf( t->inner_angle/2 );p[13]=cosf( t->outer_angle/2 );
		}
		glUniformMatrix4fv( locs[U_LIGHTS],8,GL_FALSE,l[0] );
	}
	if( dirty & (D_VIEW|D_WORLD) ){
		Matrix wv;
		for( int r=0;r<4;++r ) transform( viewmatrix,worldmatrix.elements[r],r==3,wv.elements[r] );
		float m[16];
		matrix4( wv,m );
		glUniformMatrix4fv( locs[U_WORLDVIEW],1,GL_FALSE,m );
		//normals go through the inverse transpose: the cofactors, sign of the determinant kept
		const float *i=wv.elements[0],*j=wv.elements[1],*k=wv.elements[2];
		float n[9];
		cross( j,k,1,n );
		float s=i[0]*n[0]+i[1]*n[1]+i[2]*n[2]<0 ? -1.0f : 1.0f;
		cross( j,k,s,n );cross( k,i,s,n+3 );cross( i,j,s,n+6 );
		glUniformMatrix3fv( locs[U_NORMAL],1,GL_FALSE,n );
	}
	if( dirty & D_STATE ){
		int fx=rs.fx;
		static const float white[]={1,1,1};

		//lights and ambient: none and white (fullbright), no directional ones and ambient2, or all
		glUniform2i( locs[U_LIGHTING],(fx & FX_FULLBRIGHT) ? 0 : (int)_curLights.size(),(fx & FX_CONDLIGHT) ? 1 : 0 );
		glUniform3fv( locs[U_AMBIENT],1,(fx & FX_FULLBRIGHT) ? white : (fx & FX_CONDLIGHT) ? ambient2 : ambient );

		//material
		float sh=rs.shininess;
		glUniform4f( locs[U_COLOR],rs.color[0],rs.color[1],rs.color[2],rs.alpha );
		glUniform2f( locs[U_SPECULAR],sh>0 ? (sh<1 ? sh : 1) : 0,sh*128 );
		glUniform1i( locs[U_VERTEXCOLOR],(fx & FX_EMISSIVE) ? 2 : (fx & FX_VERTEXCOLOR) ? 1 : 0 );
		glUniform1i( locs[U_FLAT],(fx & FX_FLATSHADED) ? 1 : 0 );
		glUniform1f( locs[U_ALPHAREF],!(fx & FX_ALPHATEST) ? -1 : (fx & FX_VERTEXALPHA) ? 0 : int( 128*rs.alpha ) );

		glUniform4f( locs[U_FOGCOLOR],fogcolor[0],fogcolor[1],fogcolor[2],fogmode==FOG_LINEAR && !(fx & FX_NOFOG) );
		glUniform2f( locs[U_FOGRANGE],fogrange_nr,fogrange_fr );

		//D3DCULL_CCW: clockwise triangles face the camera
		if( fx & FX_DOUBLESIDED ){
			glDisable( GL_CULL_FACE );
		}else{
			glEnable( GL_CULL_FACE );
			glFrontFace( flipped ? GL_CCW : GL_CW );
		}

		switch( rs.blend ){
		case BLEND_ALPHA:
			glEnable( GL_BLEND );
			glBlendFunc( GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA );
			break;
		case BLEND_MULTIPLY:
			glEnable( GL_BLEND );
			glBlendFunc( GL_DST_COLOR,GL_ZERO );
			break;
		case BLEND_ADD:
			glEnable( GL_BLEND );
			glBlendFunc( GL_SRC_ALPHA,GL_ONE );
			break;
		default:
			glDisable( GL_BLEND );
		}

		//texture layers; one without canvas or with blend 0 is left out and the ones after it move up
		int n=0,mode[MAX_TEXTURES][3];
		float mat[MAX_TEXTURES][6],bump[MAX_TEXTURES][4];
		for( int k=0;k<MAX_TEXTURES;++k ){
			const RenderState::TexState &ts=rs.tex_states[k];
			if( !ts.canvas || !ts.blend ) continue;
			int flags=ts.canvas->getFlags();
			glActiveTexture( GL_TEXTURE0+n );
			glBindTexture( GL_TEXTURE_2D,ts.canvas->glTexture() );
			// ponytail: a cube map is drawn as a plain 2D texture with the vertex coordinates, since the canvases
			// have no cube faces (the game has no cube maps). Needs gxCanvas cube textures and a samplerCube path.
			bool sphere=(flags & (gxCanvas::CANVAS_TEX_SPHERE|gxCanvas::CANVAS_TEX_CUBE))==gxCanvas::CANVAS_TEX_SPHERE;
			mode[n][0]=ts.blend;
			mode[n][1]=sphere ? 2 : (ts.flags & TEX_COORDS2) ? 1 : 0;
			mode[n][2]=(flags & gxCanvas::CANVAS_TEX_ALPHA) ? 1 : 0;
			//u,v are transformed as (u,v,1): the translation is in row 2 (texture.cpp)
			static const float ident[]={1,0,0,1,0,0};
			if( ts.matrix && !sphere ){
				for( int r=0;r<3;++r ) memcpy( mat[n]+r*2,ts.matrix->elements[r],8 );
			}else{
				memcpy( mat[n],ident,sizeof(ident) );
			}
			memcpy( bump[n],ts.bump_mat,sizeof(ts.bump_mat) );
			++n;
		}
		glUniform1i( locs[U_TEXCOUNT],n );
		if( n ){
			glUniform3iv( locs[U_TEXMODE],n,mode[0] );
			glUniformMatrix3x2fv( locs[U_TEXMAT],n,GL_FALSE,mat[0] );
			glUniform4fv( locs[U_BUMP],n,bump[0] );
		}
	}
	dirty=0;
}

bool gxScene::begin( const std::vector<gxLight*> &lights ){
	if( !program ) return false;

	//2D first: what waits in rlgl's batch and back buffer pixels still in memory (the last unlock writes them out)
	rlDrawRenderBatchActive();
	target->lock();
	target->unlock();

	_curLights.assign( lights.begin(),lights.begin()+std::min<size_t>( lights.size(),8 ) );

	glBindFramebuffer( GL_FRAMEBUFFER,0 );
	glUseProgram( program );
	glUniform1f( locs[U_LODBIAS],lod_bias );
	glEnable( GL_SCISSOR_TEST );
	glDisable( GL_STENCIL_TEST );
	glDisable( GL_SAMPLE_ALPHA_TO_COVERAGE );
	glColorMask( 1,1,1,1 );
	glDepthFunc( GL_LEQUAL );
	glCullFace( GL_BACK );
	glBlendEquation( GL_FUNC_ADD );
	glProvokingVertex( GL_FIRST_VERTEX_CONVENTION );	//D3DSHADE_FLAT takes the first vertex

	dirty=~0;
	active=true;
	return true;
}

void gxScene::clear( const float rgb[3],float alpha,float z,bool clear_argb,bool clear_z ){
	if( !active || (!clear_argb && !clear_z) ) return;
	float c[3];
	color8( rgb,c );
	setViewportGL();
	glDepthMask( GL_TRUE );
	glClearColor( c[0],c[1],c[2],alpha );
	glClearDepth( z );
	glClear( (clear_argb ? GL_COLOR_BUFFER_BIT : 0)|(clear_z ? GL_DEPTH_BUFFER_BIT : 0) );
	dirty|=D_RASTER;
}

// The triangle indices count from first_vert, as in the original's DrawIndexedPrimitiveVB.
void gxScene::render( gxMesh *m,int first_vert,int vert_cnt,int first_tri,int tri_cnt ){
	if( !active ) return;
	flush();
	m->bind();
	glDrawElementsBaseVertex( GL_TRIANGLES,tri_cnt*3,GL_UNSIGNED_SHORT,(void*)(first_tri*3*sizeof(unsigned short)),first_vert );
	tris_drawn+=tri_cnt;
}

void gxScene::end(){
	if( !active ) return;
	active=false;
	glViewport( 0,0,GetRenderWidth(),GetRenderHeight() );
	glDisable( GL_SCISSOR_TEST );
	glDisable( GL_DEPTH_TEST );
	glDisable( GL_CULL_FACE );
	glDisable( GL_BLEND );
	glEnable( GL_MULTISAMPLE );
	glDepthMask( GL_TRUE );
	glFrontFace( GL_CCW );
	glPolygonMode( GL_FRONT_AND_BACK,GL_FILL );
	glProvokingVertex( GL_LAST_VERTEX_CONVENTION );
	glBindVertexArray( 0 );
	glActiveTexture( GL_TEXTURE0 );
	glBindTexture( GL_TEXTURE_2D,0 );
	glUseProgram( 0 );
}

gxLight *gxScene::createLight( int flags ){
	gxLight *l=new gxLight( this,flags );
	_allLights.insert( l );
	return l;
}

void gxScene::freeLight( gxLight *l ){
	if( _allLights.erase( l ) ) delete l;
}

int gxScene::getTrianglesDrawn()const{
	return tris_drawn;
}
