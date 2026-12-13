// REL unit .text 0x24C344..0x24C8CC region (8 functions):
// fn_1_24C344/fn_1_24C370 are vtable thunks (slots +0x38/
// +0x3C); fn_1_24C39C serializes COLLISIONS_DISABLED
// (fn_1_256AE4(arg1, byte arg0+0xF0), NOT chained);
// fn_1_24C418 serializes MASS (text+0x134 via chained
// fn_1_256BC8), ROTATION (fn_1_2F20C8+fn_1_2F22B4 from the
// slot+0x38 result +0x60..), TRANSLATION (vec from
// +0x84/+0x88/+0x8C plus ambient f31 as vec[3] — retail
// quirk, modeled as uninitialized local), COLLISION_MASK
// (+0x54 via fn_1_2569A4(arg1,mask)) gated >=0x546;
// fn_1_24C62C parses COLLISIONS_DISABLED into arg0+0xF0;
// fn_1_24C69C parses MASS into arg0+0xF8, ROTATION quat
// (fn_1_2F2114), TRANSLATION, COLLISION_MASK into
// arg0+0x140, stores mat+pos at arg0+0x100..;
// fn_1_24C854 stamps vtables 350E0 then 35120,
// fn_1_241A70(self,0), fn_1_236F64(self,*(self+4),0x1A)
// when the s16 arg is positive; fn_1_24C8CC constructor
// (fn_1_241B54, vtable swap 35120->350E0, byte +0xF0=0,
// arg1 at +0xF4, 0 at +0x140). Arguments checked against
// the retail registers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_350E0[];
extern char lbl_1_data_35120[];
extern char lbl_1_rodata_18CF8[];
extern char lbl_1_rodata_18D0C[];
extern char lbl_1_rodata_18D14[];
extern char lbl_1_rodata_18D20[];
extern char lbl_1_rodata_18D2C[];

extern "C" {
void* fn_1_24C344(void* arg0);
void* fn_1_24C370(void* arg0);
void fn_1_24C39C(void* arg0, void* arg1);
void fn_1_24C418(void* arg0, void* arg1, s32 depth);
void fn_1_24C62C(void* arg0, void* arg1, void* arg2);
void fn_1_24C69C(void* arg0, void* arg1);
void* fn_1_24C854(void* arg0, s16 arg1);
void* fn_1_24C8CC(void* arg0, void* arg1);
void fn_1_252930(void* out, const char* str, int n, ...);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void* fn_1_256BC8(void* self, f32 val);
void fn_1_256AE4(void* self, u8 val);
void fn_1_256920(void* self, void* vec);
void fn_1_256704(void* self, void* quat);
void fn_1_2569A4(void* self, s32 mask);
void fn_1_25585C(void* a, void* b);
void fn_1_2557A8(void* a, u8* out);
void fn_1_255EA8(void* a, f32* out);
void fn_1_255B18(void* a, void* quat);
void fn_1_255C2C(void* a, void* vec);
void fn_1_255CC0(void* a, void* out);
void fn_1_2F20C8(void* out, void* src);
void fn_1_2F22B4(void* out, void* src);
void fn_1_2F2114(void* out, void* quat);
void fn_1_241A70(void* self, int zero);
void fn_1_236F64(void* self, void* a, int flag);
void fn_1_241B54(void* self);
}

typedef void* (*SlotFn)(void* self);
typedef void* (*SlotFn2)(void* self, void* arg);

extern "C" void* fn_1_24C344(void* arg0) {
    return ((SlotFn*)(*(char**)arg0))[14](arg0);
}

extern "C" void* fn_1_24C370(void* arg0) {
    return ((SlotFn*)(*(char**)arg0))[15](arg0);
}

extern "C" void fn_1_24C39C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u32 buf8[3];
    fn_1_252930(buf8, lbl_1_rodata_18CF8, 0);
    fn_1_2561E8(arg1, buf8);
    fn_1_2528AC(buf8, -1);
    fn_1_256AE4(arg1, *(u8*)(arg0 + 0xF0));
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_24C418(void* arg0_, void* arg1, s32 depth) {
    (void)depth;
    char* obj = (char*)((SlotFn2*)(*(char**)arg0_))[14](arg0_, arg1);
    f32 matSrc[13];
    matSrc[0] = *(f32*)(obj + 0x60);
    matSrc[1] = *(f32*)(obj + 0x64);
    matSrc[2] = *(f32*)(obj + 0x68);
    matSrc[3] = *(f32*)(obj + 0x6C);
    matSrc[4] = *(f32*)(obj + 0x70);
    matSrc[5] = *(f32*)(obj + 0x74);
    matSrc[6] = *(f32*)(obj + 0x78);
    matSrc[7] = *(f32*)(obj + 0x7C);
    matSrc[8] = *(f32*)(obj + 0x80);
    matSrc[9] = *(f32*)(obj + 0x84);
    matSrc[10] = *(f32*)(obj + 0x88);
    matSrc[11] = *(f32*)(obj + 0x8C);
    char quatTmp[0x50];
    char quatOut[0x20];
    fn_1_2F20C8(quatTmp, matSrc);
    fn_1_2F22B4(quatOut, quatTmp);
    f32 ambient31;
    f32 vec[4];
    vec[0] = matSrc[9];
    vec[1] = matSrc[10];
    vec[2] = matSrc[11];
    vec[3] = ambient31;
    s32 mask = *(s32*)(obj + 0x54);
    u32 buf34[3];
    fn_1_252930(buf34, lbl_1_rodata_18D0C, 0);
    void* p = fn_1_2561E8(arg1, buf34);
    fn_1_256BC8(p, *(f32*)(obj + 0x134));
    fn_1_2528AC(buf34, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf28[3];
    fn_1_252930(buf28, lbl_1_rodata_18D14, 0);
    p = fn_1_2561E8(arg1, buf28);
    fn_1_256704(p, quatOut);
    fn_1_2528AC(buf28, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf1C[3];
    fn_1_252930(buf1C, lbl_1_rodata_18D20, 0);
    p = fn_1_2561E8(arg1, buf1C);
    fn_1_256920(p, vec);
    fn_1_2528AC(buf1C, -1);
    fn_1_256A7C(arg1, 0);
    if (*(s32*)((char*)arg1 + 8) >= 0x546) {
        u32 buf10[3];
        fn_1_252930(buf10, lbl_1_rodata_18D2C, 0);
        fn_1_2561E8(arg1, buf10);
        fn_1_2528AC(buf10, -1);
        fn_1_2569A4(arg1, mask);
        fn_1_256A7C(arg1, 0);
    }
}

extern "C" void fn_1_24C62C(void* arg0_, void* arg1, void* arg2) {
    (void)arg2;
    char* arg0 = (char*)arg0_;
    u32 buf8[3];
    fn_1_252930(buf8, lbl_1_rodata_18CF8, 0);
    fn_1_25585C(arg1, buf8);
    fn_1_2528AC(buf8, -1);
    fn_1_2557A8(arg1, (u8*)(arg0 + 0xF0));
}

extern "C" void fn_1_24C69C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u32 buf34[3];
    fn_1_252930(buf34, lbl_1_rodata_18D0C, 0);
    fn_1_25585C(arg1, buf34);
    fn_1_2528AC(buf34, -1);
    fn_1_255EA8(arg1, (f32*)(arg0 + 0xF8));
    u32 buf28[3];
    fn_1_252930(buf28, lbl_1_rodata_18D14, 0);
    fn_1_25585C(arg1, buf28);
    fn_1_2528AC(buf28, -1);
    f32 quat[4];
    fn_1_255B18(arg1, quat);
    u32 buf1C[3];
    fn_1_252930(buf1C, lbl_1_rodata_18D20, 0);
    fn_1_25585C(arg1, buf1C);
    fn_1_2528AC(buf1C, -1);
    f32 pos[4];
    fn_1_255C2C(arg1, pos);
    if (*(s32*)((char*)arg1 + 8) >= 0x546) {
        u32 buf10[3];
        fn_1_252930(buf10, lbl_1_rodata_18D2C, 0);
        fn_1_25585C(arg1, buf10);
        fn_1_2528AC(buf10, -1);
        fn_1_255CC0(arg1, arg0 + 0x140);
    }
    f32 mat[9];
    fn_1_2F2114(mat, quat);
    *(f32*)(arg0 + 0x100) = mat[0];
    *(f32*)(arg0 + 0x104) = mat[1];
    *(f32*)(arg0 + 0x108) = mat[2];
    *(f32*)(arg0 + 0x10C) = mat[3];
    *(f32*)(arg0 + 0x110) = mat[4];
    *(f32*)(arg0 + 0x114) = mat[5];
    *(f32*)(arg0 + 0x118) = mat[6];
    *(f32*)(arg0 + 0x11C) = mat[7];
    *(f32*)(arg0 + 0x120) = mat[8];
    *(f32*)(arg0 + 0x124) = pos[0];
    *(f32*)(arg0 + 0x128) = pos[1];
    *(f32*)(arg0 + 0x12C) = pos[2];
}

extern "C" void* fn_1_24C854(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0_ == 0) {
        return 0;
    }
    *(void**)(arg0 + 0) = lbl_1_data_350E0;
    *(void**)(arg0 + 0) = lbl_1_data_35120;
    fn_1_241A70(arg0_, 0);
    if (arg1 > 0) {
        fn_1_236F64(arg0_, *(void**)(arg0 + 4), 0x1A);
    }
    return arg0_;
}

extern "C" void* fn_1_24C8CC(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_241B54(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_35120;
    *(u8*)(arg0 + 0xF0) = 0;
    *(void**)(arg0 + 0) = lbl_1_data_350E0;
    *(void**)(arg0 + 0xF4) = arg1;
    *(void**)(arg0 + 0x140) = 0;
    return arg0_;
}
