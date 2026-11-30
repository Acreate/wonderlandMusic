#ifndef APPMAINWINDOW_H_H_HEAD__FILE__
#define APPMAINWINDOW_H_H_HEAD__FILE__
#include <QMainWindow>

class MainWindoInfo;
class AppMainWindowJsonKey;
class MainWidget;

class AppMainWindow : public QMainWindow {
	Q_OBJECT;

private:
	MainWidget *mainWidget;
	AppMainWindowJsonKey *jsonKey;
	MainWindoInfo *mainWindoInfo;

public:
	AppMainWindow( );
	~AppMainWindow( ) override;

protected:
	bool event( QEvent *event ) override;
};

#endif // APPMAINWINDOW_H_H_HEAD__FILE__
