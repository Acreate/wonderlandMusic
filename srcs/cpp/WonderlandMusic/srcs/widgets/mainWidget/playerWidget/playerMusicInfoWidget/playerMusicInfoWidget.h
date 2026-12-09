#ifndef PLAYERMUSICINFOWIDGET_H_H_HEAD__FILE__
#define PLAYERMUSICINFOWIDGET_H_H_HEAD__FILE__
#include <QWidget>

class QVBoxLayout;
class QHBoxLayout;
class QPushButton;
class PlayerWidget;
class QLabel;

class PlayerMusicInfoWidget : public QWidget {
	Q_OBJECT;

protected:
	QPushButton *musicImagePushButton;
	QLabel *musicTitleLabel;
	QLabel *musicLyricLabel;
	PlayerWidget *playerWidget;
	QHBoxLayout *mainLayout;
	QWidget *infoWidget;
	QVBoxLayout *infoLayout;

public:
	explicit PlayerMusicInfoWidget( PlayerWidget *player_widget );
	~PlayerMusicInfoWidget( ) override;
};

#endif // PLAYERMUSICINFOWIDGET_H_H_HEAD__FILE__
