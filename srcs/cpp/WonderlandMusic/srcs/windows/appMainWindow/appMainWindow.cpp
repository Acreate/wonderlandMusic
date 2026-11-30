#include "appMainWindow.h"

#include "../../widgets/mainWidget/mainWidget.h"
#include <QJsonObject>
#include <qcoreevent.h>

#include "../../tools/pathTools.h"

class MainWindoInfo {
	int x;
	int y;
	int w;
	int h;
	int s;

public:
	MainWindoInfo( int x, int y, int w, int h, int s )
		: x( x ),
		y( y ),
		w( w ),
		h( h ),
		s( s ) {
	}
	virtual int getX( ) const {
		return x;
	}
	virtual int getY( ) const {
		return y;
	}
	virtual int getW( ) const {
		return w;
	}
	virtual int getH( ) const {
		return h;
	}
	virtual int getS( ) const {
		return s;
	}
	virtual ~MainWindoInfo( ) {
	}
	virtual bool syncAppMainWindow( AppMainWindow *sync_app_main_window ) {
		if( s == 0 )
			return false;
		sync_app_main_window->setGeometry( x, y, w, h );
		if( s == 1 )
			sync_app_main_window->showNormal( );
		else
			sync_app_main_window->showMaximized( );
		return true;
	}
	virtual bool appMainWindowSync( AppMainWindow *sync_app_main_window ) {
		if( sync_app_main_window->isMaximized( ) )
			s = 2;
		else
			s = 1;
		auto geometry = sync_app_main_window->geometry( );
		x = geometry.x( );
		y = geometry.y( );
		w = geometry.width( );
		h = geometry.height( );
		return true;
	}
};

class AppMainWindowJsonKey {
	QJsonObject json;
	QString jsonFilePath;
	QString xKey;
	QString yKey;
	QString wKey;
	QString hKey;
	QString sKey;

public:
	virtual bool jsonObjectSyncDisk( );
	virtual bool diskSyncJsonObject( ) const;
	AppMainWindowJsonKey( );
	virtual ~AppMainWindowJsonKey( );
	virtual void setX( int x );
	virtual void setY( int y );
	virtual void setW( int w );
	virtual void setH( int h );
	virtual void setS( int s );
	virtual void setMainWindoInfo( MainWindoInfo &main_windo_info );
	virtual bool getX( int &result_var ) const;
	virtual bool getY( int &result_var ) const;
	virtual bool getW( int &result_var ) const;
	virtual bool getH( int &result_var ) const;
	virtual bool getS( int &result_var ) const;
	virtual bool getMainWindoInfo( MainWindoInfo &result_var ) const;
};

void AppMainWindowJsonKey::setMainWindoInfo( MainWindoInfo &main_windo_info ) {
	json.insert( xKey, main_windo_info.getX( ) );
	json.insert( yKey, main_windo_info.getY( ) );
	json.insert( wKey, main_windo_info.getW( ) );
	json.insert( hKey, main_windo_info.getH( ) );
	json.insert( sKey, main_windo_info.getS( ) );
}
bool AppMainWindowJsonKey::getMainWindoInfo( MainWindoInfo &result_var ) const {
	if( json.size( ) > 4 ) {
		int x;
		int y;
		int w;
		int h;
		int s;
		auto begin = json.begin( );
		auto end = json.end( );
		QString key;
		for( ; begin != end; ++begin ) {
			key = begin.key( );
			if( key == xKey ) {
				x = begin->toInt( 0 );
				if( x == 0 )
					return false;
			} else if( key == yKey ) {
				y = begin->toInt( 0 );
				if( y == 0 )
					return false;
			} else if( key == wKey ) {
				w = begin->toInt( 0 );
				if( w == 0 )
					return false;
			} else if( key == hKey ) {
				h = begin->toInt( 0 );
				if( h == 0 )
					return false;
			} else if( key == sKey ) {
				s = begin->toInt( 0 );
				if( s == 0 )
					return false;
			}
		}
		result_var = MainWindoInfo( x, y, w, h, s );
		return true;
	}
	return false;
}
bool AppMainWindowJsonKey::getX( int &result_var ) const {
	auto iterator = json.find( xKey );
	if( json.end( ) == iterator )
		return false;
	result_var = iterator->toInt( 0 );
	if( result_var == 0 )
		return false;
	return true;
}
bool AppMainWindowJsonKey::getY( int &result_var ) const {
	auto iterator = json.find( yKey );
	if( json.end( ) == iterator )
		return false;
	result_var = iterator->toInt( 0 );
	if( result_var == 0 )
		return false;
	return true;
}
bool AppMainWindowJsonKey::getW( int &result_var ) const {
	auto iterator = json.find( wKey );
	if( json.end( ) == iterator )
		return false;
	result_var = iterator->toInt( 0 );
	if( result_var == 0 )
		return false;
	return true;
}
bool AppMainWindowJsonKey::getH( int &result_var ) const {
	auto iterator = json.find( hKey );
	if( json.end( ) == iterator )
		return false;
	result_var = iterator->toInt( 0 );
	if( result_var == 0 )
		return false;
	return true;
}
bool AppMainWindowJsonKey::getS( int &result_var ) const {
	auto iterator = json.find( sKey );
	if( json.end( ) == iterator )
		return false;
	result_var = iterator->toInt( 0 );
	if( result_var == 0 )
		return false;
	return true;
}
void AppMainWindowJsonKey::setX( int x ) {
	json.insert( xKey, x );
}
void AppMainWindowJsonKey::setY( int y ) {
	json.insert( yKey, y );
}
void AppMainWindowJsonKey::setW( int w ) {
	json.insert( wKey, w );
}
void AppMainWindowJsonKey::setH( int h ) {
	json.insert( hKey, h );
}
void AppMainWindowJsonKey::setS( int s ) {
	json.insert( sKey, s );
}
AppMainWindowJsonKey::AppMainWindowJsonKey( ) {
	jsonFilePath = "./app/json/main.window.json";
	xKey = "main.window.x";
	yKey = "main.window.y";
	wKey = "main.window.w";
	hKey = "main.window.h";
	sKey = "main.window.s";
}
bool AppMainWindowJsonKey::jsonObjectSyncDisk( ) {
	return pathTools::readContents( json, jsonFilePath );
}

bool AppMainWindowJsonKey::diskSyncJsonObject( ) const {
	return pathTools::writeContents( json, jsonFilePath );
}
AppMainWindowJsonKey::~AppMainWindowJsonKey( ) {
}

AppMainWindow::AppMainWindow( ) {
	mainWidget = new MainWidget;
	jsonKey = new AppMainWindowJsonKey;
	mainWindoInfo = new MainWindoInfo( 0, 0, 0, 0, 0 );
	mainWidget->setParent( this );
	setCentralWidget( mainWidget );
	if( jsonKey->jsonObjectSyncDisk( ) == false || jsonKey->getMainWindoInfo( *mainWindoInfo ) == false || mainWindoInfo->syncAppMainWindow( this ) == false ) {
	}
}
AppMainWindow::~AppMainWindow( ) {
	delete jsonKey;
	delete mainWindoInfo;
}

bool AppMainWindow::event( QEvent *event ) {
	auto eventType = event->type( );
	switch( eventType ) {
		case QEvent::Hide :
			mainWindoInfo->appMainWindowSync( this );
			jsonKey->setMainWindoInfo( *mainWindoInfo );
			jsonKey->diskSyncJsonObject( );
			break;
	}

	bool eventResult = QMainWindow::event( event );
	return eventResult;
}
