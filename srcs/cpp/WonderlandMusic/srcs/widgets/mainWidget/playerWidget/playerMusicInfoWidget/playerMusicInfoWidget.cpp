#include "playerMusicInfoWidget.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include "../playerWidget.h"
PlayerMusicInfoWidget::PlayerMusicInfoWidget( PlayerWidget *player_widget ) : playerWidget( player_widget ), QWidget( player_widget ) {
	musicImagePushButton = new QPushButton( "", this );
	musicTitleLabel = new QLabel( "未知-未知", this );
	musicLyricLabel = new QLabel( "不存在歌词", this );

	musicImagePushButton->setIconSize( QSize( 64, 64 ) );
	musicImagePushButton->setIcon( QIcon( "./program/png/qtlogo-64.png" ) );

	infoWidget = new QWidget( this );
	infoWidget->setFixedWidth( 100 );
	infoLayout = new QVBoxLayout( infoWidget );
	infoLayout->setContentsMargins( 0, 0, 0, 0 );
	infoLayout->addWidget( musicTitleLabel );
	infoLayout->addWidget( musicLyricLabel );
	infoWidget->adjustSize( );

	mainLayout = new QHBoxLayout( this );
	mainLayout->setContentsMargins( 0, 0, 0, 0 );
	mainLayout->addWidget( musicImagePushButton );
	mainLayout->addWidget( infoWidget );
	mainLayout->setSpacing( 0 );

	adjustSize( );
}
PlayerMusicInfoWidget::~PlayerMusicInfoWidget( ) {
}
