#include <winsock2.h>
#include <ProgrammerCpp.Windows.Cpp20/RAII.unique_obj.h>
#include <system_error>
#include <ws2tcpip.h>
#include <iostream>

#pragma comment(lib, "ws2_32.lib")

auto Connect
( _In_ PCSTR          const pszAddrString
, _In_ unsigned short const port_number  
)
{
	// 2. ソケットの作成 (IPv4, TCP)
	ProgrammerCpp::Windows::RAII::closesocket sock{ socket(AF_INET, SOCK_STREAM, IPPROTO_TCP) };
	if (!sock)
		throw std::system_error(WSAGetLastError(), std::system_category(), _CRT_STRINGIZE(socket));

	// 3. 接続先サーバーの設定
	sockaddr_in serverAddr
	{ /*ADDRESS_FAMILY sin_family   ;*/AF_INET
	, /*USHORT         sin_port     ;*/htons(port_number)
	, /*IN_ADDR        sin_addr     ;*/[pszAddrString]()
		{
			IN_ADDR buf;
			// 文字列のIPアドレスをバイナリ形式に変換 (inet_addr の代わりに使用)
			if (/*INT WSAAPI*/inet_pton
			( /*_In_                                                           INT   Family       */AF_INET
			, /*_In_                                                           PCSTR pszAddrString*/pszAddrString
			, /*_When_(Family == AF_INET, _Out_writes_bytes_(sizeof(IN_ADDR))) PVOID pAddrBuf     */&buf
			) == -1)
				throw std::system_error(WSAGetLastError(), std::system_category(), _CRT_STRINGIZE(inet_pton));
			else
				return buf;
		}()
	, /*CHAR           sin_zero  [8];*/{}
	};

	// 4. サーバーへ接続
	if (connect(sock.get(), (sockaddr*)&serverAddr, sizeof serverAddr) == SOCKET_ERROR)
		throw std::system_error(WSAGetLastError(), std::system_category(), _CRT_STRINGIZE(Connection));
	std::cout << "Connected to server!" << std::endl;
	return sock;
}
auto Send(auto&& sock )
{
	// 5. データの送信
	static const char message[] = "Hello from Windows Client!";
	const auto cbSent = send(sock.get(), message, sizeof message - sizeof "", 0);
	if (cbSent == SOCKET_ERROR)
		throw std::system_error(WSAGetLastError(), std::system_category(), _CRT_STRINGIZE(send));
	return std::move(sock);
}
auto Receive(auto&& sock)
{
	// 6. サーバーからの応答を受信
	char buffer[1024];
	const auto bytesReceived = recv(sock.get(), buffer, sizeof buffer, 0);
	if (bytesReceived == SOCKET_ERROR)
		throw std::system_error(WSAGetLastError(), std::system_category(), _CRT_STRINGIZE(recv));
	else
		(std::cout << "Server reply: ").write(buffer, static_cast<unsigned>(bytesReceived)) << std::endl;
	return std::move(sock);
}
int main()
try {
	// 1. Winsock の初期化
	WSADATA wsaData;
	if (const auto errWSAStartup = WSAStartup(MAKEWORD(2, 2), &wsaData))
		throw std::system_error(errWSAStartup, std::system_category(), _CRT_STRINGIZE(WSAStartup));

	Receive(Send(Connect("127.0.0.1", 54000U)));

	// 7. Winsock の終了処理
	WSACleanup();

	return 0;
}
catch (const std::exception& e) {
	OutputDebugStringA(e.what());
	OutputDebugStringA("\n");
	std::cerr << e.what() << '\n';
}
