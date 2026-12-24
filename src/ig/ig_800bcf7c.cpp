// Engine unit .text 0x800BCF7C..0x800BD1CC: fn_800BCF7C, fn_800BCFB4 (halfword
// swap and DXT index remap of a block list), fn_800BD020 (state update and slot
// 0x7C call), fn_800BD088 (format setup of the texture object).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
void* memset(void* dst, int value, unsigned long size);
void fn_800BDA60(void* p);
void fn_800BD088(void* self);
}

// Calls the virtual method at vtable offset `off` of self (no arguments).
static void callSlot(void* self, igU32 off) {
    char* vt = *(char**)self;
    void (*fn)(void*) = *(void (**)(void*))(vt + off);
    fn(self);
}

extern "C" void fn_800BCF7C(void* self) {
    if (*(igU32*)((char*)self + 0x18) == 0x67)
        callSlot(self, 0x7C);
}

// For each 8-byte block: swap the bytes of each 16-bit half of the first word,
// then remap the bytes of the second word through a table (fn_800BDA60).
extern "C" void fn_800BCFB4(igS32 count, void* data) {
    igU8* p = (igU8*)data;
    for (igS32 i = 0; i < count; i += 2, p += 8) {
        igU32 w = *(igU32*)p;
        *(igU32*)p = ((w & 0xFF00FF00) >> 8) | ((w & 0x00FF00FF) << 8);
        fn_800BDA60(p + 4);
    }
}

extern "C" void fn_800BD020(void* self) {
    fn_800BD088(self);
    igU32* state = (igU32*)((char*)self + 0x18);
    if (*state == 0x64 || *state == 0)
        *state = 0x64;
    if (*state != 0x67)
        callSlot(self, 0x7C);
}

// Texture format setup: for the formats 0x22 and 0xD..0x10 (DXT), sets the
// block fourCC and the data size, then converts the data (fn_800BCFB4).
extern "C" void fn_800BD088(void* self_) {
    char* self = (char*)self_;
    igU32 fmt = *(igU32*)(self + 0x2C);
    if (!(fmt == 0x22 || (fmt >= 0xD && fmt <= 0x10)))
        return;
    *(igU8*)(self + 0x50) = 1;
    memset(self + 0x5C, 0, 0x7C);
    *(igU32*)(self + 0x5C) = 0x7C;
    *(igU32*)(self + 0x60) = 0x81007;
    *(igU32*)(self + 0x68) = *(igU32*)(self + 0x8);
    *(igU32*)(self + 0x64) = *(igU32*)(self + 0xC);
    *(igU32*)(self + 0x74) = 1;
    *(igU32*)(self + 0x70) = 0;
    *(igU32*)(self + 0xA4) = 0x20;
    *(igU32*)(self + 0xA8) = 4;
    igU32 blocks = (*(igU32*)(self + 0x8) >> 2) * (*(igU32*)(self + 0xC) >> 2);
    if (fmt == 0x22 || fmt == 0xD || fmt == 0xE) {
        *(igU32*)(self + 0xAC) = 0x31545844; /* "1TXD" */
        *(igU32*)(self + 0x6C) = blocks << 3;
    } else if (fmt == 0xF) {
        *(igU32*)(self + 0xAC) = 0x33545844;
        *(igU32*)(self + 0x6C) = blocks << 4;
    } else {
        *(igU32*)(self + 0xAC) = 0x35545844;
        *(igU32*)(self + 0x6C) = blocks << 4;
    }
    fn_800BCFB4(*(igS32*)(self + 0x6C) >> 2, *(void**)(self + 0x34));
}
