#include "playerMusicProcessWidget.h"

#include <QHBoxLayout>

#include "../playerWidget.h"
#include <QLabel>
#include <QProgressBar>
PlayerMusicProcessWidget::PlayerMusicProcessWidget( PlayerWidget *player_widget ) : playerWidget( player_widget ), QWidget( player_widget ) {
	musicCurrentTimeLabel = new QLabel( "00:00", this );
	musicDurationTimeLabel = new QLabel( "00:00", this );
	musicProcessProcess = new QProgressBar( this );

	maximum = std::numeric_limits< int >::max( );
	minimum = std::numeric_limits< int >::min( );
	musicProcessProcess->setMaximum( maximum );
	musicProcessProcess->setMinimum( minimum );
	musicProcessProcess->setTextVisible( false );
	musicProcessProcess->setValue( minimum );

	mainLayout = new QHBoxLayout( this );
	mainLayout->setContentsMargins( 0, 0, 0, 0 );
	mainLayout->addWidget( musicCurrentTimeLabel, 0, Qt::AlignLeft );
	mainLayout->addWidget( musicProcessProcess, 8 );
	mainLayout->addWidget( musicDurationTimeLabel, 0, Qt::AlignRight );

	adjustSize( );
}
PlayerMusicProcessWidget::~PlayerMusicProcessWidget( ) {
	delete mainLayout;
	delete musicCurrentTimeLabel;
	delete musicDurationTimeLabel;
	delete musicProcessProcess;
}
