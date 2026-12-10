//@ reference: fn_1_19C644
// creates a 0x28-byte object, constructs it, reads one word at a meta-driven
// offset and destroys the temporary again (3 more copies).
#include "rel/twins.h"
extern "C" void* ${s1}(u32 size, void* pool);
extern "C" void ${s2}(void* self);
extern "C" void* ${s3}[];
extern "C" void* ${s4}[];
extern "C" void* ${s5};
extern "C" void ${s6}(TwinRefObj* o);
extern "C" void ${s7}(void* self);
extern "C" void* ${name}() {
    struct Holder {
        TwinRefObj* ptr;
        void release() {
            TwinRefObj* o = ptr;
            if (o != 0) {
                o->refs--;
                if ((o->refs & 0x7FFFFF) == 0) {
                    ${s6}(o);
                }
            }
        }
    };
    struct Obj {
        void* vtable;   // 0x00
        u32 pad4;       // 0x04
        u32 pad8;       // 0x08
        Holder m0c;     // 0x0C
        Holder m10;     // 0x10
        Holder m14;     // 0x14
        u32 pad18;      // 0x18
        Holder m1c;     // 0x1C
    };
    Obj* obj = (Obj*)${s1}(0x28, 0);
    if (obj != 0) {
        ${s2}(obj);
        obj->vtable = ${s3};
        obj->m0c.ptr = 0;
        obj->m10.ptr = 0;
        obj->m14.ptr = 0;
        obj->m1c.ptr = 0;
        obj->vtable = ${s4};
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)${s5} + 0x390));
    if (obj != 0) {
        obj->vtable = ${s4};
        if (obj != 0) {
            obj->vtable = ${s3};
            if (&obj->m1c != 0) {
                obj->m1c.release();
            }
            if (&obj->m14 != 0) {
                obj->m14.release();
            }
            if (&obj->m10 != 0) {
                obj->m10.release();
            }
            if (&obj->m0c != 0) {
                obj->m0c.release();
            }
        }
        ${s7}(obj);
    }
    return result;
}
