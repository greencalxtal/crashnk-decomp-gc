// sdk unit .text 0x80196850-0x80198214
// Dolphin SDK GBA link library: reset/read/write, transfer, multiboot (GBAJoyBoot, GBAKey.c).

#include <dolphin/os.h>
#include <dolphin/dsp.h>
#include <dolphin/sipriv.h>

extern "C" {

extern void __OSReschedule(void);
void* memcpy(void*, const void*, unsigned long);
u32 SIGetTypeAsync(s32 chan, SITypeAndStatusCallback callback);

typedef void (*GBACallback)(s32 chan, s32 ret);
typedef void (*GBAProc)(s32 chan);

typedef struct {
    s32 paletteColor;  // 0x00
    s32 paletteSpeed;  // 0x04
    u8* programp;      // 0x08
    s32 length;        // 0x0C
    u8* status;        // 0x10
    GBACallback callback;  // 0x14
    u8 readbuf[4];     // 0x18
    u8 writebuf[4];    // 0x1C
    s32 i;             // 0x20
    u32 start;         // 0x24
    OSTime begin;      // 0x28
    s32 firstXfer;     // 0x30
    s32 curOffset;     // 0x34
    u32 crc;           // 0x38
    u32 dummyWord[7];  // 0x3C
    u32 keyA;          // 0x58
    s32 keyB;          // 0x5C
    u32 initialCode;   // 0x60
    s32 realLength;    // 0x64
} GBABootInfo;

typedef struct {
    u8 output[5];         // 0x00
    u8 input[5];          // 0x05
    u8 padA[2];
    s32 outputBytes;      // 0x0C
    s32 inputBytes;       // 0x10
    u8* status;           // 0x14
    u8* ptr;              // 0x18
    GBACallback callback;  // 0x1C
    s32 ret;              // 0x20
    OSThreadQueue queue;  // 0x24
    u8 pad2C[4];
    OSTime delay;         // 0x30
    GBAProc proc;         // 0x38
    u8 pad3C[4];
    GBABootInfo boot;     // 0x40
    DSPTaskInfo task;     // 0xA8
    u32* param;           // 0xF8
    u8 padFC[4];
} GBAControl;

extern GBAControl lbl_8025EFA0[4];
extern u8 lbl_8022CE28[0x30];  // key constants
extern u8 lbl_8022CE58[0x380];  // DSP ucode
extern char lbl_8022D1D8[];
extern char lbl_8022D1E4[];
extern s32 lbl_80297A08;

#define K lbl_8022CE28

s32 fn_8019675C(s32 chan, u8* status, GBACallback callback);
void fn_80196ECC(s32 chan, s32 ret);

void fn_80196664(s32 chan);
void fn_80196C04(s32 chan, s32 ret);
void fn_80196CAC(s32 chan, s32 ret);
void fn_80196D7C(s32 chan, s32 ret);
void fn_80196E4C(s32 chan, s32 ret);
void fn_801970A8(s32 chan, s32 ret);
void fn_80197540(s32 chan, s32 ret);
void fn_801976B4(s32 chan, s32 ret);
void fn_80197810(s32 chan, s32 ret);
void fn_8019790C(s32 chan, s32 ret);
void fn_8019798C(s32 chan);
void fn_80197AEC(s32 chan);
void fn_80197C74(s32 chan, u32 sr, OSContext* context);
void fn_80197D50(s32 chan);
s32 fn_80197D84(s32 chan);
void fn_80197DF0(s32 chan, u32 type);
s32 fn_80197F14(s32 chan, s32 outputBytes, s32 inputBytes, GBAProc proc);
OSTime fn_80197F88(s32 chan, OSTime delay);
void fn_80197FAC(void* task);
void fn_80198088(void* task);
void fn_80198130(s32 chan, u8* readbuf);

s32 fn_80196850(s32 chan, u8* status, GBACallback callback) {
    GBAControl* gba = &lbl_8025EFA0[chan];

    if (gba->callback != NULL) {
        return 2;
    }
    gba->output[0] = 0xFF;
    gba->status = status;
    gba->callback = callback;
    return fn_80197F14(chan, 1, 3, fn_80196664);
}

s32 fn_801968B4(s32 chan, u8* status) {
    s32 ret = fn_80196850(chan, status, (GBACallback)fn_80197D50);

    if (ret != 0) {
        return ret;
    }
    return fn_80197D84(chan);
}

s32 fn_80196944(void) {
    lbl_80297A08 = 1;
    return 1;
}

s32 fn_80196954(s32 chan, u8* percentp) {
    GBAControl* gba = &lbl_8025EFA0[chan];
    GBABootInfo* boot = &gba->boot;
    BOOL enabled = OSDisableInterrupts();
    s32 ret;

    if (boot->callback != NULL) {
        u8 percent = boot->curOffset * 100 / boot->realLength;

        ret = 2;
        if (boot->begin != 0) {
            OSTime t = OSGetTime() - boot->begin;

            if (t / OSMillisecondsToTicks(1) < 5500) {
                percent = (OSTime)percent * t / OSMillisecondsToTicks((OSTime)5500);
            }
            if (percent >= 100) {
                percent = 100;
            }
        }
        if (percentp != NULL) {
            *percentp = percent;
        }
    } else if (gba->callback != NULL) {
        ret = 2;
    } else {
        ret = 0;
    }
    OSRestoreInterrupts(enabled);
    return ret;
}

s32 fn_80196AC8(s32 chan, s32 paletteColor, s32 paletteSpeed, u8* programp, s32 length,
                u8* status, GBACallback callback) {
    GBABootInfo* boot = &lbl_8025EFA0[chan].boot;
    u8 percent;
    s32 ret;

    if (chan & ~3) {
        return 4;
    }
    if (length == 0 || 0x40000 < length) {
        return 4;
    }
    if (paletteSpeed < -4 || paletteSpeed > 4) {
        return 4;
    }
    if (paletteColor < 0 || paletteColor > 6) {
        return 4;
    }
    if (programp[0xAC] * programp[0xAD] * programp[0xAE] * programp[0xAF] == 0) {
        return 4;
    }
    ret = fn_80196954(chan, &percent);
    if (ret != 0) {
        return ret;
    }
    boot->paletteColor = paletteColor;
    boot->paletteSpeed = paletteSpeed;
    boot->programp = programp;
    boot->length = length;
    boot->status = status;
    boot->callback = callback;
    boot->curOffset = K[8];
    ret = fn_8019675C(chan, boot->status, fn_80196C04);
    if (ret != 0) {
        boot->callback = NULL;
    }
    return ret;
}

static inline void gbaBootDone(s32 chan, GBABootInfo* boot, s32 ret) {
    GBACallback cb;

    boot->begin = 0;
    cb = boot->callback;
    if (cb != NULL) {
        boot->callback = NULL;
        cb(chan, ret);
    }
}

// retail calls fn_80196850 here instead of inlining it, so the shared error block is written out
#pragma dont_inline on
void fn_80196C04(s32 chan, s32 ret) {
    GBAControl* gba = &lbl_8025EFA0[chan];
    GBABootInfo* boot = &gba->boot;

    if (ret != 0 || (ret = fn_80196850(chan, boot->status, fn_80196CAC)) != 0) {
        GBACallback cb;

        boot->begin = 0;
        cb = boot->callback;
        if (cb != NULL) {
            boot->callback = NULL;
            cb(chan, ret);
        }
    }
    gba->ret = ret;
}
#pragma dont_inline reset

void fn_80196CAC(s32 chan, s32 ret) {
    GBAControl* gba = &lbl_8025EFA0[chan];
    GBABootInfo* boot = &gba->boot;

    if (ret == 0 && *boot->status != K[0x25]) {
        ret = 3;
    }
    if (ret != 0 || (ret = fn_8019675C(chan, boot->status, fn_80196D7C)) != 0) {
        gbaBootDone(chan, boot, ret);
    }
    gba->ret = ret;
}

s32 fn_801979EC(s32 chan, u8* dst, u8* status, GBACallback callback);
s32 fn_80197B1C(s32 chan, u8* src, u8* status, GBACallback callback);

void fn_80196D7C(s32 chan, s32 ret) {
    GBAControl* gba = &lbl_8025EFA0[chan];
    GBABootInfo* boot = &gba->boot;

    if (ret == 0 && *boot->status != K[0]) {
        ret = 3;
    }
    if (ret != 0 || (ret = fn_801979EC(chan, boot->readbuf, boot->status, fn_80196E4C)) != 0) {
        gbaBootDone(chan, boot, ret);
    }
    gba->ret = ret;
}

void fn_80196E4C(s32 chan, s32 ret) {
    GBAControl* gba = &lbl_8025EFA0[chan];
    GBABootInfo* boot = &gba->boot;

    if (ret == 0) {
        fn_80198130(chan, boot->readbuf);
    } else {
        gbaBootDone(chan, boot, ret);
    }
    gba->ret = ret;
}

void fn_80196ECC(s32 chan, s32 ret) {
    GBAControl* gba = &lbl_8025EFA0[chan];
    GBABootInfo* boot = &gba->boot;

    if (ret == 0) {
        boot->keyA = gba->param[0x20 / 4];
        boot->keyB = gba->param[0x24 / 4];
        if (boot->readbuf[3] == 0 || boot->readbuf[2] == 0 || !(boot->keyA & (K[5] << 9)) ||
            boot->readbuf[1] == 0 || (boot->keyA >> 15) == 0 || boot->readbuf[0] == 0) {
            ret = 3;
        } else {
            s32 header;

            boot->i = ~K[0x24] & (boot->length + K[0x24]);
            header = K[0x14] << K[0x21];
            if (boot->i < header) {
                boot->i = header;
            }
            boot->realLength = boot->i;
            boot->i -= header;
            boot->i >>= K[0x20];
            boot->writebuf[0] = boot->keyB;
            boot->writebuf[1] = boot->keyB >> 8;
            boot->writebuf[3] = boot->keyB >> 24;
            boot->writebuf[2] = boot->keyB >> 16;
            boot->crc = (K[0x26] + 1) << K[0x22];
            boot->curOffset = K[8];
            boot->begin = OSGetTime();
            boot->firstXfer = 1;
            ret = fn_80197B1C(chan, boot->writebuf, boot->status, fn_801970A8);
        }
    }
    if (ret != 0) {
        gbaBootDone(chan, boot, ret);
    }
    gba->ret = ret;
}

void fn_801970A8(s32 chan, s32 ret) {
    GBAControl* gba = &lbl_8025EFA0[chan];
    GBABootInfo* boot = &gba->boot;

    if (ret == 0) {
        if (boot->firstXfer != 0) {
            boot->firstXfer = 0;
        } else {
            u8 s = *boot->status;

            if (!(s & K[0x14]) ||
                ((s & K[0x2A]) >> K[0x21]) != ((boot->curOffset & K[0x21]) >> K[0x1F])) {
                ret = 3;
            } else {
                boot->curOffset -= K[0x19] - K[0x17];
            }
        }
    }
    if (ret == 0) {
        if (boot->curOffset > boot->realLength) {
            boot->start = OSGetTick();
            ret = fn_801979EC(chan, boot->readbuf, boot->status, fn_80197540);
        } else {
            u32 w;

            if (boot->curOffset < boot->realLength) {
                w = K[0x1D];
                for (boot->i = K[0x1D]; boot->i < K[0x21]; boot->i++) {
                    if (boot->length != 0) {
                        w |= *boot->programp++ << (boot->i * K[0x25]);
                        boot->length--;
                    }
                }
                if (boot->curOffset == K[0x26]) {
                    boot->initialCode = w;
                } else if (boot->curOffset == K[0x27]) {
                    w = chan << K[0x25];
                }
                if (boot->curOffset >= K[2]) {
                    u32 poly = (K[0x26] << 8) + (K[0x28] + (K[0x2B] - (K[0x2B] << 4)) - K[0x23]);
                    u32 v = w;
                    u32 crc = boot->crc;
                    s32 j;

                    for (j = K[0x14]; j > K[0x1E]; j--) {
                        if ((v ^ crc) & 1) {
                            crc = (crc >> 1) ^ poly;
                        } else {
                            crc >>= 1;
                        }
                        v >>= 1;
                    }
                    boot->crc = crc;
                }
                if (boot->curOffset == K[0x28] + 0x100) {
                    boot->dummyWord[0] = w;
                } else if (boot->curOffset == K[1] + 0x100) {
                    boot->i = K[7];
                    boot->dummyWord[boot->i] = w;
                }
            } else {
                w = boot->crc | (boot->curOffset << 16);
            }
            if (boot->curOffset > K[0x2B]) {
                s32 off;

                boot->keyA = boot->keyA * (K[0x15] | (K[0x18] << K[0x25]) | (K[0x18] << K[0x2C]) |
                                           (K[0x17] << K[0x2A])) -
                             (K[0x1B] - K[0x1A]);
                off = boot->curOffset + (K[0xB] << 20);
                w ^= boot->keyA;
                w ^= -off;
                w ^= (K[0xB] << 24) | (K[0x13] << 16) | (K[0x12] << 8) | K[0xB];
            }
            boot->writebuf[3] = w >> K[0];
            boot->writebuf[0] = w >> K[0x1E];
            boot->writebuf[1] = w >> K[0x29];
            boot->writebuf[2] = w >> K[0x2A];
            if (boot->curOffset == K[1] + K[1]) {
                boot->dummyWord[2] = w;
            }
            if (boot->i < K[0x21]) {
                // indices may reach -1 (crc) and 7 (keyA), as in retail
                u32* d = boot->dummyWord;

                d[3 - (1 - boot->i)] = w;
                d[5 - boot->i] = d[2 - (1 - boot->i)] * d[4 - boot->i];
                d[5 - (1 - boot->i)] = d[1 - boot->i] * d[boot->i];
                d[7 - boot->i] = d[-(1 - boot->i)] * d[4 - boot->i];
            }
            ret = fn_80197B1C(chan, boot->writebuf, boot->status, fn_801970A8);
        }
    }
    if (ret != 0) {
        gbaBootDone(chan, boot, ret);
    }
    gba->ret = ret;
}

void fn_80197540(s32 chan, s32 ret) {
    GBAControl* gba = &lbl_8025EFA0[chan];
    GBABootInfo* boot = &gba->boot;

    if (ret == 0) {
        u8 diff = 0;

        for (boot->i = 0x21; boot->i < 0x24; boot->i++) {
            u32 d = boot->dummyWord[K[boot->i]];

            diff = (boot->readbuf[3] ^ (d >> 24)) | (boot->readbuf[2] ^ (d >> 16)) |
                   (boot->readbuf[1] ^ (d >> 8)) | (boot->readbuf[0] ^ d);
            if (diff == 0) {
                break;
            }
        }
        if (diff != 0) {
            ret = 3;
        } else {
            boot->start = OSGetTick();
            ret = fn_8019675C(chan, boot->status, fn_801976B4);
        }
    }
    if (ret != 0) {
        gbaBootDone(chan, boot, ret);
    }
    gba->ret = ret;
}

void fn_801976B4(s32 chan, s32 ret) {
    GBAControl* gba = &lbl_8025EFA0[chan];
    GBABootInfo* boot = &gba->boot;

    if (ret == 0) {
        if (OSSecondsToTicks(10) <= OSGetTick() - boot->start) {
            ret = 3;
        } else if (*boot->status & 0x32) {
            ret = 3;
        } else if (*boot->status != 8) {
            ret = fn_8019675C(chan, boot->status, fn_801976B4);
        } else {
            fn_80197F88(chan, OSMillisecondsToTicks(8));
            ret = fn_801979EC(chan, boot->readbuf, boot->status, fn_80197810);
            fn_80197F88(chan, OSMicrosecondsToTicks(60));
        }
    }
    if (ret != 0) {
        gbaBootDone(chan, boot, ret);
    }
    gba->ret = ret;
}

void fn_80197810(s32 chan, s32 ret) {
    GBAControl* gba = &lbl_8025EFA0[chan];
    GBABootInfo* boot = &gba->boot;

    if (ret == 0) {
        u32 w = boot->initialCode;
        u8 diff = (boot->readbuf[3] ^ (w >> 24)) | (boot->readbuf[2] ^ (w >> 16)) |
                  (boot->readbuf[1] ^ (w >> 8)) | (boot->readbuf[0] ^ w);

        if (diff != 0) {
            ret = 3;
        } else {
            ret = fn_80197B1C(chan, boot->readbuf, boot->status, fn_8019790C);
        }
    }
    if (ret != 0) {
        gbaBootDone(chan, boot, ret);
    }
    gba->ret = ret;
}

void fn_8019790C(s32 chan, s32 ret) {
    GBAControl* gba = &lbl_8025EFA0[chan];
    GBABootInfo* boot = &gba->boot;

    if (ret == 0) {
        *boot->status = 0;
    }
    gbaBootDone(chan, boot, ret);
    gba->ret = ret;
}

void fn_8019798C(s32 chan) {
    GBAControl* gba = &lbl_8025EFA0[chan];

    if (gba->ret == 0) {
        memcpy(gba->ptr, gba->input, 4);
        *gba->status = gba->input[4] & 0x3A;
    }
}

s32 fn_801979EC(s32 chan, u8* dst, u8* status, GBACallback callback) {
    GBAControl* gba = &lbl_8025EFA0[chan];

    if (gba->callback != NULL) {
        return 2;
    }
    gba->output[0] = 0x14;
    gba->ptr = dst;
    gba->status = status;
    gba->callback = callback;
    return fn_80197F14(chan, 1, 5, fn_8019798C);
}

s32 fn_80197A58(s32 chan, u8* dst, u8* status) {
    s32 ret = fn_801979EC(chan, dst, status, (GBACallback)fn_80197D50);

    if (ret != 0) {
        return ret;
    }
    return fn_80197D84(chan);
}

void fn_80197AEC(s32 chan) {
    GBAControl* gba = &lbl_8025EFA0[chan];

    if (gba->ret == 0) {
        *gba->status = gba->input[0] & 0x3A;
    }
}

s32 fn_80197B1C(s32 chan, u8* src, u8* status, GBACallback callback) {
    GBAControl* gba = &lbl_8025EFA0[chan];

    if (gba->callback != NULL) {
        return 2;
    }
    gba->output[0] = 0x15;
    memcpy(&gba->output[1], src, 4);
    gba->ptr = src;
    gba->status = status;
    gba->callback = callback;
    return fn_80197F14(chan, 5, 1, fn_80197AEC);
}

s32 fn_80197BB0(s32 chan, u8* src, u8* status) {
    s32 ret = fn_80197B1C(chan, src, status, (GBACallback)fn_80197D50);

    if (ret != 0) {
        return ret;
    }
    return fn_80197D84(chan);
}

void fn_80197C74(s32 chan, u32 sr, OSContext* context) {
    GBAControl* gba = &lbl_8025EFA0[chan];
    OSContext exceptionContext;
    GBAProc proc;
    GBACallback cb;

    if (lbl_80297A08 != 0) {
        return;
    }
    if (sr & 0xF) {
        gba->ret = 1;
    } else {
        gba->ret = 0;
    }
    proc = gba->proc;
    if (proc != NULL) {
        gba->proc = NULL;
        proc(chan);
    }
    if (gba->callback != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        cb = gba->callback;
        gba->callback = NULL;
        cb(chan, gba->ret);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

void fn_80197D50(s32 chan) {
    OSWakeupThread(&lbl_8025EFA0[chan].queue);
}

s32 fn_80197D84(s32 chan) {
    GBAControl* gba = &lbl_8025EFA0[chan];
    BOOL enabled = OSDisableInterrupts();
    s32 ret;

    while (gba->callback != NULL) {
        OSSleepThread(&gba->queue);
    }
    ret = gba->ret;
    OSRestoreInterrupts(enabled);
    return ret;
}

void fn_80197DF0(s32 chan, u32 type) {
    GBAControl* gba = &lbl_8025EFA0[chan];
    OSContext exceptionContext;
    OSContext* old;
    GBAProc proc;
    GBACallback cb;

    if (lbl_80297A08 != 0) {
        return;
    }
    if ((type & 0xFF) != 0 || (type & 0xFFFF0000) != 0x40000) {
        gba->ret = 1;
    } else {
        if (SITransfer(chan, gba->output, gba->outputBytes, gba->input, gba->inputBytes,
                       fn_80197C74, gba->delay)) {
            return;
        }
        gba->ret = 2;
    }
    proc = gba->proc;
    if (proc != NULL) {
        gba->proc = NULL;
        proc(chan);
    }
    if (gba->callback != NULL) {
        old = OSGetCurrentContext();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        cb = gba->callback;
        gba->callback = NULL;
        cb(chan, gba->ret);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(old);
        __OSReschedule();
    }
}

s32 fn_80197F14(s32 chan, s32 outputBytes, s32 inputBytes, GBAProc proc) {
    GBAControl* gba = &lbl_8025EFA0[chan];
    BOOL enabled = OSDisableInterrupts();

    gba->proc = proc;
    gba->outputBytes = outputBytes;
    gba->inputBytes = inputBytes;
    SIGetTypeAsync(chan, fn_80197DF0);
    OSRestoreInterrupts(enabled);
    return 0;
}

OSTime fn_80197F88(s32 chan, OSTime delay) {
    GBAControl* gba = &lbl_8025EFA0[chan];
    OSTime old = gba->delay;

    gba->delay = delay;
    return old;
}

static inline s32 gbaTaskChan(void* task) {
    if (task == &lbl_8025EFA0[0].task) {
        return 0;
    }
    if (task == &lbl_8025EFA0[1].task) {
        return 1;
    }
    if (task == &lbl_8025EFA0[2].task) {
        return 2;
    }
    if (task == &lbl_8025EFA0[3].task) {
        return 3;
    }
    OSPanic(lbl_8022D1D8, 0xA9, lbl_8022D1E4);
    return -1;
}

void fn_80197FAC(void* task) {
    GBAControl* gba = &lbl_8025EFA0[gbaTaskChan(task)];

    DSPSendMailToDSP(0xABBA0000);
    while (DSPCheckMailToDSP() != 0) {
    }
    DSPSendMailToDSP((u32)gba->param);
    while (DSPCheckMailToDSP() != 0) {
    }
}

void fn_80198088(void* task) {
    fn_80196ECC(gbaTaskChan(task), 0);
}

void fn_80198130(s32 chan, u8* readbuf) {
    GBAControl* gba = &lbl_8025EFA0[chan];
    GBABootInfo* boot = &gba->boot;
    u32* param = gba->param;

    memcpy(param, readbuf, 4);
    param[1] = boot->paletteColor;
    param[2] = boot->paletteSpeed;
    param[3] = boot->length;
    param[4] = (u32)&param[8];
    DCInvalidateRange(&param[8], 0x20);
    DCFlushRange(param, 0x20);
    gba->task.priority = 0xFF;
    gba->task.iram_mmem_addr = (u16*)OSCachedToPhysical(lbl_8022CE58);
    gba->task.iram_length = 0x380;
    gba->task.iram_addr = 0;
    gba->task.dsp_init_vector = 0x10;
    gba->task.init_cb = fn_80197FAC;
    gba->task.res_cb = NULL;
    gba->task.done_cb = fn_80198088;
    gba->task.req_cb = NULL;
    DSPAddTask(&gba->task);
}
}
