// REL unit .text 0x29BC00..0x29BDD4 (carved from auto/tu_29bc00):
// fn_1_29BC00 field copy arg1->arg0 (words at +0x30/+0x70.., floats
// at +0x18..); fn_1_29BD34 ctor (fn_1_29A8AC forward, stamp,
// fn_80007024 arrays at +0x20/+0xA8, fn_1_29BC00(arg0,arg2)).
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

extern f32 lbl_1_data_374FC;


extern "C" {
void fn_1_29BC00(void *arg0, void *arg1);
void *fn_1_29BD34(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
void fn_1_25FD60(void* p);
void* fn_1_25FD64(void* arg0, s32 arg1);
void fn_1_25FDA8(void* p);
void * fn_1_29A8AC(void *arg0, u32 arg1, void *arg2, void *arg3, void *arg4, s32 arg5);
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);

void fn_1_29BC00(void *arg0, void *arg1) {
    *(f32*)((char*)(arg0)  + 0xa4) = (f32) *(f32*)((char*)(arg1)  + 0x84);
    *(f32*)((char*)(arg0)  + 0xa0) = (f32) *(f32*)((char*)(arg1)  + 0x80);
    *(u32*)((char*)(arg0)  + 0x20) = (s32) *(u32*)((char*)(arg1)  + 0x0);
    *(u32*)((char*)(arg0)  + 0x24) = (s32) *(u32*)((char*)(arg1)  + 0x4);
    *(u32*)((char*)(arg0)  + 0x28) = (s32) *(u32*)((char*)(arg1)  + 0x8);
    *(u32*)((char*)(arg0)  + 0x2c) = (s32) *(u32*)((char*)(arg1)  + 0xc);
    *(u32 *)((char *)arg0 + 0x30) = *(u32 *)((char *)arg1 + 0x10);
    *(u32 *)((char *)arg0 + 0x34) = *(u32 *)((char *)arg1 + 0x14);
    *(u32 *)((char *)arg0 + 0x38) = *(u32 *)((char *)arg1 + 0x18);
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
    *(u32 *)((char *)arg0 + 0x70) = *(u32 *)((char *)arg1 + 0x50);
    *(u32 *)((char *)arg0 + 0x74) = *(u32 *)((char *)arg1 + 0x54);
    *(u32 *)((char *)arg0 + 0x78) = *(u32 *)((char *)arg1 + 0x58);
    *(u32*)((char*)(arg0)  + 0x7c) = (s32) *(u32*)((char*)(arg1)  + 0x5c);
    *(u32 *)((char *)arg0 + 0x80) = *(u32 *)((char *)arg1 + 0x60);
    *(u32 *)((char *)arg0 + 0x84) = *(u32 *)((char *)arg1 + 0x64);
    *(u32 *)((char *)arg0 + 0x88) = *(u32 *)((char *)arg1 + 0x68);
    *(u32 *)((char *)arg0 + 0x8c) = *(u32 *)((char *)arg1 + 0x6c);
    *(f32*)((char*)(arg0)  + 0x90) = (f32) *(f32*)((char*)(arg1)  + 0x70);
    *(f32*)((char*)(arg0)  + 0x94) = (f32) *(f32*)((char*)(arg1)  + 0x74);
    *(f32*)((char*)(arg0)  + 0x98) = (f32) *(f32*)((char*)(arg1)  + 0x78);
    *(f32*)((char*)(arg0)  + 0xa8) = (f32) *(f32*)((char*)(arg1)  + 0x88);
    *(f32*)((char*)(arg0)  + 0xac) = (f32) *(f32*)((char*)(arg1)  + 0x8c);
    *(f32*)((char*)(arg0)  + 0xb0) = (f32) *(f32*)((char*)(arg1)  + 0x90);
    *(f32*)((char*)(arg0)  + 0xb4) = (f32) *(f32*)((char*)(arg1)  + 0x94);
    *(f32*)((char*)(arg0)  + 0xb8) = (f32) *(f32*)((char*)(arg1)  + 0x98);
    *(f32*)((char*)(arg0)  + 0xbc) = (f32) *(f32*)((char*)(arg1)  + 0x9c);
}
void *fn_1_29BD34(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    fn_1_29A8AC(arg0, (u32)arg1, (void *)arg3, (void *)arg4, (void *)0x100, 0x490);
    *(void **)((char *)arg0 + 0x0) = &lbl_1_data_374FC;
    fn_80007024((void* *)((char*)arg0 + 0x20), &fn_1_25FDA8, &fn_1_25FD64, 0x40, 2);
    fn_80007024((void* *)((char*)arg0 + 0xA8), &fn_1_25FD60, 0, 8, 3);
    fn_1_29BC00(arg0, arg2);
    return arg0;
}

}
