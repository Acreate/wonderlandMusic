#ifndef PLAYERMUSICPROCESSWIDGET_H_H_HEAD__FILE__
#define PLAYERMUSICPROCESSWIDGET_H_H_HEAD__FILE__
#include <QWidget>

class PlayerWidget;
class QProcess;
class QLabel;

class PlayerMusicProcessWidget : public QWidget{
	Q_OBJECT;
protected:
	QLabel *musicCurrentTimeLabel;
	QProcess *musicProcessProcess;
	QLabel *musicDurationTimeLabel;
	PlayerWidget* playerWidget;
public:
	explicit PlayerMusicProcessWidget( PlayerWidget *player_widget );
};

#endif // PLAYERMUSICPROCESSWIDGET_H_H_HEAD__FILE__
