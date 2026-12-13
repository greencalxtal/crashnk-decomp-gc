// REL unit .text 0x17D54C..0x17D5BC (fn_1_17D54C): creates a 0x60-byte
// object through the engine allocator, constructs it, installs the
// vtable, constructs the matrix sub-object at +8 through fn_800A66FC,
// reads one word at a meta-driven offset and destroys the object
// (no member releases). Same instantiate shape as rel_1871d0.cpp.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct Obj {
    void* vtable;   // 0x00
    u32 pad04;      // 0x04
    u8 sub08[0x60 - 0x08];  // 0x08: matrix sub-object
};

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
extern "C" void __ct__8igObjectFv(void* self);
extern "C" void __dl__8igObjectFPv(void* self);
extern "C" void fn_800A66FC(void* m);
extern void* lbl_1_data_1FA8C[];
extern void* lbl_802329D0;

extern "C" void* fn_1_17D54C() {
    Obj* obj = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x60, 0);
    if (obj != 0) {
        __ct__8igObjectFv(obj);
        obj->vtable = lbl_1_data_1FA8C;
        fn_800A66FC(obj->sub08);
    }
    void* result = *(void**)((char*)obj + *(u32*)((char*)lbl_802329D0 + 0x390));
    __dl__8igObjectFPv(obj);
    return result;
}
