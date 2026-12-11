#pragma once
#include "RAII.SOCKET.h"
namespace Windows {
	auto socket
	( _In_ int af      
	, _In_ int type    
	, _In_ int protocol
	) -> RAII::SOCKET;
}
