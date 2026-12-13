// REL unit .text 0x17AD7C..0x17AE00:
//   fn_1_17AD7C calls slot 0x34(inner, holder) on the inner object at
//     holder+0 (holder at +0x18) when it is non-null, and returns 0.
//   fn_1_17ADBC reads one byte through fn_1_13C8AC(holder-word, &byte,
//     1): returns the byte sign-extended when the call returns 1,
//     otherwise -1.
//
//
// EQUIVALENT: same size and calls; only the byte sign-extension in
// fn_1_17ADBC differs by register choice (2 words).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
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
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void slot34(void* holder);   // +0x34
};

struct Obj {
    u8 pad00[0x18];
    void* f18;        // +0x18
};

extern "C" unsigned long fn_1_13C8AC(void* a, void* b, s32 c);

extern "C" s32 fn_1_17AD7C(Obj* obj) {
    void** holder = (void**)obj->f18;
    Inner* inner = (Inner*)*holder;
    if (inner != 0) {
        inner->slot34((void*)holder);
    }
    return 0;
}

extern "C" s8 fn_1_17ADBC(Obj* obj) {
    u8 byte;
    if (fn_1_13C8AC(obj->f18, &byte, 1) == 1) {
        return (s8)byte;
    }
    return -1;
}
