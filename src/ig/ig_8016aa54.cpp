// Engine unit .text 0x8016AA54..0x8016B0C8 (fn_8016AA54): registers the
// attribute fields of a class instance (self) on the meta object held in the
// engine globals (+0x38). The names are addresses inside lbl_80225180; each
// field call passes its name, the field address and its value as retail does.
// Retail tests each name address for zero; the addresses are constant and
// non-zero, so those branches are dropped here.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" {
extern char lbl_80225180[];
igS32 fn_80061E00(void* context, void* name, igS32 flag);
void fn_8013FF38(void* meta, igS32 idx, char* name, void* addr, igU32 value, igS32 flag);
void fn_8013FF58(void* meta, igS32 idx, char* name, void* addr, igU8 value, igS32 flag);
void fn_8013FEF8(void* meta, igS32 idx, char* name, void* addr, igU32 value, igS32 flag);
void fn_8013FF18(void* meta, igS32 idx, char* name, void* addr, igS32 zero, float value);
void fn_8013FF78(void* meta, igS32 idx, char* name, void* addr, void* sub, igS32 flag);
void fn_80140104(void* meta, igS32 idx, char* name, void* addr, void* sub, igS32 flag);
}

extern "C" void fn_8016AA54(void* self) {
    char* f = (char*)self;
    char* base = lbl_80225180;
    void* meta = *(void**)((char*)lbl_802329D0 + 0x38);

    igS32 idx = fn_80061E00(meta, base, 0);
    if (idx < 0) {
        idx = fn_80061E00(meta, base + 0x8, 0);
        if (idx < 0)
            return;
    }

    fn_8013FF38(meta, idx, base + 0x10, f, *(igU32*)f, 0);
    fn_8013FF58(meta, idx, base + 0x24, f + 0x4, f[0x4], 0);
    fn_8013FF58(meta, idx, base + 0x30, f + 0x5, f[0x5], 0);
    fn_80140104(meta, idx, base + 0x3C, f + 0x8, f + 0x8, 0);
    fn_80140104(meta, idx, base + 0x4C, f + 0x18, f + 0x18, 0);
    fn_80140104(meta, idx, base + 0x68, f + 0x28, f + 0x28, 0);
    fn_8013FF18(meta, idx, base + 0x7C, f + 0x38, 0, *(float*)(f + 0x38));
    fn_8013FF58(meta, idx, base + 0x94, f + 0x3C, f[0x3C], 0);
    fn_8013FF18(meta, idx, base + 0xA8, f + 0x40, 0, *(float*)(f + 0x40));
    fn_8013FF58(meta, idx, base + 0xC0, f + 0x44, f[0x44], 0);
    fn_8013FF18(meta, idx, base + 0xCC, f + 0x48, 0, *(float*)(f + 0x48));
    fn_8013FF18(meta, idx, base + 0xE0, f + 0x4C, 0, *(float*)(f + 0x4C));
    fn_8013FF78(meta, idx, base + 0xF0, f + 0x50, f + 0x50, 0);
    fn_8013FF58(meta, idx, base + 0xFC, f + 0x5C, f[0x5C], 0);
    fn_8013FF58(meta, idx, base + 0x10C, f + 0x5D, f[0x5D], 0);
    fn_8013FF58(meta, idx, base + 0x11C, f + 0x5E, f[0x5E], 0);
    fn_8013FF58(meta, idx, base + 0x12C, f + 0x5F, f[0x5F], 0);
    fn_8013FF58(meta, idx, base + 0x13C, f + 0x60, f[0x60], 0);
    fn_80140104(meta, idx, base + 0x154, f + 0x64, f + 0x64, 0);
    fn_80140104(meta, idx, base + 0x168, f + 0x74, f + 0x74, 0);
    fn_80140104(meta, idx, base + 0x17C, f + 0x84, f + 0x84, 0);
    fn_80140104(meta, idx, base + 0x190, f + 0x94, f + 0x94, 0);
    fn_8013FF58(meta, idx, base + 0x19C, f + 0xA4, f[0xA4], 0);
    fn_8013FF58(meta, idx, base + 0x1AC, f + 0xA5, f[0xA5], 0);
    fn_8013FF58(meta, idx, base + 0x1BC, f + 0xA6, f[0xA6], 0);
    fn_8013FF58(meta, idx, base + 0x1D0, f + 0xA7, f[0xA7], 0);
    fn_8013FF58(meta, idx, base + 0x1E8, f + 0xA8, f[0xA8], 0);
    fn_8013FF58(meta, idx, base + 0x1F4, f + 0xA9, f[0xA9], 0);
    fn_8013FF18(meta, idx, base + 0x204, f + 0xAC, 0, *(float*)(f + 0xAC));
    fn_8013FF18(meta, idx, base + 0x218, f + 0xB0, 0, *(float*)(f + 0xB0));
    fn_8013FF58(meta, idx, base + 0x228, f + 0xB4, f[0xB4], 0);
    fn_8013FF58(meta, idx, base + 0x23C, f + 0xB5, f[0xB5], 0);
    fn_8013FF58(meta, idx, base + 0x248, f + 0xB6, f[0xB6], 0);
    fn_8013FEF8(meta, idx, base + 0x258, f + 0xB8, *(igU32*)(f + 0xB8), 0);
    fn_8013FEF8(meta, idx, base + 0x260, f + 0xBC, *(igU32*)(f + 0xBC), 0);
    fn_8013FEF8(meta, idx, base + 0x268, f + 0xC0, *(igU32*)(f + 0xC0), 0);
    fn_8013FEF8(meta, idx, base + 0x278, f + 0xC4, *(igU32*)(f + 0xC4), 0);
    fn_8013FEF8(meta, idx, base + 0x284, f + 0xC8, *(igU32*)(f + 0xC8), 0);
    fn_8013FEF8(meta, idx, base + 0x290, f + 0xCC, *(igU32*)(f + 0xCC), 0);
    fn_8013FEF8(meta, idx, base + 0x29C, f + 0xD0, *(igU32*)(f + 0xD0), 0);
    fn_8013FF58(meta, idx, base + 0x2A8, f + 0xD4, f[0xD4], 0);
    fn_8013FF58(meta, idx, base + 0x2BC, f + 0xD5, f[0xD5], 0);
    fn_8013FF58(meta, idx, base + 0x2C8, f + 0xD6, f[0xD6], 0);
    fn_8013FF58(meta, idx, base + 0x2D0, f + 0xD7, f[0xD7], 0);
    fn_8013FF58(meta, idx, base + 0x2E4, f + 0xD8, f[0xD8], 0);
    fn_8013FEF8(meta, idx, base + 0x2F0, f + 0xDC, *(igU32*)(f + 0xDC), 0);
    fn_8013FEF8(meta, idx, base + 0x304, f + 0xE0, *(igU32*)(f + 0xE0), 0);
    fn_8013FF58(meta, idx, base + 0x314, f + 0xE4, f[0xE4], 0);
}
