// Glue between the game-facing API (ints, floats, std::string) and the vendored bb* functions
// (raw pointers, BBStr*). Used by the generated glue/*.inc and by userlibs; forget() by the engine.
#ifndef BBCALL_H
#define BBCALL_H

#include <string>
#include <type_traits>

#include "../bbruntime/basic.h"

namespace bbapi{

// Handle table. Pointer-keyed: a live object always maps to the same small positive int. 0 is null;
// an int that never was a handle converts to null.
int toHandle( void *p );
void *fromHandle( int h );
// The engine calls this for every object it frees that the game can hold a handle to (the registries
// of bbblitz3d, bbgraphics, bbbank, bbstream, gxaudio, gxgraphics, gxfilesystem), so that a new
// object at the same address gets a new handle: which number an object got must not depend on where
// the heap puts it, which differs from run to run and build to build. The stale handle still converts
// to the dead pointer, as in the original where handles were the raw pointers, so the bb functions'
// checks report it ("Entity does not exist").
void forget( void *p );

// Handle families. The bb functions pass one object around under several static types
// (Entity*, Object*, Camera* ...; bbFile* and bbStream*). A handle always stores the family's
// root pointer, declared next to the classes as:   Root *bbHandleRoot( Root* );
// A type without such a declaration is its own root.
struct NoRoot{};
NoRoot bbHandleRoot( ... );

template<class T> struct RootOf{
	static_assert( sizeof(T)>0,"handle types must be complete here" );
	typedef decltype( bbHandleRoot( (T*)0 ) ) R;	//global overloads are found by ADL
	typedef std::conditional_t<std::is_same_v<R,NoRoot>,T,std::remove_pointer_t<R>> type;
};

template<class T> T *fromHandle( int h ){
	return static_cast<T*>( static_cast<typename RootOf<T>::type*>( fromHandle( h ) ) );
}

template<class T> int toHandle( T *p ){
	return toHandle( static_cast<void*>( static_cast<typename RootOf<T>::type*>( p ) ) );
}

// Arg<P>: converts an API argument (type api) to the engine parameter type P.
template<class P> struct Arg;
template<> struct Arg<int>{
	typedef int api;
	static int get( int v ){ return v; }
};
template<> struct Arg<float>{
	typedef float api;
	static float get( float v ){ return v; }
};
template<> struct Arg<BBStr*>{
	typedef std::string api;
	static BBStr *get( const std::string &s ){ return new BBStr( s ); }	//freed by the callee
};
template<class T> struct Arg<T*>{
	typedef int api;
	static T *get( int h ){ return fromHandle<T>( h ); }
};

// Ret<E>: converts an engine result of type E to the API type (type api).
template<class E> struct Ret;
template<> struct Ret<int>{
	typedef int api;
	static int get( int v ){ return v; }
};
template<> struct Ret<float>{
	typedef float api;
	static float get( float v ){ return v; }
};
template<> struct Ret<BBStr*>{
	typedef std::string api;
	static std::string get( BBStr *s ){ std::string t=*s;delete s;return t; }
};
template<class T> struct Ret<T*>{
	typedef int api;
	static int get( T *p ){ return toHandle( p ); }
};

// call<R>( bbFunc,args... ): R and the argument types are what the builtin table promises;
// they are checked here against the real signature of the engine function.
template<class R,class E,class... P,class... A> R call( E (*f)( P... ),const A&... a ){
	static_assert( sizeof...(P)==sizeof...(A),"argument count differs from the bb function" );
	static_assert( (std::is_same_v<typename Arg<P>::api,A> && ...),"argument type differs from the bb function" );
	if constexpr( std::is_void_v<E> ){
		static_assert( std::is_void_v<R>,"the bb function returns nothing" );
		f( Arg<P>::get( a )... );
	}else if constexpr( std::is_void_v<R> ){
		Ret<E>::get( f( Arg<P>::get( a )... ) );	//a result the Blitz command never exposed
	}else{
		static_assert( std::is_same_v<typename Ret<E>::api,R>,"return type differs from the bb function" );
		return Ret<E>::get( f( Arg<P>::get( a )... ) );
	}
}

}

#endif
