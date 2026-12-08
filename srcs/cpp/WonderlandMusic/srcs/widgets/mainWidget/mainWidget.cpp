#include "mainWidget.h"
#include <QVBoxLayout>
#include <windows/appMainWindow/appMainWindow.h>

#include "./optionWidget/optionWidget.h"

#include "./playerWidget/playerWidget.h"

MainWidget::MainWidget( AppMainWindow *app_main_window ) : QWidget( app_main_window ), appMainWindow( app_main_window ) {
	playerWidget = new PlayerWidget( this );
	optionWidget = new OptionWidget( this );
	mainLayout = QWidget::layout( );
	if( mainLayout )
		delete mainLayout;

	mainLayout = new QVBoxLayout( this );
	mainLayout->addWidget( playerWidget );
	mainLayout->addWidget( optionWidget );
	if( appMainWindow )
		appMainWindow->setCentralWidget( this );
	adjustSize( );
}
MainWidget::~MainWidget( ) {
	delete playerWidget;
	delete optionWidget;
	delete mainLayout;
}
