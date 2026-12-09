#include "appMainWindow.h"

#include "../../widgets/mainWidget/mainWidget.h"
#include <QJsonObject>
#include <qcoreevent.h>

#include "../../tools/pathTools.h"

class MainWindoInfo {
	AppMainWindow *appMainWindow;
	int x;
	int y;
	int w;
	int h;
	int s;

public:
	MainWindoInfo( AppMainWindow *app_main_window, int x, int y, int w, int h, int s )
		: appMainWindow( app_main_window ),
		x( x ),
		y( y ),
		w( w ),
		h( h ),
		s( s ) {
	}
	MainWindoInfo( AppMainWindow *app_main_window, const MainWindoInfo &other )
		: appMainWindow { app_main_window },
		x { other.x },
		y { other.y },
		w { other.w },
		h { other.h },
		s { other.s } {
	}
	MainWindoInfo( const MainWindoInfo &other ) = delete;
	MainWindoInfo & operator=( const MainWindoInfo &other ) = delete;
	virtual void setMainWindoInfo( AppMainWindow *app_main_window, int x, int y, int w, int h, int s ) {
		this->x = x;
		this->y = y;
		this->w = w;
		this->h = h;
		this->s = s;
	}
	virtual void setMainWindoInfo( AppMainWindow *app_main_window, const MainWindoInfo &main_windo_info ) {
		this->x = main_windo_info.x;
		this->y = main_windo_info.y;
		this->w = main_windo_info.w;
		this->h = main_windo_info.h;
		this->s = main_windo_info.s;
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
	virtual void setX( int x ) {
		this->x = x;
	}

	virtual void setY( int y ) {
		this->y = y;
	}

	virtual void setW( int w ) {
		this->w = w;
	}

	virtual void setH( int h ) {
		this->h = h;
	}

	virtual void setS( int s ) {
		this->s = s;
	}

	virtual ~MainWindoInfo( ) {
	}
	virtual bool syncAppMainWindow( ) const {
		if( appMainWindow == nullptr )
			return false;
		if( s == 0 )
			return false;
		if( w < 0 || h < 0 )
			return false;
		appMainWindow->setGeometry( x, y, w, h );
		if( s == 1 )
			appMainWindow->showNormal( );
		else
			appMainWindow->showMaximized( );
		return true;
	}
	virtual bool appMainWindowSync( ) {
		if( appMainWindow == nullptr )
			return false;
		if( appMainWindow->isMaximized( ) )
			s = 2;
		else
			s = 1;
		auto geometry = appMainWindow->geometry( );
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
	MainWindoInfo *mainWindoInfo;
	AppMainWindow *appMainWindow;

	AppMainWindowJsonKey( );

public:
	AppMainWindowJsonKey( AppMainWindow *app_main_window, const MainWindoInfo &main_windo_info );
	AppMainWindowJsonKey( AppMainWindow *app_main_window, int x, int y, int w, int h, int s );
	AppMainWindowJsonKey( AppMainWindow *app_main_window );
	virtual ~AppMainWindowJsonKey( );
	virtual const MainWindoInfo * setX( int x );
	virtual const MainWindoInfo * setY( int y );
	virtual const MainWindoInfo * setW( int w );
	virtual const MainWindoInfo * setH( int h );
	virtual const MainWindoInfo * setS( int s );
	virtual const MainWindoInfo * setMainWindoInfo( const MainWindoInfo &main_windo_info );
	virtual const MainWindoInfo * setMainWindoInfo( int x, int y, int w, int h, int s );
	virtual const MainWindoInfo * getMainWindoInfo( ) const;
	virtual bool getX( int &result_var ) const;
	virtual bool getY( int &result_var ) const;
	virtual bool getW( int &result_var ) const;
	virtual bool getH( int &result_var ) const;
	virtual bool getS( int &result_var ) const;
	virtual const AppMainWindow * getAppMainWindow( ) const;
	virtual bool appMainWindowSync( );
	virtual bool jsonObjectSyncDisk( );
	virtual bool diskSyncJsonObject( ) const;
};

const AppMainWindow * AppMainWindowJsonKey::getAppMainWindow( ) const {
	return appMainWindow;
}
bool AppMainWindowJsonKey::appMainWindowSync( ) {
	if( appMainWindow == nullptr )
		return false;
	if( mainWindoInfo->appMainWindowSync( ) == false )
		return false;
	json.insert( xKey, mainWindoInfo->getX( ) );
	json.insert( yKey, mainWindoInfo->getY( ) );
	json.insert( wKey, mainWindoInfo->getW( ) );
	json.insert( hKey, mainWindoInfo->getH( ) );
	json.insert( sKey, mainWindoInfo->getS( ) );
	return true;
}
const MainWindoInfo * AppMainWindowJsonKey::setMainWindoInfo( const MainWindoInfo &main_windo_info ) {
	json.insert( xKey, main_windo_info.getX( ) );
	json.insert( yKey, main_windo_info.getY( ) );
	json.insert( wKey, main_windo_info.getW( ) );
	json.insert( hKey, main_windo_info.getH( ) );
	json.insert( sKey, main_windo_info.getS( ) );
	mainWindoInfo->setMainWindoInfo( appMainWindow, main_windo_info );
	return mainWindoInfo;
}
const MainWindoInfo * AppMainWindowJsonKey::setMainWindoInfo( int x, int y, int w, int h, int s ) {
	mainWindoInfo->setMainWindoInfo( appMainWindow, x, y, w, h, s );
	return mainWindoInfo;
}
const MainWindoInfo * AppMainWindowJsonKey::getMainWindoInfo( ) const {
	if( appMainWindow != nullptr && mainWindoInfo != nullptr ) {
		qsizetype count = json.size( );
		if( count > 4 ) {
			count = 0;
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
						return nullptr;
					count += 1;
				} else if( key == yKey ) {
					y = begin->toInt( 0 );
					if( y == 0 )
						return nullptr;
					count += 1;
				} else if( key == wKey ) {
					w = begin->toInt( 0 );
					if( w == 0 )
						return nullptr;
					count += 1;
				} else if( key == hKey ) {
					h = begin->toInt( 0 );
					if( h == 0 )
						return nullptr;
					count += 1;
				} else if( key == sKey ) {
					s = begin->toInt( 0 );
					if( s == 0 )
						return nullptr;
					count += 1;
				}
			}
			if( count != 5 )
				return nullptr;
			mainWindoInfo->setMainWindoInfo( appMainWindow, x, y, w, h, s );
			return mainWindoInfo;
		}
	}
	return nullptr;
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
const MainWindoInfo * AppMainWindowJsonKey::setX( int x ) {
	json.insert( xKey, x );
	mainWindoInfo->setX( x );
	return mainWindoInfo;
}
const MainWindoInfo * AppMainWindowJsonKey::setY( int y ) {
	json.insert( yKey, y );
	mainWindoInfo->setY( y );
	return mainWindoInfo;
}
const MainWindoInfo * AppMainWindowJsonKey::setW( int w ) {
	json.insert( wKey, w );
	mainWindoInfo->setW( w );
	return mainWindoInfo;
}
const MainWindoInfo * AppMainWindowJsonKey::setH( int h ) {
	json.insert( hKey, h );
	mainWindoInfo->setH( h );
	return mainWindoInfo;
}
const MainWindoInfo * AppMainWindowJsonKey::setS( int s ) {
	json.insert( sKey, s );
	mainWindoInfo->setS( s );
	return mainWindoInfo;
}
AppMainWindowJsonKey::AppMainWindowJsonKey( AppMainWindow *app_main_window, const MainWindoInfo &main_windo_info ) : AppMainWindowJsonKey( ) {
	appMainWindow = app_main_window;
	mainWindoInfo = new MainWindoInfo( app_main_window, main_windo_info );
}
AppMainWindowJsonKey::AppMainWindowJsonKey( AppMainWindow *app_main_window, int x, int y, int w, int h, int s ) : AppMainWindowJsonKey( ) {
	appMainWindow = app_main_window;
	mainWindoInfo = new MainWindoInfo( appMainWindow, x, y, w, h, s );
}
AppMainWindowJsonKey::AppMainWindowJsonKey( AppMainWindow *app_main_window ) : AppMainWindowJsonKey( ) {
	appMainWindow = app_main_window;
	mainWindoInfo = new MainWindoInfo( appMainWindow, 0, 0, 0, 0, 0 );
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
	delete mainWindoInfo;
}

AppMainWindow::AppMainWindow( ) {
	jsonKey = new AppMainWindowJsonKey( this );

	auto mainWindoInfo = jsonKey->jsonObjectSyncDisk( ) == false ? nullptr : jsonKey->getMainWindoInfo( );
	if( mainWindoInfo != nullptr )
		mainWindoInfo->syncAppMainWindow( );
	auto centralWidget = takeCentralWidget( );
	if( centralWidget )
		delete centralWidget;
	mainWidget = new MainWidget( this );
}
AppMainWindow::~AppMainWindow( ) {
	takeCentralWidget( );
	delete mainWidget;
	delete jsonKey;
}

bool AppMainWindow::event( QEvent *event ) {
	auto eventType = event->type( );
	switch( eventType ) {
		case QEvent::Hide :
			jsonKey->appMainWindowSync( );
			jsonKey->diskSyncJsonObject( );
			break;
	}

	bool eventResult = QMainWindow::event( event );
	return eventResult;
}
