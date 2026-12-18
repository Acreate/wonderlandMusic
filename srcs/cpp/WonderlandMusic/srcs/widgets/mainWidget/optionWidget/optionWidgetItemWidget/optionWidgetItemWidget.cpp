#include "optionWidgetItemWidget.h"

#include "../optionWidget.h"

#include "../optionWidgetItem/optionWidgetItem.h"

OptionWidgetItemWidget::OptionWidgetItemWidget( OptionWidgetItem *option_widget_item, OptionWidget *option_widget ) : QWidget( option_widget ), optionWidgetItem( option_widget_item ) {
	OptionWidgetItemWidgetTools::setOptionWidgetItemWidget( option_widget_item, this );
}
