// Engine unit .text 0x80096340..0x80096444: a five-field emitter and a
// two-slot forward pair (2 functions, equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
void fn_800E4B24(igS32, igS32);
void fn_800E4B30(igS32, igS32);
void fn_800E4B3C(igS32, igS32, igS32, igS32);
void fn_800E4B44(igS32, igS32);
void fn_800E4B50(igS32, igS32);
}

struct EmitSource {
    igU8 _00[0x0C];
    igS32 f0C; // 0x0C
    igS32 f10; // 0x10
    igS32 f14; // 0x14
    igS32 f18; // 0x18
    igS32 f1C; // 0x1C
    igS32 f20; // 0x20
    igS32 f24; // 0x24
};

extern "C" void fn_80096340(EmitSource* src, igS32 out) {
    fn_800E4B3C(out, src->f1C, src->f20, src->f24);
    fn_800E4B24(out, src->f0C);
    fn_800E4B30(out, src->f10);
    fn_800E4B44(out, src->f18);
    fn_800E4B50(out, src->f14);
}

extern "C" void fn_800963B8(void** arg0, void** arg1) {
    void* a0 = *arg0;
    void* a1 = *arg1;
    ((void (*)(void*, void*))(*(void***)a0)[0x74 / 4])(
        a0, ((void* (*)(void*))(*(void***)a1)[0x278 / 4])(a1));
    ((void (*)(void*, void*))(*(void***)a0)[0x7C / 4])(
        a0, ((void* (*)(void*))(*(void***)a1)[0x280 / 4])(a1));
}
