
#include "std.h"
#include "bbsys.h"
#include "../lang/bblang.h"

bool debug;
gxRuntime *gx_runtime;

bool bbCheckFailed( const char *cmd,const char *msg ){
	if( debug ) RTEX( msg );
	bbError( (string(cmd)+": "+msg).c_str() );
	return false;
}
