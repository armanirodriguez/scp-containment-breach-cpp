
#ifndef BBSYS_H
#define BBSYS_H

#include "basic.h"
#include "../gx/gxruntime.h"

extern bool debug;
extern gxRuntime *gx_runtime;

struct bbEx{
	const char *err;
	bbEx( const char *e ):err(e){
		if( e ) gx_runtime->debugError( e );
	}
};

#define RTEX( _X_ ) throw bbEx( _X_ );

//A check of command 'cmd' failed. In debug mode this raises 'msg' as the original Blitz3D does. Otherwise it does
//what the "MAV-less" runtime the game shipped with does: "<cmd>: <msg>" goes to the list the game reads with
//ErrorLog() (bbError, ../lang/bblang.h) and the caller skips the command. Always returns false.
bool bbCheckFailed( const char *cmd,const char *msg );

#endif
