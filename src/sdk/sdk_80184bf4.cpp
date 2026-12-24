// Dolphin SDK: DSPReset and DSPHalt, .text 0x80184BF4..0x80184C7C.
#include "dolphin/dsp.h"
#include "dolphin/hw_regs.h"
#include "dolphin/os.h"

extern s32 lbl_80297940; // DSPInit done flag

extern "C" {

void DSPReset(void)
{
    BOOL old = OSDisableInterrupts();
    u16 tmp;

    tmp = __DSPRegs[5];
    __DSPRegs[5] = (tmp & ~0xA8) | 0x801;
    lbl_80297940 = 0;
    OSRestoreInterrupts(old);
}

void DSPHalt(void)
{
    BOOL old = OSDisableInterrupts();
    u16 tmp;

    tmp = __DSPRegs[5];
    __DSPRegs[5] = (tmp & ~0xA8) | 4;
    OSRestoreInterrupts(old);
}
}
