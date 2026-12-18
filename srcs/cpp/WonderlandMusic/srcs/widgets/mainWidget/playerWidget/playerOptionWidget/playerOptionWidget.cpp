#include "playerOptionWidget.h"

#include "../playerWidget.h"
#include <QPushButton>
#include <qlayout.h>
PlayerOptionWidget::PlayerOptionWidget( PlayerWidget *player_widget ) : playerWidget( player_widget ), QWidget( player_widget ) {
	optionShowPushButton = new QPushButton( "", this );
	optionShowPushButton->setIconSize( QSize( 32, 32 ) );
	collapsIcon = new QIcon( "./program/png/收缩按钮.png" );
	expandIcon = new QIcon( "./program/png/展开按钮.png" );

	optionShowPushButton->setIcon( *expandIcon );

	mainLayout = new QVBoxLayout( this );
	mainLayout->setContentsMargins( 0, 0, 0, 0 );
	mainLayout->addWidget( optionShowPushButton );
	adjustSize( );
	expandStatus = true;
}
PlayerOptionWidget::~PlayerOptionWidget( ) {
	delete mainLayout;
	delete optionShowPushButton;
	delete collapsIcon;
	delete expandIcon;
}
bool PlayerOptionWidget::optionCollapse( ) {
	optionShowPushButton->setIcon( *collapsIcon );
	expandStatus = false;
	return true;
}
bool PlayerOptionWidget::optionExpand( ) {
	optionShowPushButton->setIcon( *expandIcon );
	expandStatus = true;
	return true;
}
bool PlayerOptionWidget::isExpand( ) const {
	return expandStatus;
}
