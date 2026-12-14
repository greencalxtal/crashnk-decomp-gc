// REL unit .text 0x2A0384..0x2A04C8 (carved from auto/tu_2a0384):
// fn_1_2A0384 matrix-vector transform with arg2-origin subtract;
// fn_1_2A0400 matrix (arg1 at +0x20 rows) by vec3 arg2;
// fn_1_2A0464 matrix (arg1 at +0x8 rows) by vec3 arg2.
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
void fn_1_2A0384(void *arg0, void *arg1, void *arg2);
void fn_1_2A0400(void *arg0, void *arg1, void *arg2);
void fn_1_2A0464(void *arg0, void *arg1, void *arg2);

void fn_1_2A0384(void *arg0, void *arg1, void *arg2) {
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;

    temp_f8 = *(f32*)((char*)(arg2)  + 0x4) - *(f32*)((char*)(arg1)  + 0x34);
    temp_f9 = *(f32*)((char*)(arg2)  + 0x0) - *(f32*)((char*)(arg1)  + 0x30);
    temp_f7 = *(f32*)((char*)(arg2)  + 0x8) - *(f32*)((char*)(arg1)  + 0x38);
    *(f32*)((char*)(arg0)  + 0x0) = (f32) ((temp_f7 * *(f32*)((char*)(arg1)  + 0x8)) + ((temp_f9 * *(f32*)((char*)(arg1)  + 0x0)) + (temp_f8 * *(f32*)((char*)(arg1)  + 0x4))));
    *(f32*)((char*)(arg0)  + 0x4) = (f32) ((temp_f7 * *(f32*)((char*)(arg1)  + 0x18)) + ((temp_f9 * *(f32*)((char*)(arg1)  + 0x10)) + (temp_f8 * *(f32*)((char*)(arg1)  + 0x14))));
    *(f32*)((char*)(arg0)  + 0x8) = (f32) ((temp_f7 * *(f32*)((char*)(arg1)  + 0x28)) + ((temp_f9 * *(f32*)((char*)(arg1)  + 0x20)) + (temp_f8 * *(f32*)((char*)(arg1)  + 0x24))));
}
void fn_1_2A0400(void *arg0, void *arg1, void *arg2) {
    f32 temp_f3;
    f32 temp_f6;
    f32 temp_f7;

    temp_f3 = *(f32*)((char*)(arg2)  + 0x4);
    temp_f6 = *(f32*)((char*)(arg2)  + 0x0);
    temp_f7 = *(f32*)((char*)(arg2)  + 0x8);
    *(f32*)((char*)(arg0)  + 0x0) = (f32) ((*(f32*)((char*)(arg1)  + 0x20) * temp_f7) + ((*(f32*)((char*)(arg1)  + 0x0) * temp_f6) + (*(f32*)((char*)(arg1)  + 0x10) * temp_f3)));
    *(f32*)((char*)(arg0)  + 0x4) = (f32) ((*(f32*)((char*)(arg1)  + 0x24) * temp_f7) + ((*(f32*)((char*)(arg1)  + 0x4) * temp_f6) + (*(f32*)((char*)(arg1)  + 0x14) * temp_f3)));
    *(f32*)((char*)(arg0)  + 0x8) = (f32) ((*(f32*)((char*)(arg1)  + 0x28) * temp_f7) + ((*(f32*)((char*)(arg1)  + 0x8) * temp_f6) + (*(f32*)((char*)(arg1)  + 0x18) * temp_f3)));
}
void fn_1_2A0464(void *arg0, void *arg1, void *arg2) {
    f32 temp_f3;
    f32 temp_f6;
    f32 temp_f7;

    temp_f3 = *(f32*)((char*)(arg2)  + 0x4);
    temp_f6 = *(f32*)((char*)(arg2)  + 0x0);
    temp_f7 = *(f32*)((char*)(arg2)  + 0x8);
    *(f32*)((char*)(arg0)  + 0x0) = (f32) ((*(f32*)((char*)(arg1)  + 0x8) * temp_f7) + ((*(f32*)((char*)(arg1)  + 0x0) * temp_f6) + (*(f32*)((char*)(arg1)  + 0x4) * temp_f3)));
    *(f32*)((char*)(arg0)  + 0x4) = (f32) ((*(f32*)((char*)(arg1)  + 0x18) * temp_f7) + ((*(f32*)((char*)(arg1)  + 0x10) * temp_f6) + (*(f32*)((char*)(arg1)  + 0x14) * temp_f3)));
    *(f32*)((char*)(arg0)  + 0x8) = (f32) ((*(f32*)((char*)(arg1)  + 0x28) * temp_f7) + ((*(f32*)((char*)(arg1)  + 0x20) * temp_f6) + (*(f32*)((char*)(arg1)  + 0x24) * temp_f3)));
}

}
