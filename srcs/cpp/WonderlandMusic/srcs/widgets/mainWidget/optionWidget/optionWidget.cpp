#include "optionWidget.h"

#include <qcoreevent.h>
#include <QPainter>
#include <QResizeEvent>

#include "../mainWidget.h"

#include "musicListOptionItem/musicListOptionItem.h"

#include "optionButtonWidget/optionButtonWidget.h"

#include "optionCenterWidget/optionCenterWidget.h"

#include "optionWidgetItem/optionWidgetItem.h"
bool OptionWidget::findItem( OptionWidgetItemPtrListSize &result_index, OptionWidgetItem *request_option_widget_item ) {
	if( request_option_widget_item == nullptr )
		return false;
	auto count = optionWidgetItemList.size( );
	if( count != 0 ) {
		auto data = optionWidgetItemList.data( );
		result_index = 0;
		for( ; result_index < count; result_index += 1 )
			if( data[ result_index ] == request_option_widget_item )
				return true;
	}
	return false;
}
OptionWidget::OptionWidget( MainWidget *main_widget ) : QWidget( main_widget ),
	mainWidget( main_widget ), currentOptionWidgetItem( nullptr ) {
	optionCenterWidget = new OptionCenterWidget( this );
	optionButtonWidget = new OptionButtonWidget( this );

	auto musicListOptionItem = new MusicListOptionItem( this );
	requestShow( musicListOptionItem );
}
bool OptionWidget::requestShow( OptionWidgetItem *request_option_widget_item ) {
	OptionWidgetItemPtrListSize index;
	if( OptionWidget::findItem( index, request_option_widget_item ) == false )
		return false;
	if( OptionWidgetTools::showItem( request_option_widget_item ) == false )
		return false;
	auto old = currentOptionWidgetItem;
	currentOptionWidgetItem = request_option_widget_item;
	OptionWidgetTools::hideItem( old );
	return true;
}
bool OptionWidget::requestHide( OptionWidgetItem *request_option_widget_item ) {
	if( OptionWidget::takeItem( request_option_widget_item ) == false )
		return false;
	if( OptionWidgetTools::hideItem( request_option_widget_item ) == false )
		return false;
	return true;
}
bool OptionWidget::appendItem( OptionWidgetItem *option_widget_item ) {
	if( option_widget_item == nullptr )
		return false;
	auto count = optionWidgetItemList.size( );
	if( count != 0 ) {
		auto data = optionWidgetItemList.data( );
		decltype(count) index = 0;
		for( ; index < count; index += 1 )
			if( data[ index ] == option_widget_item )
				return true; // 已经存在
	}

	auto optionWidgetItemWidget = OptionWidgetTools::getOptionWidgetItemWidget( option_widget_item );
	if( optionWidgetItemWidget == nullptr )
		return false;
	auto optionWidgetItemButton = OptionWidgetTools::getOptionWidgetItemButton( option_widget_item );
	if( optionWidgetItemButton == nullptr )
		return false;

	auto f1 = OptionCenterWidgetTools::appendOptionWidgetItemWidget( optionCenterWidget, optionWidgetItemWidget );

	auto f2 = OptionButtonWidgetTools::appendButtonWidget( optionButtonWidget, optionWidgetItemButton );
	if( f1 == false || f2 == false ) {
		OptionCenterWidgetTools::takeOptionWidgetItemWidget( optionCenterWidget, optionWidgetItemWidget );
		OptionButtonWidgetTools::takeButtonWidget( optionButtonWidget, optionWidgetItemButton );
		return false;
	}
	optionWidgetItemList.emplace_back( option_widget_item );
	return true;
}
bool OptionWidget::removeItem( OptionWidgetItem *option_widget_item ) {
	if( OptionWidget::takeItem( option_widget_item ) == false )
		return false;
	delete option_widget_item;
	return true;
}
bool OptionWidget::takeItem( OptionWidgetItem *option_widget_item ) {
	OptionWidgetItemPtrListSize index;

	if( OptionWidget::findItem( index, option_widget_item ) ) {
		auto data = optionWidgetItemList.data( );
		auto optionWidgetItemWidget = OptionWidgetTools::getOptionWidgetItemWidget( option_widget_item );
		auto optionWidgetItemButton = OptionWidgetTools::getOptionWidgetItemButton( option_widget_item );

		auto f1 = OptionCenterWidgetTools::takeOptionWidgetItemWidget( optionCenterWidget, optionWidgetItemWidget );
		auto f2 = OptionButtonWidgetTools::takeButtonWidget( optionButtonWidget, optionWidgetItemButton );
		if( f1 == false || f2 == false )
			return false;
		auto iterator = optionWidgetItemList.begin( );
		optionWidgetItemList.erase( iterator + index );
		return true;
	}
	return false;
}
OptionWidgetItem * OptionWidget::getCurrentOptionWidgetItem( ) const {
	return currentOptionWidgetItem;
}
bool OptionWidget::event( QEvent *event ) {
	auto type = event->type( );
	switch( type ) {
		case QEvent::Resize : {
			auto resizeEvent = static_cast< QResizeEvent * >( event );
			auto newSize = resizeEvent->size( );
			int newHeight = newSize.height( );
			int newWidth = newSize.width( );
			int buttonHeight = optionButtonWidget->height( );
			if( newHeight < buttonHeight )
				break;
			int modHeight = newHeight - buttonHeight;
			optionCenterWidget->setGeometry( 0, 0, newWidth, modHeight );
			optionButtonWidget->move( 0, modHeight );
			optionButtonWidget->setFixedWidth( newWidth );
		}
		break;
	}
	return QWidget::event( event );
}
