// REL unit .text 0x19A5C0..0x19A6E4: creates an object of 0x34 bytes,
// constructs it through four vtable levels, reads one word at a meta-driven
// offset and destroys the temporary again. One more copy elsewhere in the REL.
// Names are placeholders: only offsets, symbols and callees are verified from
// the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct RefObj {
    void* vtable;
    u32 refs;
};

extern "C" void fn_800590E4(RefObj* o);

struct Holder {
    RefObj* ptr;
    void release() {
        RefObj* o = ptr;
        if (o != 0) {
            o->refs--;
            if ((o->refs & 0x7FFFFF) == 0) {
                fn_800590E4(o);
            }
        }
    }
};

struct Obj {
    void* vtable;   // 0x00
    u32 pad4;       // 0x04
    u32 pad8;       // 0x08
    u32 pad[8];     // 0x0C
    Holder m2c;     // 0x2C
    Holder m30;     // 0x30
};

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern "C" void* lbl_80221670[];
extern "C" void* lbl_8021FB78[];
extern "C" void* lbl_8021EEF0[];
extern "C" void* lbl_1_data_244C8[];
extern "C" void* lbl_802329D0;

extern "C" void* fn_1_19A5C0() {
    Obj* obj = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x34, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vtable = lbl_80221670;
        obj->vtable = lbl_8021FB78;
        obj->vtable = lbl_8021EEF0;
        obj->m2c.ptr = 0;
        obj->m30.ptr = 0;
        obj->vtable = lbl_1_data_244C8;
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (obj != 0) {
        obj->vtable = lbl_1_data_244C8;
        if (obj != 0) {
            obj->vtable = lbl_8021EEF0;
            if (&obj->m30 != 0) {
                obj->m30.release();
            }
            if (&obj->m2c != 0) {
                obj->m2c.release();
            }
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
