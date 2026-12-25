// REL unit .text 0xD4CD8..0xD4E18 (weapons: stream handle constructor/update).
//
// fn_1_D4CD8 forwards its two arguments to fn_1_CF99C(this, a, b, 0x1C),
// stores the vtable-ish pointer lbl_1_data_12110 at +4, creates the
// "powerups/crate_fruit" stream through fn_1_68E30 at +0x14 and starts it with
// fn_1_6C160(stream, 0, 0).
// fn_1_D4D48 runs the 64-bit guard: once the s64 at obj+0x28 minus the s64 at
// obj+0x38 exceeds half of the s64 at obj+0xA8, self+8->0x40 decides between
// fn_1_CFC34(self) and (when the byte at stream+0x1E is 2) storing 1.5f at
// obj+0x114, then fn_1_6C160(stream,0,0). fn_1_CFA64(self) runs last.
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
typedef signed long long s64;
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

// True once (pair at +0x28) - (pair at +0x38) is past half of the pair at +0xA8.
static int past_half(void* obj) {
    char* p = (char*)obj;
    s64 now = *(s64*)(p + 0x28);
    s64 start = *(s64*)(p + 0x38);
    return now - start > *(s64*)(p + 0xA8) / 2;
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
    char* data = *(char**)((char*)self + 8);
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
    fn_1_CFA64(self);
}
}
