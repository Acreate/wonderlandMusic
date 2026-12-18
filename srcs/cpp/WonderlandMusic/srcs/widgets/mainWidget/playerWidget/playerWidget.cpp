#include "playerWidget.h"

#include "../mainWidget.h"
#include <QHBoxLayout>
#include <QPainter>
#include <qcoreevent.h>

#include "playerMusicControlWidget/playerMusicControlWidget.h"

#include "playerMusicInfoWidget/playerMusicInfoWidget.h"

#include "playerMusicProcessWidget/playerMusicProcessWidget.h"

#include "playerOptionWidget/playerOptionWidget.h"

PlayerWidget::PlayerWidget( MainWidget *main_widget ) : QWidget( main_widget ), mainWidget( main_widget ) {
	setSizePolicy( QSizePolicy::Expanding, QSizePolicy::Preferred );
	playerMusicInfoWidget = new PlayerMusicInfoWidget( this );
	playerMusicControlWidget = new PlayerMusicControlWidget( this );
	playerMusicProcessWidget = new PlayerMusicProcessWidget( this );
	playerOptionWidget = new PlayerOptionWidget( this );

	playerMusicProcessWidget->setSizePolicy( QSizePolicy::MinimumExpanding, QSizePolicy::Minimum );

	mainLayout = new QHBoxLayout( this );
	mainLayout->setContentsMargins( 0, 0, 0, 0 );
	mainLayout->addWidget( playerMusicInfoWidget, 0 );
	mainLayout->addWidget( playerMusicProcessWidget, 8 );
	mainLayout->addWidget( playerMusicControlWidget, 0 );
	mainLayout->addWidget( playerOptionWidget, 0 );
	mainLayout->setSpacing( 10 );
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
	delete mainLayout;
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
	//auto type = event->type( );
	//switch( type ) {
	//	case QEvent::Paint :
	//		QPainter p( this );
	//		p.fillRect( contentsRect( ), Qt::GlobalColor::black );
	//}
	return QWidget::event( event );
}
