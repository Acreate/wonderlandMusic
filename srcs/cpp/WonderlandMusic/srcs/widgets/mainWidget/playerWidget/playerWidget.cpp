#include "playerWidget.h"

#include "../mainWidget.h"
#include <QResizeEvent>
#include <QPainter>
#include <qcoreevent.h>

#include "playerMusicControlWidget/playerMusicControlWidget.h"

#include "playerMusicInfoWidget/playerMusicInfoWidget.h"

#include "playerMusicProcessWidget/playerMusicProcessWidget.h"

#include "playerOptionWidget/playerOptionWidget.h"

PlayerWidget::PlayerWidget( MainWidget *main_widget ) : QWidget( main_widget ), mainWidget( main_widget ) {
	playerMusicInfoWidget = new PlayerMusicInfoWidget( this );
	playerMusicControlWidget = new PlayerMusicControlWidget( this );
	playerMusicProcessWidget = new PlayerMusicProcessWidget( this );
	playerOptionWidget = new PlayerOptionWidget( this );

	int width = playerMusicInfoWidget->width( ) + playerMusicControlWidget->width( ) + playerMusicProcessWidget->width( ) + playerOptionWidget->width( );
	int height = 20;
	int compHeight = playerMusicInfoWidget->height( );
	if( height < compHeight )
		height = compHeight;
	compHeight = playerMusicControlWidget->height( );
	if( height < compHeight )
		height = compHeight;
	compHeight = playerMusicProcessWidget->height( );
	if( height < compHeight )
		height = compHeight;
	compHeight = playerOptionWidget->height( );
	if( height < compHeight )
		height = compHeight;
	setMinimumSize( width, height );
	adjustSize( );
	connect( playerMusicControlWidget, &PlayerMusicControlWidget::previous, [] {
		qDebug( ) << "上一曲";
	} );
	connect( playerMusicControlWidget, &PlayerMusicControlWidget::next, [] {
		qDebug( ) << "下一曲";
	} );
	connect( playerMusicControlWidget, &PlayerMusicControlWidget::player, [this] {
		qDebug( ) << "播放";
		PlayerMusicControlWidgeTools::setPlayerToCurrentPlayerStatus( playerMusicControlWidget );
	} );
	connect( playerMusicControlWidget, &PlayerMusicControlWidget::pause, [this] {
		qDebug( ) << "暂停";
		PlayerMusicControlWidgeTools::setPlayerToCurrentPauseStatus( playerMusicControlWidget );
	} );
}
PlayerWidget::~PlayerWidget( ) {
	delete playerMusicInfoWidget;
	delete playerMusicControlWidget;
	delete playerMusicProcessWidget;
	delete playerOptionWidget;
}
bool PlayerWidget::isExpand( ) const {
	return playerOptionWidget->isExpand( );
}
bool PlayerWidget::optionExpand( ) {
	return playerOptionWidget->optionExpand( );
}
bool PlayerWidget::optionCollapse( ) {
	return playerOptionWidget->optionCollapse( );
}
bool PlayerWidget::event( QEvent *event ) {
	auto type = event->type( );

	switch( type ) {
		case QEvent::Resize : {
			auto resizeEvent = static_cast< QResizeEvent * >( event );
			auto newSize = resizeEvent->size( );
			int newWidgetWidth = newSize.width( );
			int newWidgetHeight = newSize.height( );

			playerMusicInfoWidget->move( 0, 0 );
			int InfoWidth = playerMusicInfoWidget->width( );
			int processY = newWidgetHeight - playerMusicProcessWidget->height( );
			int controlWidth = playerMusicControlWidget->width( );
			int optionWidth = playerOptionWidget->width( );
			int left = playerMusicInfoWidget->width( );
			left = newWidgetWidth - left - controlWidth - optionWidth;
			playerMusicProcessWidget->move( InfoWidth, processY );
			playerMusicProcessWidget->setFixedWidth( left );

			left += InfoWidth;
			playerMusicControlWidget->move( left, 0 );
			left += playerMusicControlWidget->width( );
			processY = newWidgetHeight - playerOptionWidget->height( );
			playerOptionWidget->move( left, processY );
		}
		break;
	}
	return QWidget::event( event );
}
