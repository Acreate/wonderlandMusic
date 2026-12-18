#ifndef OPTIONWIDGETITEMWIDGET_H_H_HEAD__FILE__
#define OPTIONWIDGETITEMWIDGET_H_H_HEAD__FILE__
#include <QWidget>

class OptionWidget;
class OptionWidgetItem;

class OptionWidgetItemWidget : public QWidget {
	Q_OBJECT;

protected:
	OptionWidgetItem *optionWidgetItem;

public:
	OptionWidgetItemWidget( OptionWidgetItem *option_widget_item, OptionWidget *option_widget );
};

#endif // OPTIONWIDGETITEMWIDGET_H_H_HEAD__FILE__
