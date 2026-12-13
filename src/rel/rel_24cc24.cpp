// REL unit .text 0x24CC24..0x24CE84 region (through
// fn_1_24CE84): fn_1_24CC24 serializes PointToPoint
// (BEGIN_CONSTRAINT/PointToPoint pair, TWO_BODIED from
// the F8 pointer, RIGID_BODY_A, LOCAL_POINT_A at
// FC+0x30, optional RIGID_BODY_B, LOCAL_POINT_B at
// FC+0x40, END_CONSTRAINT flag 0); fn_1_24CE84 parses
// it back (TAU float consumed-and-discarded when
// version <0x528, TWO_BODIED gate >=0x532, fn_1_2531E4
// bodies with messages, no else-null store for F8,
// alloc-first fn_1_25FECC, vec4 stores to FC+0x30/+0x40,
// fn_1_258F78). Arguments checked against the retail
// registers (return-chained fn_1_2561E8 self).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern void* lbl_1_bss_66474;
extern char lbl_1_rodata_18D40[];
extern char lbl_1_rodata_18D50[];
extern char lbl_1_rodata_18D64[];
extern char lbl_1_rodata_18D70[];
extern char lbl_1_rodata_18D80[];
extern char lbl_1_rodata_18D90[];
extern char lbl_1_rodata_18DA0[];
extern char lbl_1_rodata_18DB0[];
extern char lbl_1_rodata_18DC0[];
extern char lbl_1_rodata_18DC4[];
extern char lbl_1_rodata_18DF8[];

extern "C" {
void fn_1_24CC24(void* arg0, void* arg1);
void fn_1_24CE84(void* arg0, void* arg1);
void fn_1_252930(void* out, const char* str, int n, ...);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void fn_1_256AE4(void* self, u8 val);
void fn_1_256920(void* self, void* vec);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_25585C(void* a, void* b);
void fn_1_2557A8(void* a, u8* out);
void fn_1_255C2C(void* a, void* vec);
void fn_1_255EA8(void* a, f32* out);
void* fn_1_2531E4(void* a, void* b);
void fn_1_2417DC(const char* msg);
void* fn_1_236D64(int size, int align);
void* fn_1_25FECC(void* self, void* a, void* b);
void fn_1_258F78(void* arg0);
void fn_1_23A71C(void* list, void* obj);
}

extern "C" void fn_1_24CC24(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u8 twoBodied = *(void**)(arg0 + 0xF8) != 0;
    u32 buf5C[3];
    u32 buf50[3];
    fn_1_252930(buf5C, lbl_1_rodata_18D50, 0);
    fn_1_252930(buf50, lbl_1_rodata_18D40, 0);
    void* p = fn_1_2561E8(arg1, buf5C);
    p = fn_1_2561E8(p, buf50);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(buf50, -1);
    fn_1_2528AC(buf5C, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) + 1;
    u32 buf44[3];
    fn_1_252930(buf44, lbl_1_rodata_18D64, 0);
    p = fn_1_2561E8(arg1, buf44);
    fn_1_256AE4(p, twoBodied);
    fn_1_2528AC(buf44, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf38[3];
    fn_1_252930(buf38, lbl_1_rodata_18D70, 0);
    p = fn_1_2561E8(arg1, buf38);
    fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0xF4) + 0x14));
    fn_1_2528AC(buf38, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf2C[3];
    fn_1_252930(buf2C, lbl_1_rodata_18D80, 0);
    p = fn_1_2561E8(arg1, buf2C);
    fn_1_256920(p, *(char**)(arg0 + 0xFC) + 0x30);
    fn_1_2528AC(buf2C, -1);
    fn_1_256A7C(arg1, 0);
    if (twoBodied != 0) {
        u32 buf20[3];
        fn_1_252930(buf20, lbl_1_rodata_18D90, 0);
        p = fn_1_2561E8(arg1, buf20);
        fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0xF8) + 0x14));
        fn_1_2528AC(buf20, -1);
        fn_1_256A7C(arg1, 0);
    }
    u32 buf14[3];
    fn_1_252930(buf14, lbl_1_rodata_18DA0, 0);
    p = fn_1_2561E8(arg1, buf14);
    fn_1_256920(p, *(char**)(arg0 + 0xFC) + 0x40);
    fn_1_2528AC(buf14, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 buf8[3];
    fn_1_252930(buf8, lbl_1_rodata_18DB0, 0);
    p = fn_1_2561E8(arg1, buf8);
    fn_1_2528AC(buf8, -1);
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_24CE84(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    if (*(s32*)((char*)arg1 + 8) < 0x528) {
        u32 buf60[3];
        fn_1_252930(buf60, lbl_1_rodata_18DC0, 0);
        fn_1_25585C(arg1, buf60);
        fn_1_2528AC(buf60, -1);
        f32 tau;
        fn_1_255EA8(arg1, &tau);
    }
    u8 twoBodied = 1;
    if (*(s32*)((char*)arg1 + 8) >= 0x532) {
        u32 buf54[3];
        fn_1_252930(buf54, lbl_1_rodata_18D64, 0);
        fn_1_25585C(arg1, buf54);
        fn_1_2528AC(buf54, -1);
        fn_1_2557A8(arg1, &twoBodied);
    }
    u32 buf48[3];
    fn_1_252930(buf48, lbl_1_rodata_18D70, 0);
    fn_1_25585C(arg1, buf48);
    fn_1_2528AC(buf48, -1);
    fn_1_255FD4(arg1, arg0 + 0x18);
    *(void**)(arg0 + 0xF4) =
        fn_1_2531E4(*(void**)(*(char**)(arg0 + 0xF0) + 0xF0), arg0 + 0x18);
    if (*(void**)(arg0 + 0xF4) == 0) {
        fn_1_2417DC(lbl_1_rodata_18DC4);
    }
    u32 buf3C[3];
    fn_1_252930(buf3C, lbl_1_rodata_18D80, 0);
    fn_1_25585C(arg1, buf3C);
    fn_1_2528AC(buf3C, -1);
    f32 pointA[4];
    fn_1_255C2C(arg1, pointA);
    if (twoBodied != 0) {
        u32 buf30[3];
        fn_1_252930(buf30, lbl_1_rodata_18D90, 0);
        fn_1_25585C(arg1, buf30);
        fn_1_2528AC(buf30, -1);
        fn_1_255FD4(arg1, arg0 + 0x18);
        *(void**)(arg0 + 0xF8) =
            fn_1_2531E4(*(void**)(*(char**)(arg0 + 0xF0) + 0xF0), arg0 + 0x18);
        if (*(void**)(arg0 + 0xF8) == 0) {
            fn_1_2417DC(lbl_1_rodata_18DF8);
        }
    }
    u32 buf24[3];
    fn_1_252930(buf24, lbl_1_rodata_18DA0, 0);
    fn_1_25585C(arg1, buf24);
    fn_1_2528AC(buf24, -1);
    f32 pointB[4];
    fn_1_255C2C(arg1, pointB);
    if (twoBodied != 0) {
        char* made = (char*)fn_1_236D64(0x50, 0x11);
        *(s32*)(made + 4) = 0x50;
        void* res = made;
        if (made != 0) {
            res = fn_1_25FECC(made,
                               *(void**)(*(char**)(arg0 + 0xF4) + 0x100),
                               *(void**)(*(char**)(arg0 + 0xF8) + 0x100));
        }
        *(void**)(arg0 + 0xFC) = res;
    } else {
        char* made = (char*)fn_1_236D64(0x50, 0x11);
        *(s32*)(made + 4) = 0x50;
        void* res = made;
        if (made != 0) {
            res = fn_1_25FECC(made,
                               *(void**)(*(char**)(arg0 + 0xF4) + 0x100), 0);
        }
        *(void**)(arg0 + 0xFC) = res;
    }
    char* fc = *(char**)(arg0 + 0xFC);
    *(f32*)(fc + 0x30) = pointA[0];
    *(f32*)(fc + 0x34) = pointA[1];
    *(f32*)(fc + 0x38) = pointA[2];
    *(f32*)(fc + 0x3C) = pointA[3];
    *(f32*)(fc + 0x40) = pointB[0];
    *(f32*)(fc + 0x44) = pointB[1];
    *(f32*)(fc + 0x48) = pointB[2];
    *(f32*)(fc + 0x4C) = pointB[3];
    fn_1_258F78(*(void**)(arg0 + 0xFC));
    fn_1_23A71C(lbl_1_bss_66474, *(void**)(arg0 + 0xFC));
    u32 buf18[3];
    fn_1_252930(buf18, lbl_1_rodata_18DB0, 0);
    fn_1_25585C(arg1, buf18);
    fn_1_2528AC(buf18, -1);
}
