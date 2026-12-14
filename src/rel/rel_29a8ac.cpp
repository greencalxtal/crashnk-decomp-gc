// REL unit .text 0x29A8AC..0x29A9D4 (carved from auto/tu_29a8ac):
// fn_1_29A8AC ctor (fn_1_2A0F58(arg0,0,arg2,arg3,-1,arg5), stamps
// 36F04/37210, +0x14 = arg1, fn_1_2A092C(field14, arg0, arg5) when
// set) and fn_1_29A940 dtor (stamp 37210, fn_1_2A080C(field14,arg0)
// when set, stamp 36F04 + fn_1_2A0EC4(arg0,0), fn_1_236F64(arg0,
// field4, 0) when flag>0).  EQUIVALENT, not matching
// (docs/EQUIVALENT.md).

#define NULL 0
typedef unsigned int u32;
typedef signed int s32;
typedef short s16;

extern char lbl_1_data_36F04[];
extern char lbl_1_data_37210[];

extern "C" {
void *fn_1_29A8AC(void *arg0, u32 arg1, void *arg2, void *arg3, void *arg4, s32 arg5);
void *fn_1_29A940(void *arg0, s16 arg1);
void fn_1_2A0F58(void *arg0, s32 zero, void *arg2, void *arg3, s32 minus1, s32 arg5);
void fn_1_2A092C(void *field14, void *arg0, void *arg5);
void fn_1_2A080C(void *field14, void *arg0);
void fn_1_2A0EC4(void *object, s32 flags);
void fn_1_236F64(void *ptr, s32 size, s32 align);

void *fn_1_29A8AC(void *arg0, u32 arg1, void *arg2, void *arg3, void *arg4, s32 arg5) {
    fn_1_2A0F58(arg0, 0, arg2, arg3, -1, arg5);
    *(void **)((char *)arg0 + 0x0) = &lbl_1_data_36F04;
    *(void **)((char *)arg0 + 0x0) = &lbl_1_data_37210;
    *(u32 *)((char *)arg0 + 0x14) = arg1;
    if (*(u32 *)((char *)arg0 + 0x14) != 0) {
        fn_1_2A092C((void *)(*(u32 *)((char *)arg0 + 0x14)), arg0, (void *)arg5);
    }
    return arg0;
}

void *fn_1_29A940(void *arg0, s16 arg1) {
    if (arg0 != NULL) {
        *(void **)((char *)arg0 + 0x0) = &lbl_1_data_37210;
        if (*(u32 *)((char *)arg0 + 0x14) != 0) {
            fn_1_2A080C((void *)(*(u32 *)((char *)arg0 + 0x14)), arg0);
        }
        if (arg0 != NULL) {
            *(void **)((char *)arg0 + 0x0) = &lbl_1_data_36F04;
            fn_1_2A0EC4(arg0, 0);
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0, *(s32 *)((char *)arg0 + 0x4), 0);
        }
    }
    return arg0;
}
}
