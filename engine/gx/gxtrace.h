// BB_TRACE=<file>: a record of every presented frame, so that two runs of the same script (BB_AUTOMATION with
// BB_DETERMINISTIC=1) can be compared frame by frame (tools/regress.py). One line per frame:
//   <frame> <pixels> <audio> <text>
// frame counts presented frames (Flip) from 1. The others are gxHash values in 16 hex digits: pixels of the frame
// as presented (the window's back buffer just before the swap), audio of the frame's mixed sound (0 outside
// deterministic mode, where the device thread mixes it), text of the frame's gxCanvas::text calls (position, font
// height and width, colour, string; 2D Text and the HUD go through there).
// BB_TRACE_TEXT=1 also writes those calls after the frame's line, one per line: "  x,y fh/fw rrggbb: string".
// BB_TRACE_SHOTS=<n>,<m>,... saves frames n, m... as <trace file>_<n>.png: exactly the pixels hashed.
// The automation script's "log" lines go in as well, where they happen: "# message".
#ifndef GXTRACE_H
#define GXTRACE_H

#include <string>
#include <string.h>

class gxFont;

namespace gxTrace{
	void open();	//reads the environment; by gxRuntime::openRuntime
	void close();
	void text( int x,int y,const std::string &t,const gxFont *font,unsigned argb );
	void frame( unsigned long long audio );	//by gxRuntime::presented, with GL's frame not yet swapped
	void note( const std::string &t );
}

// 64 bit FNV-1a over 8 byte words, each step followed by a fold of the high half into the low one so that a change
// anywhere in a word reaches every bit. Not cryptographic; only to tell frames apart.
inline unsigned long long gxHash( const void *data,size_t n,unsigned long long h=0xcbf29ce484222325ull ){
	const unsigned char *p=(const unsigned char*)data;
	for( ;n>=8;n-=8,p+=8 ){
		unsigned long long w;
		memcpy( &w,p,8 );
		h=(h^w)*0x100000001b3ull;
		h^=h>>32;
	}
	for( ;n;--n,++p ) h=(h^*p)*0x100000001b3ull;
	return h;
}

#endif
