// REL unit .text 0x75D08..0x75DDC (auto/tu_075d08, AI difficulty).
//
// fn_1_75D08 (self, arg): runs the base constructor fn_1_75A68, sets the
// table address lbl_1_data_E6B0 at +4 and the flag byte at +8 to 0, then asks
// arg for a sub-object with its virtual slot 0x1C (argument 0xC). When that
// object P is not null it gets the vtable lbl_1_data_AAC0 and two words copied
// from the global at lbl_1_bss_84C0 (the .0xC object's .0xC word). Then
// self+0xC = P and 20 floats of lbl_1_rodata_148F8 are stored at
// self+0x1C88 .. self+0x1CE4.
// The retail code stores lbl_1_data_C10 and lbl_1_data_BE0 into P+0 before
// lbl_1_data_AAC0; the first two stores are dead and kept only to match retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_vtable_header.h"

typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Getter {
    IG_MWCC_VT_HEADER();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* get(s32 n);  // 0x1C
};

extern "C" {
extern void* lbl_1_bss_84C0;
extern char lbl_1_data_AAC0[];
extern char lbl_1_data_BE0[];
extern char lbl_1_data_C10[];
extern char lbl_1_data_E6B0[];
extern const f32 lbl_1_rodata_148F8;
void fn_1_75A68(void* self, void* key);

void* fn_1_75D08(void* self, void* arg) {
    fn_1_75A68(self, arg);
    *(void**)((char*)self + 4) = lbl_1_data_E6B0;
    *((char*)self + 8) = 0;

    void* p = static_cast<Getter*>(arg)->get(0xC);
    if (p != 0) {
        void* g = lbl_1_bss_84C0;
        void* q = *(void**)((char*)g + 0xC);
        u32 val = *(u32*)((char*)q + 0xC);
        ((void**)p)[0] = lbl_1_data_C10;     // dead stores, as retail
        ((void**)p)[0] = lbl_1_data_BE0;
        ((void**)p)[0] = lbl_1_data_AAC0;
        ((u32*)p)[1] = val;
        ((u32*)p)[2] = val;
    }
    *(void**)((char*)self + 0xC) = p;

    f32 k = lbl_1_rodata_148F8;
    for (s32 j = 19; j >= 0; j--) {
        *(f32*)((char*)self + 0x1C88 + 4 * j) = k;
    }
    return self;
}
}
