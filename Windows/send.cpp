#include "send.h"
#include <system_error>

int Windows::send
( _In_                  SOCKET           s    
, _In_reads_bytes_(len) const void FAR * buf  
, _In_                  int              len  
, _In_                  int              flags
)
{
	if (const auto retval = /*int WSAAPI*/::send
	( /*_In_                  SOCKET           s    */s    
	, /*_In_reads_bytes_(len) const char FAR * buf  */static_cast<const char*>(buf)
	, /*_In_                  int              len  */len  
	, /*_In_                  int              flags*/flags
	); retval == SOCKET_ERROR)
		throw std::system_error(WSAGetLastError(), std::system_category(), _CRT_STRINGIZE(send));
	else
		return retval;

}