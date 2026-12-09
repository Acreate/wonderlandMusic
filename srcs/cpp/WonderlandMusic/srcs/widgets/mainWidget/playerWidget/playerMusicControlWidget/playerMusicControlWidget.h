#ifndef PLAYERMUSICCONTROLWIDGET_H_H_HEAD__FILE__
#define PLAYERMUSICCONTROLWIDGET_H_H_HEAD__FILE__
#include <QWidget>

class QHBoxLayout;
class PlayerWidget;
class QPushButton;

class PlayerMusicControlWidget : public QWidget {
	Q_OBJECT;
	friend class PlayerMusicControlWidgeTools;

public:
	QPushButton *musicPreviousPushButton;
	QPushButton *musicNextPushButton;
	QPushButton *playControlPushButton;
	QIcon *playControlStartIcon;
	QIcon *playControlPauseIcon;
	QHBoxLayout *mainLayout;
	PlayerWidget *playerWidget;
	bool playerTag;

public:
	explicit PlayerMusicControlWidget( PlayerWidget *player_widget );
	~PlayerMusicControlWidget( ) override;
	virtual bool isPlayer( ) const;

protected:
	virtual bool setPlayCurrentMusic( );
	virtual bool setPauseCurrentMusic( );
Q_SIGNALS:
	void player( );
	void pause( );
	void next( );
	void previous( );
};

class PlayerMusicControlWidgeTools {
	friend class PlayerWidget;
	static bool setPlayerToCurrentPlayerStatus( PlayerMusicControlWidget *player_music_control_widget );
	static bool setPlayerToCurrentPauseStatus( PlayerMusicControlWidget *player_music_control_widget );
};
#endif // PLAYERMUSICCONTROLWIDGET_H_H_HEAD__FILE__
