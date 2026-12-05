#ifndef GXCANVAS_H
#define GXCANVAS_H

#include <string>
#include <vector>

class gxFont;
class gxGraphics;

// A 2D drawing surface: the back buffer, an image frame, or a texture.
// Colours are 0xAARRGGBB. Created only through gxGraphics.
//
// Every canvas except the back buffer is a block of 32 bit pixels in memory that all 2D operations work on in
// software, mirrored into a GL texture when one is asked for. The back buffer is the window's default
// framebuffer: operations on it are drawn with GL at once (see gxcanvas.cpp for the GL state involved).
class gxCanvas{
public:
	gxCanvas( gxGraphics *graphics,int width,int height,int flags,bool back_buffer=false );
	~gxCanvas();

	// For the 3D renderer: the GL_TEXTURE_2D id of this canvas with its current pixels uploaded (and mipmaps
	// rebuilt). The id stays the same for the life of the canvas. Wrap and filter parameters are set on the
	// texture object once, from the canvas flags: CLAMPU/CLAMPV give CLAMP_TO_EDGE else REPEAT, filtering is
	// linear, trilinear when the canvas has mipmaps (MIPMAP without VIDMEM). Texel row 0 is the top row of the
	// canvas, so Blitz v coordinates are used as they are. A canvas without TEX_ALPHA/TEX_MASK is GL_RGB8 (its
	// alpha samples as 1), the others GL_RGBA8.
	// Changes no GL state: when it has to upload it binds the texture to the active unit and puts the previous
	// binding back. 0 for the back buffer.
	unsigned glTexture();
	// True for the canvas that is the window's default framebuffer.
	bool isBackBuffer()const{ return back; }

	// DirectDraw kept a system-memory copy for lost surfaces; nothing to do on OpenGL.
	void backup()const{}

	/***** GX INTERFACE *****/
	enum{
		CANVAS_TEX_RGB=			0x0001,
		CANVAS_TEX_ALPHA=		0x0002,
		CANVAS_TEX_MASK=		0x0004,
		CANVAS_TEX_MIPMAP=		0x0008,
		CANVAS_TEX_CLAMPU=		0x0010,
		CANVAS_TEX_CLAMPV=		0x0020,
		CANVAS_TEX_SPHERE=		0x0040,
		CANVAS_TEX_CUBE=		0x0080,
		CANVAS_TEX_VIDMEM=		0x0100,
		CANVAS_TEX_HICOLOR=		0x0200,

		CANVAS_TEXTURE=			0x10000,
		CANVAS_NONDISPLAY=		0x20000,
		CANVAS_HIGHCOLOR=		0x40000
	};

	enum{
		CUBEMODE_REFLECTION=1,
		CUBEMODE_NORMAL=2,
		CUBEMODE_POSITION=3,

		CUBESPACE_WORLD=0,
		CUBESPACE_CAMERA=4
	};

	//MANIPULATORS
	void setFont( gxFont *font );
	void setMask( unsigned argb );
	void setColor( unsigned argb );
	void setClsColor( unsigned argb );
	void setOrigin( int x,int y );
	void setHandle( int x,int y );
	void setViewport( int x,int y,int w,int h );

	void cls();
	void plot( int x,int y );
	void line( int x,int y,int x2,int y2 );
	void rect( int x,int y,int w,int h,bool solid );
	void oval( int x,int y,int w,int h,bool solid );
	void text( int x,int y,const std::string &t );
	static bool log_text;	//automation "texts": text() also prints "text x,y: string" to stdout
	void blit( int x,int y,gxCanvas *src,int src_x,int src_y,int src_w,int src_h,bool solid );

	bool collide( int x,int y,const gxCanvas *src,int src_x,int src_y,bool solid )const;
	bool rect_collide( int x,int y,int rect_x,int rect_y,int rect_w,int rect_h,bool solid )const;

	// lock/unlock nest. The *Fast calls do no origin/viewport handling; setPixel/getPixel honour both.
	// Unlike the original, *Fast calls also work unlocked and ignore positions outside the canvas. On the back
	// buffer the first *Fast call reads the whole frame back and unlock (or the next drawing operation) writes
	// a changed frame out again.
	bool lock()const;
	void setPixel( int x,int y,unsigned argb );
	void setPixelFast( int x,int y,unsigned argb ){
		unsigned i=y*width+x;	//one index, as in the original: an x past the end of a row lands in the next row
		if( i>=npix ) return;
		if( !pix ) fetch();
		pix[i]=argb|opaque;
		if( (unsigned)x>=(unsigned)width ) y=i/width;
		if( y<dirty_y0 ) dirty_y0=y;
		if( y>=dirty_y1 ) dirty_y1=y+1;
	}
	void copyPixel( int x,int y,gxCanvas *src,int src_x,int src_y );
	void copyPixelFast( int x,int y,gxCanvas *src,int src_x,int src_y ){
		setPixelFast( x,y,src->getPixelFast( src_x,src_y ) );
	}
	unsigned getPixel( int x,int y )const;
	unsigned getPixelFast( int x,int y )const{
		unsigned i=y*width+x;
		if( i>=npix ) return 0;
		if( !pix ) fetch();
		return pix[i];
	}
	void unlock()const;

	void setCubeMode( int mode );
	void setCubeFace( int face );

	//ACCESSORS
	int getWidth()const;
	int getHeight()const;
	// Bits per pixel; 0 means "not usable as a pixel buffer" (the core then rejects the canvas).
	int getDepth()const;
	int getFlags()const{ return flags; }
	int cubeMode()const{ return cube_mode; }
	void getOrigin( int *x,int *y )const;
	void getHandle( int *x,int *y )const;
	void getViewport( int *x,int *y,int *w,int *h )const;
	unsigned getMask()const;
	unsigned getColor()const;
	unsigned getClsColor()const;

private:
	friend class gxGraphics;

	struct Box{ int l,t,r,b; };

	int flags,cube_mode;
	gxGraphics *graphics;
	int width,height;
	bool back;				//the window's framebuffer
	unsigned opaque;		//0xff000000 for a canvas without alpha channel (its alpha always reads 255), else 0

	// Pixels, top row first. pix points at them while they are current and is null while the GL side is newer:
	// for a texture after a copy from the back buffer, for the back buffer whenever no frame has been read back.
	mutable std::vector<unsigned> pixels;
	mutable unsigned *pix;
	unsigned npix;
	mutable int dirty_y0,dirty_y1;	//rows changed in pixels since they last went to GL
	mutable unsigned tex,tex_mask;	//GL texture (the back buffer's is a scratch one) and the mask colour baked into it
	mutable int locked_cnt;

	gxFont *font;
	Box vp;
	int origin_x,origin_y,handle_x,handle_y;
	unsigned mask_argb,color_argb,clsColor_argb;

	static bool clip( const Box &viewport,Box *d );
	static bool clip( const Box &viewport,Box *d,Box *s );

	bool mipmapped()const;
	void createTexture()const;
	void fetch()const;
	void flush()const;
	void begin( const Box &clip,bool blend )const;
	void end()const;
	void fill( const Box &r,unsigned argb );
	void put( const Box &d,gxCanvas *src,int src_x,int src_y,bool solid,unsigned tint );
	bool grab( const Box &d,const gxCanvas *src,int src_x,int src_y );
	void readBack( int x,int y,int w,int h,unsigned *dest )const;
	bool solidAt( int x,int y )const{ return ((getPixelFast( x,y )^mask_argb)&0xffffff)!=0; }
};

#endif
