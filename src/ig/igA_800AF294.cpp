// Engine unit .text 0x800AF294..0x800AF54C: byte-order read and write helpers
// with a six-way mode switch, the four-byte registration helper and the
// formatted-string interning helper (4 functions). Reconstructed from the
// retail disassembly; every call's arguments were traced in the asm.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igS32 s32;
typedef igU32 u32;
typedef igU8 u8;

extern "C" {
extern void* lbl_802333A8;
extern char lbl_802080B0[];
extern void fn_800A2AA4(void* a, void* b, s32 c, s32 d, s32 e);
extern void* fn_80046988(s32 size);
extern void* fn_8004679C(void*);
extern void* fn_800468DC(void* manager, char* text);
extern "C" int sprintf(char* buffer, const char* format, ...);
}

extern "C" u32 fn_800AF294(u8* b, u32 mode) {
    switch (mode) {
    case 0:
        return b[3] | (b[2] << 8) | (b[1] << 16) | (b[0] << 24);
    case 1:
        return b[0] | (b[1] << 8) | (b[2] << 16) | (b[3] << 24);
    case 2:
        return b[3] | (b[0] << 8) | (b[1] << 16) | (b[2] << 24);
    case 3:
        return b[2] | (b[1] << 8) | (b[0] << 16);
    case 4:
        return b[0] | (b[1] << 8) | (b[2] << 16);
    case 6:
        return b[2] | (b[1] << 8) | (b[0] << 16) | (b[3] << 24);
    default:
        return 0;
    }
}

extern "C" void fn_800AF394(u8* b, u32 mode, u32 v) {
    switch (mode) {
    case 0:
        b[3] = v & 0xFF;
        b[2] = (v >> 8) & 0xFF;
        b[1] = (v >> 16) & 0xFF;
        b[0] = v >> 24;
        break;
    case 1:
        b[0] = v & 0xFF;
        b[1] = (v >> 8) & 0xFF;
        b[2] = (v >> 16) & 0xFF;
        b[3] = v >> 24;
        break;
    case 2:
        b[3] = v & 0xFF;
        b[0] = (v >> 8) & 0xFF;
        b[1] = (v >> 16) & 0xFF;
        b[2] = v >> 24;
        break;
    case 3:
        b[0] = (v >> 16) & 0xFF;
        b[1] = (v >> 8) & 0xFF;
        b[2] = v & 0xFF;
        b[3] = 0;
        break;
    case 4:
        b[3] = 0;
        b[2] = (v >> 16) & 0xFF;
        b[1] = (v >> 8) & 0xFF;
        b[0] = v & 0xFF;
        break;
    case 6:
        b[0] = (v >> 16) & 0xFF;
        b[1] = (v >> 8) & 0xFF;
        b[2] = v & 0xFF;
        b[3] = v >> 24;
        break;
    }
}

extern "C" void fn_800AF474(void* a, void* b, void* c) {
    fn_800A2AA4(c, b, 4, 1, 0);
}

extern "C" void fn_800AF4A4(void* out, void* unused, u8* b) {
    char buf[0x400];
    sprintf(buf, lbl_802080B0, b[0], b[1], b[2], b[3]);
    void* result;
    if (buf) {
        if (!lbl_802333A8) {
            void* manager = fn_80046988(0x10);
            if (manager)
                manager = fn_8004679C(manager);
            lbl_802333A8 = manager;
        }
        result = fn_800468DC(lbl_802333A8, buf);
    } else {
        result = 0;
    }
    *(void**)out = result;
}

#ifndef PORT
// 0x800AF54C: element size getter.
extern "C" igS32 fn_800AF54C() {
    return 4;
}
#endif
