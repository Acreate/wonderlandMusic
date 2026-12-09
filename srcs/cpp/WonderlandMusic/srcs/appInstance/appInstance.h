#ifndef APPINSTANCE_H_H_HEAD__FILE__
#define APPINSTANCE_H_H_HEAD__FILE__

class Application;
class AppMainWindow;

class AppInstance {
protected:
	Application *application;
	AppMainWindow *appMainWindow;

public:
	AppInstance( int &argc, char **argv, int i );
	AppInstance( int &argc, char **argv );
	virtual ~AppInstance( );
	virtual int exec( );
};

#endif // APPINSTANCE_H_H_HEAD__FILE__
