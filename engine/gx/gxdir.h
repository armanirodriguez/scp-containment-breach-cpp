#ifndef GXDIR_H
#define GXDIR_H

#include <string>
#include <vector>

class gxDir{
public:
	gxDir( const std::vector<std::string> &names );
	~gxDir();

private:
	std::vector<std::string> names;
	size_t next;

	/***** GX INTERFACE *****/
public:
	// ".", "..", then every entry name; "" when exhausted.
	std::string getNextFile();
};

#endif
