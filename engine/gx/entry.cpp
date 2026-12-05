#include "../api/bbrun.h"
#include "../bbruntime/bbruntime.h"

#include <string.h>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

static gxRuntime *rt;

// A crash is a runtime error with the original's wording (its structured exception translator), reported
// like any other instead of the process vanishing.
static LONG WINAPI crashed( EXCEPTION_POINTERS *e ){
	const char *t="Unknown runtime exception";
	switch( e->ExceptionRecord->ExceptionCode ){
	case EXCEPTION_INT_DIVIDE_BY_ZERO:t="Integer divide by zero";break;
	case EXCEPTION_ACCESS_VIOLATION:t="Memory access violation";break;
	case EXCEPTION_ILLEGAL_INSTRUCTION:t="Illegal instruction";break;
	case EXCEPTION_STACK_OVERFLOW:t="Stack overflow!";break;
	}
	rt->debugError( t );
	_exit( 1 );
}

int bbRun( int argc,char **argv,void (*program)() ){
	bool dbg=false;
	std::string cmd_line;
	for( int k=1;k<argc;++k ){
		if( !strcmp( argv[k],"-debug" ) ){ dbg=true;continue; }
		if( cmd_line.size() ) cmd_line+=' ';
		cmd_line+=argv[k];
	}

	rt=gxRuntime::openRuntime( cmd_line );
	if( !rt ) return 1;
	SetUnhandledExceptionFilter( crashed );

	const char *err=bbruntime_run( rt,program,dbg );

	SetUnhandledExceptionFilter( 0 );
	gxRuntime::closeRuntime( rt );
	return err ? 1 : 0;
}
