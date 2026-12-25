// REL unit .text 0xD2F48..0xD3090 (power-ups: crate update).
//
// fn_1_D2F48 lazily creates the crate sound stream at self+0x14: when it is
// still null, the byte at self+8->0x90 picks "powerups/crate_x" or
// "powerups/crate_question", and the stream is started with
// fn_1_6C160(stream, 0, 0). Then the 64-bit guard runs: once the s64 at
// obj+0x28 minus the s64 at obj+0x38 exceeds half of the s64 at obj+0xA8,
// self+8->0x40 decides between fn_1_CFC34(self) and (when the byte at
// stream+0x1E is 2) storing 1.5f at obj+0x114, then
// fn_1_6C160(stream, 0, 0). The base update fn_1_CFA64(self) runs last.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d2f48.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long long s64;
typedef signed long s32;
typedef float f32;

extern "C" {
void* fn_1_68E30(void* pool, char* name, s32 a, void* d);
void fn_1_6C160(void* stream, s32 a, s32 b);
void fn_1_CFC34(void* self);
void fn_1_CFA64(void* self);

extern void* lbl_1_bss_16CB0;
extern char lbl_1_data_11F80[];
extern char lbl_1_data_11F94[];

// True once (pair at +0x28) - (pair at +0x38) is past half of the pair at +0xA8.
static int past_half(void* obj) {
    char* p = (char*)obj;
    s64 now = *(s64*)(p + 0x28);
    s64 start = *(s64*)(p + 0x38);
    return now - start > *(s64*)(p + 0xA8) / 2;
}

void fn_1_D2F48(void* self) {
    char* data = *(char**)((char*)self + 8);
    if (*(void**)((char*)self + 0x14) == 0) {
        if (*(u8*)(data + 0x90) != 0) {
            *(void**)((char*)self + 0x14) = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_11F80, 0,
                               (void*)&lbl_1_bss_16CB0);
        } else {
            *(void**)((char*)self + 0x14) = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_11F94, 0,
                               (void*)&lbl_1_bss_16CB0);
        }
        fn_1_6C160(*(void**)((char*)self + 0x14), 0, 0);
    }
    {
        void* stream = *(void**)((char*)self + 0x14);
        void* obj = *(void**)stream;
        if (past_half(obj)) {
            if (*(u8*)(data + 0x40) == 0) {
                fn_1_CFC34(self);
            } else {
                if ((s32)*(u8*)((char*)stream + 0x1E) == 2) {
                    *(f32*)((char*)obj + 0x114) = 1.5f;
                }
                fn_1_6C160(*(void**)((char*)self + 0x14), 0, 0);
            }
        }
    }
    fn_1_CFA64(self);
}
}
