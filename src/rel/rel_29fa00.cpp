// REL unit .text 0x29FA00..0x29FACC (carved from auto/tu_29fa00):
// fn_1_29FA00 copies three vec3s from arg1 to arg0 (+0x40/+0x20/+0x30
// groups); fn_1_29FA4C ctor (fn_1_29A8AC forward, stamp,
// fn_80007024 array at +0x20, fn_1_29FA00(arg0,arg2)).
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

extern f32 lbl_1_data_377EC;


extern "C" {
void fn_1_29FA00(void *arg0, void *arg1);
void *fn_1_29FA4C(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
void fn_1_25BF20(void* p);
void * fn_1_29A8AC(void *arg0, u32 arg1, void *arg2, void *arg3, void *arg4, s32 arg5);
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);

void fn_1_29FA00(void *arg0, void *arg1) {
    *(f32*)((char*)(arg0)  + 0x40) = (f32) *(f32*)((char*)(arg1)  + 0x4);
    *(f32*)((char*)(arg0)  + 0x44) = (f32) *(f32*)((char*)(arg1)  + 0x8);
    *(f32*)((char*)(arg0)  + 0x48) = (f32) *(f32*)((char*)(arg1)  + 0x0);
    *(f32*)((char*)(arg0)  + 0x20) = (f32) *(f32*)((char*)(arg1)  + 0x10);
    *(f32*)((char*)(arg0)  + 0x24) = (f32) *(f32*)((char*)(arg1)  + 0x14);
    *(f32*)((char*)(arg0)  + 0x28) = (f32) *(f32*)((char*)(arg1)  + 0x18);
    *(f32*)((char*)(arg0)  + 0x30) = (f32) *(f32*)((char*)(arg1)  + 0x20);
    *(f32*)((char*)(arg0)  + 0x34) = (f32) *(f32*)((char*)(arg1)  + 0x24);
    *(f32*)((char*)(arg0)  + 0x38) = (f32) *(f32*)((char*)(arg1)  + 0x28);
}
void *fn_1_29FA4C(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    fn_1_29A8AC(arg0, (u32)arg1, (void *)arg3, (void *)arg4, (void *)0x100, 0xE0);
    *(void **)((char *)arg0 + 0x0) = &lbl_1_data_377EC;
    fn_80007024((void* *)((char*)arg0 + 0x20), &fn_1_25BF20, 0, 0x10, 2);
    fn_1_29FA00(arg0, arg2);
    return arg0;
}

}
