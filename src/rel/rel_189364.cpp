// REL unit .text 0x189364..0x189420: creates a 0x14-byte object through the
// engine allocator, constructs it, installs the vtable, reads one word at a
// meta-driven offset, releases the temporary's reference and destroys it.
// 1 more copy with another vtable label
// (src/rel/twins/obj_factory_get_field_16.tpl).
//
// Names are placeholders: only offsets, symbols and callees are verified from
// the retail code.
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
    void* vtable;   // 0
    u32 pad4;       // 4
    u32 pad8;       // 8
    u32 padC;       // 0xC
    Holder m10;     // 0x10
};

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern void* lbl_1_data_229D8[];
extern void* lbl_802329D0;

extern "C" void* fn_1_189364() {
    Obj* obj = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x14, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vtable = lbl_1_data_229D8;
        obj->m10.ptr = 0;
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (obj != 0) {
        obj->vtable = lbl_1_data_229D8;
        if (&obj->m10 != 0) {
            obj->m10.release();
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
