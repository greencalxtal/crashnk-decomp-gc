// REL unit .text 0x23233C..0x2325D4: fn_1_23233C and fn_1_2324BC
// install vtable chains on the object (fn_1_2325D4 on the +8
// subobject, slot 0xC call, list fields at +0x1C..+0x24);
// fn_1_23239C and fn_1_232534 are the matching teardown chains
// (fn_1_2A6B1C on the subobject, fn_1_2321F8 on the +0x10/+8
// member, then fn_1_236F64 with 0x13/0xD for a positive flag).

typedef unsigned int u32;
typedef signed short s16;
typedef signed long s32;

extern char lbl_1_data_33E30[];
extern char lbl_1_data_33E70[];
extern char lbl_1_data_33E84[];
extern char lbl_1_data_363AC[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_2324BC(void* arg0);
void fn_1_2325D4(void* self);
void fn_1_2A6B1C(void* self, int one);
void fn_1_2321F8(void* p, int zero);
void fn_1_236F64(void* p, u32 size, int n);
}

extern "C" void* fn_1_23233C(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_1_2324BC(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_33E30;
    *(void**)(arg0 + 8) = lbl_1_data_33E30 + 0x14;
    ((void (**)(void*, void*))*(void**)*(void**)(arg0 + 8))[0xC / 4](arg0 + 8,
                                                                      lbl_1_data_33E30);
    *(s32*)(arg0 + 0x20) = 0;
    return arg0_;
}

extern "C" void* fn_1_23239C(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_363AC;
        *(void**)(arg0 + 8) = lbl_1_data_363AC + 0x14;
        fn_1_2A6B1C(arg0 + 8, 1);
        ((void (**)(void*))*(void**)*(void**)(arg0 + 8))[0xC / 4](arg0 + 8);
        if (arg0 + 0x1C != 0) {
            u32 cap = *(u32*)(arg0 + 0x24);
            if ((cap & 0x80000000) == 0) {
                fn_1_236F64(*(void**)(arg0 + 0x1C), cap * 4, 4);
            }
        }
        if (arg0 + 8 != 0) {
            *(void**)(arg0 + 8) = lbl_1_data_33E84;
            fn_1_2A6B1C(arg0 + 8, 1);
            if (arg0 + 0x10 != 0) {
                fn_1_2321F8(arg0 + 0x10, 0);
            }
            if (arg0 + 8 != 0) {
                *(void**)(arg0 + 8) = lbl_1_data_3CF0;
            }
        }
        if (arg0 != 0) {
            *(void**)(arg0 + 0) = lbl_1_data_33E70;
            *(void**)(arg0 + 0) = lbl_1_data_3CF0;
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(u32*)(arg0 + 4), 0x13);
        }
    }
    return arg0_;
}

extern "C" void* fn_1_2324BC(void* arg0_) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
    *(void**)(arg0 + 0) = lbl_1_data_33E70;
    fn_1_2325D4(arg0 + 8);
    *(void**)(arg0 + 0) = lbl_1_data_363AC;
    *(void**)(arg0 + 8) = lbl_1_data_363AC + 0x14;
    *(s32*)(arg0 + 0x1C) = 0;
    *(s32*)(arg0 + 0x20) = 0;
    *(u32*)(arg0 + 0x24) = 0x80000000;
    return arg0_;
}

extern "C" void* fn_1_232534(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_33E84;
        fn_1_2A6B1C(arg0_, 1);
        if (arg0 + 8 != 0) {
            fn_1_2321F8(arg0 + 8, 0);
        }
        if (arg0 != 0) {
            *(void**)(arg0 + 0) = lbl_1_data_3CF0;
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(u32*)(arg0 + 4), 0xD);
        }
    }
    return arg0_;
}
