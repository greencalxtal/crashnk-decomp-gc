// REL unit .text 0x17BA64..0x17BB60 (fn_1_17BA64): creates a 0x14-byte
// object through the engine allocator, constructs it, installs the
// two-step vtable chain lbl_1_data_1FDB8 -> lbl_1_data_1FD3C, clears the
// holders at +8/+0xC, reads one word at a meta-driven offset, releases
// both temporaries' references (in reverse) and destroys it. Same
// instantiate shape as rel_1871d0.cpp.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct RefObj;
extern "C" void fn_800590E4(RefObj* o);

struct RefObj {
    void* vtable;   // 0
    u32 refs;       // 4
};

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
    u32 pad04;      // 0x04
    Holder m08;     // 0x08
    Holder m0C;     // 0x0C
};

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern void* lbl_1_data_1FDB8[];
extern void* lbl_1_data_1FD3C[];
extern void* lbl_802329D0;

extern "C" void* fn_1_17BA64() {
    Obj* obj = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x14, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vtable = lbl_1_data_1FDB8;
        obj->vtable = lbl_1_data_1FD3C;
        obj->m08.ptr = 0;
        obj->m0C.ptr = 0;
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (obj != 0) {
        obj->vtable = lbl_1_data_1FD3C;
        if (&obj->m0C != 0) {
            obj->m0C.release();
        }
        if (&obj->m08 != 0) {
            obj->m08.release();
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
