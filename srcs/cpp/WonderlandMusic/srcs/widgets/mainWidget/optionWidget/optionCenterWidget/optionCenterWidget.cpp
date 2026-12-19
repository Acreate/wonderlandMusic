#include "optionCenterWidget.h"

#include <QPainter>
#include <qcoreevent.h>

#include "../optionWidget.h"

#include "../optionWidgetItemWidget/optionWidgetItemWidget.h"
bool OptionCenterWidget::findOptionWidgetItemWidget( OptionWidgetItemWidgetPtrVectorSize &result_index, OptionWidgetItemWidget *option_widget_item_widget ) {
	auto count = optionWidgetItemWidgets.size( );
	if( count != 0 ) {
		result_index = 0;
		auto data = optionWidgetItemWidgets.data( );
		for( ; result_index < count; result_index += 1 )
			if( data[ result_index ] == option_widget_item_widget )
				return true;
	}
	return false;
}
bool OptionCenterWidget::takeOptionWidgetItemWidget( OptionWidgetItemWidget *option_widget_item_widget ) {
	OptionWidgetItemWidgetPtrVectorSize index;
	if( OptionCenterWidget::findOptionWidgetItemWidget( index, option_widget_item_widget ) == false )
		return false;
	optionWidgetItemWidgets.erase( optionWidgetItemWidgets.begin( ) + index );
	return false;
}
bool OptionCenterWidget::appendOptionWidgetItemWidget( OptionWidgetItemWidget *option_widget_item_widget ) {
	OptionWidgetItemWidgetPtrVectorSize index;
	if( OptionCenterWidget::findOptionWidgetItemWidget( index, option_widget_item_widget ) == true )
		return true;
	optionWidgetItemWidgets.emplace_back( option_widget_item_widget );
	return true;
}
bool OptionCenterWidget::removeOptionWidgetItemWidget( OptionWidgetItemWidget *option_widget_item_widget ) {
	if( OptionCenterWidget::takeOptionWidgetItemWidget( option_widget_item_widget ) == false )
		return false;
	delete option_widget_item_widget;
	return true;
}
void OptionCenterWidget::takeClear( ) {
	optionWidgetItemWidgets.clear( );
}
void OptionCenterWidget::clear( ) {
	auto count = optionWidgetItemWidgets.size( );
	if( count != 0 ) {
		decltype(auto) index = 0;
		auto data = optionWidgetItemWidgets.data( );
		for( ; index < count; index += 1 )
			delete data[ index ];
		optionWidgetItemWidgets.clear( );
	}
}
OptionCenterWidget::OptionCenterWidget( OptionWidget *option_widget ) : QWidget( option_widget ), optionWidget( option_widget ) {
}
bool OptionCenterWidget::event( QEvent *event ) {
	auto type = event->type( );
	switch( type ) {
		case QEvent::Paint : {
			QPainter painter( this );
			painter.fillRect( contentsRect( ), Qt::GlobalColor::darkYellow );
		}
		break;
	}
	return QWidget::event( event );
}
bool OptionCenterWidgetTools::hasOptionWidgetItemWidget( OptionCenterWidget *option_center_widget, OptionWidgetItemWidget *option_widget_item_widget ) {
	OptionCenterWidget::OptionWidgetItemWidgetPtrVectorSize result;
	return option_center_widget->findOptionWidgetItemWidget( result, option_widget_item_widget );
}
bool OptionCenterWidgetTools::findOptionWidgetItemWidget( OptionCenterWidget::OptionWidgetItemWidgetPtrVectorSize &result_index, OptionCenterWidget *option_center_widget, OptionWidgetItemWidget *option_widget_item_widget ) {
	return option_center_widget->findOptionWidgetItemWidget( result_index, option_widget_item_widget );
}
bool OptionCenterWidgetTools::takeOptionWidgetItemWidget( OptionCenterWidget *option_center_widget, OptionWidgetItemWidget *option_widget_item_widget ) {
	return option_center_widget->takeOptionWidgetItemWidget( option_widget_item_widget );
}
bool OptionCenterWidgetTools::appendOptionWidgetItemWidget( OptionCenterWidget *option_center_widget, OptionWidgetItemWidget *option_widget_item_widget ) {
	return option_center_widget->appendOptionWidgetItemWidget( option_widget_item_widget );
}
bool OptionCenterWidgetTools::removeOptionWidgetItemWidget( OptionCenterWidget *option_center_widget, OptionWidgetItemWidget *option_widget_item_widget ) {
	return option_center_widget->removeOptionWidgetItemWidget( option_widget_item_widget );
}
void OptionCenterWidgetTools::takeClear( OptionCenterWidget *option_center_widget ) {
	option_center_widget->takeClear( );
}
void OptionCenterWidgetTools::clear( OptionCenterWidget *option_center_widget ) {
	option_center_widget->clear( );
}
