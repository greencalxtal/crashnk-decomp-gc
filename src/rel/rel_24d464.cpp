// REL unit .text 0x24D464..0x24DA3C region (through
// fn_1_24DA3C): fn_1_24D464 serializes the Ragdoll
// constraint (reference-body matrix from *(F4+0x100)
// +0xE0 or identity from rodata 18E48/18E4C, WORLD_PIVOT_POINT
// matrix-transformed from FC+0x54 (vec[3] is retail
// ambient f0 — uninitialized local here), TWO_BODIED,
// RIGID_BODY_REFERENCE/ATTACHED, TWIST/PLANE axes via
// fn_1_2F1D44 (src vec[3] also ambient), six limits via
// chained fn_1_256BC8, END_CONSTRAINT);
// fn_1_24DA3C parses it back (>=0x532 TWO_BODIED gate,
// fn_1_2531E4 bodies with messages, alloc-first
// fn_1_260124, fn_1_2601DC 7-arg setup, fn_1_258F78).
// Arguments checked against the retail registers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern void* lbl_1_bss_66474;
extern f32 lbl_1_rodata_18E48;
extern f32 lbl_1_rodata_18E4C;
extern char lbl_1_rodata_18E40[];
extern char lbl_1_rodata_18E50[];
extern char lbl_1_rodata_18E64[];
extern char lbl_1_rodata_18E70[];
extern char lbl_1_rodata_18E88[];
extern char lbl_1_rodata_18E9C[];
extern char lbl_1_rodata_18EB0[];
extern char lbl_1_rodata_18EBC[];
extern char lbl_1_rodata_18EC8[];
extern char lbl_1_rodata_18ED4[];
extern char lbl_1_rodata_18EE0[];
extern char lbl_1_rodata_18EEC[];
extern char lbl_1_rodata_18EF8[];
extern char lbl_1_rodata_18F04[];
extern char lbl_1_rodata_18F10[];
extern char lbl_1_rodata_18F20[];
extern char lbl_1_rodata_18F54[];

extern "C" {
void fn_1_24D464(void* arg0, void* arg1);
void fn_1_24DA3C(void* arg0, void* arg1);
void fn_1_252930(void* out, const char* str, int n, ...);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void fn_1_256AE4(void* self, u8 val);
void* fn_1_256BC8(void* self, f32 val);
void fn_1_256920(void* self, void* vec);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_25585C(void* a, void* b);
void fn_1_2557A8(void* a, u8* out);
void fn_1_255C2C(void* a, void* vec);
void fn_1_255EA8(void* a, f32* out);
void* fn_1_2531E4(void* a, void* b);
void fn_1_2417DC(const char* msg);
void fn_1_2F1D44(void* out, void* mat, void* src);
void* fn_1_236D64(int size, int align);
void* fn_1_260124(void* self, void* a, void* b);
void fn_1_2601DC(void* self, void* pivot, void* twistAxis, void* planeAxis,
                 void* twistPair, void* conePair, void* planePair);
void fn_1_258F78(void* arg0);
void fn_1_23A71C(void* list, void* obj);
}

extern "C" void fn_1_24D464(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u8 twoBodied = *(void**)(arg0 + 0xF4) != 0;
    f32 mat[12];
    if (twoBodied != 0) {
        char* src = *(char**)(*(char**)(arg0 + 0xF4) + 0x100);
        mat[0] = *(f32*)(src + 0xE0);
        mat[1] = *(f32*)(src + 0xE4);
        mat[2] = *(f32*)(src + 0xE8);
        mat[3] = *(f32*)(src + 0xEC);
        mat[4] = *(f32*)(src + 0xF0);
        mat[5] = *(f32*)(src + 0xF4);
        mat[6] = *(f32*)(src + 0xF8);
        mat[7] = *(f32*)(src + 0xFC);
        mat[8] = *(f32*)(src + 0x100);
        mat[9] = *(f32*)(src + 0x104);
        mat[10] = *(f32*)(src + 0x108);
        mat[11] = *(f32*)(src + 0x10C);
    } else {
        mat[0] = lbl_1_rodata_18E48;
        mat[1] = lbl_1_rodata_18E4C;
        mat[2] = lbl_1_rodata_18E4C;
        mat[3] = lbl_1_rodata_18E4C;
        mat[4] = lbl_1_rodata_18E48;
        mat[5] = lbl_1_rodata_18E4C;
        mat[6] = lbl_1_rodata_18E4C;
        mat[7] = lbl_1_rodata_18E4C;
        mat[8] = lbl_1_rodata_18E48;
        mat[9] = lbl_1_rodata_18E4C;
        mat[10] = lbl_1_rodata_18E4C;
        mat[11] = lbl_1_rodata_18E4C;
    }
    char* objFC = *(char**)(arg0 + 0xFC);
    f32 px = *(f32*)(objFC + 0x54);
    f32 py = *(f32*)(objFC + 0x58);
    f32 pz = *(f32*)(objFC + 0x5C);
    f32 ambient0;
    f32 pivot[4];
    pivot[0] = (mat[6] * pz + (mat[0] * px + mat[3] * py)) + mat[9];
    pivot[1] = (mat[7] * pz + (mat[1] * px + mat[4] * py)) + mat[10];
    pivot[2] = (mat[8] * pz + (mat[2] * px + mat[5] * py)) + mat[11];
    pivot[3] = ambient0;
    u32 buf128[3];
    u32 buf11C[3];
    fn_1_252930(buf128, lbl_1_rodata_18E50, 0);
    fn_1_252930(buf11C, lbl_1_rodata_18E40, 0);
    void* p = fn_1_2561E8(arg1, buf128);
    p = fn_1_2561E8(p, buf11C);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(buf11C, -1);
    fn_1_2528AC(buf128, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) + 1;
    u32 buf110[3];
    fn_1_252930(buf110, lbl_1_rodata_18E64, 0);
    p = fn_1_2561E8(arg1, buf110);
    fn_1_256AE4(p, twoBodied);
    fn_1_2528AC(buf110, -1);
    fn_1_256A7C(arg1, 0);
    if (twoBodied != 0) {
        u32 buf104[3];
        fn_1_252930(buf104, lbl_1_rodata_18E70, 0);
        p = fn_1_2561E8(arg1, buf104);
        fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0xF4) + 0x14));
        fn_1_2528AC(buf104, -1);
        fn_1_256A7C(arg1, 0);
    }
    u32 bufF8[3];
    fn_1_252930(bufF8, lbl_1_rodata_18E88, 0);
    p = fn_1_2561E8(arg1, bufF8);
    fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0xF8) + 0x14));
    fn_1_2528AC(bufF8, -1);
    fn_1_256A7C(arg1, 0);
    u32 bufEC[3];
    fn_1_252930(bufEC, lbl_1_rodata_18E9C, 0);
    p = fn_1_2561E8(arg1, bufEC);
    fn_1_256920(p, pivot);
    fn_1_2528AC(bufEC, -1);
    fn_1_256A7C(arg1, 0);
    u32 bufE0[3];
    fn_1_252930(bufE0, lbl_1_rodata_18EB0, 0);
    f32 twistSrc[4];
    twistSrc[0] = *(f32*)(objFC + 0x30);
    twistSrc[1] = *(f32*)(objFC + 0x34);
    twistSrc[2] = *(f32*)(objFC + 0x38);
    twistSrc[3] = ambient0;
    f32 twistDir[4];
    fn_1_2F1D44(twistDir, mat, twistSrc);
    p = fn_1_2561E8(arg1, bufE0);
    fn_1_256920(p, twistDir);
    fn_1_2528AC(bufE0, -1);
    fn_1_256A7C(arg1, 0);
    u32 bufB0[3];
    fn_1_252930(bufB0, lbl_1_rodata_18EBC, 0);
    f32 planeSrc[4];
    planeSrc[0] = *(f32*)(objFC + 0x48);
    planeSrc[1] = *(f32*)(objFC + 0x4C);
    planeSrc[2] = *(f32*)(objFC + 0x50);
    planeSrc[3] = ambient0;
    f32 planeDir[4];
    fn_1_2F1D44(planeDir, mat, planeSrc);
    p = fn_1_2561E8(arg1, bufB0);
    fn_1_256920(p, planeDir);
    fn_1_2528AC(bufB0, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf78[3];
    fn_1_252930(buf78, lbl_1_rodata_18EC8, 0);
    p = fn_1_2561E8(arg1, buf78);
    fn_1_256BC8(p, *(f32*)(objFC + 0xB4));
    fn_1_2528AC(buf78, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf6C[3];
    fn_1_252930(buf6C, lbl_1_rodata_18ED4, 0);
    p = fn_1_2561E8(arg1, buf6C);
    fn_1_256BC8(p, *(f32*)(objFC + 0xB8));
    fn_1_2528AC(buf6C, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf60[3];
    fn_1_252930(buf60, lbl_1_rodata_18EE0, 0);
    p = fn_1_2561E8(arg1, buf60);
    fn_1_256BC8(p, *(f32*)(objFC + 0xCC));
    fn_1_2528AC(buf60, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf54[3];
    fn_1_252930(buf54, lbl_1_rodata_18EEC, 0);
    p = fn_1_2561E8(arg1, buf54);
    fn_1_256BC8(p, *(f32*)(objFC + 0xD0));
    fn_1_2528AC(buf54, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf48[3];
    fn_1_252930(buf48, lbl_1_rodata_18EF8, 0);
    p = fn_1_2561E8(arg1, buf48);
    fn_1_256BC8(p, *(f32*)(objFC + 0xE4));
    fn_1_2528AC(buf48, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf3C[3];
    fn_1_252930(buf3C, lbl_1_rodata_18F04, 0);
    p = fn_1_2561E8(arg1, buf3C);
    fn_1_256BC8(p, *(f32*)(objFC + 0xE8));
    fn_1_2528AC(buf3C, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 buf30[3];
    fn_1_252930(buf30, lbl_1_rodata_18F10, 0);
    p = fn_1_2561E8(arg1, buf30);
    fn_1_2528AC(buf30, -1);
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_24DA3C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u8 twoBodied = 1;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    if (*(s32*)((char*)arg1 + 8) >= 0x532) {
        u32 bufD4[3];
        fn_1_252930(bufD4, lbl_1_rodata_18E64, 0);
        fn_1_25585C(arg1, bufD4);
        fn_1_2528AC(bufD4, -1);
        fn_1_2557A8(arg1, &twoBodied);
    }
    if (twoBodied != 0) {
        u32 bufC8[3];
        fn_1_252930(bufC8, lbl_1_rodata_18E70, 0);
        fn_1_25585C(arg1, bufC8);
        fn_1_2528AC(bufC8, -1);
        fn_1_255FD4(arg1, arg0 + 0x18);
        *(void**)(arg0 + 0xF4) =
            fn_1_2531E4(*(void**)(*(char**)(arg0 + 0xF0) + 0xF0), arg0 + 0x18);
        if (*(void**)(arg0 + 0xF4) == 0) {
            fn_1_2417DC(lbl_1_rodata_18F20);
        }
    }
    u32 bufBC[3];
    fn_1_252930(bufBC, lbl_1_rodata_18E88, 0);
    fn_1_25585C(arg1, bufBC);
    fn_1_2528AC(bufBC, -1);
    fn_1_255FD4(arg1, arg0 + 0x18);
    *(void**)(arg0 + 0xF8) =
        fn_1_2531E4(*(void**)(*(char**)(arg0 + 0xF0) + 0xF0), arg0 + 0x18);
    if (*(void**)(arg0 + 0xF8) == 0) {
        fn_1_2417DC(lbl_1_rodata_18F54);
    }
    u32 bufB0[3];
    fn_1_252930(bufB0, lbl_1_rodata_18E9C, 0);
    fn_1_25585C(arg1, bufB0);
    fn_1_2528AC(bufB0, -1);
    f32 pivot[4];
    fn_1_255C2C(arg1, pivot);
    u32 bufA4[3];
    fn_1_252930(bufA4, lbl_1_rodata_18EB0, 0);
    fn_1_25585C(arg1, bufA4);
    fn_1_2528AC(bufA4, -1);
    f32 twistAxis[4];
    fn_1_255C2C(arg1, twistAxis);
    u32 buf98[3];
    fn_1_252930(buf98, lbl_1_rodata_18EBC, 0);
    fn_1_25585C(arg1, buf98);
    fn_1_2528AC(buf98, -1);
    f32 planeAxis[4];
    fn_1_255C2C(arg1, planeAxis);
    f32 twistMin, twistMax, coneMin, coneMax, planeMin, planeMax;
    u32 buf8C[3];
    fn_1_252930(buf8C, lbl_1_rodata_18EC8, 0);
    fn_1_25585C(arg1, buf8C);
    fn_1_2528AC(buf8C, -1);
    fn_1_255EA8(arg1, &twistMin);
    u32 buf80[3];
    fn_1_252930(buf80, lbl_1_rodata_18ED4, 0);
    fn_1_25585C(arg1, buf80);
    fn_1_2528AC(buf80, -1);
    fn_1_255EA8(arg1, &twistMax);
    u32 buf74[3];
    fn_1_252930(buf74, lbl_1_rodata_18EE0, 0);
    fn_1_25585C(arg1, buf74);
    fn_1_2528AC(buf74, -1);
    fn_1_255EA8(arg1, &coneMin);
    u32 buf68[3];
    fn_1_252930(buf68, lbl_1_rodata_18EEC, 0);
    fn_1_25585C(arg1, buf68);
    fn_1_2528AC(buf68, -1);
    fn_1_255EA8(arg1, &coneMax);
    u32 buf5C[3];
    fn_1_252930(buf5C, lbl_1_rodata_18EF8, 0);
    fn_1_25585C(arg1, buf5C);
    fn_1_2528AC(buf5C, -1);
    fn_1_255EA8(arg1, &planeMin);
    u32 buf50[3];
    fn_1_252930(buf50, lbl_1_rodata_18F04, 0);
    fn_1_25585C(arg1, buf50);
    fn_1_2528AC(buf50, -1);
    fn_1_255EA8(arg1, &planeMax);
    f32 twistPair[2];
    twistPair[0] = twistMin;
    twistPair[1] = twistMax;
    f32 conePair[2];
    conePair[0] = coneMin;
    conePair[1] = coneMax;
    f32 planePair[2];
    planePair[0] = planeMin;
    planePair[1] = planeMax;
    if (twoBodied != 0) {
        char* made = (char*)fn_1_236D64(0x100, 0x11);
        *(s32*)(made + 4) = 0x100;
        void* res = made;
        if (made != 0) {
            res = fn_1_260124(made,
                               *(void**)(*(char**)(arg0 + 0xF4) + 0x100),
                               *(void**)(*(char**)(arg0 + 0xF8) + 0x100));
        }
        *(void**)(arg0 + 0xFC) = res;
    } else {
        char* made = (char*)fn_1_236D64(0x100, 0x11);
        *(s32*)(made + 4) = 0x100;
        void* res = made;
        if (made != 0) {
            res = fn_1_260124(made, 0,
                               *(void**)(*(char**)(arg0 + 0xF8) + 0x100));
        }
        *(void**)(arg0 + 0xFC) = res;
    }
    fn_1_2601DC(*(void**)(arg0 + 0xFC), pivot, twistAxis, planeAxis,
                twistPair, conePair, planePair);
    fn_1_258F78(*(void**)(arg0 + 0xFC));
    fn_1_23A71C(lbl_1_bss_66474, *(void**)(arg0 + 0xFC));
    u32 buf44[3];
    fn_1_252930(buf44, lbl_1_rodata_18F10, 0);
    fn_1_25585C(arg1, buf44);
    fn_1_2528AC(buf44, -1);
}
