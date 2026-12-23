// REL unit .text 0x2A0EC4..0x2A1028 (carved from auto/tu_2a0ec4):
// deleting dtors fn_1_2A0EC4/fn_1_2A0FA4 (vtable stamp chains,
// fn_1_236F64(arg0, field4) when flag>0) and ctor fn_1_2A0F58
// (stamps in reverse, fields at +8/+0xC/+0x10 from args).
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
#define NULL 0
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern f32 lbl_1_data_370E0;
extern f32 lbl_1_data_37108;
extern f32 lbl_1_data_378A4;
extern f32 lbl_1_data_378F8;
extern char lbl_1_data_3CF0;


extern "C" {
void * fn_1_2A0EC4(void *arg0, s16 arg1);
void fn_1_2A0F58(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void * fn_1_2A0FA4(void *arg0, s16 arg1);
void fn_1_236F64(char* self, unsigned index);

void * fn_1_2A0EC4(void *arg0, s16 arg1) {
    s32 temp_cr0_eq;

    temp_cr0_eq = arg0 == NULL;
    if (temp_cr0_eq == 0) {
        *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_378F8;
        if (temp_cr0_eq == 0) {
            *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_378A4;
            if (temp_cr0_eq == 0) {
                *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_370E0;
                if (temp_cr0_eq == 0) {
                    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37108;
                    if (temp_cr0_eq == 0) {
                        *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_3CF0;
                    }
                }
            }
        }
        if (arg1 > 0) {
            fn_1_236F64((char*)(arg0), (s32)(*(s32*)((char*)(arg0)  + 0x4)));
        }
    }
    return arg0;
}
void fn_1_2A0F58(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_3CF0;
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37108;
    *(u32*)((char*)(arg0)  + 0x8) = arg1;
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_370E0;
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_378A4;
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_378F8;
    *(u32*)((char*)(arg0)  + 0xc) = arg2;
    *(u32*)((char*)(arg0)  + 0x10) = arg3;
}
void * fn_1_2A0FA4(void *arg0, s16 arg1) {
    s32 temp_cr0_eq;

    temp_cr0_eq = arg0 == NULL;
    if (temp_cr0_eq == 0) {
        *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_378A4;
        if (temp_cr0_eq == 0) {
            *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_370E0;
            if (temp_cr0_eq == 0) {
                *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37108;
                if (temp_cr0_eq == 0) {
                    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_3CF0;
                }
            }
        }
        if (arg1 > 0) {
            fn_1_236F64((char*)(arg0), (s32)(*(s32*)((char*)(arg0)  + 0x4)));
        }
    }
    return arg0;
}

}
