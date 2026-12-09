#include <QApplication>

#include "windows/appMainWindow/appMainWindow.h"

int main( int argc, char *argv[ ], char *envp[ ] ) {
	QApplication *app = new QApplication( argc, argv );
	AppMainWindow *mainWindow = new AppMainWindow;

	mainWindow->show( );

	int execResult = app->exec( );

	delete mainWindow;
	delete app;

	return execResult;
}
