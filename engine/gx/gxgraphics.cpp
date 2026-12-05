// Graphics on raylib/OpenGL 3.3: the back buffer, canvases and what loads them, presenting.
// Image loading keeps the rules of the Blitz3D ddutil.cpp (zlib licence, see ../LICENSE-blitz3d.txt).
// loadFont is in gxfont.cpp.
#include "gxgraphics.h"
#include "gxruntime.h"
#include "../api/bbcall.h"
#include "../api/bbpath.h"

#include <raylib.h>
#include <rlgl.h>

#include <math.h>
#include <stdio.h>
#include <string.h>

gxGraphics::gxGraphics( gxRuntime *rt,int w,int h,int d,int f ):
runtime(rt),width(w),height(h),depth(32),flags(f),def_font(0){
	// ponytail: the front buffer is the back buffer. Print/Write/Input and anything else a program draws to
	// the front buffer only shows after its next Flip; the game draws nothing there. A real front canvas
	// would have to present after every operation on it.
	front_canvas=back_canvas=new gxCanvas( this,w,h,0,true );

	//black in both of the window's buffers, as the original cleared front and back
	back_canvas->cls();
	SwapScreenBuffer();
	back_canvas->cls();

	def_font=loadFont( "courier",12,0 );
	back_canvas->setFont( def_font );
}

gxGraphics::~gxGraphics(){
	while( scene_set.size() ) freeScene( *scene_set.begin() );
	while( mesh_set.size() ) freeMesh( *mesh_set.begin() );
	def_font=0;
	while( font_set.size() ) freeFont( *font_set.begin() );
	while( canvas_set.size() ) freeCanvas( *canvas_set.begin() );
	delete back_canvas;
}

// ponytail: there is no waiting for the vertical blank without presenting; VWait returns at once (the game
// never calls it). Flip with vwait is the way to sync.
void gxGraphics::vwait(){
}

// After a flip the content of the back buffer is undefined, as with the original's fullscreen page flipping
// (its windowed mode kept the frame): a program has to draw every frame in full.
// A deterministic run (gxruntime.h) is not synced: it runs as fast as the machine renders.
void gxGraphics::flip( bool vwait ){
	back_canvas->flush();
	runtime->presented();
	if( vwait && !gxRuntime::deterministic() ) SetWindowState( FLAG_VSYNC_HINT );
	else ClearWindowState( FLAG_VSYNC_HINT );
	SwapScreenBuffer();
}

void gxGraphics::copy( gxCanvas *dest,int dx,int dy,int dw,int dh,gxCanvas *src,int sx,int sy,int sw,int sh ){
	for( int y=0;y<dh;++y ){
		for( int x=0;x<dw;++x ) dest->setPixelFast( dx+x,dy+y,src->getPixelFast( sx+x*sw/dw,sy+y*sh/dh ) );
	}
}

int gxGraphics::getWidth()const{
	return width;
}

int gxGraphics::getHeight()const{
	return height;
}

int gxGraphics::getDepth()const{
	return depth;
}

int gxGraphics::getScanLine()const{
	return 0;
}

// The driver does not say; the game only writes these to its error log.
int gxGraphics::getAvailVidmem()const{
	return 1<<30;
}

int gxGraphics::getTotalVidmem()const{
	return 1<<30;
}

gxCanvas *gxGraphics::getFrontCanvas()const{
	return front_canvas;
}

gxCanvas *gxGraphics::getBackCanvas()const{
	return back_canvas;
}

gxFont *gxGraphics::getDefaultFont()const{
	return def_font;
}

// A texture gets the next power of two size, as the original gave every texture. A new canvas is black.
gxCanvas *gxGraphics::createCanvas( int w,int h,int flags ){
	if( flags & gxCanvas::CANVAS_TEXTURE ){
		int tw=w,th=h;
		for( w=1;w<tw;w<<=1 ){}
		for( h=1;h<th;h<<=1 ){}
	}else if( w<=0 || h<=0 ){
		return 0;
	}
	gxCanvas *c=new gxCanvas( this,w,h,flags );
	canvas_set.insert( c );
	return c;
}

// A PNG as the original read it. Its reader (FreeImage 2.4.1 on libpng 1.0.12, read off the code in the shipped
// runtime: the PNG plugin calls png_set_background and png_set_gamma) did more than decode, and stb_image
// does none of it:
//  - Every colour type but RGBA is flattened onto a background while loading: the file's bKGD colour, else
//    white, or black for a grey image. Grey with alpha comes out as plain grey without transparency; a palette
//    image with tRNS keeps its alpha and gets the flattened colours; a colour key (tRNS of a grey or RGB image)
//    is painted over and nothing is transparent.
//    So GFX\smoke.png, black with an alpha channel, loads as plain black, which texture flag 2 turns into
//    alpha 0: the dark smoke of the game's emitters is invisible. It is in the original too (the game's PNGs
//    went through oxipng after v1.3.9, which made this RGBA file grey+alpha).
//  - A gAMA chunk is corrected for a display gamma of 2.2 unless it is within 5% of 1/2.2 (GFX\sneakicon.png).
// p is the decoded image as RGBA, n its number of pixels, trans whether the decoder found transparency.
// Returns whether the original took the image for transparent.
// ponytail: exact for files of 8 bits per channel, which is all the game has. Not reproduced: libpng's linear
// light blend for half transparent pixels of a file that also has an uncommon gAMA, and gamma and background at
// 16 bit precision. Both need libpng's gamma_to_1/gamma_from_1 tables.
static bool pngAsOriginal( const std::vector<unsigned char> &d,unsigned char *p,int n,bool trans ){
	int type=d[25];
	unsigned gamma=0,plte_n=0;
	bool srgb=false;
	const unsigned char *bkgd=0,*plte=0;
	for( size_t o=8;o+12<=d.size(); ){
		const unsigned char *c=&d[o];
		size_t len=(unsigned)c[0]<<24|c[1]<<16|c[2]<<8|c[3];
		if( len>d.size()-o-12 || !memcmp( c+4,"IDAT",4 ) ) break;
		if( !memcmp( c+4,"gAMA",4 ) && len==4 ) gamma=(unsigned)c[8]<<24|c[9]<<16|c[10]<<8|c[11];
		else if( !memcmp( c+4,"sRGB",4 ) ) srgb=true;		//libpng then takes the gamma for 1/2.2
		else if( !memcmp( c+4,"PLTE",4 ) ){ plte=c+8;plte_n=len/3; }
		else if( !memcmp( c+4,"bKGD",4 ) && len>=(type==3 ? 1u : (type & 2) ? 6u : 2u) ) bkgd=c+8;
		o+=len+12;
	}

	unsigned char back[3]={ 255,255,255 };
	if( !(type & 2) ) back[0]=back[1]=back[2]=0;
	if( bkgd ){
		if( type==3 ){ if( bkgd[0]<plte_n ) memcpy( back,plte+bkgd[0]*3,3 ); }
		else if( type & 2 ){ back[0]=bkgd[1];back[1]=bkgd[3];back[2]=bkgd[5]; }
		else back[0]=back[1]=back[2]=bkgd[1];
	}

	//libpng keeps the file's gamma and the display's as floats
	unsigned char curve[256];
	float file_gamma=(float)gamma/100000.0f,display_gamma=2.2f;
	bool correct=gamma && !srgb && fabs( 2.2*file_gamma-1.0 )>0.05;
	if( correct ){
		double g=1.0/((double)display_gamma*file_gamma);
		for( int i=0;i<256;++i ) curve[i]=(unsigned char)(pow( i*(1/255.0),g )*255.0+.5);
	}

	for( ;n-->0;p+=4 ){
		for( int k=0;k<3;++k ){
			if( type!=6 ){
				unsigned t=p[k]*p[3]+back[k]*(255-p[3])+128;	//libpng's png_composite: exact rounding of /255
				p[k]=(t+(t>>8))>>8;
			}
			if( correct ) p[k]=curve[p[k]];
		}
		if( type!=3 && type!=6 ) p[3]=255;
	}
	return type==6 || (trans && type!=2 && type!=4);
}

unsigned char *gxJpegAsOriginal( const unsigned char *d,int n,int *w,int *h );	//gxjpeg.cpp

// Loads png, jpg, bmp, gif (told apart by content, as the original did) and dds. A png is first made what the
// original's reader made of it (pngAsOriginal), and a jpg is decoded the way it decoded one (gxJpegAsOriginal).
// What the flags make of the image, from the original's loadSurface:
//   no TEX_ALPHA             alpha 255
//   TEX_ALPHA with TEX_MASK  black is transparent, everything else opaque
//   TEX_ALPHA alone          the file's alpha channel if it has one, else alpha = (r+g+b)/3, and the colour
//                            turned white unless TEX_RGB is set too
// A texture is stretched (nearest pixel) to the power of two size it gets; images keep their size.
// ponytail: no tga - the raylib build leaves stb_image's tga reader out and the game has none; needs
// SUPPORT_FILEFORMAT_TGA in raylib's build options.
gxCanvas *gxGraphics::loadCanvas( const std::string &f,int flags ){
	FILE *file=fopen( bbResolvePath( f ).c_str(),"rb" );
	if( !file ) return 0;
	fseek( file,0,SEEK_END );
	std::vector<unsigned char> data( ftell( file ) );
	fseek( file,0,SEEK_SET );
	bool read=data.size() && fread( data.data(),data.size(),1,file )==1;
	fclose( file );
	if( !read ) return 0;

	bool dds=data.size()>4 && !memcmp( data.data(),"DDS ",4 );
	Image img={ 0,0,0,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
	bool jpg=data.size()>2 && data[0]==0xff && data[1]==0xd8;
	if( jpg ) img.data=gxJpegAsOriginal( data.data(),data.size(),&img.width,&img.height );
	if( !img.data ) img=LoadImageFromMemory( dds ? ".dds" : ".png",data.data(),data.size() );
	if( !img.data ) return 0;
	bool trans=!jpg && (img.format==PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA || img.format==PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
	if( img.format>=PIXELFORMAT_COMPRESSED_DXT1_RGB ){
		//a compressed dds (the original gave these to Direct3D as they were): the driver unpacks it
		Texture2D t=LoadTextureFromImage( img );
		UnloadImage( img );
		img=Image{ rlReadTexturePixels( t.id,t.width,t.height,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 ),
			t.width,t.height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
		UnloadTexture( t );
		if( !img.data ) return 0;
		trans=true;
	}
	ImageFormat( &img,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 );
	if( data.size()>=33 && !memcmp( data.data(),"\x89PNG\r\n\x1a\n",8 ) ){
		trans=pngAsOriginal( data,(unsigned char*)img.data,img.width*img.height,trans );
	}

	int w=img.width,h=img.height;
	gxCanvas *c=createCanvas( w,h,flags );
	if( c ){
		const unsigned char *p=(const unsigned char*)img.data;
		std::vector<unsigned> src( w*h );
		for( unsigned &argb:src ){
			unsigned r=p[0],g=p[1],b=p[2],a=p[3];
			p+=4;
			if( !(flags & gxCanvas::CANVAS_TEX_ALPHA) ){
				a=0xff;
			}else if( dds ){
			}else if( flags & gxCanvas::CANVAS_TEX_MASK ){
				a=(r|g|b) ? 0xff : 0;
			}else if( !trans ){
				a=(r+g+b)/3;
				if( !(flags & gxCanvas::CANVAS_TEX_RGB) ) r=g=b=0xff;
			}
			argb=(a<<24)|(r<<16)|(g<<8)|b;
		}
		int cw=c->getWidth(),ch=c->getHeight();
		for( int y=0;y<ch;++y ){
			const unsigned *s=&src[ (y*h/ch)*w ];
			if( cw==w ) for( int x=0;x<cw;++x ) c->setPixelFast( x,y,s[x] );
			else for( int x=0;x<cw;++x ) c->setPixelFast( x,y,s[x*w/cw] );
		}
	}
	UnloadImage( img );
	return c;
}

gxCanvas *gxGraphics::verifyCanvas( gxCanvas *c ){
	return canvas_set.count( c ) || c==front_canvas || c==back_canvas ? c : 0;
}

void gxGraphics::freeCanvas( gxCanvas *c ){
	if( !canvas_set.erase( c ) ) return;
	bbapi::forget( c );
	delete c;
}

gxFont *gxGraphics::verifyFont( gxFont *f ){
	return font_set.count( f ) ? f : 0;
}

//the default font stays: every canvas that was not given another one draws with it
void gxGraphics::freeFont( gxFont *f ){
	if( f==def_font || !font_set.erase( f ) ) return;
	bbapi::forget( f );
	delete f;
}

gxScene *gxGraphics::createScene( int flags ){
	if( scene_set.size() ) return 0;
	gxScene *s=new gxScene( this,back_canvas );
	scene_set.insert( s );
	return s;
}

gxScene *gxGraphics::verifyScene( gxScene *s ){
	return scene_set.count( s ) ? s : 0;
}

void gxGraphics::freeScene( gxScene *s ){
	if( !scene_set.erase( s ) ) return;
	while( mesh_set.size() ) freeMesh( *mesh_set.begin() );
	delete s;
}

gxMesh *gxGraphics::createMesh( int max_verts,int max_tris,int flags ){
	gxMesh *m=new gxMesh( this,max_verts,max_tris );
	mesh_set.insert( m );
	return m;
}

gxMesh *gxGraphics::verifyMesh( gxMesh *m ){
	return mesh_set.count( m ) ? m : 0;
}

void gxGraphics::freeMesh( gxMesh *m ){
	if( mesh_set.erase( m ) ) delete m;
}
