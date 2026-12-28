#include "musicListOptionItem.h"

#include "../optionWidget.h"

MusicListOptionItem::MusicListOptionItem( OptionWidget *parent, const QImage &ico_image, const QString &text ) : QWidget( parent ), OptionWidgetItem( parent, ico_image, text ) {
}

QWidget * MusicListOptionItem::toQWidget( ) {
	return this;
}
