#include "accept.h"
#include <system_error>
#include <stdexcept>

auto Windows::accept
( _In_                         SOCKET const s      
, _Out_writes_bytes_(*addrlen) void*  const addr   
, _In_                         int          addrlen
) -> RAII::SOCKET
{
	const auto original_addrlen = addrlen;
	if (const auto retval = /*_Must_inspect_result_ SOCKET WSAAPI*/::accept
	( /*_In_                             SOCKET                s      */s      
	, /*_Out_writes_bytes_opt_(*addrlen) struct sockaddr FAR * addr   */static_cast<sockaddr*>(addr)
	, /*_Inout_opt_                      int FAR *             addrlen*/&addrlen
	); retval == INVALID_SOCKET)
		throw std::system_error(WSAGetLastError(), std::system_category(), _CRT_STRINGIZE(accept));
	else if (original_addrlen == addrlen)
		return retval;
	else {
		closesocket(retval);
		throw std::runtime_error(_CRT_STRINGIZE(accept) " returned an unexpected namelen value.");
	}
}
