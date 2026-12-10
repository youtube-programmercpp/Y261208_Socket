#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>

#pragma comment(lib, "ws2_32.lib")

int main() {
	// 1. Winsock の初期化
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
		std::cerr << "WSAStartup failed." << std::endl;
		return 1;
	}

	// 2. ソケットの作成 (IPv4, TCP)
	SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (sock == INVALID_SOCKET) {
		std::cerr << "Socket creation failed: " << WSAGetLastError() << std::endl;
		WSACleanup();
		return 1;
	}

	// 3. 接続先サーバーの設定
	sockaddr_in serverAddr{};
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_port = htons(54000);
	// 文字列のIPアドレスをバイナリ形式に変換 (inet_addr の代わりに使用)
	inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

	// 4. サーバーへ接続
	if (connect(sock, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
		std::cerr << "Connection failed: " << WSAGetLastError() << std::endl;
		closesocket(sock);
		WSACleanup();
		return 1;
	}

	std::cout << "Connected to server!" << std::endl;

	// 5. データの送信
	std::string message = "Hello from Windows Client!";
	send(sock, message.c_str(), static_cast<int>(message.size()), 0);

	// 6. サーバーからの応答を受信
	char buffer[1024];
	int bytesReceived = recv(sock, buffer, sizeof(buffer) - 1, 0);
	if (bytesReceived > 0) {
		buffer[bytesReceived] = '\0';
		std::cout << "Server reply: " << buffer << std::endl;
	}

	// 7. ソケットのクローズと Winsock の終了処理
	closesocket(sock);
	WSACleanup();

	return 0;
}