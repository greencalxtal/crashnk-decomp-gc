//@ reference: fn_1_1871D0
// creates a 0xC-byte object through the engine allocator, constructs it,
// installs the vtable, reads one word at a meta-driven offset, releases the
// temporary's reference and destroys it (14 more copies).
typedef unsigned long u32;

struct RefObj;
extern "C" void ${s5}(RefObj* o);

struct RefObj {
    void* vtable;   // 0
    u32 refs;       // 4
};

struct Holder {
    RefObj* ptr;
    void release() {
        RefObj* o = ptr;
        if (o != 0) {
            o->refs--;
            if ((o->refs & 0x7FFFFF) == 0) {
                ${s5}(o);
            }
        }
    }
};

struct Obj {
    void* vtable;   // 0
    u32 pad4;       // 4
    Holder m8;      // 8
};

extern "C" void* ${s1}(u32 size, void* pool);
extern "C" void ${s2}(void* self);
extern "C" void ${s6}(void* self);
extern void* ${s3}[];
extern void* ${s4};

extern "C" void* ${name}() {
    Obj* obj = (Obj*)${s1}(0xC, 0);
    if (obj != 0) {
        ${s2}(obj);
        obj->vtable = ${s3};
        obj->m8.ptr = 0;
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)${s4} + 0x390));
    if (obj != 0) {
        obj->vtable = ${s3};
        if (&obj->m8 != 0) {
            obj->m8.release();
        }
        ${s6}(obj);
    }
    return result;
}
