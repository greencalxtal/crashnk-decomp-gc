// REL unit .text 0x240A00..0x2416E0: fn_1_240A00 serializes
// the carwheel constraint (BEGIN_CONSTRAINT/Carwheel pair,
// TWO_BODIED, RIGID_BODY_CHASSIS/WHEEL, WORLD_CONSTRAINT_POS
// from the chassis matrix transform, WORLD_SPIN_AXIS/
// WORLD_SUSPENSION_AXIS via fn_1_2F1D44, suspension/spin
// floats, END_CONSTRAINT); fn_1_240F90 parses it back
// (version gate >=0x532 for TWO_BODIED, fn_1_2531E4 body
// resolution, fn_1_261738 alloc, field stores,
// fn_1_261850/fn_1_258F78 setup). Arguments checked against
// the retail registers (return-chained fn_1_2561E8 self).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern s32 lbl_1_bss_66474;
extern float lbl_1_rodata_17C64;
extern float lbl_1_rodata_17C68;
extern char lbl_1_rodata_17C58[];
extern char lbl_1_rodata_17C6C[];
extern char lbl_1_rodata_17C80[];
extern char lbl_1_rodata_17C8C[];
extern char lbl_1_rodata_17CA0[];
extern char lbl_1_rodata_17CB4[];
extern char lbl_1_rodata_17CCC[];
extern char lbl_1_rodata_17CDC[];
extern char lbl_1_rodata_17CF4[];
extern char lbl_1_rodata_17D04[];
extern char lbl_1_rodata_17D14[];
extern char lbl_1_rodata_17D28[];
extern char lbl_1_rodata_17D38[];
extern char lbl_1_rodata_17D44[];
extern char lbl_1_rodata_17D54[];
extern char lbl_1_rodata_17D64[];
extern char lbl_1_rodata_17D98[];

extern "C" {
void fn_1_240A00(void* arg0, void* arg1);
void fn_1_240F90(void* arg0, void* arg1);
void fn_1_252930(void* out, const char* str, int n, ...);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void fn_1_256BC8(void* self, f32 val);
void fn_1_256AE4(void* self, u32 val);
void fn_1_256920(void* self, void* vec);
void fn_1_2F1D44(void* out, void* mat, void* src);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_25585C(void* a, void* b);
void fn_1_255EA8(void* a, f32* out);
void fn_1_2557A8(void* a, u8* out);
void fn_1_255C2C(void* a, void* vec);
void* fn_1_2531E4(void* a, void* b);
void fn_1_2417DC(void* msg);
void* fn_1_236D64(int size, int align);
void* fn_1_261738(void* a, void* b, void* c);
void fn_1_261850(void* self, void* pos, void* spin, void* susp);
void fn_1_258F78(void* self, s32 flag, void* obj, f32 a, f32 b, f32 c, f32 d);
void fn_1_23A71C(void* list, void* obj);
}

extern "C" void fn_1_240A00(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    void* chassis = *(void**)(arg0 + 0xF4);
    u32 temp_r31 = chassis != 0;
    f32 mat[12];
    if (temp_r31 != 0) {
        char* msrc = *(char**)((char*)chassis + 0x100);
        mat[0] = *(f32*)(msrc + 0xE0);
        mat[1] = *(f32*)(msrc + 0xE4);
        mat[2] = *(f32*)(msrc + 0xE8);
        mat[3] = *(f32*)(msrc + 0xEC);
        mat[4] = *(f32*)(msrc + 0xF0);
        mat[5] = *(f32*)(msrc + 0xF4);
        mat[6] = *(f32*)(msrc + 0xF8);
        mat[7] = *(f32*)(msrc + 0xFC);
        mat[8] = *(f32*)(msrc + 0x100);
        mat[9] = *(f32*)(msrc + 0x104);
        mat[10] = *(f32*)(msrc + 0x108);
        mat[11] = *(f32*)(msrc + 0x10C);
    } else {
        mat[0] = lbl_1_rodata_17C64;
        mat[1] = lbl_1_rodata_17C68;
        mat[2] = lbl_1_rodata_17C68;
        mat[3] = lbl_1_rodata_17C68;
        mat[4] = lbl_1_rodata_17C64;
        mat[5] = lbl_1_rodata_17C68;
        mat[6] = lbl_1_rodata_17C68;
        mat[7] = lbl_1_rodata_17C68;
        mat[8] = lbl_1_rodata_17C64;
        mat[9] = lbl_1_rodata_17C68;
        mat[10] = lbl_1_rodata_17C68;
        mat[11] = lbl_1_rodata_17C68;
    }
    char* objFC = *(char**)(arg0 + 0xFC);
    f32 v60 = *(f32*)(objFC + 0x60);
    f32 v64 = *(f32*)(objFC + 0x64);
    f32 v68 = *(f32*)(objFC + 0x68);
    f32 vec[4];
    vec[0] = (mat[6] * v68 + (mat[0] * v60 + mat[3] * v64)) + mat[9];
    vec[1] = (mat[7] * v68 + (mat[1] * v60 + mat[4] * v64)) + mat[10];
    vec[2] = (mat[8] * v68 + (mat[2] * v60 + mat[5] * v64)) + mat[11];
    u32 bufE8[3];
    u32 bufDC[3];
    fn_1_252930(bufE8, lbl_1_rodata_17C6C, 0);
    fn_1_252930(bufDC, lbl_1_rodata_17C58, 0);
    void* p = fn_1_2561E8(arg1, bufE8);
    p = fn_1_2561E8(p, bufDC);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(bufDC, -1);
    fn_1_2528AC(bufE8, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) + 1;
    u32 bufD0[3];
    fn_1_252930(bufD0, lbl_1_rodata_17C80, 0);
    p = fn_1_2561E8(arg1, bufD0);
    fn_1_256AE4(p, temp_r31);
    fn_1_2528AC(bufD0, -1);
    fn_1_256A7C(arg1, 0);
    if (temp_r31 != 0) {
        u32 bufC4[3];
        fn_1_252930(bufC4, lbl_1_rodata_17C8C, 0);
        p = fn_1_2561E8(arg1, bufC4);
        fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0xF4) + 0x14));
        fn_1_2528AC(bufC4, -1);
        fn_1_256A7C(arg1, 0);
    }
    u32 bufB8[3];
    fn_1_252930(bufB8, lbl_1_rodata_17CA0, 0);
    p = fn_1_2561E8(arg1, bufB8);
    fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0xF8) + 0x14));
    fn_1_2528AC(bufB8, -1);
    fn_1_256A7C(arg1, 0);
    u32 bufAC[3];
    fn_1_252930(bufAC, lbl_1_rodata_17CB4, 0);
    p = fn_1_2561E8(arg1, bufAC);
    fn_1_256920(p, vec);
    fn_1_2528AC(bufAC, -1);
    fn_1_256A7C(arg1, 0);
    u32 bufA0[3];
    fn_1_252930(bufA0, lbl_1_rodata_17CCC, 0);
    char spinVec[16];
    fn_1_2F1D44(spinVec, mat, objFC + 0x80);
    p = fn_1_2561E8(arg1, bufA0);
    fn_1_256920(p, spinVec);
    fn_1_2528AC(bufA0, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf80[3];
    fn_1_252930(buf80, lbl_1_rodata_17CDC, 0);
    char suspVec[16];
    fn_1_2F1D44(suspVec, mat, objFC + 0xA0);
    p = fn_1_2561E8(arg1, buf80);
    fn_1_256920(p, suspVec);
    fn_1_2528AC(buf80, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf58[3];
    fn_1_252930(buf58, lbl_1_rodata_17CF4, 0);
    p = fn_1_2561E8(arg1, buf58);
    fn_1_256BC8(p, *(f32*)(objFC + 0x30));
    fn_1_2528AC(buf58, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf4C[3];
    fn_1_252930(buf4C, lbl_1_rodata_17D04, 0);
    p = fn_1_2561E8(arg1, buf4C);
    fn_1_256BC8(p, *(f32*)(objFC + 0x34));
    fn_1_2528AC(buf4C, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf40[3];
    fn_1_252930(buf40, lbl_1_rodata_17D14, 0);
    p = fn_1_2561E8(arg1, buf40);
    fn_1_256BC8(p, *(f32*)(objFC + 0x3C));
    fn_1_2528AC(buf40, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf34[3];
    fn_1_252930(buf34, lbl_1_rodata_17D28, 0);
    p = fn_1_2561E8(arg1, buf34);
    fn_1_256BC8(p, *(f32*)(objFC + 0x58));
    fn_1_2528AC(buf34, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf28[3];
    fn_1_252930(buf28, lbl_1_rodata_17D38, 0);
    p = fn_1_2561E8(arg1, buf28);
    fn_1_256BC8(p, *(f32*)(objFC + 0x54));
    fn_1_2528AC(buf28, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf1C[3];
    fn_1_252930(buf1C, lbl_1_rodata_17D44, 0);
    p = fn_1_2561E8(arg1, buf1C);
    fn_1_256BC8(p, *(f32*)(objFC + 0x54));
    fn_1_2528AC(buf1C, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 buf10[3];
    fn_1_252930(buf10, lbl_1_rodata_17D54, 0);
    fn_1_2561E8(arg1, buf10);
    fn_1_2528AC(buf10, -1);
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_240F90(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u8 twoBodied = 1;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    if (*(s32*)((char*)arg1 + 8) >= 0x532) {
        u32 bufBC[3];
        fn_1_252930(bufBC, lbl_1_rodata_17C80, 0);
        fn_1_25585C(arg1, bufBC);
        fn_1_2528AC(bufBC, -1);
        fn_1_2557A8(arg1, &twoBodied);
    }
    if (twoBodied != 0) {
        u32 bufB0[3];
        fn_1_252930(bufB0, lbl_1_rodata_17C8C, 0);
        fn_1_25585C(arg1, bufB0);
        fn_1_2528AC(bufB0, -1);
        fn_1_255FD4(arg1, arg0 + 0x18);
        *(void**)(arg0 + 0xF4) =
            fn_1_2531E4(*(void**)(*(char**)(arg0 + 0xF0) + 0xF0), arg0 + 0x18);
        if (*(void**)(arg0 + 0xF4) == 0) {
            fn_1_2417DC(lbl_1_rodata_17D64);
        }
    }
    u32 bufA4[3];
    fn_1_252930(bufA4, lbl_1_rodata_17CA0, 0);
    fn_1_25585C(arg1, bufA4);
    fn_1_2528AC(bufA4, -1);
    fn_1_255FD4(arg1, arg0 + 0x18);
    *(void**)(arg0 + 0xF8) =
        fn_1_2531E4(*(void**)(*(char**)(arg0 + 0xF0) + 0xF0), arg0 + 0x18);
    if (*(void**)(arg0 + 0xF8) == 0) {
        fn_1_2417DC(lbl_1_rodata_17D98);
    }
    u32 buf98[3];
    fn_1_252930(buf98, lbl_1_rodata_17CB4, 0);
    fn_1_25585C(arg1, buf98);
    fn_1_2528AC(buf98, -1);
    char posVec[16];
    fn_1_255C2C(arg1, posVec);
    u32 buf8C[3];
    fn_1_252930(buf8C, lbl_1_rodata_17CCC, 0);
    fn_1_25585C(arg1, buf8C);
    fn_1_2528AC(buf8C, -1);
    char spinVec[16];
    fn_1_255C2C(arg1, spinVec);
    u32 buf80[3];
    fn_1_252930(buf80, lbl_1_rodata_17CDC, 0);
    fn_1_25585C(arg1, buf80);
    fn_1_2528AC(buf80, -1);
    char suspVec[16];
    fn_1_255C2C(arg1, suspVec);
    u32 buf74[3];
    fn_1_252930(buf74, lbl_1_rodata_17CF4, 0);
    fn_1_25585C(arg1, buf74);
    fn_1_2528AC(buf74, -1);
    f32 suspMin;
    fn_1_255EA8(arg1, &suspMin);
    u32 buf68[3];
    fn_1_252930(buf68, lbl_1_rodata_17D04, 0);
    fn_1_25585C(arg1, buf68);
    fn_1_2528AC(buf68, -1);
    f32 suspMax;
    fn_1_255EA8(arg1, &suspMax);
    u32 buf5C[3];
    fn_1_252930(buf5C, lbl_1_rodata_17D14, 0);
    fn_1_25585C(arg1, buf5C);
    fn_1_2528AC(buf5C, -1);
    f32 suspFriction;
    fn_1_255EA8(arg1, &suspFriction);
    u32 buf50[3];
    fn_1_252930(buf50, lbl_1_rodata_17D28, 0);
    fn_1_25585C(arg1, buf50);
    fn_1_2528AC(buf50, -1);
    f32 spinVel;
    fn_1_255EA8(arg1, &spinVel);
    u32 buf44[3];
    fn_1_252930(buf44, lbl_1_rodata_17D38, 0);
    fn_1_25585C(arg1, buf44);
    fn_1_2528AC(buf44, -1);
    f32 spinGain;
    fn_1_255EA8(arg1, &spinGain);
    u32 buf38[3];
    fn_1_252930(buf38, lbl_1_rodata_17D44, 0);
    fn_1_25585C(arg1, buf38);
    fn_1_2528AC(buf38, -1);
    f32 spinFriction;
    fn_1_255EA8(arg1, &spinFriction);
    if (twoBodied != 0) {
        char* made = (char*)fn_1_236D64(0xC0, 0x11);
        *(s32*)(made + 4) = 0xC0;
        void* res = made;
        if (made != 0) {
            res = fn_1_261738(made,
                              *(void**)(*(char**)(arg0 + 0xF4) + 0x100),
                              *(void**)(*(char**)(arg0 + 0xF8) + 0x100));
        }
        *(void**)(arg0 + 0xFC) = res;
    } else {
        char* made = (char*)fn_1_236D64(0xC0, 0x11);
        *(s32*)(made + 4) = 0xC0;
        void* res = made;
        if (made != 0) {
            res = fn_1_261738(made, 0, *(void**)(*(char**)(arg0 + 0xF8) + 0x100));
        }
        *(void**)(arg0 + 0xFC) = res;
    }
    fn_1_261850(*(void**)(arg0 + 0xFC), posVec, spinVec, suspVec);
    char* objFC = *(char**)(arg0 + 0xFC);
    *(u8*)(objFC + 0x2C) = 1;
    *(u8*)(objFC + 0x2D) = suspFriction != 0.0f;
    *(f32*)(objFC + 0x30) = suspMin;
    *(f32*)(objFC + 0x34) = suspMax;
    *(f32*)(objFC + 0x38) = lbl_1_rodata_17C64;
    *(f32*)(objFC + 0x3C) = suspFriction;
    *(f32*)(objFC + 0x40) = lbl_1_rodata_17C68;
    *(u8*)(objFC + 0x44) = 0;
    *(u8*)(objFC + 0x45) = spinGain != 0.0f;
    *(f32*)(objFC + 0x48) = lbl_1_rodata_17C68;
    *(f32*)(objFC + 0x4C) = lbl_1_rodata_17C68;
    *(f32*)(objFC + 0x50) = lbl_1_rodata_17C64;
    *(f32*)(objFC + 0x54) = spinGain;
    *(f32*)(objFC + 0x58) = spinVel;
    fn_1_258F78(objFC, suspFriction != 0.0f, objFC, lbl_1_rodata_17C68,
                spinVel, spinGain, suspFriction);
    fn_1_23A71C((void*)(s32)lbl_1_bss_66474, objFC);
    u32 buf2C[3];
    fn_1_252930(buf2C, lbl_1_rodata_17D54, 0);
    fn_1_25585C(arg1, buf2C);
    fn_1_2528AC(buf2C, -1);
}
