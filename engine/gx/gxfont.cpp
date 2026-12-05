// Fonts, made by GDI exactly as the Blitz3D gxgraphics.cpp/gxfont.cpp made them (zlib licence, see
// ../LICENSE-blitz3d.txt), so that sizes, metrics and glyph pixels are the original's: CreateFont with the cell
// height, every character of the ANSI (Windows-1252) set drawn without antialiasing into one canvas.
// ponytail: GDI ties fonts to Windows. A port needs this file redone on stb_truetype (raylib has it), with the
// cell height taken from the OS/2 winAscent+winDescent and the face looked up by the rules described below.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "gxfont.h"
#include "gxgraphics.h"
#include "../api/bbpath.h"
#include "../stdutil/stdutil.h"

#include <math.h>
#include <set>

// Font files handed to GDI. They are private to this process and stay until it ends.
static std::set<std::string> font_res;

// A name with a dot in it is a font file: the file is made available to GDI, and the font is then asked for
// by the file's base name - which is why the game's fonts are named after their font family
// (GFX\font\cour\Courier New.ttf). A file whose name is not its family, and a name GDI does not know
// ("Blitz"), get the font GDI's mapper picks instead, as they always did.
gxFont *gxGraphics::loadFont( const std::string &f,int height,int flags ){

	int bold=flags & gxFont::FONT_BOLD ? FW_BOLD : FW_REGULAR;
	int italic=flags & gxFont::FONT_ITALIC ? 1 : 0;
	int underline=flags & gxFont::FONT_UNDERLINE ? 1 : 0;
	int strikeout=0;

	std::string t;
	size_t n=f.find('.');
	if( n!=std::string::npos ){
		t=fullfilename( bbResolvePath( f ) );
		if( !font_res.count(t) && AddFontResourceExA( t.c_str(),FR_PRIVATE,0 ) ) font_res.insert( t );
		t=filenamefile( f.substr(0,n) );
	}else{
		t=f;
	}

	//the original switched font smoothing off system wide while it made a font; this asks for the same glyphs
	HFONT hfont=CreateFontA(
		height,0,0,0,
		bold,italic,underline,strikeout,
		ANSI_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,NONANTIALIASED_QUALITY,
		DEFAULT_PITCH|FF_DONTCARE,t.c_str() );

	if( !hfont ) return 0;

	HDC hdc=CreateCompatibleDC( 0 );
	HFONT pfont=(HFONT)SelectObject( hdc,hfont );

	TEXTMETRICA tm={0};
	if( !GetTextMetricsA( hdc,&tm ) ){
		SelectObject( hdc,pfont );
		DeleteDC( hdc );
		DeleteObject( hfont );
		return 0;
	}
	height=tm.tmHeight;

	int first=tm.tmFirstChar,last=tm.tmLastChar;
	int sz=last-first+1;
	int *offs=new int[sz];
	int *widths=new int[sz];
	int *as=new int[sz];

	//calc size of canvas to hold font.
	int x=0,y=0,max_x=0;
	for( int k=0;k<sz;++k ){

		char t=k+first;

		SIZE sz;
		GetTextExtentPoint32A( hdc,&t,1,&sz );
		int w=sz.cx;

		as[k]=0;

		ABC abc;
		if( GetCharABCWidthsA( hdc,t,t,&abc ) ){
			if( abc.abcA<0 ){
				as[k]=ceil(-abc.abcA);
				w+=as[k];
			}
			if( abc.abcC<0 ) w+=ceil(-abc.abcC);
		}

		if( x && x+w>getWidth() ){ x=0;y+=height; }
		offs[k]=(x<<16)|y;
		widths[k]=w;
		x+=w;if( x>max_x ) max_x=x;
	}

	int cw=max_x,ch=y+height;

	//the original drew into the canvas' surface; here GDI draws into a bitmap that is then copied
	gxFont *font=0;
	BITMAPINFO bi={ { sizeof(BITMAPINFOHEADER),cw,-ch,1,32,BI_RGB } };
	unsigned *bits=0;
	HBITMAP bitmap=CreateDIBSection( hdc,&bi,DIB_RGB_COLORS,(void**)&bits,0,0 );
	gxCanvas *c=bitmap ? createCanvas( cw,ch,0 ) : 0;
	if( c ){
		HGDIOBJ pbitmap=SelectObject( hdc,bitmap );

		SetBkColor( hdc,0x000000 );
		SetTextColor( hdc,0xffffff );

		for( int k=0;k<sz;++k ){
			int x=(offs[k]>>16)&0xffff,y=offs[k]&0xffff;
			char t=k+first;
			RECT rect={x,y,x+widths[k],y+height};
			ExtTextOutA( hdc,x+as[k],y,ETO_CLIPPED,&rect,&t,1,0 );
		}
		GdiFlush();

		for( int y=0;y<ch;++y ){
			for( int x=0;x<cw;++x ) c->setPixelFast( x,y,(bits[y*cw+x] & 0xffffff) ? 0xffffff : 0 );
		}
		SelectObject( hdc,pbitmap );

		int def=tm.tmDefaultChar;
		if( def<first || def>last ) def=first;
		font=new gxFont( this,c,tm.tmMaxCharWidth,height,first,last+1,def,offs,widths );
		font_set.insert( font );
	}else{
		delete[] widths;
		delete[] offs;
	}
	if( bitmap ) DeleteObject( bitmap );
	SelectObject( hdc,pfont );
	DeleteDC( hdc );
	DeleteObject( hfont );
	delete[] as;
	return font;
}

// The canvas keeps its mask at black: text is the white pixels of it, drawn in the current colour.
gxFont::gxFont( gxGraphics *g,gxCanvas *c,int w,int h,int b,int e,int d,int *os,int *ws ):
graphics(g),canvas(c),
width(w),height(h),begin_char(b),end_char(e),def_char(d),
offs(os),widths(ws){
}

gxFont::~gxFont(){
	delete[] offs;
	delete[] widths;
	graphics->freeCanvas( canvas );
}

int gxFont::charWidth( int c )const{
	if( c<begin_char || c>=end_char ) c=def_char;
	return widths[c-begin_char];
}

int gxFont::glyph( int c,int *x,int *y )const{
	if( c<begin_char || c>=end_char ) c=def_char;
	c-=begin_char;
	*x=(offs[c]>>16)&0xffff;*y=offs[c]&0xffff;
	return widths[c];
}

int gxFont::getWidth()const{
	return width;
}

int gxFont::getHeight()const{
	return height;
}

int gxFont::getWidth( const std::string &t )const{
	int w=0;
	for( int k=0;k<t.size();++k ){
		int c=t[k]&0xff;
		if( c<begin_char || c>=end_char ) c=def_char;
		w+=widths[c-begin_char];
	}
	return w;
}

bool gxFont::isPrintable( int chr )const{
	return chr>=begin_char && chr<end_char;
}
