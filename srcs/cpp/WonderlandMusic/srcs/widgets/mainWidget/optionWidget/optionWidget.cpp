#include "optionWidget.h"

#include <qcoreevent.h>
#include <QPainter>
#include <QVBoxLayout>

#include "../mainWidget.h"

#include "musicListOptionItem/musicListOptionItem.h"

#include "optionButtonWidget/optionButtonWidget.h"

#include "optionCenterWidget/optionCenterWidget.h"

#include "optionWidgetItem/optionWidgetItem.h"
OptionWidget::OptionWidget( MainWidget *main_widget ) : QWidget( main_widget ),
	mainWidget( main_widget ), currentOptionWidgetItem( nullptr ) {
	setSizePolicy( QSizePolicy::Expanding, QSizePolicy::Expanding );

	optionCenterWidget = new OptionCenterWidget( this );
	optionButtonWidget = new OptionButtonWidget( this );

	mainLayout = new QVBoxLayout( this );
	mainLayout->addWidget( optionCenterWidget, 9 );
	mainLayout->addWidget( optionButtonWidget, 1 );

	//auto musicListOptionItem = new MusicListOptionItem( this );
	//requestShow( musicListOptionItem );
}
bool OptionWidget::requestShow( OptionWidgetItem *request_option_widget_item ) {
	if( OptionWidget::takeItem( request_option_widget_item ) == false )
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
	if( option_widget_item == nullptr )
		return false;
	auto count = optionWidgetItemList.size( );
	if( count != 0 ) {
		auto data = optionWidgetItemList.data( );
		decltype(count) index = 0;
		for( ; index < count; index += 1 )
			if( data[ index ] == option_widget_item ) {
				auto iterator = optionWidgetItemList.begin( );
				optionWidgetItemList.erase( iterator + index );
				return true;
			}
	}
	return false;
}
OptionWidgetItem * OptionWidget::getCurrentOptionWidgetItem( ) const {
	return currentOptionWidgetItem;
}
bool OptionWidget::event( QEvent *event ) {
	auto type = event->type( );
	switch( type ) {
		case QEvent::Paint :
			QPainter p( this );
			p.fillRect( contentsRect( ), Qt::GlobalColor::red );
	}
	return QWidget::event( event );
}
