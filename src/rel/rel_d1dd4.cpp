// REL unit .text 0xD1DD4..0xD1FA8 (weapons: sound stream handle + update).
//
// fn_1_D1DD4 forwards (a, b) to fn_1_CF99C(this, a, b, 0x22), stores
// lbl_1_data_11EFC at +4, clears +0x14 and returns this.
// fn_1_D1E1C lazily creates the stream at +0x14: self+8->0x90 picks
// lbl_1_data_11EA8+4 or +0x20, then the three floats at self+8->0xC..0x14 are
// passed as a vector to fn_1_1031B8(*lbl_1_bss_43CDC, lbl_1_data_11EA8+0x38,
// vec, 0, 0, 0.0f, 1.0f). The byte at self+8->0x40 then selects the stream
// mode: 2 (and fn_1_6C43C(stream, 1) when stream->0x1E == 2 and stream->0x1C),
// 1 or 0 from self+8->0x41. fn_1_CFA64(self) runs last.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d1dd4.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

extern "C" {
void fn_1_CF99C(void* self, u32 a, u32 b, u8 c);
void* fn_1_68E30(void* pool, char* name, s32 a);
void fn_1_1031B8(void* mgr, char* event, f32* vec, s32 a, s32 b, f32 c, f32 d);
void fn_1_6C160(void* stream, s32 a, s32 b);
void fn_1_6C43C(void* stream, s32 a);
void fn_1_CFA64(void* self);

extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_43CDC;
extern char lbl_1_data_11EA8[];
extern char lbl_1_data_11EFC[];

void* fn_1_D1DD4(void* self, u32 a, u32 b) {
    fn_1_CF99C(self, a, b, 0x22);
    *(void**)((char*)self + 4) = lbl_1_data_11EFC;
    *(void**)((char*)self + 0x14) = 0;
    return self;
}

void fn_1_D1E1C(void* self) {
    char* sub = *(char**)((char*)self + 8);

    if (*(void**)((char*)self + 0x14) == 0) {
        if (*(u8*)(sub + 0x90) != 0) {
            *(void**)((char*)self + 0x14) = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_11EA8 + 4, 0);
        } else {
            *(void**)((char*)self + 0x14) = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_11EA8 + 0x20, 0);
        }
        {
            f32 vec[3];
            vec[0] = *(f32*)(sub + 0xC);
            vec[1] = *(f32*)(sub + 0x10);
            vec[2] = *(f32*)(sub + 0x14);
            fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_11EA8 + 0x38, vec, 0, 0, 0.0f, 1.0f);
        }
    }
    if (*(u8*)(sub + 0x40) == 0) {
        void* stream = *(void**)((char*)self + 0x14);
        int flag = 0;
        fn_1_6C160(stream, 2, 0);
        if (*(u8*)((char*)stream + 0x1E) == 2 && *(u8*)((char*)stream + 0x1C) != 0) {
            flag = 1;
        }
        if (flag) {
            fn_1_6C43C(stream, 1);
        }
    } else {
        if (*(u8*)(sub + 0x41) != 0) {
            fn_1_6C160(*(void**)((char*)self + 0x14), 1, 0);
        } else {
            fn_1_6C160(*(void**)((char*)self + 0x14), 0, 0);
        }
    }
    fn_1_CFA64(self);
}
}
