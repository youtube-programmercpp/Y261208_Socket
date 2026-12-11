#include "listen.h"
#include <system_error>

void Windows::listen
( _In_ SOCKET s      
, _In_ int    backlog
)
{
	if (/*int WSAAPI*/::listen
	( /*_In_ SOCKET s      */s      
	, /*_In_ int    backlog*/backlog
	) == SOCKET_ERROR)
		throw std::system_error(WSAGetLastError(), std::system_category(), _CRT_STRINGIZE(listen));
}
