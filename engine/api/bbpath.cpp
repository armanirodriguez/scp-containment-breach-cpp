#include "bbpath.h"

#include <algorithm>
#include <filesystem>
#include <vector>
#include <stdlib.h>
#include <string.h>

namespace fs=std::filesystem;

const std::string &bbBaseDir(){
	static const std::string base=[]{
		const char *e=getenv( "BB_BASEDIR" );
		std::string t=e ? e : "";
		std::replace( t.begin(),t.end(),'\\','/' );
		while( t.size() && t.back()=='/' ) t.pop_back();
		return t;
	}();
	return base;
}

static bool modOrderSet=false;
static std::vector<std::string> modOrder;

void bbSetModOrder( const std::vector<std::string> &ids ){
	modOrder=ids;
	modOrderSet=true;
}

std::string bbResolvePath( const std::string &path ){
	std::string p=path;
	std::replace( p.begin(),p.end(),'\\','/' );

	std::error_code ec;
	if( p.empty() ) return p;

	// The texture cache hands out absolute names: one inside the game directory is overlaid like its relative form.
	std::string rel=p;
	if( fs::path( p ).is_absolute() ){
		std::string cwd=fs::current_path( ec ).generic_string();
		if( cwd.size() && cwd.back()!='/' ) cwd+='/';
		if( p.size()<=cwd.size() || _strnicmp( p.c_str(),cwd.c_str(),cwd.size() ) ) return p;
		rel=p.substr( cwd.size() );
	}

	std::vector<std::string> scanned;
	if( !modOrderSet ){
		for( fs::directory_iterator it( "mods",ec ),end;!ec && it!=end;it.increment( ec ) ){
			std::string name=it->path().filename().string();
			if( it->is_directory( ec ) && name[0]!='.' ) scanned.push_back( name );
		}
		std::sort( scanned.begin(),scanned.end(),[]( const std::string &a,const std::string &b ){
			return _stricmp( a.c_str(),b.c_str() )<0;
		} );
	}
	for( const std::string &m:modOrderSet ? modOrder : scanned ){
		std::string t="mods/"+m+"/"+rel;
		if( fs::exists( t,ec ) ) return t;
	}
	const std::string &base=bbBaseDir();
	if( base.size() && !fs::exists( p,ec ) && fs::exists( base+"/"+rel,ec ) ) return base+"/"+rel;
	return p;
}
