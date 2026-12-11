#include "receive_data.h"
#include "../Windows/recv.h"

void receive_data
( _In_    SOCKET       const  s   
, _Inout_ std::ostream &      ostm
)
{
	for (;;) {
		char buffer[1024];
		if (const auto bytesReceived = Windows::recv
		( /*_In_                                                          SOCKET    const s    */s
		, /*_Out_writes_bytes_to_(len, return) __out_data_source(NETWORK) void FAR* const buf  */buffer
		, /*_In_                                                          int       const len  */sizeof buffer
		, /*_In_                                                          int       const flags*/0
		))
			ostm.write(buffer, static_cast<unsigned>(bytesReceived)) << std::endl;
		else
			break;
	}
}
