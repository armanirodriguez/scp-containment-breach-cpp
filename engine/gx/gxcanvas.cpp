// 2D canvases on OpenGL 3.3. The drawing algorithms and their clipping are those of the Blitz3D gxcanvas.cpp
// (zlib licence, see ../LICENSE-blitz3d.txt): everything comes down to filling rectangles and copying pixels.
// On a canvas in memory that is done in software, on the back buffer the same rectangles are drawn as quads
// through rlgl's batch, so both give the same pixels.
//
// GL state. Every operation on the back buffer is complete in itself: it sets what it needs (begin), draws,
// flushes rlgl's batch and switches the scissor test off again (end). It relies on nothing the 3D renderer
// left behind except: pixel store state at its defaults, no pixel pack/unpack buffer bound, glReadBuffer of
// the window at GL_BACK, and nothing pending in rlgl's batch. What it leaves behind is listed at begin().
#include "gxcanvas.h"
#include "gxgraphics.h"
#include "gxfont.h"
#include "gxtrace.h"

#include <raylib.h>
#include <rlgl.h>
#include <external/glad.h>

#include <algorithm>
#include <math.h>
#include <stdio.h>
#include <string.h>

// Binds a texture to the active unit for an upload or download and puts the unit's own texture back.
struct Bind{
	GLint prev;
	Bind( unsigned tex ){
		glGetIntegerv( GL_TEXTURE_BINDING_2D,&prev );
		glBindTexture( GL_TEXTURE_2D,tex );
	}
	~Bind(){
		glBindTexture( GL_TEXTURE_2D,prev );
	}
};

// Makes a texture what GL draws to; target( 0 ) lets go of it and binds the window again (read and draw).
static void target( unsigned tex ){
	static unsigned fbo;
	if( !fbo ) glGenFramebuffers( 1,&fbo );
	glBindFramebuffer( GL_DRAW_FRAMEBUFFER,fbo );
	glFramebufferTexture2D( GL_DRAW_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,tex,0 );
	if( !tex ) glBindFramebuffer( GL_FRAMEBUFFER,0 );
}

static void quad( float x0,float y0,float x1,float y1,unsigned argb,unsigned tex,float u0,float v0,float u1,float v1 ){
	rlSetTexture( tex );
	rlBegin( RL_QUADS );
	rlColor4ub( argb>>16,argb>>8,argb,argb>>24 );
	rlTexCoord2f( u0,v0 );rlVertex2f( x0,y0 );
	rlTexCoord2f( u0,v1 );rlVertex2f( x0,y1 );
	rlTexCoord2f( u1,v1 );rlVertex2f( x1,y1 );
	rlTexCoord2f( u1,v0 );rlVertex2f( x1,y0 );
	rlEnd();
}

bool gxCanvas::clip( const Box &viewport,Box *d ){
	if( d->r<=d->l ||
		d->b<=d->t ||
		d->l>=viewport.r ||
		d->r<=viewport.l ||
		d->t>=viewport.b ||
		d->b<=viewport.t ) return false;
	if( d->l<viewport.l ) d->l=viewport.l;
	if( d->r>viewport.r ) d->r=viewport.r;
	if( d->t<viewport.t ) d->t=viewport.t;
	if( d->b>viewport.b ) d->b=viewport.b;
	return true;
}

bool gxCanvas::clip( const Box &viewport,Box *d,Box *s ){
	if( d->r<=d->l ||
		d->b<=d->t ||
		d->l>=viewport.r ||
		d->r<=viewport.l ||
		d->t>=viewport.b ||
		d->b<=viewport.t ) return false;
	int dx,dy;
	if( (dx=viewport.l-d->l)>0 ){ d->l+=dx;s->l+=dx; }
	if( (dx=viewport.r-d->r)<0 ){ d->r+=dx;s->r+=dx; }
	if( (dy=viewport.t-d->t)>0 ){ d->t+=dy;s->t+=dy; }
	if( (dy=viewport.b-d->b)<0 ){ d->b+=dy;s->b+=dy; }
	return true;
}

gxCanvas::gxCanvas( gxGraphics *g,int w,int h,int f,bool bb ):
flags(f),cube_mode(CUBEMODE_REFLECTION|CUBESPACE_WORLD),graphics(g),width(w),height(h),back(bb),
pix(0),npix(w*h),dirty_y0(h),dirty_y1(0),tex(0),tex_mask(0),locked_cnt(0){
	// What the original's choice of surface formats comes to on a 32 bit display: canvases made with the
	// alpha or mask flag have an alpha channel, all others are xRGB and read back with alpha 255. The flag
	// counts without CANVAS_TEXTURE too: that is the sheet LoadAnimTexture cuts its frames from.
	bool alpha=(f & (CANVAS_TEX_ALPHA|CANVAS_TEX_MASK)) || (!(f & CANVAS_TEXTURE) && (f & CANVAS_HIGHCOLOR));
	opaque=alpha ? 0 : 0xff000000;
	if( !back ){
		pixels.assign( npix,0xff000000 );	//the original's cls of every new canvas
		pix=pixels.data();
	}
	setMask( 0 );
	setColor( ~0 );
	setClsColor( 0 );
	setOrigin( 0,0 );
	setHandle( 0,0 );
	setFont( graphics->getDefaultFont() );
	setViewport( 0,0,w,h );
}

gxCanvas::~gxCanvas(){
	if( tex ) glDeleteTextures( 1,&tex );
}

/////////////
// GL SIDE //
/////////////
bool gxCanvas::mipmapped()const{
	return (flags & CANVAS_TEXTURE) && (flags & CANVAS_TEX_MIPMAP) && !(flags & CANVAS_TEX_VIDMEM);
}

// Images are only ever drawn 1:1 in 2D, textures get the sampling the original set for every texture stage.
void gxCanvas::createTexture()const{
	if( tex ) return;
	bool t=(flags & CANVAS_TEXTURE)!=0;
	glGenTextures( 1,&tex );
	Bind b( tex );
	glTexImage2D( GL_TEXTURE_2D,0,(t && opaque) ? GL_RGB8 : GL_RGBA8,width,height,0,GL_BGRA,GL_UNSIGNED_BYTE,0 );
	glTexParameteri( GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,!t ? GL_NEAREST : mipmapped() ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR );
	glTexParameteri( GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,t ? GL_LINEAR : GL_NEAREST );
	glTexParameteri( GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,(t && !(flags & CANVAS_TEX_CLAMPU)) ? GL_REPEAT : GL_CLAMP_TO_EDGE );
	glTexParameteri( GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,(t && !(flags & CANVAS_TEX_CLAMPV)) ? GL_REPEAT : GL_CLAMP_TO_EDGE );
	if( !back ){ dirty_y0=0;dirty_y1=height; }
}

unsigned gxCanvas::glTexture(){
	if( back ) return 0;
	createTexture();
	bool image=!(flags & CANVAS_TEXTURE);
	if( image && tex_mask!=mask_argb ){ dirty_y0=0;dirty_y1=height; }
	if( dirty_y1>dirty_y0 && pix ){
		Bind b( tex );
		int n=dirty_y1-dirty_y0;
		const unsigned *p=pix+dirty_y0*width;
		std::vector<unsigned> t;
		if( image ){
			//a masked blit to the back buffer is an alpha blended one: the mask colour goes up transparent
			tex_mask=mask_argb;
			t.assign( p,p+n*width );
			for( unsigned &c:t ){
				if( !((c^mask_argb) & 0xffffff) ) c&=0xffffff;
				else c|=0xff000000;
			}
			p=t.data();
		}
		glTexSubImage2D( GL_TEXTURE_2D,0,0,dirty_y0,width,n,GL_BGRA,GL_UNSIGNED_BYTE,p );
		if( mipmapped() ) glGenerateMipmap( GL_TEXTURE_2D );
		dirty_y0=height;dirty_y1=0;
	}
	return tex;
}

// Brings the pixels in memory up to date with GL.
void gxCanvas::fetch()const{
	if( back ){
		pixels.resize( npix );
		readBack( 0,0,width,height,pixels.data() );
		dirty_y0=height;dirty_y1=0;
	}else{
		Bind b( tex );
		glGetTexImage( GL_TEXTURE_2D,0,GL_BGRA,GL_UNSIGNED_BYTE,pixels.data() );
	}
	pix=pixels.data();
}

// The back buffer's pixels are in memory only from a *Fast call to the next GL operation on it.
void gxCanvas::flush()const{
	if( !back || !pix ) return;
	pix=0;
	if( dirty_y1<=dirty_y0 ) return;
	dirty_y0=height;dirty_y1=0;
	createTexture();
	{
		Bind b( tex );
		glTexSubImage2D( GL_TEXTURE_2D,0,0,0,width,height,GL_BGRA,GL_UNSIGNED_BYTE,pixels.data() );
	}
	begin( Box{ 0,0,width,height },false );
	quad( 0,0,width,height,~0u,tex,0,0,1,1 );
	end();
}

// GL state for 2D drawing to the back buffer, clipped to c. Coordinates are back buffer pixels; a window of
// another size (scaled window, fullscreen at the closest mode) shows them stretched.
// Left behind after end(): framebuffer 0 bound for read and draw, viewport = whole window, scissor test off,
// depth test, face culling, stencil test and alpha to coverage off, polygon mode fill, colour mask all on,
// blending on (SRC_ALPHA,ONE_MINUS_SRC_ALPHA, FUNC_ADD) or off, no sampler object on unit 0; and by rlgl's
// flush: program 0, vertex array 0, texture unit 0 active with no texture. rlgl has its default shader and a
// 2D projection.
void gxCanvas::begin( const Box &c,bool blend )const{
	if( !back ) return;
	flush();
	int fw=GetRenderWidth(),fh=GetRenderHeight();
	glBindFramebuffer( GL_FRAMEBUFFER,0 );
	glViewport( 0,0,fw,fh );
	glDisable( GL_DEPTH_TEST );
	glDisable( GL_CULL_FACE );
	glDisable( GL_STENCIL_TEST );
	glDisable( GL_SAMPLE_ALPHA_TO_COVERAGE );
	glPolygonMode( GL_FRONT_AND_BACK,GL_FILL );
	glColorMask( 1,1,1,1 );
	glBindSampler( 0,0 );
	int x0=c.l*fw/width,x1=c.r*fw/width,y0=c.t*fh/height,y1=c.b*fh/height;
	glEnable( GL_SCISSOR_TEST );
	glScissor( x0,fh-y1,x1-x0,y1-y0 );
	if( blend ){
		glEnable( GL_BLEND );
		glBlendEquation( GL_FUNC_ADD );
		glBlendFunc( GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA );
	}else{
		glDisable( GL_BLEND );
	}
	rlSetShader( rlGetShaderIdDefault(),rlGetShaderLocsDefault() );
	rlMatrixMode( RL_PROJECTION );
	rlLoadIdentity();
	rlOrtho( 0,width,height,0,-1,1 );
	rlMatrixMode( RL_MODELVIEW );
	rlLoadIdentity();
}

void gxCanvas::end()const{
	if( !back ) return;
	rlDrawRenderBatchActive();
	glDisable( GL_SCISSOR_TEST );
}

// Pixels of the back buffer, alpha 255. Rows of the window run bottom up.
void gxCanvas::readBack( int x,int y,int w,int h,unsigned *dest )const{
	flush();
	int fw=GetRenderWidth(),fh=GetRenderHeight();
	if( fw<=0 || fh<=0 ){	//minimised
		std::fill( dest,dest+w*h,0xff000000 );
		return;
	}
	//the part of the window that covers the rect; the same when the window is not stretched
	int x0=x*fw/width,x1=((x+w)*fw+width-1)/width,y0=y*fh/height,y1=((y+h)*fh+height-1)/height;
	std::vector<unsigned> t( (x1-x0)*(y1-y0) );
	glBindFramebuffer( GL_READ_FRAMEBUFFER,0 );
	glReadPixels( x0,fh-y1,x1-x0,y1-y0,GL_BGRA,GL_UNSIGNED_BYTE,t.data() );
	for( int j=0;j<h;++j ){
		const unsigned *s=&t[ (y1-1-(y+j)*fh/height)*(x1-x0) ];
		for( int i=0;i<w;++i ) *dest++=s[ (x+i)*fw/width-x0 ]|0xff000000;
	}
}

// Back buffer to texture on the GPU: the game's render to texture, used every frame. The pixels in memory go
// stale and are only read back if something asks for them. False if it has to be done in memory instead (a
// texture with an alpha channel, which the window cannot fill).
// Two blits: the window, which is multisampled, is resolved into a plain buffer and from there copied upside
// down into the texture, as the window's rows run bottom up. One flipping blit straight from the multisampled
// window gave the wrong rows without a GL error (NVIDIA).
bool gxCanvas::grab( const Box &d,const gxCanvas *src,int sx,int sy ){
	static unsigned fbo,rbo;
	static int rw,rh;
	int fw=GetRenderWidth(),fh=GetRenderHeight();
	if( !(flags & CANVAS_TEXTURE) || !opaque || fw<=0 || fh<=0 ) return false;
	src->flush();
	glTexture();
	if( !fbo ){
		glGenFramebuffers( 1,&fbo );
		glGenRenderbuffers( 1,&rbo );
	}
	glBindFramebuffer( GL_READ_FRAMEBUFFER,0 );
	glBindFramebuffer( GL_DRAW_FRAMEBUFFER,fbo );
	if( rw!=fw || rh!=fh ){
		glBindRenderbuffer( GL_RENDERBUFFER,rbo );
		glRenderbufferStorage( GL_RENDERBUFFER,GL_RGB8,rw=fw,rh=fh );
		glFramebufferRenderbuffer( GL_DRAW_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_RENDERBUFFER,rbo );
		glBindRenderbuffer( GL_RENDERBUFFER,0 );
	}
	//the rect in the window, which shows the back buffer stretched when it has another size
	int x0=sx*fw/src->width,x1=(sx+d.r-d.l)*fw/src->width;
	int y0=fh-(sy+d.b-d.t)*fh/src->height,y1=fh-sy*fh/src->height;
	glDisable( GL_SCISSOR_TEST );
	glBlitFramebuffer( x0,y0,x1,y1,x0,y0,x1,y1,GL_COLOR_BUFFER_BIT,GL_NEAREST );
	glBindFramebuffer( GL_READ_FRAMEBUFFER,fbo );
	target( tex );
	glBlitFramebuffer( x0,y1,x1,y0,d.l,d.t,d.r,d.b,GL_COLOR_BUFFER_BIT,GL_NEAREST );
	target( 0 );
	if( mipmapped() ){
		Bind b( tex );
		glGenerateMipmap( GL_TEXTURE_2D );
	}
	pix=0;
	return true;
}

////////////////
// PRIMITIVES //
////////////////
// The one drawing primitive (the original's colour fill blit). r is inside the canvas.
void gxCanvas::fill( const Box &r,unsigned argb ){
	argb|=opaque;
	if( back ){
		quad( r.l,r.t,r.r,r.b,argb,rlGetTextureIdDefault(),0,0,1,1 );
		return;
	}
	if( tex && (flags & CANVAS_TEXTURE) && r.l<=0 && r.t<=0 && r.r>=width && r.b>=height ){
		// Cls of a whole texture is done on both sides, so that a texture the game clears and then copies the
		// back buffer to every frame (its scaling and gamma passes) never travels between memory and GPU.
		target( tex );
		glDisable( GL_SCISSOR_TEST );
		glColorMask( 1,1,1,1 );
		glClearColor( (argb>>16 & 255)/255.0f,(argb>>8 & 255)/255.0f,(argb & 255)/255.0f,(argb>>24)/255.0f );
		glClear( GL_COLOR_BUFFER_BIT );
		target( 0 );
		if( mipmapped() ){
			Bind b( tex );
			glGenerateMipmap( GL_TEXTURE_2D );
		}
		if( pix ){
			std::fill( pix,pix+npix,argb );
			dirty_y0=height;dirty_y1=0;
		}
		return;
	}
	if( !pix ) fetch();
	for( int y=r.t;y<r.b;++y ) std::fill( pix+y*width+r.l,pix+y*width+r.r,argb );
	if( r.t<dirty_y0 ) dirty_y0=r.t;
	if( r.b>dirty_y1 ) dirty_y1=r.b;
}

void gxCanvas::cls(){
	begin( vp,false );
	if( vp.r>vp.l && vp.b>vp.t ) fill( vp,clsColor_argb );
	end();
}

void gxCanvas::plot( int x,int y ){
	x+=origin_x;if( x<vp.l || x>=vp.r ) return;
	y+=origin_y;if( y<vp.t || y>=vp.b ) return;
	begin( vp,false );
	fill( Box{ x,y,x+1,y+1 },color_argb );
	end();
}

void gxCanvas::line( int x0,int y0,int x1,int y1 ){
	int ddf,padj,sadj;
	int dx,dy,sx,sy,ax,ay;

	x0+=origin_x;y0+=origin_y;
	x1+=origin_x;y1+=origin_y;

	int cx0,cx1,cy0,cy1,clip0,clip1;

	cx0=vp.l;
	cx1=vp.r-1;
	cy0=vp.t;
	cy1=vp.b-1;

	while( true ){
		clip0=0;clip1=0;

		if(y0>cy1)clip0|=1;else if(y0<cy0)clip0|=2;
		if(x0>cx1)clip0|=4;else if(x0<cx0)clip0|=8;
		if(y1>cy1)clip1|=1;else if(y1<cy0)clip1|=2;
		if(x1>cx1)clip1|=4;else if(x1<cx0)clip1|=8;

		if((clip0|clip1)==0) break;		//draw line
		if((clip0&clip1)!=0) return;	//outside

		if((clip0&1)==1) {x0=x0+((x1-x0)*(cy1-y0))/(y1-y0);y0=cy1;continue;}
		if((clip0&2)==2) {x0=x0+((x1-x0)*(cy0-y0))/(y1-y0);y0=cy0;continue;}
		if((clip0&4)==4) {y0=y0+((y1-y0)*(cx1-x0))/(x1-x0);x0=cx1;continue;}
		if((clip0&8)==8) {y0=y0+((y1-y0)*(cx0-x0))/(x1-x0);x0=cx0;continue;}

		if((clip1&1)==1) {x1=x0+((x1-x0)*(cy1-y0))/(y1-y0);y1=cy1;continue;}
		if((clip1&2)==2) {x1=x0+((x1-x0)*(cy0-y0))/(y1-y0);y1=cy0;continue;}
		if((clip1&4)==4) {y1=y0+((y1-y0)*(cx1-x0))/(x1-x0);x1=cx1;continue;}
		if((clip1&8)==8) {y1=y0+((y1-y0)*(cx0-x0))/(x1-x0);x1=cx0;continue;}
	}

	dx=x1-x0;dy=y1-y0;
	if( (dx|dy)==0 ){
		setPixel( x0,y0,color_argb );	//adds the origin a second time, as the original does
		return;
	}

	if (dx>=0) {sx=1;ax=dx;} else {sx=-1;ax=-dx;}
	if (dy>=0) {sy=1;ay=dy;} else {sy=-1;ay=-dy;}

	begin( vp,false );
	if( ax>ay ){
		ddf=-ax;sadj=ax+ax;padj=ay+ay;
		while( ax-->=0 ){
			fill( Box{ x0,y0,x0+1,y0+1 },color_argb );
			x0+=sx;ddf+=padj;if( ddf>=0 ){ y0+=sy;ddf-=sadj; }
		}
	}else{
		ddf=-ay;sadj=ay+ay;padj=ax+ax;
		while( ay-->=0 ){
			fill( Box{ x0,y0,x0+1,y0+1 },color_argb );
			y0+=sy;ddf+=padj;if( ddf>=0 ){ x0+=sx;ddf-=sadj; }
		}
	}
	end();
}

void gxCanvas::rect( int x,int y,int w,int h,bool solid ){
	x+=origin_x;y+=origin_y;
	Box dest={ x,y,x+w,y+h };
	if( !clip( vp,&dest ) ) return;

	begin( vp,false );
	if( solid ){
		fill( dest,color_argb );
	}else{
		Box r1={ x,y,x+w,y+1 };if( clip( vp,&r1 ) ) fill( r1,color_argb );
		Box r2={ x,y,x+1,y+h };if( clip( vp,&r2 ) ) fill( r2,color_argb );
		Box r3={ x+w-1,y,x+w,y+h };if( clip( vp,&r3 ) ) fill( r3,color_argb );
		Box r4={ x,y+h-1,x+w,y+h };if( clip( vp,&r4 ) ) fill( r4,color_argb );
	}
	end();
}

void gxCanvas::oval( int x1,int y1,int w,int h,bool solid ){
	x1+=origin_x;y1+=origin_y;
	Box dest={ x1,y1,x1+w,y1+h };
	if( !clip( vp,&dest ) ) return;

	float xr=w*.5f,yr=h*.5f,ar=(float)w/(float)h;
	float cx=x1+xr+.5f,cy=y1+yr-.5f,rsq=yr*yr,y;

	begin( vp,false );
	if( solid ){
		y=dest.t-cy;
		for( int t=dest.t;t<dest.b;++y,++t ){
			float x=sqrtf( rsq-y*y )*ar;
			int xa=floorf( cx-x ),xb=floorf( cx+x );
			if( xb<=xa || xa>=vp.r || xb<=vp.l ) continue;
			fill( Box{ xa<vp.l ? vp.l : xa,t,xb>vp.r ? vp.r : xb,t+1 },color_argb );
		}
		end();
		return;
	}

	int p_xa,p_xb,t,hh=floorf(cy);

	p_xa=p_xb=cx;
	t=dest.t;y=t-cy;
	if( dest.t>y1 ){ --t;--y; }
	for( ;t<=hh;++y,++t ){
		float x=sqrtf( rsq-y*y )*ar;
		int xa=floorf( cx-x ),xb=floorf( cx+x );
		Box r1={ xa,t,p_xa,t+1 };if( r1.r<=r1.l ) r1.r=r1.l+1;
		if( clip( vp,&r1 ) ) fill( r1,color_argb );
		Box r2={ p_xb,t,xb,t+1 };if( r2.l>=r2.r ) r2.l=r2.r-1;
		if( clip( vp,&r2 ) ) fill( r2,color_argb );
		p_xa=xa;p_xb=xb;
	}

	p_xa=p_xb=cx;
	t=dest.b-1;y=t-cy;
	if( dest.b<y1+h ){ ++t;++y; }
	for( ;t>hh;--y,--t ){
		float x=sqrtf( rsq-y*y )*ar;
		int xa=floorf( cx-x ),xb=floorf( cx+x );
		Box r1={ xa,t,p_xa,t+1 };if( r1.r<=r1.l ) r1.r=r1.l+1;
		if( clip( vp,&r1 ) ) fill( r1,color_argb );
		Box r2={ p_xb,t,xb,t+1 };if( r2.l>=r2.r ) r2.l=r2.r-1;
		if( clip( vp,&r2 ) ) fill( r2,color_argb );
		p_xa=xa;p_xb=xb;
	}
	end();
}

////////////////////
// COPYING PIXELS //
////////////////////
// Copies the pixels of src at sx,sy to d, which is clipped already. solid: all of them, else those that are not
// of src's mask colour. tint: when not 0, the pixels copied are drawn in that colour (text).
void gxCanvas::put( const Box &d,gxCanvas *src,int sx,int sy,bool solid,unsigned tint ){
	int w=d.r-d.l,h=d.b-d.t;
	unsigned key=src->mask_argb & 0xffffff;
	std::vector<unsigned> t;

	if( src->back || src==this ){
		if( src->back && !back && solid && grab( d,src,sx,sy ) ) return;
		//not from a texture or from this canvas itself: through a copy of the pixels
		t.resize( w*h );
		if( src->back && !src->pix ){
			src->readBack( sx,sy,w,h,t.data() );
		}else{
			if( !src->pix ) src->fetch();
			for( int y=0;y<h;++y ) memcpy( &t[y*w],src->pix+(sy+y)*src->width+sx,w*4 );
		}
	}

	if( back ){
		unsigned id;
		float tw=src->width,th=src->height;
		if( t.size() ){
			if( !solid ) for( unsigned &c:t ) if( (c & 0xffffff)==key ) c&=0xffffff;
			createTexture();
			Bind b( id=tex );
			glTexSubImage2D( GL_TEXTURE_2D,0,0,0,w,h,GL_BGRA,GL_UNSIGNED_BYTE,t.data() );
			sx=sy=0;tw=width;th=height;
		}else{
			id=src->glTexture();
		}
		quad( d.l,d.t,d.r,d.b,tint ? tint : ~0u,id,sx/tw,sy/th,(sx+w)/tw,(sy+h)/th );
		return;
	}

	const unsigned *sp;
	int pitch;
	if( t.size() ){
		sp=t.data();pitch=w;
	}else{
		if( !src->pix ) src->fetch();
		sp=src->pix+sy*src->width+sx;pitch=src->width;
	}
	if( !pix ) fetch();
	for( int y=0;y<h;++y,sp+=pitch ){
		unsigned *dp=pix+(d.t+y)*width+d.l;
		if( solid ){
			for( int x=0;x<w;++x ) dp[x]=sp[x]|opaque;
		}else{
			for( int x=0;x<w;++x ) if( (sp[x] & 0xffffff)!=key ) dp[x]=tint ? tint : sp[x]|opaque;
		}
	}
	if( d.t<dirty_y0 ) dirty_y0=d.t;
	if( d.b>dirty_y1 ) dirty_y1=d.b;
}

void gxCanvas::blit( int x,int y,gxCanvas *src,int src_x,int src_y,int src_w,int src_h,bool solid ){
	x+=origin_x-src->handle_x;
	y+=origin_y-src->handle_y;
	Box dest_r={ x,y,x+src_w,y+src_h },src_r={ src_x,src_y,src_x+src_w,src_y+src_h };
	if( !clip( vp,&dest_r,&src_r ) ) return;
	if( !clip( Box{ 0,0,src->width,src->height },&src_r,&dest_r ) ) return;

	begin( vp,!solid );
	put( dest_r,src,src_r.l,src_r.t,solid,0 );
	end();
}

bool gxCanvas::log_text;

void gxCanvas::text( int x,int y,const std::string &t ){
	if( log_text ){ printf( "text %d,%d: %s\n",x,y,t.c_str() );fflush( stdout ); }
	gxTrace::text( x,y,t,font,color_argb );
	if( !font ) return;

	int ty=y+origin_y;
	if( ty>=vp.b ) return;
	if( ty+font->getHeight()<=vp.t ) return;

	int tx=x+origin_x;
	if( tx>=vp.r ) return;

	int b=0,w;
	while( b<t.size() && tx+(w=font->charWidth( t[b] ))<=vp.l ){
		tx+=w;x+=w;++b;
	}
	int e=b;
	while( e<t.size() && tx<vp.r ){
		tx+=font->charWidth( t[e] );++e;
	}

	// The original drew the glyphs through two masked blits, which made black text come out as 0x000010.
	unsigned argb=color_argb;
	if( !(argb & 0xffffff) ) argb|=0x10;

	int fh=font->getHeight();
	x+=origin_x;y+=origin_y;
	begin( vp,true );
	for( ;b<e;++b ){
		int sx,sy;
		w=font->glyph( t[b] & 0xff,&sx,&sy );
		Box d={ x,y,x+w,y+fh },s={ sx,sy,sx+w,sy+fh };
		if( clip( vp,&d,&s ) ) put( d,font->canvas,s.l,s.t,false,argb );
		x+=w;
	}
	end();
}

///////////////
// COLLISION //
///////////////
// The original compared bit masks of the pixels that are not of the mask colour; this compares the pixels.
bool gxCanvas::collide( int x1,int y1,const gxCanvas *i2,int x2,int y2,bool solid )const{
	x1-=handle_x;x2-=i2->handle_x;
	if( x1+width<=x2 || x1>=x2+i2->width ) return false;
	y1-=handle_y;y2-=i2->handle_y;
	if( y1+height<=y2 || y1>=y2+i2->height ) return false;

	if( solid ) return true;

	int l=std::max( x1,x2 ),r=std::min( x1+width,x2+i2->width );
	int t=std::max( y1,y2 ),b=std::min( y1+height,y2+i2->height );
	for( int y=t;y<b;++y ){
		for( int x=l;x<r;++x ){
			if( solidAt( x-x1,y-y1 ) && i2->solidAt( x-x2,y-y2 ) ) return true;
		}
	}
	return false;
}

bool gxCanvas::rect_collide( int x1,int y1,int x2,int y2,int w2,int h2,bool solid )const{
	x1-=handle_x;if( x1+width<=x2 || x1>=x2+w2 ) return false;
	y1-=handle_y;if( y1+height<=y2 || y1>=y2+h2 ) return false;

	if( solid ) return true;

	int l=std::max( x1,x2 ),r=std::min( x1+width,x2+w2 );
	int t=std::max( y1,y2 ),b=std::min( y1+height,y2+h2 );
	for( int y=t;y<b;++y ){
		for( int x=l;x<r;++x ){
			if( solidAt( x-x1,y-y1 ) ) return true;
		}
	}
	return false;
}

////////////
// PIXELS //
////////////
bool gxCanvas::lock()const{
	++locked_cnt;
	return true;
}

void gxCanvas::unlock()const{
	if( locked_cnt>0 && !--locked_cnt ) flush();
}

void gxCanvas::setPixel( int x,int y,unsigned argb ){
	x+=origin_x;if( x<vp.l || x>=vp.r ) return;
	y+=origin_y;if( y<vp.t || y>=vp.b ) return;
	if( back && !pix ){	//not worth a whole frame
		begin( vp,false );
		fill( Box{ x,y,x+1,y+1 },argb );
		end();
		return;
	}
	setPixelFast( x,y,argb );
}

unsigned gxCanvas::getPixel( int x,int y )const{
	x+=origin_x;if( x<vp.l || x>=vp.r ) return mask_argb;
	y+=origin_y;if( y<vp.t || y>=vp.b ) return mask_argb;
	if( back && !pix ){
		unsigned argb;
		readBack( x,y,1,1,&argb );
		return argb;
	}
	return getPixelFast( x,y );
}

void gxCanvas::copyPixel( int x,int y,gxCanvas *src,int src_x,int src_y ){
	x+=origin_x;if( x<vp.l || x>=vp.r ) return;
	y+=origin_y;if( y<vp.t || y>=vp.b ) return;
	src_x+=src->origin_x;if( src_x<src->vp.l || src_x>=src->vp.r ) return;
	src_y+=src->origin_y;if( src_y<src->vp.t || src_y>=src->vp.b ) return;
	copyPixelFast( x,y,src,src_x,src_y );
}

///////////
// STATE //
///////////
void gxCanvas::setFont( gxFont *f ){
	font=f;
}

void gxCanvas::setMask( unsigned argb ){
	mask_argb=argb|opaque;
}

void gxCanvas::setColor( unsigned argb ){
	color_argb=argb|0xff000000;
}

void gxCanvas::setClsColor( unsigned argb ){
	clsColor_argb=argb|0xff000000;
}

void gxCanvas::setOrigin( int x,int y ){
	origin_x=x;origin_y=y;
}

void gxCanvas::setHandle( int x,int y ){
	handle_x=x;handle_y=y;
}

void gxCanvas::setViewport( int x,int y,int w,int h ){
	Box r={ x,y,x+w,y+h };
	if( !clip( Box{ 0,0,width,height },&r ) ) r=Box{ 0,0,0,0 };
	vp=r;
}

void gxCanvas::setCubeMode( int mode ){
	cube_mode=mode;
}

// ponytail: no cube maps. A canvas made with CANVAS_TEX_CUBE is one plain 2D image, the last face copied to
// it; nothing in the game uses them. Needs six pixel blocks and a GL_TEXTURE_CUBE_MAP here plus the three
// cube modes in the renderer.
void gxCanvas::setCubeFace( int face ){
}

int gxCanvas::getWidth()const{
	return width;
}

int gxCanvas::getHeight()const{
	return height;
}

int gxCanvas::getDepth()const{
	return 32;
}

void gxCanvas::getOrigin( int *x,int *y )const{
	*x=origin_x;*y=origin_y;
}

void gxCanvas::getHandle( int *x,int *y )const{
	*x=handle_x;*y=handle_y;
}

void gxCanvas::getViewport( int *x,int *y,int *w,int *h )const{
	*x=vp.l;*y=vp.t;
	*w=vp.r-vp.l;*h=vp.b-vp.t;
}

unsigned gxCanvas::getMask()const{
	return mask_argb;
}

unsigned gxCanvas::getColor()const{
	return color_argb;
}

unsigned gxCanvas::getClsColor()const{
	return clsColor_argb;
}
