#include "optionWidgetItemButton.h"

#include "../optionWidget.h"

#include "../optionWidgetItem/optionWidgetItem.h"
OptionWidgetItemButton::OptionWidgetItemButton( OptionWidgetItem *option_widget_item, OptionWidget *option_widget ) : QPushButton( option_widget ), optionWidgetItem( option_widget_item ) {
	OptionWidgetItemButtonTools::setOptionWidgetItemButton( option_widget_item, this );
}
