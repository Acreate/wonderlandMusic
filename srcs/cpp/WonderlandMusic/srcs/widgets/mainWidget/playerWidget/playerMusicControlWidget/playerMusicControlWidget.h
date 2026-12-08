#ifndef PLAYERMUSICCONTROLWIDGET_H_H_HEAD__FILE__
#define PLAYERMUSICCONTROLWIDGET_H_H_HEAD__FILE__
#include <QWidget>

class PlayerWidget;
class QPushButton;

class PlayerMusicControlWidget : public QWidget{
	Q_OBJECT;
public:
	QPushButton *musicPreviousPushButton;
	QPushButton *musicNextPushButton;
	QPushButton *playControlPushButton;
	PlayerWidget * playerWidget;
public:
	explicit PlayerMusicControlWidget( PlayerWidget *player_widget );
};

#endif // PLAYERMUSICCONTROLWIDGET_H_H_HEAD__FILE__
