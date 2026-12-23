// REL unit .text 0x293564..0x293D4C (carved from auto/tu_293564):
// fn_1_293564/fn_1_29364C build the local pose/volume from the
// +0x1E0 object slot calls, fn_1_28EE64 and fn_1_262018 (ambient
// 0.0f), then fn_1_293918/fn_1_2F1884/fn_1_2F1DAC into arg0 fields;
// fn_1_293918 copies a vec4 through slot 0x54 of arg1; fn_1_29395C
// fills a new object from arg0 (slot-0xC call, fn_1_293B30 defaults
// from lbl_1_bss_68BC0/68C00/68C50 tables and fn_1_2396A0 copy);
// fn_1_293C20 assigns the [arg1,arg2) 8-byte elements into arg0's
// buffer, throwing the "vector length error" length_error when the
// used count exceeds 0x1FFFFFFF.  EQUIVALENT, not matching
// (docs/EQUIVALENT.md).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;
#define NULL 0

extern s32 lbl_1_bss_68BC0;
extern float lbl_1_bss_68C00[];
extern f32 lbl_1_bss_68C50[];
extern char lbl_1_data_35558;
extern char lbl_1_data_35568;
extern char lbl_1_rodata_1B144[];
extern char lbl_1_rodata_1B158[];

extern "C" unsigned int strlen(const char* s);
extern "C" char* strcpy(char* dst, const char* src);
extern char lbl_1_data_35578;
extern char lbl_1_data_36900;

typedef void (*SlotFn_fn_1_293564_1)(void*, void*);
typedef void (*SlotFn_fn_1_29364C_1)(void*, void*);
typedef void (*SlotFn_fn_1_29364C_2)(void*, void*, void*, void*, s32, s32, s32, s32);

extern "C" {
void fn_1_293564(void *arg0, void *arg1);
void fn_1_29364C(void *arg0, f32 farg0);
void fn_1_293918(void *arg0, f32 *arg1);
void *fn_1_29395C(void *arg0, s32 arg1);
void *fn_1_293B30(void *arg0);
void fn_1_293C20(void *arg0, void *arg1, void *arg2);
void *fn_1_236CD0(s32 size, s32 align);
void *fn_1_236D64(u32 arg0, int align);
void fn_1_2396A0(void *dst, void *src, s32 size);
void *fn_1_2588C4(void *arg0_, s16 arg1);
void fn_1_258AA8(void *slot, s32 size);
void fn_1_262018(void *arg0_, void *arg1, f32 ambient);
s32 fn_1_28EB44(void *created, void *field14, void *arg1, f32 f, void *arg0plus60);
void fn_1_28EE64(void *self);
void fn_1_2F1884(f32 *out, void *src);
void fn_1_2F1DAC(f32 *out, void *transform, void *point);
void fn_1_2F1E90(void *a, f32 *b);
s32 fn_80006D70(s32 n);
void fn_800081C4(const char *exc, void *buf, void *fn);

void fn_1_293564(void *arg0, void *arg1) {
    f32 bufA[8];
    f32 bufB[8];
    void *obj = *(void **)((char *)arg1 + 0x1E0);
    ((SlotFn_fn_1_293564_1 *)(*(void **)obj))[3](bufA, obj);
    for (s32 i = 0; i < 8; i++) {
        bufB[i] = bufA[i];
    }
    fn_1_262018(bufB, (void *)((char *)arg1 + 0x60), bufA[6]);
    for (s32 i = 0; i < 8; i++) {
        *(f32 *)((char *)arg0 + i * 4) = bufB[i];
    }
}
void fn_1_29364C(void *arg0, f32 farg0) {
    f32 _spbuf32[65];
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    void **temp_r3;
    void **temp_r4;

    if ((s8) ((s32) ((*(u32*)((char*)(*(void**)((char*)(arg0) + 0x18)) + 0x18) << 0x18) & 0xC0000000) >> 0x1F) != 0) {
        temp_r4 = *(void ***)((char*)(arg0)  + 0x1e0);
        (((SlotFn_fn_1_29364C_1*)(*(void**)((char*)(*(void ***)((char*)(arg0) + 0x1e0)) + 0)))[3])(&*( f32 *)((char*)_spbuf32 + 128), *(void ***)((char*)(arg0) + 0x1e0));
        *( f32 *)((char*)_spbuf32 + 160) = *( f32 *)((char*)_spbuf32 + 128);
        *( f32 *)((char*)_spbuf32 + 164) = *(f32*)((char*)_spbuf32 + 132);
        *( f32 *)((char*)_spbuf32 + 168) = *(f32*)((char*)_spbuf32 + 136);
        *( f32 *)((char*)_spbuf32 + 172) = *(f32*)((char*)_spbuf32 + 140);
        *( f32 *)((char*)_spbuf32 + 176) = *(f32*)((char*)_spbuf32 + 144);
        *( f32 *)((char*)_spbuf32 + 180) = *(f32*)((char*)_spbuf32 + 148);
        *( f32 *)((char*)_spbuf32 + 184) = *(f32*)((char*)_spbuf32 + 152);
        *( f32 *)((char*)_spbuf32 + 188) = *(f32*)((char*)_spbuf32 + 156);
        fn_1_28EE64(arg0);
        fn_1_262018(&*( f32 *)((char*)_spbuf32 + 160), (void *)((char*)arg0 + 0x150), *(f32*)((char*)_spbuf32 + 152));
        temp_f6 = farg0 * 0.5f;
        temp_f5 = *( f32 *)((char*)_spbuf32 + 160) - temp_f6;
        temp_f4 = *( f32 *)((char*)_spbuf32 + 164) - temp_f6;
        temp_f3 = *( f32 *)((char*)_spbuf32 + 168) - temp_f6;
        temp_f2 = *( f32 *)((char*)_spbuf32 + 176) + temp_f6;
        *( f32 *)((char*)_spbuf32 + 160) = temp_f5;
        temp_f1 = *( f32 *)((char*)_spbuf32 + 180) + temp_f6;
        *( f32 *)((char*)_spbuf32 + 164) = temp_f4;
        *( f32 *)((char*)_spbuf32 + 168) = temp_f3;
        *( f32 *)((char*)_spbuf32 + 176) = temp_f2;
        *( f32 *)((char*)_spbuf32 + 180) = temp_f1;
        *( f32 *)((char*)_spbuf32 + 184) += temp_f6;
        fn_1_293918((void *)((char*)arg0 + 0x20), &*( f32 *)((char*)_spbuf32 + 160));
        temp_f5_2 = *( f32 *)((char*)_spbuf32 + 176) + *( f32 *)((char*)_spbuf32 + 160);
        temp_f4_2 = *( f32 *)((char*)_spbuf32 + 180) + *( f32 *)((char*)_spbuf32 + 164);
        *( f32 *)((char*)_spbuf32 + 16) = temp_f5_2;
        temp_f3_2 = *( f32 *)((char*)_spbuf32 + 184) + *( f32 *)((char*)_spbuf32 + 168);
        temp_f1_2 = 0.5f * temp_f4_2;
        *( f32 *)((char*)_spbuf32 + 48) = 0.5f * temp_f5_2;
        *( f32 *)((char*)_spbuf32 + 20) = temp_f4_2;
        *( f32 *)((char*)_spbuf32 + 52) = temp_f1_2;
        *( f32 *)((char*)_spbuf32 + 56) = 0.5f * temp_f3_2;
        *( f32 *)((char*)_spbuf32 + 24) = temp_f3_2;
        fn_1_2F1884(&*( f32 *)((char*)_spbuf32 + 192), (void *)(*(u32 *)((char *)arg0 + 0xe0)));
        fn_1_2F1DAC(&*( f32 *)((char*)_spbuf32 + 64), &*( f32 *)((char*)_spbuf32 + 192), &*( f32 *)((char*)_spbuf32 + 48));
        *(f32*)((char*)(arg0)  + 0x40) = *( f32 *)((char*)_spbuf32 + 64);
        *(f32*)((char*)(arg0)  + 0x44) = *(f32*)((char*)_spbuf32 + 68);
        *(f32*)((char*)(arg0)  + 0x48) = *(f32*)((char*)_spbuf32 + 72);
        *(f32*)((char*)(arg0)  + 0x4c) = *(f32*)((char*)_spbuf32 + 76);
        return;
    }
    *( f32 *)((char*)_spbuf32 + 80) = *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x0);
    *( f32 *)((char*)_spbuf32 + 84) = *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x4);
    *( f32 *)((char*)_spbuf32 + 88) = *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x8);
    *( f32 *)((char*)_spbuf32 + 92) = *(f32*)((char*)&(lbl_1_bss_68C50)  + 0xc);
    *( f32 *)((char*)_spbuf32 + 0) = 0.0f;
    temp_r3 = *(void ***)((char*)(arg0)  + 0x1e0);
    (((SlotFn_fn_1_29364C_2*)(*(void**)((char*)(*temp_r3) + 0)))[4])(temp_r3, &*( f32 *)((char*)_spbuf32 + 0), &*( f32 *)((char*)_spbuf32 + 80), &lbl_1_bss_68C50, *(f32*)((char*)&(lbl_1_bss_68C50)  + 0xc), *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x8), *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x4), *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x0));
    fn_1_2F1DAC(&*( f32 *)((char*)_spbuf32 + 32), (void *)((char*)arg0 + 0x60), &*( f32 *)((char*)_spbuf32 + 80));
    *(f32*)((char*)(arg0)  + 0x40) = *( f32 *)((char*)_spbuf32 + 32);
    *(f32*)((char*)(arg0)  + 0x44) = *(f32*)((char*)_spbuf32 + 36);
    *(f32*)((char*)(arg0)  + 0x48) = *(f32*)((char*)_spbuf32 + 40);
    *(f32*)((char*)(arg0)  + 0x4c) = *(f32*)((char*)_spbuf32 + 44);
    fn_1_28EE64(arg0);
    fn_1_2F1E90((void *)((char*)arg0 + 0x150), &*( f32 *)((char*)_spbuf32 + 80));
    temp_f5_3 = (farg0 * 0.5f) + *( f32 *)((char*)_spbuf32 + 0);
    temp_f4_3 = *( f32 *)((char*)_spbuf32 + 84) - temp_f5_3;
    *( f32 *)((char*)_spbuf32 + 0) = temp_f5_3;
    temp_f3_3 = *( f32 *)((char*)_spbuf32 + 88) - temp_f5_3;
    temp_f2_2 = *( f32 *)((char*)_spbuf32 + 80) + temp_f5_3;
    *( f32 *)((char*)_spbuf32 + 96) = *( f32 *)((char*)_spbuf32 + 80) - temp_f5_3;
    temp_f1_3 = *( f32 *)((char*)_spbuf32 + 84) + temp_f5_3;
    *( f32 *)((char*)_spbuf32 + 100) = temp_f4_3;
    *( f32 *)((char*)_spbuf32 + 104) = temp_f3_3;
    *( f32 *)((char*)_spbuf32 + 112) = temp_f2_2;
    *( f32 *)((char*)_spbuf32 + 116) = temp_f1_3;
    *( f32 *)((char*)_spbuf32 + 120) = *( f32 *)((char*)_spbuf32 + 88) + temp_f5_3;
    fn_1_293918((void *)((char*)arg0 + 0x20), &*( f32 *)((char*)_spbuf32 + 96));
}
void fn_1_293918(void *arg0, f32 *arg1) {
    *(f32*)((char*)(arg0)  + 0x0) = (f32) *(f32*)((char*)(arg1)  + 0x0);
    *(f32*)((char*)(arg0)  + 0x4) = (f32) *(f32*)((char*)(arg1)  + 0x4);
    *(f32*)((char*)(arg0)  + 0x8) = (f32) *(f32*)((char*)(arg1)  + 0x8);
    *(f32*)((char*)(arg0)  + 0xc) = (f32) *(f32*)((char*)(arg1)  + 0xc);
    *(f32*)((char*)(arg0)  + 0x10) = (f32) *(f32*)((char*)(arg1)  + 0x10);
    *(f32*)((char*)(arg0)  + 0x14) = (f32) *(f32*)((char*)(arg1)  + 0x14);
    *(f32*)((char*)(arg0)  + 0x18) = (f32) *(f32*)((char*)(arg1)  + 0x18);
    *(f32*)((char*)(arg0)  + 0x1c) = (f32) *(f32*)((char*)(arg1)  + 0x1c);
}
void * fn_1_29395C(void *arg0, s32 arg1) {
    f32 _spbuf32[57];
    s32 temp_r5;
    void *temp_r3;

    fn_1_293B30(&*( f32 *)((char*)_spbuf32 + 0));
    *( f32 *)((char*)_spbuf32 + 16) = *(f32*)((char*)(arg0)  + 0x120);
    *( f32 *)((char*)_spbuf32 + 20) = *(f32*)((char*)(arg0)  + 0x124);
    *( f32 *)((char*)_spbuf32 + 24) = *(f32*)((char*)(arg0)  + 0x128);
    *( f32 *)((char*)_spbuf32 + 28) = *(f32*)((char*)(arg0)  + 0x12c);
    *( s32 *)((char*)_spbuf32 + 32) = *(u32*)((char*)(arg0)  + 0xf0);
    *( s32 *)((char*)_spbuf32 + 36) = *(u32*)((char*)(arg0)  + 0xf4);
    *( s32 *)((char*)_spbuf32 + 40) = *(u32*)((char*)(arg0)  + 0xf8);
    *( s32 *)((char*)_spbuf32 + 44) = *(u32*)((char*)(arg0)  + 0xfc);
    *( s32 *)((char*)_spbuf32 + 48) = *(u32*)((char*)(arg0)  + 0x100);
    *( s32 *)((char*)_spbuf32 + 52) = *(u32*)((char*)(arg0)  + 0x104);
    *( s32 *)((char*)_spbuf32 + 56) = *(u32*)((char*)(arg0)  + 0x108);
    *( s32 *)((char*)_spbuf32 + 60) = *(u32*)((char*)(arg0)  + 0x10c);
    *( s32 *)((char*)_spbuf32 + 64) = *(u32*)((char*)(arg0)  + 0x110);
    *( s32 *)((char*)_spbuf32 + 68) = *(u32*)((char*)(arg0)  + 0x114);
    temp_r5 = *(u32*)((char*)(arg0)  + 0x118);
    *( s32 *)((char*)_spbuf32 + 72) = temp_r5;
    *( s32 *)((char*)_spbuf32 + 76) = *(u32*)((char*)(arg0)  + 0x11c);
    *( f32 *)((char*)_spbuf32 + 84) = *(f32*)((char*)(arg0)  + 0x130);
    *( f32 *)((char*)_spbuf32 + 80) = *(f32*)((char*)(arg0)  + 0x134);
    *( s32 *)((char*)_spbuf32 + 160) = *(u32*)((char*)(arg0)  + 0x1e0);
    temp_r3 = fn_1_236D64(0x1F0, 8);
    *(u32*)((char*)(temp_r3)  + 0x4) = 0x1F0;
    if (temp_r3 != NULL) {
        fn_1_28EB44(temp_r3, *(void **)((char *)arg0 + 0x14), (void *)arg1, *(f32 *)((char *)_spbuf32 + 80), (void *)((char *)arg0 + 0x60));
        *(void**)((char*)(temp_r3)  + 0x0) = &lbl_1_data_36900;
        *(u32*)((char*)(temp_r3)  + 0x1e0) = *( s32 *)((char*)_spbuf32 + 160);
        *(f32*)((char*)(temp_r3)  + 0x120) = *( f32 *)((char*)_spbuf32 + 16);
        *(f32*)((char*)(temp_r3)  + 0x124) = *( f32 *)((char*)_spbuf32 + 20);
        *(f32*)((char*)(temp_r3)  + 0x128) = *( f32 *)((char*)_spbuf32 + 24);
        *(f32*)((char*)(temp_r3)  + 0x12c) = *( f32 *)((char*)_spbuf32 + 28);
        *(u32*)((char*)(temp_r3)  + 0xf0) = *( s32 *)((char*)_spbuf32 + 32);
        *(u32*)((char*)(temp_r3)  + 0xf4) = *( s32 *)((char*)_spbuf32 + 36);
        *(u32*)((char*)(temp_r3)  + 0xf8) = *( s32 *)((char*)_spbuf32 + 40);
        *(u32*)((char*)(temp_r3)  + 0xfc) = *( s32 *)((char*)_spbuf32 + 44);
        *(u32*)((char*)(temp_r3)  + 0x100) = *( s32 *)((char*)_spbuf32 + 48);
        *(u32*)((char*)(temp_r3)  + 0x104) = *( s32 *)((char*)_spbuf32 + 52);
        *(u32*)((char*)(temp_r3)  + 0x108) = *( s32 *)((char*)_spbuf32 + 56);
        *(u32*)((char*)(temp_r3)  + 0x10c) = *( s32 *)((char*)_spbuf32 + 60);
        *(u32*)((char*)(temp_r3)  + 0x110) = *( s32 *)((char*)_spbuf32 + 64);
        *(u32*)((char*)(temp_r3)  + 0x114) = *( s32 *)((char*)_spbuf32 + 68);
        *(u32*)((char*)(temp_r3)  + 0x118) = *( s32 *)((char*)_spbuf32 + 72);
        *(u32*)((char*)(temp_r3)  + 0x11c) = *( s32 *)((char*)_spbuf32 + 76);
        *(f32*)((char*)(temp_r3)  + 0x130) = *( f32 *)((char*)_spbuf32 + 84);
    }
    *(u32*)((char*)(temp_r3)  + 0x1d0) = (s32) *(u32*)((char*)(arg0)  + 0x1d0);
    *(u8*)((char*)(temp_r3)  + 0x58) = (u8) *(u8*)((char*)(arg0)  + 0x58);
    *(u32*)((char*)(temp_r3)  + 0x54) = (s32) *(u32*)((char*)(arg0)  + 0x54);
    return temp_r3;
}
void *fn_1_293B30(void *arg0) {
    *(u32*)((char*)(arg0)  + 0x0) = 4;
    *(f32*)((char*)(arg0)  + 0x10) = (f32) *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x0);
    *(f32*)((char*)(arg0)  + 0x14) = (f32) *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x4);
    *(f32*)((char*)(arg0)  + 0x18) = (f32) *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x8);
    *(f32*)((char*)(arg0)  + 0x1c) = (f32) *(f32*)((char*)&(lbl_1_bss_68C50)  + 0xc);
    fn_1_2396A0((void*)((char*)arg0 + 0x20), &lbl_1_bss_68BC0, 0x30);
    *(f32*)((char*)(arg0)  + 0x50) = 1.0f;
    *(f32*)((char*)(arg0)  + 0x54) = 1.0f;
    *(f32*)((char*)(arg0)  + 0x60) = (f32) *(f32*)((char*)&(lbl_1_bss_68C00)  + 0x0);
    *(f32*)((char*)(arg0)  + 0x64) = (f32) *(f32*)((char*)&(lbl_1_bss_68C00)  + 0x4);
    *(f32*)((char*)(arg0)  + 0x68) = (f32) *(f32*)((char*)&(lbl_1_bss_68C00)  + 0x8);
    *(f32*)((char*)(arg0)  + 0x6c) = (f32) *(f32*)((char*)&(lbl_1_bss_68C00)  + 0xc);
    *(f32*)((char*)(arg0)  + 0x70) = (f32) *(f32*)((char*)&(lbl_1_bss_68C00)  + 0x10);
    *(f32*)((char*)(arg0)  + 0x74) = (f32) *(f32*)((char*)&(lbl_1_bss_68C00)  + 0x14);
    *(f32*)((char*)(arg0)  + 0x78) = (f32) *(f32*)((char*)&(lbl_1_bss_68C00)  + 0x18);
    *(f32*)((char*)(arg0)  + 0x7c) = (f32) *(f32*)((char*)&(lbl_1_bss_68C00)  + 0x1c);
    *(f32*)((char*)(arg0)  + 0x80) = (f32) *(f32*)((char*)&(lbl_1_bss_68C00)  + 0x20);
    *(f32*)((char*)(arg0)  + 0x84) = (f32) *(f32*)((char*)&(lbl_1_bss_68C00)  + 0x24);
    *(f32*)((char*)(arg0)  + 0x88) = (f32) *(f32*)((char*)&(lbl_1_bss_68C00)  + 0x28);
    *(f32*)((char*)(arg0)  + 0x8c) = (f32) *(f32*)((char*)&(lbl_1_bss_68C00)  + 0x2c);
    *(u32*)((char*)(arg0)  + 0xa0) = 0;
    return arg0;
}
void fn_1_293C20(void *arg0, void *arg1, void *arg2) {
    char base[0x30];
    s32 temp_r30 = (s32)((char *)arg2 - (char *)arg1) / 8;
    if ((u32)*(u32 *)((char *)arg0 + 0x4) > 0x1FFFFFFFU) {
        *(void **)(base + 8) = &lbl_1_data_35578;
        *(void **)(base + 8) = &lbl_1_data_35568;
        fn_1_258AA8(base + 12, fn_80006D70((s32)strlen(lbl_1_rodata_1B144) + 1));
        strcpy(*(char **)(base + 12), lbl_1_rodata_1B144);
        *(void **)(base + 8) = &lbl_1_data_35558;
        fn_800081C4(lbl_1_rodata_1B158, base + 8, (void *)&fn_1_2588C4);
    }
    if (temp_r30 != 0) {
        *(void **)((char *)arg0 + 0x8) = fn_1_236CD0(temp_r30 * 8, 0xE);
        *(u32 *)((char *)arg0 + 0x0) = (u32)temp_r30;
        char *src = (char *)arg1;
        char *dst = *(char **)((char *)arg0 + 0x8);
        while (src != (char *)arg2) {
            if (dst != NULL) {
                *(void **)(base + 0x28) = base;
                *(u32 *)(dst + 0x0) = *(u32 *)(src + 0x0);
                *(u32 *)(dst + 0x4) = *(u32 *)(src + 0x4);
            }
            dst += 8;
            src += 8;
            *(u32 *)((char *)arg0 + 0x4) += 1;
        }
    }
}

}
