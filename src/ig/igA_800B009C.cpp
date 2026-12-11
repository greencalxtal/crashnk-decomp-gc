// Engine unit .text 0x800B009C..0x800B0158: fills twelve global slots with
// freshly created engine objects, each after a fn_8004E1C0 pool call
// (1 function). Reconstructed from the retail disassembly; every call's
// arguments were traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igU8 u8;

extern "C" {
extern u8 lbl_80239C18[];
extern void fn_8004E1C0();
extern void* fn_800A3F74();
extern void* fn_800A4208();
extern void* fn_800A449C();
extern void* fn_800A4730();
extern void* fn_800A49C4();
extern void* fn_800A5214();
extern void* fn_800A54A8();
extern void* fn_800A4F80();
extern void* fn_800A573C();
extern void* fn_800A37B8();
extern void* fn_800A3A4C();
extern void* fn_800A3CE0();
}

extern "C" void fn_800B009C() {
    fn_8004E1C0();
    *(void**)(lbl_80239C18 + 0x108) = fn_800A3F74();
    fn_8004E1C0();
    *(void**)(lbl_80239C18 + 0x10C) = fn_800A4208();
    fn_8004E1C0();
    *(void**)(lbl_80239C18 + 0x110) = fn_800A449C();
    fn_8004E1C0();
    *(void**)(lbl_80239C18 + 0x114) = fn_800A4730();
    fn_8004E1C0();
    *(void**)(lbl_80239C18 + 0x118) = fn_800A49C4();
    fn_8004E1C0();
    *(void**)(lbl_80239C18 + 0x120) = fn_800A5214();
    fn_8004E1C0();
    *(void**)(lbl_80239C18 + 0x124) = fn_800A54A8();
    fn_8004E1C0();
    *(void**)(lbl_80239C18 + 0x11C) = fn_800A4F80();
    fn_8004E1C0();
    *(void**)(lbl_80239C18 + 0x128) = fn_800A573C();
    fn_8004E1C0();
    *(void**)(lbl_80239C18 + 0xFC) = fn_800A37B8();
    fn_8004E1C0();
    *(void**)(lbl_80239C18 + 0x100) = fn_800A3A4C();
    fn_8004E1C0();
    *(void**)(lbl_80239C18 + 0x104) = fn_800A3CE0();
}
