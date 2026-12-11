#pragma once
#include "RAII.SOCKET.h"
#include <tuple>
#include <WinSock2.h>
namespace Windows {
	auto accept
	( _In_                         SOCKET s      
	, _Out_writes_bytes_(*addrlen) void*  addr   
	, _In_                         int    addrlen
	)->RAII::SOCKET;
	template<class T>
	requires
	(  std::is_same_v<T, sockaddr_in > 
	|| std::is_same_v<T, struct ::sockaddr_in6>
	)
	auto accept
	( _In_ SOCKET const s
	)-> std::tuple<RAII::SOCKET, T>
	{
		T addr;
		auto retval = accept
		( /*_In_                         SOCKET s      */s
		, /*_Out_writes_bytes_(*addrlen) void*  addr   */&addr
		, /*_In_                         int    addrlen*/sizeof addr
		);
		return { std::move(retval), addr};
	}
}
