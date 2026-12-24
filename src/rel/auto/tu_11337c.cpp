// REL unit .text 0x11337C..0x1135F8: HUD element slide animation. fn_1_11337C
// builds the matrix from two vectors and hands it to the camera's draw slot,
// fn_1_1134B4 interpolates the two endpoints, fn_1_11351C drives it by time.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

extern "C" {
void* fn_1_13E8C(void* self, s32 i);
void* fn_1_147AC(void* self, const s32* table, s32 count);
void* fn_1_4EDC8(void*, s32);
void fn_1_59DE8(void*, void*);
void fn_800A66FC(void*);
void fn_800A6E3C(void*, void*);
void fn_800A7F1C(void* m, void* t, void* q, void* s);
void fn_800AD840(void* a, void* b, void* c, f32 d);
extern void* lbl_1_bss_12C5C;
extern void* lbl_1_bss_4AD4;
extern void* lbl_1_bss_84C0;
}

#pragma dont_inline on

extern "C" void fn_1_11337C(void* self, void* a, void* b) {
    f32 m[16];
    f32 v[3];
    fn_800A66FC(m);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 1.0f;
    void* obj = fn_1_4EDC8(lbl_1_bss_12C5C, 0);
    if (U8(PTR(obj, 8), 0x30) != 0) {
        f32 m2[16];
        fn_800A66FC(m2);
        fn_1_59DE8(obj, m2);
        v[0] = m2[8];
        v[1] = m2[9];
        v[2] = m2[10];
    }
    fn_800A7F1C(m, a, b, v);
    s32 key = 9;
    void* p = fn_1_147AC(fn_1_13E8C(lbl_1_bss_4AD4, 0), &key, 1);
    fn_800A6E3C((u8*)p + 0x14, m);
    U8(p, 0x10) = 1;
}

extern "C" void fn_1_1134B4(void* self, f32 t) {
    f32 a[3];
    f32 b[3];
    fn_800AD840(a, (u8*)self + 0x70, (u8*)self + 0x7C, t);
    fn_800AD840(b, (u8*)self + 0x88, (u8*)self + 0x94, t);
    fn_1_11337C(self, a, b);
}

extern "C" s32 fn_1_11351C(void* self) {
    f32 t = (f32)(S32(PTR(lbl_1_bss_84C0, 4), 0xC) - S32(self, 0x6C)) / (f32)S32(self, 0x44);
    t = t < 1.0f ? t : 1.0f;
    fn_1_1134B4(self, t);
    return 1.0f == t ? 1 : 0;
}

extern "C" s32 fn_1_1135DC(void* self) {
    s32* p = (s32*)PTR(self, 0xC);
    if (p)
        return *p;
    return 0;
}
