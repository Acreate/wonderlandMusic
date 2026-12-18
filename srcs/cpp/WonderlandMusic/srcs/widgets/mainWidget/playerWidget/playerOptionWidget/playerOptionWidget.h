#ifndef PLAYEROPTIONWIDGET_H_H_HEAD__FILE__
#define PLAYEROPTIONWIDGET_H_H_HEAD__FILE__
#include <QWidget>

class PlayerWidget;
class QPushButton;

class PlayerOptionWidget : public QWidget {
protected:
	QPushButton *optionShowPushButton;
	PlayerWidget *playerWidget;
	QIcon *collapsIcon;
	bool expandStatus;
	QIcon *expandIcon;
	QLayout *mainLayout;

public:
	explicit PlayerOptionWidget( PlayerWidget *player_widget );
	~PlayerOptionWidget( ) override;
	virtual bool optionCollapse( );
	virtual bool optionExpand( );
	virtual bool isExpand( ) const;
};

#endif // PLAYEROPTIONWIDGET_H_H_HEAD__FILE__
