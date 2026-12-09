#include <QApplication>

#include "instance/application/application.h"

#include "windows/appMainWindow/appMainWindow.h"

int main( int argc, char *argv[ ], char *envp[ ] ) {
	Application *app = new Application( argc, argv );
	AppMainWindow *mainWindow = new AppMainWindow;

	mainWindow->show( );

	int execResult = app->exec( );

	delete mainWindow;
	delete app;

	return execResult;
}
