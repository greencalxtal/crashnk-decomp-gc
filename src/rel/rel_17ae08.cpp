// REL unit .text 0x17AE08..0x17AF88: accessors through the holder at
// +0x18. Each loads the holder pointer, then the inner object at
// holder+0, and calls a virtual slot (0x20/0x24/0x28/0x2C) on the inner
// object (whose vtable pointer sits at +4, behind its base word) with
// the holder as first explicit argument, or returns a 0/-1 default
// when the inner object is null. fn_1_17AEA8 maps its third argument
// 0/1/2 to 1/2/3 (other values return -1) and reports whether the
// slot 0x28 byte result equals 1.
//
// EQUIVALENT: same size and calls; only the ==1 boolean tail of
// fn_1_17AEA8 differs (4 words, cntlzw idiom vs retail subfe chain).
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
    virtual void v5();
    virtual s32 slot20(void* holder, s32 a, s32 b);   // +0x20
    virtual s32 slot24(void* holder, s32 a);          // +0x24
    virtual s32 slot28(void* holder, s32 code, s32 a); // +0x28
    virtual s32 slot2C(void* holder);                 // +0x2C
};

struct Obj {
    u8 pad00[0x18];
    void** holder;    // +0x18: pointer to the holder word
};

extern "C" s32 fn_1_17AE08(Obj* obj, s32 arg1, s32 arg2) {
    void** holder = obj->holder;
    Inner* inner = (Inner*)*holder;
    return inner != 0 ? inner->slot20((void*)holder, arg1, arg2) : 0;
}

extern "C" s32 fn_1_17AE5C(Obj* obj, s32 arg1) {
    void** holder = obj->holder;
    Inner* inner = (Inner*)*holder;
    return inner != 0 ? inner->slot24((void*)holder, arg1) : 0;
}

extern "C" s32 fn_1_17AEA8(Obj* obj, s32 arg1, s32 arg2) {
    s32 code;
    switch (arg2) {
    case 0:
        code = 1;
        break;
    case 1:
        code = 2;
        break;
    case 2:
        code = 3;
        break;
    default:
        return -1;
    }
    void** holder = obj->holder;
    Inner* inner = (Inner*)*holder;
    s32 result;
    if (inner != 0) {
        result = inner->slot28((void*)holder, code, arg1);
    } else {
        result = 0;
    }
    return (u8)result == 1;
}

extern "C" s32 fn_1_17AF44(Obj* obj) {
    void** holder = obj->holder;
    Inner* inner = (Inner*)*holder;
    return inner != 0 ? inner->slot2C((void*)holder) : 0;
}
