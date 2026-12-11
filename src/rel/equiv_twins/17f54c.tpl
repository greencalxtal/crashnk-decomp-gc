//@ group: fn_1_17F54C
//@ reference: fn_1_17F54C
// 240 B, 3 copies. Create-read-delete: allocates a 0x10-byte igObject
// through the operator new (pool argument 0), constructs it, installs the
// vtable and clears the two ref slots; then reads the context pointer from
// its global and loads the object field at the context's +0x390 offset
// (retail indexes with lwzx base=object, index=offset); finally destroys the
// object (vtable, the two ref releases with the 0x7FFFFF count test, delete)
// and returns the loaded value.
#include "rel/twins.h"

struct Eq17F54CObj {
    void* vt;       // 0x00
    u8 pad4[4];
    void* f8;       // 0x08
    void* fC;       // 0x0C
};

struct Eq17F54CRef {
    u32 pad0;
    u32 count;      // 0x04
};

struct Eq17F54CCtx {
    u8 pad0[0x390];
    u32 f390;       // 0x390
};

extern "C" {
extern void* ${s1}(u32 size, void* pool);
extern void ${s2}(void* obj);
extern char ${s3};
extern void* ${s4};
extern void ${s5}(void* p);
extern void ${s6}(void* obj);
}

extern "C" void* ${name}() {
    Eq17F54CObj* obj = (Eq17F54CObj*)${s1}(0x10, 0);
    if (obj != 0) {
        ${s2}(obj);
        obj->vt = &${s3};
        obj->f8 = 0;
        obj->fC = 0;
    }
    Eq17F54CCtx* ctx = (Eq17F54CCtx*)${s4};
    void* result = *(void**)((u8*)obj + ctx->f390);
    if (obj != 0) {
        obj->vt = &${s3};
        if (obj->fC != 0) {
            Eq17F54CRef* r = (Eq17F54CRef*)obj->fC;
            r->count--;
            if ((r->count & 0x7FFFFF) == 0) {
                ${s5}(r);
            }
        }
        if (obj->f8 != 0) {
            Eq17F54CRef* r = (Eq17F54CRef*)obj->f8;
            r->count--;
            if ((r->count & 0x7FFFFF) == 0) {
                ${s5}(r);
            }
        }
        ${s6}(obj);
    }
    return result;
}
