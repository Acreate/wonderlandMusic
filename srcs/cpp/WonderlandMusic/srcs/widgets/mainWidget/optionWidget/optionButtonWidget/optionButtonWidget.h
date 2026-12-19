#ifndef OPTIONBUTTONWIDGET_H_H_HEAD__FILE__
#define OPTIONBUTTONWIDGET_H_H_HEAD__FILE__
#include <QWidget>

class OptionWidgetItemButton;
class OptionWidget;

class OptionButtonWidget : public QWidget {
	Q_OBJECT;
	friend class OptionButtonWidgetTools;

public:
	using OptionWidgetItemButtonPtrVector = QVector< OptionWidgetItemButton * >;
	using OptionWidgetItemButtonPtrSize = OptionWidgetItemButtonPtrVector::size_type;

protected:
	virtual bool findButtonWidget( OptionWidgetItemButtonPtrSize &result_index, OptionWidgetItemButton *option_widget_item_button );
	virtual bool takeButtonWidget( OptionWidgetItemButton *option_widget_item_button );
	virtual bool appendButtonWidget( OptionWidgetItemButton *option_widget_item_button );
	virtual bool removeButtonWidget( OptionWidgetItemButton *option_widget_item_button );
	virtual void takeClear( );
	virtual void clear( );

private:
	OptionWidget *optionWidget;
	OptionWidgetItemButtonPtrVector optionWidgetItemButtonVector;

public:
	OptionButtonWidget( OptionWidget *option_widget );

protected:
	bool event( QEvent *event ) override;
};

class OptionButtonWidgetTools {
	friend class OptionWidget;
	static bool hasButtonWidget( OptionButtonWidget *option_button_widget, OptionWidgetItemButton *option_widget_item_button );
	static bool findButtonWidget( OptionButtonWidget::OptionWidgetItemButtonPtrSize &result_index, OptionButtonWidget *option_button_widget, OptionWidgetItemButton *option_widget_item_button );
	static bool takeButtonWidget( OptionButtonWidget *option_button_widget, OptionWidgetItemButton *option_widget_item_button );
	static bool appendButtonWidget( OptionButtonWidget *option_button_widget, OptionWidgetItemButton *option_widget_item_button );
	static bool removeButtonWidget( OptionButtonWidget *option_button_widget, OptionWidgetItemButton *option_widget_item_button );
	static void takeClear( OptionButtonWidget *option_button_widget );
	static void clear( OptionButtonWidget *option_button_widget );
};

#endif // OPTIONBUTTONWIDGET_H_H_HEAD__FILE__
