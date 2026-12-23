// REL unit .text 0x297174..0x2971F4 (carved from auto/tu_297174):
// fn_1_297174 forwards to fn_1_29A8AC(arg0, arg1, arg3, arg4,
// 0x100, 0x200), stamps lbl_1_data_36ECC at +0, constructs the
// +0x20 sub-object array with fn_80007024(+0x20, fn_1_25BF20, 0,
// 0x10, 2) and calls fn_1_297214(arg0, arg2), returning arg0.

typedef signed int s32;

extern char lbl_1_data_36ECC[];

extern "C" {
void *fn_1_297174(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);
void fn_1_29A8AC(void *arg0, void *arg1, s32 arg3, s32 arg4, s32 size1, s32 size2);
void fn_1_25BF20(void *p);
void fn_80007024(void *ptr, void *ctor, void *dtor, int size, int count);
void fn_1_297214(void *arg0, s32 arg2);

void *fn_1_297174(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    fn_1_29A8AC(arg0, arg1, arg3, arg4, 0x100, 0x200);
    *(void **)((char *)arg0 + 0x0) = &lbl_1_data_36ECC;
    fn_80007024((void *)((char *)arg0 + 0x20), (void *)&fn_1_25BF20, 0, 0x10, 2);
    fn_1_297214(arg0, arg2);
    return arg0;
}
}
