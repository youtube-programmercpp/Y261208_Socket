#include "WSAStartup.h"
#include <system_error>

void Windows::WSAStartup(_In_ WORD const wVersionRequested)
{
	WSADATA WSAData;
	if (const auto errWSAStartup = /*_Must_inspect_result_ int WSAAPI*/::WSAStartup
	( /*_In_  WORD      wVersionRequested*/wVersionRequested
	, /*_Out_ LPWSADATA lpWSAData        */&WSAData
	))
		throw std::system_error(errWSAStartup, std::system_category(), _CRT_STRINGIZE(WSAStartup));
}
