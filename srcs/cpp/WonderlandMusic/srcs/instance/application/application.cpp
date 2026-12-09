#include "application.h"
Application::Application( int &argc, char **argv, int i ) : QApplication( argc, argv, i ) {
}
Application::Application( int &argc, char **argv ) : Application( argc, argv, ApplicationFlags ) {
}
Application::~Application( ) {
}
