// REL unit .text 0x20D154 (fn_1_20D154): two-pass matrix build over
// the fn_800A66FC/fn_800A6E3C/fn_800A67F4/fn_800A70D8/fn_800A6EE0
// helpers, dispatched through slot 0x74 on the two objects at
// arg0+0x40. Verified against the retail disassembly; the two
// 64-byte matrices are full f32[16] stack buffers (not scalars).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef signed long s32;
typedef float f32;

struct Vt74 {
    u8 pad000[0x74];
    void (*slot74)(void* self, f32* mat);     // +0x74
};

extern "C" {
void fn_800A66FC(f32* mat);
void fn_800A67F4(f32* out, f32* a, f32* b);
void fn_800A6E3C(f32* mat, void* obj);
void fn_800A6EE0(f32* mat, f32* vec);
void fn_800A70D8(f32* mat, f32* vec);
void fn_801271E4(void* a, void* b);
extern u8 lbl_802399F0[];
extern f32 lbl_1_data_2EAE0;
}

extern "C" void fn_1_20D154(void* arg0, void* arg1) {
    f32 mat60[16];
    f32 mat20[16];
    fn_800A66FC(mat60);
    fn_800A66FC(mat20);
    for (s32 i = 0; i < 2; i++) {
        fn_800A6E3C(mat20, lbl_802399F0);
        fn_800A6E3C(mat60, lbl_802399F0);
        mat60[14] = (i == 1) ? -1.0f : 1.0f;
        mat60[0] = -1.0f;
        mat60[5] = -1.0f;
        fn_800A67F4(mat20, mat20, mat60);
        fn_800A6E3C(mat60, lbl_802399F0);
        mat60[11] = 1.0f;
        mat60[15] = 0.0f;
        fn_800A67F4(mat20, mat20, mat60);
        fn_800A6E3C(mat60, lbl_802399F0);
        f32 vec1[3];
        vec1[2] = 1.0f;
        vec1[0] = 0.5f + lbl_1_data_2EAE0;
        vec1[1] = vec1[0];
        fn_800A70D8(mat60, vec1);
        f32 vec2[3];
        vec2[0] = 0.5f;
        vec2[1] = 0.5f;
        vec2[2] = 0.0f;
        fn_800A6EE0(mat60, vec2);
        fn_800A67F4(mat20, mat20, mat60);
        void* obj = *(void**)((char*)arg0 + i * 4 + 0x40);
        ((Vt74*)*(void***)obj)->slot74(obj, mat20);
    }
    fn_801271E4(arg0, arg1);
}
