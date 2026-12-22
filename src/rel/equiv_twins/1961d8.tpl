//@ group: fn_1_1961D8
//@ reference: fn_1_1961D8
// 300 B, 2 copies. Create-then-destroy factory: allocates a 0x18-byte object,
// runs the base constructor, chains three vtable stores with clears of +8 and
// +0x14, reads the field at o + (*global)->0x390, then unwinds with reverse
// vtable stores, a refcount release of +0x14, the string release of +8 and
// delete. Returns the field.
#include "rel/twins.h"

struct Eq1961D8Global {
    u8 pad0[0x390];
    u32 offset;             // 0x390
};

struct Eq1961D8Ref {
    u32 f0;                 // 0x00
    u32 refs;               // 0x04
};

struct Eq1961D8Obj {
    u32 vt;                 // 0x00
    u32 pad4;
    void* f8;               // 0x08
    u8 padC[8];
    void* f14;              // 0x14
};

extern "C" {
extern void* ${s1}(u32 size, void* pool);
extern void ${s2}(void* self);
extern char ${s3};
extern char ${s4};
extern char ${s5};
extern void* ${s6};
extern void ${s7}(void* obj);
extern void ${s8}(void* block, void* chunk);
extern void ${s9}(void* obj);
}

extern "C" void* ${name}() {
    Eq1961D8Obj* o = (Eq1961D8Obj*)${s1}(0x18, 0);
    if (o != 0) {
        ${s2}(o);
        o->vt = (u32)&${s3};
        o->f8 = 0;
        o->vt = (u32)&${s4};
        o->vt = (u32)&${s5};
        o->f14 = 0;
    }
    u32 result = *(u32*)((char*)o + ((Eq1961D8Global*)${s6})->offset);
    if (o != 0) {
        o->vt = (u32)&${s5};
        if (o->f14 != 0) {
            Eq1961D8Ref* r = (Eq1961D8Ref*)o->f14;
            u32 n = r->refs - 1;
            r->refs = n;
            if ((n & 0x7FFFFF) == 0) {
                ${s7}(r);
            }
        }
        o->vt = (u32)&${s4};
        o->vt = (u32)&${s3};
        if (o->f8 != 0) {
            u32* h = (u32*)((char*)o->f8 - 8);
            u32 n = h[1] - 1;
            h[1] = n;
            if (n == 0) {
                ${s8}((void*)h[0], h);
            }
        }
        ${s9}(o);
    }
    return (void*)result;
}
