#ifndef MUSICLISTBUTTON_H_H_HEAD__FILE__
#define MUSICLISTBUTTON_H_H_HEAD__FILE__
#include "../../optionWidgetItemButton/optionWidgetItemButton.h"

class MusicListButton : public OptionWidgetItemButton{
	Q_OBJECT;
public:
	MusicListButton( OptionWidgetItem *option_widget_item, OptionWidget *option_widget );
};

#endif // MUSICLISTBUTTON_H_H_HEAD__FILE__
