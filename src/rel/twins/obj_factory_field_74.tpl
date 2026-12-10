//@ reference: fn_1_211908
// creates a 0x74-byte object through the engine allocator, constructs it,
// installs the vtable, reads one word at a meta-driven offset, releases the
// temporary's reference and destroys it
#include "rel/twins.h"

struct Twin211908Ref {
    void* vtable;   // 0
    u32 refs;       // 4
};

// reference-counted pointer: count in the low 23 bits of +4
struct Twin211908Holder {
    Twin211908Ref* ptr;
    void release() {
        Twin211908Ref* o = ptr;
        if (o != 0) {
            o->refs--;
            if ((o->refs & 0x7FFFFF) == 0) {
                ${s5}(o);
            }
        }
    }
};

struct Twin211908Obj {
    void* vtable;               // 0
    u32 pad4;                   // 4
    Twin211908Holder m8;        // 8
};

extern "C" {
void* ${s1}(u32 size, void* pool);
void ${s2}(void* self);
void ${s6}(void* self);
extern char ${s3};
extern char ${s4};

void* ${name}() {
    Twin211908Obj* obj = (Twin211908Obj*)${s1}(0x74, 0);
    if (obj != 0) {
        ${s2}(obj);
        obj->vtable = &${s3};
        obj->m8.ptr = 0;
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)&${s4} + 0x390));
    if (obj != 0) {
        obj->vtable = &${s3};
        if (&obj->m8 != 0) {
            obj->m8.release();
        }
        ${s6}(obj);
    }
    return result;
}
}
