#include "gxdir.h"

gxDir::gxDir( const std::vector<std::string> &n ):names(n),next(0){
}

gxDir::~gxDir(){
}

std::string gxDir::getNextFile(){
	return next<names.size() ? names[next++] : "";
}
