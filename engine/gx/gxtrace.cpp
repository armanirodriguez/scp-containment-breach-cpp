// BB_TRACE: see gxtrace.h.
#include "gxtrace.h"
#include "gxfont.h"

#include <raylib.h>
#include <external/glad.h>

#include <set>
#include <vector>
#include <stdio.h>
#include <stdlib.h>

static FILE *file;
static std::string path;
static bool with_text;
static std::set<int> shots;
static int frames;
static const unsigned long long text_start=gxHash( 0,0 );
static unsigned long long text_hash=text_start;
static std::string texts;
static std::vector<unsigned char> pixels;

void gxTrace::open(){
	const char *p=getenv( "BB_TRACE" );
	if( !p || !*p ) return;
	path=p;
	if( !(file=fopen( p,"wb" )) ){
		printf( "trace: cannot write %s\n",p );fflush( stdout );
		return;
	}
	const char *t=getenv( "BB_TRACE_TEXT" );
	with_text=t && *t && strcmp( t,"0" );
	if( const char *s=getenv( "BB_TRACE_SHOTS" ) ){
		for( char *e;*s;s=*e ? e+1 : e ){
			long n=strtol( s,&e,10 );
			if( e==s ) break;
			shots.insert( (int)n );
		}
	}
}

void gxTrace::close(){
	if( file ) fclose( file );
	file=0;
}

void gxTrace::text( int x,int y,const std::string &t,const gxFont *font,unsigned argb ){
	if( !file ) return;
	int head[5]={ x,y,font ? font->getHeight() : 0,font ? font->getWidth() : 0,int( argb & 0xffffff ) };
	text_hash=gxHash( head,sizeof(head),text_hash );
	text_hash=gxHash( t.data(),t.size(),text_hash );
	if( !with_text ) return;
	char b[64];
	snprintf( b,sizeof(b),"  %d,%d %d/%d %06x: ",x,y,head[2],head[3],head[4] );
	texts+=b;
	for( char c:t ) texts+=(c=='\n' || c=='\r') ? ' ' : c;	//one line per call
	texts+='\n';
}

void gxTrace::note( const std::string &t ){
	if( file ) fprintf( file,"# %s\n",t.c_str() );
}

// A frame as PNG, top row first and opaque.
static void shot( int w,int h ){
	Image img={ MemAlloc( w*h*4 ),w,h,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
	unsigned char *d=(unsigned char*)img.data;
	for( int y=0;y<h;++y ) memcpy( d+(size_t)y*w*4,&pixels[(size_t)(h-1-y)*w*4],(size_t)w*4 );
	for( int i=3;i<w*h*4;i+=4 ) d[i]=255;
	std::string f=path+"_"+std::to_string( frames )+".png";
	if( !ExportImage( img,f.c_str() ) ){ printf( "trace: cannot write %s\n",f.c_str() );fflush( stdout ); }
	UnloadImage( img );
}

void gxTrace::frame( unsigned long long audio ){
	if( !file ) return;
	++frames;
	int w=GetRenderWidth(),h=GetRenderHeight();
	pixels.resize( (size_t)w*h*4 );
	GLint fbo=0;
	glGetIntegerv( GL_READ_FRAMEBUFFER_BINDING,&fbo );
	glBindFramebuffer( GL_READ_FRAMEBUFFER,0 );
	glReadPixels( 0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data() );
	glBindFramebuffer( GL_READ_FRAMEBUFFER,fbo );

	fprintf( file,"%d %016llx %016llx %016llx\n",frames,gxHash( pixels.data(),pixels.size() ),audio,text_hash );
	fwrite( texts.data(),1,texts.size(),file );
	fflush( file );	//a run that crashes keeps its trace up to the last frame
	texts.clear();
	text_hash=text_start;
	if( shots.count( frames ) ) shot( w,h );
}
