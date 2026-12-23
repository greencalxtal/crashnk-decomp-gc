// REL unit .text 0x19D9A4..0x19DB68: creates an object of 0x3C bytes, constructs
// it with three vtables in turn, reads one word at a meta-driven offset and
// destroys the temporary again.
// Names are placeholders: only offsets, symbols and callees are verified.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct RefObj {
    void* vtable;   // 0x00
    u32 refs;       // 0x04
};

extern "C" void fn_800590E4(RefObj* o);

// reference-counted pointer: count in the low 23 bits of +4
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
    char pad4[0x24]; // 0x04..0x27
    Holder m28;     // 0x28
    Holder m2c;     // 0x2C
    Holder m30;     // 0x30
    Holder m34;     // 0x34
    Holder m38;     // 0x38
};

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern "C" char lbl_80221670[];
extern "C" char lbl_8021FB78[];
extern "C" char lbl_1_data_29A88[];
extern "C" char lbl_1_data_25980[];
extern "C" void* lbl_802329D0;

extern "C" void* fn_1_19D9A4() {
    Obj* obj = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x3C, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vtable = lbl_80221670;
        obj->vtable = lbl_8021FB78;
        obj->vtable = lbl_1_data_29A88;
        obj->m28.ptr = 0;
        obj->m2c.ptr = 0;
        obj->vtable = lbl_1_data_25980;
        obj->m30.ptr = 0;
        obj->m34.ptr = 0;
        obj->m38.ptr = 0;
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (obj != 0) {
        obj->vtable = lbl_1_data_25980;
        obj->m38.release();
        obj->m34.release();
        obj->m30.release();
        obj->vtable = lbl_1_data_29A88;
        obj->m2c.release();
        obj->m28.release();
        __dl__8igObjectFPv(obj);
    }
    return result;
}
