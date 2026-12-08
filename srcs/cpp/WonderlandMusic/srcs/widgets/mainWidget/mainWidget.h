#ifndef MAINWIDGET_H_H_HEAD__FILE__
#define MAINWIDGET_H_H_HEAD__FILE__
#include <QWidget>

class AppMainWindow;
class OptionWidget;
class PlayerWidget;

class MainWidget : public QWidget {
	Q_OBJECT;

protected:
	PlayerWidget *playerWidget;
	OptionWidget *optionWidget;
	AppMainWindow *appMainWindow;
	QLayout *mainLayout;

public:
	MainWidget( AppMainWindow *app_main_window );
	~MainWidget( ) override;
};

#endif // MAINWIDGET_H_H_HEAD__FILE__
