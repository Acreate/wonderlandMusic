#include "optionButtonWidget.h"

#include <QPainter>
#include <qcoreevent.h>

#include "../optionWidget.h"

#include "../optionWidgetItemButton/optionWidgetItemButton.h"

bool OptionButtonWidget::findButtonWidget( OptionWidgetItemButtonPtrSize &result_index, OptionWidgetItemButton *option_widget_item_button ) {
	auto count = optionWidgetItemButtonVector.size( );
	if( count != 0 ) {
		auto data = optionWidgetItemButtonVector.data( );
		for( result_index = 0; result_index < count; result_index += 1 )
			if( data[ result_index ] == option_widget_item_button )
				return true;
	}
	return false;
}
bool OptionButtonWidget::takeButtonWidget( OptionWidgetItemButton *option_widget_item_button ) {
	OptionWidgetItemButtonPtrSize index;
	if( OptionButtonWidget::findButtonWidget( index, option_widget_item_button ) == false )
		return false;
	optionWidgetItemButtonVector.erase( optionWidgetItemButtonVector.begin( ) + index );
	return true;
}
bool OptionButtonWidget::appendButtonWidget( OptionWidgetItemButton *option_widget_item_button ) {
	OptionWidgetItemButtonPtrSize index;
	if( OptionButtonWidget::findButtonWidget( index, option_widget_item_button ) == false )
		return true;
	optionWidgetItemButtonVector.emplace_back( option_widget_item_button );
	return true;
}
bool OptionButtonWidget::removeButtonWidget( OptionWidgetItemButton *option_widget_item_button ) {
	if( OptionButtonWidget::takeButtonWidget( option_widget_item_button ) == false )
		return false;
	delete option_widget_item_button;
	return true;
}
void OptionButtonWidget::takeClear( ) {
	optionWidgetItemButtonVector.clear( );
}
void OptionButtonWidget::clear( ) {
	auto count = optionWidgetItemButtonVector.size( );
	if( count != 0 ) {
		decltype(count) index = 0;
		auto data = optionWidgetItemButtonVector.data( );
		for( ; index < count; index += 1 )
			delete data[ index ];
		optionWidgetItemButtonVector.clear( );
	}
}
OptionButtonWidget::OptionButtonWidget( OptionWidget *option_widget ) : QWidget( option_widget ), optionWidget( option_widget ) {
}
bool OptionButtonWidget::event( QEvent *event ) {
	auto type = event->type( );
	switch( type ) {
		case QEvent::Paint : {
			QPainter painter( this );
			painter.fillRect( contentsRect( ), Qt::GlobalColor::darkGreen );
		}
		break;
	}
	return QWidget::event( event );
}
bool OptionButtonWidgetTools::hasButtonWidget( OptionButtonWidget *option_button_widget, OptionWidgetItemButton *option_widget_item_button ) {
	OptionButtonWidget::OptionWidgetItemButtonPtrSize result;
	return option_button_widget->findButtonWidget( result, option_widget_item_button );
}
bool OptionButtonWidgetTools::findButtonWidget( OptionButtonWidget::OptionWidgetItemButtonPtrSize &result_index, OptionButtonWidget *option_button_widget, OptionWidgetItemButton *option_widget_item_button ) {
	return option_button_widget->findButtonWidget( result_index, option_widget_item_button );
}
bool OptionButtonWidgetTools::takeButtonWidget( OptionButtonWidget *option_button_widget, OptionWidgetItemButton *option_widget_item_button ) {
	return option_button_widget->takeButtonWidget( option_widget_item_button );
}

bool OptionButtonWidgetTools::appendButtonWidget( OptionButtonWidget *option_button_widget, OptionWidgetItemButton *option_widget_item_button ) {
	return option_button_widget->appendButtonWidget( option_widget_item_button );
}
bool OptionButtonWidgetTools::removeButtonWidget( OptionButtonWidget *option_button_widget, OptionWidgetItemButton *option_widget_item_button ) {
	return option_button_widget->removeButtonWidget( option_widget_item_button );
}
void OptionButtonWidgetTools::takeClear( OptionButtonWidget *option_button_widget ) {
	option_button_widget->takeClear( );
}
void OptionButtonWidgetTools::clear( OptionButtonWidget *option_button_widget ) {
	option_button_widget->clear( );
}
