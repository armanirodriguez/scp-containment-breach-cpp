#include "bbcall.h"

#include <unordered_map>
#include <vector>

static std::unordered_map<void*,int> ids;
static std::vector<void*> ptrs( 1 );	//slot 0: the null handle

int bbapi::toHandle( void *p ){
	if( !p ) return 0;
	auto it=ids.find( p );
	if( it!=ids.end() ) return it->second;
	ptrs.push_back( p );
	return ids[p]=(int)ptrs.size()-1;
}

void *bbapi::fromHandle( int h ){
	return h>0 && h<(int)ptrs.size() ? ptrs[h] : 0;
}

void bbapi::forget( void *p ){
	ids.erase( p );	//ptrs keeps the dead pointer, so the bb functions' checks still report it
}
