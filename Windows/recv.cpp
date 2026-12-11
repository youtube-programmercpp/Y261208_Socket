#include "recv.h"
#include <system_error>

int Windows::recv
( _In_                                                          SOCKET    const s    
, _Out_writes_bytes_to_(len, return) __out_data_source(NETWORK) void FAR* const buf  
, _In_                                                          int       const len  
, _In_                                                          int       const flags
)
{
	if (const auto retval = /*int WSAAPI*/::recv
	( /*_In_                                                          SOCKET     s    */s    
	, /*_Out_writes_bytes_to_(len, return) __out_data_source(NETWORK) char FAR * buf  */static_cast<char*>(buf)
	, /*_In_                                                          int        len  */len  
	, /*_In_                                                          int        flags*/flags
	); retval == SOCKET_ERROR)
		throw std::system_error(WSAGetLastError(), std::system_category(), _CRT_STRINGIZE(recv));
	else
		return retval;

}
