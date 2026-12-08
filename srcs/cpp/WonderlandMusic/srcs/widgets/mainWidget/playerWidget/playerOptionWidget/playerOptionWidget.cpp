#include "playerOptionWidget.h"

#include "../playerWidget.h"
#include <QPushButton>
#include <qlayout.h>
PlayerOptionWidget::PlayerOptionWidget( PlayerWidget *player_widget ) : playerWidget( player_widget ), QWidget( player_widget ) {
	optionShowPushButton = new QPushButton( "", this );
	collapsIcon = new QIcon( "./program/png/收缩按钮.png" );
	expandIcon = new QIcon( "./program/png/展开按钮.png" );
	auto mainLayout = layout( );
	mainLayout->addWidget( optionShowPushButton );
}
bool PlayerOptionWidget::optionCollapse( ) {
	optionShowPushButton->setIcon( *collapsIcon );
	return false;
}
bool PlayerOptionWidget::optionExpand( ) {
	optionShowPushButton->setIcon( *expandIcon );
	return false;
}
