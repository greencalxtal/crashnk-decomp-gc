// Engine unit .text 0x800AD200..0x800AD3AC: a 2D lerp, a float static
// initializer, the element-count forwarder, the registration helper and the
// formatted-string interning helper (5 functions). Reconstructed from the
// retail disassembly; every call's arguments were traced in the asm.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"
#include "ig/ig_vtable.h"

typedef igF32 f32;
typedef igS32 s32;
typedef igU16 u16;
typedef igU8 u8;

struct V2 {
    f32 x, y;
};

extern "C" {
extern f32 lbl_801E7158;
extern f32 lbl_801E715C;
extern u8 lbl_80239ACC[];
extern void* lbl_80232FE4;
extern void* lbl_802333A8;
extern char lbl_80207BF0[];
extern void fn_8003A334();
extern void fn_800A2AA4(void* a, void* b, s32 c, s32 d, s32 e);
extern void* fn_80046988(s32 size);
extern void* fn_8004679C(void*);
extern void* fn_800468DC(void* manager, char* text);
extern "C" int sprintf(char* buffer, const char* format, ...);
}

static inline f32 idF(f32 v) { return v; }
static inline f32 addT(f32 a, f32 t, f32 d) { return a + t * d; }

extern "C" void fn_800AD200(V2* out, V2* a, V2* b, f32 t) {
    f32 ax = a->x;
    f32 ay = a->y;
    f32 dx = idF(b->x) - ax;
    f32 dy = idF(b->y) - ay;
    out->x = addT(ax, t, dx);
    out->y = addT(ay, t, dy);
}

extern "C" void fn_800AD22C() {
    f32 a = lbl_801E7158;
    f32 b = lbl_801E715C;
    f32* p = (f32*)lbl_80239ACC;
    p[0] = a;
    p[1] = a;
    p[2] = b;
    p[3] = a;
    p[4] = a;
    p[5] = b;
}

extern "C" void fn_800AD26C(void* self, void* a, s32 b) {
    u16 n = *(u16*)((char*)self + 0x14);
    s32 count = (n >> 2) & 0x3FFF;
    if (!lbl_80232FE4)
        fn_8003A334();
    ((igObjectVt2*)lbl_80232FE4)->v0x0C4(a, (void*)(b * count));
}

extern "C" void fn_800AD2E0(void* a, void* b, void* c) {
    fn_800A2AA4(c, b, 2, 4, 1);
}

extern "C" void fn_800AD310(void* out, void* unused, f32* v) {
    char buf[0x400];
    sprintf(buf, lbl_80207BF0, v[0], v[1]);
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
// 0x800AD3AC: element size getter.
extern "C" igS32 fn_800AD3AC() {
    return 8;
}
#endif
