#ifndef APPMAINWINDOW_H_H_HEAD__FILE__
#define APPMAINWINDOW_H_H_HEAD__FILE__
#include <QMainWindow>

class AppMainWindowJsonKey;
class MainWidget;

class AppMainWindow : public QMainWindow {
	Q_OBJECT;

private:
	MainWidget *mainWidget;
	AppMainWindowJsonKey *jsonKey;

private:
	void loadWindowInfo( );
	void saveWindowInfo( );

public:
	AppMainWindow( );
	~AppMainWindow( ) override;
};

#endif // APPMAINWINDOW_H_H_HEAD__FILE__
