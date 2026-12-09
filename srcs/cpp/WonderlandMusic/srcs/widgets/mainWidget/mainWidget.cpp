#include "mainWidget.h"
#include <QVBoxLayout>
#include <windows/appMainWindow/appMainWindow.h>

#include "./optionWidget/optionWidget.h"

#include "./playerWidget/playerWidget.h"

MainWidget::MainWidget( AppMainWindow *app_main_window ) : QWidget( app_main_window ), appMainWindow( app_main_window ) {
	playerWidget = new PlayerWidget( this );
	optionWidget = new OptionWidget( this );

	mainLayout = new QVBoxLayout( this );
	mainLayout->addWidget( playerWidget, 9, Qt::AlignTop );
	mainLayout->addWidget( optionWidget, 1, Qt::AlignTop );
	adjustSize( );

	appMainWindow->setCentralWidget( this );
}
MainWidget::~MainWidget( ) {
	delete mainLayout;
	delete playerWidget;
	delete optionWidget;
}
