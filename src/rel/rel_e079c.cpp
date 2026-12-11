// REL unit .text 0xE079C..0xE08C0 (weapons: sound stream handle base class).
//
// fn_1_E079C is the base constructor: it stores the handle argument at +0,
// runs the three vtable stores of the base/member/own classes at +4
// (lbl_1_data_35B8, lbl_1_data_35C8, lbl_1_data_125B0), the byte argument at
// +8, and clears +0xC and +0x30.
// fn_1_E07D8 is the deleting destructor: it releases the stream at +0x30
// through fn_1_69010(pool, stream), runs the two inlined base destructors
// (each keeps its own null check) and calls fn_80006E00(this) when the
// signed short delete flag is positive.
// fn_1_E0878 reports the stream's +0x1C byte after fn_1_6C0D8, or 1 when
// there is no stream.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0e079c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;

extern "C" {
void fn_80006E00(void* p);
void fn_1_69010(void* pool, void* p);
void fn_1_6C0D8(void* p);

extern void* lbl_1_bss_16CB0;
extern char lbl_1_data_35B8[];
extern char lbl_1_data_35C8[];
extern char lbl_1_data_125B0[];

void fn_1_E079C(void* self, u32 a, u8 b) {
    *(u32*)self = a;
    *(void**)((char*)self + 4) = lbl_1_data_35B8;
    *(void**)((char*)self + 4) = lbl_1_data_35C8;
    *(u8*)((char*)self + 8) = b;
    *(u32*)((char*)self + 0xC) = 0;
    *(void**)((char*)self + 4) = lbl_1_data_125B0;
    *(u32*)((char*)self + 0x30) = 0;
}

void* fn_1_E07D8(void* self, s16 flag) {
    if (self != 0) {
        *(void**)((char*)self + 4) = lbl_1_data_125B0;
        void* stream = *(void**)((char*)self + 0x30);
        if (stream != 0) {
            fn_1_69010(lbl_1_bss_16CB0, stream);
            *(u32*)((char*)self + 0x30) = 0;
        }
        if (self != 0) {
            *(void**)((char*)self + 4) = lbl_1_data_35C8;
            if (self != 0)
                *(void**)((char*)self + 4) = lbl_1_data_35B8;
        }
        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}

u32 fn_1_E0878(void* self) {
    if (*(void**)((char*)self + 0x30) != 0) {
        fn_1_6C0D8(*(void**)((char*)self + 0x30));
        return *(u8*)(*(char**)((char*)self + 0x30) + 0x1C);
    }
    return 1;
}
}
