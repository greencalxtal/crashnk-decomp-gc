// runtime unit .text 0x80010080-0x80010538
// MetroTRK and debugger comm: InitializeProgramEndTrap, TRK_board_display,
// the EXI2 reserve pair, the DB comm table functions (fn_80010168 read,
// fn_80010258 / fn_80010280 write side), fn_80010360, TRKInitializeIntDrivenUART,
// InitMetroTRKCommTable, TRKEXICallBack and TRKTargetContinue.
// gDBCommTable is the 7-entry function table at .data 0x801EEB78; entry i is at
// byte offset 4*i (0 init, 1 interrupts, 2 query, 3 read, 4 write, 5 open/reserve,
// 6 close/unreserve). Each entry is called with the table pointer as r3 (the
// retail code does that for every table call except the read/write ones).
#include "types.h"

extern "C" {

void* gDBCommTable[7] = {0};
// .data bytes of the string table that other units reference by name.
u8 lbl_801EEB98[8] = {0x07, 0x00, 0x3d, 0x74, 0x07, 0x00, 0x3d, 0x78};

// Receive side: wrCount at +0 is the write index of lbl_80231784, rdPos/rdLen at
// +4/+8 are the read cursor of rdBuf at +0x10.
typedef struct DBRxState {
    s32 wrCount;
    s32 rdPos;
    s32 rdLen;
    s32 _0C;
    u8 rdBuf[0x110A];
} DBRxState;
DBRxState lbl_80230668;
u8 lbl_80231784[0x110C];

void PPCHalt(void);
void* fn_80003268(void* dest, const void* src, u32 count);
void ICInvalidateRange(void* addr, u32 nBytes);
void DCFlushRange(void* addr, u32 nBytes);
void OSReport(const char* msg, ...);
s32 OSEnableScheduler(void);
int Hu_IsStub(void);
int AMC_IsStub(void);
void DBInitComm(int* inputFlagPtr, int* mtrCallback);
void DBInitInterrupts(void);
void DBQueryData(void);
void DBRead(void);
void DBWrite(void);
void DBOpen(void);
void DBClose(void);
void EXI2_Init(void);
void EXI2_EnableInterrupts(void);
void EXI2_Poll(void);
void EXI2_ReadN(void);
void EXI2_WriteN(void);
void EXI2_Reserve(void);
void EXI2_Unreserve(void);
void TRKLoadContext(void* ctx, u32 value);
void TRKEXICallBack(s32 chan, void* ctx);
void TRKTargetSetStopped(unsigned int);
void TRKSwapAndGo(void);
void* memset(void*, int, unsigned long);

void UnreserveEXI2Port(void);
void ReserveEXI2Port(void);

// Each entry is called with the table as its only argument (r3).
typedef void (*DBCallTable)(void*);

void InitializeProgramEndTrap(void)
{
    void* halt = (void*)PPCHalt;
    fn_80003268((u8*)halt + 4, "\0END", 4);
    ICInvalidateRange((u8*)halt + 4, 4);
    DCFlushRange((u8*)halt + 4, 4);
}

void TRK_board_display(const char* msg)
{
    OSReport("%s\n", msg);
}

void UnreserveEXI2Port(void)
{
    ((DBCallTable)gDBCommTable[6])((void*)gDBCommTable);
}

void ReserveEXI2Port(void)
{
    ((DBCallTable)gDBCommTable[5])((void*)gDBCommTable);
}

// Read side: hand out one byte of the buffer per call, refilling it from the
// table's query/read entries when the cursor reaches the end.
int fn_80010168(u8* dst)
{
    int ret = 4;
    if (lbl_80230668.rdPos >= lbl_80230668.rdLen) {
        int n;
        int st;
        lbl_80230668.rdPos = 0;
        n = ((int (*)(void*))gDBCommTable[2])((void*)gDBCommTable);
        lbl_80230668.rdLen = n;
        if (n > 0) {
            if (n > 0x110A) {
                lbl_80230668.rdLen = 0x110A;
            }
            st = ((int (*)(void*, u32))gDBCommTable[3])(lbl_80230668.rdBuf, lbl_80230668.rdLen);
            ret = (st != 0) ? -1 : 0;
            if (st != 0) {
                lbl_80230668.rdLen = 0;
            }
        }
    }
    if (lbl_80230668.rdPos < lbl_80230668.rdLen) {
        *dst = lbl_80230668.rdBuf[lbl_80230668.rdPos];
        lbl_80230668.rdPos = lbl_80230668.rdPos + 1;
        ret = 0;
    }
    return ret;
}

// Write side: append one byte to lbl_80231784.
int fn_80010258(int c)
{
    s32 n = lbl_80230668.wrCount;
    lbl_80231784[n] = (u8)c;
    lbl_80230668.wrCount = n + 1;
    return 0;
}

// Flush the write buffer through table entry 4 once it is full (0x800 bytes,
// zero-padded) or when the caller asks; returns -1 if the write failed.
int fn_80010280(void)
{
    int ret = 0;
    s32 n = lbl_80230668.wrCount;
    if (n < 0x800) {
        memset(lbl_80231784 + n, 0, 0x800 - n);
        n = 0x800;
    }
    lbl_80230668.wrCount = n;
    if (n != 0) {
        int r = ((int (*)(void*))gDBCommTable[4])(lbl_80231784);
        lbl_80230668.wrCount = 0;
        ret = (r != 0) ? -1 : 0;
    }
    return ret;
}

void fn_80010360(void)
{
    ((DBCallTable)gDBCommTable[1])((void*)gDBCommTable);
}

// Passes the 4th argument to table entry 0 with TRKEXICallBack as the callback.
int TRKInitializeIntDrivenUART(u32 a, u32 b, u32 c, void* d)
{
    (void)a;
    (void)b;
    ((int (*)(void*, void*, u32, void*))gDBCommTable[0])(d, (void*)TRKEXICallBack, c, d);
    return 0;
}

// mode 1 selects the GDEV table (DB*), anything else the AMC DDH table (EXI2_*).
// Returns the stub's result in r3, as the retail code leaves it.
int InitMetroTRKCommTable(int mode)
{
    int ret;
    if (mode == 1) {
        OSReport("MetroTRK : Set to GDEV hardware\n");
        ret = Hu_IsStub();
        gDBCommTable[0] = (void*)DBInitComm;
        gDBCommTable[1] = (void*)DBInitInterrupts;
        gDBCommTable[2] = (void*)DBQueryData;
        gDBCommTable[3] = (void*)DBRead;
        gDBCommTable[4] = (void*)DBWrite;
        gDBCommTable[5] = (void*)DBOpen;
        gDBCommTable[6] = (void*)DBClose;
    } else {
        OSReport("MetroTRK : Set to AMC DDH hardware\n");
        ret = AMC_IsStub();
        gDBCommTable[0] = (void*)EXI2_Init;
        gDBCommTable[1] = (void*)EXI2_EnableInterrupts;
        gDBCommTable[2] = (void*)EXI2_Poll;
        gDBCommTable[3] = (void*)EXI2_ReadN;
        gDBCommTable[4] = (void*)EXI2_WriteN;
        gDBCommTable[5] = (void*)EXI2_Reserve;
        gDBCommTable[6] = (void*)EXI2_Unreserve;
    }
    return ret;
}

void TRKEXICallBack(s32 chan, void* ctx)
{
    (void)chan;
    OSEnableScheduler();
    TRKLoadContext(ctx, 0x500);
}

int TRKTargetContinue(void)
{
    TRKTargetSetStopped(0);
    UnreserveEXI2Port();
    TRKSwapAndGo();
    ReserveEXI2Port();
    return 0;
}

} // extern "C"
