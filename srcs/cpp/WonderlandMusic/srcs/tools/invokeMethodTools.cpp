#include "invokeMethodTools.h"

#include <qguiapplication.h>
#include <qobjectdefs.h>

namespace invoke {
	static bool method( const InvokeMethodTools::InvokeMethodToolsFunction &function, Qt::ConnectionType type ) {
		bool invokeMethod = QMetaObject::invokeMethod( qApp, [function]( ) {
			function( );
		}, type );
		return invokeMethod;
	}
}

bool InvokeMethodTools::invokeQueuedConnectionMethod( const InvokeMethodToolsFunction &function ) {
	return QMetaObject::invokeMethod( qApp, [function]( ) {
		function( );
	}, Qt::QueuedConnection );
}

bool InvokeMethodTools::invokeAutoConnectionMethod( const InvokeMethodToolsFunction &function ) {
	return QMetaObject::invokeMethod( qApp, [function]( ) {
		function( );
	}, Qt::AutoConnection );
}
bool InvokeMethodTools::invokeDirectConnectionMethod( const InvokeMethodToolsFunction &function ) {
	return QMetaObject::invokeMethod( qApp, [function]( ) {
		function( );
	}, Qt::DirectConnection );
}
bool InvokeMethodTools::invokeBlockingQueuedConnectionMethod( const InvokeMethodToolsFunction &function ) {
	return QMetaObject::invokeMethod( qApp, [function]( ) {
		function( );
	}, Qt::BlockingQueuedConnection );
}
bool InvokeMethodTools::invokeUniqueConnectionMethod( const InvokeMethodToolsFunction &function ) {
	return QMetaObject::invokeMethod( qApp, [function]( ) {
		function( );
	}, Qt::UniqueConnection );
}
bool InvokeMethodTools::invokeSingleShotConnectionMethod( const InvokeMethodToolsFunction &function ) {
	return QMetaObject::invokeMethod( qApp, [function]( ) {
		function( );
	}, Qt::SingleShotConnection );
}
