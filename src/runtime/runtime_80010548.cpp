// runtime unit .text 0x80010548-0x80010750
// fn_80010548 (stores the flag byte read by fn_80010538 in the twin), the MSL
// console hooks __close_console, fn_800105D8 (the __write_console shape) and
// __read_console. The console hooks go through fn_8000FAC0 / fn_8000FAD0 with a
// TRK op code (0xd0 write, 0xd1 read, 0xd3 close) and map its low status byte
// to the MSL result: 0 stays 0, 2 stays 2, every other code becomes 1.
#include "types.h"

extern "C" {

// The owned .bss words, each at its symbols.txt address (other units reference
// them by name). Sizes follow symbols.txt; the 0x802328D6 pad keeps lbl_802328D8 at
// its address.
u8 lbl_80232890[8];
u8 lbl_80232898[0x3C];
u8 lbl_802328D4;
u8 lbl_802328D5;
u8 pad_802328D6[2];
u8 lbl_802328D8[0x20];
u8 lbl_802328F8[0xF];
u8 lbl_80232907;
u8 lbl_80232908;
u8 lbl_80232909;
u8 lbl_8023290A[0xB];
u8 lbl_80232915[9];
u8 lbl_8023291E;
u8 lbl_8023291F;

u32 fn_80010538(void);
int fn_8000D498(void);
u32 fn_8000FAC0(u32 op, u32 flag, u32* io, u8* buf);
u32 fn_8000FAD0(u32 op, u32 handle);

void fn_80010548(u32 v)
{
    lbl_80232890[0] = (u8)v;
}

static int con_status(u32 st)
{
    u8 b = (u8)st;
    if (b == 0) {
        return 0;
    }
    if (b == 2) {
        return 2;
    }
    return 1;
}

int __close_console(u32 handle)
{
    if (fn_8000D498() == 0) {
        return 1;
    }
    return con_status(fn_8000FAD0(0xd3, handle));
}

// Shared body of fn_800105D8 (write, flag 1) and __read_console (read, flag 0):
// the flag byte from fn_80010538 gates the call, then the count is passed
// in and out through a local.
static int con_io(u32 op, u32 flag, u8* buffer, u32* count)
{
    if ((u8)fn_80010538() == 0) {
        return 1;
    }
    if (fn_8000D498() == 0) {
        return 1;
    }
    u32 io = *count;
    u32 st = fn_8000FAC0(op, flag, &io, buffer);
    *count = io;
    return con_status(st);
}

int fn_800105D8(u32 handle, u8* buffer, u32* count, void* idle)
{
    (void)handle;
    (void)idle;
    return con_io(0xd0, 1, buffer, count);
}

int __read_console(u32 handle, u8* buffer, u32* count, void* idle)
{
    (void)handle;
    (void)idle;
    return con_io(0xd1, 0, buffer, count);
}

} // extern "C"
