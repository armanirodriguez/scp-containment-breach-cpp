
#ifndef LOADER_X_H
#define LOADER_X_H

#include "meshloader.h"

#include <deque>

class Loader_X : public MeshLoader{
public:
	MeshModel *load( const string &f,const Transform &conv,int hint );
};

// The parse step on its own, usable without graphics (tests, tools): an .x file as a tree of data objects.
// Stands in for IDirectXFile (d3dxof.dll). No template knowledge is needed: the int and float members of
// an object are kept as doubles in file order, and the loader knows which member is which.
struct XObj{
	struct Kid{ XObj *obj;bool ref; };

	string type,name;
	vector<double> nums;	//int and float members
	vector<string> strs;	//string members
	vector<Kid> kids;		//nested objects and resolved { references }, in file order
};

struct XFile{
	vector<XObj*> top;	//the data objects of the file, in file order
	string error;		//set if a syntax error ended the list early, like the enumeration of the original stopped
	deque<XObj> objs;	//owns the objects

	//reads a text, binary or MSZIP compressed file; false if it is missing or not an .x file
	bool load( const string &file );
};

#endif
