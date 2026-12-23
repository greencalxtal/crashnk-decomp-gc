// REL unit .text 0x254BEC..0x2557A8 region: finders over
// the +0xF8/+0x104 arrays (fn_1_2530DC/fn_1_2531E4 by
// slot+0x30, fn_1_239428 by name at +0x14), the WORLD
// serialize (slot+0x24 over three arrays), the world
// parse (BEGIN_WORLD/VERSION/WORLD_SCALE/token loop with
// FAST_SUBSPACE/BEGIN_SUBSPACE/BEGIN_GEOMETRY/
// BEGIN_MARKER_LIST creations, slot+0xC sweep),
// fn_1_255410 destructor (slot+0x8 sweeps, singleton
// teardowns, array frees, fn_1_241A70) and fn_1_2556C8
// constructor (fn_1_241B54, stamp 35484, zeroed arrays,
// fn_1_2419F0, lbl_1_data_35480++ counter).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef signed short s16;
typedef float f32;

extern char lbl_1_data_35480[];
extern char lbl_1_data_35484[];
extern char lbl_1_data_3CF0[];
extern void* lbl_1_bss_668DC;
extern void* lbl_1_bss_66474;
extern char lbl_1_rodata_19A28[];
extern char lbl_1_rodata_19A30[];
extern char lbl_1_rodata_19A3C[];
extern char lbl_1_rodata_19A44[];
extern char lbl_1_rodata_19A50[];
extern char lbl_1_rodata_19A60[];
extern char lbl_1_rodata_19A6C[];
extern char lbl_1_rodata_19A80[];
extern char lbl_1_rodata_19A90[];
extern char lbl_1_rodata_19AA0[];
extern char lbl_1_rodata_19AB8[];
extern char lbl_1_rodata_19AC8[];
extern char lbl_1_rodata_19ADC[];
extern float lbl_1_rodata_19B00;

typedef void (*SlotOneFn)(void* self, int one);
typedef void (*SlotArgFn)(void* self, void* arg);
typedef void (*SlotCFn)(void* self);

extern "C" {
u32 fn_1_254BEC(void* arg0, void* arg1);
u32 fn_1_254C64(void* arg0, void* arg1);
s32 fn_1_254CDC(void* arg0, void* arg1);
void* fn_1_254E00(void* arg0, void* arg1);
void fn_1_254E84(void* arg0, void* arg1, void* arg2);
void* fn_1_255410(void* arg0, s16 arg1);
void* fn_1_2556C8(void* arg0);
u32 fn_1_2530DC(void* obj, void* arg1);
void* fn_1_2531E4(void* coll, void* nameObj);
s32 fn_1_239428(void* a, void* b);
void fn_1_23FA88(void* stream, const char* tag, void* name);
void fn_1_2418B4(void* self, void* stream);
u8 fn_1_23FA04(void* stream);
void* fn_1_236D64(int size, int align);
void* fn_1_2ABEC8(void* made, void* arg2);
void fn_1_23A71C(void* list, void* obj);
void fn_1_252930(void* out, const char* str, int n);
void fn_1_25585C(void* stream, void* buf);
void fn_1_2528AC(void* buf, s16 n);
void fn_1_255FD4(void* stream, void* nameObj);
void fn_1_2417E0(void* self, void* nameObj);
void fn_1_255F44(void* stream, s32* out);
void fn_1_255EA8(void* stream, f32* out);
void fn_1_2559BC(void* stream, void* buf);
u8 fn_1_2526B8(void* triple, const char* str);
s32 fn_1_252604(void* triple, const char* str);
void* fn_1_246260(void* made, void* arg0);
void fn_1_245940(void* self, void* stream);
void fn_1_2557A8(void* stream, u8* out);
void* fn_1_253CB4(void* made, void* arg0);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
void fn_1_2532EC(void* self, void* stream);
void fn_1_2AC118(void* a, void* b);
void* fn_1_2483C0(void* made);
void* fn_1_248328(void* holder, void* token, void* arg0);
void fn_1_2416E0(void* self, const char* msg1, void* stream,
                 const char* msg2);
void* fn_1_24B3B0(void* made, void* arg0);
void fn_1_24B1C8(void* self, void* stream);
void fn_1_2417DC(char* msg);
void fn_1_253A20();
void fn_1_2500F8();
void fn_1_24F55C();
void fn_1_2431E8();
void fn_1_236D24(void* p);
void fn_1_241A70(void* self, int zero);
void fn_1_236F64(void* p, void* a, int flag);
void fn_1_241B54(void* self);
void fn_1_2419F0(void* self);
}

extern "C" u32 fn_1_254BEC(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void** arr = *(void***)(arg0 + 0xF8);
    u32 result = 0;
    while (arr < *(void***)(arg0 + 0xF8) + *(s32*)(arg0 + 0xF4)) {
        result = fn_1_2530DC(*arr, arg1);
        if (result != 0) {
            break;
        }
        arr++;
    }
    return result;
}

extern "C" u32 fn_1_254C64(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void** arr = *(void***)(arg0 + 0xF8);
    u32 result = 0;
    while (arr < *(void***)(arg0 + 0xF8) + *(s32*)(arg0 + 0xF4)) {
        result = (u32)(s32)fn_1_2531E4(*arr, arg1);
        if (result != 0) {
            break;
        }
        arr++;
    }
    return result;
}

extern "C" s32 fn_1_254CDC(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_23FA88(arg1, lbl_1_rodata_19A28, *(void**)(arg0 + 0x14));
    fn_1_2418B4(arg0_, arg1);
    void** arr1 = *(void***)(arg0 + 0xF8);
    while (arr1 < *(void***)(arg0 + 0xF8) + *(s32*)(arg0 + 0xF4)) {
        void* obj = *arr1;
        ((SlotArgFn*)(*(char**)obj))[9](obj, arg1);
        arr1++;
    }
    void** arr2 = *(void***)(arg0 + 0x104);
    while (arr2 < *(void***)(arg0 + 0x104) + *(s32*)(arg0 + 0x100)) {
        void* obj = *arr2;
        ((SlotArgFn*)(*(char**)obj))[9](obj, arg1);
        arr2++;
    }
    void** arr3 = *(void***)(arg0 + 0x11C);
    while (arr3 < *(void***)(arg0 + 0x11C) + *(s32*)(arg0 + 0x118)) {
        void* obj = *arr3;
        ((SlotArgFn*)(*(char**)obj))[9](obj, arg1);
        arr3++;
    }
    return fn_1_23FA04(arg1) == 0;
}

extern "C" void* fn_1_254E00(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void** arr = *(void***)(arg0 + 0x104);
    while (arr < *(void***)(arg0 + 0x104) + *(s32*)(arg0 + 0x100)) {
        if (fn_1_239428(*(void**)((char*)*arr + 0x14), arg1) == 0) {
            return *arr;
        }
        arr++;
    }
    return 0;
}

extern "C" void fn_1_254E84(void* arg0_, void* arg1, void* arg2) {
    char* arg0 = (char*)arg0_;
    void** arr1 = *(void***)(arg0 + 0xF8);
    while (arr1 < *(void***)(arg0 + 0xF8) + *(s32*)(arg0 + 0xF4)) {
        void* obj = *arr1;
        if (obj != 0) {
            ((SlotOneFn*)(*(char**)obj))[2](obj, 1);
        }
        arr1++;
    }
    *(s32*)(arg0 + 0xF4) = 0;
    void** arr2 = *(void***)(arg0 + 0x104);
    while (arr2 < *(void***)(arg0 + 0x104) + *(s32*)(arg0 + 0x100)) {
        void* obj = *arr2;
        if (obj != 0) {
            ((SlotOneFn*)(*(char**)obj))[2](obj, 1);
        }
        arr2++;
    }
    *(s32*)(arg0 + 0x100) = 0;
    void** arr3 = *(void***)(arg0 + 0x110);
    while (arr3 < *(void***)(arg0 + 0x110) + *(s32*)(arg0 + 0x10C)) {
        void* obj = *arr3;
        if (obj != 0) {
            ((SlotOneFn*)(*(char**)obj))[2](obj, 1);
        }
        arr3++;
    }
    *(s32*)(arg0 + 0x10C) = 0;
    void** arr4 = *(void***)(arg0 + 0x11C);
    while (arr4 < *(void***)(arg0 + 0x11C) + *(s32*)(arg0 + 0x118)) {
        void* obj = *arr4;
        if (obj != 0) {
            ((SlotOneFn*)(*(char**)obj))[2](obj, 1);
        }
        arr4++;
    }
    *(s32*)(arg0 + 0x118) = 0;
    void* temp124 = *(void**)(arg0 + 0x124);
    if (temp124 != 0) {
        if (temp124 != 0) {
            ((SlotOneFn*)(*(char**)temp124))[2](temp124, 1);
        }
        *(void**)(arg0 + 0x124) = 0;
    }
    char* made = (char*)fn_1_236D64(0x28, 0xD);
    *(s32*)(made + 4) = 0x28;
    void* var = made;
    if (var != 0) {
        var = fn_1_2ABEC8(made, arg2);
    }
    *(void**)(arg0 + 0x120) = var;
    fn_1_23A71C(lbl_1_bss_66474, *(void**)(arg0 + 0x120));
    u32 buf34[3];
    fn_1_252930(buf34, lbl_1_rodata_19A30, 0);
    fn_1_25585C(arg1, buf34);
    fn_1_2528AC(buf34, -1);
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    u32 buf28[3];
    fn_1_252930(buf28, lbl_1_rodata_19A3C, 0);
    fn_1_25585C(arg1, buf28);
    fn_1_2528AC(buf28, -1);
    s32 version;
    fn_1_255F44(arg1, &version);
    *(s32*)((char*)arg1 + 8) = version;
    u32 buf1C[3];
    fn_1_252930(buf1C, lbl_1_rodata_19A44, 0);
    fn_1_25585C(arg1, buf1C);
    fn_1_2528AC(buf1C, -1);
    fn_1_255EA8(arg1, (f32*)(arg0 + 0x130));
    fn_1_2559BC(arg1, arg0 + 0xE0);
    if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_19A6C) != 0) {
        char* madeD = (char*)fn_1_236D64(0x11C, 0x1A);
        *(s32*)(madeD + 4) = 0x11C;
        void* varD = madeD;
        if (varD != 0) {
            varD = fn_1_246260(madeD, arg0_);
        }
        *(void**)(arg0 + 0x124) = varD;
        fn_1_245940(*(void**)(arg0 + 0x124), arg1);
        fn_1_2559BC(arg1, arg0 + 0xE0);
    }
    while (fn_1_252604(arg0 + 0xE0, lbl_1_rodata_19A60) != 0) {
        u8 handled = 0;
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_19A50) != 0) {
            u8 sp8 = 0;
            fn_1_2557A8(arg1, &sp8);
            handled = 1;
            *(u8*)(arg0 + 0x128) = sp8;
        }
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_19A80) != 0) {
            char* madeS = (char*)fn_1_236D64(0x128, 0x1A);
            *(s32*)(madeS + 4) = 0x128;
            void* varS = madeS;
            if (varS != 0) {
                varS = fn_1_253CB4(madeS, arg0_);
            }
            void* sp14 = varS;
            fn_1_23A1C8(arg0 + 0xF0,
                        *(char**)(arg0 + 0xF8) + *(s32*)(arg0 + 0xF4) * 4,
                        1, &sp14);
            fn_1_2532EC(varS, arg1);
            fn_1_2AC118(*(void**)(arg0 + 0x120),
                        *(void**)((char*)varS + 0x124));
            handled = 1;
        }
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_19A90) != 0) {
            fn_1_2559BC(arg1, arg0 + 0xE0);
            if (lbl_1_bss_668DC == 0) {
                char* madeG = (char*)fn_1_236D64(0x14, 0x1A);
                *(s32*)(madeG + 4) = 0x14;
                void* varG = madeG;
                if (varG != 0) {
                    varG = fn_1_2483C0(madeG);
                }
                lbl_1_bss_668DC = varG;
            }
            void* tempG = fn_1_248328(lbl_1_bss_668DC, arg0 + 0xE0, arg0_);
            if (tempG == 0) {
                fn_1_2416E0(arg0_, lbl_1_rodata_19AA0, arg1,
                            lbl_1_rodata_19AB8);
            } else {
                void* sp10 = tempG;
                fn_1_23A1C8(arg0 + 0xFC,
                            *(char**)(arg0 + 0x104) +
                                *(s32*)(arg0 + 0x100) * 4,
                            1, &sp10);
                ((SlotArgFn*)(*(char**)tempG))[10](tempG, arg1);
            }
            handled = 1;
        }
        if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_19AC8) != 0) {
            char* madeM = (char*)fn_1_236D64(0x100, 0x1A);
            *(s32*)(madeM + 4) = 0x100;
            void* varM = madeM;
            if (varM != 0) {
                varM = fn_1_24B3B0(madeM, arg0_);
            }
            void* spC = varM;
            fn_1_23A1C8(arg0 + 0x114,
                        *(char**)(arg0 + 0x11C) + *(s32*)(arg0 + 0x118) * 4,
                        1, &spC);
            fn_1_24B1C8(varM, arg1);
            handled = 1;
        }
        if (handled == 0) {
            fn_1_2417DC(lbl_1_rodata_19ADC);
            break;
        }
        fn_1_2559BC(arg1, arg0 + 0xE0);
    }
    void** arr5 = *(void***)(arg0 + 0x110);
    while (arr5 < *(void***)(arg0 + 0x110) + *(s32*)(arg0 + 0x10C)) {
        void* obj = *arr5;
        ((SlotCFn*)(*(char**)obj))[3](obj);
        arr5++;
    }
}

extern "C" void* fn_1_255410(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_35484;
        void** arr1 = *(void***)(arg0 + 0xF8);
        while (arr1 < *(void***)(arg0 + 0xF8) + *(s32*)(arg0 + 0xF4)) {
            void* obj = *arr1;
            if (obj != 0) {
                ((SlotOneFn*)(*(char**)obj))[2](obj, 1);
            }
            arr1++;
        }
        void** arr2 = *(void***)(arg0 + 0x104);
        while (arr2 < *(void***)(arg0 + 0x104) + *(s32*)(arg0 + 0x100)) {
            void* obj = *arr2;
            if (obj != 0) {
                ((SlotOneFn*)(*(char**)obj))[2](obj, 1);
            }
            arr2++;
        }
        void** arr3 = *(void***)(arg0 + 0x110);
        while (arr3 < *(void***)(arg0 + 0x110) + *(s32*)(arg0 + 0x10C)) {
            void* obj = *arr3;
            if (obj != 0) {
                ((SlotOneFn*)(*(char**)obj))[2](obj, 1);
            }
            arr3++;
        }
        void** arr4 = *(void***)(arg0 + 0x11C);
        while (arr4 < *(void***)(arg0 + 0x11C) + *(s32*)(arg0 + 0x118)) {
            void* obj = *arr4;
            if (obj != 0) {
                ((SlotOneFn*)(*(char**)obj))[2](obj, 1);
            }
            arr4++;
        }
        void* temp124 = *(void**)(arg0 + 0x124);
        if (temp124 != 0) {
            if (temp124 != 0) {
                ((SlotOneFn*)(*(char**)temp124))[2](temp124, 1);
            }
            *(void**)(arg0 + 0x124) = 0;
        }
        if (lbl_1_bss_668DC != 0) {
            if (lbl_1_bss_668DC != 0) {
                ((SlotOneFn*)(*(char**)lbl_1_bss_668DC))[2](lbl_1_bss_668DC, 1);
            }
            lbl_1_bss_668DC = 0;
        }
        fn_1_253A20();
        fn_1_2500F8();
        fn_1_24F55C();
        fn_1_2431E8();
        if (arg0 + 0x114 != 0) {
            if (arg0 + 0x114 != 0) {
                if (arg0 + 0x114 != 0) {
                    if (arg0 + 0x114 != 0) {
                        if (*(void**)(arg0 + 0x11C) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x11C));
                        }
                    }
                }
            }
        }
        if (arg0 + 0x108 != 0) {
            if (arg0 + 0x108 != 0) {
                if (arg0 + 0x108 != 0) {
                    if (arg0 + 0x108 != 0) {
                        if (*(void**)(arg0 + 0x110) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x110));
                        }
                    }
                }
            }
        }
        if (arg0 + 0xFC != 0) {
            if (arg0 + 0xFC != 0) {
                if (arg0 + 0xFC != 0) {
                    if (arg0 + 0xFC != 0) {
                        if (*(void**)(arg0 + 0x104) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x104));
                        }
                    }
                }
            }
        }
        if (arg0 + 0xF0 != 0) {
            if (arg0 + 0xF0 != 0) {
                if (arg0 + 0xF0 != 0) {
                    if (arg0 + 0xF0 != 0) {
                        if (*(void**)(arg0 + 0xF8) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0xF8));
                        }
                    }
                }
            }
        }
        fn_1_241A70(arg0_, 0);
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(void**)(arg0 + 4), 0x1A);
        }
    }
    return arg0_;
}

extern "C" void* fn_1_2556C8(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_1_241B54(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_35484;
    *(void**)(arg0 + 0xF0) = 0;
    *(void**)(arg0 + 0xF4) = 0;
    *(void**)(arg0 + 0xF8) = 0;
    *(void**)(arg0 + 0xFC) = 0;
    *(void**)(arg0 + 0x100) = 0;
    *(void**)(arg0 + 0x104) = 0;
    *(void**)(arg0 + 0x108) = 0;
    *(void**)(arg0 + 0x10C) = 0;
    *(void**)(arg0 + 0x110) = 0;
    *(void**)(arg0 + 0x114) = 0;
    *(void**)(arg0 + 0x118) = 0;
    *(void**)(arg0 + 0x11C) = 0;
    fn_1_2419F0(arg0_);
    *(void**)(arg0 + 0x120) = 0;
    *(f32*)(arg0 + 0x130) = lbl_1_rodata_19B00;
    *(s32*)lbl_1_data_35480 += 1;
    *(u8*)(arg0 + 0x128) = 0;
    *(void**)(arg0 + 0x12C) = 0;
    *(void**)(arg0 + 0x124) = 0;
    return arg0_;
}
