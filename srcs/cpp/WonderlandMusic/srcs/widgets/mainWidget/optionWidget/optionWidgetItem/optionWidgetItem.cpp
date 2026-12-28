#include "optionWidgetItem.h"

#include "../optionWidget.h"

OptionWidgetItem::OptionWidgetItem( OptionWidget *parent, const QImage &ico_image, const QString &text ) : optionWidget( parent ), icoImage( new QImage( ico_image ) ), text( new QString( text ) ) {
	optionWidget->appendItem( this );
}
OptionWidgetItem::~OptionWidgetItem( ) {
	if( optionWidget )
		optionWidget->takeItem( this );
	delete icoImage;
	delete text;
}
const QImage & OptionWidgetItem::getButtonIco( ) const {
	return *icoImage;
}
const QString & OptionWidgetItem::getButtonText( ) const {
	return *text;
}
bool OptionWidgetItem::isItemShow( ) const {
	if( optionWidget == nullptr )
		return false;
	return optionWidget->getCurrentOptionWidgetItem( ) == this;
}
bool OptionWidgetItem::showItem( ) {
	if( optionWidget == nullptr )
		return false;
	optionWidget->requestShow( this );
	return optionWidget->getCurrentOptionWidgetItem( ) == this;
}
bool OptionWidgetItem::hideItem( ) {
	if( optionWidget == nullptr )
		return true;
	optionWidget->requestHide( this );
	return optionWidget->getCurrentOptionWidgetItem( ) != this;
}
