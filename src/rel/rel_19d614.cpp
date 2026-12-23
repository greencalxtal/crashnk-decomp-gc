// REL unit .text 0x19D614..0x19D720: creates an object of 0x2C bytes, constructs
// it, reads one word at a meta-driven offset and destroys the temporary again.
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
    u32 pad4;       // 0x04
    Holder m8;      // 0x08
    u32 pad0c[7];   // 0x0C..0x27
    Holder m28;     // 0x28
};

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern "C" char lbl_1_data_24230[];
extern "C" char lbl_1_data_241D8[];
extern "C" void* lbl_802329D0;

extern "C" void* fn_1_19D614() {
    Obj* obj = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x2C, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vtable = lbl_1_data_24230;
        obj->m8.ptr = 0;
        obj->m28.ptr = 0;
        obj->vtable = lbl_1_data_241D8;
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (obj != 0) {
        obj->vtable = lbl_1_data_241D8;
        obj->vtable = lbl_1_data_24230;
        obj->m28.release();
        obj->m8.release();
        __dl__8igObjectFPv(obj);
    }
    return result;
}
