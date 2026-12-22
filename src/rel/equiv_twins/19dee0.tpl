//@ group: fn_1_19DEE0
//@ reference: fn_1_19DEE0
// 320 B, 2 copies. Create-then-destroy factory: allocates a 0x34-byte object,
// runs the base constructor, chains five vtable stores with clears of +0x2C
// and +0x30, reads the field at o + (*global)->0x390, then unwinds with three
// vtable stores, two refcount releases and delete. Returns the field.
#include "rel/twins.h"

struct Eq19DEE0Global {
    u8 pad0[0x390];
    u32 offset;             // 0x390
};

struct Eq19DEE0Ref {
    u32 f0;                 // 0x00
    u32 refs;               // 0x04
};

struct Eq19DEE0Obj {
    u32 vt;                 // 0x00
    u8 pad4[0x28];
    void* f2C;              // 0x2C
    void* f30;              // 0x30
};

extern "C" {
extern void* ${s1}(u32 size, void* pool);
extern void ${s2}(void* self);
extern char ${s3};
extern char ${s4};
extern char ${s5};
extern char ${s6};
extern char ${s7};
extern void* ${s8};
extern void ${s9}(void* obj);
extern void ${s10}(void* obj);
}

static void eq19dee0_release(void* p) {
    if (p != 0) {
        Eq19DEE0Ref* r = (Eq19DEE0Ref*)p;
        u32 n = r->refs - 1;
        r->refs = n;
        if ((n & 0x7FFFFF) == 0) {
            ${s9}(r);
        }
    }
}

extern "C" void* ${name}() {
    Eq19DEE0Obj* o = (Eq19DEE0Obj*)${s1}(0x34, 0);
    if (o != 0) {
        ${s2}(o);
        o->vt = (u32)&${s3};
        o->vt = (u32)&${s4};
        o->vt = (u32)&${s5};
        o->f2C = 0;
        o->f30 = 0;
        o->vt = (u32)&${s6};
        o->vt = (u32)&${s7};
    }
    u32 result = *(u32*)((char*)o + ((Eq19DEE0Global*)${s8})->offset);
    if (o != 0) {
        o->vt = (u32)&${s7};
        o->vt = (u32)&${s6};
        o->vt = (u32)&${s5};
        eq19dee0_release(o->f30);
        eq19dee0_release(o->f2C);
        ${s10}(o);
    }
    return (void*)result;
}
