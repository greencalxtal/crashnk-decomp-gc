// REL unit .text 0x228858..0x228AD8: fn_1_228858 stops the three
// sub-objects at +0x38/+0x3C/+0x40 (slot +0x58, byte/half flag
// stores, slot +0x74); fn_1_2288FC converts the arg1 tick count to a
// wrapped phase (period = *(arg0+0x20) * *(arg0+0x24)) and hands
// {phase/w, -quotient/h, 0} to fn_800A6E80 at the +0x38 matrix plus
// the lbl_8023973C offset.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

extern void* lbl_8023973C;
extern float lbl_1_rodata_179A8;

extern "C" {
void fn_8011CE18(void* arg0);
void fn_800A6E80(void* m, void* v);
}

extern "C" void fn_1_228858(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_8011CE18(arg0_);
    void* o38 = *(void**)(arg0 + 0x38);
    ((void (**)(void*, int))*(void**)o38)[0x58 / 4](o38, 0);
    *(u8*)((char*)o38 + 0x52) = 0;
    *(u16*)((char*)o38 + 0x50) = 2;
    void* o3C = *(void**)(arg0 + 0x3C);
    ((void (**)(void*, int))*(void**)o3C)[0x58 / 4](o3C, 0);
    void* o40 = *(void**)(arg0 + 0x40);
    ((void (**)(void*, int))*(void**)o40)[0x58 / 4](o40, 0);
    ((void (**)(void*, int))*(void**)o40)[0x74 / 4](o40, 1);
}

extern "C" void fn_1_2288FC(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    s32 w = *(s32*)(arg0 + 0x20);
    s32 h = *(s32*)(arg0 + 0x24);
    u32 ticks = ((u32 (**)(void*))*(void**)arg1)[0x5C / 4](arg1);
    f32 t = lbl_1_rodata_179A8 * (f32)ticks * *(f32*)(arg0 + 0x28);
    s32 period = w * h;
    f32 var;
    if (t < 0.0f) {
        var = t + (f32)(((s32)(-t / (f32)period) + 1) * period);
    } else {
        var = t - (f32)((s32)(t / (f32)period) * period);
    }
    s32 total = (s32)var;
    s32 quot = total / w;
    f32 vec[3];
    vec[0] = (f32)(total % w) / (f32)w;
    vec[1] = -(f32)quot / (f32)h;
    vec[2] = 0.0f;
    void* base = *(void**)(arg0 + 0x38);
    s32 offset = *(s32*)((char*)lbl_8023973C + 8);
    fn_800A6E80((char*)base + offset, vec);
}
