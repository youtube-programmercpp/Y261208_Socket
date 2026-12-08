#include <winsock2.h>
#include <ProgrammerCpp.Windows.Cpp20/RAII.unique_obj.h>
#include <ws2tcpip.h>
#include <iostream>

// Visual Studio でビルドする場合、Ws2_32.lib をリンクする
#pragma comment(lib, "ws2_32.lib")
#include <system_error>

ProgrammerCpp::Windows::RAII::closesocket Listen()
{
	// 2. ソケットの作成 (IPv4, TCP)
	ProgrammerCpp::Windows::RAII::closesocket listenSocket{ socket(AF_INET, SOCK_STREAM, IPPROTO_TCP) };
	if (!listenSocket)
		throw std::system_error(WSAGetLastError(), std::system_category(), _CRT_STRINGIZE(socket));

	// 3. サーバーアドレス・ポートの設定
	sockaddr_in serverAddr
	{ /*ADDRESS_FAMILY sin_family    ;*/AF_INET
	, /*USHORT         sin_port      ;*/htons(54000)// ポート番号 54000
	, /*IN_ADDR        sin_addr      ;*/{ .S_un = { .S_addr = INADDR_ANY } }// すべてのネットワークインターフェースで待ち受け
	, /*CHAR           sin_zero   [8];*/{}
	};

	// 4. バインド (ソケットにIPとポートを紐付け)
	if (bind(listenSocket.get(), (sockaddr*)&serverAddr, sizeof serverAddr) == SOCKET_ERROR)
		throw std::system_error(WSAGetLastError(), std::system_category(), _CRT_STRINGIZE(bind));

	// 5. リッスン開始 (接続待ち状態にする)
	if (listen(listenSocket.get(), SOMAXCONN) == SOCKET_ERROR)
		throw std::system_error(WSAGetLastError(), std::system_category(), _CRT_STRINGIZE(listen));

	std::cout << "Server is listening on port 54000..." << std::endl;
	return listenSocket;
}
void Communicate()
{
	// 6. クライアントからの接続を受け入れる (接続があるまでブロック)
	sockaddr_in clientAddr;
	int clientAddrSize = sizeof clientAddr;
	const ProgrammerCpp::Windows::RAII::closesocket clientSocket{ accept(Listen().get(), (sockaddr*)&clientAddr, &clientAddrSize)};
	if (!clientSocket)
		throw std::system_error(WSAGetLastError(), std::system_category(), _CRT_STRINGIZE(accept));
	
	char clientIp[INET_ADDRSTRLEN];
	inet_ntop(AF_INET, &clientAddr.sin_addr, clientIp, INET_ADDRSTRLEN);
	std::cout << "Client connected from " << clientIp << std::endl;

	// 7. データの送受信
	char buffer[1024];
	const auto bytesReceived = recv(clientSocket.get(), buffer, sizeof buffer, 0);
	if (bytesReceived == SOCKET_ERROR)
		throw std::system_error(WSAGetLastError(), std::system_category(), _CRT_STRINGIZE(recv));
	if (bytesReceived) {
		(std::cout << "Received: ").write(buffer, static_cast<unsigned>(bytesReceived)) << std::endl;
		// クライアントへ返信
		static const char reply[] = "Message received by server!";
		const auto bytesSent = send(clientSocket.get(), reply, sizeof reply - sizeof "", 0);
		if (bytesSent == SOCKET_ERROR)
			throw std::system_error(WSAGetLastError(), std::system_category(), _CRT_STRINGIZE(send));
	}

}
int main()
try {
	// 1. Winsock の初期化
	if (WSADATA wsaData; const auto errWSAStartup = WSAStartup(MAKEWORD(2, 2), &wsaData))
		throw std::system_error(errWSAStartup, std::system_category(), _CRT_STRINGIZE(WSAStartup));
	Communicate();
	// 8. Winsock の終了処理
	//正常終了の時だけにする。異常終了の時はWSACleanupの呼び出しを避けるものとする。
	if (const auto errWSACleanup = WSACleanup())
		throw std::system_error(errWSACleanup, std::system_category(), _CRT_STRINGIZE(WSACleanup));
	return EXIT_SUCCESS;
}
catch (const std::exception& e) {
	OutputDebugStringA(e.what());
	OutputDebugStringA("\n");
	std::cerr << e.what() << '\n';
	return EXIT_FAILURE;
}
