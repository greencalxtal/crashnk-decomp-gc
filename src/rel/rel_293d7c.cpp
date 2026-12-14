// REL unit .text 0x293D7C..0x293F00 (carved from auto/tu_293d7c):
// ctor fn_1_293D7C (fn_1_287EC4(arg0,1), vtable stamps at +0/+0x14,
// zeroed +0x80..0xA5 fields with the lbl_1_rodata_1B190 float at
// +0x88, fn_1_293F64(arg0,0), fn_1_288E64 inits at +0x8C/+0x98) and
// deleting dtor fn_1_293E20 (slot-2 on the +0x80 object when set,
// fn_1_2894F0 cleanups at +0x98/+0x8C, fn_1_2881F8, and with a
// positive flag fn_1_236F64(arg0, *(arg0+4), 8)).
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

#define NULL 0
typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_36AA0[];
extern float lbl_1_rodata_1B190;

typedef s32 (*Slot2Fn)(void *self, s32 one);

extern "C" {
void *fn_1_293D7C(void *arg0);
void *fn_1_293E20(void *arg0, s16 arg1);
s32 fn_1_287EC4(void *arg0, s32 arg1);
void fn_1_293F64(void *a, void *b);
s32 fn_1_288E64(void *arg0, s32 arg1);
s32 fn_1_2894F0(void *arg0, s32 arg1);
s32 fn_1_2881F8(void *arg0, s32 arg1);
void fn_1_236F64(void *ptr, s32 size, s32 align);

void *fn_1_293D7C(void *arg0) {
    fn_1_287EC4(arg0, 1);
    *(void **)((char *)arg0 + 0x0) = &lbl_1_data_36AA0;
    *(void **)((char *)arg0 + 0x14) = (char *)&lbl_1_data_36AA0 + 0x1C;
    *(u32 *)((char *)arg0 + 0x80) = 0;
    *(f32 *)((char *)arg0 + 0x88) = lbl_1_rodata_1B190;
    *(u32 *)((char *)arg0 + 0x8c) = 0;
    *(u32 *)((char *)arg0 + 0x90) = 0;
    *(u32 *)((char *)arg0 + 0x94) = 0;
    *(u32 *)((char *)arg0 + 0x98) = 0;
    *(u32 *)((char *)arg0 + 0x9c) = 0;
    *(u32 *)((char *)arg0 + 0xa0) = 0;
    *(u8 *)((char *)arg0 + 0xa4) = 0;
    *(u8 *)((char *)arg0 + 0xa5) = 0;
    fn_1_293F64(arg0, 0);
    fn_1_288E64((void *)((char *)arg0 + 0x8C), 2);
    fn_1_288E64((void *)((char *)arg0 + 0x98), 2);
    return arg0;
}

void *fn_1_293E20(void *arg0, s16 arg1) {
    if (arg0 != NULL) {
        *(void **)((char *)arg0 + 0x0) = &lbl_1_data_36AA0;
        *(void **)((char *)arg0 + 0x14) = (char *)&lbl_1_data_36AA0 + 0x1C;
        void *obj = *(void **)((char *)arg0 + 0x80);
        if (obj != NULL) {
            ((Slot2Fn *)(*(void **)obj))[2](obj, 1);
        }
        if ((char *)arg0 + 0x98 != NULL) {
            fn_1_2894F0((void *)((char *)arg0 + 0x98), 0);
        }
        if ((char *)arg0 + 0x8C != NULL) {
            fn_1_2894F0((void *)((char *)arg0 + 0x8C), 0);
        }
        fn_1_2881F8(arg0, 0);
        if (arg1 > 0) {
            fn_1_236F64(arg0, *(s32 *)((char *)arg0 + 0x4), 8);
        }
    }
    return arg0;
}
}
