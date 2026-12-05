
#include "std.h"
#include "bbstream.h"
#include "../api/bbcall.h"

static set<bbStream*> stream_set;

//Checked outside debug mode too, as the runtime the game shipped with does: see bbCheckFailed (bbsys.h).
//Results of a skipped command (0, "") are those of that runtime.
bool debugStream( bbStream *s,const char *fn ){
	return stream_set.count(s) || bbCheckFailed( fn,"Stream does not exist" );
}

bbStream::bbStream(){
	stream_set.insert( this );
}

bbStream::~bbStream(){
	stream_set.erase( this );
	bbapi::forget( this );
}

int bbEof( bbStream *s ){
	if( !debugStream( s,"Eof" ) ) return 0;
	return s->eof();
}

int bbReadAvail( bbStream *s ){
	if( !debugStream( s,"ReadAvail" ) ) return 0;
	return s->avail();
}

int bbReadByte( bbStream *s ){
	if( !debugStream( s,"ReadByte" ) ) return 0;
	int n=0;
	s->read( (char*)&n,1 );
	return n;
}

int bbReadShort( bbStream *s ){
	if( !debugStream( s,"ReadShort" ) ) return 0;
	int n=0;
	s->read( (char*)&n,2 );
	return n;
}

int bbReadInt( bbStream *s ){
	if( !debugStream( s,"ReadInt" ) ) return 0;
	int n=0;
	s->read( (char*)&n,4 );
	return n;
}

float bbReadFloat( bbStream *s ){
	if( !debugStream( s,"ReadFloat" ) ) return 0;
	float n=0;
	s->read( (char*)&n,4 );
	return n;
}

BBStr *bbReadString( bbStream *s ){
	if( !debugStream( s,"ReadString" ) ) return d_new BBStr();
	int len;
	BBStr *str=d_new BBStr();
	//len>0: VC6's new returned 0 for a negative size and the read of a negative count read nothing, so the
	//result was "" - where new char[len] throws today
	if( s->read( (char*)&len,4 ) && len>0 ){
		char *buff=d_new char[len];
		if( s->read( buff,len ) ){
			*str=string( buff,len );
		}
		delete[] buff;
	}
	return str;
}

BBStr *bbReadLine( bbStream *s ){
	if( !debugStream( s,"ReadLine" ) ) return d_new BBStr();
	unsigned char c;
	BBStr *str=d_new BBStr();
	for(;;){
		if( s->read( (char*)&c,1 )!=1 ) break;
		if( c=='\n' ) break;
		if( c!='\r' ) *str+=c;
	}
	return str;
}

void bbWriteByte( bbStream *s,int n ){
	if( !debugStream( s,"WriteByte" ) ) return;
	s->write( (char*)&n,1 );
}

void bbWriteShort( bbStream *s,int n ){
	if( !debugStream( s,"WriteShort" ) ) return;
	s->write( (char*)&n,2 );
}

void bbWriteInt( bbStream *s,int n ){
	if( !debugStream( s,"WriteInt" ) ) return;
	s->write( (char*)&n,4 );
}

void bbWriteFloat( bbStream *s,float n ){
	if( !debugStream( s,"WriteFloat" ) ) return;
	s->write( (char*)&n,4 );
}

void bbWriteString( bbStream *s,BBStr *t ){
	if( !debugStream( s,"WriteString" ) ) { delete t;return; }
	int n=t->size();
	s->write( (char*)&n,4 );
	s->write( t->data(),t->size() );
	delete t;
}

void bbWriteLine( bbStream *s,BBStr *t ){
	if( !debugStream( s,"WriteLine" ) ) { delete t;return; }
	s->write( t->data(),t->size() );
	s->write( "\r\n",2 );
	delete t;
}

void bbCopyStream( bbStream *s,bbStream *d,int buff_size ){
	if( !debugStream( s,"CopyStream (s)" ) || !debugStream( d,"CopyStream (d)" ) ) return;
	if( buff_size<1 || buff_size>1024*1024 ){ bbCheckFailed( "CopyStream","Illegal buffer size" );return; }
	char *buff=d_new char[buff_size];
	while( s->eof()==0 && d->eof()==0 ){
		int n=s->read( buff,buff_size );
		d->write( buff,n );
		if( n<buff_size ) break;
	}
	delete[] buff;
}

// ponytail: sockets were removed. OpenTCPStream always fails, which the game's update checker
// treats as "offline"; bring back bbsockets.cpp from Blitz3D if a mod needs networking.
bbStream *bbOpenTCPStream( BBStr *server,int port,int local_port ){
	delete server;
	return 0;
}

void bbCloseTCPStream( bbStream *s ){
}

bool stream_create(){
	return true;
}

bool stream_destroy(){
	return true;
}

#include "../api/bbcall.h"
#include "../api/glue/bbstream.inc"
