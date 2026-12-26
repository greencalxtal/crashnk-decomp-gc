/* What src/sdk/os/OSAlloc.c takes from <dolphin/os.h>: the SDK's own header is
 * mwcc-only (locked-cache addresses, paired-single asm). */
#ifndef PORT_SDK_OS_H
#define PORT_SDK_OS_H
#include <stddef.h>
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
void OSReport(const char *fmt, ...);
#endif
