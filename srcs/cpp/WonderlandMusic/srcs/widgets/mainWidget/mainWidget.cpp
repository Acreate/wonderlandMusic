#include "mainWidget.h"
#include <QVBoxLayout>
#include <qcoreevent.h>

#include <windows/appMainWindow/appMainWindow.h>

#include "./optionWidget/optionWidget.h"

#include "./playerWidget/playerWidget.h"

MainWidget::MainWidget( AppMainWindow *app_main_window ) : QWidget( app_main_window ), appMainWindow( app_main_window ) {
	playerWidget = new PlayerWidget( this );
	optionWidget = new OptionWidget( this );

	mainLayout = new QVBoxLayout( this );
	mainLayout->addWidget( playerWidget, 9, Qt::AlignTop );
	mainLayout->addWidget( optionWidget, 1, Qt::AlignTop );
	appMainWindow->setCentralWidget( this );
	if( playerWidget->isExpand( ) == false )
		optionWidget->hide( );
	adjustSize( );
}
MainWidget::~MainWidget( ) {
	delete mainLayout;
	delete playerWidget;
	delete optionWidget;
}
bool MainWidget::eventFilter( QObject *watched, QEvent *event ) {
	if( watched == optionWidget ) {
		auto type = event->type( );
		switch( type ) {
			case QEvent::Hide :
			case QEvent::Show :

				;
		}
	}
	return QWidget::eventFilter( watched, event );
}
