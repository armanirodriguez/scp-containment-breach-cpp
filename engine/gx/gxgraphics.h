#ifndef GXGRAPHICS_H
#define GXGRAPHICS_H

#include <set>
#include <string>

#include "gxfont.h"
#include "gxcanvas.h"
#include "gxscene.h"
#include "gxmesh.h"

class gxRuntime;

// Created and destroyed only by gxRuntime::openGraphics/closeGraphics.
// The back buffer is the window's default framebuffer; flip() presents it.
// Every loader here resolves its file name with bbResolvePath (../api/bbpath.h).
class gxGraphics{
public:
	gxRuntime *runtime;

	gxGraphics( gxRuntime *runtime,int w,int h,int d,int flags );
	~gxGraphics();

	/***** GX INTERFACE *****/
	enum{
		GRAPHICS_WINDOWED=1,	//windowed mode
		GRAPHICS_SCALED=2,		//scaled window
		GRAPHICS_3D=4,			//3d mode! Hurrah!
		GRAPHICS_AUTOSUSPEND=8	//suspend graphics when app suspended
	};

	//MANIPULATORS
	// flip presents the back buffer, synced to the display when vwait is set. What the back buffer holds
	// afterwards is undefined: every frame has to be drawn in full. vwait() does nothing.
	void vwait();
	void flip( bool vwait );

	//SPECIAL! stretched copy between canvases (used to cut texture frames out of a loaded image)
	void copy( gxCanvas *dest,int dx,int dy,int dw,int dh,gxCanvas *src,int sx,int sy,int sw,int sh );

	//ACCESSORS
	int getWidth()const;
	int getHeight()const;
	int getDepth()const;
	int getScanLine()const;
	int getAvailVidmem()const;
	int getTotalVidmem()const;

	// The game only draws to the back buffer. The front canvas is the default SetBuffer target
	// in 2D mode and what Print/Write/Input draw to; it is the same object as the back canvas.
	gxCanvas *getFrontCanvas()const;
	gxCanvas *getBackCanvas()const;
	gxFont *getDefaultFont()const;

	//OBJECTS: load* return 0 on failure, verify* return their argument if it is alive, else 0.
	gxCanvas *createCanvas( int width,int height,int flags );
	gxCanvas *loadCanvas( const std::string &file,int flags );
	gxCanvas *verifyCanvas( gxCanvas *canvas );
	void freeCanvas( gxCanvas *canvas );

	gxFont *loadFont( const std::string &font,int height,int flags );
	gxFont *verifyFont( gxFont *font );
	void freeFont( gxFont *font );

	gxScene *createScene( int flags );
	gxScene *verifyScene( gxScene *scene );
	void freeScene( gxScene *scene );

	gxMesh *createMesh( int max_verts,int max_tris,int flags );
	gxMesh *verifyMesh( gxMesh *mesh );
	void freeMesh( gxMesh *mesh );

private:
	int width,height,depth,flags;
	gxCanvas *front_canvas,*back_canvas;
	gxFont *def_font;

	std::set<gxFont*> font_set;
	std::set<gxCanvas*> canvas_set;
	std::set<gxMesh*> mesh_set;
	std::set<gxScene*> scene_set;
};

#endif
