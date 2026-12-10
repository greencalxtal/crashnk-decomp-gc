//@ reference: fn_1_19A5C0
// creates a 0x34-byte object through four vtable levels, reads one word at a
// meta-driven offset and destroys the temporary again.
#include "rel/twins.h"
extern "C" void* ${s1}(u32 size, void* pool);
extern "C" void ${s2}(void* self);
extern "C" void* ${s3}[];
extern "C" void* ${s4}[];
extern "C" void* ${s5}[];
extern "C" void* ${s6}[];
extern "C" void* ${s7};
extern "C" void ${s8}(TwinRefObj* o);
extern "C" void ${s9}(void* self);
extern "C" void* ${name}() {
    struct Holder {
        TwinRefObj* ptr;
        void release() {
            TwinRefObj* o = ptr;
            if (o != 0) {
                o->refs--;
                if ((o->refs & 0x7FFFFF) == 0) {
                    ${s8}(o);
                }
            }
        }
    };
    struct Obj {
        void* vtable;   // 0x00
        u32 pad[10];    // 0x04
        Holder m2c;     // 0x2C
        Holder m30;     // 0x30
    };
    Obj* obj = (Obj*)${s1}(0x34, 0);
    if (obj != 0) {
        ${s2}(obj);
        obj->vtable = ${s3};
        obj->vtable = ${s4};
        obj->vtable = ${s5};
        obj->m2c.ptr = 0;
        obj->m30.ptr = 0;
        obj->vtable = ${s6};
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)${s7} + 0x390));
    if (obj != 0) {
        obj->vtable = ${s6};
        if (obj != 0) {
            obj->vtable = ${s5};
            if (&obj->m30 != 0) {
                obj->m30.release();
            }
            if (&obj->m2c != 0) {
                obj->m2c.release();
            }
        }
        ${s9}(obj);
    }
    return result;
}
