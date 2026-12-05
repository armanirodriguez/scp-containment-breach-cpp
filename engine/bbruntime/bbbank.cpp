
#include "std.h"
#include "bbbank.h"
#include "bbstream.h"
#include "../api/bbcall.h"

static set<bbBank*> bank_set;

//Checked outside debug mode too, as the runtime the game shipped with does: see bbCheckFailed (bbsys.h).
//A skipped Peek gives 0, a skipped Poke writes nothing.
static inline bool debugBank( bbBank *b,const char *fn ){
	return bank_set.count( b ) || bbCheckFailed( fn,"bbBank does not exist" );
}

static inline bool debugBank( bbBank *b,int offset,const char *fn ){
	return debugBank( b,fn ) && ( offset<b->size || bbCheckFailed( fn,"Offset out of range" ) );
}

bbBank *bbCreateBank( int size ){
	bbBank *b=d_new bbBank( size );
	bank_set.insert( b );
	return b;
}

void bbFreeBank( bbBank *b ){
	if( !bank_set.erase( b ) ) return;
	bbapi::forget( b );
	delete b;
}

int bbBankSize( bbBank *b ){
	if( !debugBank( b,"BankSize" ) ) return 0;
	return b->size;
}

void  bbResizeBank( bbBank *b,int size ){
	if( !debugBank( b,"ResizeBank" ) ) return;
	b->resize( size );
}

void  bbCopyBank( bbBank *src,int src_p,bbBank *dest,int dest_p,int count ){
	if( !debugBank( src,src_p+count-1,"CopyBank (src)" ) || !debugBank( dest,dest_p+count-1,"CopyBank (dest)" ) ) return;
	memmove( dest->data+dest_p,src->data+src_p,count );
}

int  bbPeekByte( bbBank *b,int offset ){
	if( !debugBank( b,offset,"PeekByte" ) ) return 0;
	return *(unsigned char*)(b->data+offset);
}

int  bbPeekShort( bbBank *b,int offset ){
	if( !debugBank( b,offset+1,"PeekShort" ) ) return 0;
	return *(unsigned short*)(b->data+offset);
}

int  bbPeekInt( bbBank *b,int offset ){
	if( !debugBank( b,offset+3,"PeekInt" ) ) return 0;
	return *(int*)(b->data+offset);
}

float  bbPeekFloat( bbBank *b,int offset ){
	if( !debugBank( b,offset+3,"PeekFloat" ) ) return 0;
	return *(float*)(b->data+offset);
}

void  bbPokeByte( bbBank *b,int offset,int value ){
	if( !debugBank( b,offset,"PokeByte" ) ) return;
	*(char*)(b->data+offset)=value;
}

void  bbPokeShort( bbBank *b,int offset,int value ){
	if( !debugBank( b,offset,"PokeShort" ) ) return;
	*(unsigned short*)(b->data+offset)=value;
}

void  bbPokeInt( bbBank *b,int offset,int value ){
	if( !debugBank( b,offset,"PokeInt" ) ) return;
	*(int*)(b->data+offset)=value;
}

void  bbPokeFloat( bbBank *b,int offset,float value ){
	if( !debugBank( b,offset,"PokeFloat" ) ) return;
	*(float*)(b->data+offset)=value;
}

int   bbReadBytes( bbBank *b,bbStream *s,int offset,int count ){
	if( !debugBank( b,offset+count-1,"ReadBytes" ) || !debugStream( s,"ReadBytes" ) ) return 0;
	return s->read( b->data+offset,count );
}

int   bbWriteBytes( bbBank *b,bbStream *s,int offset,int count ){
	if( !debugBank( b,offset+count-1,"WriteBytes" ) || !debugStream( s,"WriteBytes" ) ) return 0;
	return s->write( b->data+offset,count );
}

bool bank_create(){
	return true;
}

bool bank_destroy(){
	while( bank_set.size() ) bbFreeBank( *bank_set.begin() );
	return true;
}

#include "../api/bbcall.h"
#include "../api/glue/bbbank.inc"
