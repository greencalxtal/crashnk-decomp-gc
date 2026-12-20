// REL unit .text 0x12BA4..0x12C1C (from auto/tu_012ba4): two functions.
//
// fn_1_12BA4 copies the global reference-counted handle at lbl_1_bss_4684 into
// the caller's holder (arg0 +0) and, when the handle is non-null, increments
// its count at +4 (the acquire side of rel_12b4c's release).
//
// fn_1_12BCC is the static initializer of that global: it clears the handle,
// registers fn_1_7A0C as its destructor through __register_global_object with
// lbl_1_bss_4678 as registration node, and is listed in .ctors at 0x30.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct RefObj {
    void** vt;      // 0x00
    u32 rc;         // 0x04
};

struct Holder {
    RefObj* ptr;    // 0x00
};

extern "C" {
extern RefObj* lbl_1_bss_4684;
extern u32 lbl_1_bss_4678[];
void fn_1_7A0C(void* o);
void __register_global_object(void* object, void* dtor, void* regmem);
void fn_1_12BCC();
}

extern "C" void fn_1_12BA4(Holder* h) {
    h->ptr = lbl_1_bss_4684;
    RefObj* p = h->ptr;
    if (p != 0) {
        p->rc++;
    }
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_12BCC;
#pragma force_active off

extern "C" void fn_1_12BCC() {
    lbl_1_bss_4684 = 0;
    __register_global_object(&lbl_1_bss_4684, (void*)fn_1_7A0C, (void*)lbl_1_bss_4678);
}
