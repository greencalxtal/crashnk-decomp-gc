// REL unit .text 0xD4CD8..0xD4E18 (weapons: stream handle constructor/update).
//
// fn_1_D4CD8 forwards its two arguments to fn_1_CF99C(this, a, b, 0x1C),
// stores the vtable-ish pointer lbl_1_data_12110 at +4, creates the
// "powerups/crate_fruit" stream through fn_1_68E30 at +0x14 and starts it with
// fn_1_6C160(stream, 0, 0).
// fn_1_D4D48 runs the 64-bit guard: the pair at +0x28/+0x2C minus the pair at
// +0x38/+0x3C must not exceed the pair at +0xA8/+0xAC halved; while inside the
// window, self+8->0x40 decides between fn_1_CFC34(self) and (when
// stream->0x1E == 2) storing 1.5f at obj+0x114 before fn_1_6C160(stream,0,0).
// fn_1_CFA64(self) runs last.
//
// The 64-bit guard is written as plain 64-bit arithmetic (same shape as
// rel_d2f48.cpp): retail computes the difference with subfc/subfe and halves
// the +0xA8 pair with a rotate/addze rounding sequence, so the exact rounding
// is not reproduced (equivalent, not matching).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d4cd8.s).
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
void fn_1_CF99C(void* self, u32 a, u32 b, u8 c);
void* fn_1_68E30(void* pool, char* name, s32 a, void* d);
void fn_1_6C160(void* stream, s32 a, s32 b);
void fn_1_CFC34(void* self);
void fn_1_CFA64(void* self);

extern void* lbl_1_bss_16CB0;
extern char lbl_1_data_120F8[];
extern char lbl_1_data_12110[];

// 64-bit window test: (pair at +0x28) - (pair at +0x38) <= (pair at +0xA8)/2
static int in_window(void* obj) {
    u64 now = ((u64)*(u32*)((char*)obj + 0x28) << 32) | *(u32*)((char*)obj + 0x2C);
    u64 start = ((u64)*(u32*)((char*)obj + 0x38) << 32) | *(u32*)((char*)obj + 0x3C);
    u64 span = ((u64)*(u32*)((char*)obj + 0xA8) << 32) | *(u32*)((char*)obj + 0xAC);
    return (long long)(now - start) > (long long)span / 2;
}

void* fn_1_D4CD8(void* self, u32 a, u32 b) {
    fn_1_CF99C(self, a, b, 0x1C);
    *(void**)((char*)self + 4) = lbl_1_data_12110;
    *(void**)((char*)self + 0x14) =
        fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_120F8, 0, (void*)&lbl_1_bss_16CB0);
    fn_1_6C160(*(void**)((char*)self + 0x14), 0, 0);
    return self;
}

void fn_1_D4D48(void* self) {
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
    fn_1_CFA64(self);
}
}
