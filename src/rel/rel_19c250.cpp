// REL unit .text 0x19C250..0x19C3C4: creates an object of 0x34 bytes,
// constructs it, reads one word at a meta-driven offset and destroys the
// temporary again. Near variant of rel/rel_19c644.cpp, which allocates 0x28
// bytes and installs lbl_1_data_25E1C; this copy allocates 0x34 and installs
// lbl_1_data_24288. Names are placeholders: only offsets, symbols and callees
// are verified from the retail code.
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
    u32 pad4;       // 0x04
    u32 pad8;       // 0x08
    Holder m0c;     // 0x0C
    Holder m10;     // 0x10
    Holder m14;     // 0x14
    u32 pad18;      // 0x18
    Holder m1c;     // 0x1C
};

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern "C" void* lbl_8021FB28[];
extern "C" void* lbl_1_data_24288[];
extern "C" void* lbl_802329D0;

extern "C" void* fn_1_19C250() {
    Obj* obj = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x34, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vtable = lbl_8021FB28;
        obj->m0c.ptr = 0;
        obj->m10.ptr = 0;
        obj->m14.ptr = 0;
        obj->m1c.ptr = 0;
        obj->vtable = lbl_1_data_24288;
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (obj != 0) {
        obj->vtable = lbl_1_data_24288;
        if (obj != 0) {
            obj->vtable = lbl_8021FB28;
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
        __dl__8igObjectFPv(obj);
    }
    return result;
}
