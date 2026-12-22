//@ group: fn_1_17E620
//@ reference: fn_1_17E620
// 544 B, 2 copies. Create-then-destroy factory: allocates a 0x28-byte object
// through the pool allocator, runs the base constructor, chains four vtable
// stores with member clears, reads the field at o + (*global)->0x390, then
// unwinds: vtable stores in reverse, refcount releases of +0x24/+0x20/+0x1C/
// +0x10/+0xC, string release of +8 and delete. Returns the field.
#include "rel/twins.h"

struct Eq17E620Global {
    u8 pad0[0x390];
    u32 offset;             // 0x390
};

struct Eq17E620Ref {
    u32 f0;                 // 0x00
    u32 refs;               // 0x04
};

struct Eq17E620Obj {
    u32 vt;                 // 0x00
    u32 f4;                 // 0x04
    void* f8;               // 0x08
    void* fC;               // 0x0C
    void* f10;              // 0x10
    u32 f14;                // 0x14
    u32 f18;                // 0x18
    void* f1C;              // 0x1C
    void* f20;              // 0x20
    void* f24;              // 0x24
};

extern "C" {
extern void* ${s1}(u32 size, void* pool);
extern void ${s2}(void* self);
extern char ${s3};
extern char ${s4};
extern char ${s5};
extern char ${s6};
extern void* ${s7};
extern void ${s8}(void* obj);
extern void ${s9}(void* block, void* chunk);
extern void ${s10}(void* obj);
}

static void eq17e620_release(void* p) {
    if (p != 0) {
        Eq17E620Ref* r = (Eq17E620Ref*)p;
        u32 n = r->refs - 1;
        r->refs = n;
        if ((n & 0x7FFFFF) == 0) {
            ${s8}(r);
        }
    }
}

extern "C" void* ${name}() {
    Eq17E620Obj* o = (Eq17E620Obj*)${s1}(0x28, 0);
    if (o != 0) {
        ${s2}(o);
        o->vt = (u32)&${s3};
        o->f8 = 0;
        o->vt = (u32)&${s4};
        o->fC = 0;
        o->f10 = 0;
        o->vt = (u32)&${s5};
        o->f1C = 0;
        o->vt = (u32)&${s6};
        o->f20 = 0;
        o->f24 = 0;
    }
    u32 result = *(u32*)((char*)o + ((Eq17E620Global*)${s7})->offset);
    if (o != 0) {
        o->vt = (u32)&${s6};
        eq17e620_release(o->f24);
        eq17e620_release(o->f20);
        o->vt = (u32)&${s5};
        eq17e620_release(o->f1C);
        o->vt = (u32)&${s4};
        eq17e620_release(o->f10);
        eq17e620_release(o->fC);
        o->vt = (u32)&${s3};
        if (o->f8 != 0) {
            u32* h = (u32*)((char*)o->f8 - 8);
            u32 n = h[1] - 1;
            h[1] = n;
            if (n == 0) {
                ${s9}((void*)h[0], h);
            }
        }
        ${s10}(o);
    }
    return (void*)result;
}
