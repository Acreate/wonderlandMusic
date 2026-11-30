#include "pathTools.h"

#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>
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
		if( pathTools::removePathDir( create_file_path ) == false )
			return false;
	} else {
		auto dir = pathInfo.dir( );
		if( pathTools::createPathDir( dir.absolutePath( ) ) == false )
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
bool pathTools::readContents( QByteArray &result_read, const QString &read_file_path ) {
	QFileInfo fileInfo( read_file_path );
	if( fileInfo.exists( ) == false )
		return false;
	QFile file( read_file_path );
	if( file.open( QIODeviceBase::ReadOnly ) == false )
		return false;
	result_read.clear( );
	result_read = file.readAll( );
	return result_read.size( );
}
bool pathTools::writeContents( const QByteArray &write, const QString &write_file_path ) {
	if( pathTools::createPathFile( write_file_path ) == false )
		return false;
	QFile file( write_file_path );
	if( file.open( QIODeviceBase::ReadWrite ) == false )
		return false;
	return file.write( write ) == write.size( );
}
bool pathTools::readContents( QJsonObject &result_read, const QString &read_file_path ) {
	QByteArray readFileBin;
	if( pathTools::readContents( readFileBin, read_file_path ) == false )
		return false;
	QJsonParseError err;
	QJsonDocument doc = QJsonDocument::fromJson( readFileBin, &err );
	if( err.error != QJsonParseError::NoError )
		return false;
	result_read = doc.object( );
	return true;
}
bool pathTools::writeContents( const QJsonObject &write, const QString &write_file_path ) {
	if( pathTools::createPathFile( write_file_path ) == false )
		return false;
	QJsonDocument doc( write );
	auto array = doc.toJson( );
	return pathTools::writeContents( array, write_file_path );
}
bool pathTools::readContents( QString &result_read, const QString &read_file_path ) {
	QByteArray readFileBin;
	if( pathTools::readContents( readFileBin, read_file_path ) == false )
		return false;
	result_read = QString::fromUtf8( readFileBin );
	return true;
}
bool pathTools::writeContents( const QString &write, const QString &write_file_path ) {
	return pathTools::writeContents( write.toUtf8( ), write_file_path );
}
bool pathTools::readContents( QJsonDocument &result_read, const QString &read_file_path ) {
	QByteArray readFileBin;
	if( pathTools::readContents( readFileBin, read_file_path ) == false )
		return false;
	QJsonParseError err;
	result_read = QJsonDocument::fromJson( readFileBin, &err );
	if( err.error != QJsonParseError::NoError )
		return false;
	return true;
}
bool pathTools::writeContents( const QJsonDocument &write, const QString &write_file_path ) {
	if( pathTools::createPathFile( write_file_path ) == false )
		return false;
	auto array = write.toJson( );
	return pathTools::writeContents( array, write_file_path );
}
