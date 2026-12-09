#include "appInstance.h"

#include "../windows/appMainWindow/appMainWindow.h"

#include "application/application.h"
AppInstance::AppInstance( int &argc, char **argv, int i ) {
	application = new Application( argc, argv, i );
	appMainWindow = new AppMainWindow;
}
AppInstance::AppInstance( int &argc, char **argv ) : AppInstance( argc, argv, QCoreApplication::ApplicationFlags ) {
}
AppInstance::~AppInstance( ) {
	delete appMainWindow;
	delete application;
}
int AppInstance::exec( ) {
	appMainWindow->show( );
	int qApplicationExceResultCode = application->exec( );
	return qApplicationExceResultCode;
}
