#include "playerWidget.h"

#include "../mainWidget.h"
#include <QHBoxLayout>

#include "playerMusicControlWidget/playerMusicControlWidget.h"

#include "playerMusicInfoWidget/playerMusicInfoWidget.h"

#include "playerMusicProcessWidget/playerMusicProcessWidget.h"

#include "playerOptionWidget/playerOptionWidget.h"

PlayerWidget::PlayerWidget( MainWidget *main_widget ) : QWidget( main_widget ), mainWidget( main_widget ) {
	playerMusicInfoWidget = new PlayerMusicInfoWidget( this );
	playerMusicControlWidget = new PlayerMusicControlWidget( this );
	playerMusicProcessWidget = new PlayerMusicProcessWidget( this );
	playerOptionWidget = new PlayerOptionWidget( this );
	
	mainLayout = new QHBoxLayout( this );
	mainLayout->addWidget( playerMusicInfoWidget, 0, Qt::AlignLeft );
	mainLayout->addWidget( playerMusicProcessWidget, 8, Qt::AlignRight );
	mainLayout->addWidget( playerMusicControlWidget, 0, Qt::AlignRight );
	mainLayout->addWidget( playerOptionWidget, 0, Qt::AlignRight );
}
PlayerWidget::~PlayerWidget( ) {
	delete mainLayout;
	delete playerMusicInfoWidget;
	delete playerMusicControlWidget;
	delete playerMusicProcessWidget;
	delete playerOptionWidget;
}
