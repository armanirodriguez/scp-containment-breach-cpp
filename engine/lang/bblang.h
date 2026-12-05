// Blitz3D language runtime for the translated game code: conversions, Type objects, Dim arrays, Data.
// Header only. Semantics follow the original Blitz3D compiler and runtime (compiler/*node.cpp,
// codegen_x86, bbruntime/basic.cpp, stdutil/stdutil.cpp - zlib licence, Blitz Research Ltd).
#ifndef BBLANG_H
#define BBLANG_H

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
#include <xmmintrin.h>

// Declared in engine/api/bbrun.h: reports a runtime error through the engine and ends the program.
[[noreturn]] void bbFatal( const std::string &msg );

constexpr float bbInfinity = std::numeric_limits<float>::infinity();
constexpr float bbNaN = std::numeric_limits<float>::quiet_NaN();

// ---------------------------------------------------------------- conversions

// float -> int exactly as the compiler's "fistp" did it: round to nearest, ties to even,
// 0x80000000 for NaN and out-of-range values. Used for Int(), implicit conversions and conditions.
inline int bbInt( float f ){ return _mm_cvtss_si32( _mm_set_ss( f ) ); }

// string -> int: atoi of the VC6 CRT (leading blanks, sign, digits; overflow wraps).
inline int bbInt( const std::string &s ){
	const unsigned char *p = (const unsigned char *)s.c_str();
	while( *p == ' ' || ( *p >= 9 && *p <= 13 ) ) ++p;
	bool neg = *p == '-';
	if( *p == '-' || *p == '+' ) ++p;
	unsigned n = 0;
	for( ; *p >= '0' && *p <= '9'; ++p ) n = n * 10 + ( *p - '0' );
	return (int)( neg ? 0u - n : n );
}

// string -> float: (float)atof. Only the plain decimal syntax of the old CRT is accepted
// (no hex floats, "inf" or "nan"); "d" works as exponent letter like it did there.
inline float bbFloat( const std::string &s ){
	const char *p = s.c_str();
	while( *p == ' ' || ( *p >= 9 && *p <= 13 ) ) ++p;
	std::string t;
	if( *p == '-' || *p == '+' ) t += *p++;
	bool digits = false;
	for( ; *p >= '0' && *p <= '9'; ++p ){ t += *p; digits = true; }
	if( *p == '.' ){
		t += *p++;
		for( ; *p >= '0' && *p <= '9'; ++p ){ t += *p; digits = true; }
	}
	if( !digits ) return 0;
	if( *p == 'e' || *p == 'E' || *p == 'd' || *p == 'D' ){
		const char *q = p + 1;
		std::string x = "e";
		if( *q == '-' || *q == '+' ) x += *q++;
		if( *q >= '0' && *q <= '9' ){
			for( ; *q >= '0' && *q <= '9'; ++q ) x += *q;
			t += x;
		}
	}
	return (float)strtod( t.c_str(), nullptr );
}

inline std::string bbStr( int n ){ return std::to_string( n ); }

// float -> string: stdutil's ftoa(): 6 significant digits, plain notation for 1e-3 <= |n| < 1e8 with
// at least one decimal, else the old _gcvt form ("1.e+009", "1.5e-005"); "NaN", "Infinity", "-Infinity".
inline std::string bbStr( float n ){
	if( std::isnan( n ) ) return "NaN";
	if( std::isinf( n ) ) return n > 0 ? "Infinity" : "-Infinity";
	char e[40];	// d.dddddddddddddddde+XX : 17 significant digits like the CRT's _fltout
	snprintf( e, sizeof( e ), "%.16e", std::fabs( (double)n ) );
	std::string t( 1, e[0] );
	t.append( e + 2, 16 );
	int dec = n == 0 ? 0 : atoi( e + 19 ) + 1;
	bool up = t[6] >= '5';	// the CRT rounded the digit string half up (_fptostr)
	t.resize( 6 );
	if( up ){
		int k = 5;
		while( k >= 0 && t[k] == '9' ) t[k--] = '0';
		if( k >= 0 ) ++t[k]; else { t = "100000"; ++dec; }
	}
	std::string sign = std::signbit( n ) ? "-" : "";
	if( dec <= -3 || dec > 8 ){
		std::string m = t.substr( 0, 1 ) + "." + t.substr( 1 );
		while( m.back() == '0' ) m.pop_back();	// _gcvt keeps the decimal point
		char x[16];
		snprintf( x, sizeof( x ), "e%c%03d", dec - 1 < 0 ? '-' : '+', abs( dec - 1 ) );
		return sign + m + x;
	}
	if( dec <= 0 ){
		t = "0." + std::string( -dec, '0' ) + t;
		dec = 1;
	}else if( dec < 6 ){
		t = t.substr( 0, dec ) + "." + t.substr( dec );
	}else{
		t = t + std::string( dec - 6, '0' ) + ".0";
		dec += dec - 6;
	}
	int dp1 = dec + 1, p = (int)t.size();
	while( --p > dp1 && t[p] == '0' ){}
	return sign + t.substr( 0, p + 1 );
}

// ---------------------------------------------------------------- operators

// Float "=" and "<>". The compiler tested only the zero flag of the x87 compare, which is also set when an
// operand is NaN: NaN = x is true and NaN <> x is false, the opposite of C++. The game relies on it
// (WrapAngle turns NaN into 0 that way). Taking double keeps an int operand exact, as the compiler's "fild" did.
inline bool bbNe( double a, double b ){ return a < b || a > b; }
inline bool bbEq( double a, double b ){ return !bbNe( a, b ); }
inline int bbAbs( int n ){ return n >= 0 ? n : -n; }
inline float bbAbs( float n ){ return n >= 0 ? n : -n; }
inline int bbSgn( int n ){ return n > 0 ? 1 : ( n < 0 ? -1 : 0 ); }
inline float bbSgn( float n ){ return n > 0 ? 1.0f : ( n < 0 ? -1.0f : 0.0f ); }
inline float bbPow( float x, float y ){ return (float)std::pow( (double)x, (double)y ); }	// the "^" operator
// Shl / Shr / Sar: the x86 shifts, count taken modulo 32.
constexpr int bbShl( int n, int c ){ return (int)( (unsigned)n << ( c & 31 ) ); }
constexpr int bbShr( int n, int c ){ return (int)( (unsigned)n >> ( c & 31 ) ); }
constexpr int bbSar( int n, int c ){ return n >> ( c & 31 ); }

// ---------------------------------------------------------------- error log
//
// The game was built with a modified Blitz3D ("MAV-less", mavless_bin.zip) whose runtime does not stop when a
// Null or deleted object is used: it records a message, lets reads see 0 / "" / Null, drops writes and carries
// on. The game collects the messages with ErrorLog() (CatchErrors in Main.bb). Behaviour and message texts are
// those of that runtime.dll (_bbFieldPtrAdd, _bbObjNext, _bbObjPrev, _bbObjInsBefore, _bbObjInsAfter).

inline std::vector<std::string> &bbErrors(){
	static std::vector<std::string> log;
	return log;
}
inline void bbError( const char *msg ){ bbErrors().push_back( msg ); }

// The Blitz command ErrorLog(): takes the most recent message off the log, "" when the log is empty.
inline std::string bbErrorLog(){
	std::vector<std::string> &log = bbErrors();
	if( log.empty() ) return "";
	std::string msg = std::move( log.back() );
	log.pop_back();
	return msg;
}

// ---------------------------------------------------------------- diagnostics

inline void bbLogOnce( bool &done, const char *msg ){
	if( done ) return;
	done = true;
	printf( "[bblang] %s (reported once)\n", msg );
	fflush( stdout );
}

// Out-of-range element access. Release-mode Blitz did no checks and the game relies on that in places,
// so this is not fatal: reads give 0 / "" / Null and writes are dropped.
template<class T> T &bbOutOfRange( const char *msg ){
	static bool logged;
	static T scratch;
	bbLogOnce( logged, msg );
	scratch = T();
	return scratch;
}

// ---------------------------------------------------------------- Type objects
//
// Every Blitz "Type" is a struct derived from bbObj. Each type keeps its instances in one ordered list
// (New appends). Delete releases the fields and marks the object dead; the dead object stays linked
// in the list until the last bbRef to it is gone, so "After" still works on it (this is what makes
// deleting inside For Each safe) and every remaining reference compares equal to Null.

struct bbObj {
	bbObj *bb_next = nullptr, *bb_prev = nullptr;
	int bb_refs = 0;	// references held by variables, +1 while alive; -1 marks the list head
	int bb_handle = 0;	// Handle() id, 0 if none was handed out
	bool bb_alive = false;
	bbObj() = default;
	bbObj( const bbObj & ){}	// copying a Type copies its fields, never the list links
	bbObj &operator=( const bbObj & ){ return *this; }
	virtual ~bbObj() = default;
};

template<class T> bbObj &bbHead(){
	static bbObj head;
	if( !head.bb_next ){ head.bb_next = head.bb_prev = &head; head.bb_refs = -1; }
	return head;
}

inline void bbUnlink( bbObj *o ){
	o->bb_next->bb_prev = o->bb_prev;
	o->bb_prev->bb_next = o->bb_next;
}

inline void bbLinkBefore( bbObj *o, bbObj *next ){
	o->bb_next = next;
	o->bb_prev = next->bb_prev;
	next->bb_prev->bb_next = o;
	next->bb_prev = o;
}

inline void bbRelease( bbObj *o ){
	if( o && !--o->bb_refs ){ bbUnlink( o ); delete o; }
}

// Set while the stand-in object of a type is constructed, so that its Blitz arrays know what they are.
inline bool bbMakingBlank = false;

// What a field access through a Null or deleted object lands in: a blank object of the type, blank again on
// every such access (the runtime pointed the access at a scratch cell that it zeroed each time).
template<class T> T &bbNoObject(){
	static T &blank = *[]{ bbMakingBlank = true; T *o = new T(); bbMakingBlank = false; return o; }();
	bbError( "Field reference: Object does not exist" );
	blank = T();
	return blank;
}

// Counted reference to a Type object; what a Blitz variable of type ".T" holds.
template<class T> class bbRef {
	bbObj *p = nullptr;	// kept as the base so that T may still be incomplete in declarations
public:
	bbRef() = default;
	bbRef( std::nullptr_t ){}
	explicit bbRef( bbObj *o ) : p( o ){ if( p ) ++p->bb_refs; }
	bbRef( const bbRef &o ) : p( o.p ){ if( p ) ++p->bb_refs; }
	bbRef( bbRef &&o ) noexcept : p( o.p ){ o.p = nullptr; }
	~bbRef(){ bbRelease( p ); }
	bbRef &operator=( const bbRef &o ){
		if( o.p ) ++o.p->bb_refs;	// first, in case of self assignment
		bbObj *old = p;
		p = o.p;
		bbRelease( old );
		return *this;
	}
	bbRef &operator=( bbRef &&o ) noexcept { std::swap( p, o.p ); return *this; }

	// Field access. Through a Null or deleted object it is logged and works on a blank object.
	T *operator->() const { return p && p->bb_alive ? static_cast<T *>( p ) : &bbNoObject<T>(); }
	bbObj *raw() const { return p; }	// may be a deleted object
	bbObj *live() const { return p && p->bb_alive ? p : nullptr; }
	// Identity; deleted objects are equal to Null (and to each other), as in _bbObjCompare.
	friend bool operator==( const bbRef &a, const bbRef &b ){ return a.live() == b.live(); }
};

template<class T> bbRef<T> bbNew(){
	T *o = new T();
	o->bb_alive = true;
	o->bb_refs = 1;
	bbLinkBefore( o, &bbHead<T>() );
	return bbRef<T>( o );
}

inline std::unordered_map<int, bbObj *> &bbHandles(){
	static std::unordered_map<int, bbObj *> map;
	return map;
}

// Delete: no-op on Null / already deleted objects. Takes the reference by value so the object
// stays valid while its own fields (which may hold the reference passed in) are released.
template<class T> void bbDelete( bbRef<T> r ){
	bbObj *o = r.live();
	if( !o ) return;
	*static_cast<T *>( o ) = T();
	if( o->bb_handle ){ bbHandles().erase( o->bb_handle ); o->bb_handle = 0; }
	o->bb_alive = false;
	bbRelease( o );
}

inline void bbDelete( std::nullptr_t ){}	// Delete Null

inline bbObj *bbStep( bbObj *o, bbObj *bbObj::*dir ){
	do{
		o = o->*dir;
		if( o->bb_refs < 0 ) return nullptr;
	}while( !o->bb_alive );
	return o;
}

template<class T> bbRef<T> bbFirst(){ return bbRef<T>( bbStep( &bbHead<T>(), &bbObj::bb_next ) ); }
template<class T> bbRef<T> bbLast(){ return bbRef<T>( bbStep( &bbHead<T>(), &bbObj::bb_prev ) ); }

// After / Before: also valid on a deleted object that is still referenced. Of Null: logged, gives Null.
template<class T> bbRef<T> bbAfter( const bbRef<T> &r ){
	if( !r.raw() ){ bbError( "ObjNext: Object does not exist" ); return nullptr; }
	return bbRef<T>( bbStep( r.raw(), &bbObj::bb_next ) );
}
template<class T> bbRef<T> bbBefore( const bbRef<T> &r ){
	if( !r.raw() ){ bbError( "ObjPrev: Object does not exist" ); return nullptr; }
	return bbRef<T>( bbStep( r.raw(), &bbObj::bb_prev ) );
}

template<class T> void bbDeleteEach(){
	for( bbRef<T> o = bbFirst<T>(); o != nullptr; o = bbAfter( o ) ) bbDelete( o );
}

// Insert a Before b / Insert a After b. With a Null operand: logged, nothing moves.
template<class T> void bbInsertBefore( const bbRef<T> &a, const bbRef<T> &b ){
	if( !a.raw() ) return bbError( "ObjInsBefore (o1): Object does not exist" );
	if( !b.raw() ) return bbError( "ObjInsBefore (o2): Object does not exist" );
	if( a.raw() == b.raw() ) return;
	bbUnlink( a.raw() );
	bbLinkBefore( a.raw(), b.raw() );
}
template<class T> void bbInsertAfter( const bbRef<T> &a, const bbRef<T> &b ){
	if( !a.raw() ) return bbError( "ObjInsAfter (o1): Object does not exist" );
	if( !b.raw() ) return bbError( "ObjInsAfter (o2): Object does not exist" );
	if( a.raw() == b.raw() ) return;
	bbUnlink( a.raw() );
	bbLinkBefore( a.raw(), b.raw()->bb_next );
}

// Handle(obj): 0 for Null / deleted objects, else an id that stays the same for the object's life.
inline int bbLastHandle = 0;	// ids are shared by all types
template<class T> int bbHandle( const bbRef<T> &r ){
	bbObj *o = r.live();
	if( !o ) return 0;
	if( !o->bb_handle ){
		o->bb_handle = ++bbLastHandle;
		bbHandles()[o->bb_handle] = o;
	}
	return o->bb_handle;
}

inline int bbHandle( std::nullptr_t ){ return 0; }	// Handle(Null)

// Object.T(handle): Null unless the handle belongs to a live object of exactly this type.
template<class T> bbRef<T> bbObject( int handle ){
	auto it = bbHandles().find( handle );
	if( it == bbHandles().end() ) return nullptr;
	return bbRef<T>( dynamic_cast<T *>( it->second ) );
}

// ---------------------------------------------------------------- arrays

// Blitz array "name[N]" (Field or Local): fixed size, N+1 elements, one dimension.
template<class T, int N> struct bbVec {
	T v[N];
	// Part of the stand-in object for Null (bbNoObject). There the runtime had no array to index and the
	// program died, which is kept: only plain fields of a Null object can be used without ending the game.
	const bool blank = bbMakingBlank;
	bbVec() : v() {}	// not v{}: MSVC's helper for that trips C4459 over any global named i
	bbVec( const bbVec & ) = default;
	bbVec &operator=( const bbVec &o ){
		for( int i = 0; i < N; ++i ) v[i] = o.v[i];
		return *this;
	}
	T &operator[]( int i ){
		if( blank ) bbFatal( "Memory access violation" );
		if( (unsigned)i < (unsigned)N ) return v[i];
		return bbOutOfRange<T>( "Blitz array index out of bounds" );
	}
};

// Dim array: global, re-dimensionable, n+1 elements per dimension, first index varies fastest.
// Like release-mode Blitz there is no per-dimension check: only the flattened offset counts.
template<class T> struct bbArray {
	std::vector<T> data;
	std::vector<int> scale;	// scale[k] = product of the sizes of dimensions 0..k

	template<class... N> void dim( N... n ){
		int sizes[] = { n... };
		scale.clear();
		long long size = 1;
		for( int s : sizes ){
			size *= (long long)s + 1;
			scale.push_back( (int)size );
		}
		data.clear();	// Dim never keeps old contents
		data.resize( size > 0 ? (size_t)size : 0 );
	}

	template<class... I> T &operator()( I... i ){
		int idx[] = { i... };
		if( scale.size() == sizeof...( i ) ){
			unsigned off = (unsigned)idx[0];
			for( size_t k = 1; k < sizeof...( i ); ++k ) off += (unsigned)idx[k] * (unsigned)scale[k - 1];
			if( off < data.size() ) return data[off];
		}
		return bbOutOfRange<T>( "Dim array index out of bounds" );
	}
};

// ---------------------------------------------------------------- Data / Read / Restore

struct bbDataItem {
	int type = 0;	// 0 end of data, 1 int, 2 float, 4 string (the BBTYPE_ ids)
	int i = 0;
	float f = 0;
	const char *s = nullptr;
	constexpr bbDataItem() = default;
	constexpr bbDataItem( int v ) : type( 1 ), i( v ){}
	constexpr bbDataItem( float v ) : type( 2 ), f( v ){}
	constexpr bbDataItem( const char *v ) : type( 4 ), s( v ){}
};

inline const bbDataItem *&bbDataPtr(){
	static const bbDataItem end, *ptr = &end;
	return ptr;
}

inline void bbRestore( const bbDataItem *p ){ bbDataPtr() = p; }

inline const bbDataItem &bbNextData(){
	const bbDataItem *&p = bbDataPtr();
	if( !p->type ) bbFatal( "Out of data" );
	return *p++;
}

inline int bbReadInt(){
	const bbDataItem &d = bbNextData();
	return d.type == 1 ? d.i : d.type == 2 ? bbInt( std::trunc( d.f ) ) : bbInt( std::string( d.s ) );	// float data truncates here
}
inline float bbReadFloat(){
	const bbDataItem &d = bbNextData();
	return d.type == 1 ? (float)d.i : d.type == 2 ? d.f : bbFloat( d.s );
}
inline std::string bbReadStr(){
	const bbDataItem &d = bbNextData();
	return d.type == 1 ? bbStr( d.i ) : d.type == 2 ? bbStr( d.f ) : std::string( d.s );
}

#endif
