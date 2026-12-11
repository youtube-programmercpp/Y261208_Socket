#pragma once
#include <WinSock2.h>
namespace Windows {
	int send
	( _In_                  SOCKET           s    
	, _In_reads_bytes_(len) const void FAR * buf  
	, _In_                  int              len  
	, _In_                  int              flags
	);
}
