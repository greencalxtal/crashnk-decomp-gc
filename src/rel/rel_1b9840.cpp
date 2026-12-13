// REL unit .text 0x1B9840..0x1B98BC (fn_1_1B9840): calls vtable slot 7
// (+0x1C) of arg0 with (arg0, size+0x10) to allocate the result object,
// stores arg0 at result+0, result+0x10 at result+4, copies size bytes
// from arg1 to result+0x10, stores size at result+8 and result+0x10 at
// result+0xC. Returns the result.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
void* memcpy(void* dst, const void* src, int n);
}

struct Holder {
    void** vt;  // 0x00
};

struct Obj {
    Holder* f0;  // 0x00
    u8* f4;      // 0x04
    s32 f8;      // 0x08
    u8* fC;      // 0x0C
};

extern "C" Obj* fn_1_1B9840(Holder* arg0, void* arg1, s32 arg2) {
    Obj* obj = ((Obj* (*)(Holder*, s32))arg0->vt[7])(arg0, arg2 + 0x10);
    obj->f0 = arg0;
    obj->f4 = (u8*)obj + 0x10;
    memcpy(obj->f4, arg1, arg2);
    obj->f8 = arg2;
    obj->fC = obj->f4;
    return obj;
}
