// REL unit .text 0x296174..0x2964C0 (carved from auto/tu_296174):
// ctor fn_1_296174 (stamp chain, fn_1_2969D0 at +8, zeroed
// +0x18/+0x1C/+0x20); dtor fn_1_2961E8 (stamp, slot-2 sweep over
// the +0x20 array, fn_1_236D24 free, fn_1_296944 cleanup,
// fn_1_297078, fn_1_236F64(arg0, field4, 0x10) when flag>0);
// dtor fn_1_296304 (stamp chain, fn_1_2A6B1C(self,1),
// fn_1_2321F8 at +8, fn_1_236F64(arg0, field4, 0x10));
// fn_1_2963D4 allocates the 0x18 element (fn_1_296474 init),
// appends it via fn_1_23A1C8 and calls fn_1_2965E4;
// fn_1_296474 stamps 36CF8 and stores arg1 at +0x14 after
// fn_1_296580.  EQUIVALENT, not matching (docs/EQUIVALENT.md).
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
extern char lbl_1_data_36CAC;
extern f32 lbl_1_data_36CF8;
extern f32 lbl_1_data_36D48;
extern f32 lbl_1_data_36D7C;
extern char lbl_1_data_3CF0;

typedef void (*SlotFn_fn_1_2961E8_1)(void*, s32);

extern "C" {
void * fn_1_296174(void *arg0);
void * fn_1_2961E8(void *arg0, s16 arg1);
void * fn_1_296304(void *arg0, s16 arg1);
void fn_1_2963D4(void *arg0, void *arg1, s32 arg2);
void * fn_1_296474(void *arg0, s32 arg1);
void fn_1_2321F8(void* self, int zero);
void fn_1_236D24(void *p);
void* fn_1_236D64(u32 arg0, int align);
void fn_1_236F64(void *ptr, s32 size, s32 align);
void fn_1_23A1C8(void *list, void *slot, int one, void *item);
s32 fn_1_296580();
s32 fn_1_2965E4(void *, void *, s32);
s32 fn_1_296944(void *arg0, u32 arg1);
s32 fn_1_2969D0(void *, void*, void*);
s32 fn_1_297078(void *, s32);
void fn_1_2A6B1C(void* self, int one);

void * fn_1_296174(void *arg0) {
    s32 spC;
    s32 sp8;

    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_3CF0;
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_36D7C;
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_36D48;
    fn_1_2969D0((void *)((char*)arg0 + 8), &sp8, &spC);
    *(u32*)((char*)(arg0)  + 0x18) = 0;
    *(u32*)((char*)(arg0)  + 0x1c) = 0;
    *(u32*)((char*)(arg0)  + 0x20) = 0;
    return arg0;
}
void *fn_1_2961E8(void *arg0, s16 arg1) {
    if (arg0 != NULL) {
        *(void **)((char *)arg0 + 0x0) = &lbl_1_data_36D48;
        char *p = *(char **)((char *)arg0 + 0x20);
        char *end = p + *(u32 *)((char *)arg0 + 0x1c) * 4;
        for (; p != end; p += 4) {
            void *item = *(void **)p;
            if (item != NULL) {
                ((SlotFn_fn_1_2961E8_1 *)(*(void **)item))[2](item, 1);
            }
        }
        if ((char *)arg0 + 0x18 != NULL) {
            if (*(void **)((char *)arg0 + 0x20) != NULL) {
                fn_1_236D24(*(void **)((char *)arg0 + 0x20));
            }
        }
        if ((char *)arg0 + 0x8 != NULL) {
            if (*(u32 *)((char *)arg0 + 0xc) != 0) {
                fn_1_296944((void *)((char *)arg0 + 0x8), *(u32 *)((char *)arg0 + 0xc));
            }
        }
        fn_1_297078(arg0, 0);
        if (arg1 > 0) {
            fn_1_236F64(arg0, *(s32 *)((char *)arg0 + 0x4), 0x10);
        }
    }
    return arg0;
}
void * fn_1_296304(void *arg0, s16 arg1) {
    s32 temp_cr0_eq;

    temp_cr0_eq = arg0 == NULL;
    if (temp_cr0_eq == 0) {
        *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_36CF8;
        if (temp_cr0_eq == 0) {
            *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_36CAC;
            if (temp_cr0_eq == 0) {
                *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_33EC4;
                if (temp_cr0_eq == 0) {
                    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_33E84;
                    fn_1_2A6B1C(arg0, 1);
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
            fn_1_236F64(arg0, *(s32 *)((char *)arg0 + 0x4), 0x10);
        }
    }
    return arg0;
}
void fn_1_2963D4(void *arg0, void *arg1, s32 arg2) {
    void *tmp = fn_1_236D64(0x18, 0x10);
    *(u32 *)((char *)tmp + 0x4) = 0x18;
    if (tmp != NULL) {
        fn_1_296474(tmp, (s32)arg1);
    }
    void *slot = tmp;
    fn_1_23A1C8((void *)((char *)arg0 + 0x18), *(char **)((char *)arg0 + 0x20) + *(u32 *)((char *)arg0 + 0x1c) * 4, 1, &slot);
    fn_1_2965E4(arg0, slot, arg2);
}
void * fn_1_296474(void *arg0, s32 arg1) {
    fn_1_296580();
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_36CF8;
    *(u32*)((char*)(arg0)  + 0x14) = arg1;
    return arg0;
}

}
