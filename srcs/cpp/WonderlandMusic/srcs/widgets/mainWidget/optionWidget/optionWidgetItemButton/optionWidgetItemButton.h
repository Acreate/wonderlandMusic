#ifndef OPTIONWIDGETITEMBUTTON_H_H_HEAD__FILE__
#define OPTIONWIDGETITEMBUTTON_H_H_HEAD__FILE__
#include <QPushButton>

class OptionWidget;
class OptionWidgetItem;

class OptionWidgetItemButton : public QPushButton {
	Q_OBJECT;

protected:
	OptionWidgetItem *optionWidgetItem;

public:
	OptionWidgetItemButton( OptionWidgetItem *option_widget_item, OptionWidget *option_widget );
};

#endif // OPTIONWIDGETITEMBUTTON_H_H_HEAD__FILE__
