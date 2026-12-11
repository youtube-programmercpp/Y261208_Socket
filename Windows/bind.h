#pragma once
#include "socket.h"
namespace Windows {
	auto bind
	( _In_ const sockaddr_in & name
	)->RAII::SOCKET;
}
