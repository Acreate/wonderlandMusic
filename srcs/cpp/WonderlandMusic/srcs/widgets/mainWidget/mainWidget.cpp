#include "mainWidget.h"

#include <QPainter>
#include <QResizeEvent>
#include <QVBoxLayout>
#include <qcoreevent.h>

#include <windows/appMainWindow/appMainWindow.h>

#include "./optionWidget/optionWidget.h"

#include "./playerWidget/playerWidget.h"

MainWidget::MainWidget( AppMainWindow *app_main_window ) : QWidget( app_main_window ), appMainWindow( app_main_window ) {
	playerWidget = new PlayerWidget( this );
	optionWidget = new OptionWidget( this );

	appMainWindow->setCentralWidget( this );
	if( playerWidget->isExpand( ) == false )
		optionWidget->hide( );
	setMinimumSize( playerWidget->minimumSize( ) );
	adjustSize( );
}
MainWidget::~MainWidget( ) {
	delete playerWidget;
	delete optionWidget;
}
bool MainWidget::eventFilter( QObject *watched, QEvent *event ) {
	if( watched == optionWidget ) {
		auto type = event->type( );
		switch( type ) {
			case QEvent::Hide :
			case QEvent::Show :

				break;
		}
	}
	return QWidget::eventFilter( watched, event );
}
bool MainWidget::event( QEvent *event ) {
	auto type = event->type( );
	switch( type ) {
		case QEvent::Resize : {
			auto resizeEvent = static_cast< QResizeEvent * >( event );
			auto newSize = resizeEvent->size( );
			int width = newSize.width( );
			playerWidget->setFixedWidth( width );
			int height = newSize.height( );
			int modHieght = playerWidget->height( );
			if( modHieght < height )
				height = height - modHieght;
			else
				height = 5;
			optionWidget->setFixedSize( width, height );
			optionWidget->move( 0, modHieght );
			break;
		}
	}
	return QWidget::event( event );
}
