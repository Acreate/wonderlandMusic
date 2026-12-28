#include "optionWidget.h"

#include <qcoreevent.h>
#include <QPainter>
#include <QResizeEvent>

#include "../mainWidget.h"

#include "musicListOptionItem/musicListOptionItem.h"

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
bool OptionWidget::updateLayoutWidget( ) {
	int newHeight = currentWidgetSize->height( );
	if( newHeight < buttonHeight )
		return false;
	if( currentOptionWidgetItem == nullptr )
		return false;
	auto qWidget = currentOptionWidgetItem->toQWidget( );
	if( qWidget == nullptr )
		return false;
	int newWidth = currentWidgetSize->width( );
	buttonOffsetHStart = newHeight - buttonHeight;
	qWidget->setGeometry( 0, 0, newWidth, buttonOffsetHStart );
	update( );
	return true;
}
bool OptionWidget::updateButtonWidget( ) {
	if( buttonVectorImage->isNull( ) )
		return true;
	QPainter painter( this );
	painter.fillRect( 0, buttonOffsetHStart, currentWidgetSize->width( ), currentWidgetSize->height( ) - buttonOffsetHStart, QColor( 0, 0, 0, 0 ) );
	painter.drawImage( buttonOffsetXStart, buttonOffsetHStart, *buttonVectorImage );
	return true;
}
bool OptionWidget::renderButtonWidget( ) {
	if( buttonOffsetHStart == 0 )
		return false;
	auto count = optionWidgetItemList.size( );
	if( count == 0 )
		return true;
	auto data = optionWidgetItemList.data( );
	auto width = ( count - 1 ) * ( buttonWidth + buttonSpacing ) + buttonWidth + buttonStartSpace + buttonLastSpace;
	*buttonVectorImage = QImage( width, buttonOffsetHStart, QImage::Format_RGBA8888 );
	buttonVectorImage->fill( 0 );

	QPainter painter;
	painter.begin( buttonVectorImage );
	int offsetX = buttonStartSpace;
	decltype(count) index = 0;

	for( ; index < count; index += 1 )
		if( data[ index ] ) {
			auto &buttonIco = data[ index ]->getButtonIco( );
			QRect drawRect( offsetX, 0, buttonWidth, buttonWidth );
			painter.drawImage( drawRect, buttonIco );
			offsetX += buttonWidth + buttonSpacing;
		}
	painter.end( );
	bool save = buttonVectorImage->save( "./buttonVectorImage.png" );
	resizeUpdateWidget = true;
	repaint( );
	return false;
}
bool OptionWidget::releaseAllItem( ) {
	qsizetype count = optionWidgetItemList.size( );
	if( count == 0 )
		return true;
	auto data = optionWidgetItemList.data( );

	decltype(optionWidgetItemList) conle( count );
	auto conleData = conle.data( );

	decltype(count) index = 0;
	for( ; index < count; index += 1 )
		conleData[ index ] = data[ index ];
	optionWidgetItemList.clear( );
	index = 0;
	for( ; index < count; index += 1 )
		delete conleData[ index ];
	return true;
}
OptionWidget::OptionWidget( MainWidget *main_widget ) : QWidget( main_widget ),
	mainWidget( main_widget ), currentOptionWidgetItem( nullptr ), resizeUpdateWidget( true ), buttonHeight( 100 ), buttonWidth( 100 ), buttonSpacing( 10 ), buttonStartSpace( 10 ), buttonLastSpace( 10 ), buttonVectorImage( new QImage ), currentWidgetSize( new QSize ), buttonOffsetXStart( 0 ), buttonOffsetHStart( 0 ) {
	auto musicListOptionItem = new MusicListOptionItem( this );
	requestShow( musicListOptionItem );
}
OptionWidget::~OptionWidget( ) {
	releaseAllItem( );
	delete buttonVectorImage;
	delete currentWidgetSize;
}
bool OptionWidget::requestShow( OptionWidgetItem *request_option_widget_item ) {
	auto qWidget = request_option_widget_item->toQWidget( );
	if( qWidget ) {
		OptionWidgetItemPtrListSize index;
		if( OptionWidget::findItem( index, request_option_widget_item ) == false )
			return false;
		qWidget->show( );
		if( qWidget->isHidden( ) )
			return false;
		if( currentOptionWidgetItem ) {
			qWidget = currentOptionWidgetItem->toQWidget( );
			qWidget->hide( );
		}
		currentOptionWidgetItem = request_option_widget_item;
		return true;
	}
	return false;
}
bool OptionWidget::requestHide( OptionWidgetItem *request_option_widget_item ) {
	auto qWidget = request_option_widget_item->toQWidget( );
	if( qWidget ) {
		OptionWidgetItemPtrListSize index;
		if( OptionWidget::findItem( index, request_option_widget_item ) == false )
			return false;
		qWidget->hide( );
		return true;
	}
	return false;
}
bool OptionWidget::appendItem( OptionWidgetItem *option_widget_item ) {
	if( option_widget_item == nullptr )
		return false;
	OptionWidgetItemPtrListSize index;
	if( OptionWidget::findItem( index, option_widget_item ) == true )
		return true;
	optionWidgetItemList.emplace_back( option_widget_item );
	OptionWidget::renderButtonWidget( );

	return true;
}
bool OptionWidget::removeItem( OptionWidgetItem *option_widget_item ) {
	OptionWidgetItemPtrListSize index;

	if( OptionWidget::findItem( index, option_widget_item ) == false )
		return false;
	optionWidgetItemList.erase( optionWidgetItemList.begin( ) + index );
	delete option_widget_item;
	OptionWidget::renderButtonWidget( );
	return true;
}
bool OptionWidget::takeItem( OptionWidgetItem *option_widget_item ) {
	OptionWidgetItemPtrListSize index;

	if( OptionWidget::findItem( index, option_widget_item ) ) {
		auto data = optionWidgetItemList.data( );
		auto iterator = optionWidgetItemList.begin( );
		optionWidgetItemList.erase( iterator + index );
		OptionWidget::renderButtonWidget( );
		return true;
	}
	return false;
}
OptionWidgetItem * OptionWidget::getCurrentOptionWidgetItem( ) const {
	return currentOptionWidgetItem;
}
bool OptionWidget::clearItem( ) {
	if( releaseAllItem( ) == false )
		return false;
	update( );
	return true;
}
bool OptionWidget::event( QEvent *event ) {
	bool eventResult = QWidget::event( event );
	auto type = event->type( );
	switch( type ) {
		case QEvent::Paint :
			updateButtonWidget( );
			break;
		case QEvent::Resize : {
			auto resizeEvent = static_cast< QResizeEvent * >( event );
			*currentWidgetSize = resizeEvent->size( );
			updateLayoutWidget( );
		}

		break;
	}
	return eventResult;
}
