//@ reference: fn_1_19C250
// creates a 0x34-byte object through the engine allocator, constructs it,
// installs two successive vtables, reads one word at a meta-driven offset,
// releases four reference-counted members and destroys the temporary
#include "rel/twins.h"

struct Twin19c250Ref {
    void* vtable;   // 0x00
    u32 refs;       // 0x04
};

// reference-counted pointer: count in the low 23 bits of +4
struct Twin19c250Holder {
    Twin19c250Ref* ptr;
    void release() {
        Twin19c250Ref* o = ptr;
        if (o != 0) {
            o->refs--;
            if ((o->refs & 0x7FFFFF) == 0) {
                ${s6}(o);
            }
        }
    }
};

struct Twin19c250Obj {
    void* vtable;               // 0x00
    u32 pad4;                   // 0x04
    u32 pad8;                   // 0x08
    Twin19c250Holder m0c;       // 0x0C
    Twin19c250Holder m10;       // 0x10
    Twin19c250Holder m14;       // 0x14
    u32 pad18;                  // 0x18
    Twin19c250Holder m1c;       // 0x1C
};

extern "C" {
void* ${s1}(u32 size, void* pool);
void ${s2}(void* self);
void ${s7}(void* self);
extern char ${s3};
extern char ${s4};
extern char ${s5};

void* ${name}() {
    Twin19c250Obj* obj = (Twin19c250Obj*)${s1}(0x34, 0);
    if (obj != 0) {
        ${s2}(obj);
        obj->vtable = &${s3};
        obj->m0c.ptr = 0;
        obj->m10.ptr = 0;
        obj->m14.ptr = 0;
        obj->m1c.ptr = 0;
        obj->vtable = &${s4};
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)&${s5} + 0x390));
    if (obj != 0) {
        obj->vtable = &${s4};
        if (obj != 0) {
            obj->vtable = &${s3};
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
}
