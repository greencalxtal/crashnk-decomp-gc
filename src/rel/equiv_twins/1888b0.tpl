//@ group: fn_1_1888B0
//@ reference: fn_1_1888B0
// 12 copies, 284 B. Creates a 0x38-byte igObject (${s1} with pool 0), runs its
// base constructor ${s2}, stores vtable ${s3}, clears +0x34 and stores vtable
// ${s4}. Then reads the field at o + (*(void**)${s5})->0x390 and destroys the
// object again: vtable ${s4}, release of +0x34 through ${s6}, vtable ${s7},
// string release of +0xC through ${s8} and delete ${s9}; returns the field.
#include "rel/twins.h"

struct Eq1888B0Global {
    u8 pad0[0x390];
    u32 offset;             // 0x390
};

struct Eq1888B0RefCounted {
    u32 pad0;               // 0x00
    u32 refs;               // 0x04
};

struct Eq1888B0Obj {
    void* vt;               // 0x00
    u8 pad4[8];
    void* fC;               // 0x0C
    u8 pad10[0x24];
    void* f34;              // 0x34
};

extern "C" {
extern char ${s3};
extern char ${s4};
extern void* ${s5};
extern char ${s7};
extern void* ${s1}(u32 size, void* pool);
extern void ${s2}(void* self);
extern void ${s6}(void* ptr);
extern void ${s8}(void* ptr, void* chunk);
extern void ${s9}(void* self);
}

extern "C" void* ${name}() {
    Eq1888B0Obj* o = (Eq1888B0Obj*)${s1}(0x38, 0);
    void* result;
    if (o != 0) {
        ${s2}(o);
        o->vt = &${s3};
        o->f34 = 0;
        o->vt = &${s4};
    }
    result = *(void**)((char*)o + ((Eq1888B0Global*)${s5})->offset);
    if (o != 0) {
        o->vt = &${s4};
        if (o != 0) {
            o->vt = &${s3};
            if (o->f34 != 0) {
                Eq1888B0RefCounted* r = (Eq1888B0RefCounted*)o->f34;
                u32 refs = r->refs - 1;
                r->refs = refs;
                if ((refs & 0x7FFFFF) == 0) {
                    ${s6}(o->f34);
                }
            }
            if (o != 0) {
                o->vt = &${s7};
                if (o->fC != 0) {
                    u32* header = (u32*)((char*)o->fC - 8);
                    u32 refs = header[1] - 1;
                    header[1] = refs;
                    if (refs == 0) {
                        ${s8}((void*)header[0], header);
                    }
                }
                ${s9}(o);
            }
        }
    }
    return result;
}
