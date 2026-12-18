#ifndef MUSICLISTOPTIONITEM_H_H_HEAD__FILE__
#define MUSICLISTOPTIONITEM_H_H_HEAD__FILE__
#include "../optionWidgetItem/optionWidgetItem.h"

class MusicListOptionItem : public OptionWidgetItem {
	Q_OBJECT;
public:
	explicit MusicListOptionItem( OptionWidget *parent );

protected:
	bool setOptionWidgetItemWidget( OptionWidgetItemWidget *option_widget_item_widget ) override;
	bool setOptionWidgetItemButton( OptionWidgetItemButton *option_widget_item_button ) override;
	bool showItem( ) override;
	bool hideItem( ) override;
};

#endif // MUSICLISTOPTIONITEM_H_H_HEAD__FILE__
