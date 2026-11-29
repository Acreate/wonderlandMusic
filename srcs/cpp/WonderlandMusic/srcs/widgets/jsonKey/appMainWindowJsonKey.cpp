#include "appMainWindowJsonKey.h"
AppMainWindowJsonKey::AppMainWindowJsonKey( ) {
	filePath = new QString( "./app/setting/json/app.main.window.json" );
	x = new QString( "pos.x" );
	y = new QString( "pos.y" );
	w = new QString( "size.width" );
	h = new QString( "size.height" );
	s = new QString( "window.scale" );
}
AppMainWindowJsonKey::~AppMainWindowJsonKey( ) {
	delete filePath;
	delete x;
	delete y;
	delete w;
	delete h;
	delete s;
}
const QString & AppMainWindowJsonKey::getFilePath( ) const {
	return *filePath;
}
const QString & AppMainWindowJsonKey::getX( ) const {
	return *x;
}
const QString & AppMainWindowJsonKey::getY( ) const {
	return *y;
}
const QString & AppMainWindowJsonKey::getW( ) const {
	return *w;
}
const QString & AppMainWindowJsonKey::getH( ) const {
	return *h;
}
const QString & AppMainWindowJsonKey::getS( ) const {
	return *s;
}
