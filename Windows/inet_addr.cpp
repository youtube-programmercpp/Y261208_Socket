#include "inet_addr.h"
#include <stdexcept>

unsigned long Windows::inet_addr(_In_z_ const char FAR* const cp)
{
#pragma warning(suppress:4996)
	if (const auto a = ::inet_addr(cp); a == INADDR_NONE)
		throw std::runtime_error(_CRT_STRINGIZE(inet_addr) " returned " _CRT_STRINGIZE_(INADDR_NONE));
	else
		return a;
}
