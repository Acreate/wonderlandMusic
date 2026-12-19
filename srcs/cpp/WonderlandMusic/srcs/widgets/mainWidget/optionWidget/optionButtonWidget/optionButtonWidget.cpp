#include "optionButtonWidget.h"

#include <QPainter>
#include <qcoreevent.h>

#include "../optionWidget.h"

OptionButtonWidget::OptionButtonWidget( OptionWidget *option_widget ) : QWidget( option_widget ), optionWidget( option_widget ) {
}
bool OptionButtonWidget::event( QEvent *event ) {
	auto type = event->type( );
	switch( type ) {
		case QEvent::Paint : {
			QPainter painter( this );
			painter.fillRect( contentsRect( ), Qt::GlobalColor::darkGreen );
		}
		break;
	}
	return QWidget::event( event );
}
