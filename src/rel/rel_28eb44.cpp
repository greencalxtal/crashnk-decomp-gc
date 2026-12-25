// REL unit .text 0x28EB44..0x28F20C region:
// fn_1_28EB44(arg0,arg1,arg2,arg3,farg0) calls
// fn_1_28EC48(arg0,arg2,arg1), stamps
// lbl_1_data_3683C, stores farg0 at +0x134, byte
// 0 at +0x138, -1 at +0x13C, *(f32*)lbl_1_rodata_
// 1B008 at +0x140, 0 at +0x1D0, arg2+0xE0 at +0xE0,
// copies the 12 floats at arg3 to +0x60, then
// fn_1_28EDA8(arg0). fn_1_28EC48 is the base ctor
// (fn_1_2325D4, vt 3663C, +/-lbl_1_bss_66D2C box,
// +0x18=arg1, +0x14=arg2, BSS 68C50 floats at
// +0x40, id counter lbl_1_bss_66B74++ at +0x50).
// fn_1_28ED14 copies 12 floats from arg1 to +0x60,
// calls fn_1_28EDA8(arg0), then
// fn_1_292F50(*(arg0+0x18)). fn_1_28EDA8 sets
// +0xE0 = *(arg0+0x18)+0xE0, transforms +0x60
// through fn_1_2F1884 into +0xA0, +0x140 =
// lbl_1_rodata_1B008. fn_1_28EE64 lazily rebuilds
// +0x150/+0x190 transforms when the +0x294 token
// at *(arg0+0x18) changes. fn_1_28EFA0 translates
// the +0x84 point and +0x40 center by arg1 vec3
// (w from the saved f31 register, uninitialized).
// fn_1_28F0F0 sets +0x18/+0xE0 and calls
// fn_1_28EE64. fn_1_28F120 recenters the box at
// +0x20/+0x30 around the transformed +0x40 point
// when *(arg0+0x14) != 0x10 (w uninitialized).

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_3663C[];
extern char lbl_1_data_3683C[];
extern float lbl_1_rodata_1B008;
extern float lbl_1_rodata_1B00C;
extern float lbl_1_bss_66D2C;
extern s32 lbl_1_bss_66B74;
extern float lbl_1_bss_68C50[];

extern "C" {
void* fn_1_28EB44(void* arg0, void* arg1, void* arg2, void* arg3,
                  f32 farg0);
void* fn_1_28EC48(void* arg0, void* arg1, void* arg2);
void fn_1_28ED14(void* arg0, void* arg1);
void fn_1_28EDA8(void* arg0);
void fn_1_28EE64(void* arg0);
void fn_1_28EFA0(void* arg0, void* arg1);
void fn_1_28F0F0(void* arg0, void* arg1);
void fn_1_28F120(void* arg0);

void fn_1_2325D4(void* self);
void fn_1_292F50(void* arg);
void fn_1_2F1884(f32* out, void* src);
void fn_1_2F1DAC(f32* out, void* transform, f32* point);
void fn_1_2F1F24(f32* out, void* a, void* b);
}

extern "C" void* fn_1_28EB44(void* arg0_, void* arg1, void* arg2,
                             void* arg3_, f32 farg0) {
    char* arg0 = (char*)arg0_;
    char* arg3 = (char*)arg3_;
    fn_1_28EC48(arg0_, arg2, arg1);
    *(void**)arg0 = lbl_1_data_3683C;
    *(f32*)(arg0 + 0x134) = farg0;
    *(u8*)(arg0 + 0x138) = 0;
    *(s32*)(arg0 + 0x13C) = -1;
    *(f32*)(arg0 + 0x140) = lbl_1_rodata_1B008;
    *(s32*)(arg0 + 0x1D0) = 0;
    *(void**)(arg0 + 0xE0) = (char*)arg2 + 0xE0;
    *(f32*)(arg0 + 0x60) = *(f32*)arg3;
    *(f32*)(arg0 + 0x64) = *(f32*)(arg3 + 4);
    *(f32*)(arg0 + 0x68) = *(f32*)(arg3 + 8);
    *(f32*)(arg0 + 0x6C) = *(f32*)(arg3 + 0xC);
    *(f32*)(arg0 + 0x70) = *(f32*)(arg3 + 0x10);
    *(f32*)(arg0 + 0x74) = *(f32*)(arg3 + 0x14);
    *(f32*)(arg0 + 0x78) = *(f32*)(arg3 + 0x18);
    *(f32*)(arg0 + 0x7C) = *(f32*)(arg3 + 0x1C);
    *(f32*)(arg0 + 0x80) = *(f32*)(arg3 + 0x20);
    *(f32*)(arg0 + 0x84) = *(f32*)(arg3 + 0x24);
    *(f32*)(arg0 + 0x88) = *(f32*)(arg3 + 0x28);
    *(f32*)(arg0 + 0x8C) = *(f32*)(arg3 + 0x2C);
    fn_1_28EDA8(arg0_);
    return arg0_;
}

extern "C" void* fn_1_28EC48(void* arg0_, void* arg1, void* arg2) {
    char* arg0 = (char*)arg0_;
    s32 id;
    fn_1_2325D4(arg0_);
    *(void**)arg0 = lbl_1_data_3663C;
    *(f32*)(arg0 + 0x20) = lbl_1_bss_66D2C;
    *(f32*)(arg0 + 0x24) = lbl_1_bss_66D2C;
    *(f32*)(arg0 + 0x28) = lbl_1_bss_66D2C;
    *(f32*)(arg0 + 0x30) = -lbl_1_bss_66D2C;
    *(f32*)(arg0 + 0x34) = -lbl_1_bss_66D2C;
    *(f32*)(arg0 + 0x38) = -lbl_1_bss_66D2C;
    *(void**)(arg0 + 0x18) = arg1;
    *(void**)(arg0 + 0x14) = arg2;
    *(f32*)(arg0 + 0x40) = lbl_1_bss_68C50[0];
    *(f32*)(arg0 + 0x44) = lbl_1_bss_68C50[1];
    *(f32*)(arg0 + 0x48) = lbl_1_bss_68C50[2];
    *(f32*)(arg0 + 0x4C) = lbl_1_bss_68C50[3];
    *(s32*)(arg0 + 0x54) = 0;
    id = lbl_1_bss_66B74;
    lbl_1_bss_66B74 = id + 1;
    *(s32*)(arg0 + 0x50) = id;
    *(u8*)(arg0 + 0x58) = 0;
    *(s32*)(arg0 + 0x5C) = 0;
    return arg0_;
}

extern "C" void fn_1_28ED14(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    s32 i;
    for (i = 0; i < 12; i++) {
        *(f32*)(arg0 + 0x60 + i * 4) = *(f32*)(arg1 + i * 4);
    }
    fn_1_28EDA8(arg0_);
    fn_1_292F50(*(void**)(arg0 + 0x18));
}

extern "C" void fn_1_28EDA8(void* arg0_) {
    char* arg0 = (char*)arg0_;
    f32 local[12];
    void* src = *(void**)(arg0 + 0x18);
    s32 i;
    *(void**)(arg0 + 0xE0) = (char*)src + 0xE0;
    fn_1_2F1884(local, arg0 + 0x60);
    for (i = 0; i < 12; i++) {
        *(f32*)(arg0 + 0xA0 + i * 4) = local[i];
    }
    *(f32*)(arg0 + 0x140) = lbl_1_rodata_1B008;
}

extern "C" void fn_1_28EE64(void* arg0_) {
    char* arg0 = (char*)arg0_;
    s32 token;
    f32 local90[12];
    f32 local10[12];
    f32 local50[12];
    s32 i;
    token = *(s32*)(*(char**)(arg0 + 0x18) + 0x294);
    if (*(s32*)(arg0 + 0x13C) == token) {
        return;
    }
    *(s32*)(arg0 + 0x13C) = token;
    fn_1_2F1F24(local90, *(void**)(arg0 + 0xE0), arg0 + 0x60);
    for (i = 0; i < 12; i++) {
        *(f32*)(arg0 + 0x150 + i * 4) = local90[i];
    }
    fn_1_2F1884(local10, *(void**)(arg0 + 0xE0));
    fn_1_2F1F24(local50, arg0 + 0xA0, local10);
    for (i = 0; i < 12; i++) {
        *(f32*)(arg0 + 0x190 + i * 4) = local50[i];
    }
}

extern "C" void fn_1_28EFA0(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    f32 local10[3];
    f32 local20[4];
    f32 local30[12];
    f32 uninit;
    f32 x = *(f32*)(arg0 + 0x84);
    f32 y = *(f32*)(arg0 + 0x88);
    f32 z = *(f32*)(arg0 + 0x8C);
    s32 i;
    local10[0] = x;
    local10[1] = y;
    local10[2] = z;
    local20[0] = x;
    local20[1] = y;
    local20[2] = z;
    local20[3] = uninit;
    *(f32*)(arg0 + 0x84) = x + *(f32*)arg1;
    *(f32*)(arg0 + 0x88) = y + *(f32*)(arg1 + 4);
    *(f32*)(arg0 + 0x8C) = z + *(f32*)(arg1 + 8);
    fn_1_2F1884(local30, arg0 + 0x60);
    for (i = 0; i < 12; i++) {
        *(f32*)(arg0 + 0xA0 + i * 4) = local30[i];
    }
    (void)local10;
    (void)local20;
    *(f32*)(arg0 + 0x40) = *(f32*)(arg0 + 0x40) + *(f32*)arg1;
    *(f32*)(arg0 + 0x44) = *(f32*)(arg0 + 0x44) + *(f32*)(arg1 + 4);
    *(f32*)(arg0 + 0x48) = *(f32*)(arg0 + 0x48) + *(f32*)(arg1 + 8);
    *(f32*)(arg0 + 0x4C) = uninit;
}

extern "C" void fn_1_28F0F0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0x18) = arg1;
    *(void**)(arg0 + 0xE0) = (char*)arg1 + 0xE0;
    fn_1_28EE64(arg0_);
}

extern "C" void fn_1_28F120(void* arg0_) {
    char* arg0 = (char*)arg0_;
    f32 local20[4];
    f32 uninit;
    f32 half;
    f32 dx, dy, dz;
    f32 local10[3];
    if (*(s32*)(arg0 + 0x14) == 0x10) {
        return;
    }
    fn_1_2F1DAC(local20, *(void**)(arg0 + 0xE0),
                (f32*)(arg0 + 0x40));
    dx = *(f32*)(arg0 + 0x30) - *(f32*)(arg0 + 0x20);
    dy = *(f32*)(arg0 + 0x34) - *(f32*)(arg0 + 0x24);
    dz = *(f32*)(arg0 + 0x38) - *(f32*)(arg0 + 0x28);
    half = lbl_1_rodata_1B00C;
    *(f32*)(arg0 + 0x20) = local20[0] - half * dx;
    *(f32*)(arg0 + 0x24) = local20[1] - half * dy;
    *(f32*)(arg0 + 0x28) = local20[2] - half * dz;
    *(f32*)(arg0 + 0x2C) = uninit;
    *(f32*)(arg0 + 0x30) = local20[0] + half * dx;
    *(f32*)(arg0 + 0x34) = local20[1] + half * dy;
    *(f32*)(arg0 + 0x38) = local20[2] + half * dz;
    *(f32*)(arg0 + 0x3C) = uninit;
    local10[0] = dx;
    local10[1] = dy;
    local10[2] = dz;
    (void)local10;
}
