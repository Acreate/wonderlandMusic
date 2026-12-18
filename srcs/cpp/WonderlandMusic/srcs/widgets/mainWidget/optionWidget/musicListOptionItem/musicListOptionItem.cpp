#include "musicListOptionItem.h"

#include "musicListButton/musicListButton.h"

#include "musicListWidget/musicListWidget.h"
MusicListOptionItem::MusicListOptionItem( OptionWidget *parent ) : OptionWidgetItem( parent ) {
	auto listWidget = new MusicListWidget( this, parent );
	auto listBtn = new MusicListButton( this, parent );
}
bool MusicListOptionItem::setOptionWidgetItemWidget( OptionWidgetItemWidget *option_widget_item_widget ) {
	return OptionWidgetItem::setOptionWidgetItemWidget( option_widget_item_widget );
}
bool MusicListOptionItem::setOptionWidgetItemButton( OptionWidgetItemButton *option_widget_item_button ) {
	return OptionWidgetItem::setOptionWidgetItemButton( option_widget_item_button );
}
bool MusicListOptionItem::showItem( ) {
	return false;
}
bool MusicListOptionItem::hideItem( ) {
	return false;
}
