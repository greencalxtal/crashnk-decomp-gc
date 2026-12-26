// REL unit .text 0x245790..0x24245C region (through
// fn_1_246260): display-world helpers. fn_1_245790 finds a
// name in the FC list; fn_1_24581C fans slot 0x24 over the
// FC/108/114 lists; fn_1_245940 parses the display world
// (camera/material/body/light blocks into obj118 sublists);
// fn_1_245E14 builds the camera (three vec4s + fov +
// defaults) and calls the look-at fn_1_245ED4 (frsqrte
// normalize + cross products); fn_1_246094 stamps
// lbl_1_data_34C54, releases slot 0x8(1) over all lists,
// frees sublists and the base; fn_1_246260 stamps, zeroes
// the list headers and registers. Arguments checked
// against the retail registers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;
typedef double f64;

extern float __float_nan;
extern s32 lbl_1_data_34C50;
extern char lbl_1_data_34C54[];
extern char lbl_1_rodata_18500[];
extern char lbl_1_rodata_18510[];
extern char lbl_1_rodata_18518[];
extern char lbl_1_rodata_1851C[];
extern char lbl_1_rodata_18520[];
extern char lbl_1_rodata_18524[];
extern char lbl_1_rodata_1852C[];
extern char lbl_1_rodata_18530[];
extern char lbl_1_rodata_1853C[];
extern float lbl_1_rodata_18550;
extern char lbl_1_rodata_18554[];
extern char lbl_1_rodata_1856C[];
extern char lbl_1_rodata_18580[];
extern char lbl_1_rodata_18594[];
extern float lbl_1_rodata_185C0;
extern float lbl_1_rodata_185C4;
extern char lbl_1_rodata_184F0[];
extern void* lbl_1_bss_66474;

extern "C" {
u32 fn_1_245790(void* arg0, void* arg1);
s32 fn_1_24581C(void* arg0, void* arg1);
void fn_1_245940(void* arg0, void* arg1);
void* fn_1_245E14(void* arg0, void* arg1, void* arg2, void* arg3, f32 fov);
void fn_1_245ED4(void* arg0, f32 unused_f1, f32 farg1);
void* fn_1_246094(void* arg0, s16 arg1);
void* fn_1_246260(void* arg0, s32 arg1);
s32 fn_1_239428(void* a, void* b);
void fn_1_23FA88(void* list, void* a, void* b);
s32 fn_1_2418B4(void* a, void* b);
u8 fn_1_23FA04(void* list);
void* fn_1_236D64(int size, int align);
void* fn_1_257460(void* arg0);
void fn_1_23A71C(void* list, void* obj);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_2559BC(void* a, void* b);
u8 fn_1_2526B8(void* a, void* b);
u8 fn_1_252604(void* a, void* b);
void fn_1_252930(void* out, const char* str, int n, ...);
void fn_1_25585C(void* a, void* b);
void fn_1_2528AC(void* str, int n);
void fn_1_255C2C(void* a, void* vec);
void fn_1_255EA8(void* a, f32* out);
void fn_1_2417DC(void* msg);
void* fn_1_2456D4(void* self, void* arg0);
void* fn_1_2449AC(void* self, void* arg0);
void* fn_1_2451D8(void* self, void* arg0);
void fn_1_2453F8(void* a, void* b);
void fn_1_244568(void* a, void* b);
void fn_1_244C10(void* a, void* b);
void fn_1_23A1C8(void* list, void* entry, int one, void** out);
void fn_1_236D24(void* p);
void fn_1_241A70(void* arg0, int zero);
void fn_1_236F64(void* arg0, void* sizeWord, int align);
void fn_1_241B54(void* arg0);
void fn_1_2419F0(void* arg0);
}

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

extern "C" u32 fn_1_245790(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u32 var_r30 = 0;
    s32 var_r31 = 0;
    for (;;) {
        if (var_r30 == *(u32*)(arg0 + 0xF8)) {
            return -1;
        }
        void* entry = *(void**)(*(char**)(arg0 + 0xFC) + var_r31);
        if (fn_1_239428(arg1, *(void**)((char*)entry + 0x14)) == 0) {
            return var_r30;
        }
        var_r30 += 1;
        var_r31 += 4;
    }
}

extern "C" s32 fn_1_24581C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_23FA88(arg1, lbl_1_rodata_184F0, *(void**)(arg0 + 0x14));
    fn_1_2418B4(arg0_, arg1);
    char* cur = *(char**)(arg0 + 0xFC);
    char* end = *(char**)(arg0 + 0xFC) + *(s32*)(arg0 + 0xF8) * 4;
    while (cur != end) {
        void* obj = *(void**)cur;
        ((void (**)(void*, void*))*(void**)obj)[0x24 / 4](obj, arg1);
        cur += 4;
    }
    cur = *(char**)(arg0 + 0x108);
    end = *(char**)(arg0 + 0x108) + *(s32*)(arg0 + 0x104) * 4;
    while (cur != end) {
        void* obj = *(void**)cur;
        ((void (**)(void*, void*))*(void**)obj)[0x24 / 4](obj, arg1);
        cur += 4;
    }
    cur = *(char**)(arg0 + 0x114);
    end = *(char**)(arg0 + 0x114) + *(s32*)(arg0 + 0x110) * 4;
    while (cur != end) {
        void* obj = *(void**)cur;
        ((void (**)(void*, void*))*(void**)obj)[0x24 / 4](obj, arg1);
        cur += 4;
    }
    return fn_1_23FA04(arg1) == 0;
}

extern "C" void fn_1_245940(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    char* made = (char*)fn_1_236D64(0x54, 0x18);
    *(s32*)(made + 4) = 0x54;
    void* res = made;
    if (made != 0) {
        res = fn_1_257460(made);
    }
    *(void**)(arg0 + 0x118) = res;
    fn_1_23A71C(lbl_1_bss_66474, res);
    *(void**)(*(char**)(arg0 + 0x118) + 0x14) = 0;
    for (;;) {
        fn_1_2559BC(arg1, arg0 + 0xE0);
        if (fn_1_252604(arg0 + 0xE0, lbl_1_rodata_1853C) == 0) {
            break;
        }
        u8 var_r24 = 0;
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_18500) != 0) {
            u32 buf7C[3];
            fn_1_252930(buf7C, lbl_1_rodata_18510, 0);
            fn_1_25585C(arg1, buf7C);
            fn_1_2528AC(buf7C, -1);
            char fromVec[16];
            fn_1_255C2C(arg1, fromVec);
            u32 buf70[3];
            fn_1_252930(buf70, lbl_1_rodata_18518, 0);
            fn_1_25585C(arg1, buf70);
            fn_1_2528AC(buf70, -1);
            char toVec[16];
            fn_1_255C2C(arg1, toVec);
            u32 buf64[3];
            fn_1_252930(buf64, lbl_1_rodata_1851C, 0);
            fn_1_25585C(arg1, buf64);
            fn_1_2528AC(buf64, -1);
            char upVec[16];
            fn_1_255C2C(arg1, upVec);
            u32 buf58[3];
            fn_1_252930(buf58, lbl_1_rodata_18520, 0);
            fn_1_25585C(arg1, buf58);
            fn_1_2528AC(buf58, -1);
            f32 fov;
            fn_1_255EA8(arg1, &fov);
            u32 buf4C[3];
            fn_1_252930(buf4C, lbl_1_rodata_18524, 0);
            fn_1_25585C(arg1, buf4C);
            fn_1_2528AC(buf4C, -1);
            f32 nearF;
            fn_1_255EA8(arg1, &nearF);
            u32 buf40[3];
            fn_1_252930(buf40, lbl_1_rodata_1852C, 0);
            fn_1_25585C(arg1, buf40);
            fn_1_2528AC(buf40, -1);
            f32 farF;
            fn_1_255EA8(arg1, &farF);
            char* camMade = (char*)fn_1_236D64(0x40, 0x18);
            void* camRes = camMade;
            if (camMade != 0) {
                camRes = fn_1_245E14(camMade, fromVec, toVec, upVec, fov);
            }
            *(void**)(*(char**)(arg0 + 0x118) + 0x14) = camRes;
            char* cam = *(char**)(*(char**)(arg0 + 0x118) + 0x14);
            *(f32*)(cam + 0x34) = nearF;
            if (*(f32*)(cam + 0x34) < lbl_1_rodata_18550) {
                *(f32*)(cam + 0x34) = lbl_1_rodata_18550;
            }
            *(f32*)(cam + 0x38) = farF;
            u32 buf34[3];
            fn_1_252930(buf34, lbl_1_rodata_18530, 0, cam);
            fn_1_25585C(arg1, buf34);
            fn_1_2528AC(buf34, -1);
            var_r24 = 1;
        }
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_18554) != 0) {
            char* matMade = (char*)fn_1_236D64(0xF8, 0x1A);
            *(s32*)(matMade + 4) = 0xF8;
            void* matRes = matMade;
            if (matMade != 0) {
                matRes = fn_1_2456D4(matMade, arg0_);
            }
            void* local18 = matRes;
            fn_1_23A1C8(arg0 + 0x100,
                        (void*)((char*)*(void**)(arg0 + 0x108) +
                                *(s32*)(arg0 + 0x104) * 4),
                        1, &local18);
            fn_1_2453F8(matRes, arg1);
            void* local24 = *(void**)((char*)matRes + 0xF4);
            char* list24 = (char*)*(void**)(arg0 + 0x118) + 0x24;
            fn_1_23A1C8(list24,
                        (void*)((char*)*(void**)(list24 + 8) +
                                *(s32*)(list24 + 4) * 4),
                        1, &local24);
            var_r24 = 1;
        }
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_1856C) != 0) {
            char* bodyMade = (char*)fn_1_236D64(0xF8, 0x1A);
            *(s32*)(bodyMade + 4) = 0xF8;
            void* bodyRes = bodyMade;
            if (bodyMade != 0) {
                bodyRes = fn_1_2449AC(bodyMade, arg0_);
            }
            void* local14 = bodyRes;
            fn_1_23A1C8(arg0 + 0xF4,
                        (void*)((char*)*(void**)(arg0 + 0xFC) +
                                *(s32*)(arg0 + 0xF8) * 4),
                        1, &local14);
            fn_1_244568(bodyRes, arg1);
            void* local20 = *(void**)((char*)bodyRes + 0xF4);
            char* list18 = (char*)*(void**)(arg0 + 0x118) + 0x18;
            fn_1_23A1C8(list18,
                        (void*)((char*)*(void**)(list18 + 8) +
                                *(s32*)(list18 + 4) * 4),
                        1, &local20);
            var_r24 = 1;
        }
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_18580) != 0) {
            char* lightMade = (char*)fn_1_236D64(0xFC, 0x1A);
            *(s32*)(lightMade + 4) = 0xFC;
            void* lightRes = lightMade;
            if (lightMade != 0) {
                lightRes = fn_1_2451D8(lightMade, arg0_);
            }
            void* local10 = lightRes;
            fn_1_23A1C8(arg0 + 0x10C,
                        (void*)((char*)*(void**)(arg0 + 0x114) +
                                *(s32*)(arg0 + 0x110) * 4),
                        1, &local10);
            fn_1_244C10(lightRes, arg1);
            void* local1C = *(void**)((char*)lightRes + 0xF8);
            char* list48 = (char*)*(void**)(arg0 + 0x118) + 0x48;
            fn_1_23A1C8(list48,
                        (void*)((char*)*(void**)(list48 + 8) +
                                *(s32*)(list48 + 4) * 4),
                        1, &local1C);
            var_r24 = 1;
        }
        if (var_r24 == 0) {
            fn_1_2417DC(lbl_1_rodata_18594);
        }
    }
}

extern "C" void* fn_1_245E14(void* arg0_, void* arg1, void* arg2, void* arg3,
                              f32 fov) {
    char* arg0 = (char*)arg0_;
    char* from = (char*)arg1;
    char* to = (char*)arg2;
    char* up = (char*)arg3;
    *(f32*)(arg0 + 0) = *(f32*)(from + 0);
    *(f32*)(arg0 + 4) = *(f32*)(from + 4);
    *(f32*)(arg0 + 8) = *(f32*)(from + 8);
    *(f32*)(arg0 + 0xC) = *(f32*)(from + 0xC);
    *(f32*)(arg0 + 0x10) = *(f32*)(to + 0);
    *(f32*)(arg0 + 0x14) = *(f32*)(to + 4);
    *(f32*)(arg0 + 0x18) = *(f32*)(to + 8);
    *(f32*)(arg0 + 0x1C) = *(f32*)(to + 0xC);
    *(f32*)(arg0 + 0x20) = *(f32*)(up + 0);
    *(f32*)(arg0 + 0x24) = *(f32*)(up + 4);
    *(f32*)(arg0 + 0x28) = *(f32*)(up + 8);
    *(f32*)(arg0 + 0x2C) = *(f32*)(up + 0xC);
    *(f32*)(arg0 + 0x30) = fov;
    *(f32*)(arg0 + 0x34) = lbl_1_rodata_18550;
    *(f32*)(arg0 + 0x38) = lbl_1_rodata_185C0;
    *(f32*)(arg0 + 0x3C) = lbl_1_rodata_185C4;
    fn_1_245ED4(arg0_, fov, lbl_1_rodata_185C0);
    return arg0_;
}

extern "C" void fn_1_245ED4(void* arg0_, f32 unused_f1, f32 farg1) {
    (void)unused_f1;
    char* arg0 = (char*)arg0_;
    f32 var_f0 = *(f32*)(arg0 + 0x14) - *(f32*)(arg0 + 4);
    f32 var_f8 = *(f32*)(arg0 + 0x10) - *(f32*)(arg0 + 0);
    f32 var_f1 = *(f32*)(arg0 + 0x18) - *(f32*)(arg0 + 8);
    f32 var_f7 = (var_f1 * var_f1) + ((var_f8 * var_f8) + (var_f0 * var_f0));
    f32 len = var_f7;
    if (var_f7 > 0.0f) {
        len = sqrtApprox(var_f7);
    } else if (!(var_f7 >= 0.0f)) {
        len = __float_nan;
    }
    if (len != 0.0f) {
        f32 inv = 1.0f / len;
        var_f8 *= inv;
        var_f0 *= inv;
        var_f1 *= inv;
    }
    f32 up0 = *(f32*)(arg0 + 0x20);
    f32 up1 = *(f32*)(arg0 + 0x24);
    f32 up2 = *(f32*)(arg0 + 0x28);
    f32 c0 = (up2 * var_f8) - (up0 * var_f1);
    f32 c1 = (up0 * var_f0) - (up1 * var_f8);
    f32 c2 = (up1 * var_f1) - (up2 * var_f0);
    *(f32*)(arg0 + 0x20) = (var_f0 * c1) - (var_f1 * c0);
    *(f32*)(arg0 + 0x24) = (var_f1 * c2) - (var_f8 * c1);
    *(f32*)(arg0 + 0x28) = (var_f8 * c0) - (var_f0 * c2);
    *(f32*)(arg0 + 0x2C) = farg1;
}

extern "C" void* fn_1_246094(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0_ != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_34C54;
        char* cur = *(char**)(arg0 + 0xFC);
        char* end = *(char**)(arg0 + 0xFC) + *(s32*)(arg0 + 0xF8) * 4;
        while (cur != end) {
            void* obj = *(void**)cur;
            if (obj != 0) {
                ((void (**)(void*, int))*(void**)obj)[8 / 4](obj, 1);
            }
            cur += 4;
        }
        cur = *(char**)(arg0 + 0x108);
        end = *(char**)(arg0 + 0x108) + *(s32*)(arg0 + 0x104) * 4;
        while (cur != end) {
            void* obj = *(void**)cur;
            if (obj != 0) {
                ((void (**)(void*, int))*(void**)obj)[8 / 4](obj, 1);
            }
            cur += 4;
        }
        cur = *(char**)(arg0 + 0x114);
        end = *(char**)(arg0 + 0x114) + *(s32*)(arg0 + 0x110) * 4;
        while (cur != end) {
            void* obj = *(void**)cur;
            if (obj != 0) {
                ((void (**)(void*, int))*(void**)obj)[8 / 4](obj, 1);
            }
            cur += 4;
        }
        if ((arg0 + 0x10C) != 0 && (arg0 + 0x10C) != 0 &&
            (arg0 + 0x10C) != 0 && (arg0 + 0x10C) != 0 &&
            *(void**)(arg0 + 0x114) != 0) {
            fn_1_236D24(*(void**)(arg0 + 0x114));
        }
        if ((arg0 + 0x100) != 0 && (arg0 + 0x100) != 0 &&
            (arg0 + 0x100) != 0 && (arg0 + 0x100) != 0 &&
            *(void**)(arg0 + 0x108) != 0) {
            fn_1_236D24(*(void**)(arg0 + 0x108));
        }
        if ((arg0 + 0xF4) != 0 && (arg0 + 0xF4) != 0 && (arg0 + 0xF4) != 0 &&
            (arg0 + 0xF4) != 0 && *(void**)(arg0 + 0xFC) != 0) {
            fn_1_236D24(*(void**)(arg0 + 0xFC));
        }
        fn_1_241A70(arg0_, 0);
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(void**)(arg0 + 4), 0x1A);
        }
    }
    return arg0_;
}

extern "C" void* fn_1_246260(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_241B54(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_34C54;
    *(void**)(arg0 + 0xF4) = 0;
    *(void**)(arg0 + 0xF8) = 0;
    *(void**)(arg0 + 0xFC) = 0;
    *(void**)(arg0 + 0x100) = 0;
    *(void**)(arg0 + 0x104) = 0;
    *(void**)(arg0 + 0x108) = 0;
    *(void**)(arg0 + 0x10C) = 0;
    *(void**)(arg0 + 0x110) = 0;
    *(void**)(arg0 + 0x114) = 0;
    fn_1_2419F0(arg0_);
    *(void**)(arg0 + 0xF0) = (void*)(s32)arg1;
    *(void**)(arg0 + 0x118) = 0;
    lbl_1_data_34C50 += 1;
    return arg0_;
}
