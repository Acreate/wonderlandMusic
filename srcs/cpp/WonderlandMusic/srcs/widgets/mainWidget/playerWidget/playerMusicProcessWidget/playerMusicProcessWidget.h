#ifndef PLAYERMUSICPROCESSWIDGET_H_H_HEAD__FILE__
#define PLAYERMUSICPROCESSWIDGET_H_H_HEAD__FILE__
#include <QWidget>

class QHBoxLayout;
class PlayerWidget;
class QProgressBar;
class QLabel;

class PlayerMusicProcessWidget : public QWidget {
	Q_OBJECT;

protected:
	int maximum;
	int minimum;
	QLabel *musicCurrentTimeLabel;
	QProgressBar *musicProcessProcess;
	QLabel *musicDurationTimeLabel;
	PlayerWidget *playerWidget;
	QHBoxLayout *mainLayout;

public:
	explicit PlayerMusicProcessWidget( PlayerWidget *player_widget );
	~PlayerMusicProcessWidget( ) override;
};

#endif // PLAYERMUSICPROCESSWIDGET_H_H_HEAD__FILE__
