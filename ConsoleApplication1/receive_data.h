#pragma once
#include <WinSock2.h>
#include <ostream>
void receive_data
( _In_    SOCKET        s   
, _Inout_ std::ostream& ostm
);

