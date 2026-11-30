#ifndef PATHTOOLS_H_H_HEAD__FILE__
#define PATHTOOLS_H_H_HEAD__FILE__

class QString;

/// @brief 路径工具
namespace pathTools {
	/// @brief 创建指定的目录
	/// @param create_dir_path 创建目录的路径
	/// @return 失败返回 false
	bool createPathDir( const QString &create_dir_path );
	/// @brief 创建指定的文件
	/// @param create_file_path 创建文件的路径
	/// @return 失败返回 false
	bool createPathFile( const QString &create_file_path );
	/// @brief 删除指定目录
	/// @param remove_dir_path 删除指定路径目录
	/// @return 失败返回 false
	bool removePathDir( const QString &remove_dir_path );
	/// @brief 删除指定文件
	/// @param remove_file_path 删除指定路径文件
	/// @return 失败返回 false
	bool removePathFile( const QString &remove_file_path );
}

#endif // PATHTOOLS_H_H_HEAD__FILE__
