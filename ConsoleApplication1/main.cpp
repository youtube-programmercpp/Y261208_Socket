#include "../Windows/WSAStartup.h"
#include "../Windows/WSACleanup.h"
#include "../Windows/inet_addr.h"
#include <functional>
#include <exception>
#include <iostream>

void Server
( _In_ USHORT  sin_port
);
void Client
( _In_ USHORT  sin_port 
, _In_ IN_ADDR sin_addr 
);
void run(_In_ const std::function<void(_In_ USHORT const sin_port)>& fn)
{
	// 1. Winsock の初期化
	Windows::WSAStartup(MAKEWORD(2, 2));
	fn(htons(54000U));
	// 7. Winsock の終了処理(正常終了時のみ・fnが例外を投入した時は省略する)
	Windows::WSACleanup();
}
int main(int argc, char* argv[])
try {
	switch (argc) {
	case 1:
		run([](_In_ USHORT const sin_port)
			{
				Server
				( /*_In_ USHORT  sin_port*/sin_port
				);
			});
		return EXIT_SUCCESS;
	case 2:
		run([&](_In_ USHORT const sin_port)
			{
				Client
				( /*_In_ USHORT      sin_port*/sin_port
				, /*_In_ IN_ADDR     sin_addr*/{ .S_un = { .S_addr = Windows::inet_addr(argv[1])}}
				);
			});
		return EXIT_SUCCESS;
	default:
		throw std::runtime_error(std::string("Usage: ") + argv[0] + " [server_address]" );
	}
}
catch (const std::exception& e) {
	OutputDebugStringA(e.what());
	OutputDebugStringA("\n");
	std::cerr << e.what() << '\n';
	return EXIT_FAILURE;
}
