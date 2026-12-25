// REL unit .text 0xD2F48..0xD3090 (power-ups: crate update).
//
// fn_1_D2F48 lazily creates the crate sound stream at self+0x14: when it is
// still null, the byte at self+8->0x90 picks "powerups/crate_x" or
// "powerups/crate_question", and the stream is started with
// fn_1_6C160(stream, 0, 0). Then the 64-bit guard runs: the pair at
// +0x28/+0x2C minus the pair at +0x38/+0x3C must not exceed the pair at
// +0xA8/+0xAC halved; while inside the window, self+8->0x40 decides between
// fn_1_CFC34(self) and (when self+0x14->0x1E == 2) storing 1.5f at
// stream+0x114 before fn_1_6C160(stream, 0, 0). The base update
// fn_1_CFA64(self) runs last.
//
// The 64-bit guard is written as plain 64-bit arithmetic: retail computes the
// difference with subfc/subfe and halves the +0xA8 pair with a rotate/addze
// rounding sequence, so the exact rounding of the halved value is not
// reproduced (equivalent, not matching).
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
typedef unsigned long long u64;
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

// 64-bit window test: (pair at +0x28) - (pair at +0x38) <= (pair at +0xA8)/2
static int in_window(void* obj) {
    u64 now = ((u64)*(u32*)((char*)obj + 0x28) << 32) | *(u32*)((char*)obj + 0x2C);
    u64 start = ((u64)*(u32*)((char*)obj + 0x38) << 32) | *(u32*)((char*)obj + 0x3C);
    u64 span = ((u64)*(u32*)((char*)obj + 0xA8) << 32) | *(u32*)((char*)obj + 0xAC);
    return (long long)(now - start) > (long long)span / 2;
}

void fn_1_D2F48(void* self) {
    if (*(void**)((char*)self + 0x14) == 0) {
        void* stream;
        if (*(u8*)((char*)*(void**)((char*)self + 8) + 0x90) != 0) {
            stream = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_11F80, 0,
                               (void*)&lbl_1_bss_16CB0);
        } else {
            stream = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_11F94, 0,
                               (void*)&lbl_1_bss_16CB0);
        }
        *(void**)((char*)self + 0x14) = stream;
        fn_1_6C160(stream, 0, 0);
    }
    {
        void* stream = *(void**)((char*)self + 0x14);
        void* obj = *(void**)stream;
        if (in_window(obj)) {
            if (*(u8*)((char*)*(void**)((char*)self + 8) + 0x40) == 0) {
                fn_1_CFC34(self);
            } else {
                if (*(u8*)((char*)stream + 0x1E) == 2) {
                    *(f32*)((char*)obj + 0x114) = 1.5f;
                }
                fn_1_6C160(stream, 0, 0);
            }
        }
    }
    fn_1_CFA64(self);
}
}
