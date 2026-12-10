// REL unit .text 0x1D469C..0x1D477C: small owner/holder pair (fn_1_1D469C
// 0x6C, fn_1_1D4708 0x74). The first stores its source object and a derived
// 0x8C-byte object; the second is the holder's destructor with a delete flag.
//
// Carved from auto/tu_1d469c.cpp. Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_1d469c.s); names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed long s32;

extern "C" {
void* fn_1_115B60(void* obj, void* owner);
void fn_1_116830(void* obj, s32 v);
void fn_80006E00(void* obj);
}

// Vtable view of the two objects: only the slots the pair calls are named.
// Declaring them virtual reproduces mwcc's `lwz r12,0(rN); lwz r12,slot(r12)`
// call sequence.
class VObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* v5(s32 size); // 0x1C
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(void* p); // 0x2C
};

// Stores the source and builds the 0x8C-byte object it vends.
extern "C" void* fn_1_1D469C(void* self, void* src) {
    *(void**)self = src;
    void* obj = ((VObj*)src)->v5(0x8C);
    if (obj)
        obj = fn_1_115B60(obj, src);
    *(void**)((char*)self + 4) = obj;
    return self;
}

// Destructor: release the held object through its owner's vtable 0x2C, then
// free the holder when the delete flag is positive.
extern "C" void* fn_1_1D4708(void* self, short flags) {
    if (self) {
        void* obj = *(void**)((char*)self + 4);
        fn_1_116830(obj, -1);
        void* owner = *(void**)obj;
        ((VObj*)owner)->v9(obj);
        if (flags > 0)
            fn_80006E00(self);
    }
    return self;
}
