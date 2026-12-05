
#ifndef BBBANK_H
#define BBBANK_H

#include <string.h>

#include "bbsys.h"

//data is what userlib functions taking a bank (*) parameter receive
struct bbBank{
	char *data;
	int size,capacity;

	bbBank( int sz ):size(sz){
		capacity=(size+15)&~15;
		data=new char[capacity];
		memset( data,0,size );
	}
	virtual ~bbBank(){
		delete[] data;
	}
	void resize( int n ){
		if( n>size ){
			if( n>capacity ){
				capacity=capacity*3/2;
				if( n>capacity ) capacity=n;
				capacity=(capacity+15)&~15;
				char *p=new char[capacity];
				memcpy( p,data,size );
				memset( p+size,0,n-size );
				delete[] data;
				data=p;
			}else memset( data+size,0,n-size );
		}
		size=n;
	}
};

#endif
