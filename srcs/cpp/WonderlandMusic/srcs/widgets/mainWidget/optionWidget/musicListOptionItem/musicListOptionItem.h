#ifndef MUSICLISTOPTIONITEM_H_H_HEAD__FILE__
#define MUSICLISTOPTIONITEM_H_H_HEAD__FILE__
#include <QWidget>

#include "../optionWidgetItem/optionWidgetItem.h"

class MusicListOptionItem : public QWidget, public OptionWidgetItem {
	Q_OBJECT;

public:
	MusicListOptionItem( OptionWidget *parent );

	QWidget * toQWidget( ) override;

protected:
};

#endif // MUSICLISTOPTIONITEM_H_H_HEAD__FILE__
