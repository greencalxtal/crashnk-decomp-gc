//@ reference: fn_1_189364
// creates a 0x14-byte object through the engine allocator, constructs it,
// installs the vtable, reads one word at a meta-driven offset, releases the
// temporary's reference (holder at +0x10) and destroys it
#include "rel/twins.h"

struct RefObj16;
extern "C" void fn_800590E4(RefObj16* o);

struct RefObj16 {
    void* vtable;   // 0
    u32 refs;       // 4
};

struct Holder16 {
    RefObj16* ptr;
    void release() {
        RefObj16* o = ptr;
        if (o != 0) {
            o->refs--;
            if ((o->refs & 0x7FFFFF) == 0) {
                fn_800590E4(o);
            }
        }
    }
};

struct Obj16 {
    void* vtable;   // 0
    u32 pad4;       // 4
    u32 pad8;       // 8
    u32 padC;       // 0xC
    Holder16 m10;   // 0x10
};

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern void* ${s3}[];
extern void* lbl_802329D0;

extern "C" void* ${name}() {
    Obj16* obj = (Obj16*)__nw__8igObjectFUlP12igMemoryPool(0x14, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vtable = ${s3};
        obj->m10.ptr = 0;
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (obj != 0) {
        obj->vtable = ${s3};
        if (&obj->m10 != 0) {
            obj->m10.release();
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
