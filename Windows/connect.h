#pragma once
#include "socket.h"
namespace Windows {
	auto connect
	( _In_ const sockaddr_in & name
	) -> RAII::SOCKET;
}
