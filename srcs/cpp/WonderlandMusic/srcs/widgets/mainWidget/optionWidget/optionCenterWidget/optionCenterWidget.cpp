#include "optionCenterWidget.h"

#include <QPainter>
#include <qcoreevent.h>

#include "../optionWidget.h"
OptionCenterWidget::OptionCenterWidget( OptionWidget *option_widget ) : QWidget( option_widget ), optionWidget( option_widget ) {
}
bool OptionCenterWidget::event( QEvent *event ) {
	auto type = event->type( );
	switch( type ) {
		case QEvent::Paint : {
			QPainter painter( this );
			painter.fillRect( contentsRect( ), Qt::GlobalColor::darkYellow );
		}
		break;
	}
	return QWidget::event( event );
}
