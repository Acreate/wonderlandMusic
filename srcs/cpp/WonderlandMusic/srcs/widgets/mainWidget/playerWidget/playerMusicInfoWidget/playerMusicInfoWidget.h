#ifndef PLAYERMUSICINFOWIDGET_H_H_HEAD__FILE__
#define PLAYERMUSICINFOWIDGET_H_H_HEAD__FILE__
#include <QWidget>

class PlayerWidget;
class QLabel;

class PlayerMusicInfoWidget : public QWidget{
	Q_OBJECT;
protected:
	QLabel *musicImageLabel;
	QLabel *musicTitleLabel;
	QLabel *musicLyricLabel;
	PlayerWidget* playerWidget;
public:
	explicit PlayerMusicInfoWidget( PlayerWidget *player_widget );
};

#endif // PLAYERMUSICINFOWIDGET_H_H_HEAD__FILE__
