// REL unit .text 0x2AC020..0x2AC288 (carved from auto/tu_2ac020):
// dtor fn_1_2AC020 (stamp chain, fn_1_236D24(+0x1C),
// fn_1_2A6B1C broadcast, fn_1_236F64 free); append
// fn_1_2AC118 via fn_1_23A1C8.  EQUIVALENT, not matching
// (docs/EQUIVALENT.md).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;
#define NULL 0

extern char lbl_1_data_33E84[];
extern char lbl_1_data_33EC4;
extern char lbl_1_data_381BC;
extern char lbl_1_data_3CF0;


extern "C" {
void * fn_1_2AC020(void *arg0, s16 arg1);
void fn_1_2AC118(void *arg0, s32 arg1);
void fn_1_2321F8(void* self, int zero);
void fn_1_236D24(void *p);
void fn_1_236F64(void *self, unsigned index, int flags);
void fn_1_23A1C8(void* vec_, s32* pos, u32 n, s32* value);
s32 fn_1_2A6B1C(void *arg0, s32 arg1, void*arg2);

void * fn_1_2AC020(void *arg0, s16 arg1) {
    s32 temp_cr0_eq;

    if (arg0 != NULL) {
        *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_381BC;
        if ((((void *)((char*)arg0 + 0x14)) != 0) && (((void *)((char*)arg0 + 0x14)) != NULL) && (((void *)((char*)arg0 + 0x14)) != NULL) && (((void *)((char*)arg0 + 0x14)) != NULL) && ((u32) *(u32*)((char*)(arg0)  + 0x1c) != 0U)) {
            fn_1_236D24(*(void **)((char *)arg0 + 0x1C));
        }
        temp_cr0_eq = arg0 == NULL;
        if (temp_cr0_eq == 0) {
            *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_33EC4;
            if (temp_cr0_eq == 0) {
                *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_33E84;
                fn_1_2A6B1C(arg0, 1, (void *)0);
                if ((((void *)((char*)arg0 + 8)) != NULL) && (((void *)((char*)arg0 + 8)) != NULL) && (((void *)((char*)arg0 + 8)) != NULL)) {
                    fn_1_2321F8((void *)((char*)arg0 + 8), 0);
                }
                if (arg0 != NULL) {
                    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_3CF0;
                }
            }
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0, (u32)(*(s32 *)((char *)arg0 + 0x4)), 0xD);
        }
    }
    return arg0;
}
void fn_1_2AC118(void *arg0, s32 arg1) {
    s32 sp8;

    sp8 = arg1;
    fn_1_23A1C8((void *)((char *)arg0 + 0x14), (s32 *)((char *)(*(void **)((char *)arg0 + 0x1C)) + *(u32 *)((char *)arg0 + 0x18) * 4), 1, &sp8);
}

}
