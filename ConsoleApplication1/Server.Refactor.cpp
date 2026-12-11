#include "receive_data.h"
#include "send_data.h"
#include "../Windows/bind.h"
#include "../Windows/listen.h"
#include "../Windows/accept.h"
#include <ws2tcpip.h>
#include <iostream>

// Visual Studio でビルドする場合、Ws2_32.lib をリンクする
#pragma comment(lib, "ws2_32.lib")

void Server
( _In_ USHORT  const sin_port
)
{
	// 2. ソケットの作成 (IPv4, TCP)
	// 3. サーバーアドレス・ポートの設定
	// 4. バインド (ソケットにIPとポートを紐付け)
	auto listenSocket = Windows::bind(/*_In_ const ::sockaddr_in & name*/
		{ /*ADDRESS_FAMILY sin_family    ;*/AF_INET
		, /*USHORT         sin_port      ;*/sin_port
		, /*IN_ADDR        sin_addr      ;*/{ .S_un = { .S_addr = INADDR_ANY } }// すべてのネットワークインターフェースで待ち受け
		});
	// 5. リッスン開始 (接続待ち状態にする)
	Windows::listen(listenSocket.get(), SOMAXCONN);
	std::cout << "Server is listening on port 54000..." << std::endl;
	// 6. クライアントからの接続を受け入れる (接続があるまでブロック)
	const auto [clientSocket, clientAddr] = Windows::accept<sockaddr_in>(listenSocket.get());
	
	char clientIp[INET_ADDRSTRLEN];
	inet_ntop(AF_INET, &clientAddr.sin_addr, clientIp, INET_ADDRSTRLEN);
	std::cout << "Client connected from " << clientIp << std::endl;

	// 7. データの送受信
	receive_data(clientSocket.get(), std::cout << "Received: ");
	// クライアントへ返信
	static const char reply[] = "Message received by server!";
	send_data(clientSocket.get(), reply, std::end(reply) - _countof(""));
}
