#include "send_data.h"
#include "../Windows/send.h"

void send_data
( _In_ SOCKET      const sock     
, _In_ const void*       data     
, _In_ const void* const data_last
)
{
	while (const auto len = static_cast<int>(LPCBYTE(data_last) - LPCBYTE(data))) {
		reinterpret_cast<LPCBYTE&>(data) += Windows::send
		( /*_In_                  SOCKET           s    */sock
		, /*_In_reads_bytes_(len) const void FAR * buf  */data
		, /*_In_                  int              len  */len
		, /*_In_                  int              flags*/0
		);
	}
}
