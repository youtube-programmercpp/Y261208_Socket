#include "socket.h"
#include <system_error>

auto Windows::socket
( _In_ int af      
, _In_ int type    
, _In_ int protocol
) -> RAII::SOCKET
{
	if (const auto s = ::socket
	( /*_In_ int af      */af      
	, /*_In_ int type    */type    
	, /*_In_ int protocol*/protocol
	); s == INVALID_SOCKET)
		throw std::system_error(WSAGetLastError(), std::system_category(), _CRT_STRINGIZE(socket));
	else
		return s;
}
