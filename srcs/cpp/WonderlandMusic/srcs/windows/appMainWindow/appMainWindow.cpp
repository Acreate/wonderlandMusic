#include "appMainWindow.h"

#include "../../widgets/jsonKey/appMainWindowJsonKey.h"
#include "../../widgets/mainWidget/mainWidget.h"
void AppMainWindow::loadWindowInfo( ) {
	
}
void AppMainWindow::saveWindowInfo( ) {
}
AppMainWindow::AppMainWindow( ) {
	mainWidget = new MainWidget;
	jsonKey = new AppMainWindowJsonKey;
	mainWidget->setParent( this );
	setCentralWidget( mainWidget );
	loadWindowInfo( );
}
AppMainWindow::~AppMainWindow( ) {
	saveWindowInfo( );
	delete jsonKey;
}
