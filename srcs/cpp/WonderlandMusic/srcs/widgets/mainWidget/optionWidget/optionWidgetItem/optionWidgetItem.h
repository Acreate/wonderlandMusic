#ifndef OPTIONWIDGETITEM_H_H_HEAD__FILE__
#define OPTIONWIDGETITEM_H_H_HEAD__FILE__

class QString;
class QWidget;
class QImage;
class OptionWidget;

class OptionWidgetItem {
private:
	OptionWidget *optionWidget;
	QImage *icoImage;
	QString *text;

public:
	OptionWidgetItem( OptionWidget *parent, const QImage &ico_image, const QString &text );
	virtual ~OptionWidgetItem( );
	virtual const QImage & getButtonIco( ) const = 0;
	virtual const QString & getButtonText( ) const = 0;
	virtual QWidget * toQWidget( ) = 0;
	virtual bool isItemShow( ) const;
	virtual bool showItem( );
	virtual bool hideItem( );
};

#endif // OPTIONWIDGETITEM_H_H_HEAD__FILE__
