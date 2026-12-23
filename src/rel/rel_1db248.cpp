// REL unit .text 0x1DB248..0x1DB2B8 (+ .ctors word): forwards this+0x20 to
// virtual slot 0x50 of the object at +0x68 when one is present; the TU's
// static initializer stores the float limits into the shared pool at
// lbl_1_bss_53950+128..136.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Inner {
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
    virtual void slot50(void* arg);  // vtable +0x50
};

struct Obj {
    u8 pad00[0x68];
    Inner* inner;  // 0x68
};

extern "C" {
extern int __float_epsilon[];
extern int __float_max[];
extern int __float_min[];
extern u8 lbl_1_bss_53950[];

void fn_1_1DB248(Obj* self) {
    Inner* inner = self->inner;
    if (inner != 0) {
        inner->slot50((char*)self + 0x20);
    }
}

void fn_1_1DB288() {
    float* pool = (float*)(lbl_1_bss_53950 + 128);
    pool[0] = *(float*)__float_epsilon;
    pool[1] = *(float*)__float_max;
    pool[2] = *(float*)__float_min;
}
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_1DB288;
#pragma force_active off
