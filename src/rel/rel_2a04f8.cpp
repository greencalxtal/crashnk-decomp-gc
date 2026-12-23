// REL unit .text 0x2A04F8..0x2A06B8 (carved from auto/tu_2a04f8):
// fn_1_2A04F8 picks the larger-axis cross product of the arg1 vec3
// and normalises it into arg0.
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;
#define NULL 0

extern float __float_nan;
static inline f32 fabsf(f32 x) { return __fabsf(x); }


extern "C" {
void fn_1_2A04F8(void *arg0, void *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6);

void fn_1_2A04F8(void *arg0, void *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 sp8;
    f32 temp_f1;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 var_f0;
    f32 var_f1;
    f32 var_f2;
    f32 var_f4;
    f32 var_f7;
    f64 temp_f4_3;
    f64 temp_f4_4;
    f64 temp_f4_5;
    s32 temp_r4;
    s32 var_r0;

    temp_f6 = *(f32*)((char*)(arg1)  + 0x0);
    if ((f32) fabsf(temp_f6) < 0.57f) {
        temp_f4 = *(f32*)((char*)(arg1)  + 0x8);
        temp_f7 = *(f32*)((char*)(arg1)  + 0x4);
        temp_f1 = 0.0f * temp_f6;
        var_f0 = (0.0f * temp_f4) - (temp_f7 * 0.0f);
        var_f1 = temp_f1 - (temp_f4 * 1.0f);
        var_f2 = (1.0f * temp_f7) - temp_f1;
    } else {
        temp_f7_2 = *(f32*)((char*)(arg1)  + 0x8);
        temp_f4_2 = *(f32*)((char*)(arg1)  + 0x4) * 0.0f;
        var_f1 = (0.0f * temp_f6) - (temp_f7_2 * 0.0f);
        var_f0 = (1.0f * temp_f7_2) - temp_f4_2;
        var_f2 = temp_f4_2 - (temp_f6 * 1.0f);
    }
    var_f4 = 0.0f;
    var_f7 = (var_f2 * var_f2) + ((var_f0 * var_f0) + (var_f1 * var_f1));
    if (var_f7 != 0.0f) {
        if (var_f7 > 0.0f) {
            temp_f4_3 = __frsqrte(var_f7);
            temp_f4_4 = 0.5 * temp_f4_3 * -(((f64) var_f7 * (temp_f4_3 * temp_f4_3)) - 3.0);
            temp_f4_5 = 0.5 * temp_f4_4 * -(((f64) var_f7 * (temp_f4_4 * temp_f4_4)) - 3.0);
            var_f7 = (f32) ((f64) var_f7 * (0.5 * temp_f4_5 * -(((f64) var_f7 * (temp_f4_5 * temp_f4_5)) - 3.0)));
        } else if (var_f7 < 0.0f) {
            var_f7 = __float_nan;
        } else {
            sp8 = var_f7;
            temp_r4 = *( s32* )&sp8 & 0x7F800000;
            switch (temp_r4) {                      /* irregular */
            case 0x7F800000:
                if (*( s32* )&sp8 & 0x7FFFFF) {
                    var_r0 = 1;
                } else {
                    var_r0 = 2;
                }
                break;
            case 0x0:
                if (*( s32* )&sp8 & 0x7FFFFF) {
                    var_r0 = 5;
                } else {
                    var_r0 = 3;
                }
                break;
            default:
                var_r0 = 4;
                break;
            }
            if (var_r0 == 1) {
                var_f7 = __float_nan;
            }
        }
        var_f4 = 1.0f / var_f7;
    }
    *(f32*)((char*)(arg0)  + 0x0) = (f32) (var_f0 * var_f4);
    *(f32*)((char*)(arg0)  + 0x4) = (f32) (var_f1 * var_f4);
    *(f32*)((char*)(arg0)  + 0x8) = (f32) (var_f2 * var_f4);
}

}
