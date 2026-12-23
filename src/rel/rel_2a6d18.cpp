// REL unit .text 0x2A6D18..0x2A6D88 (carved from auto/tu_2a6d18):
// fn_1_2A6D18 stamp chain (lbl_1_data_3CF0 then 37FC4) with
// bytes 0,0,1 at +8/+9/+0xA; fn_1_2A6D48 stores its three s8
// args (arg2,arg1,arg3) at +8/+9/+0xA.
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

extern "C" {
extern char lbl_1_data_37FC4;
extern char lbl_1_data_3CF0;


extern "C" {
void fn_1_2A6D18(void *arg0);
void fn_1_2A6D48(void *arg0, s8 arg1, s8 arg2, s8 arg3);

void fn_1_2A6D18(void *arg0) {
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_3CF0;
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37FC4;
    *(u8*)((char*)(arg0)  + 0x8) = 0;
    *(u8*)((char*)(arg0)  + 0x9) = 0;
    *(u8*)((char*)(arg0)  + 0xa) = 1;
}
void fn_1_2A6D48(void *arg0, s8 arg1, s8 arg2, s8 arg3) {
    *(u8 *)((char *)arg0 + 0x8) = (u8)arg2;
    *(u8 *)((char *)arg0 + 0x9) = (u8)arg1;
    *(u8 *)((char *)arg0 + 0xA) = (u8)arg3;
}

}
}
