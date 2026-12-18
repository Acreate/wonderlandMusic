#ifndef PLAYERWIDGET_H_H_HEAD__FILE__
#define PLAYERWIDGET_H_H_HEAD__FILE__
#include <QWidget>

class QHBoxLayout;
class PlayerOptionWidget;
class PlayerMusicControlWidget;
class PlayerMusicProcessWidget;
class PlayerMusicInfoWidget;
class QPushButton;
class QProcess;
class MainWidget;
class LayerWidget;

class PlayerWidget : public QWidget {
	Q_OBJECT;

protected:
	MainWidget *mainWidget;
	PlayerMusicInfoWidget *playerMusicInfoWidget;
	PlayerMusicProcessWidget *playerMusicProcessWidget;
	PlayerMusicControlWidget *playerMusicControlWidget;
	PlayerOptionWidget *playerOptionWidget;
	QHBoxLayout *mainLayout;

public:
	PlayerWidget( MainWidget *main_widget );
	~PlayerWidget( ) override;
	virtual bool isExpand( ) const;
	virtual bool optionExpand( );
	virtual bool optionCollapse( );

protected:
	bool event( QEvent *event ) override;
};

#endif // PLAYERWIDGET_H_H_HEAD__FILE__
