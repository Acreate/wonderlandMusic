#include "musicListOptionItem.h"

#include "../optionWidget.h"

MusicListOptionItem::MusicListOptionItem( OptionWidget *parent ) : QWidget( parent ), OptionWidgetItem( parent, QImage( "./program/png/qtlogo-64.png" ), "音乐" ) {
}

QWidget * MusicListOptionItem::toQWidget( ) {
	return this;
}
