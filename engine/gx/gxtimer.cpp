#include "gxtimer.h"
#include "gxruntime.h"

#include <chrono>
#include <thread>

//hertz>1000 gave a 0ms period in the original too (timeSetEvent then failed); clamp to 1ms.
gxTimer::gxTimer( gxRuntime *rt,int hz ):
runtime(rt),hertz(hz),last_ms(rt->getMilliSecs()){
}

gxTimer::~gxTimer(){
}

int gxTimer::wait(){
	int period=hertz>0 && hertz<=1000 ? 1000/hertz : 1;
	for(;;){
		int t=runtime->getMilliSecs()-last_ms,n=t/period;
		if( n>0 ){
			last_ms+=n*period;
			return n;
		}
		if( gxRuntime::deterministic() ) runtime->delay( period-t );	//the virtual clock moves on to the tick
		else std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );
	}
}
