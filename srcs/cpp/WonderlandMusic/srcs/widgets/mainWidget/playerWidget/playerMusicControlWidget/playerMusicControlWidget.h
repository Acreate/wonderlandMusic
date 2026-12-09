#ifndef PLAYERMUSICCONTROLWIDGET_H_H_HEAD__FILE__
#define PLAYERMUSICCONTROLWIDGET_H_H_HEAD__FILE__
#include <QWidget>

class QHBoxLayout;
class PlayerWidget;
class QPushButton;

class PlayerMusicControlWidget : public QWidget {
	Q_OBJECT;

public:
	QPushButton *musicPreviousPushButton;
	QPushButton *musicNextPushButton;
	QPushButton *playControlPushButton;
	QIcon *playControlStartIcon;
	QIcon *playControlPauseIcon;
	QHBoxLayout *mainLayout;
	PlayerWidget *playerWidget;

public:
	explicit PlayerMusicControlWidget( PlayerWidget *player_widget );
	~PlayerMusicControlWidget( ) override;
	virtual bool nextMusic( );
	virtual bool previousMusic( );
	virtual bool playCurrentMusic( );
	virtual bool pauseCurrentMusic( );
};

#endif // PLAYERMUSICCONTROLWIDGET_H_H_HEAD__FILE__
