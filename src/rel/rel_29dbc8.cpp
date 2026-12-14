// REL unit .text 0x29DBC8..0x29DE5C (carved from auto/tu_29dbc8):
// fn_1_29DBC8 forwards to fn_1_29DBEC(arg0,arg1,0); fn_1_29DBEC
// copies the +0x20..0xF8 fields, scales the +0x90 pair by
// fn_1_2A0D6C(arg2) (or 1), wraps angles over 2pi, rotates via
// fn_1_29D08C when the averaged angle is large and writes
// cos/sin-derived fields at +0xC0..0xE0; fn_1_29DE5C ctor.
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

extern f32 lbl_1_data_37674;
extern f32 lbl_1_rodata_1B7E8;
extern f32 lbl_1_rodata_1B7F0;


extern "C" double cos(double x);
extern "C" double sin(double x);
static inline f32 fabsf(f32 x) { return __fabsf(x); }

extern "C" {
void fn_1_29DBC8(void *arg0, void *arg1);
void fn_1_29DBEC(void *arg0, void *arg1, u32 arg2);
void *fn_1_29DE5C(void *arg0, u32 arg1, void *arg2, s32 arg3, s32 arg4);
void* fn_1_25FD64(void* arg0, s32 arg1);
void fn_1_25FDA8(void* p);
void * fn_1_29A8AC(void *arg0, u32 arg1, void *arg2, void *arg3, void *arg4, s32 arg5);
void fn_1_29D08C(void *arg0, s32 arg1, f32 farg0);
void fn_1_29D234(void *arg0);
f32 fn_1_2A0D6C(u32);
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);

void fn_1_29DBC8(void *arg0, void *arg1) {
    fn_1_29DBEC(arg0, arg1, 0);
}
void fn_1_29DBEC(void *arg0, void *arg1, u32 arg2) {
    void *var_r5;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f1;
    s32 var_ctr;
    void *var_r4;

    *(u32*)((char*)(arg0)  + 0x20) = (s32) *(void**)((char*)(arg1)  + 0x0);
    *(u32*)((char*)(arg0)  + 0x24) = (s32) *(u32*)((char*)(arg1)  + 0x4);
    *(u32*)((char*)(arg0)  + 0x28) = (s32) *(u32*)((char*)(arg1)  + 0x8);
    *(u32*)((char*)(arg0)  + 0x2c) = (s32) *(u32*)((char*)(arg1)  + 0xc);
    *(u32 *)((char *)arg0 + 0x30) = *(u32 *)((char *)arg1  + 0x10);
    *(u32 *)((char *)arg0 + 0x34) = *(u32 *)((char *)arg1  + 0x14);
    *(u32 *)((char *)arg0 + 0x38) = *(u32 *)((char *)arg1  + 0x18);
    *(u32*)((char*)(arg0)  + 0x3c) = (s32) *(u32*)((char*)(arg1)  + 0x1c);
    *(u32*)((char*)(arg0)  + 0x40) = (s32) *(u32*)((char*)(arg1)  + 0x20);
    *(u32*)((char*)(arg0)  + 0x44) = (s32) *(u32*)((char*)(arg1)  + 0x24);
    *(u32*)((char*)(arg0)  + 0x48) = (s32) *(u32*)((char*)(arg1)  + 0x28);
    *(u32*)((char*)(arg0)  + 0x4c) = (s32) *(u32*)((char*)(arg1)  + 0x2c);
    *(f32*)((char*)(arg0)  + 0x50) = (f32) *(f32*)((char*)(arg1)  + 0x30);
    *(f32*)((char*)(arg0)  + 0x54) = (f32) *(f32*)((char*)(arg1)  + 0x34);
    *(f32*)((char*)(arg0)  + 0x58) = (f32) *(f32*)((char*)(arg1)  + 0x38);
    *(u32*)((char*)(arg0)  + 0x60) = (s32) *(u32*)((char*)(arg1)  + 0x40);
    *(u32*)((char*)(arg0)  + 0x64) = (s32) *(u32*)((char*)(arg1)  + 0x44);
    *(u32*)((char*)(arg0)  + 0x68) = (s32) *(u32*)((char*)(arg1)  + 0x48);
    *(u32*)((char*)(arg0)  + 0x6c) = (s32) *(u32*)((char*)(arg1)  + 0x4c);
    *(u32 *)((char *)arg0 + 0x70) = *(u32 *)((char *)arg1  + 0x50);
    *(u32 *)((char *)arg0 + 0x74) = *(u32 *)((char *)arg1  + 0x54);
    *(u32 *)((char *)arg0 + 0x78) = *(u32 *)((char *)arg1  + 0x58);
    *(u32*)((char*)(arg0)  + 0x7c) = (s32) *(u32*)((char*)(arg1)  + 0x5c);
    *(u32 *)((char *)arg0 + 0x80) = *(u32 *)((char *)arg1  + 0x60);
    *(u32 *)((char *)arg0 + 0x84) = *(u32 *)((char *)arg1  + 0x64);
    *(u32 *)((char *)arg0 + 0x88) = *(u32 *)((char *)arg1  + 0x68);
    *(u32 *)((char *)arg0 + 0x8c) = *(u32 *)((char *)arg1  + 0x6c);
    *(f32*)((char*)(arg0)  + 0x90) = (f32) *(f32*)((char*)(arg1)  + 0x70);
    *(f32*)((char*)(arg0)  + 0x94) = (f32) *(f32*)((char*)(arg1)  + 0x74);
    *(f32*)((char*)(arg0)  + 0x98) = (f32) *(f32*)((char*)(arg1)  + 0x78);
    *(f32*)((char*)(arg0)  + 0xfc) = (f32) *(f32*)((char*)(arg1)  + 0xcc);
    *(f32*)((char*)(arg0)  + 0xf8) = (f32) *(f32*)((char*)(arg1)  + 0xc8);
    if (arg2 != 0U) {
        var_f1 = fn_1_2A0D6C(arg2);
    } else {
        var_f1 = 1.0f;
    }
    var_r4 = arg1;
    var_r5 = arg0;
    var_ctr = 3;
    do {
        *(u8 *)((char *)var_r5 + 0xa0) = *(u8 *)((char *)var_r4 + 0x80);
        *(u8*)((char*)(var_r5)  + 0xa1) = (u8) *(u8*)((char*)(var_r4)  + 0x81);
        *(f32*)((char*)(var_r5)  + 0xa4) = (f32) *(f32*)((char*)(var_r4)  + 0x84);
        *(f32*)((char*)(var_r5)  + 0xa8) = (f32) *(f32*)((char*)(var_r4)  + 0x88);
        *(f32*)((char*)(var_r5)  + 0xac) = (f32) *(f32*)((char*)(var_r4)  + 0x8c);
        *(f32*)((char*)(var_r5)  + 0xb0) = (f32) (*(f32*)((char*)(var_r4)  + 0x90) * var_f1);
        *(f32*)((char*)(var_r5)  + 0xb4) = (f32) (*(f32*)((char*)(var_r4)  + 0x94) * var_f1);
        if ((*(f32*)((char*)(var_r5)  + 0xa8) - *(f32*)((char*)(var_r5)  + 0xa4)) > 6.2831855f) {
            *(void**)((char*)(var_r5)  + 0xa0) = 0U;
        }
        var_r4 = (void *)((char*)(void *)((char*)var_r4 + 0x18));
        var_r5 = (void* *)((char*)(void* *)((char*)var_r5 + 0x1C));
        var_ctr -= 1;
    } while (var_ctr != 0);
    temp_f4 = *(f32*)((char*)(arg1)  + 0xa0);
    temp_f3 = *(f32*)((char*)(arg1)  + 0x9c);
    if (fabsf(0.5f * (temp_f4 + temp_f3)) > 0.001f) {
        fn_1_29D08C((void *)((char *)arg0 + 0x20), 2, 0.5f * (temp_f4 + temp_f3));
    }
    temp_f2 = (f32)cos((double)(lbl_1_rodata_1B7E8 * (temp_f4 - temp_f3)));
    *(f32*)((char*)(arg0)  + 0xc0) = temp_f2;
    *(f32 *)((char *)arg0 + 0xc4) = lbl_1_rodata_1B7F0;
    *(f32 *)((char *)arg0 + 0xdc) = -(f32)sin((double)*(f32 *)((char *)arg1 + 0xb8));
    *(f32 *)((char *)arg0 + 0xe0) = -(f32)sin((double)*(f32 *)((char *)arg1 + 0xb4));
}
void *fn_1_29DE5C(void *arg0, u32 arg1, void *arg2, s32 arg3, s32 arg4) {
    fn_1_29A8AC(arg0, arg1, (void *)arg3, (void *)arg4, (void *)0x100, 0x4C0);
    *(void **)((char *)arg0 + 0x0) = &lbl_1_data_37674;
    fn_80007024((void* *)((char*)arg0 + 0x20), &fn_1_25FDA8, &fn_1_25FD64, 0x40, 2);
    fn_80007024((void *)((char *)arg0 + 0xA0), &fn_1_29D234, 0, 0x1C, 3);
    fn_1_29DBEC(arg0, arg2, arg1);
    return arg0;
}

}
