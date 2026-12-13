// REL unit .text 0x1782E0..0x178390 (fn_1_1782E0): stores the second
// argument at +0, calls vtable slot 0x14 of the sub-object at
// (pointer global lbl_1_bss_49064)+0x1C with (sub, 0x7FFFFFFF, global)
// and stores the result at +4, fills 16 bytes at +8..+0x17 from the
// same slot called with (sub, 0xFF, global), then calls fn_1_17A394
// over the filled block and returns the object.
//
//
// EQUIVALENT: same calls, arguments and stores; GC/2.7 does not fuse
// the sub-object address computation into the vtable load (lwzu) in
// the fill loop, one instruction longer.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Sub {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual s32 slot14(s32 arg, void* ctx);
};

struct Glob {
    u8 pad00[0x1C];
    Sub sub;          // +0x1C
};

struct Obj {
    s32 f00;          // 0x00
    s32 f04;          // 0x04
    u8 bytes08[0x14]; // 0x08..0x1B
};

extern Glob* lbl_1_bss_49064;
extern "C" void fn_1_17A394(void* a, int n1, int n2, void* b);

extern "C" Obj* fn_1_1782E0(Obj* obj, s32 value) {
    obj->f00 = value;
    obj->f04 = lbl_1_bss_49064->sub.slot14(0x7FFFFFFF, (void*)lbl_1_bss_49064);
    for (s32 i = 0; i < 0x10; i++) {
        obj->bytes08[i] = (u8)lbl_1_bss_49064->sub.slot14(0xFF, (void*)lbl_1_bss_49064);
    }
    fn_1_17A394(obj->bytes08, 0x10, 0x400, (char*)obj + 0x1C);
    return obj;
}
