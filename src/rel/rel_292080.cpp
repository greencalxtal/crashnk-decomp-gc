// REL unit .text 0x292080..0x2921D8 (carved from auto/tu_292080):
// fn_1_292080 walks the pointer array at arg0+0x290 (count at +0x28C)
// calling fn_1_23A1C8(arg1, arg1+8 field + arg1+4 field*4, 1, item);
// fn_1_2920FC copies the float quad at lbl_1_bss_68C50 twice into
// arg0+0x60..0x7C, stores the lbl_1_rodata_1B060 float at +0x80..0x98
// (skipping +0x8C/+0x9C) and calls fn_1_287D60(arg0, arg1) with arg1
// passed through untouched; fn_1_292180 calls fn_1_290C98(arg0, that
// float); fn_1_2921A8 stores its byte argument at +0x58 of every
// array element.  EQUIVALENT, not matching (docs/EQUIVALENT.md).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern f32 lbl_1_bss_68C50[];
extern f32 lbl_1_rodata_1B060;


extern "C" {
void fn_1_292080(void *arg0, void *arg1);
void fn_1_2920FC(void *arg0, s32 arg1);
void fn_1_292180(void*arg0);
void fn_1_2921A8(void *arg0, s8 arg1);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
s32 fn_1_287D60(void* arg0, s32 arg1);
void fn_1_290C98(void* obj, f32 val);

void fn_1_292080(void *arg0, void *arg1) {
    void *list = arg1;
    char *p = *(char **)((char *)arg0 + 0x290);
    char *end = p + *(s32 *)((char *)arg0 + 0x28c) * 4;
    for (; p != end; p += 4) {
        fn_1_23A1C8(list, *(char **)((char *)list + 0x8) + *(u32 *)((char *)list + 0x4) * 4, 1, p);
    }
}
void fn_1_2920FC(void *arg0, s32 arg1) {
    *(f32*)((char*)(arg0)  + 0x60) = lbl_1_bss_68C50[0];
    *(f32*)((char*)(arg0)  + 0x64) = lbl_1_bss_68C50[1];
    *(f32*)((char*)(arg0)  + 0x68) = lbl_1_bss_68C50[2];
    *(f32*)((char*)(arg0)  + 0x6c) = lbl_1_bss_68C50[3];
    *(f32*)((char*)(arg0)  + 0x70) = lbl_1_bss_68C50[0];
    *(f32*)((char*)(arg0)  + 0x74) = lbl_1_bss_68C50[1];
    *(f32*)((char*)(arg0)  + 0x78) = lbl_1_bss_68C50[2];
    *(f32*)((char*)(arg0)  + 0x7c) = lbl_1_bss_68C50[3];
    *(f32*)((char*)(arg0)  + 0x88) = lbl_1_rodata_1B060;
    *(f32*)((char*)(arg0)  + 0x84) = lbl_1_rodata_1B060;
    *(f32*)((char*)(arg0)  + 0x80) = lbl_1_rodata_1B060;
    *(f32*)((char*)(arg0)  + 0x98) = lbl_1_rodata_1B060;
    *(f32*)((char*)(arg0)  + 0x94) = lbl_1_rodata_1B060;
    *(f32*)((char*)(arg0)  + 0x90) = lbl_1_rodata_1B060;
    fn_1_287D60(arg0, arg1);
}
void fn_1_292180(void*arg0) {
    fn_1_290C98(arg0, lbl_1_rodata_1B060);
}
void fn_1_2921A8(void *arg0, s8 arg1) {
    for (s32 i = 0; i < *(s32 *)((char *)arg0 + 0x28c); i++) {
        void *item = (*(void ***)((char *)arg0 + 0x290))[i];
        *(u8 *)((char *)item + 0x58) = arg1;
    }
}

}
