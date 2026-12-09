#include <QApplication>

#include "appInstance/appInstance.h"

int main( int argc, char *argv[ ], char *envp[ ] ) {
	AppInstance *instance = new AppInstance( argc, argv );

	int execResult = instance->exec( );

	delete instance;
	return execResult;
}
