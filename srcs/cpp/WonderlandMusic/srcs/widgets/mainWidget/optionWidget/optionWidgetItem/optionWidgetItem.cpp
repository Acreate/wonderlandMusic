#include "optionWidgetItem.h"

#include "../optionWidget.h"

#include "../optionWidgetItemButton/optionWidgetItemButton.h"

#include "../optionWidgetItemWidget/optionWidgetItemWidget.h"
bool OptionWidgetItem::setOptionWidgetItemWidget( OptionWidgetItemWidget *option_widget_item_widget ) {
	auto old = optionWidgetItemWidget;
	optionWidgetItemWidget = option_widget_item_widget;
	if( old )
		delete old;
	return optionWidgetItemWidget;
}
bool OptionWidgetItem::setOptionWidgetItemButton( OptionWidgetItemButton *option_widget_item_button ) {
	if( option_widget_item_button == nullptr )
		return false;
	auto old = optionWidgetItemButton;
	optionWidgetItemButton = option_widget_item_button;
	if( old )
		delete old;
	return optionWidgetItemButton;
}
OptionWidget * OptionWidgetItem::getOptionWidget( ) const {
	return optionWidget;
}
OptionWidgetItemWidget * OptionWidgetItem::getOptionWidgetItemWidget( ) const {
	return optionWidgetItemWidget;
}
OptionWidgetItemButton * OptionWidgetItem::getOptionWidgetItemButton( ) const {
	return optionWidgetItemButton;
}
OptionWidgetItem::OptionWidgetItem( OptionWidget *parent ) : QObject( parent ), optionWidget( parent ) {
	optionWidgetItemWidget = nullptr;
	optionWidgetItemButton = nullptr;
	optionWidget->appendItem( this );
}
bool OptionWidgetItemWidgetTools::setOptionWidgetItemWidget( OptionWidgetItem *option_widget_item, OptionWidgetItemWidget *option_widget_item_widget ) {
	return option_widget_item->setOptionWidgetItemWidget( option_widget_item_widget );
}
bool OptionWidgetItemButtonTools::setOptionWidgetItemButton( OptionWidgetItem *option_widget_item, OptionWidgetItemButton *option_widget_item_button ) {
	return option_widget_item->setOptionWidgetItemButton( option_widget_item_button );
}
bool OptionWidgetTools::showItem( OptionWidgetItem *show_option_widget_item ) {
	return show_option_widget_item->showItem( );
}
bool OptionWidgetTools::hideItem( OptionWidgetItem *hide_option_widget_item ) {
	return hide_option_widget_item->hideItem( );
}
OptionWidgetItemWidget * OptionWidgetTools::getOptionWidgetItemWidget( OptionWidgetItem *option_widget_item ) {
	return option_widget_item->getOptionWidgetItemWidget( );
}
OptionWidgetItemButton * OptionWidgetTools::getOptionWidgetItemButton( OptionWidgetItem *option_widget_item ) {
	return option_widget_item->getOptionWidgetItemButton( );
}
