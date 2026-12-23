// REL unit .text 0x24A180..0x24A698 region (through
// fn_1_24A698): fn_1_24A180 serializes the LimitedPointToPoint
// constraint (BEGIN_CONSTRAINT pair, TWO_BODIED from the
// F8 pointer, RIGID_BODY_A, LOCAL_POS_A/ROT_A via
// fn_1_2F20C8+fn_1_2F22B4, optional RIGID_BODY_B,
// LOCAL_POS_B/ROT_B, TWIST/PARALLEL/PERPENDICULAR limits,
// END_CONSTRAINT); fn_1_24A698 parses it back (>=0x532
// TWO_BODIED gate, fn_1_2531E4 bodies, fn_1_255B18 quats
// converted by fn_1_2F2114, alloc-first fn_1_25FA8C,
// field stores, fn_1_258F78). Arguments checked against
// the retail registers (return-chained fn_1_2561E8 self).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern void* lbl_1_bss_66474;
extern char lbl_1_rodata_18A70[];
extern char lbl_1_rodata_18A84[];
extern char lbl_1_rodata_18A98[];
extern char lbl_1_rodata_18AA4[];
extern char lbl_1_rodata_18AB4[];
extern char lbl_1_rodata_18AC0[];
extern char lbl_1_rodata_18ACC[];
extern char lbl_1_rodata_18ADC[];
extern char lbl_1_rodata_18AE8[];
extern char lbl_1_rodata_18AF4[];
extern char lbl_1_rodata_18B00[];
extern char lbl_1_rodata_18B0C[];
extern char lbl_1_rodata_18B1C[];
extern char lbl_1_rodata_18B2C[];
extern char lbl_1_rodata_18B40[];
extern char lbl_1_rodata_18B54[];
extern char lbl_1_rodata_18B64[];
extern char lbl_1_rodata_18B98[];

extern "C" {
void fn_1_24A180(void* arg0, void* arg1);
void fn_1_24A698(void* arg0, void* arg1);
void fn_1_252930(void* out, const char* str, int n, ...);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void fn_1_256AE4(void* self, u8 val);
void fn_1_256BC8(void* self, f32 val);
void fn_1_256920(void* self, void* vec);
void fn_1_256704(void* self, void* quat);
void fn_1_2F20C8(void* out, void* src);
void fn_1_2F22B4(void* out, void* src);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_25585C(void* a, void* b);
void fn_1_2557A8(void* a, u8* out);
void fn_1_255C2C(void* a, void* vec);
void fn_1_255B18(void* a, void* quat);
void fn_1_255EA8(void* a, f32* out);
void* fn_1_2531E4(void* a, void* b);
void fn_1_2417DC(const char* msg);
void fn_1_2F2114(void* out, void* quat);
void* fn_1_236D64(int size, int align);
void* fn_1_25FA8C(void* self, void* a, void* b);
void fn_1_258F78(void* arg0);
void fn_1_23A71C(void* list, void* obj);
}

extern "C" void fn_1_24A180(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u8 twoBodied = *(void**)(arg0 + 0xF8) != 0;
    u32 buf110[3];
    u32 buf104[3];
    fn_1_252930(buf110, lbl_1_rodata_18A84, 0);
    fn_1_252930(buf104, lbl_1_rodata_18A70, 0);
    void* p = fn_1_2561E8(arg1, buf110);
    p = fn_1_2561E8(p, buf104);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(buf104, -1);
    fn_1_2528AC(buf110, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) + 1;
    u32 bufF8[3];
    fn_1_252930(bufF8, lbl_1_rodata_18A98, 0);
    p = fn_1_2561E8(arg1, bufF8);
    fn_1_256AE4(p, twoBodied);
    fn_1_2528AC(bufF8, -1);
    fn_1_256A7C(arg1, 0);
    u32 bufEC[3];
    fn_1_252930(bufEC, lbl_1_rodata_18AA4, 0);
    p = fn_1_2561E8(arg1, bufEC);
    fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0xF4) + 0x14));
    fn_1_2528AC(bufEC, -1);
    fn_1_256A7C(arg1, 0);
    char* objFC = *(char**)(arg0 + 0xFC);
    u32 bufE0[3];
    fn_1_252930(bufE0, lbl_1_rodata_18AB4, 0);
    f32 vecA[4];
    vecA[0] = *(f32*)(objFC + 0x54);
    vecA[1] = *(f32*)(objFC + 0x58);
    vecA[2] = *(f32*)(objFC + 0x5C);
    p = fn_1_2561E8(arg1, bufE0);
    fn_1_256920(p, vecA);
    fn_1_2528AC(bufE0, -1);
    fn_1_256A7C(arg1, 0);
    u32 bufB8[3];
    fn_1_252930(bufB8, lbl_1_rodata_18AC0, 0);
    char quatTmpA[0x50];
    char quatA[0x20];
    fn_1_2F20C8(quatTmpA, objFC + 0x30);
    fn_1_2F22B4(quatA, quatTmpA);
    p = fn_1_2561E8(arg1, bufB8);
    fn_1_256704(p, quatA);
    fn_1_2528AC(bufB8, -1);
    fn_1_256A7C(arg1, 0);
    if (twoBodied != 0) {
        u32 bufAC[3];
        fn_1_252930(bufAC, lbl_1_rodata_18ACC, 0);
        p = fn_1_2561E8(arg1, bufAC);
        fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0xF8) + 0x14));
        fn_1_2528AC(bufAC, -1);
        fn_1_256A7C(arg1, 0);
    }
    u32 bufA0[3];
    fn_1_252930(bufA0, lbl_1_rodata_18ADC, 0);
    f32 vecB[4];
    vecB[0] = *(f32*)(objFC + 0x94);
    vecB[1] = *(f32*)(objFC + 0x98);
    vecB[2] = *(f32*)(objFC + 0x9C);
    p = fn_1_2561E8(arg1, bufA0);
    fn_1_256920(p, vecB);
    fn_1_2528AC(bufA0, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf84[3];
    fn_1_252930(buf84, lbl_1_rodata_18AE8, 0);
    char quatTmpB[0x50];
    char quatB[0x20];
    fn_1_2F20C8(quatTmpB, objFC + 0x70);
    fn_1_2F22B4(quatB, quatTmpB);
    p = fn_1_2561E8(arg1, buf84);
    fn_1_256704(p, quatB);
    fn_1_2528AC(buf84, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf78[3];
    fn_1_252930(buf78, lbl_1_rodata_18AF4, 0);
    p = fn_1_2561E8(arg1, buf78);
    fn_1_256BC8(p, *(f32*)(objFC + 0xB0));
    fn_1_2528AC(buf78, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf6C[3];
    fn_1_252930(buf6C, lbl_1_rodata_18B00, 0);
    p = fn_1_2561E8(arg1, buf6C);
    fn_1_256BC8(p, *(f32*)(objFC + 0xB4));
    fn_1_2528AC(buf6C, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf60[3];
    fn_1_252930(buf60, lbl_1_rodata_18B0C, 0);
    p = fn_1_2561E8(arg1, buf60);
    fn_1_256BC8(p, *(f32*)(objFC + 0xB8));
    fn_1_2528AC(buf60, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf54[3];
    fn_1_252930(buf54, lbl_1_rodata_18B1C, 0);
    p = fn_1_2561E8(arg1, buf54);
    fn_1_256BC8(p, *(f32*)(objFC + 0xBC));
    fn_1_2528AC(buf54, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf48[3];
    fn_1_252930(buf48, lbl_1_rodata_18B2C, 0);
    p = fn_1_2561E8(arg1, buf48);
    fn_1_256BC8(p, *(f32*)(objFC + 0xC0));
    fn_1_2528AC(buf48, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf3C[3];
    fn_1_252930(buf3C, lbl_1_rodata_18B40, 0);
    p = fn_1_2561E8(arg1, buf3C);
    fn_1_256BC8(p, *(f32*)(objFC + 0xC4));
    fn_1_2528AC(buf3C, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 buf30[3];
    fn_1_252930(buf30, lbl_1_rodata_18B54, 0);
    p = fn_1_2561E8(arg1, buf30);
    fn_1_2528AC(buf30, -1);
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_24A698(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u8 twoBodied = 1;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    if (*(s32*)((char*)arg1 + 8) >= 0x532) {
        u32 bufC8[3];
        fn_1_252930(bufC8, lbl_1_rodata_18A98, 0);
        fn_1_25585C(arg1, bufC8);
        fn_1_2528AC(bufC8, -1);
        fn_1_2557A8(arg1, &twoBodied);
    }
    u32 bufBC[3];
    fn_1_252930(bufBC, lbl_1_rodata_18AA4, 0);
    fn_1_25585C(arg1, bufBC);
    fn_1_2528AC(bufBC, -1);
    fn_1_255FD4(arg1, arg0 + 0x18);
    *(void**)(arg0 + 0xF4) =
        fn_1_2531E4(*(void**)(*(char**)(arg0 + 0xF0) + 0xF0), arg0 + 0x18);
    if (*(void**)(arg0 + 0xF4) == 0) {
        fn_1_2417DC(lbl_1_rodata_18B64);
    }
    u32 bufB0[3];
    fn_1_252930(bufB0, lbl_1_rodata_18AB4, 0);
    fn_1_25585C(arg1, bufB0);
    fn_1_2528AC(bufB0, -1);
    f32 posA[4];
    fn_1_255C2C(arg1, posA);
    u32 bufA4[3];
    fn_1_252930(bufA4, lbl_1_rodata_18AC0, 0);
    fn_1_25585C(arg1, bufA4);
    fn_1_2528AC(bufA4, -1);
    f32 quatA[4];
    fn_1_255B18(arg1, quatA);
    if (twoBodied != 0) {
        u32 buf98[3];
        fn_1_252930(buf98, lbl_1_rodata_18ACC, 0);
        fn_1_25585C(arg1, buf98);
        fn_1_2528AC(buf98, -1);
        fn_1_255FD4(arg1, arg0 + 0x18);
        *(void**)(arg0 + 0xF8) =
            fn_1_2531E4(*(void**)(*(char**)(arg0 + 0xF0) + 0xF0), arg0 + 0x18);
        if (*(void**)(arg0 + 0xF8) == 0) {
            fn_1_2417DC(lbl_1_rodata_18B98);
        }
    } else {
        *(void**)(arg0 + 0xF8) = 0;
    }
    u32 buf8C[3];
    fn_1_252930(buf8C, lbl_1_rodata_18ADC, 0);
    fn_1_25585C(arg1, buf8C);
    fn_1_2528AC(buf8C, -1);
    f32 posB[4];
    fn_1_255C2C(arg1, posB);
    u32 buf80[3];
    fn_1_252930(buf80, lbl_1_rodata_18AE8, 0);
    fn_1_25585C(arg1, buf80);
    fn_1_2528AC(buf80, -1);
    f32 quatB[4];
    fn_1_255B18(arg1, quatB);
    f32 twistMin, twistMax, parallelMin, parallelMax, perpMin, perpMax;
    u32 buf74[3];
    fn_1_252930(buf74, lbl_1_rodata_18AF4, 0);
    fn_1_25585C(arg1, buf74);
    fn_1_2528AC(buf74, -1);
    fn_1_255EA8(arg1, &twistMin);
    u32 buf68[3];
    fn_1_252930(buf68, lbl_1_rodata_18B00, 0);
    fn_1_25585C(arg1, buf68);
    fn_1_2528AC(buf68, -1);
    fn_1_255EA8(arg1, &twistMax);
    u32 buf5C[3];
    fn_1_252930(buf5C, lbl_1_rodata_18B0C, 0);
    fn_1_25585C(arg1, buf5C);
    fn_1_2528AC(buf5C, -1);
    fn_1_255EA8(arg1, &parallelMin);
    u32 buf50[3];
    fn_1_252930(buf50, lbl_1_rodata_18B1C, 0);
    fn_1_25585C(arg1, buf50);
    fn_1_2528AC(buf50, -1);
    fn_1_255EA8(arg1, &parallelMax);
    u32 buf44[3];
    fn_1_252930(buf44, lbl_1_rodata_18B2C, 0);
    fn_1_25585C(arg1, buf44);
    fn_1_2528AC(buf44, -1);
    fn_1_255EA8(arg1, &perpMin);
    u32 buf38[3];
    fn_1_252930(buf38, lbl_1_rodata_18B40, 0);
    fn_1_25585C(arg1, buf38);
    fn_1_2528AC(buf38, -1);
    fn_1_255EA8(arg1, &perpMax);
    f32 matA[9];
    fn_1_2F2114(matA, quatA);
    f32 matB[9];
    fn_1_2F2114(matB, quatB);
    if (twoBodied != 0) {
        char* made = (char*)fn_1_236D64(0xD0, 0x11);
        *(s32*)(made + 4) = 0xD0;
        void* res = made;
        if (made != 0) {
            res = fn_1_25FA8C(made,
                               *(void**)(*(char**)(arg0 + 0xF4) + 0x100),
                               *(void**)(*(char**)(arg0 + 0xF8) + 0x100));
        }
        *(void**)(arg0 + 0xFC) = res;
    } else {
        char* made = (char*)fn_1_236D64(0xD0, 0x11);
        *(s32*)(made + 4) = 0xD0;
        void* res = made;
        if (made != 0) {
            res = fn_1_25FA8C(made,
                               *(void**)(*(char**)(arg0 + 0xF4) + 0x100), 0);
        }
        *(void**)(arg0 + 0xFC) = res;
    }
    char* fc = *(char**)(arg0 + 0xFC);
    int i;
    for (i = 0; i < 9; i++) {
        *(f32*)(fc + 0x30 + i * 4) = matA[i];
    }
    *(f32*)(fc + 0x54) = posA[0];
    *(f32*)(fc + 0x58) = posA[1];
    *(f32*)(fc + 0x5C) = posA[2];
    for (i = 0; i < 9; i++) {
        *(f32*)(fc + 0x70 + i * 4) = matB[i];
    }
    *(f32*)(fc + 0x94) = posB[0];
    *(f32*)(fc + 0x98) = posB[1];
    *(f32*)(fc + 0x9C) = posB[2];
    *(f32*)(fc + 0xB0) = twistMin;
    *(f32*)(fc + 0xB4) = twistMax;
    *(f32*)(fc + 0xB8) = parallelMin;
    *(f32*)(fc + 0xBC) = parallelMax;
    *(f32*)(fc + 0xC0) = perpMin;
    *(f32*)(fc + 0xC4) = perpMax;
    fn_1_258F78(*(void**)(arg0 + 0xFC));
    fn_1_23A71C(lbl_1_bss_66474, *(void**)(arg0 + 0xFC));
    u32 buf2C[3];
    fn_1_252930(buf2C, lbl_1_rodata_18B54, 0);
    fn_1_25585C(arg1, buf2C);
    fn_1_2528AC(buf2C, -1);
}
