#ifndef INVOKEMETHODTOOLS_H_H_HEAD__FILE__
#define INVOKEMETHODTOOLS_H_H_HEAD__FILE__

#include <functional>

class ApplicationManage;

namespace InvokeMethodTools {
	using InvokeMethodToolsFunction = std::function< void( ) >;
	bool invokeQueuedConnectionMethod( const InvokeMethodToolsFunction &function );
	bool invokeAutoConnectionMethod( const InvokeMethodToolsFunction &function );
	bool invokeDirectConnectionMethod( const InvokeMethodToolsFunction &function );
	bool invokeBlockingQueuedConnectionMethod( const InvokeMethodToolsFunction &function );
	bool invokeUniqueConnectionMethod( const InvokeMethodToolsFunction &function );
	bool invokeSingleShotConnectionMethod( const InvokeMethodToolsFunction &function );
}

#endif // INVOKEMETHODTOOLS_H_H_HEAD__FILE__
