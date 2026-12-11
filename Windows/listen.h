#pragma once
#include <WinSock2.h>
namespace Windows {
	void listen
	( _In_ SOCKET s      
	, _In_ int    backlog
	);
}
