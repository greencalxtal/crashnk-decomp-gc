// REL unit .text 0x232664..0x232F94: fn_1_232664 is a deeper
// teardown chain (33E30 level, then the 363AC level);
// fn_1_2327BC/fn_1_23293C add/remove the registry items of
// lbl_1_bss_60E68 for a key in a word list at +0x1C;
// fn_1_232A94 tests mask overlap through fn_1_231854;
// fn_1_232BAC builds stack descriptors through fn_1_2332E0 and
// fn_1_232F08, registers through slot 0xC and writes the result
// vectors on success (its +0x3C float arrives in the ambient f31
// register in retail, taken here as a float parameter);
// fn_1_232E14 tears down the descriptor chain; fn_1_232F08
// initialises a descriptor.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed long s32;
typedef float f32;

extern char lbl_1_data_33DF8[];
extern char lbl_1_data_33E04[];
extern char lbl_1_data_33E14[];
extern char lbl_1_data_33E20[];
extern char lbl_1_data_33E30[];
extern char lbl_1_data_33E70[];
extern char lbl_1_data_33E84[];
extern char lbl_1_data_363AC[];
extern char lbl_1_data_3CF0[];
extern float lbl_1_rodata_17A80;
extern float lbl_1_rodata_17A84;
extern void* lbl_1_bss_60E68;

struct Vec8 {
    u32 cap;
    u32 size;
    u32* begin;
};

extern "C" {
void* fn_1_232664(void* arg0, s16 arg1);
void fn_1_2327BC(void* arg0, void* arg1);
void fn_1_23293C(void* arg0, void* arg1);
s32 fn_1_232A94(void* arg0, void* arg1);
s32 fn_1_232BAC(void* self, void* a4, void* a5, void* a6, void* a7, f32 fa, f32 fb, f32 fc, f32 fW);
void* fn_1_232E14(void* arg0, s16 arg1);
void* fn_1_232F08(void* arg0, void* arg1);
void fn_1_2A6B1C(void* self, int one);
void fn_1_2321F8(void* p, int zero);
void fn_1_236F64(void* p, void* size, int n);
void fn_1_236A84(void* listObj, s32 n, int elem);
s32 fn_1_231290(void* self, u32 key);
char* fn_1_23147C(void* self, u32 key, int index);
s32 fn_1_231854(void* self, int a, int b);
s32 fn_1_2A6C20(void* item, void* key);
void fn_1_231E50(Vec8* v, u32* pos, u32 n, u32* value);
void* fn_1_2330B0(void* arg0, void* arg1);
void* fn_1_2332E0(void* arg0, void* vecA, void* vecB, f32 f3v);
void* fn_1_97CE0(void* p);
}

static inline s32 findInWordList(char* list, void* key) {
    s32 count = *(s32*)(list + 0x20);
    s32 i = 0;
    s32 off = 0;
    while (count > 0) {
        if (*(void**)(*(char**)(list + 0x1C) + off) == key) {
            return i;
        }
        i++;
        off += 4;
        count--;
    }
    return -1;
}

static inline void slotC(char* sub) {
    ((void (**)(void*))*(void**)*(void**)(sub + 8))[0xC / 4](sub + 8);
}

extern "C" void* fn_1_232664(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_33E30;
        *(void**)(arg0 + 8) = lbl_1_data_33E30 + 0x14;
        ((void (**)(void*, void*))*(void**)*(void**)(arg0 + 8))[0xC / 4](arg0 + 8,
                                                                          lbl_1_data_33E30);
        *(s32*)(arg0 + 0x20) = 0;
        if (arg0 != 0) {
            *(void**)(arg0 + 0) = lbl_1_data_363AC;
            *(void**)(arg0 + 8) = lbl_1_data_363AC + 0x14;
            fn_1_2A6B1C(arg0 + 8, 1);
            slotC(arg0);
            if (arg0 + 0x1C != 0) {
                u32 cap = *(u32*)(arg0 + 0x24);
                if ((cap & 0x80000000) == 0) {
                    fn_1_236F64(*(void**)(arg0 + 0x1C), (void*)(cap * 4), 4);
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
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(void**)(arg0 + 4), 0x13);
        }
    }
    return arg0_;
}

extern "C" void fn_1_2327BC(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* global = lbl_1_bss_60E68;
    s32 n = fn_1_231290(global, (u32)arg1);
    s32 i = 0;
    while (i < n) {
        char* holder = fn_1_23147C(global, (u32)arg1, i);
        s32 j = 0;
        s32 off = 0;
        while (j < *(s32*)(holder + 0x28C)) {
            char* item = *(char**)(*(char**)(holder + 0x290) + off);
            if (findInWordList(arg0, item) == -1) {
                char* key = arg0 != 0 ? arg0 + 8 : (char*)0;
                if (fn_1_2A6C20(item, key) == 0) {
                    u32 local[2];
                    local[0] = (u32)key;
                    local[1] = 0;
                    fn_1_231E50((Vec8*)(item + 8),
                                (u32*)(*(char**)(item + 0x10) + *(s32*)(item + 0xC) * 8), 1,
                                local);
                }
                s32 count = *(s32*)(arg0 + 0x20);
                if (count == (s32)(*(u32*)(arg0 + 0x24) & 0x7FFFFFFF)) {
                    s32 grow = count != 0 ? count * 2 : 1;
                    fn_1_236A84(arg0 + 0x1C, grow, 4);
                }
                s32 oldCount = *(s32*)(arg0 + 0x20);
                *(s32*)(arg0 + 0x20) = oldCount + 1;
                *(void**)(*(char**)(arg0 + 0x1C) + oldCount * 4) = item;
            }
            j++;
            off += 4;
        }
        i++;
    }
}

extern "C" void fn_1_23293C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* global = lbl_1_bss_60E68;
    s32 n = fn_1_231290(global, (u32)arg1);
    s32 i = 0;
    while (i < n) {
        char* holder = fn_1_23147C(global, (u32)arg1, i);
        s32 j = 0;
        s32 off = 0;
        while (j < *(s32*)(holder + 0x28C)) {
            char* item = *(char**)(*(char**)(holder + 0x290) + off);
            s32 idx = findInWordList(arg0, item);
            s32 count = *(s32*)(arg0 + 0x20);
            if (idx >= 0 && idx < count) {
                char* key = arg0 != 0 ? arg0 + 8 : (char*)0;
                char* p = *(char**)(item + 0x10);
                while (p < *(char**)(item + 0x10) + *(s32*)(item + 0xC) * 8) {
                    if (*(void**)p == key) {
                        p = (char*)fn_1_97CE0(item + 8);
                    } else {
                        p += 8;
                    }
                }
                s32 newCount = *(s32*)(arg0 + 0x20) - 1;
                *(s32*)(arg0 + 0x20) = newCount;
                *(void**)(*(char**)(arg0 + 0x1C) + idx * 4) =
                    *(void**)(*(char**)(arg0 + 0x1C) + newCount * 4);
            }
            j++;
            off += 4;
        }
        i++;
    }
}

extern "C" s32 fn_1_232A94(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    u32 maskA = *(u32*)(arg0 + 0x58);
    u32 maskB = *(u32*)(arg1 + 0x54);
    u8 found = 0;
    if (maskA == 0 || maskB == 0) {
        found = 1;
    } else {
        s32 i = 0;
        while (i < 0x20 && found == 0) {
            if ((maskA & (1u << i)) != 0) {
                s32 j = 0;
                while (j < 0x20) {
                    if ((maskB & (1u << j)) != 0 &&
                        fn_1_231854(lbl_1_bss_60E68, i + 1, j + 1) != 0) {
                        found = 1;
                        break;
                    }
                    j++;
                }
            }
            i++;
        }
    }
    if (found == 0) {
        return 1;
    }
    u32 word5C = *(u32*)(arg0 + 0x5C);
    u32 word1D0 = *(u32*)(arg1 + 0x1D0);
    u8 hit;
    if (word5C == 0 || word1D0 == 0) {
        hit = 1;
    } else {
        hit = (word5C & (1u << word1D0)) != 0 ? 1 : 0;
    }
    if (hit == 0) {
        return 1;
    }
    return 0;
}

static inline void teardownStack(unsigned char* localA, unsigned char* localB) {
    *(void**)(localB + 0) = lbl_1_data_33E20;
    *(void**)(localB + 0x120) = lbl_1_data_33E14;
    *(void**)(localB + 0x120) = lbl_1_data_3CF0;
    *(void**)(localB + 0) = lbl_1_data_33E04;
    *(void**)(localB + 0x90) = lbl_1_data_33DF8;
    *(void**)(localB + 0x90) = lbl_1_data_3CF0;
    *(void**)(localB + 0x10) = lbl_1_data_33DF8;
    *(void**)(localB + 0x10) = lbl_1_data_3CF0;
    *(void**)(localA + 0) = lbl_1_data_33DF8;
    *(void**)(localB + 0) = lbl_1_data_3CF0;
    *(void**)(localA + 0) = lbl_1_data_3CF0;
}

extern "C" s32 fn_1_232BAC(void* self_, void* a4, void* a5, void* a6, void* a7, f32 fa, f32 fb, f32 fc, f32 fW) {
    char* self = (char*)self_;
    (void)fa;
    (void)fb;
    unsigned char localA[0x80];
    unsigned char localB[0x180];
    fn_1_2332E0(localA, a4, a5, fc);
    fn_1_232F08(localB, localA);
    *(void**)(self + 0x58) = a6;
    *(void**)(self + 0x5C) = a7;
    s32 ok = ((s32 (**)(void*, void*))*(void**)self)[0xC / 4](self_, localB);
    if ((ok & 0xFF) == 0) {
        teardownStack(localA, localB);
        return 0;
    }
    f32 scale = *(f32*)(localB + 0x128);
    *(f32*)(self + 0x30) = *(f32*)(localA + 0x10) + scale * *(f32*)(localA + 0x40);
    *(f32*)(self + 0x34) = *(f32*)(localA + 0x14) + scale * *(f32*)(localA + 0x44);
    *(f32*)(self + 0x38) = *(f32*)(localA + 0x18) + scale * *(f32*)(localA + 0x48);
    *(f32*)(self + 0x3C) = fW;
    *(f32*)(self + 0x40) = *(f32*)(localB + 0x130);
    *(f32*)(self + 0x44) = *(f32*)(localB + 0x134);
    *(f32*)(self + 0x48) = *(f32*)(localB + 0x138);
    *(f32*)(self + 0x4C) = *(f32*)(localB + 0x13C);
    *(f32*)(self + 0x50) = scale;
    *(void**)(self + 0x54) = *(void**)(*(void**)(localB + 0x140));
    teardownStack(localA, localB);
    return 1;
}

extern "C" void* fn_1_232E14(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_33E20;
        *(void**)(arg0 + 0x120) = lbl_1_data_33E14;
        *(void**)(arg0 + 0x120) = lbl_1_data_3CF0;
        *(void**)(arg0 + 0) = lbl_1_data_33E04;
        *(void**)(arg0 + 0x90) = lbl_1_data_33DF8;
        *(void**)(arg0 + 0x90) = lbl_1_data_3CF0;
        *(void**)(arg0 + 0x10) = lbl_1_data_33DF8;
        *(void**)(arg0 + 0x10) = lbl_1_data_3CF0;
        *(void**)(arg0 + 0) = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(void**)(arg0 + 4), 0x13);
        }
    }
    return arg0_;
}

extern "C" void* fn_1_232F08(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_2330B0(arg0_, arg1);
    *(void**)(arg0 + 0) = lbl_1_data_33E20;
    *(void**)(arg0 + 0x120) = lbl_1_data_3CF0;
    *(void**)(arg0 + 0x120) = lbl_1_data_33E14;
    *(f32*)(arg0 + 0x128) = lbl_1_rodata_17A80;
    *(f32*)(arg0 + 0x130) = lbl_1_rodata_17A80;
    *(f32*)(arg0 + 0x134) = lbl_1_rodata_17A80;
    *(f32*)(arg0 + 0x138) = lbl_1_rodata_17A80;
    *(s32*)(arg0 + 0x140) = 0;
    *(f32*)(arg0 + 0x144) = lbl_1_rodata_17A84;
    *(s32*)(arg0 + 0x148) = -1;
    return arg0_;
}
