#ifndef OPTIONWIDGETITEM_H_H_HEAD__FILE__
#define OPTIONWIDGETITEM_H_H_HEAD__FILE__
#include <QObject>

class OptionWidgetItemButton;
class OptionWidgetItemWidget;
class QPushButton;
class OptionWidget;

class OptionWidgetItem : public QObject {
	Q_OBJECT;
	friend class OptionWidgetItemWidgetTools;
	friend class OptionWidgetItemButtonTools;
	friend class OptionWidgetTools;

private:
	OptionWidgetItemWidget *optionWidgetItemWidget;
	OptionWidgetItemButton *optionWidgetItemButton;

	OptionWidget *optionWidget;

protected:
	virtual bool setOptionWidgetItemWidget( OptionWidgetItemWidget *option_widget_item_widget );
	virtual bool setOptionWidgetItemButton( OptionWidgetItemButton *option_widget_item_button );
	virtual bool showItem( ) = 0;
	virtual bool hideItem( ) = 0;
	virtual OptionWidget * getOptionWidget( ) const;
	virtual OptionWidgetItemWidget * getOptionWidgetItemWidget( ) const;
	virtual OptionWidgetItemButton * getOptionWidgetItemButton( ) const;

public:
	OptionWidgetItem( OptionWidget *parent );
};

class OptionWidgetItemWidgetTools {
	friend class OptionWidgetItemWidget;
	static bool setOptionWidgetItemWidget( OptionWidgetItem *option_widget_item, OptionWidgetItemWidget *option_widget_item_widget );
};

class OptionWidgetItemButtonTools {
	friend class OptionWidgetItemButton;
	static bool setOptionWidgetItemButton( OptionWidgetItem *option_widget_item, OptionWidgetItemButton *option_widget_item_button );
};

class OptionWidgetTools {
	friend class OptionWidget;
	static bool showItem( OptionWidgetItem *show_option_widget_item );
	static bool hideItem( OptionWidgetItem *hide_option_widget_item );
	static OptionWidgetItemWidget * getOptionWidgetItemWidget( OptionWidgetItem *option_widget_item );
	static OptionWidgetItemButton * getOptionWidgetItemButton( OptionWidgetItem *option_widget_item );
};
#endif // OPTIONWIDGETITEM_H_H_HEAD__FILE__
