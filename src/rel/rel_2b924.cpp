// REL unit .text 0x2B924..0x2B954: calls virtual slot +0x34 of the object at
// +0x4 with argument 0.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

struct TwinVBase {
    void* allocator;        // 0x00
};

struct TwinVOwned12i : TwinVBase {
    virtual void v0();      // vtable +0x08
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
    virtual void v11(int);  // vtable +0x34
};

extern "C" void fn_1_2B924(TwinVOwned12i* p) {
    p->v11(0);
}
