#ifndef GXSCENE_H
#define GXSCENE_H

#include <set>
#include <vector>

#include "gxlight.h"

class gxCanvas;
class gxMesh;
class gxGraphics;

// The 3D renderer. Created through gxGraphics::createScene; always renders to the back buffer.
// The semantics of every state setter are those of REF gxruntime/gxscene.cpp (Direct3D 7 fixed function).
// Setters only record state; it reaches GL at the next clear() or render(), so they may be called at any
// time. GL is only touched between begin() and end() (and when the scene is created or deleted).
class gxScene{
public:
	gxGraphics *graphics;

	gxScene( gxGraphics *graphics,gxCanvas *target );
	~gxScene();

	/***** GX INTERFACE *****/
	enum{
		MAX_TEXTURES=	8
	};
	enum{
		FX_FULLBRIGHT=	0x0001,
		FX_VERTEXCOLOR=	0x0002,
		FX_FLATSHADED=	0x0004,
		FX_NOFOG=		0x0008,
		FX_DOUBLESIDED=	0x0010,
		FX_VERTEXALPHA=	0x0020,

		FX_ALPHATEST=	0x2000,
		FX_CONDLIGHT=	0x4000,
		FX_EMISSIVE=	0x8000
	};
	enum{
		BLEND_REPLACE=	0,
		BLEND_ALPHA=	1,
		BLEND_MULTIPLY=	2,
		BLEND_ADD=		3,
		BLEND_DOT3=		4,
		BLEND_MULTIPLY2=5,
		BLEND_BUMPENVMAP=6		//texture blend only: shifts where the next layer is sampled, see bump_mat
	};
	enum{
		ZMODE_NORMAL=	0,
		ZMODE_DISABLE=	1,
		ZMODE_CMPONLY=	2
	};
	enum{
		FOG_NONE=		0,
		FOG_LINEAR=		1
	};
	enum{
		TEX_COORDS2=	0x0001
	};
	// Rows 0..2 are the i,j,k basis vectors, row 3 the translation (same layout as Transform in ../blitz3d/geom.h).
	struct Matrix{
		float elements[4][3];
	};
	struct RenderState{
		float color[3];
		float shininess,alpha;
		int blend,fx;
		struct TexState{
			gxCanvas *canvas;
			const Matrix *matrix;
			int blend,flags;
			// For BLEND_BUMPENVMAP (D3DTOP_BUMPENVMAP as the game's Blitz3D build set it up): with du,dv the
			// red and green of this layer (0..1), the next layer is sampled at
			// u+bump_mat[0][0]*du+bump_mat[1][0]*dv, v+bump_mat[0][1]*du+bump_mat[1][1]*dv.
			float bump_mat[2][2];
		}tex_states[MAX_TEXTURES];
	};

	//state
	int  hwTexUnits();
	int  gfxDriverCaps3D();

	void setWBuffer( bool enable );
	void setHWMultiTex( bool enable );
	void setDither( bool enable );
	void setAntialias( bool enable );
	void setWireframe( bool enable );
	void setFlippedTris( bool enable );
	void setAmbient( const float rgb[3] );
	void setAmbient2( const float rgb[3] );
	void setFogColor( const float rgb[3] );
	void setFogRange( float nr,float fr );
	void setFogMode( int mode );
	void setZMode( int mode );
	void setViewport( int x,int y,int w,int h );
	void setOrthoProj( float nr,float fr,float nr_w,float nr_h );
	void setPerspProj( float nr,float fr,float nr_w,float nr_h );
	void setViewMatrix( const Matrix *matrix );
	void setWorldMatrix( const Matrix *matrix );
	void setRenderState( const RenderState &state );
	// Mipmap level bias of every texture layer (D3DTSS_MIPMAPLODBIAS), for TextureLodBias. Default 0.
	void setTextureLodBias( float bias );

	//rendering
	bool begin( const std::vector<gxLight*> &lights );
	void clear( const float rgb[3],float alpha,float z,bool clear_argb,bool clear_z );
	void render( gxMesh *mesh,int first_vert,int vert_cnt,int first_tri,int tri_cnt );
	void end();

	//lighting
	gxLight *createLight( int flags );
	void freeLight( gxLight *l );

	//info
	int getTrianglesDrawn()const;

private:
	gxCanvas *target;
	int tris_drawn;

	std::set<gxLight*> _allLights;
	std::vector<gxLight*> _curLights;

	//recorded state
	bool antialias,wireframe,flipped,ortho_proj;
	float ambient[3],ambient2[3],fogcolor[3],fogrange_nr,fogrange_fr,lod_bias;
	int fogmode,zmode;
	int vp_x,vp_y,vp_w,vp_h;
	float frustum_nr,frustum_fr,frustum_w,frustum_h;
	Matrix viewmatrix,worldmatrix;
	RenderState rs;

	//GL side
	unsigned program;
	int locs[32];
	int dirty;				//what of the recorded state GL does not have yet
	bool active;			//between begin and end

	void setViewportGL();
	void setZModeGL();
	void flush();
};

#endif
