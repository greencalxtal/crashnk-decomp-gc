// REL unit .text 0x294E8C..0x2950A0 (carved from auto/tu_294e8c):
// five this-adjustment thunks (arg0-0x14 tail calls to fn_1_294574,
// fn_1_2944D4, fn_1_2942C0, fn_1_29435C, fn_1_293E20);
// fn_1_294EB4 stamps the object, calls fn_1_28EB44(arg0,0x1000,arg1,
// farg1,arg2), stores farg0 at +0x1E0 and blends the +0x20 vec8 with
// the 2.0*farg0 vector through fn_1_294FF4; fn_1_294FF4 averages the
// two vec4 halves around their scaled sum (the +0xC/+0x1C lanes are
// the unset-f11 stores in retail, written as 0.0f here).
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned int u32;
typedef signed int s32;
typedef short s16;
typedef float f32;

extern char lbl_1_data_36BCC[];
extern char lbl_1_data_36C0C[];
extern float lbl_1_rodata_1B248;
extern float lbl_1_rodata_1B24C;

extern "C" {
void fn_1_294E8C(void *arg0, u32 **out);
void fn_1_294E94(void *arg0, void *arg1, s32 arg2, s32 arg3);
void fn_1_294E9C(void *arg0, u32 **out);
void fn_1_294EA4(void *arg0, s32 *arg1);
void *fn_1_294EAC(void *arg0, s16 arg1);
void *fn_1_294EB4(void *arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);
void fn_1_294FF4(f32 *arg0, f32 *arg1);
void fn_1_294574(void *self, u32 **out);
void fn_1_2944D4(void *arg0, void *arg1, s32 arg2, s32 arg3);
void fn_1_2942C0(void *self, u32 **out);
void fn_1_29435C(void *arg0, s32 *arg1);
void *fn_1_293E20(void *arg0, s16 arg1);
s32 fn_1_28EB44(void *created, void *field14, void *arg1, f32 f, void *arg0plus60);

void fn_1_294E8C(void *arg0, u32 **out) { fn_1_294574((char *)arg0 - 0x14, out); }
void fn_1_294E94(void *arg0, void *arg1, s32 arg2, s32 arg3) { fn_1_2944D4((char *)arg0 - 0x14, arg1, arg2, arg3); }
void fn_1_294E9C(void *arg0, u32 **out) { fn_1_2942C0((char *)arg0 - 0x14, out); }
void fn_1_294EA4(void *arg0, s32 *arg1) { fn_1_29435C((char *)arg0 - 0x14, arg1); }
void *fn_1_294EAC(void *arg0, s16 arg1) { return fn_1_293E20((char *)arg0 - 0x14, arg1); }

void *fn_1_294EB4(void *arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1) {
    fn_1_28EB44(arg0, (void *)0x1000, (void *)arg1, farg1, (void *)arg2);
    *(void **)((char *)arg0 + 0x0) = &lbl_1_data_36C0C;
    *(void **)((char *)arg0 + 0x0) = &lbl_1_data_36BCC;
    *(f32 *)((char *)arg0 + 0x1e0) = farg0;
    f32 tv = lbl_1_rodata_1B248 * farg0;
    f32 bufA[8];
    f32 bufB[3];
    for (s32 i = 0; i < 8; i++) {
        bufA[i] = *(f32 *)((char *)arg0 + 0x20 + i * 4);
    }
    bufB[0] = tv;
    bufB[1] = tv;
    bufB[2] = tv;
    fn_1_294FF4(bufA, bufB);
    for (s32 i = 0; i < 8; i++) {
        *(f32 *)((char *)arg0 + 0x20 + i * 4) = bufA[i];
    }
    *(u32 *)((char *)arg0 + 0x1d0) = 0;
    return arg0;
}

void fn_1_294FF4(f32 *arg0, f32 *arg1) {
    f32 c = lbl_1_rodata_1B24C;
    f32 s0 = arg0[4] + arg0[0];
    f32 s1 = arg0[5] + arg0[1];
    f32 s2 = arg0[6] + arg0[2];
    f32 d0 = c * arg1[0];
    f32 d1 = c * arg1[1];
    f32 d2 = c * arg1[2];
    f32 h0 = c * s0;
    f32 h1 = c * s1;
    f32 h2 = c * s2;
    arg0[0] = h0 - d0;
    arg0[1] = h1 - d1;
    arg0[2] = h2 - d2;
    arg0[3] = 0.0f;
    arg0[4] = h0 + d0;
    arg0[5] = h1 + d1;
    arg0[6] = h2 + d2;
    arg0[7] = 0.0f;
}
}
