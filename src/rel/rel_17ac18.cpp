// REL unit .text 0x17AC18..0x17ACD4:
//   fn_1_17AC18 calls fn_1_13C8AC(holder-word, arg1, arg2*arg3) and
//     returns its result divided by arg2, or 0 when it returns 0. The
//     holder word is the value at +0x18 of the first argument.
//   fn_1_17AC60 goes through the holder at +0x18 to the inner object
//     (holder+0, vtable at +4): calls slot 0x1C(inner, holder, arg1,
//     arg2*arg3), or uses 0 when the inner object is null, then the
//     same divide-or-zero tail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Base {
    void* f0;         // +0x00 (vtable pointer follows at +0x04)
};

struct Inner : Base {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual s32 slot1C(void* holder, s32 a, s32 b);   // +0x1C
};

struct Obj {
    u8 pad00[0x18];
    void* f18;        // +0x18
};

extern "C" s32 fn_1_13C8AC(void* a, s32 b, s32 c);

extern "C" s32 fn_1_17AC18(Obj* obj, s32 arg1, s32 arg2, s32 arg3) {
    s32 result = fn_1_13C8AC(obj->f18, arg1, arg2 * arg3);
    if (result == 0) {
        return 0;
    }
    return result / arg2;
}

extern "C" s32 fn_1_17AC60(Obj* obj, s32 arg1, s32 arg2, s32 arg3) {
    void** holder = (void**)obj->f18;
    Inner* inner = (Inner*)*holder;
    s32 result = inner != 0 ? inner->slot1C((void*)holder, arg1, arg2 * arg3) : 0;
    if (result == 0) {
        return 0;
    }
    return result / arg2;
}
