// Self-test of the Blitz3D language runtime (engine/lang/bblang.h). Console program, no engine:
//   cl /nologo /std:c++20 /EHsc /W4 tests\lang_selftest.cpp && lang_selftest.exe
// Expected values come from the original compiler / runtime sources (see the header of bblang.h).
#include "../engine/lang/bblang.h"

#include <climits>
#include <stdexcept>

// The engine's bbFatal ends the program; here it throws so the fatal paths can be checked.
[[noreturn]] void bbFatal( const std::string &msg ){ throw std::runtime_error( msg ); }

static int failures;
#define CHECK( cond ) do{ if( !( cond ) ){ ++failures; printf( "FAILED line %d: %s\n", __LINE__, #cond ); } }while( 0 )
#define CHECK_STR( expr, want ) do{ std::string got_ = ( expr ); if( got_ != ( want ) ){ ++failures; \
	printf( "FAILED line %d: %s = \"%s\", expected \"%s\"\n", __LINE__, #expr, got_.c_str(), want ); } }while( 0 )

struct Thing : bbObj {
	int id = 0;
	float f = 0.0f;
	std::string name;
	bbRef<Thing> other;
	bbVec<int, 4> slots;	// Field slots[3]
};
struct Other : bbObj {
	int id = 0;
};

static std::string fatalMessage( void ( *fn )() ){
	try{ fn(); }catch( const std::runtime_error &e ){ return e.what(); }
	return "(no error)";
}

// ids of all live Things in list order, e.g. "1,2,3"
static std::string order(){
	std::string s;
	for( bbRef<Thing> t = bbFirst<Thing>(); t != nullptr; t = bbAfter( t ) ) s += ( s.empty() ? "" : "," ) + bbStr( t->id );
	return s;
}

static bbRef<Thing> make( int id ){
	bbRef<Thing> t = bbNew<Thing>();
	t->id = id;
	return t;
}

static void conversions(){
	// float -> int rounds to nearest, ties to even (x87 fistp)
	CHECK( bbInt( 0.5f ) == 0 );
	CHECK( bbInt( 1.5f ) == 2 );
	CHECK( bbInt( 2.5f ) == 2 );
	CHECK( bbInt( -0.5f ) == 0 );
	CHECK( bbInt( -1.5f ) == -2 );
	CHECK( bbInt( 2.4999f ) == 2 );
	CHECK( bbInt( 2.5001f ) == 3 );
	CHECK( bbInt( -7.7f ) == -8 );
	CHECK( bbInt( bbNaN ) == INT_MIN );
	CHECK( bbInt( bbInfinity ) == INT_MIN );
	CHECK( bbInt( 3e9f ) == INT_MIN );
	CHECK( bbInt( bbNaN ) == bbInt( bbNaN ) );	// the game tests Int(x)=Int(NaN)

	// Str(float): stdutil ftoa()
	CHECK_STR( bbStr( 0.0f ), "0.0" );
	CHECK_STR( bbStr( -0.0f ), "-0.0" );
	CHECK_STR( bbStr( 1.0f ), "1.0" );
	CHECK_STR( bbStr( 0.5f ), "0.5" );
	CHECK_STR( bbStr( 1.5f ), "1.5" );
	CHECK_STR( bbStr( -2.25f ), "-2.25" );
	CHECK_STR( bbStr( 100.0f ), "100.0" );
	CHECK_STR( bbStr( 0.1f ), "0.1" );
	CHECK_STR( bbStr( 3.1415927f ), "3.14159" );
	CHECK_STR( bbStr( 123456.7f ), "123457.0" );
	CHECK_STR( bbStr( 100000.5f ), "100001.0" );
	CHECK_STR( bbStr( 999999.5f ), "1000000.0" );
	CHECK_STR( bbStr( 1234567.0f ), "1234570.0" );
	CHECK_STR( bbStr( 12345678.0f ), "12345700.0" );
	CHECK_STR( bbStr( 0.001f ), "0.001" );
	CHECK_STR( bbStr( 0.0001f ), "1.e-004" );
	CHECK_STR( bbStr( 0.00015f ), "1.5e-004" );
	CHECK_STR( bbStr( 1e9f ), "1.e+009" );
	CHECK_STR( bbStr( -1.5e10f ), "-1.5e+010" );
	CHECK_STR( bbStr( bbNaN ), "NaN" );
	CHECK_STR( bbStr( bbInfinity ), "Infinity" );
	CHECK_STR( bbStr( -bbInfinity ), "-Infinity" );

	// Str(int), string -> int (atoi), string -> float (atof)
	CHECK_STR( bbStr( 0 ), "0" );
	CHECK_STR( bbStr( -5 ), "-5" );
	CHECK_STR( bbStr( INT_MIN ), "-2147483648" );
	CHECK( bbInt( std::string( "42" ) ) == 42 );
	CHECK( bbInt( std::string( " \t12abc" ) ) == 12 );
	CHECK( bbInt( std::string( "-7" ) ) == -7 );
	CHECK( bbInt( std::string( "+7" ) ) == 7 );
	CHECK( bbInt( std::string( "3.9" ) ) == 3 );	// not rounded: the digits stop at '.'
	CHECK( bbInt( std::string( "x1" ) ) == 0 );
	CHECK( bbInt( std::string() ) == 0 );
	CHECK( bbInt( std::string( "4294967297" ) ) == 1 );	// the old CRT wraps
	CHECK( bbFloat( "1.5" ) == 1.5f );
	CHECK( bbFloat( "  -.5x" ) == -0.5f );
	CHECK( bbFloat( "1.5e3" ) == 1500.0f );
	CHECK( bbFloat( "2d2" ) == 200.0f );
	CHECK( bbFloat( "1e" ) == 1.0f );
	CHECK( bbFloat( "abc" ) == 0.0f );
	CHECK( bbFloat( "inf" ) == 0.0f );
	CHECK( bbFloat( "0x10" ) == 0.0f );
}

static int calls;
static int counted( int v ){ ++calls; return v; }

static void operators(){
	// And / Or / Xor are bitwise and evaluate both sides
	CHECK( ( 6 & 3 ) == 2 );
	CHECK( ( 4 | 1 ) == 5 );
	CHECK( ( 6 ^ 3 ) == 5 );
	CHECK( ( 2 & 1 ) == 0 );	// "If 2 And 1" is false in Blitz
	calls = 0;
	CHECK( ( counted( 0 ) & counted( 1 ) ) == 0 );
	CHECK( ( counted( 1 ) | counted( 1 ) ) == 1 );
	CHECK( calls == 4 );
	CHECK( ( 5 ^ -1 ) == -6 );	// "~5"

	CHECK( bbShl( 1, 4 ) == 16 );
	CHECK( bbShl( 1, 33 ) == 2 );	// count modulo 32
	CHECK( bbShr( -1, 28 ) == 15 );
	CHECK( bbSar( -16, 2 ) == -4 );
	CHECK( bbShl( 0x40000000, 1 ) == INT_MIN );
	CHECK( ( -7 >> 1 ) == -4 );	// "x / 2" with a constant power of two was compiled to sar
	CHECK( -7 / 3 == -2 );
	CHECK( -7 % 3 == -1 );

	CHECK( bbAbs( -3 ) == 3 );
	CHECK( bbAbs( -2.5f ) == 2.5f );
	CHECK( bbSgn( -9 ) == -1 );
	CHECK( bbSgn( 0 ) == 0 );
	CHECK( bbSgn( 0.25f ) == 1.0f );
	CHECK( bbSgn( -0.25f ) == -1.0f );
	CHECK( bbPow( 2.0f, 10.0f ) == 1024.0f );
	CHECK( bbPow( 999.0f, 99999.0f ) == bbInfinity );	// the game's INFINITY constant
	CHECK( std::isnan( bbPow( -1.0f, 0.5f ) ) );	// the game's NAN constant
	CHECK( std::fmod( 7.5f, 2.0f ) == 1.5f );
	CHECK( std::fmod( -7.5f, 2.0f ) == -1.5f );

	// float = and <>: true / false when an operand is NaN (the opposite of C++), exact for int operands
	CHECK( bbEq( 1.5f, 1.5f ) && !bbEq( 1.5f, 2.5f ) && bbNe( 1.5f, 2.5f ) && !bbNe( 1.5f, 1.5f ) );
	CHECK( bbEq( 0.0f, -0.0f ) && bbEq( bbInfinity, bbInfinity ) && bbNe( bbInfinity, -bbInfinity ) );
	CHECK( bbEq( bbNaN, 1.0f ) && bbEq( 1.0f, bbNaN ) && bbEq( bbNaN, bbNaN ) && bbEq( bbNaN, bbInfinity ) );
	CHECK( !bbNe( bbNaN, 1.0f ) && !bbNe( 1.0f, bbNaN ) && !bbNe( bbNaN, bbNaN ) );
	CHECK( bbNe( double( 16777217 ), 16777216.0f ) && bbEq( double( 16777216 ), 16777216.0f ) );
	CHECK( double( 16777217 ) > 16777216.0f );	// how a mixed int / float comparison is emitted

	// strings compare bytewise
	CHECK( std::string( "abc" ) < std::string( "abd" ) );
	CHECK( std::string( "Z" ) < std::string( "a" ) );
	CHECK( std::string( "10" ) < std::string( "9" ) );
}

static void objects(){
	CHECK( bbFirst<Thing>() == nullptr );
	CHECK( bbLast<Thing>() == nullptr );

	// New appends
	bbRef<Thing> a = make( 1 ), b = make( 2 ), c = make( 3 );
	CHECK_STR( order(), "1,2,3" );
	CHECK( bbFirst<Thing>() == a );
	CHECK( bbLast<Thing>() == c );
	CHECK( bbAfter( a ) == b );
	CHECK( bbBefore( c ) == b );
	CHECK( bbBefore( a ) == nullptr );
	CHECK( bbAfter( c ) == nullptr );
	CHECK( a != b );
	CHECK( a->f == 0.0f && a->name.empty() && a->other == nullptr && a->slots[3] == 0 );

	// Insert
	bbInsertBefore( c, a );
	CHECK_STR( order(), "3,1,2" );
	bbInsertAfter( c, b );
	CHECK_STR( order(), "1,2,3" );
	bbInsertAfter( a, c );
	CHECK_STR( order(), "2,3,1" );
	bbInsertBefore( a, bbFirst<Thing>() );
	CHECK_STR( order(), "1,2,3" );
	bbInsertBefore( b, b );	// no-op
	CHECK_STR( order(), "1,2,3" );

	// Handle / Object
	CHECK( bbHandle( bbRef<Thing>() ) == 0 );
	int h = bbHandle( b );
	CHECK( h != 0 );
	CHECK( bbHandle( b ) == h );
	CHECK( bbHandle( a ) != h );
	CHECK( bbObject<Thing>( h ) == b );
	CHECK( bbObject<Other>( h ) == nullptr );	// wrong type
	CHECK( bbObject<Thing>( 0 ) == nullptr );
	CHECK( bbObject<Thing>( 123456 ) == nullptr );

	// Delete: every reference to the object becomes equal to Null
	bbRef<Thing> b2 = b;
	b->name = "bee";
	bbDelete( b );
	CHECK( b == nullptr );
	CHECK( b2 == nullptr );
	CHECK( b == b2 );
	CHECK( bbHandle( b ) == 0 );
	CHECK( bbObject<Thing>( h ) == nullptr );
	CHECK_STR( order(), "1,3" );
	CHECK( bbAfter( a ) == c );
	CHECK( bbAfter( b2 ) == c );	// a deleted object that is still referenced keeps its place
	CHECK( bbBefore( b2 ) == a );
	bbDelete( b );	// deleting twice / deleting Null is harmless
	bbDelete( bbRef<Thing>() );
	b = nullptr;
	b2 = nullptr;

	// Delete releases the fields: an object only referenced by a deleted object's field goes away
	bbRef<Thing> d = make( 4 );
	d->other = c;
	d->slots[2] = 7;
	CHECK( d->slots[2] == 7 );
	CHECK( d->slots[5] == 0 );	// out of range: reads 0, write dropped, no crash
	d->slots[5] = 9;
	CHECK( d->slots[5] == 0 && d->slots[3] == 0 );
	bbDelete( d );
	CHECK( c != nullptr );
	CHECK_STR( order(), "1,3" );

	// Delete inside For Each: the loop goes on with the element after the deleted one
	make( 5 ); make( 6 ); make( 7 );
	CHECK_STR( order(), "1,3,5,6,7" );
	std::string seen;
	bbRef<Thing> t;
	for( t = bbFirst<Thing>(); t != nullptr; t = bbAfter( t ) ){
		seen += bbStr( t->id );
		if( t->id == 3 || t->id == 5 ) bbDelete( t );
		if( t != nullptr && t->id == 1 ) bbDelete( bbAfter( bbAfter( bbAfter( t ) ) ) );	// 6, ahead of the loop
	}
	CHECK_STR( seen, "1357" );
	CHECK( t == nullptr );	// Null after the loop ran to its end
	CHECK_STR( order(), "1,7" );

	// For Each ... Exit keeps the variable
	for( t = bbFirst<Thing>(); t != nullptr; t = bbAfter( t ) ) if( t->id == 7 ) break;
	CHECK( t != nullptr && t->id == 7 );

	// a New object goes to the end even while tombstones are linked
	bbRef<Thing> keep = t;
	bbDelete( t );
	make( 8 );
	CHECK_STR( order(), "1,8" );
	CHECK( bbAfter( keep ) != nullptr && bbAfter( keep )->id == 8 );
	CHECK( bbBefore( keep ) == a );

	// Delete Each
	bbRef<Other> o = bbNew<Other>();
	bbDeleteEach<Thing>();
	CHECK( bbFirst<Thing>() == nullptr );
	CHECK( a == nullptr && c == nullptr && keep == nullptr );
	CHECK( o != nullptr && bbFirst<Other>() == o );	// other types are untouched
	bbRef<Thing> again = make( 9 );
	CHECK_STR( order(), "9" );
	bbDeleteEach<Thing>();
	bbDeleteEach<Other>();
}

// Null and deleted objects in the runtime the game shipped with: logged, not fatal.
static void nullObjects(){
	CHECK_STR( bbErrorLog(), "" );
	bbRef<Thing> n, a = make( 1 ), dead = make( 2 );
	a->other = a;
	bbDelete( dead );

	// reads give 0 / "" / Null, one message per access
	CHECK( n->id == 0 && n->f == 0.0f && n->name.empty() && n->other == nullptr );
	CHECK( bbErrors().size() == 4 );
	CHECK_STR( bbErrorLog(), "Field reference: Object does not exist" );
	bbErrors().clear();

	// writes are lost: the next access sees a blank object again, and nothing holds on to what was stored
	n->id = 5;
	n->name = "x";
	n->other = a;
	CHECK( n->id == 0 && n->name.empty() && n->other == nullptr );
	dead->id = 7;	// same through a reference to a deleted object
	CHECK( dead->id == 0 );
	CHECK( bbErrors().size() == 8 );
	bbErrors().clear();

	// a chain logs once per Null link; reading through it gives Null / 0
	CHECK( n->other->other == nullptr );
	CHECK( bbErrors().size() == 2 );
	CHECK( a->other->other->id == 1 && bbErrors().size() == 2 );	// live objects log nothing
	bbErrors().clear();

	// After / Before of Null give Null; Insert with a Null operand does nothing; o1 is checked first
	CHECK( bbAfter( n ) == nullptr );
	CHECK( bbBefore( n ) == nullptr );
	bbInsertBefore( n, a );
	bbInsertBefore( a, n );
	bbInsertAfter( n, n );
	bbInsertAfter( a, n );
	CHECK_STR( order(), "1" );
	// ErrorLog() hands out the newest message first and "" when the log is empty
	CHECK_STR( bbErrorLog(), "ObjInsAfter (o2): Object does not exist" );
	CHECK_STR( bbErrorLog(), "ObjInsAfter (o1): Object does not exist" );
	CHECK_STR( bbErrorLog(), "ObjInsBefore (o2): Object does not exist" );
	CHECK_STR( bbErrorLog(), "ObjInsBefore (o1): Object does not exist" );
	CHECK_STR( bbErrorLog(), "ObjPrev: Object does not exist" );
	CHECK_STR( bbErrorLog(), "ObjNext: Object does not exist" );
	CHECK_STR( bbErrorLog(), "" );
	CHECK( bbAfter( dead ) == nullptr && bbBefore( dead ) == a && bbErrors().empty() );	// deleted, not Null: no error

	// a Blitz array field of a Null object: the runtime had nothing to index and the program died
	CHECK_STR( fatalMessage( []{ bbRef<Thing> none; none->slots[1] = 3; } ), "Memory access violation" );
	CHECK_STR( fatalMessage( []{ bbRef<Thing> none; int v = none->slots[0]; (void)v; } ), "Memory access violation" );
	a->slots[1] = 3;	// a live object's array still works after the blank one was touched ...
	bbDelete( a );
	bbRef<Thing> b = make( 3 );
	CHECK( b->slots[1] == 0 );	// ... and Delete / New leave no trace of it
	bbErrors().clear();
	bbDeleteEach<Thing>();
}

static void arrays(){
	// Dim a(2,3): (2+1)*(3+1) elements, first index varies fastest, zero initialised
	bbArray<int> a;
	a.dim( 2, 3 );
	CHECK( a.data.size() == 12 );
	for( int y = 0; y <= 3; ++y ) for( int x = 0; x <= 2; ++x ){ CHECK( a( x, y ) == 0 ); a( x, y ) = x + 10 * y; }
	CHECK( a.data[0] == 0 && a.data[1] == 1 && a.data[2] == 2 && a.data[3] == 10 && a.data[11] == 32 );
	CHECK( a( 2, 3 ) == 32 );
	CHECK( a( 3, 0 ) == 10 );	// no per-dimension check: (3,0) is the same element as (0,1)
	CHECK( a( 0, 4 ) == 0 );	// outside the allocation: reads 0 ...
	a( 0, 4 ) = 5;	// ... and the write is dropped
	CHECK( a( 0, 4 ) == 0 );
	CHECK( a( -1, 0 ) == 0 );

	// re-Dim clears and may change the size
	a.dim( 1, 1 );
	CHECK( a.data.size() == 4 );
	CHECK( a( 1, 1 ) == 0 && a( 0, 0 ) == 0 );
	a.dim( 5, 0 );
	CHECK( a.data.size() == 6 );

	bbArray<std::string> s;
	CHECK( s( 0 ).empty() );	// used before any Dim
	s.dim( 3 );
	s( 3 ) = "x";
	CHECK_STR( s( 3 ), "x" );
	s.dim( 3 );
	CHECK_STR( s( 3 ), "" );

	bbArray<float> f3;
	f3.dim( 1, 2, 3 );
	CHECK( f3.data.size() == 24 );
	f3( 1, 2, 3 ) = 1.5f;
	CHECK( f3.data[1 + 2 * 2 + 3 * 6] == 1.5f );

	bbArray<bbRef<Thing>> objs;
	objs.dim( 2 );
	CHECK( objs( 1 ) == nullptr );
	objs( 1 ) = make( 1 );
	CHECK( objs( 1 )->id == 1 );
	bbDeleteEach<Thing>();
	CHECK( objs( 1 ) == nullptr );

	// Blitz array "v[3]": 4 elements
	bbVec<float, 4> v;
	CHECK( v[0] == 0.0f && v[3] == 0.0f );
	v[3] = 2.0f;
	CHECK( v[3] == 2.0f );
	CHECK( v[4] == 0.0f && v[-1] == 0.0f );
}

static void data(){
	static const bbDataItem table[] = { 1, 2.75f, "3", -2.75f, "4.5", "abc", 7, bbDataItem() };
	CHECK_STR( fatalMessage( []{ bbReadInt(); } ), "Out of data" );	// nothing restored yet
	bbRestore( table );
	CHECK( bbReadInt() == 1 );
	CHECK( bbReadInt() == 2 );	// a float item read into an int truncates (C cast), it does not round
	CHECK( bbReadInt() == 3 );
	CHECK( bbReadInt() == -2 );
	CHECK( bbReadFloat() == 4.5f );
	CHECK_STR( bbReadStr(), "abc" );
	CHECK_STR( bbReadStr(), "7" );
	CHECK_STR( fatalMessage( []{ bbReadStr(); } ), "Out of data" );
	bbRestore( table + 1 );	// Restore label
	CHECK_STR( bbReadStr(), "2.75" );
	CHECK( bbReadFloat() == 3.0f );
	bbRestore( table );
	CHECK( bbReadFloat() == 1.0f );
	CHECK( bbReadFloat() == 2.75f );
}

int main(){
	conversions();
	operators();
	objects();
	nullObjects();
	arrays();
	data();
	if( failures ){ printf( "lang_selftest: %d check(s) FAILED\n", failures ); return 1; }
	printf( "lang_selftest: all checks passed\n" );
	return 0;
}
