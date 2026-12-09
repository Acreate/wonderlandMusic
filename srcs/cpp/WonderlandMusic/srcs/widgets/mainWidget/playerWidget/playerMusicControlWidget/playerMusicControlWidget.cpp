#include "playerMusicControlWidget.h"

#include <QIcon>
#include <QHBoxLayout>
#include <QPushButton>

#include "../playerWidget.h"
PlayerMusicControlWidget::PlayerMusicControlWidget( PlayerWidget *player_widget ) : playerWidget( player_widget ), QWidget( player_widget ) {
	playControlPushButton = new QPushButton( "", this );
	musicPreviousPushButton = new QPushButton( "", this );
	musicNextPushButton = new QPushButton( "", this );

	playControlStartIcon = new QIcon( "./program/png/播放.png" );
	playControlPauseIcon = new QIcon( "./program/png/停止.png" );

	playControlPushButton->setIconSize( QSize( 32, 32 ) );
	musicPreviousPushButton->setIconSize( QSize( 32, 32 ) );
	musicNextPushButton->setIconSize( QSize( 32, 32 ) );

	playControlPushButton->setIcon( *playControlStartIcon );
	musicPreviousPushButton->setIcon( QIcon( "./program/png/上一曲.png" ) );
	musicNextPushButton->setIcon( QIcon( "./program/png/下一曲.png" ) );

	mainLayout = new QHBoxLayout( this );
	mainLayout->addWidget( musicPreviousPushButton );
	mainLayout->addWidget( playControlPushButton );
	mainLayout->addWidget( musicNextPushButton );
	adjustSize( );
}
PlayerMusicControlWidget::~PlayerMusicControlWidget( ) {
	delete mainLayout;
	delete playControlPushButton;
	delete musicPreviousPushButton;
	delete musicNextPushButton;
	delete playControlStartIcon;
	delete playControlPauseIcon;
}
bool PlayerMusicControlWidget::nextMusic( ) {
	return false;
}
bool PlayerMusicControlWidget::previousMusic( ) {
	return false;
}
bool PlayerMusicControlWidget::playCurrentMusic( ) {
	playControlPushButton->setIcon( *playControlPauseIcon );
	return false;
}
bool PlayerMusicControlWidget::pauseCurrentMusic( ) {
	playControlPushButton->setIcon( *playControlStartIcon );
	return false;
}
