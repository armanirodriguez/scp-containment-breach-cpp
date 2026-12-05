
/*

Platform neutral runtime library.

To be statically linked with an appropriate gxruntime driver.

*/

#ifndef BBRUNTIME_H
#define BBRUNTIME_H

#include "../gx/gxruntime.h"

// Creates the runtime modules, runs pc() and destroys them again.
// Returns 0 when the program ended normally, else the runtime error text.
const char *bbruntime_run( gxRuntime *runtime,void (*pc)(),bool debug );

void bbruntime_panic( const char *err );

#endif
