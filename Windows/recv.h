#pragma once
#include <WinSock2.h>
namespace Windows {
	int recv
	( _In_                                                          SOCKET    s    
	, _Out_writes_bytes_to_(len, return) __out_data_source(NETWORK) void FAR* buf  
	, _In_                                                          int       len  
	, _In_                                                          int       flags
	);
}
