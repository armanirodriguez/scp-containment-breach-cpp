#ifndef GXTIMER_H
#define GXTIMER_H

class gxRuntime;

// Created through gxRuntime::createTimer.
class gxTimer{
public:
	gxTimer( gxRuntime *rt,int hertz );
	~gxTimer();

private:
	gxRuntime *runtime;
	int hertz,last_ms;

	/***** GX INTERFACE *****/
public:
	// Blocks until at least one tick of the 1000/hertz ms period has elapsed since the last wait;
	// returns the number of ticks elapsed.
	int wait();
};

#endif
