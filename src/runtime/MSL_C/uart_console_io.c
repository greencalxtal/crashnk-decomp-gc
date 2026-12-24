// uart_console_io.c: MSL console output over the UART.
// retail .text 0x8007E8DC-0x8007E9A0, .sbss 0x80297568.

#include "types.h"

int InitializeUART(u32 baudRate);
int WriteUARTN(const void* buf, u32 len);
void fn_800105D8(u32 handle, unsigned char* buffer, size_t* count, void* idle_fn);

int __write_console(u32 handle, unsigned char* buffer, size_t* count, void* idle_fn)
{
	int err = 0;
	static int initialized;

	if (!initialized) {
		err = InitializeUART(0xE100);
		if (!err) {
			initialized = 1;
		}
	}

	if (err) {
		return 1;
	}

	if (WriteUARTN(buffer, *count) != 0) {
		*count = 0;
		return 1;
	}

	fn_800105D8(handle, buffer, count, idle_fn);
	return 0;
}
