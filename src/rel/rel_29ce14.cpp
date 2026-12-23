// REL unit .text 0x29CE14..0x29D204 (carved from auto/tu_29ce14):
// fn_1_29CE14 zero matrix; fn_1_29CE44 3x3 matrix multiply;
// fn_1_29CF68 matrix-3x3 by vec3 multiply; fn_1_29D08C builds the
// rotation matrix for (arg1 mod 3 axis, cos/sin of farg0) via
// fn_1_29CE44 and copies it to arg0.  EQUIVALENT, not matching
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



extern "C" double cos(double x);
extern "C" double sin(double x);

extern "C" {
void fn_1_29CE14(void*arg0);
void fn_1_29CE44(f32 *arg0, void *arg1, void*arg2);
void fn_1_29CF68(void *arg0, void *arg1, void *arg2);
void fn_1_29D08C(void *arg0, s32 arg1, f32 farg0);

void fn_1_29CE14(void*arg0) {
    *(f32*)((char*)(arg0)  + 0x8) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x4) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x0) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x18) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x14) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x10) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x28) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x24) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x20) = 0.0f;
}
void fn_1_29CE44(f32 *arg0, void *arg1, void*arg2) {
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f13_3;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;

    temp_f2 = *(f32*)((char*)(arg1)  + 0x10);
    temp_f13 = *(f32*)((char*)(arg2)  + 0x4);
    temp_f10 = *(f32*)((char*)(arg1)  + 0x14);
    temp_f3 = *(f32*)((char*)(arg1)  + 0x0);
    temp_f31 = *(f32*)((char*)(arg2)  + 0x0);
    temp_f6 = *(f32*)((char*)(arg1)  + 0x18);
    temp_f11 = *(f32*)((char*)(arg1)  + 0x4);
    temp_f7 = *(f32*)((char*)(arg1)  + 0x8);
    temp_f13_2 = *(f32*)((char*)(arg2)  + 0x14);
    temp_f4 = *(f32*)((char*)(arg1)  + 0x20);
    temp_f30 = *(f32*)((char*)(arg2)  + 0x8);
    temp_f12 = *(f32*)((char*)(arg1)  + 0x24);
    temp_f8 = *(f32*)((char*)(arg1)  + 0x28);
    temp_f31_2 = *(f32*)((char*)(arg2)  + 0x10);
    *(f32*)((char*)(arg0)  + 0x0) = (temp_f4 * temp_f30) + ((temp_f3 * temp_f31) + (temp_f2 * temp_f13));
    temp_f30_2 = *(f32*)((char*)(arg2)  + 0x18);
    temp_f13_3 = *(f32*)((char*)(arg2)  + 0x24);
    *(f32*)((char*)(arg0)  + 0x4) = (f32) ((temp_f12 * temp_f30) + ((temp_f11 * temp_f31) + (temp_f10 * temp_f13)));
    *(f32*)((char*)(arg0)  + 0x8) = (f32) ((temp_f8 * temp_f30) + ((temp_f7 * temp_f31) + (temp_f6 * temp_f13)));
    temp_f31_3 = *(f32*)((char*)(arg2)  + 0x20);
    *(f32*)((char*)(arg0)  + 0x10) = (f32) ((temp_f4 * temp_f30_2) + ((temp_f3 * temp_f31_2) + (temp_f2 * temp_f13_2)));
    temp_f30_3 = *(f32*)((char*)(arg2)  + 0x28);
    *(f32*)((char*)(arg0)  + 0x14) = (f32) ((temp_f12 * temp_f30_2) + ((temp_f11 * temp_f31_2) + (temp_f10 * temp_f13_2)));
    *(f32*)((char*)(arg0)  + 0x18) = (f32) ((temp_f8 * temp_f30_2) + ((temp_f7 * temp_f31_2) + (temp_f6 * temp_f13_2)));
    *(f32*)((char*)(arg0)  + 0x20) = (f32) ((temp_f4 * temp_f30_3) + ((temp_f3 * temp_f31_3) + (temp_f2 * temp_f13_3)));
    *(f32*)((char*)(arg0)  + 0x24) = (f32) ((temp_f12 * temp_f30_3) + ((temp_f11 * temp_f31_3) + (temp_f10 * temp_f13_3)));
    *(f32*)((char*)(arg0)  + 0x28) = (f32) ((temp_f8 * temp_f30_3) + ((temp_f7 * temp_f31_3) + (temp_f6 * temp_f13_3)));
}
void fn_1_29CF68(void *arg0, void *arg1, void *arg2) {
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f13_3;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;

    temp_f2 = *(f32*)((char*)(arg1)  + 0x4);
    temp_f13 = *(f32*)((char*)(arg2)  + 0x4);
    temp_f10 = *(f32*)((char*)(arg1)  + 0x14);
    temp_f3 = *(f32*)((char*)(arg1)  + 0x0);
    temp_f31 = *(f32*)((char*)(arg2)  + 0x0);
    temp_f6 = *(f32*)((char*)(arg1)  + 0x24);
    temp_f11 = *(f32*)((char*)(arg1)  + 0x10);
    temp_f7 = *(f32*)((char*)(arg1)  + 0x20);
    temp_f13_2 = *(f32*)((char*)(arg2)  + 0x14);
    temp_f4 = *(f32*)((char*)(arg1)  + 0x8);
    temp_f30 = *(f32*)((char*)(arg2)  + 0x8);
    temp_f12 = *(f32*)((char*)(arg1)  + 0x18);
    temp_f8 = *(f32*)((char*)(arg1)  + 0x28);
    temp_f31_2 = *(f32*)((char*)(arg2)  + 0x10);
    *(f32*)((char*)(arg0)  + 0x0) = (f32) ((temp_f4 * temp_f30) + ((temp_f3 * temp_f31) + (temp_f2 * temp_f13)));
    temp_f30_2 = *(f32*)((char*)(arg2)  + 0x18);
    temp_f13_3 = *(f32*)((char*)(arg2)  + 0x24);
    *(f32*)((char*)(arg0)  + 0x4) = (f32) ((temp_f12 * temp_f30) + ((temp_f11 * temp_f31) + (temp_f10 * temp_f13)));
    *(f32*)((char*)(arg0)  + 0x8) = (f32) ((temp_f8 * temp_f30) + ((temp_f7 * temp_f31) + (temp_f6 * temp_f13)));
    temp_f31_3 = *(f32*)((char*)(arg2)  + 0x20);
    *(f32*)((char*)(arg0)  + 0x10) = (f32) ((temp_f4 * temp_f30_2) + ((temp_f3 * temp_f31_2) + (temp_f2 * temp_f13_2)));
    temp_f30_3 = *(f32*)((char*)(arg2)  + 0x28);
    *(f32*)((char*)(arg0)  + 0x14) = (f32) ((temp_f12 * temp_f30_2) + ((temp_f11 * temp_f31_2) + (temp_f10 * temp_f13_2)));
    *(f32*)((char*)(arg0)  + 0x18) = (f32) ((temp_f8 * temp_f30_2) + ((temp_f7 * temp_f31_2) + (temp_f6 * temp_f13_2)));
    *(f32*)((char*)(arg0)  + 0x20) = (f32) ((temp_f4 * temp_f30_3) + ((temp_f3 * temp_f31_3) + (temp_f2 * temp_f13_3)));
    *(f32*)((char*)(arg0)  + 0x24) = (f32) ((temp_f12 * temp_f30_3) + ((temp_f11 * temp_f31_3) + (temp_f10 * temp_f13_3)));
    *(f32*)((char*)(arg0)  + 0x28) = (f32) ((temp_f8 * temp_f30_3) + ((temp_f7 * temp_f31_3) + (temp_f6 * temp_f13_3)));
}
void fn_1_29D08C(void *arg0, s32 arg1, f32 farg0) {
    f32 _spbuf32[29];
    f32 temp_f1;
    f32 temp_f31;
    s32 temp_r0;
    s32 temp_r7;
    s32 var_r29;
    s32 var_r30;
    void *temp_r5;
    void *temp_r6;

    fn_1_29CE14(&*( f32 *)((char*)_spbuf32 + 48));
    var_r30 = arg1 + 1;
    if (var_r30 == 3) {
        var_r30 = 0;
    }
    var_r29 = var_r30 + 1;
    if (var_r29 == 3) {
        var_r29 = 0;
    }
    temp_f31 = (f32) cos(farg0);
    temp_r5 = &*( f32 *)((char*)_spbuf32 + 48) + (var_r30 * 0x10);
    temp_r7 = var_r30 * 4;
    temp_f1 = (f32) sin(farg0);
    *(f32 *)((char *)temp_r5 + temp_r7) = temp_f31;
    temp_r6 = &*( f32 *)((char*)_spbuf32 + 48) + (var_r29 * 0x10);
    temp_r0 = var_r29 * 4;
    *(f32 *)((char *)temp_r6 + temp_r0) = temp_f31;
    *(f32 *)((char *)temp_r5 + temp_r0) = temp_f1;
    *(f32 *)((char *)temp_r6 + temp_r7) = -temp_f1;
    *(&*( f32 *)((char*)_spbuf32 + 48) + (arg1 * 0x14)) = 1.0f;
    fn_1_29CE44(&*( f32 *)((char*)_spbuf32 + 0), arg0, &*( f32 *)((char*)_spbuf32 + 48));
    *(f32*)((char*)(arg0)  + 0x0) = *( f32 *)((char*)_spbuf32 + 0);
    *(u32*)((char*)(arg0)  + 0x4) = *(u32 *)((char *)_spbuf32 + 4);
    *(u32*)((char*)(arg0)  + 0x8) = *(u32 *)((char *)_spbuf32 + 8);
    *(u32*)((char*)(arg0)  + 0xc) = *(u32 *)((char *)_spbuf32 + 12);
    *(u32*)((char*)(arg0)  + 0x10) = *(u32 *)((char *)_spbuf32 + 16);
    *(u32*)((char*)(arg0)  + 0x14) = *(u32 *)((char *)_spbuf32 + 20);
    *(u32*)((char*)(arg0)  + 0x18) = *(u32 *)((char *)_spbuf32 + 24);
    *(u32*)((char*)(arg0)  + 0x1c) = *(u32 *)((char *)_spbuf32 + 28);
    *(u32*)((char*)(arg0)  + 0x20) = *(u32 *)((char *)_spbuf32 + 32);
    *(u32*)((char*)(arg0)  + 0x24) = *(u32 *)((char *)_spbuf32 + 36);
    *(u32*)((char*)(arg0)  + 0x28) = *(u32 *)((char *)_spbuf32 + 40);
    *(u32*)((char*)(arg0)  + 0x2c) = *(u32 *)((char *)_spbuf32 + 44);
}

}
