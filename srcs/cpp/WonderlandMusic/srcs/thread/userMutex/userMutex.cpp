#include "userMutex.h"

#include <mutex>
#include <qstring.h>
#include <QDebug>
#include <source_location>

#include "../../tools/sourceLocationTools.h"

void UserMutex::out_debug_info( ) const {
	QString source_file = "源文件";
	QString source_function = "源函数";
	QString source_line = "源行号";

	QString trylockError = "锁异常";
	QString lastTrylock = "最后一次尝试锁";
	QString lastLock = "最后一次解锁";
	QString lastUnlock = "最后一次锁";

	QStringList messageString;

	messageString << trylockError << " || " << "\n\t" << lastTrylock << "\t->";
	QString file;
	QString line;
	QString fun;
	SourceLocationTools::formatSourceFilePath( file, fun, line, *trylockSourceLocation );
	if( file.isEmpty( ) == false )
		messageString << "\n\t\t" << source_file << " : " << file;
	if( fun.isEmpty( ) == false )
		messageString << "\n\t\t" << source_function << " : " << fun;
	if( line.isEmpty( ) == false )
		messageString << "\n\t\t" << source_line << " : " << line;
	messageString << "\n\t" << lastLock << "\t->";
	SourceLocationTools::formatSourceFilePath( file, fun, line, *lockSourceLocation );

	if( file.isEmpty( ) == false )
		messageString << "\n\t\t" << source_file << " : " << file;
	if( fun.isEmpty( ) == false )
		messageString << "\n\t\t" << source_function << " : " << fun;
	if( line.isEmpty( ) == false )
		messageString << "\n\t\t" << source_line << " : " << line;
	messageString << "\n\t" << lastUnlock << "\t->";
	SourceLocationTools::formatSourceFilePath( file, fun, line, *unlockSourceLocation );

	if( file.isEmpty( ) == false )
		messageString << "\n\t\t" << source_file << " : " << file;
	if( fun.isEmpty( ) == false )
		messageString << "\n\t\t" << source_function << " : " << fun;
	if( line.isEmpty( ) == false )
		messageString << "\n\t\t" << source_line << " : " << line;
	qDebug( ) << messageString.join( "" ).toStdString( ).c_str( );
}

UserMutex::UserMutex( ) {
	mutexCorPtr = new std::mutex;
	trylockSourceLocation = new std::source_location;
	lockSourceLocation = new std::source_location;
	unlockSourceLocation = new std::source_location;
}

bool UserMutex::tryLock( const std::source_location &source_location ) const {
	return tryLock( mutexCorPtr, source_location );
}

bool UserMutex::lock( const std::source_location &source_location ) const {
	return lock( mutexCorPtr, source_location );
}

bool UserMutex::unlock( const std::source_location &source_location ) const {
	return unlock( mutexCorPtr, source_location );
}

UserMutex::LockGuard UserMutex::getLockGuard( ) const {
	return getLockGuard( mutexCorPtr );
}

UserMutex::~UserMutex( ) {
	decltype(mutexCorPtr) ptr = mutexCorPtr;
	mutexCorPtr = nullptr;
	if( tryLock( ptr ) == false )
		unlock( ptr );
	delete ptr;
	delete trylockSourceLocation;
	delete lockSourceLocation;
	delete unlockSourceLocation;
}

bool UserMutex::tryLock( std::mutex *mutex_cor_ptr, const std::source_location &source_location ) const {
	if( mutex_cor_ptr == nullptr )
		return false;
	bool tryLock;
	try {
		tryLock = mutex_cor_ptr->try_lock( );
	} catch( ... ) {
		out_debug_info( );
		//tryLock = false;
		_STD _Throw_Cpp_error( std::_RESOURCE_DEADLOCK_WOULD_OCCUR );
	}
	*trylockSourceLocation = source_location;
	return tryLock;
}

bool UserMutex::lock( std::mutex *mutex_cor_ptr, const std::source_location &source_location ) const {
	if( mutex_cor_ptr == nullptr )
		return false;

	bool tryLock;
	try {
		mutex_cor_ptr->lock( );
		tryLock = true;
	} catch( ... ) {
		out_debug_info( );
		//tryLock = false;
		_STD _Throw_Cpp_error( std::_RESOURCE_DEADLOCK_WOULD_OCCUR );
	}
	*lockSourceLocation = source_location;
	return tryLock;
}

bool UserMutex::unlock( std::mutex *mutex_cor_ptr, const std::source_location &source_location ) const {
	if( mutex_cor_ptr == nullptr )
		return false;
	bool tryLock;
	try {
		if( mutex_cor_ptr->try_lock( ) ) {
			out_debug_info( );
			//tryLock = false;
			_STD _Throw_Cpp_error( std::_RESOURCE_DEADLOCK_WOULD_OCCUR );
		}
		mutex_cor_ptr->unlock( );
		tryLock = true;
	} catch( ... ) {
		out_debug_info( );
		//tryLock = false;
		_STD _Throw_Cpp_error( std::_RESOURCE_DEADLOCK_WOULD_OCCUR );
	}
	*unlockSourceLocation = source_location;
	return tryLock;
}

UserMutex::LockGuard UserMutex::getLockGuard( std::mutex *mutex_cor_ptr ) const {
	LockGuard lockGuard( new std::lock_guard< std::mutex >( *mutex_cor_ptr ) );
	return lockGuard;
}
