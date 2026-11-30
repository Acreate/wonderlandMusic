#include "pathTools.h"

#include <QDir>
bool pathTools::createPathDir( const QString &create_dir_path ) {
	QFileInfo pathInfo( create_dir_path );
	if( pathInfo.exists( ) ) {
		if( pathInfo.isDir( ) )
			return true;
		auto absoluteDir = pathInfo.absoluteDir( );
		if( absoluteDir.removeRecursively( ) == false )
			return false;
		return absoluteDir.mkpath( create_dir_path );
	}
	auto absoluteDir = pathInfo.absoluteDir( );
	return absoluteDir.mkpath( create_dir_path );
}
bool pathTools::createPathFile( const QString &create_file_path ) {
	QFileInfo pathInfo( create_file_path );
	if( pathInfo.exists( ) ) {
		if( pathInfo.isFile( ) )
			return true;
		if( removePathDir( create_file_path ) == false )
			return false;
	} else {
		auto dir = pathInfo.dir( );
		if( createPathDir( dir.absolutePath( ) ) == false )
			return false;
	}

	QFile file( create_file_path );
	if( file.open( QIODeviceBase::WriteOnly ) == false )
		return false;
	return true;
}
bool pathTools::removePathDir( const QString &remove_dir_path ) {
	QFileInfo pathInfo( remove_dir_path );
	if( pathInfo.exists( ) == false )
		return true;
	if( pathInfo.isFile( ) )
		return false;
	auto absoluteDir = pathInfo.absoluteDir( );
	return absoluteDir.removeRecursively( );
}
bool pathTools::removePathFile( const QString &remove_file_path ) {
	QFileInfo pathInfo( remove_file_path );
	if( pathInfo.exists( ) == false )
		return true;
	if( pathInfo.isDir( ) )
		return false;
	QDir removeFileDirObj;
	return removeFileDirObj.remove( remove_file_path );
}
