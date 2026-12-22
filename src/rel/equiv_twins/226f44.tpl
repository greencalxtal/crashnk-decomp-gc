//@ group: fn_1_226F44
//@ reference: fn_1_226F44
// 340 B, 2 copies. Guarded rebind: returns 0 at once when either static byte
// is set. Otherwise both arguments are validated through fn_8005A5AC against
// two global registries (invalid ones become null), the target's vtable +0x64
// is called with (0xC, 0), the source is addRef'd, the target's +0x68 is
// released and replaced, vtable +0x98 runs, and the +0x68 reference is
// released and cleared. Returns 0.
#include "rel/twins.h"

struct Eq226F44Ref {
    u32 f0;     // 0x00
    u32 refs;   // 0x04
};

struct Eq226F44Obj {
    void** vt;  // 0x00
    u32 pad4;
    Eq226F44Ref* f68p;
    u8 pad8[0x5C];
    Eq226F44Ref* f68;   // 0x68
};

typedef void (*Eq226F44Fn64)(void* self, int a, int b);
typedef void (*Eq226F44Fn98)(void* self);

extern "C" {
extern u8 ${s1};
extern u8 ${s2};
extern void* ${s3};
extern u8 ${s4}(void* obj, void* registry);
extern void* ${s5};
extern void ${s6}(void* obj);
}

static void eq226f44_release(Eq226F44Ref* r) {
    if (r != 0) {
        u32 n = r->refs - 1;
        r->refs = n;
        if ((n & 0x7FFFFF) == 0) {
            ${s6}(r);
        }
    }
}

extern "C" u8 ${name}(Eq226F44Obj* a, Eq226F44Obj* b) {
    if (${s1} != 0 || ${s2} != 0) {
        return 0;
    }
    if (a != 0 && ${s4}(a, ${s3}) != 0) {
    } else {
        a = 0;
    }
    if (b != 0 && ${s4}(b, ${s5}) != 0) {
    } else {
        b = 0;
    }
    ((Eq226F44Fn64)b->vt[0x64 / 4])(b, 0xC, 0);
    if (a != 0) {
        ((Eq226F44Ref*)a)->refs = ((Eq226F44Ref*)a)->refs + 1;
    }
    eq226f44_release(b->f68);
    b->f68 = (Eq226F44Ref*)a;
    ((Eq226F44Fn98)b->vt[0x98 / 4])(b);
    eq226f44_release(b->f68);
    b->f68 = 0;
    return 0;
}
