#include "gxfilesystem.h"
#include "../api/bbcall.h"
#include "../api/bbpath.h"

#include <algorithm>
#include <set>
#include <filesystem>
#include <string.h>

namespace fs=std::filesystem;

static std::set<gxDir*> dir_set;

gxFileSystem::gxFileSystem(){
	dir_set.clear();
}

gxFileSystem::~gxFileSystem(){
	while( dir_set.size() ) closeDir( *dir_set.begin() );
}

bool gxFileSystem::createDir( const std::string &dir ){
	std::error_code ec;
	return fs::create_directory( dir,ec );
}

bool gxFileSystem::deleteDir( const std::string &dir ){
	std::error_code ec;
	return fs::is_directory( dir,ec ) && fs::remove( dir,ec );
}

bool gxFileSystem::createFile( const std::string &file ){
	return false;
}

bool gxFileSystem::deleteFile( const std::string &file ){
	std::error_code ec;
	return fs::is_regular_file( file,ec ) && fs::remove( file,ec );
}

bool gxFileSystem::copyFile( const std::string &src,const std::string &dest ){
	std::error_code ec;
	return fs::copy_file( bbResolvePath( src ),dest,fs::copy_options::overwrite_existing,ec );
}

bool gxFileSystem::renameFile( const std::string &src,const std::string &dest ){
	std::error_code ec;
	fs::rename( src,dest,ec );
	return !ec;
}

bool gxFileSystem::setCurrentDir( const std::string &dir ){
	std::error_code ec;
	fs::current_path( dir,ec );
	return !ec;
}

std::string gxFileSystem::getCurrentDir()const{
	std::error_code ec;
	std::string t=fs::current_path( ec ).string();
	if( t.size() && t[t.size()-1]!='\\' ) t+='\\';
	return t;
}

int gxFileSystem::getFileSize( const std::string &name )const{
	std::error_code ec;
	std::string t=bbResolvePath( name );
	if( !fs::is_regular_file( t,ec ) ) return 0;
	return (int)fs::file_size( t,ec );
}

int gxFileSystem::getFileType( const std::string &name )const{
	std::error_code ec;
	fs::file_status st=fs::status( bbResolvePath( name ),ec );
	return !fs::exists( st ) ? FILE_TYPE_NONE :
	(fs::is_directory( st ) ? FILE_TYPE_DIR : FILE_TYPE_FILE);
}

// Appends the entries of dir that names does not have yet; false if dir cannot be listed.
static bool listDir( const fs::path &dir,std::vector<std::string> &names ){
	std::error_code ec;
	fs::directory_iterator it( dir,ec );
	if( ec ) return false;
	for( ;it!=fs::directory_iterator();it.increment( ec ) ){
		std::string t;
		try{ t=it->path().filename().string(); }catch( ... ){ continue; }	//a name the ANSI code page cannot spell
		auto same=[&t]( const std::string &n ){ return !_stricmp( n.c_str(),t.c_str() ); };
		if( std::none_of( names.begin(),names.end(),same ) ) names.push_back( t );
	}
	return true;
}

// The mod overlay for listings: a game directory lists its own entries followed by those that only a
// mods/<mod>/<name> adds, so a mod can add files to a scanned folder (user tracks, maps).
// ponytail: only for a relative name; give absolute names inside the game directory the same treatment
// (bbResolvePath shows how) when something lists one.
gxDir *gxFileSystem::openDir( const std::string &name,int flags ){
	std::vector<std::string> names{ ".",".." };
	bool found=listDir( name,names );
	std::error_code ec;
	if( name.size() && fs::path( name ).is_relative() ){
		for( fs::directory_iterator it( "mods",ec ),end;!ec && it!=end;it.increment( ec ) ){
			if( listDir( it->path()/name,names ) ) found=true;
		}
		if( bbBaseDir().size() && listDir( fs::path( bbBaseDir() )/name,names ) ) found=true;
	}
	if( !found ) return 0;
	gxDir *d=new gxDir( names );
	dir_set.insert( d );
	return d;
}

gxDir *gxFileSystem::verifyDir( gxDir *d ){
	return dir_set.count(d) ? d : 0;
}

void gxFileSystem::closeDir( gxDir *d ){
	if( !dir_set.erase( d ) ) return;
	bbapi::forget( d );
	delete d;
}
