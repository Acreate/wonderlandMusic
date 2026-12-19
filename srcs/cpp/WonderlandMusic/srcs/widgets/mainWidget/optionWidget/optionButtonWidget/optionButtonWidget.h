#ifndef OPTIONBUTTONWIDGET_H_H_HEAD__FILE__
#define OPTIONBUTTONWIDGET_H_H_HEAD__FILE__
#include <QWidget>

class OptionWidget;

class OptionButtonWidget : public QWidget {
	Q_OBJECT;

private:
	OptionWidget *optionWidget;

public:
	OptionButtonWidget( OptionWidget *option_widget );
protected:
	bool event(QEvent *event) override;
};

#endif // OPTIONBUTTONWIDGET_H_H_HEAD__FILE__
