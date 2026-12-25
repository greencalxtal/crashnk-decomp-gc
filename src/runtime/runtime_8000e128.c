// runtime unit .text 0x8000E128-0x8000FC18
// MetroTRK target layer (targimpl.c and the glue after it). Built with deferred
// inlining, so the source order is the reverse of the address order.
#include "types.h"

typedef int DSError;

typedef struct TRKStopInfo TRKStopInfo;
typedef struct TRKExceptionStatus TRKExceptionStatus;
typedef struct TRKStepStatus TRKStepStatus;
typedef struct TRKState TRKState;
typedef struct TRKCPUState TRKCPUState;
typedef struct TRKRestoreFlags TRKRestoreFlags;
typedef struct TRKEvent TRKEvent;
typedef struct TRKMemRange TRKMemRange;
typedef struct TRKAccessFunc TRKAccessFunc;

enum { DS_InvalidMemory = 0x700, DS_InvalidRegister = 0x701, DS_CWDSException = 0x702, DS_Unsupported = 0x703 };

struct TRKStopInfo {
    u32 PC;
    u32 PCInstruction;
    u16 exceptionID;
};

struct TRKExceptionStatus {
    TRKStopInfo info;
    u8 inTRK;
    u8 exceptionDetected;
};

struct TRKStepStatus {
    BOOL active;
    u8 type;
    u32 count;
    u32 rangeStart;
    u32 rangeEnd;
};

struct TRKState {
    u32 gpr[32];
    u32 lr;
    u32 ctr;
    u32 xer;
    u32 msr;
    u32 dar;
    u32 dsisr;
    BOOL isStopped;
    BOOL inputActivated;
    u8* inputPendingPtr;
};

struct TRKCPUState {
    u32 gpr[32];
    u32 pc; // 0x80
    u32 lr;
    u32 cr;
    u32 ctr;
    u32 xer;
    u32 pad94;
    u64 fpr[32]; // 0x98
    u64 fpscr;
    u64 fpecr;
    u32 extended1[0x61]; // 0x1A8: SR[16], TBL (16), TBU (17), ..., MSR (20), DBAT3U (36), DEC (52), ..., exceptionID (84)
};

#define CPU_TBL gTRKCPUState.extended1[16]
#define CPU_TBU gTRKCPUState.extended1[17]
#define CPU_MSR gTRKCPUState.extended1[20]
#define CPU_DBAT3U gTRKCPUState.extended1[36]
#define CPU_DEC gTRKCPUState.extended1[52]
#define CPU_EXCEPTION_ID gTRKCPUState.extended1[84]

struct TRKRestoreFlags {
    u8 TBR;
    u8 DEC;
};

struct TRKEvent {
    u8 type;
    u32 id;
    u32 bufferIndex;
};

struct TRKMemRange {
    u8* start;
    u8* end;
    BOOL readable;
    BOOL writeable;
};

struct TRKAccessFunc {
    u32 instr[10];
};

extern TRKState gTRKState;
extern TRKCPUState gTRKCPUState;
extern TRKExceptionStatus gTRKExceptionStatus_801EEB14;
extern TRKStepStatus lbl_801EEB24;
extern TRKRestoreFlags gTRKRestoreFlags;
extern const TRKMemRange lbl_801E6300[1];
extern const TRKAccessFunc lbl_801E6310;
extern const TRKAccessFunc lbl_801E6338;
extern const TRKAccessFunc lbl_801E6360;
extern u8 lbl_80230644[];
extern u32 lbl_80230658;
extern BOOL gTRKBigEndian;
extern u8 _db_stack_addr[];

void fn_80009614(TRKEvent* event, int type);      // TRKConstructEvent
void fn_8000962C(TRKEvent* event);                // TRKPostEvent
DSError fn_80009B78(void* b, u32* data, int n);   // TRKReadBuffer_ui32
DSError fn_80009D00(void* b, u64* data);          // TRKReadBuffer1_ui64
DSError fn_80009FE8(void* b, u32* data, int n);   // TRKAppendBuffer_ui32
DSError fn_8000A14C(void* b, u64 data);           // TRKAppendBuffer1_ui64
DSError fn_8000A248(void* b, u32 data);           // TRKAppendBuffer1_ui32
DSError fn_8000A320(void* b, u16 data);           // TRKAppendBuffer1_ui16
DSError fn_8000D4A8(u32 handle, u32* position, u8 mode, u8* ioResult);
DSError fn_8000D638(u32 handle, u8* ioResult);
DSError fn_8000D758(u32 name, u8 mode, u32 handle, u8* ioResult);
DSError fn_8000DAA4(u8 handle, u32 data, u32* length, u8* ioResult, int needsReply, int read);
DSError fn_8000DD80(int command);                 // TRKDoNotifyStopped
void fn_8000DE58(u32 addr, u32 length);           // TRK_flush_cache
u32 fn_8000DF48(void);                            // __TRK_get_MSR
void fn_8000DF50(u32 msr);                        // __TRK_set_MSR
void fn_8000DF58(void* dest, const void* src, int n, u32 msrDest, u32 msrSrc); // TRK_ppc_memcpy
u8 fn_8000FFA8(void);
void TRKRestoreExtended1Block(void);
void TRKSaveExtended1Block(void);
int InitMetroTRKCommTable(int);
void TRK_main(void);

void TRKPostInterruptEvent(void);
void TRKInterruptHandlerEnableInterrupts(void);
DSError fn_8000F6C4(void* data, u32 start, u32* length, int options, BOOL read);
DSError fn_8000F810(u32 addr, u32 length, u8 readWriteable);
u32 fn_8000FBC0(u32 addr);

typedef void (*TRKAccess)(void* value, void* temp);

static inline DSError TRKPPCAccessSpecialReg(void* value, u32* func)
{
    func[9] = 0x4E800020; // blr
    fn_8000DE58((u32)func, sizeof(TRKAccessFunc));
    ((TRKAccess)func)(value, lbl_80230644);
    return 0;
}

static inline DSError TRKPPCAccessSPR(void* value, u32 spr, BOOL read)
{
    TRKAccessFunc func = lbl_801E6310;

    if (read) {
        func.instr[0] = 0x7C800000 | ((spr & 0xFE0) << 6) | ((spr & 0x1F) << 16) | 0x2A6; // mfspr r4
        func.instr[1] = 0x90830000;                                                       // stw r4, 0(r3)
    } else {
        func.instr[0] = 0x80830000;                                                       // lwz r4, 0(r3)
        func.instr[1] = 0x7C800000 | ((spr & 0xFE0) << 6) | ((spr & 0x1F) << 16) | 0x3A6; // mtspr
    }
    return TRKPPCAccessSpecialReg(value, func.instr);
}

static inline DSError TRKPPCAccessPairedSingleRegister(void* value, u32 psr, BOOL read)
{
    TRKAccessFunc func = lbl_801E6338;

    if (read) {
        func.instr[0] = 0xF0030000 | (psr << 21); // psq_st
    } else {
        func.instr[0] = 0xE0030000 | (psr << 21); // psq_l
    }
    return TRKPPCAccessSpecialReg(value, func.instr);
}

static inline DSError TRKPPCAccessFPRegister(void* value, u32 fpr, BOOL read)
{
    DSError error = 0;
    TRKAccessFunc func = lbl_801E6360;

    if (fpr < 0x20) {
        if (read) {
            func.instr[0] = 0xD8030000 | (fpr << 21); // stfd
        } else {
            func.instr[0] = 0xC8030000 | (fpr << 21); // lfd
        }
        error = TRKPPCAccessSpecialReg(value, func.instr);
    } else if (fpr == 0x20) {
        *(u64*)value &= 0xFFFFFFFF;
    } else if (fpr == 0x21) {
        if (!read) {
            ((u32*)value)[0] = ((u32*)value)[1];
        }
        error = TRKPPCAccessSPR(value, 1022, read); // FPECR
        if (read) {
            *(u64*)value = *(u32*)value & 0xFFFFFFFFLL;
        }
    }
    return error;
}

DSError fn_8000F810(u32 addr, u32 length, u8 readWriteable)
{
    DSError error = DS_InvalidMemory;
    u8* start = (u8*)addr;
    u8* end = (u8*)addr + (length - 1);
    int i;

    if (end < start) {
        return DS_InvalidMemory;
    }

    for (i = 0; i < 1; i++) {
        if (start <= lbl_801E6300[i].end && end >= lbl_801E6300[i].start) {
            if ((readWriteable == 0 && !lbl_801E6300[i].readable) ||
                (readWriteable == 1 && !lbl_801E6300[i].writeable)) {
                error = DS_InvalidMemory;
            } else {
                error = 0;
                if (start < lbl_801E6300[i].start) {
                    error = fn_8000F810((u32)start, lbl_801E6300[i].start - start, readWriteable);
                }
                if (error == 0 && end > lbl_801E6300[i].end) {
                    error = fn_8000F810((u32)lbl_801E6300[i].end, end - lbl_801E6300[i].end, readWriteable);
                }
            }
            break;
        }
    }
    return error;
}

// TRKTargetAccessMemory
DSError fn_8000F6C4(void* data, u32 start, u32* length, int options, BOOL read)
{
    DSError error;
    u32 msr;
    u32 userMsr;
    u32 addr;
    TRKExceptionStatus saved = gTRKExceptionStatus_801EEB14;
    gTRKExceptionStatus_801EEB14.exceptionDetected = FALSE;

    addr = fn_8000FBC0(start);
    error = fn_8000F810(addr, *length, !read);
    if (error != 0) {
        *length = 0;
    } else {
        msr = fn_8000DF48();
        userMsr = msr | (CPU_MSR & 0x10);
        if (read) {
            fn_8000DF58(data, (void*)addr, *length, msr, userMsr);
        } else {
            fn_8000DF58((void*)addr, data, *length, userMsr, msr);
            fn_8000DE58(addr, *length);
            if (start != addr) {
                fn_8000DE58(start, *length);
            }
        }
    }

    if (gTRKExceptionStatus_801EEB14.exceptionDetected) {
        *length = 0;
        error = DS_CWDSException;
    }
    gTRKExceptionStatus_801EEB14 = saved;
    return error;
}

// TRKTargetReadInstruction
DSError fn_8000F678(void* data, u32 start)
{
    u32 length = 4;
    DSError error = fn_8000F6C4(data, start, &length, 0, TRUE);

    if (error == 0 && length != 4) {
        error = DS_InvalidMemory;
    }
    return error;
}

// TRKTargetAccessDefault
DSError fn_8000F584(u32 first, u32 last, void* b, u32* size, BOOL read)
{
    DSError error;
    u32 count;
    u32* data;
    TRKExceptionStatus saved;

    if (last > 0x24) {
        return DS_InvalidRegister;
    }

    saved = gTRKExceptionStatus_801EEB14;
    gTRKExceptionStatus_801EEB14.exceptionDetected = FALSE;

    data = gTRKCPUState.gpr + first;
    count = last - first + 1;
    *size = count * sizeof(u32);

    if (read) {
        error = fn_80009FE8(b, data, count);
    } else {
        error = fn_80009B78(b, data, count);
    }

    if (gTRKExceptionStatus_801EEB14.exceptionDetected) {
        *size = 0;
        error = DS_CWDSException;
    }
    gTRKExceptionStatus_801EEB14 = saved;
    return error;
}

// TRKTargetAccessFP
DSError fn_8000F0B8(u32 first, u32 last, void* b, u32* size, BOOL read)
{
    u64 temp;
    DSError error;
    TRKExceptionStatus saved;
    u32 current;

    if (last > 0x21) {
        return DS_InvalidRegister;
    }

    saved = gTRKExceptionStatus_801EEB14;
    gTRKExceptionStatus_801EEB14.exceptionDetected = FALSE;

    fn_8000DF50(fn_8000DF48() | 0x2000);

    *size = 0;
    error = 0;
    for (current = first; current <= last && error == 0; current++, *size += sizeof(u64)) {
        if (read) {
            TRKPPCAccessFPRegister(&temp, current, read);
            error = fn_8000A14C(b, temp);
        } else {
            fn_80009D00(b, &temp);
            error = TRKPPCAccessFPRegister(&temp, current, read);
        }
    }

    if (gTRKExceptionStatus_801EEB14.exceptionDetected) {
        *size = 0;
        error = DS_CWDSException;
    }
    gTRKExceptionStatus_801EEB14 = saved;
    return error;
}

// TRKTargetAccessExtended1
DSError fn_8000EF48(u32 first, u32 last, void* b, u32* size, BOOL read)
{
    TRKExceptionStatus saved;
    DSError error;
    u32* data;
    int count;

    if (last > 0x60) {
        return DS_InvalidRegister;
    }

    saved = gTRKExceptionStatus_801EEB14;
    gTRKExceptionStatus_801EEB14.exceptionDetected = FALSE;

    *size = 0;
    // retail leaves the error unset when first > last: r3 still holds `first`
    error = first;
    if (first <= last) {
        data = gTRKCPUState.extended1 + first;
        count = last - first + 1;
        *size += count * sizeof(u32);

        if (read) {
            error = fn_80009FE8(b, data, count);
        } else {
            if (data <= &CPU_TBU && data + count - 1 >= &CPU_TBL) {
                gTRKRestoreFlags.TBR = 1;
            }
            if (data <= &CPU_DEC && data + count - 1 >= &CPU_DEC) {
                gTRKRestoreFlags.DEC = 1;
            }
            error = fn_80009B78(b, data, count);
        }
    }

    if (gTRKExceptionStatus_801EEB14.exceptionDetected) {
        *size = 0;
        error = DS_CWDSException;
    }
    gTRKExceptionStatus_801EEB14 = saved;
    return error;
}

// TRKTargetAccessExtended2
DSError fn_8000EB10(u32 first, u32 last, void* b, u32* size, BOOL read)
{
    TRKExceptionStatus saved;
    u32 i;
    u32 reg[1];
    u32 value[2];
    DSError error;

    if (last > 0x1F) {
        return DS_InvalidRegister;
    }

    saved = gTRKExceptionStatus_801EEB14;
    gTRKExceptionStatus_801EEB14.exceptionDetected = FALSE;

    TRKPPCAccessSPR(reg, 920, TRUE); // HID2
    reg[0] |= 0xA0000000;
    TRKPPCAccessSPR(reg, 920, FALSE);
    reg[0] = 0;
    TRKPPCAccessSPR(reg, 912, FALSE); // GQR0

    *size = 0;
    error = 0;
    for (i = first; i <= last && error == 0; i++) {
        if (read) {
            error = TRKPPCAccessPairedSingleRegister(value, i, read);
            error = fn_8000A14C(b, *(u64*)value);
        } else {
            error = fn_80009D00(b, (u64*)value);
            error = TRKPPCAccessPairedSingleRegister(value, i, read);
        }
        *size += sizeof(u64);
    }

    if (gTRKExceptionStatus_801EEB14.exceptionDetected) {
        *size = 0;
        error = DS_CWDSException;
    }
    gTRKExceptionStatus_801EEB14 = saved;
    return error;
}

// TRKTargetCPUType
DSError fn_8000EAE8(u8* out)
{
    out[0] = 2;
    out[1] = 0;
    out[2] = 1;
    out[3] = 10;
    return 0;
}

// TRKTargetSupportMask
DSError fn_8000EA44(u8* mask)
{
    mask[0] = 0x7A;
    mask[1] = 0;
    mask[2] = 0x4F;
    mask[3] = 7;
    mask[4] = 0;
    mask[5] = 0;
    mask[6] = 0;
    mask[7] = 0;
    mask[8] = 0;
    mask[9] = 0;
    mask[10] = 0;
    mask[11] = 0;
    mask[12] = 0;
    mask[13] = 0;
    mask[14] = 0;
    mask[15] = 0;
    mask[16] = 1;
    mask[17] = 0;
    mask[18] = 3;
    mask[19] = 0;
    mask[20] = 0;
    mask[21] = 0;
    mask[22] = 0;
    mask[23] = 0;
    mask[24] = 0;
    mask[25] = 0;
    mask[26] = 3;
    mask[27] = 0;
    mask[28] = 0;
    mask[29] = 0;
    mask[30] = 0;
    mask[31] = 0x80;
    return 0;
}

// TRKTargetVersions
DSError fn_8000E9E4(u8* out)
{
    out[0] = 0;
    out[1] = fn_8000FFA8();
    out[2] = gTRKBigEndian;
    out[3] = 4;
    out[4] = 8;
    out[5] = 4;
    out[6] = 8;
    return 0;
}

void TRKPostInterruptEvent(void)
{
    int type;
    u32 instr;
    TRKEvent event;

    if (gTRKState.inputActivated) {
        gTRKState.inputActivated = FALSE;
    } else {
        switch ((u16)CPU_EXCEPTION_ID) {
        case 0xD00:
        case 0x700:
            fn_8000F678(&instr, gTRKCPUState.pc);
            if (instr == 0x0FE00000) {
                type = 5;
            } else {
                type = 3;
            }
            break;
        default:
            type = 4;
            break;
        }
        fn_80009614(&event, type);
        fn_8000962C(&event);
    }
}

static inline void TRKTargetDoStep(void)
{
    lbl_801EEB24.active = TRUE;
    CPU_MSR |= 0x400;
    if (lbl_801EEB24.type == 0 || lbl_801EEB24.type == 0x10) {
        lbl_801EEB24.count--;
    }
    gTRKState.isStopped = FALSE;
}

static inline BOOL TRKTargetStepDone(void)
{
    BOOL result = TRUE;

    if (lbl_801EEB24.active && (u16)CPU_EXCEPTION_ID == 0xD00) {
        switch (lbl_801EEB24.type) {
        case 0:
            if (lbl_801EEB24.count > 0) {
                result = FALSE;
            }
            break;
        case 1:
            if (gTRKCPUState.pc >= lbl_801EEB24.rangeStart && gTRKCPUState.pc <= lbl_801EEB24.rangeEnd) {
                result = FALSE;
            }
            break;
        }
    }
    return result;
}

static inline BOOL TRKTargetCheckStep(void)
{
    if (lbl_801EEB24.active) {
        CPU_MSR &= ~0x400;
        if (TRKTargetStepDone()) {
            lbl_801EEB24.active = FALSE;
        } else {
            TRKTargetDoStep();
        }
    }
    return lbl_801EEB24.active;
}

DSError TRKTargetInterrupt(TRKEvent* event)
{
    DSError error = 0;

    switch (event->type) {
    case 3:
    case 4:
        if (TRKTargetCheckStep() == FALSE) {
            gTRKState.isStopped = TRUE;
            error = fn_8000DD80(0x90);
        }
        break;
    }
    return error;
}

// TRKTargetAddStopInfo
DSError fn_8000E6E4(void* b)
{
    u32 instr;
    int i;
    DSError error;

    error = fn_8000A248(b, gTRKCPUState.pc);
    if (error == 0) {
        error = fn_8000F678(&instr, gTRKCPUState.pc);
    }
    if (error == 0) {
        error = fn_8000A248(b, instr);
    }
    if (error == 0) {
        error = fn_8000A320(b, CPU_EXCEPTION_ID);
    }
    if (error == 0) {
        for (i = 0; i < 32; i++) {
            error = fn_8000A248(b, (u16)gTRKCPUState.gpr[i]);
        }
        for (i = 0; i < 32; i++) {
            error = fn_8000A14C(b, (u16)gTRKCPUState.fpr[i]);
        }
    }
    return error;
}

// TRKTargetAddExceptionInfo
DSError fn_8000E660(void* b)
{
    u32 instr;
    DSError error;

    error = fn_8000A248(b, gTRKExceptionStatus_801EEB14.info.PC);
    if (error == 0) {
        error = fn_8000F678(&instr, gTRKExceptionStatus_801EEB14.info.PC);
    }
    if (error == 0) {
        error = fn_8000A248(b, instr);
    }
    if (error == 0) {
        error = fn_8000A320(b, gTRKExceptionStatus_801EEB14.info.exceptionID);
    }
    return error;
}

// TRKTargetSingleStep
DSError fn_8000E5F4(u32 count, BOOL stepOver)
{
    if (stepOver) {
        return DS_Unsupported;
    }
    lbl_801EEB24.type = 0;
    lbl_801EEB24.count = count;
    TRKTargetDoStep();
    return 0;
}

// TRKTargetStepOutOfRange
DSError fn_8000E578(u32 rangeStart, u32 rangeEnd, BOOL stepOver)
{
    if (stepOver) {
        return DS_Unsupported;
    }
    lbl_801EEB24.type = 1;
    lbl_801EEB24.rangeStart = rangeStart;
    lbl_801EEB24.rangeEnd = rangeEnd;
    TRKTargetDoStep();
    return 0;
}

// TRKTargetGetPC
u32 fn_8000E568(void)
{
    return gTRKCPUState.pc;
}

DSError TRKTargetSupportRequest(void)
{
    u8 ioResult;
    u32 position;
    TRKEvent event;
    u8 command;
    DSError error;
    u32* length;

    command = gTRKCPUState.gpr[3];
    if (command != 0xD1 && command != 0xD0 && command != 0xD2 && command != 0xD3 && command != 0xD4) {
        fn_80009614(&event, 4);
        fn_8000962C(&event);
        return 0;
    } else if (command == 0xD2) {
        error = fn_8000D758(gTRKCPUState.gpr[4], gTRKCPUState.gpr[5], gTRKCPUState.gpr[6], &ioResult);
        if (ioResult == 0 && error != 0) {
            ioResult = 1;
        }
        gTRKCPUState.gpr[3] = ioResult;
    } else if (command == 0xD3) {
        error = fn_8000D638(gTRKCPUState.gpr[4], &ioResult);
        if (ioResult == 0 && error != 0) {
            ioResult = 1;
        }
        gTRKCPUState.gpr[3] = ioResult;
    } else if (command == 0xD4) {
        position = *(u32*)gTRKCPUState.gpr[5];
        error = fn_8000D4A8(gTRKCPUState.gpr[4], &position, gTRKCPUState.gpr[6], &ioResult);
        if (ioResult == 0 && error != 0) {
            ioResult = 1;
        }
        gTRKCPUState.gpr[3] = ioResult;
        *(u32*)gTRKCPUState.gpr[5] = position;
    } else {
        length = (u32*)gTRKCPUState.gpr[5];
        error = fn_8000DAA4(gTRKCPUState.gpr[4], gTRKCPUState.gpr[6], length, &ioResult, TRUE, command == 0xD1);
        if (ioResult == 0 && error != 0) {
            ioResult = 1;
        }
        gTRKCPUState.gpr[3] = ioResult;
        if (command == 0xD1) {
            fn_8000DE58(gTRKCPUState.gpr[6], *length);
        }
    }

    gTRKCPUState.pc += 4;
    return error;
}

// TRKTargetFlushCache
DSError fn_8000E324(u8 options, u32 start, u32 end)
{
    if (start < end) {
        fn_8000DE58(start, end - start);
        return 0;
    }
    return DS_InvalidMemory;
}

BOOL TRKTargetStopped(void)
{
    return gTRKState.isStopped;
}

void TRKTargetSetStopped(uint stopped)
{
    gTRKState.isStopped = stopped;
}

// TRKTargetStop
DSError fn_8000E2EC(void)
{
    gTRKState.isStopped = TRUE;
    return 0;
}

void TRKTargetSetInputPendingPtr(void* ptr)
{
    gTRKState.inputPendingPtr = (u8*)ptr;
}

// TRKTargetTranslate (a separate file in the original: retail calls it)
#pragma dont_inline on
u32 fn_8000FBC0(u32 addr)
{
    if (addr >= lbl_80230658 && addr < lbl_80230658 + 0x4000 && (CPU_DBAT3U & 3)) {
        return addr;
    }
    if (addr >= 0x7E000000 && addr <= 0x80000000) {
        return addr;
    }
    return (addr & 0x3FFFFFFF) | 0x80000000;
}
#pragma dont_inline reset

DSError TRKInitializeTarget(void)
{
    gTRKState.isStopped = TRUE;
    gTRKState.msr = fn_8000DF48();
    lbl_80230658 = 0xE0000000;
    return 0;
}

asm void InitMetroTRK(void)
{
    nofralloc
    subi r1, r1, 0x4
    stw r3, 0x0(r1)
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    stmw r0, 0x0(r3)
    lwz r4, 0x0(r1)
    addi r1, r1, 0x4
    stw r1, 0x4(r3)
    stw r4, 0xc(r3)
    mflr r4
    stw r4, 0x84(r3)
    stw r4, 0x80(r3)
    mfcr r4
    stw r4, 0x88(r3)
    mfmsr r4
    ori r3, r4, 0x8000
    xori r3, r3, 0x8000
    mtmsr r3
    mtsrr1 r4
    bl TRKSaveExtended1Block
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    opword 0xB8030000 // lmw r0, 0(r3)
    li r0, 0x0
    mtspr 1010, r0 // IABR
    mtspr 1013, r0 // DABR
    lis r1, _db_stack_addr@h
    ori r1, r1, _db_stack_addr@l
    mr r3, r5
    bl InitMetroTRKCommTable
    cmpwi r3, 0x1
    bne start
    lwz r4, 0x84(r3)
    mtlr r4
    opword 0xB8030000 // lmw r0, 0(r3)
    blr
start:
    b TRK_main
}

asm void fn_8000FAD8(void)
{
    nofralloc
    opword 0x0FE00000 // twui r0, 0
    blr
}

asm void fn_8000FAD0(void)
{
    nofralloc
    opword 0x0FE00000 // twui r0, 0
    blr
}

asm void fn_8000FAC8(void)
{
    nofralloc
    opword 0x0FE00000 // twui r0, 0
    blr
}

asm void fn_8000FAC0(void)
{
    nofralloc
    opword 0x0FE00000 // twui r0, 0
    blr
}

asm void TRKInterruptHandlerEnableInterrupts(void)
{
    nofralloc
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r0, 0x8c(r2)
    sync
    mtmsr r0
    sync
    lwz r0, 0x80(r2)
    mtlr r0
    lwz r0, 0x84(r2)
    mtctr r0
    lwz r0, 0x88(r2)
    mtxer r0
    lwz r0, 0x94(r2)
    mtdsisr r0
    lwz r0, 0x90(r2)
    mtdar r0
    lmw r3, 0xc(r2)
    lwz r0, 0x0(r2)
    lwz r1, 0x4(r2)
    lwz r2, 0x8(r2)
    b TRKPostInterruptEvent
}

asm void TRKSwapAndGo(void)
{
    nofralloc
    lis r3, gTRKState@h
    ori r3, r3, gTRKState@l
    stmw r0, 0x0(r3)
    mfmsr r0
    stw r0, 0x8c(r3)
    mflr r0
    stw r0, 0x80(r3)
    mfctr r0
    stw r0, 0x84(r3)
    mfxer r0
    stw r0, 0x88(r3)
    mfdsisr r0
    stw r0, 0x94(r3)
    mfdar r0
    stw r0, 0x90(r3)
    li r1, -0x7ffe
    nor r1, r1, r1
    mfmsr r3
    and r3, r3, r1
    mtmsr r3
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, 0xa0(r2)
    lbz r2, 0x0(r2)
    cmpwi r2, 0x0
    beq go
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    li r3, 0x1
    stb r3, 0x9c(r2)
    b TRKInterruptHandlerEnableInterrupts
go:
    lis r2, gTRKExceptionStatus_801EEB14@h
    ori r2, r2, gTRKExceptionStatus_801EEB14@l
    li r3, 0x0
    stb r3, 0xc(r2)
    bl TRKRestoreExtended1Block
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    lmw r27, 0x80(r2)
    mtsrr0 r27
    mtlr r28
    mtcrf 255, r29
    mtctr r30
    mtxer r31
    lmw r3, 0xc(r2)
    lwz r0, 0x0(r2)
    lwz r1, 0x4(r2)
    lwz r2, 0x8(r2)
    rfi
}

asm void TRKExceptionHandler(void)
{
    nofralloc
    lis r2, gTRKExceptionStatus_801EEB14@h
    ori r2, r2, gTRKExceptionStatus_801EEB14@l
    sth r3, 0x8(r2)
    mfsrr0 r3
    stw r3, 0x0(r2)
    lhz r3, 0x8(r2)
    cmpwi r3, 0x200
    beq skip
    cmpwi r3, 0x300
    beq skip
    cmpwi r3, 0x400
    beq skip
    cmpwi r3, 0x600
    beq skip
    cmpwi r3, 0x700
    beq skip
    cmpwi r3, 0x800
    beq skip
    cmpwi r3, 0x1000
    beq skip
    cmpwi r3, 0x1100
    beq skip
    cmpwi r3, 0x1200
    beq skip
    cmpwi r3, 0x1300
    beq skip
    b done
skip:
    mfsrr0 r3
    addi r3, r3, 0x4
    mtsrr0 r3
done:
    lis r2, gTRKExceptionStatus_801EEB14@h
    ori r2, r2, gTRKExceptionStatus_801EEB14@l
    li r3, 0x1
    stb r3, 0xd(r2)
    mfsprg r3, 3
    mtcrf 255, r3
    mfsprg r2, 1
    mfsprg r3, 2
    rfi
}
