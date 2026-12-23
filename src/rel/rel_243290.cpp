// REL unit .text 0x243290..0x24364C: fn_1_243290 serializes
// the Dashpot action (BEGIN_ACTION/Dashpot pair, COLLECTION,
// STRENGTH/DAMPING floats, TWO_BODIES, BODY_A, LOCAL_POINT_A,
// BODY_B/LOCAL_POINT_B or WORLD_POINT_A, END_ACTION) through
// the return-chained fn_1_2561E8 builders; fn_1_24364C parses
// it back and builds the dashpot via fn_1_259634 (two-body)
// or fn_1_2594C8 (world point). Arguments checked against
// the retail registers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern s32 lbl_1_bss_66474;
extern char lbl_1_rodata_18038[];
extern char lbl_1_rodata_18040[];
extern char lbl_1_rodata_18050[];
extern char lbl_1_rodata_1805C[];
extern char lbl_1_rodata_18068[];
extern char lbl_1_rodata_18070[];
extern char lbl_1_rodata_1807C[];
extern char lbl_1_rodata_18084[];
extern char lbl_1_rodata_18094[];
extern char lbl_1_rodata_1809C[];
extern char lbl_1_rodata_180AC[];
extern char lbl_1_rodata_180BC[];
extern char lbl_1_rodata_180C8[];
extern char lbl_1_rodata_180DC[];
extern char lbl_1_rodata_18110[];

extern "C" {
void fn_1_243290(void* arg0, void* arg1);
void fn_1_24364C(void* arg0, void* arg1);
void fn_1_252930(void* out, const char* str, int n, ...);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void fn_1_256BC8(void* self, f32 val);
void fn_1_256AE4(void* self, u32 val);
void fn_1_256920(void* self, void* vec);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_25585C(void* a, void* b);
void fn_1_255EA8(void* a, f32* out);
void fn_1_2557A8(void* a, u8* out);
void fn_1_255C2C(void* a, void* vec);
void* fn_1_253268(void* a, void* b);
void* fn_1_2531E4(void* a, void* b);
s32 fn_1_239428(void* a, void* b);
void fn_1_2417DC(void* msg);
void* fn_1_236D64(int size, int align);
void* fn_1_259634(void* self, void* fc100, void* localA, void* obj100,
                  void* localB, f32 a, f32 b);
void* fn_1_2594C8(void* self, void* worldA, void* fc100, void* localA,
                  f32 a, f32 b);
void fn_1_23A71C(void* list, void* obj);
void fn_1_2886FC(void* a, void* b, int zero);
}

extern "C" void fn_1_243290(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* temp_r6 = *(void**)(arg0 + 0xF4);
    f32 vecB0[4];
    vecB0[0] = *(f32*)((char*)temp_r6 + 0x30);
    vecB0[1] = *(f32*)((char*)temp_r6 + 0x34);
    vecB0[2] = *(f32*)((char*)temp_r6 + 0x38);
    vecB0[3] = *(f32*)((char*)temp_r6 + 0x3C);
    f32 vecA0[4];
    vecA0[0] = *(f32*)((char*)temp_r6 + 0x40);
    vecA0[1] = *(f32*)((char*)temp_r6 + 0x44);
    vecA0[2] = *(f32*)((char*)temp_r6 + 0x48);
    vecA0[3] = *(f32*)((char*)temp_r6 + 0x4C);
    void* temp_r6_2 = *(void**)(arg0 + 0x100);
    u32 temp_r31 = temp_r6_2 != 0;
    u32 buf94[3];
    u32 buf88[3];
    fn_1_252930(buf94, lbl_1_rodata_18040, 0, temp_r6_2);
    fn_1_252930(buf88, lbl_1_rodata_18038, 0);
    void* p = fn_1_2561E8(arg1, buf94);
    p = fn_1_2561E8(p, buf88);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(buf88, -1);
    fn_1_2528AC(buf94, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) + 1;
    u32 buf7C[3];
    fn_1_252930(buf7C, lbl_1_rodata_18050, 0);
    p = fn_1_2561E8(arg1, buf7C);
    fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0xF8) + 0x14));
    fn_1_2528AC(buf7C, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf70[3];
    fn_1_252930(buf70, lbl_1_rodata_1805C, 0);
    p = fn_1_2561E8(arg1, buf70);
    fn_1_256BC8(p, *(f32*)((char*)*(void**)(arg0 + 0xF4) + 0x50));
    fn_1_2528AC(buf70, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf64[3];
    fn_1_252930(buf64, lbl_1_rodata_18068, 0);
    p = fn_1_2561E8(arg1, buf64);
    fn_1_256BC8(p, *(f32*)((char*)*(void**)(arg0 + 0xF4) + 0x54));
    fn_1_2528AC(buf64, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf58[3];
    fn_1_252930(buf58, lbl_1_rodata_18070, 0);
    p = fn_1_2561E8(arg1, buf58);
    fn_1_256AE4(p, temp_r31);
    fn_1_2528AC(buf58, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf4C[3];
    fn_1_252930(buf4C, lbl_1_rodata_1807C, 0);
    p = fn_1_2561E8(arg1, buf4C);
    fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0xFC) + 0x14));
    fn_1_2528AC(buf4C, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf40[3];
    fn_1_252930(buf40, lbl_1_rodata_18084, 0);
    p = fn_1_2561E8(arg1, buf40);
    fn_1_256920(p, vecB0);
    fn_1_2528AC(buf40, -1);
    fn_1_256A7C(arg1, 0);
    if (temp_r31 != 0) {
        u32 buf34[3];
        fn_1_252930(buf34, lbl_1_rodata_18094, 0);
        p = fn_1_2561E8(arg1, buf34);
        fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0x100) + 0x14));
        fn_1_2528AC(buf34, -1);
        fn_1_256A7C(arg1, 0);
        u32 buf28[3];
        fn_1_252930(buf28, lbl_1_rodata_1809C, 0);
        p = fn_1_2561E8(arg1, buf28);
        fn_1_256920(p, vecA0);
        fn_1_2528AC(buf28, -1);
        fn_1_256A7C(arg1, 0);
    } else {
        u32 buf1C[3];
        fn_1_252930(buf1C, lbl_1_rodata_180AC, 0);
        p = fn_1_2561E8(arg1, buf1C);
        fn_1_256920(p, vecA0);
        fn_1_2528AC(buf1C, -1);
        fn_1_256A7C(arg1, 0);
    }
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 buf10[3];
    fn_1_252930(buf10, lbl_1_rodata_180BC, 1);
    fn_1_2561E8(arg1, buf10);
    fn_1_2528AC(buf10, -1);
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_24364C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    u32 buf88[3];
    fn_1_252930(buf88, lbl_1_rodata_18050, 0);
    fn_1_25585C(arg1, buf88);
    fn_1_2528AC(buf88, -1);
    fn_1_255FD4(arg1, arg0 + 0x18);
    void* coll = fn_1_253268(*(void**)(arg0 + 0xF0), arg0 + 0x18);
    if (coll == 0) {
        *(void**)(arg0 + 0xF8) = 0;
    } else {
        void* slotRes =
            ((void* (**)(void*))*(void**)coll)[0x1C / 4](coll);
        if (fn_1_239428(lbl_1_rodata_180C8, slotRes) != 0) {
            *(void**)(arg0 + 0xF8) = 0;
        } else {
            *(void**)(arg0 + 0xF8) = coll;
        }
    }
    if (*(void**)(arg0 + 0xF8) == 0) {
        fn_1_2417DC(lbl_1_rodata_180DC);
    }
    u32 buf7C[3];
    fn_1_252930(buf7C, lbl_1_rodata_1805C, 0);
    fn_1_25585C(arg1, buf7C);
    fn_1_2528AC(buf7C, -1);
    f32 strength;
    fn_1_255EA8(arg1, &strength);
    u32 buf70[3];
    fn_1_252930(buf70, lbl_1_rodata_18068, 0);
    fn_1_25585C(arg1, buf70);
    fn_1_2528AC(buf70, -1);
    f32 damping;
    fn_1_255EA8(arg1, &damping);
    u32 buf64[3];
    fn_1_252930(buf64, lbl_1_rodata_18070, 0);
    fn_1_25585C(arg1, buf64);
    fn_1_2528AC(buf64, -1);
    u8 twoBodies;
    fn_1_2557A8(arg1, &twoBodies);
    u32 buf58[3];
    fn_1_252930(buf58, lbl_1_rodata_1807C, 0);
    fn_1_25585C(arg1, buf58);
    fn_1_2528AC(buf58, -1);
    fn_1_255FD4(arg1, arg0 + 0x18);
    *(void**)(arg0 + 0xFC) =
        fn_1_2531E4(*(void**)(arg0 + 0xF0), arg0 + 0x18);
    if (*(void**)(arg0 + 0xFC) == 0) {
        fn_1_2417DC(lbl_1_rodata_18110);
    }
    u32 buf4C[3];
    fn_1_252930(buf4C, lbl_1_rodata_18084, 0);
    fn_1_25585C(arg1, buf4C);
    fn_1_2528AC(buf4C, -1);
    char localA[16];
    fn_1_255C2C(arg1, localA);
    if (twoBodies != 0) {
        u32 buf40[3];
        fn_1_252930(buf40, lbl_1_rodata_18094, 0);
        fn_1_25585C(arg1, buf40);
        fn_1_2528AC(buf40, -1);
        fn_1_255FD4(arg1, arg0 + 0x18);
        *(void**)(arg0 + 0x100) =
            fn_1_2531E4(*(void**)(arg0 + 0xF0), arg0 + 0x18);
        if (*(void**)(arg0 + 0x100) == 0) {
            fn_1_2417DC(lbl_1_rodata_18110);
        }
        u32 buf34[3];
        fn_1_252930(buf34, lbl_1_rodata_1809C, 0);
        fn_1_25585C(arg1, buf34);
        fn_1_2528AC(buf34, -1);
        char localB[16];
        fn_1_255C2C(arg1, localB);
        char* made = (char*)fn_1_236D64(0x70, 0x11);
        *(s32*)(made + 4) = 0x70;
        void* res = made;
        if (made != 0) {
            res = fn_1_259634(made,
                              *(void**)(*(char**)(arg0 + 0xFC) + 0x100),
                              localA,
                              *(void**)(*(char**)(arg0 + 0x100) + 0x100),
                              localB, strength, damping);
        }
        *(void**)(arg0 + 0xF4) = res;
    } else {
        u32 buf28[3];
        fn_1_252930(buf28, lbl_1_rodata_180AC, 0);
        fn_1_25585C(arg1, buf28);
        fn_1_2528AC(buf28, -1);
        char worldA[16];
        fn_1_255C2C(arg1, worldA);
        char* made = (char*)fn_1_236D64(0x70, 0x11);
        *(s32*)(made + 4) = 0x70;
        void* res = made;
        if (made != 0) {
            res = fn_1_2594C8(made, worldA,
                              *(void**)(*(char**)(arg0 + 0xFC) + 0x100),
                              localA, strength, damping);
        }
        *(void**)(arg0 + 0xF4) = res;
    }
    fn_1_23A71C((void*)(s32)lbl_1_bss_66474, *(void**)(arg0 + 0xF4));
    u32 buf1C2[3];
    fn_1_252930(buf1C2, lbl_1_rodata_180BC, 0);
    fn_1_25585C(arg1, buf1C2);
    fn_1_2528AC(buf1C2, -1);
    fn_1_2886FC(*(void**)(*(char**)(arg0 + 0xF8) + 0x104),
                *(void**)(arg0 + 0xF4), 0);
}
