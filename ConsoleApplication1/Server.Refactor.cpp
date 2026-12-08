#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>

// Visual Studio でビルドする場合、Ws2_32.lib をリンクする
#pragma comment(lib, "ws2_32.lib")

int main() {
    // 1. Winsock の初期化
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed." << std::endl;
        return 1;
    }

    // 2. ソケットの作成 (IPv4, TCP)
    SOCKET listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listenSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed: " << WSAGetLastError() << std::endl;
        WSACleanup();
        return 1;
    }

    // 3. サーバーアドレス・ポートの設定
    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY; // すべてのネットワークインターフェースで待ち受け
    serverAddr.sin_port = htons(54000);      // ポート番号 54000

    // 4. バインド (ソケットにIPとポートを紐付け)
    if (bind(listenSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Bind failed: " << WSAGetLastError() << std::endl;
        closesocket(listenSocket);
        WSACleanup();
        return 1;
    }

    // 5. リッスン開始 (接続待ち状態にする)
    if (listen(listenSocket, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "Listen failed: " << WSAGetLastError() << std::endl;
        closesocket(listenSocket);
        WSACleanup();
        return 1;
    }

    std::cout << "Server is listening on port 54000..." << std::endl;

    // 6. クライアントからの接続を受け入れる (接続があるまでブロック)
    sockaddr_in clientAddr{};
    int clientAddrSize = sizeof(clientAddr);
    SOCKET clientSocket = accept(listenSocket, (sockaddr*)&clientAddr, &clientAddrSize);
    if (clientSocket == INVALID_SOCKET) {
        std::cerr << "Accept failed: " << WSAGetLastError() << std::endl;
        closesocket(listenSocket);
        WSACleanup();
        return 1;
    }

    char clientIp[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &clientAddr.sin_addr, clientIp, INET_ADDRSTRLEN);
    std::cout << "Client connected from " << clientIp << std::endl;

    // 待ち受け用ソケットは不要になったので閉じる (1対1通信の例)
    closesocket(listenSocket);

    // 7. データの送受信
    char buffer[1024];
    int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
    if (bytesReceived > 0) {
        buffer[bytesReceived] = '\0'; // 文字列終端を追加
        std::cout << "Received: " << buffer << std::endl;

        // クライアントへ返信
        std::string reply = "Message received by server!";
        send(clientSocket, reply.c_str(), static_cast<int>(reply.size()), 0);
    }

    // 8. ソケットのクローズと Winsock の終了処理
    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
