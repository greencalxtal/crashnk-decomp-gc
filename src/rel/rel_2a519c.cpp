// REL unit .text 0x2A519C..0x2A52FC (carved from auto/tu_2a519c):
// ctor fn_1_2A519C (fn_1_2A5064 base, stamp, fn_1_2A5800 init
// at +0x1C) and dtor fn_1_2A51FC (stamp chain, fn_1_38238/
// fn_1_2A6B1C/fn_1_2321F8 teardown, fn_1_236F64 free).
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

extern char lbl_1_data_33E84[];
extern char lbl_1_data_33EC4;
extern "C" {
extern char lbl_1_data_37D84;
extern f32 lbl_1_data_37E28;
extern char lbl_1_data_3CF0;


extern "C" {
void * fn_1_2A519C(void *arg0);
void * fn_1_2A51FC(void *arg0, s16 arg1);
void fn_1_2321F8(void* self, int zero);
void fn_1_236F64(void *self, unsigned index, int flags);
void * fn_1_2A5064(void *arg0);
s32 fn_1_2A5800(s32, s32, s32);
void fn_1_2A6B1C(void* self, int one);
void fn_1_38238(void* self, int zero);

void * fn_1_2A519C(void *arg0) {
    fn_1_2A5064(arg0);
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37E28;
    *(u8*)((char*)(arg0)  + 0x18) = 1;
    *(u32*)((char*)(arg0)  + 0x1c) = 0;
    *(u32*)((char*)(arg0)  + 0x20) = 0;
    *(u32*)((char*)(arg0)  + 0x24) = 0;
    fn_1_2A5800((s32)((void *)((char*)arg0 + 0x1C)), 0x32, 1);
    return arg0;
}
void * fn_1_2A51FC(void *arg0, s16 arg1) {
    s32 temp_cr0_eq;

    if (arg0 != NULL) {
        *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37E28;
        if ((((void *)((char*)arg0 + 0x1C)) != 0) && (((void *)((char*)arg0 + 0x1C)) != NULL) && (((void *)((char*)arg0 + 0x1C)) != NULL)) {
            fn_1_38238((void *)((char*)arg0 + 0x1C), 0);
        }
        temp_cr0_eq = arg0 == NULL;
        if (temp_cr0_eq == 0) {
            *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37D84;
            if (temp_cr0_eq == 0) {
                *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_33EC4;
                if (temp_cr0_eq == 0) {
                    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_33E84;
                    fn_1_2A6B1C((void*)(arg0), 1);
                    if ((((void *)((char*)arg0 + 8)) != NULL) && (((void *)((char*)arg0 + 8)) != NULL) && (((void *)((char*)arg0 + 8)) != NULL)) {
                        fn_1_2321F8((void *)((char*)arg0 + 8), 0);
                    }
                    if (arg0 != NULL) {
                        *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_3CF0;
                    }
                }
            }
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0, (u32)(*(s32 *)((char *)arg0 + 0x4)), 0xD);
        }
    }
    return arg0;
}

}
}
