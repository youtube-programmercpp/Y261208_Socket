#pragma once
#include <WinSock2.h>
#include <ProgrammerCpp.Windows.Cpp20/RAII.unique_obj.h>
namespace Windows {
	namespace RAII {
		typedef ProgrammerCpp::Windows::RAII::closesocket SOCKET;
	}
}
