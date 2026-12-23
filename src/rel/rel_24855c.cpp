// REL unit .text 0x24855C..0x2489D0 region (through
// fn_1_2489D0): fn_1_24855C serializes the Hinge constraint
// (BEGIN_CONSTRAINT/Hinge pair, TWO_BODIED, RIGID_BODY_A/B,
// WORLD_HINGE_POS matrix-transformed point, WORLD_HINGE_DIR
// via fn_1_2F1D44, IS_LIMITED + limit angles/friction,
// END_CONSTRAINT); fn_1_2489D0 parses it back (version
// gates >=0x532 for TWO_BODIED, fn_1_2531E4 bodies,
// fn_1_25B7A4 alloc, fn_1_25B8AC setup, limited field
// stores, fn_1_258F78). Arguments checked against the
// retail registers (return-chained fn_1_2561E8 self).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern void* lbl_1_bss_66474;
extern float lbl_1_rodata_18980;
extern float lbl_1_rodata_18984;
extern char lbl_1_rodata_18868[];
extern char lbl_1_rodata_18870[];
extern char lbl_1_rodata_18884[];
extern char lbl_1_rodata_18890[];
extern char lbl_1_rodata_188A0[];
extern char lbl_1_rodata_188B0[];
extern char lbl_1_rodata_188C0[];
extern char lbl_1_rodata_188D0[];
extern char lbl_1_rodata_188DC[];
extern char lbl_1_rodata_188EC[];
extern char lbl_1_rodata_188FC[];
extern char lbl_1_rodata_1890C[];
extern char lbl_1_rodata_1891C[];
extern char lbl_1_rodata_18950[];

extern "C" {
void fn_1_24855C(void* arg0, void* arg1);
void fn_1_2489D0(void* arg0, void* arg1);
void fn_1_252930(void* out, const char* str, int n, ...);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void fn_1_256BC8(void* self, f32 val);
void fn_1_256AE4(void* self, s32 val);
void fn_1_256920(void* self, void* vec);
void fn_1_2F1D44(void* out, void* mat, void* src);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_25585C(void* a, void* b);
void fn_1_2559BC(void* a, void* b);
u8 fn_1_2526B8(void* a, void* b);
void fn_1_2417DC(void* msg);
void fn_1_2557A8(void* a, u8* out);
void fn_1_255C2C(void* a, void* vec);
void fn_1_255EA8(void* a, f32* out);
void* fn_1_2531E4(void* a, void* b);
void* fn_1_236D64(int size, int align);
void* fn_1_25B7A4(void* self, void* a, void* b);
void fn_1_25B8AC(void* self, void* pos, void* dir);
void fn_1_258F78(void* arg0);
void fn_1_23A71C(void* list, void* obj);
}

extern "C" void fn_1_24855C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* temp_r7 = *(void**)(arg0 + 0xF8);
    char* temp_r6 = *(char**)(*(char**)(arg0 + 0xF4) + 0x100);
    f32 mat[12];
    mat[0] = *(f32*)(temp_r6 + 0xE0);
    mat[1] = *(f32*)(temp_r6 + 0xE4);
    mat[2] = *(f32*)(temp_r6 + 0xE8);
    mat[3] = *(f32*)(temp_r6 + 0xEC);
    mat[4] = *(f32*)(temp_r6 + 0xF0);
    mat[5] = *(f32*)(temp_r6 + 0xF4);
    mat[6] = *(f32*)(temp_r6 + 0xF8);
    mat[7] = *(f32*)(temp_r6 + 0xFC);
    mat[8] = *(f32*)(temp_r6 + 0x100);
    mat[9] = *(f32*)(temp_r6 + 0x104);
    mat[10] = *(f32*)(temp_r6 + 0x108);
    mat[11] = *(f32*)(temp_r6 + 0x10C);
    u8 temp_r29 = temp_r7 != 0;
    char* objFC = *(char**)(arg0 + 0xFC);
    f32 vx = *(f32*)(objFC + 0x30);
    f32 vy = *(f32*)(objFC + 0x34);
    f32 vz = *(f32*)(objFC + 0x38);
    f32 vecC0[4];
    vecC0[0] = (mat[6] * vz + (mat[0] * vx + mat[3] * vy)) + mat[9];
    vecC0[1] = (mat[7] * vz + (mat[1] * vx + mat[4] * vy)) + mat[10];
    vecC0[2] = (mat[8] * vz + (mat[2] * vx + mat[5] * vy)) + mat[11];
    u32 bufA8[3];
    u32 buf9C[3];
    fn_1_252930(bufA8, lbl_1_rodata_18870, 0);
    fn_1_252930(buf9C, lbl_1_rodata_18868, 0);
    void* p = fn_1_2561E8(arg1, bufA8);
    p = fn_1_2561E8(p, buf9C);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(buf9C, -1);
    fn_1_2528AC(bufA8, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) + 1;
    u32 buf90[3];
    fn_1_252930(buf90, lbl_1_rodata_18884, 0);
    p = fn_1_2561E8(arg1, buf90);
    fn_1_256AE4(p, temp_r29);
    fn_1_2528AC(buf90, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf84[3];
    fn_1_252930(buf84, lbl_1_rodata_18890, 0);
    p = fn_1_2561E8(arg1, buf84);
    fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0xF4) + 0x14));
    fn_1_2528AC(buf84, -1);
    fn_1_256A7C(arg1, 0);
    if (temp_r29 != 0) {
        u32 buf78[3];
        fn_1_252930(buf78, lbl_1_rodata_188A0, 0);
        p = fn_1_2561E8(arg1, buf78);
        fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0xF8) + 0x14));
        fn_1_2528AC(buf78, -1);
        fn_1_256A7C(arg1, 0);
    }
    u32 buf6C[3];
    fn_1_252930(buf6C, lbl_1_rodata_188B0, 0);
    p = fn_1_2561E8(arg1, buf6C);
    fn_1_256920(p, vecC0);
    fn_1_2528AC(buf6C, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf60[3];
    fn_1_252930(buf60, lbl_1_rodata_188C0, 0);
    char dirVec[16];
    fn_1_2F1D44(dirVec, mat, objFC + 0x50);
    p = fn_1_2561E8(arg1, buf60);
    fn_1_256920(p, dirVec);
    fn_1_2528AC(buf60, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf40[3];
    fn_1_252930(buf40, lbl_1_rodata_188D0, 0);
    p = fn_1_2561E8(arg1, buf40);
    fn_1_256AE4(p, *(u8*)(*(char**)(arg0 + 0xFC) + 0x90));
    fn_1_2528AC(buf40, -1);
    fn_1_256A7C(arg1, 0);
    if (*(u8*)((char*)*(void**)(arg0 + 0xFC) + 0x90) != 0) {
        u32 buf34[3];
        fn_1_252930(buf34, lbl_1_rodata_188DC, 0);
        p = fn_1_2561E8(arg1, buf34);
        fn_1_256BC8(p, *(f32*)((char*)*(void**)(arg0 + 0xFC) + 0x94));
        fn_1_2528AC(buf34, -1);
        fn_1_256A7C(arg1, 0);
        u32 buf28[3];
        fn_1_252930(buf28, lbl_1_rodata_188EC, 0);
        p = fn_1_2561E8(arg1, buf28);
        fn_1_256BC8(p, *(f32*)((char*)*(void**)(arg0 + 0xFC) + 0x98));
        fn_1_2528AC(buf28, -1);
        fn_1_256A7C(arg1, 0);
        u32 buf1C[3];
        fn_1_252930(buf1C, lbl_1_rodata_188FC, 0);
        p = fn_1_2561E8(arg1, buf1C);
        fn_1_256BC8(p, *(f32*)((char*)*(void**)(arg0 + 0xFC) + 0xA0));
        fn_1_2528AC(buf1C, -1);
        fn_1_256A7C(arg1, 0);
    }
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 buf10[3];
    fn_1_252930(buf10, lbl_1_rodata_1890C, 0);
    fn_1_2561E8(arg1, buf10);
    fn_1_2528AC(buf10, -1);
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_2489D0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u8 twoBodied = 1;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    if (*(s32*)((char*)arg1 + 8) >= 0x532) {
        u32 buf8C[3];
        fn_1_252930(buf8C, lbl_1_rodata_18884, 0);
        fn_1_25585C(arg1, buf8C);
        fn_1_2528AC(buf8C, -1);
        fn_1_2557A8(arg1, &twoBodied);
    }
    u32 buf80[3];
    fn_1_252930(buf80, lbl_1_rodata_18890, 0);
    fn_1_25585C(arg1, buf80);
    fn_1_2528AC(buf80, -1);
    fn_1_255FD4(arg1, arg0 + 0x18);
    *(void**)(arg0 + 0xF4) =
        fn_1_2531E4(*(void**)(*(char**)(arg0 + 0xF0) + 0xF0), arg0 + 0x18);
    if (*(void**)(arg0 + 0xF4) == 0) {
        fn_1_2417DC(lbl_1_rodata_1891C);
    }
    if (twoBodied != 0) {
        u32 buf74[3];
        fn_1_252930(buf74, lbl_1_rodata_188A0, 0);
        fn_1_25585C(arg1, buf74);
        fn_1_2528AC(buf74, -1);
        fn_1_255FD4(arg1, arg0 + 0x18);
        *(void**)(arg0 + 0xF8) =
            fn_1_2531E4(*(void**)(*(char**)(arg0 + 0xF0) + 0xF0), arg0 + 0x18);
        if (*(void**)(arg0 + 0xF8) == 0) {
            fn_1_2417DC(lbl_1_rodata_18950);
        }
    }
    u32 buf68[3];
    fn_1_252930(buf68, lbl_1_rodata_188B0, 0);
    fn_1_25585C(arg1, buf68);
    fn_1_2528AC(buf68, -1);
    char posVec[16];
    fn_1_255C2C(arg1, posVec);
    u32 buf5C[3];
    fn_1_252930(buf5C, lbl_1_rodata_188C0, 0);
    fn_1_25585C(arg1, buf5C);
    fn_1_2528AC(buf5C, -1);
    char dirVec[16];
    fn_1_255C2C(arg1, dirVec);
    u32 buf50[3];
    fn_1_252930(buf50, lbl_1_rodata_188D0, 0);
    fn_1_25585C(arg1, buf50);
    fn_1_2528AC(buf50, -1);
    u8 isLimited;
    fn_1_2557A8(arg1, &isLimited);
    f32 limitMin = 0.0f;
    f32 limitMax = 0.0f;
    f32 limitFriction = 0.0f;
    if (isLimited != 0) {
        u32 buf44[3];
        fn_1_252930(buf44, lbl_1_rodata_188DC, 0);
        fn_1_25585C(arg1, buf44);
        fn_1_2528AC(buf44, -1);
        fn_1_255EA8(arg1, &limitMin);
        u32 buf38[3];
        fn_1_252930(buf38, lbl_1_rodata_188EC, 0);
        fn_1_25585C(arg1, buf38);
        fn_1_2528AC(buf38, -1);
        fn_1_255EA8(arg1, &limitMax);
        u32 buf2C[3];
        fn_1_252930(buf2C, lbl_1_rodata_188FC, 0);
        fn_1_25585C(arg1, buf2C);
        fn_1_2528AC(buf2C, -1);
        fn_1_255EA8(arg1, &limitFriction);
    }
    if (twoBodied != 0) {
        char* made = (char*)fn_1_236D64(0xB0, 0x11);
        *(s32*)(made + 4) = 0xB0;
        void* res = made;
        if (made != 0) {
            res = fn_1_25B7A4(made,
                              *(void**)(*(char**)(arg0 + 0xF4) + 0x100),
                              *(void**)(*(char**)(arg0 + 0xF8) + 0x100));
        }
        *(void**)(arg0 + 0xFC) = res;
    } else {
        char* made = (char*)fn_1_236D64(0xB0, 0x11);
        *(s32*)(made + 4) = 0xB0;
        void* res = made;
        if (made != 0) {
            res = fn_1_25B7A4(made,
                              *(void**)(*(char**)(arg0 + 0xF4) + 0x100), 0);
        }
        *(void**)(arg0 + 0xFC) = res;
    }
    fn_1_25B8AC(*(void**)(arg0 + 0xFC), posVec, dirVec);
    if (isLimited != 0) {
        char* fc = *(char**)(arg0 + 0xFC);
        *(u8*)(fc + 0x90) = 1;
        *(u8*)(fc + 0x91) = limitFriction != lbl_1_rodata_18980;
        *(f32*)(fc + 0x94) = limitMin;
        *(f32*)(fc + 0x98) = limitMax;
        *(f32*)(fc + 0x9C) = lbl_1_rodata_18984;
        *(f32*)(fc + 0xA0) = limitFriction;
        *(f32*)(fc + 0xA4) = lbl_1_rodata_18980;
    }
    fn_1_258F78(*(void**)(arg0 + 0xFC));
    fn_1_23A71C(lbl_1_bss_66474, *(void**)(arg0 + 0xFC));
    u32 buf20[3];
    fn_1_252930(buf20, lbl_1_rodata_1890C, 0);
    fn_1_25585C(arg1, buf20);
    fn_1_2528AC(buf20, -1);
}
