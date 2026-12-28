#ifndef OPTIONWIDGET_H_H_HEAD__FILE__
#define OPTIONWIDGET_H_H_HEAD__FILE__
#include <QWidget>

class QVBoxLayout;
class OptionWidgetItem;
class MainWidget;

class OptionWidget : public QWidget {
	Q_OBJECT;

protected:
	using OptionWidgetItemPtrList = QList< OptionWidgetItem * >;
	using OptionWidgetItemPtrListSize = OptionWidgetItemPtrList::size_type;
	MainWidget *mainWidget;
	OptionWidgetItemPtrList optionWidgetItemList;
	OptionWidgetItem *currentOptionWidgetItem;
	bool resizeUpdateWidget;
	int buttonHeight;
	int buttonWidth;
	int buttonSpacing;
	int buttonStartSpace;
	int buttonLastSpace;
	QSize *currentWidgetSize;
	QImage *buttonVectorImage;

protected:
	virtual bool findItem( OptionWidgetItemPtrListSize &result_index, OptionWidgetItem *request_option_widget_item );
	virtual bool updateLayoutWidget( );
	virtual bool updateButtonWidget( );
	virtual bool renderButtonWidget( );

public:
	OptionWidget( MainWidget *main_widget );

	virtual bool requestShow( OptionWidgetItem *request_option_widget_item );
	virtual bool requestHide( OptionWidgetItem *request_option_widget_item );

	virtual bool appendItem( OptionWidgetItem *option_widget_item );
	virtual bool removeItem( OptionWidgetItem *option_widget_item );
	virtual bool takeItem( OptionWidgetItem *option_widget_item );
	virtual OptionWidgetItem * getCurrentOptionWidgetItem( ) const;

protected:
	bool event( QEvent *event ) override;
};

#endif // OPTIONWIDGET_H_H_HEAD__FILE__
