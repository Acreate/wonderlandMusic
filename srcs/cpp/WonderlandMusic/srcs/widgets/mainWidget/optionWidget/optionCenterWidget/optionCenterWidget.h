#ifndef OPTIONCENTERWIDGET_H_H_HEAD__FILE__
#define OPTIONCENTERWIDGET_H_H_HEAD__FILE__
#include <QWidget>

class OptionWidget;

class OptionCenterWidget : public QWidget {
	Q_OBJECT;

private:
	OptionWidget *optionWidget;
public:
	OptionCenterWidget(OptionWidget* option_widget);
protected:
	bool event(QEvent *event) override;
};

#endif // OPTIONCENTERWIDGET_H_H_HEAD__FILE__
