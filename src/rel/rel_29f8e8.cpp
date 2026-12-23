// REL unit .text 0x29F8E8..0x29F9B0 (carved from auto/tu_29f8e8):
// fn_1_29F8E8 builds the 3x3 rotation matrix from the arg1 quat
// (x,y,z,w at +0/+4/+8/+0xC) into arg0.
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;



extern "C" {
void fn_1_29F8E8(void *arg0, void *arg1);

void fn_1_29F8E8(void *arg0, void *arg1) {
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;

    temp_f5 = *(f32*)((char*)(arg1)  + 0x4);
    temp_f0 = *(f32*)((char*)(arg1)  + 0x8);
    temp_f2 = 2.0f * temp_f5;
    temp_f1 = *(f32*)((char*)(arg1)  + 0x0);
    temp_f8 = 2.0f * temp_f0;
    temp_f6 = *(f32*)((char*)(arg1)  + 0xc);
    temp_f7 = 2.0f * temp_f1;
    temp_f12 = temp_f2 * temp_f5;
    temp_f13 = temp_f8 * temp_f0;
    temp_f10 = temp_f2 * temp_f1;
    temp_f30 = temp_f8 * temp_f6;
    temp_f9 = temp_f7 * temp_f1;
    temp_f31 = temp_f2 * temp_f6;
    temp_f11 = temp_f8 * temp_f1;
    *(f32*)((char*)(arg0)  + 0x0) = (f32) (1.0f - (temp_f12 + temp_f13));
    *(f32*)((char*)(arg0)  + 0x4) = (f32) (temp_f10 + temp_f30);
    temp_f5_2 = temp_f8 * temp_f5;
    temp_f6_2 = temp_f7 * temp_f6;
    *(f32*)((char*)(arg0)  + 0x8) = (f32) (temp_f11 - temp_f31);
    *(f32*)((char*)(arg0)  + 0x10) = (f32) (temp_f10 - temp_f30);
    *(f32*)((char*)(arg0)  + 0x14) = (f32) (1.0f - (temp_f9 + temp_f13));
    *(f32*)((char*)(arg0)  + 0x18) = (f32) (temp_f5_2 + temp_f6_2);
    *(f32*)((char*)(arg0)  + 0x20) = (f32) (temp_f11 + temp_f31);
    *(f32*)((char*)(arg0)  + 0x24) = (f32) (temp_f5_2 - temp_f6_2);
    *(f32*)((char*)(arg0)  + 0x28) = (f32) (1.0f - (temp_f9 + temp_f12));
}

}
