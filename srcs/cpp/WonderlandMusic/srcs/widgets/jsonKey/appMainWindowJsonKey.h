#ifndef APPMAINWINDOWJSONKEY_H_H_HEAD__FILE__
#define APPMAINWINDOWJSONKEY_H_H_HEAD__FILE__
#include <qstring.h>

class AppMainWindowJsonKey {
private:
	QString *filePath;
	QString *x;
	QString *y;
	QString *w;
	QString *h;
	QString *s;

public:
	AppMainWindowJsonKey( );
	~AppMainWindowJsonKey( );
	const QString & getFilePath( ) const;
	const QString & getX( ) const;
	const QString & getY( ) const;
	const QString & getW( ) const;
	const QString & getH( ) const;
	const QString & getS( ) const;
};

#endif // APPMAINWINDOWJSONKEY_H_H_HEAD__FILE__
