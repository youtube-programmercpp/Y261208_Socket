#include "connect.h"
#include <system_error>

auto Windows::connect(_In_ const ::sockaddr_in & name) -> RAII::SOCKET
{
	auto s = Windows::socket
	( /*_In_ int af      */AF_INET
	, /*_In_ int type    */SOCK_STREAM
	, /*_In_ int protocol*/IPPROTO_TCP
	);
	if (::connect
	( /*_In_                      SOCKET                     s      */s.get()
	, /*_In_reads_bytes_(namelen) const struct sockaddr FAR* name   */reinterpret_cast<const ::sockaddr*>(&name)
	, /*_In_                      int                        namelen*/sizeof name
	) == SOCKET_ERROR)
		throw std::system_error(WSAGetLastError(), std::system_category(), _CRT_STRINGIZE(connect));
	else
		return s;
}
