// Dolphin SDK: UART console output (InitializeUART, WriteUARTN) and DSP
// mailbox/init (DSP*). Equivalent: written from the retail asm of
// .text 0x80184850..0x80184BEC; not byte-matched.
// Data is owned by the auto units: lbl_80297930..0x80297940 (.sbss),
// lbl_80297480 (.sdata), lbl_8022BE38 (.data, DSP version and debug strings).
#include "dolphin/dsp.h"
#include "dolphin/hw_regs.h"
#include "dolphin/os.h"

// exi.h has no extern "C" guard; the EXI symbols must keep their C names.
extern "C" {
#include "dolphin/exi.h"
}

#define UART_MAGIC 0xA5FF005A

extern s32 lbl_80297930; // UART EXI channel
extern s32 lbl_80297934; // UART EXI device
extern u32 lbl_80297938; // UART init magic, set by InitializeUART
extern u32 lbl_8029793C; // magic checked by InitializeUART
extern s32 lbl_80297940; // DSPInit done flag
extern const char *lbl_80297480; // DSP version string pointer
extern char lbl_8022BE38[];      // DSP version and debug strings
extern DSPTaskInfo *__DSP_tmp_task;

extern "C" {

s32 InitializeUART(void)
{
    if (lbl_8029793C == UART_MAGIC) {
        return 0;
    }
    if (!(OSGetConsoleType() & 0x10000000)) {
        lbl_80297938 = 0;
        return 2;
    }
    lbl_80297938 = UART_MAGIC;
    lbl_80297930 = 0;
    lbl_80297934 = 1;
    return 0;
}

s32 WriteUARTN(char *buf, u32 len)
{
    BOOL level;
    s32 n;
    s32 t;
    s32 ret;
    s32 sz;
    u32 header;
    u32 status;
    char *p;

    if (lbl_80297938 != UART_MAGIC) {
        return 2;
    }
    level = OSDisableInterrupts();
    if (EXILock(lbl_80297930, lbl_80297934, NULL) == 0) {
        OSRestoreInterrupts(level);
        return 0;
    }

    // LF becomes CR before sending.
    for (p = buf; (u32)(p - buf) < len; p++) {
        if (*p == '\n') {
            *p = '\r';
        }
    }

    header = 0xA0010000;
    ret = 0;
    while (len != 0) {
        // Poll the free space in the device's FIFO (first byte of the reply).
        if (EXISelect(lbl_80297930, lbl_80297934, 3) == 0) {
            t = -1;
        } else {
            status = 0x20010000;
            EXIImm(lbl_80297930, &status, 4, 1, NULL);
            EXISync(lbl_80297930);
            EXIImm(lbl_80297930, &status, 1, 0, NULL);
            EXISync(lbl_80297930);
            EXIDeselect(lbl_80297930);
            t = 0x10 - (s32)(status >> 24);
        }
        n = t;
        if (n < 0) {
            ret = 3;
            break;
        }
        if (n < 12 && (u32)n < len) {
            continue;
        }

        if (EXISelect(lbl_80297930, lbl_80297934, 3) == 0) {
            ret = 3;
            break;
        }
        EXIImm(lbl_80297930, &header, 4, 1, NULL);
        EXISync(lbl_80297930);
        while (n != 0 && len != 0) {
            if (n < 4 && (u32)n < len) {
                break;
            }
            sz = (len < 4) ? (s32)len : 4;
            EXIImm(lbl_80297930, buf, sz, 1, NULL);
            buf += sz;
            len -= sz;
            n -= sz;
            EXISync(lbl_80297930);
        }
        EXIDeselect(lbl_80297930);
    }

    EXIUnlock(lbl_80297930);
    OSRestoreInterrupts(level);
    return ret;
}

} // extern "C"

u32 DSPCheckMailToDSP(void)
{
    return (__DSPRegs[0] >> 15) & 1;
}

u32 DSPCheckMailFromDSP(void)
{
    return (__DSPRegs[2] >> 15) & 1;
}

u32 DSPReadMailFromDSP(void)
{
    return ((u32)__DSPRegs[2] << 16) | __DSPRegs[3];
}

void DSPSendMailToDSP(u32 mail)
{
    __DSPRegs[0] = (u16)(mail >> 16);
    __DSPRegs[1] = (u16)mail;
}

void DSPInit(void)
{
    BOOL level;
    u16 ctl;

    __DSP_debug_printf(lbl_8022BE38 + 0x48, lbl_8022BE38 + 0x68, lbl_8022BE38 + 0x74);
    if (lbl_80297940 == 1) {
        return;
    }
    OSRegisterVersion(lbl_80297480);
    level = OSDisableInterrupts();
    __OSSetInterruptHandler(7, __DSPHandler);
    __OSUnmaskInterrupts(0x01000000);
    ctl = __DSPRegs[5];
    __DSPRegs[5] = (u16)((ctl & ~0xA8) | 0x800);
    // Read back the control register before clearing its other bits.
    ctl = __DSPRegs[5];
    __DSPRegs[5] = (u16)(ctl & ~0xAC);
    __DSP_tmp_task = NULL;
    __DSP_curr_task = NULL;
    __DSP_last_task = NULL;
    __DSP_first_task = NULL;
    lbl_80297940 = 1;
    OSRestoreInterrupts(level);
}
