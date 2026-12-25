// REL unit .text 0x12FA98..0x12FCCC: name probe over lbl_1_data_16DB0, two
// reward setters and the call that reports them.

typedef signed int s32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

extern "C" {
s32 fn_8003D81C(void* a, void* b);
int fn_1_8004C(void* a, s32 kind, s32 b, s32 c, s32 d, s32 e);
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_1ED2C;
extern char lbl_1_data_16DB0[];
}

extern "C" s32 fn_1_12FA98(void* unused, void* obj) {
    // unused: r3 is overwritten before the first read, only r4 (obj) is used.
    char* d = lbl_1_data_16DB0;
    if (fn_8003D81C(obj, d + 0x948) == 0 || fn_8003D81C(obj, d + 0x958) == 0) return 0;
    if (fn_8003D81C(obj, d + 0x96C) == 0) return 1;
    if (fn_8003D81C(obj, d + 0x97C) == 0) return 2;
    if (fn_8003D81C(obj, d + 0x98C) == 0) return 3;
    if (fn_8003D81C(obj, d + 0x9A0) == 0) return 4;
    if (fn_8003D81C(obj, d + 0x9B4) == 0) return 5;
    if (fn_8003D81C(obj, d + 0x9C8) == 0) return 6;
    return 7;
}

extern "C" void fn_1_12FBAC(void* self, s32 a, s32 b, s32 c, s32 d) {
    void* p = FLD(void*, self, 4);
    FLD(s32, p, 0x680) = a;
    FLD(s32, p, 0x678) = d;
    FLD(s32, p, 0x684) = b;
    FLD(s32, p, 0x688) = c;
}

extern "C" void fn_1_12FBC4(void* self, s32 a, s32 b, s32 c, s32 d) {
    void* p = FLD(void*, self, 4);
    FLD(s32, p, 0x680) = a;
    FLD(s32, p, 0x67C) = d;
    FLD(s32, p, 0x684) = b;
    FLD(s32, p, 0x68C) = c;
}

extern "C" void fn_1_12FBDC(void* self, s32 arg) {
    void* p = FLD(void*, self, 4);
    if (FLD(s32, p, 0x678) != -1) {
        fn_1_8004C(lbl_1_bss_1ED2C, 2, FLD(s32, lbl_1_bss_28B0, 0x17C), FLD(s32, p, 0x684), arg,
                   FLD(s32, p, 0x688));
    }
    if (FLD(s32, p, 0x67C) != -1) {
        void* g = lbl_1_bss_28B0;
        if (FLD(s32, g, 0x180) == 0 && FLD(s32, g, 0x184) == 6) {
            fn_1_8004C(lbl_1_bss_1ED2C, 0, FLD(s32, g, 0x17C), FLD(s32, p, 0x684), arg,
                       FLD(s32, p, 0x68C));
        } else if (FLD(s32, g, 0x180) == 1) {
            fn_1_8004C(lbl_1_bss_1ED2C, 1, FLD(s32, g, 0x17C), FLD(s32, p, 0x684), arg,
                       FLD(s32, p, 0x68C));
        }
    }
}
