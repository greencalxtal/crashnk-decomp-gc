// Dolphin SDK: DSPGetDMAStatus, .text 0x80184C7C..0x80184C8C.
// Equivalent: written from the retail asm (lhz of __DSPRegs[5], then mask
// bit 0x200); not byte-matched.
#include "dolphin/dsp.h"
#include "dolphin/hw_regs.h"

u32 DSPGetDMAStatus(void)
{
    return __DSPRegs[5] & 0x200;
}
