#include "WSACleanup.h"
#include <system_error>
void Windows::WSACleanup()
{
	/*int WSAAPI*/
	if (const auto errWSACleanup = ::WSACleanup(/*void*/))
		throw std::system_error(errWSACleanup, std::system_category(), _CRT_STRINGIZE(WSACleanup));
}