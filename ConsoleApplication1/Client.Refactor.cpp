#include "../Windows/connect.h"
#include "receive_data.h"
#include "send_data.h"
#include <iostream>
#pragma comment(lib, "ws2_32.lib")

void Client
( _In_ USHORT      const sin_port 
, _In_ IN_ADDR     const sin_addr 
)
{
	// 2. ソケットの作成 (IPv4, TCP)
	// 3. 接続先サーバーの設定
	// 4. サーバーへ接続
	const auto sock = Windows::connect
	( /*_In_ const ::sockaddr_in & name*/
		{ /*ADDRESS_FAMILY sin_family   ;*/AF_INET 
		, /*USHORT         sin_port     ;*/sin_port
		, /*IN_ADDR        sin_addr     ;*/sin_addr
		}
	);
	// 5. データの送信
	std::cout << "Connected to server!" << std::endl;
	static const char message[] = "Hello from Windows Client!";
	send_data
	( /*_In_ SOCKET      sock     */sock.get()
	, /*_In_ const void* data     */message
	, /*_In_ const void* data_last*/std::end(message) - _countof("")
	);

	// 6. サーバーからの応答を受信
	std::cout << "Server reply: ";
	receive_data
	( /*_In_    SOCKET        s   */sock.get()
	, /*_Inout_ std::ostream& ostm*/std::cout
	);
}
