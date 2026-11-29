#ifndef FILETOOL_H_H_HEAD__FILE__
#define FILETOOL_H_H_HEAD__FILE__

class QString;
class QFile;

class FileTool {
	QString *openFilePath;
	QFile *file;
	bool isFile;

public:
	FileTool( const FileTool &other ) = delete;
	FileTool & operator=( const FileTool &other ) = delete;
	FileTool( const QString &file_path );
	virtual ~FileTool( );
	virtual QFile * getFileObject( );
	virtual QFile * createFileObject( );
};

#endif // FILETOOL_H_H_HEAD__FILE__
