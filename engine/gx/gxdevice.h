#ifndef GXDEVICE_H
#define GXDEVICE_H

// Key/button state with hit counts and a key queue, plus axis values. Used for keyboard and mouse.
class gxDevice{
public:
	float axis_states[32];

	gxDevice();
	virtual ~gxDevice();

	virtual void update(){}

	void reset();
	void downEvent( int key );
	void upEvent( int key );
	void setDownState( int key,bool down );
	// Automation "text": appends a ready-made character to the key queue. getKey then returns 0x100|c, which
	// gxInput::toAscii turns back into c without consulting the keyboard layout. False when the queue is full.
	bool charEvent( int c );
	bool queueEmpty()const{ return put==get; }

private:
	enum{
		QUE_SIZE=32,QUE_MASK=QUE_SIZE-1
	};
	int hit_count[256];			//how many hits of key
	bool down_state[256];			//time key went down
	int que[QUE_SIZE],put,get;

	/***** GX INTERFACE *****/
public:
	void flush();

	bool keyDown( int key );

	int keyHit( int key );

	int getKey();

	float getAxisState( int axis );
};

#endif
