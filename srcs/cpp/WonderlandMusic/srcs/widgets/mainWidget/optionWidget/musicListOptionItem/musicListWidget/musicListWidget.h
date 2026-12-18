#ifndef MUSICLISTWIDGET_H_H_HEAD__FILE__
#define MUSICLISTWIDGET_H_H_HEAD__FILE__
#include "../../optionWidgetItemWidget/optionWidgetItemWidget.h"

class MusicListWidget : public OptionWidgetItemWidget {
	Q_OBJECT;

public:
	MusicListWidget( OptionWidgetItem *option_widget_item, OptionWidget *option_widget );
};

#endif // MUSICLISTWIDGET_H_H_HEAD__FILE__
