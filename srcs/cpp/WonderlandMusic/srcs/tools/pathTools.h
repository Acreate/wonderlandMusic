#ifndef PATHTOOLS_H_H_HEAD__FILE__
#define PATHTOOLS_H_H_HEAD__FILE__

class QJsonDocument;
class QByteArray;
class QJsonObject;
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
	/// @brief 从文件中读取 QByteArray
	/// @param result_read 返回 QByteArray
	/// @param read_file_path 读取的文件
	/// @return 失败返回 false
	bool readContents( QByteArray &result_read, const QString &read_file_path );
	/// @brief 写入路径文件 QByteArray
	/// @param write 写入 QByteArray
	/// @param write_file_path 写入的文件
	/// @return 失败返回 false
	bool writeContents( const QByteArray &write, const QString &write_file_path );
	/// @brief 从文件中读取 QJsonObject
	/// @param result_read 返回 QJsonObject
	/// @param read_file_path 读取的文件
	/// @return 失败返回 false
	bool readContents( QJsonObject &result_read, const QString &read_file_path );
	/// @brief 写入路径文件 QJsonObject
	/// @param write 写入 QJsonObject
	/// @param write_file_path 写入的文件
	/// @return 失败返回 false
	bool writeContents( const QJsonObject &write, const QString &write_file_path );
	/// @brief 从文件中读取 QString
	/// @param result_read 返回 QString
	/// @param read_file_path 读取的文件
	/// @return 失败返回 false
	bool readContents( QString &result_read, const QString &read_file_path );
	/// @brief 写入路径文件 QString
	/// @param write 写入 QString
	/// @param write_file_path 写入的文件
	/// @return 失败返回 false
	bool writeContents( const QString &write, const QString &write_file_path );
	/// @brief 从文件中读取 QJsonDocument
	/// @param result_read 返回 QJsonDocument
	/// @param read_file_path 读取的文件
	/// @return 失败返回 false
	bool readContents( QJsonDocument &result_read, const QString &read_file_path );
	/// @brief 写入路径文件 QJsonDocument
	/// @param write 写入 QJsonDocument
	/// @param write_file_path 写入的文件
	/// @return 失败返回 false
	bool writeContents( const QJsonDocument &write, const QString &write_file_path );
}

#endif // PATHTOOLS_H_H_HEAD__FILE__
