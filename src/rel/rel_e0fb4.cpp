// REL unit .text 0xE0FB4..0xE1018 (weapons: sound stream handle constructor).
//
// fn_1_E0FB4 forwards its argument to fn_1_E079C(this, a, 0xC, 0) (which
// stores a at +0 and the byte 0xC at +8), stores lbl_1_data_1266C at +4,
// creates the stream lbl_1_data_12658 through fn_1_68E30 at +0x34 and
// returns this.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0e0fb4.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" {
void fn_1_E079C(void* self, u32 a, u8 b, s32 c);
void* fn_1_68E30(void* pool, char* name, s32 a, void* d);

extern void* lbl_1_bss_16CB0;
extern char lbl_1_data_12658[];
extern char lbl_1_data_1266C[];

void* fn_1_E0FB4(void* self, u32 a) {
    fn_1_E079C(self, a, 0xC, 0);
    *(void**)((char*)self + 4) = lbl_1_data_1266C;
    *(void**)((char*)self + 0x34) =
        fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_12658, 0, (void*)&lbl_1_bss_16CB0);
    return self;
}
}
