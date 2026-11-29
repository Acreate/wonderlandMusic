#include "fileTool.h"

#include <qstring.h>
#include <QFile>
#include <QDir>
#include <qfileinfo.h>
FileTool::FileTool( const QString &file_path ) {
	QFileInfo fileInfo( file_path );

	isFile = fileInfo.exists( ) && fileInfo.isFile( );
	auto absoluteFilePath = fileInfo.absoluteFilePath( );
	openFilePath = new QString( absoluteFilePath );
	if( fileInfo.exists( ) && fileInfo.isFile( ) )
		file = new QFile( *openFilePath );
	else
		file = nullptr;
}
FileTool::~FileTool( ) {
	delete openFilePath;
	if( isFile == false )
		return;
	delete file;
}
QFile * FileTool::getFileObject( ) {
	return file;
}
QFile * FileTool::createFileObject( ) {
	if( isFile )
		return file;

	QFileInfo fileInfo( *openFilePath );
	auto dir = fileInfo.dir( );
	auto dirAbsolutePath = dir.absolutePath( );
	bool resultBool = dir.mkpath( dirAbsolutePath );
	if( resultBool == false )
		return nullptr;
	QFile createFile = QFile( *openFilePath );
	resultBool = createFile.open( QIODeviceBase::WriteOnly );
	if( resultBool == false )
		return nullptr;
	createFile.close( );
	isFile = true;
	file = new QFile( *openFilePath );
	return file;
}
