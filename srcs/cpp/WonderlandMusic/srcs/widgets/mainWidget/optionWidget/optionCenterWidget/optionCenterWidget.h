#ifndef OPTIONCENTERWIDGET_H_H_HEAD__FILE__
#define OPTIONCENTERWIDGET_H_H_HEAD__FILE__
#include <QWidget>

class OptionWidgetItemWidget;
class OptionWidget;

class OptionCenterWidget : public QWidget {
	Q_OBJECT;
	friend class OptionCenterWidgetTools;

public:
	using OptionWidgetItemWidgetPtrVector = QVector< OptionWidgetItemWidget * >;
	using OptionWidgetItemWidgetPtrVectorSize = OptionWidgetItemWidgetPtrVector::size_type;

protected:
	virtual bool findOptionWidgetItemWidget( OptionWidgetItemWidgetPtrVectorSize &result_index, OptionWidgetItemWidget *option_widget_item_widget );
	virtual bool takeOptionWidgetItemWidget( OptionWidgetItemWidget *option_widget_item_widget );
	virtual bool appendOptionWidgetItemWidget( OptionWidgetItemWidget *option_widget_item_widget );
	virtual bool removeOptionWidgetItemWidget( OptionWidgetItemWidget *option_widget_item_widget );
	virtual void takeClear( );
	virtual void clear( );

private:
	OptionWidget *optionWidget;
	OptionWidgetItemWidgetPtrVector optionWidgetItemWidgets;

public:
	OptionCenterWidget( OptionWidget *option_widget );

protected:
	bool event( QEvent *event ) override;
};

class OptionCenterWidgetTools {
	friend class OptionWidget;
	static bool hasOptionWidgetItemWidget( OptionCenterWidget *option_center_widget, OptionWidgetItemWidget *option_widget_item_widget );
	static bool findOptionWidgetItemWidget( OptionCenterWidget::OptionWidgetItemWidgetPtrVectorSize &result_index, OptionCenterWidget *option_center_widget, OptionWidgetItemWidget *option_widget_item_widget );
	static bool takeOptionWidgetItemWidget( OptionCenterWidget *option_center_widget, OptionWidgetItemWidget *option_widget_item_widget );
	static bool appendOptionWidgetItemWidget( OptionCenterWidget *option_center_widget, OptionWidgetItemWidget *option_widget_item_widget );
	static bool removeOptionWidgetItemWidget( OptionCenterWidget *option_center_widget, OptionWidgetItemWidget *option_widget_item_widget );
	static void takeClear( OptionCenterWidget *option_center_widget );
	static void clear( OptionCenterWidget *option_center_widget );
};
#endif // OPTIONCENTERWIDGET_H_H_HEAD__FILE__
