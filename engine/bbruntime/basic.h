
#ifndef BASIC_H
#define BASIC_H

#include <string>

// The string type of the bb* functions: a bb function takes ownership of every BBStr* argument
// (it deletes or returns it) and the caller deletes a returned BBStr*.
struct BBStr : public std::string{
	BBStr(){}
	BBStr( const char *s ):std::string(s){}
	BBStr( const char *s,int n ):std::string(s,n){}
	BBStr( const std::string &s ):std::string(s){}
	BBStr &operator=( const char *s ){ std::string::operator=( s );return *this; }
	BBStr &operator=( const std::string &s ){ std::string::operator=( s );return *this; }
};

#endif
