// REL unit .text 0x181F5C..0x18202C:
//   fn_1_181F5C calls vtable slot 0x54 of the first argument with a
//     64-byte stack buffer, passes the buffer through fn_800AAAA8 with
//     the second argument, and returns the slot result.
//   fn_1_181FB0 does the same slot call with four extra arguments
//     (the 5th..8th of its signature), then also passes the buffer
//     through fn_800A6EFC with the third argument.
//
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Elem {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual s32 slot54(void* buf);
};

struct Elem5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual s32 slot54(void* buf, s32 a, s32 b, s32 c, s32 d);
};

extern "C" void fn_800AAAA8(s32 arg, void* buf);
extern "C" void fn_800A6EFC(void* buf, s32 arg);

extern "C" s32 fn_1_181F5C(Elem* obj, s32 arg1) {
    u8 buf[64];
    s32 result = obj->slot54(buf);
    fn_800AAAA8(arg1, buf);
    return result;
}

extern "C" s32 fn_1_181FB0(Elem5* obj, s32 arg1, s32 arg2, s32 unused, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    u8 buf[64];
    s32 result = obj->slot54(buf, arg4, arg5, arg6, arg7);
    fn_800AAAA8(arg1, buf);
    fn_800A6EFC(buf, arg2);
    return result;
}
