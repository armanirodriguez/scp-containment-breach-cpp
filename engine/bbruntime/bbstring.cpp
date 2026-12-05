
#include "std.h"
#include "bbsys.h"
#include <time.h>

#define CHKPOS(x) if( (x)<0 ) RTEX( "parameter must be positive" );
#define CHKOFF(x) if( (x)<=0 ) RTEX( "parameter must be greater than 0" );

BBStr *bbString( BBStr *s,int n ){
	BBStr *t=d_new BBStr();
	while( n-->0 ) *t+=*s;
	delete s;return t;
}

BBStr *bbLeft( BBStr *s,int n ){
	CHKPOS( n );
	*s=s->substr( 0,n );return s;
}

BBStr *bbRight( BBStr *s,int n ){
	CHKPOS( n );
	n=s->size()-n;if( n<0 ) n=0;
	*s=s->substr( n );return s;
}

BBStr *bbReplace( BBStr *s,BBStr *from,BBStr *to ){
	int n=0,from_sz=from->size(),to_sz=to->size();
	while( n<s->size() && (n=s->find( *from,n ))!=string::npos ){
		s->replace( n,from_sz,*to );
		n+=to_sz;
	}
	delete from;delete to;return s;
}

int bbInstr( BBStr *s,BBStr *t,int from ){
	CHKOFF( from );--from;
	int n=s->find( *t,from );
	delete s;delete t;
	return n==string::npos ? 0 : n+1;
}

BBStr *bbMid( BBStr *s,int o,int n ){
	CHKOFF( o );--o;
	if( o>s->size() ) o=s->size();
	if( n>=0 ) *s=s->substr( o,n );
	else *s=s->substr( o );
	return s;
}

BBStr *bbUpper( BBStr *s ){
	for( int k=0;k<s->size();++k ) (*s)[k]=toupper( (unsigned char)(*s)[k] );
	return s;
}

BBStr *bbLower( BBStr *s ){
	for( int k=0;k<s->size();++k ) (*s)[k]=tolower( (unsigned char)(*s)[k] );
	return s;
}

//isgraph() as the game's runtime ran it: the VC6 table lookup, given a plain (signed) char. For a byte above 0x7F
//that read the CRT data in front of the table (lconv and its neighbours), which made these 33 values "graphic":
//Trim kept them at the ends of a string and stripped every other high byte. Read from runtime.dll in
//mavless_bin.zip (_pctype=100F0176h, mask 117h). The second row are high halves of pointers into the dll and
//assume it sat at its preferred address 10000000h.
static bool isgraphVC6( unsigned char c ){
	static const unsigned char high[]={
		0x81,0x83,0x85,0x87,0x89,0x8b,0x8d,0x8e,0x8f,0x90,0x97,0xa7,0xaf,0xb7,0xf5,0xf7,0xf9,0xfb,0xfd,
		0x80,0x82,0x84,0x86,0x88,0x8a,0x8c,0x92,0x98,0xa8,0xb0,0xb8,0xfc,0xfe };
	return c<0x80 ? isgraph( c )!=0 : memchr( high,c,sizeof(high) )!=0;
}

BBStr *bbTrim( BBStr *s ){
	int n=0,p=s->size();
	while( n<s->size() && !isgraphVC6( (*s)[n] ) ) ++n;
	while( p>n && !isgraphVC6( (*s)[p-1] ) ) --p;
	*s=s->substr( n,p-n );return s;
}

BBStr *bbLSet( BBStr *s,int n ){
	CHKPOS(n);
	if( s->size()>n ) *s=s->substr( 0,n );
	else{
		while( s->size()<n ) *s+=' ';
	}
	return s;
}

BBStr *bbRSet( BBStr *s,int n ){
	CHKPOS(n);
	if( s->size()>n ) *s=s->substr( s->size()-n );
	else{
		while( s->size()<n ) *s=' '+*s;
	}
	return s;
}

BBStr *bbChr( int n ){
	BBStr *t=d_new BBStr();
	*t+=(char)n;return t;
}

BBStr *bbHex( int n ){
	char buff[12];
	for( int k=7;k>=0;n>>=4,--k ){
		int t=(n&15)+'0';
		buff[k]=t>'9' ? t+='A'-'9'-1 : t;
	}
	buff[8]=0;
	return d_new BBStr( buff );
}

BBStr *bbBin( int n ){
	char buff[36];
	for( int k=31;k>=0;n>>=1,--k ){
		buff[k]=n&1 ? '1' : '0';
	}
	buff[32]=0;
	return d_new BBStr( buff );
}

int bbAsc( BBStr *s ){
	int n=s->size() ? (*s)[0] & 255 : -1;
	delete s;return n;
}

int bbLen( BBStr *s ){
	int n=s->size();
	delete s;return n;
}

// A deterministic run (gxruntime.h) has a fixed date and time: saves contain them.
BBStr *bbCurrentDate(){
	if( gxRuntime::deterministic() ) return d_new BBStr( "01 Jan 2000" );
	time_t t;
	time( &t );
	char buff[256];
	strftime( buff,256,"%d %b %Y",localtime( &t ) );
	return d_new BBStr( buff );
}

BBStr *bbCurrentTime(){
	if( gxRuntime::deterministic() ) return d_new BBStr( "12:00:00" );
	time_t t;
	time( &t );
	char buff[256];
	strftime( buff,256,"%H:%M:%S",localtime( &t ) );
	return d_new BBStr( buff );
}

bool string_create(){
	return true;
}

bool string_destroy(){
	return true;
}

#include "../api/bbcall.h"
#include "../api/glue/bbstring.inc"
