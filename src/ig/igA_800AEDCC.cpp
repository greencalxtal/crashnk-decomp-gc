// Engine unit .text 0x800AEDCC..0x800AEF14: the element-count forwarder, the
// four-field registration helper and the formatted-string interning helper
// (3 functions). Reconstructed from the retail disassembly; every call's
// arguments were traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igS32 s32;
typedef igU16 u16;
typedef igF32 f32;
typedef igU8 u8;

struct Vt {
    u8 _00[0xC4];
    void (*fC4)(void* self, void* a, s32 b);
};

extern "C" {
extern void* lbl_80232FE4;
extern void* lbl_802333A8;
extern void fn_8003A334();
extern void fn_800A2AA4(void* a, void* b, s32 c, s32 d, s32 e);
extern char lbl_80207F68[];
extern void* fn_80046988(s32 size);
extern void* fn_8004679C(void*);
extern void* fn_800468DC(void* manager, char* text);
extern "C" int sprintf(char* buffer, const char* format, ...);
}

extern "C" void fn_800AEDCC(void* self, void* a, s32 b) {
    u16 n = *(u16*)((char*)self + 0x14);
    s32 count = (n >> 2) & 0x3FFF;
    if (!lbl_80232FE4)
        fn_8003A334();
    ((Vt*)*(void**)lbl_80232FE4)->fC4(lbl_80232FE4, a, b * count);
}

extern "C" void fn_800AEE40(void* a, void* b, void* c) {
    fn_800A2AA4(c, b, 4, 4, 1);
}

extern "C" void fn_800AEE70(void* out, void* unused, f32* v) {
    char buf[0x400];
    sprintf(buf, lbl_80207F68, v[0], v[1], v[2], v[3]);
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
// 0x800AEF14: element size getter.
extern "C" igS32 fn_800AEF14() {
    return 16;
}
#endif
