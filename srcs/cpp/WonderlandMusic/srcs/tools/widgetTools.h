#ifndef WIDGETTOOLS_H_H_HEAD__FILE__
#define WIDGETTOOLS_H_H_HEAD__FILE__
#include <vector>

class QString;
class QMenu;
class QWidget;
class QPoint;

/// @brief 组件工具
namespace widgetTools {
	/// @brief 指定一个坐标点作为窗口的中心，实现以中心点方式移动组件
	/// @param target_pos 配置的中心点
	/// @param move_source_widget 配置的组件
	void moveWidgetToCenterPos( const QPoint &target_pos, QWidget *move_source_widget );
	/// @brief 使用源组件的中心点作为配置窗口的中心，实现组件中心点方式移动组件
	/// @param target_widget_pos 源组件
	/// @param move_source_widget 配置组件
	void moveWidgetToCenterPos( const QWidget *target_widget_pos, QWidget *move_source_widget );
	/// @brief 计算一个合适的菜单显示位置
	/// @param suggestion_show_pos 建议显示位置
	/// @param org_pos 原始的菜单位置
	/// @param calculation_menu 显示的菜单
	/// @return 失败返回 false
	bool getMenuSuggestionShowMenuPos( QPoint &suggestion_show_pos, const QPoint &org_pos, QMenu *calculation_menu );
	/// @brief 显示一个文件列表选择窗口
	/// @param result_select_file 返回的选择列表
	/// @param select_default_dir_path 显示的选择的初始文件路径
	/// @param parent 父窗口
	/// @param title_text 窗口标题
	/// @param filter 过滤文件公式
	/// @return 失败返回 false
	bool showMultipleSelectFileDialog( std::vector< QString > &result_select_file, const QString &select_default_dir_path, QWidget *parent, const QString &title_text, const QString &filter );
	/// @brief 显示一个文件夹选择窗口
	/// @param result_select_file 返回的选择列表
	/// @param select_default_dir_path 显示的选择初始路径
	/// @param parent 父窗口
	/// @param title_text 窗口标题
	/// @return 失败返回 false
	bool showMultipleSelectDirDialog( std::vector< QString > &result_select_file, const QString &select_default_dir_path, QWidget *parent, const QString &title_text );
}

#endif // WIDGETTOOLS_H_H_HEAD__FILE__
