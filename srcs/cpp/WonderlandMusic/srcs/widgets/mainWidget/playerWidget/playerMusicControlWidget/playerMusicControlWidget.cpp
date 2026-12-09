#include "playerMusicControlWidget.h"

#include <QIcon>
#include <QHBoxLayout>
#include <QPushButton>

#include "../playerWidget.h"
PlayerMusicControlWidget::PlayerMusicControlWidget( PlayerWidget *player_widget ) : playerWidget( player_widget ), QWidget( player_widget ) {
	playerTag = false;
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

	connect( playControlPushButton, &QPushButton::clicked, [this]( ) {
		if( playerTag )
			pause( );
		else
			player( );
	} );
	connect( musicPreviousPushButton, &QPushButton::clicked, this, &PlayerMusicControlWidget::previous );
	connect( musicNextPushButton, &QPushButton::clicked, this, &PlayerMusicControlWidget::next );
}
PlayerMusicControlWidget::~PlayerMusicControlWidget( ) {
	delete mainLayout;
	delete playControlPushButton;
	delete musicPreviousPushButton;
	delete musicNextPushButton;
	delete playControlStartIcon;
	delete playControlPauseIcon;
}
bool PlayerMusicControlWidget::isPlayer( ) const {
	return playerTag;
}

bool PlayerMusicControlWidget::setPlayCurrentMusic( ) {
	playControlPushButton->setIcon( *playControlPauseIcon );
	playerTag = true;
	return true;
}
bool PlayerMusicControlWidget::setPauseCurrentMusic( ) {
	playControlPushButton->setIcon( *playControlStartIcon );
	playerTag = false;
	return true;
}
bool PlayerMusicControlWidgeTools::setPlayerToCurrentPlayerStatus( PlayerMusicControlWidget *player_music_control_widget ) {
	return player_music_control_widget->setPlayCurrentMusic( );
}
bool PlayerMusicControlWidgeTools::setPlayerToCurrentPauseStatus( PlayerMusicControlWidget *player_music_control_widget ) {
	return player_music_control_widget->setPauseCurrentMusic( );
}
