#ifndef OPTIONWIDGET_H_H_HEAD__FILE__
#define OPTIONWIDGET_H_H_HEAD__FILE__
#include <QWidget>

class MainWidget;

class OptionWidget : public QWidget {
	Q_OBJECT;

protected:
	MainWidget *mainWidget;

public:
	OptionWidget( MainWidget *main_widget );
};

#endif // OPTIONWIDGET_H_H_HEAD__FILE__
