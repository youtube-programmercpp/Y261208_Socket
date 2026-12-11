#pragma once
#include <WinSock2.h>

void send_data
( _In_ SOCKET      sock     
, _In_ const void* data     
, _In_ const void* data_last
);
