// REL unit .text 0x24E3C0..0x24EC0C region (5 functions):
// fn_1_24E3C0 rigidbody serialize (fn_1_23FA88 RIGIDBODY,
// fn_1_2418B4, density warning via variadic fn_1_23939C
// gated on byte +0x18 bits 6/4 clear, elasticity/friction
// range warnings via fn_1_23F88C, vtable slot +0x24 loop,
// returns fn_1_23FA04==0); fn_1_24E5D0 find by slot+0x38
// id; fn_1_24E658 find by fn_1_239428(entry+0x14,arg1)==0;
// fn_1_24E6DC BEGIN_RIGID_BODY serialize (ELLASTICITY/
// STATIC+ DYNAMIC_FRICTION both from +0x1B8, ROTATION
// quat buffer with garbage holes as in retail,
// COLLISIONS_DISABLED byte +0x104, ACTIVE bit5 of the
// +0x18 flags byte, DISPLAY_BODY/CASTS_SHADOWS via
// fn_1_257158, slot+0x34 loop, END_RIGID_BODY);
// fn_1_24EC0C parse (alloc 0x2B0 + fn_1_28F4A8(alloc),
// DISPLAY_BODY entry appends, BEGIN_PRIMITIVE loop via
// fn_1_24C9C8 + slot+0x30/+0x38 with mass accumulator,
// field stores, fn_1_290890/fn_1_293394, fn_1_292F50
// velocity stores when accumulator nonzero, array walk
// fn_1_28EDA8/fn_1_28EE64, collision-disabled prim loop
// fn_1_27B1B0, displacement stores, final slot+0x1C call
// with (accum!=0 && active) flag). Arguments checked
// against the retail registers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern void* lbl_1_bss_66474;
extern void* lbl_1_bss_667D4;
extern f32 lbl_1_rodata_18FA0;
extern f32 lbl_1_rodata_18FA4;
extern f32 lbl_1_rodata_18FE8;
extern f32 lbl_1_rodata_1902C;
extern char lbl_1_rodata_18F94[];
extern char lbl_1_rodata_18FA8[];
extern char lbl_1_rodata_18FEC[];
extern char lbl_1_rodata_19030[];
extern char lbl_1_rodata_1907C[];
extern char lbl_1_rodata_190B4[];
extern char lbl_1_rodata_190FC[];
extern char lbl_1_rodata_19110[];
extern char lbl_1_rodata_1911C[];
extern char lbl_1_rodata_1912C[];
extern char lbl_1_rodata_19140[];
extern char lbl_1_rodata_1914C[];
extern char lbl_1_rodata_19158[];
extern char lbl_1_rodata_19168[];
extern char lbl_1_rodata_1917C[];
extern char lbl_1_rodata_19190[];
extern char lbl_1_rodata_19198[];
extern char lbl_1_rodata_191A8[];
extern char lbl_1_rodata_191B8[];
extern char lbl_1_rodata_191C8[];
extern char lbl_1_rodata_191D8[];
extern char lbl_1_rodata_191FC[];
extern char lbl_1_rodata_19224[];
extern char lbl_1_rodata_19234[];
extern char lbl_1_rodata_19244[];

extern "C" {
s32 fn_1_24E3C0(void* arg0, void* arg1);
void* fn_1_24E5D0(void* arg0, u32 arg1);
void* fn_1_24E658(void* arg0, void* arg1);
void fn_1_24E6DC(void* arg0, void* arg1);
void fn_1_24EC0C(void* arg0, void* arg1);
void fn_1_23FA88(void* a, const char* str, void* id);
void fn_1_2418B4(void* a, void* b);
unsigned char fn_1_23FA04(void* a);
void fn_1_23939C(void* buf, const char* fmt, ...);
void fn_1_23F88C(void* a, void* b);
s32 fn_1_239428(void* a, void* b);
void fn_1_252930(void* out, const char* str, int n, ...);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void fn_1_256AE4(void* self, u8 val);
void* fn_1_256BC8(void* self, f32 val);
void fn_1_256920(void* self, void* vec);
void fn_1_256704(void* self, void* quat);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_25585C(void* a, void* b);
void fn_1_2559BC(void* a, void* b);
unsigned char fn_1_2526B8(void* a, void* b);
unsigned char fn_1_252604(void* a, void* b);
void fn_1_2557A8(void* a, u8* out);
void fn_1_255C2C(void* a, void* vec);
void fn_1_255B18(void* a, void* quat);
void fn_1_255EA8(void* a, f32* out);
void* fn_1_257158(void* a, void* b);
void* fn_1_236D64(int size, int align);
void* fn_1_28F4A8(void* self);
void fn_1_23A71C(void* list, void* obj);
void fn_1_2417DC(const char* msg);
void fn_1_2416E0(void* a, const char* msg, void* b, const char* str);
void* fn_1_24CA60(void* self);
void* fn_1_24C9C8(void* a, void* b, void* c);
s32 fn_1_245790(void* a, void* b);
void fn_1_2F2114(void* out, void* quat);
void fn_1_258F78(void* arg0);
void fn_1_290890(void* self);
void fn_1_293394(void* self);
void fn_1_292F50(void* self);
void fn_1_28EDA8(void* a);
void fn_1_28EE64(void* a);
void fn_1_27B1B0(void* a, void* b);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
}

typedef void (*SlotVoid2)(void* self, void* arg);
typedef u32 (*SlotId)(void* self);
typedef void* (*SlotObj)(void* self);
typedef void (*SlotPrim)(void* self, void* arg);
typedef f32 (*SlotMass)(void* self);
typedef void* (*SlotFlag)(void* self, s32 flag, int zero);

extern "C" s32 fn_1_24E3C0(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_23FA88(arg1, lbl_1_rodata_18F94, *(void**)(arg0 + 0x14));
    fn_1_2418B4(arg0_, arg1);
    char* obj100 = *(char**)(arg0 + 0x100);
    u8 flags = *(u8*)(obj100 + 0x18);
    if ((flags & 0x40) == 0 && (flags & 0x10) == 0) {
        f32 mass = *(f32*)(obj100 + 0x1AC);
        f32 density;
        if (mass > lbl_1_rodata_18FA4) {
            density = *(f32*)(obj100 + 0x1B0) / mass;
        } else {
            density = lbl_1_rodata_18FA0;
        }
        if (density < lbl_1_rodata_18FA0) {
            char buf[0x140];
            fn_1_23939C(buf, lbl_1_rodata_18FA8, density);
            fn_1_23F88C(arg1, buf);
        } else if (density > lbl_1_rodata_18FE8) {
            char buf[0x140];
            fn_1_23939C(buf, lbl_1_rodata_18FEC, density);
            fn_1_23F88C(arg1, buf);
        }
    }
    if (*(f32*)(*(char**)(arg0 + 0x100) + 0x1B4) > lbl_1_rodata_18FA0 ||
        *(f32*)(*(char**)(arg0 + 0x100) + 0x1B4) < lbl_1_rodata_1902C) {
        char buf[0x140];
        fn_1_23939C(buf, lbl_1_rodata_19030,
                   *(f32*)(*(char**)(arg0 + 0x100) + 0x1B4));
        fn_1_23F88C(arg1, buf);
        fn_1_23F88C(arg1, lbl_1_rodata_1907C);
    }
    if (*(f32*)(*(char**)(arg0 + 0x100) + 0x1B8) > lbl_1_rodata_18FA0 ||
        *(f32*)(*(char**)(arg0 + 0x100) + 0x1B8) < lbl_1_rodata_1902C) {
        char buf[0x140];
        fn_1_23939C(buf, lbl_1_rodata_190B4,
                   *(f32*)(*(char**)(arg0 + 0x100) + 0x1B8));
        fn_1_23F88C(arg1, buf);
        fn_1_23F88C(arg1, lbl_1_rodata_1907C);
    }
    char** ptr = *(char***)(arg0 + 0xFC);
    while (ptr < (char**)(*(char**)(arg0 + 0xFC) +
                          (u32)*(s32*)(arg0 + 0xF8) * 4)) {
        char* obj = *ptr;
        ((SlotVoid2*)(*(char**)obj))[9](obj, arg1);
        ptr += 1;
    }
    return fn_1_23FA04(arg1) == 0;
}

extern "C" void* fn_1_24E5D0(void* arg0_, u32 arg1) {
    char* arg0 = (char*)arg0_;
    char** ptr = *(char***)(arg0 + 0xFC);
    while (ptr < (char**)(*(char**)(arg0 + 0xFC) +
                          (u32)*(s32*)(arg0 + 0xF8) * 4)) {
        char* obj = *ptr;
        if (arg1 == ((SlotId*)(*(char**)obj))[14](obj)) {
            return obj;
        }
        ptr += 1;
    }
    return 0;
}

extern "C" void* fn_1_24E658(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    char** ptr = *(char***)(arg0 + 0xFC);
    while (ptr < (char**)(*(char**)(arg0 + 0xFC) +
                          (u32)*(s32*)(arg0 + 0xF8) * 4)) {
        char* obj = *ptr;
        if (fn_1_239428(*(void**)(obj + 0x14), arg1) == 0) {
            return obj;
        }
        ptr += 1;
    }
    return 0;
}

extern "C" void fn_1_24E6DC(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    char* obj100 = *(char**)(arg0 + 0x100);
    f32 rotBuf[8];
    rotBuf[0] = *(f32*)(obj100 + 0x40);
    rotBuf[4] = *(f32*)(obj100 + 0x50);
    rotBuf[5] = *(f32*)(obj100 + 0x54);
    rotBuf[6] = *(f32*)(obj100 + 0x58);
    rotBuf[7] = *(f32*)(obj100 + 0x5C);
    f32 transVec[4];
    transVec[0] = *(f32*)(obj100 + 0x30);
    transVec[1] = *(f32*)(obj100 + 0x34);
    transVec[2] = *(f32*)(obj100 + 0x38);
    transVec[3] = *(f32*)(obj100 + 0x3C);
    f32 linVel[4];
    linVel[0] = *(f32*)(obj100 + 0x60);
    linVel[1] = *(f32*)(obj100 + 0x64);
    linVel[2] = *(f32*)(obj100 + 0x68);
    linVel[3] = *(f32*)(obj100 + 0x6C);
    f32 angVel[4];
    angVel[0] = *(f32*)(obj100 + 0x70);
    angVel[1] = *(f32*)(obj100 + 0x74);
    angVel[2] = *(f32*)(obj100 + 0x78);
    angVel[3] = *(f32*)(obj100 + 0x7C);
    f32 dispVec[4];
    dispVec[0] = *(f32*)(obj100 + 0x2A0);
    dispVec[1] = *(f32*)(obj100 + 0x2A4);
    dispVec[2] = *(f32*)(obj100 + 0x2A8);
    dispVec[3] = *(f32*)(obj100 + 0x2AC);
    u32 bufAC[3];
    fn_1_252930(bufAC, lbl_1_rodata_190FC, 0);
    void* p = fn_1_2561E8(arg1, bufAC);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(bufAC, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) + 1;
    u32 bufA0[3];
    fn_1_252930(bufA0, lbl_1_rodata_19110, 0);
    p = fn_1_2561E8(arg1, bufA0);
    fn_1_256BC8(p, *(f32*)(*(char**)(arg0 + 0x100) + 0x1B4));
    fn_1_2528AC(bufA0, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf94[3];
    fn_1_252930(buf94, lbl_1_rodata_1911C, 0);
    p = fn_1_2561E8(arg1, buf94);
    fn_1_256BC8(p, *(f32*)(*(char**)(arg0 + 0x100) + 0x1B8));
    fn_1_2528AC(buf94, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf88[3];
    fn_1_252930(buf88, lbl_1_rodata_1912C, 0);
    p = fn_1_2561E8(arg1, buf88);
    fn_1_256BC8(p, *(f32*)(*(char**)(arg0 + 0x100) + 0x1B8));
    fn_1_2528AC(buf88, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf7C[3];
    fn_1_252930(buf7C, lbl_1_rodata_19140, 0);
    p = fn_1_2561E8(arg1, buf7C);
    fn_1_256704(p, rotBuf);
    fn_1_2528AC(buf7C, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf70[3];
    fn_1_252930(buf70, lbl_1_rodata_1914C, 0);
    p = fn_1_2561E8(arg1, buf70);
    fn_1_256920(p, transVec);
    fn_1_2528AC(buf70, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf64[3];
    fn_1_252930(buf64, lbl_1_rodata_19158, 0);
    p = fn_1_2561E8(arg1, buf64);
    fn_1_256920(p, linVel);
    fn_1_2528AC(buf64, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf58[3];
    fn_1_252930(buf58, lbl_1_rodata_19168, 0);
    p = fn_1_2561E8(arg1, buf58);
    fn_1_256920(p, angVel);
    fn_1_2528AC(buf58, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf4C[3];
    fn_1_252930(buf4C, lbl_1_rodata_1917C, 0);
    p = fn_1_2561E8(arg1, buf4C);
    fn_1_256AE4(p, *(u8*)(arg0 + 0x104));
    fn_1_2528AC(buf4C, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf40[3];
    fn_1_252930(buf40, lbl_1_rodata_19190, 0);
    p = fn_1_2561E8(arg1, buf40);
    fn_1_256AE4(p, (*(u8*)(*(char**)(arg0 + 0x100) + 0x18) & 0x40) != 0);
    fn_1_2528AC(buf40, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf34[3];
    fn_1_252930(buf34, lbl_1_rodata_19198, 0);
    p = fn_1_2561E8(arg1, buf34);
    fn_1_256920(p, dispVec);
    fn_1_2528AC(buf34, -1);
    fn_1_256A7C(arg1, 0);
    char* displayObj =
        *(char**)(*(char**)(*(char**)(*(char**)(arg0 + 0xF0) + 0xF0) + 0xF0) +
                  0x124);
    if (*(void**)(arg0 + 0x108) != 0 && displayObj != 0) {
        void* refObj = *(void**)(displayObj + 0x118);
        u32 buf28[3];
        fn_1_252930(buf28, lbl_1_rodata_191A8, 0);
        p = fn_1_2561E8(arg1, buf28);
        fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0x108) + 0x14));
        fn_1_2528AC(buf28, -1);
        fn_1_256A7C(arg1, 0);
        void* found = fn_1_257158(refObj, *(void**)(arg0 + 0x100));
        u8 castsShadows;
        if (found != 0) {
            castsShadows = *(u8*)((char*)found + 8);
        } else {
            castsShadows = 0;
        }
        u32 buf1C[3];
        fn_1_252930(buf1C, lbl_1_rodata_191B8, 0);
        p = fn_1_2561E8(arg1, buf1C);
        fn_1_256AE4(p, castsShadows);
        fn_1_2528AC(buf1C, -1);
    }
    char** ptr = *(char***)(arg0 + 0xFC);
    while (ptr < (char**)(*(char**)(arg0 + 0xFC) +
                          (u32)*(s32*)(arg0 + 0xF8) * 4)) {
        char* obj = *ptr;
        ((SlotVoid2*)(*(char**)obj))[13](obj, arg1);
        ptr += 1;
    }
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 buf10[3];
    fn_1_252930(buf10, lbl_1_rodata_191C8, 0);
    p = fn_1_2561E8(arg1, buf10);
    fn_1_2528AC(buf10, -1);
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_24EC0C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    char* madeBody = (char*)fn_1_236D64(0x2B0, 8);
    *(s32*)(madeBody + 4) = 0x2B0;
    void* bodyRes = madeBody;
    if (madeBody != 0) {
        bodyRes = fn_1_28F4A8(madeBody);
    }
    *(void**)(arg0 + 0x100) = bodyRes;
    fn_1_23A71C(lbl_1_bss_66474, *(void**)(arg0 + 0x100));
    f32 elasticity, staticFriction, dynamicFriction;
    u32 bufA4[3];
    fn_1_252930(bufA4, lbl_1_rodata_19110, 0);
    fn_1_25585C(arg1, bufA4);
    fn_1_2528AC(bufA4, -1);
    fn_1_255EA8(arg1, &elasticity);
    u32 buf98[3];
    fn_1_252930(buf98, lbl_1_rodata_1911C, 0);
    fn_1_25585C(arg1, buf98);
    fn_1_2528AC(buf98, -1);
    fn_1_255EA8(arg1, &staticFriction);
    u32 buf8C[3];
    fn_1_252930(buf8C, lbl_1_rodata_1912C, 0);
    fn_1_25585C(arg1, buf8C);
    fn_1_2528AC(buf8C, -1);
    fn_1_255EA8(arg1, &dynamicFriction);
    (void)dynamicFriction;
    u32 buf80[3];
    fn_1_252930(buf80, lbl_1_rodata_19140, 0);
    fn_1_25585C(arg1, buf80);
    fn_1_2528AC(buf80, -1);
    f32 quatBuf[8];
    fn_1_255B18(arg1, quatBuf);
    u32 buf74[3];
    fn_1_252930(buf74, lbl_1_rodata_1914C, 0);
    fn_1_25585C(arg1, buf74);
    fn_1_2528AC(buf74, -1);
    f32 transVec[4];
    fn_1_255C2C(arg1, transVec);
    u32 buf68[3];
    fn_1_252930(buf68, lbl_1_rodata_19158, 0);
    fn_1_25585C(arg1, buf68);
    fn_1_2528AC(buf68, -1);
    f32 linVel[4];
    fn_1_255C2C(arg1, linVel);
    u32 buf5C[3];
    fn_1_252930(buf5C, lbl_1_rodata_19168, 0);
    fn_1_25585C(arg1, buf5C);
    fn_1_2528AC(buf5C, -1);
    f32 angVel[4];
    fn_1_255C2C(arg1, angVel);
    u32 buf50[3];
    fn_1_252930(buf50, lbl_1_rodata_1917C, 0);
    fn_1_25585C(arg1, buf50);
    fn_1_2528AC(buf50, -1);
    fn_1_2557A8(arg1, (u8*)(arg0 + 0x104));
    u32 buf44[3];
    fn_1_252930(buf44, lbl_1_rodata_19190, 0);
    fn_1_25585C(arg1, buf44);
    fn_1_2528AC(buf44, -1);
    u8 active;
    fn_1_2557A8(arg1, &active);
    u32 buf38[3];
    fn_1_252930(buf38, lbl_1_rodata_19198, 0);
    fn_1_25585C(arg1, buf38);
    fn_1_2528AC(buf38, -1);
    f32 dispVec[4];
    fn_1_255C2C(arg1, dispVec);
    f32 accum = lbl_1_rodata_1902C;
    void* slot70 = *(void**)(*(char**)(*(char**)(*(char**)(arg0 + 0xF0) + 0xF0) +
                                       0x124) +
                             0x70);
    char* displayObj = *(char**)(
        *(char**)(*(char**)(*(char**)(arg0 + 0xF0) + 0xF0) + 0xF0) + 0x124);
    fn_1_2559BC(arg1, arg0 + 0xE0);
    if (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_191A8) != 0) {
        fn_1_255FD4(arg1, arg0 + 0x18);
        s32 idx = fn_1_245790(displayObj, arg0 + 0x18);
        if (idx < 0) {
            fn_1_2417DC(lbl_1_rodata_191D8);
        }
        *(void**)(arg0 + 0x108) =
            *(void**)(*(char**)(displayObj + 0xFC) + idx * 4);
        u8 castsShadows = 0;
        if (*(s32*)((char*)arg1 + 8) >= 0xA0) {
            u32 buf2C[3];
            fn_1_252930(buf2C, lbl_1_rodata_191B8, 0);
            fn_1_25585C(arg1, buf2C);
            fn_1_2528AC(buf2C, -1);
            fn_1_2557A8(arg1, &castsShadows);
        }
        char* entryMade = (char*)fn_1_236D64(0xC, 0x18);
        if (entryMade != 0) {
            *(void**)(entryMade + 0) = *(void**)(arg0 + 0x100);
            *(s32*)(entryMade + 4) = idx;
            *(u8*)(entryMade + 8) = castsShadows;
        }
        void* entry = entryMade;
        char* list = *(char**)(displayObj + 0x118) + 0x30;
        fn_1_23A1C8(list,
                    *(char**)(list + 8) + (u32)*(s32*)(list + 4) * 4,
                    1, &entry);
        fn_1_2559BC(arg1, arg0 + 0xE0);
    } else if (displayObj != 0) {
        char* entryMade = (char*)fn_1_236D64(0xC, 0x18);
        if (entryMade != 0) {
            *(void**)(entryMade + 0) = *(void**)(arg0 + 0x100);
            *(s32*)(entryMade + 4) = -1;
            *(u8*)(entryMade + 8) = 1;
        }
        void* entry = entryMade;
        char* list = *(char**)(displayObj + 0x118) + 0x30;
        fn_1_23A1C8(list,
                    *(char**)(list + 8) + (u32)*(s32*)(list + 4) * 4,
                    1, &entry);
    }
    while (fn_1_2526B8(arg0 + 0xE0, lbl_1_rodata_19234) != 0) {
        fn_1_2559BC(arg1, arg0 + 0xE0);
        if (lbl_1_bss_667D4 == 0) {
            char* made = (char*)fn_1_236D64(0x14, 0x1A);
            *(s32*)(made + 4) = 0x14;
            void* res = made;
            if (made != 0) {
                res = fn_1_24CA60(made);
            }
            lbl_1_bss_667D4 = res;
        }
        void* prim = fn_1_24C9C8(lbl_1_bss_667D4, arg0 + 0xE0, arg0_);
        if (prim == 0) {
            fn_1_2416E0(arg0_, lbl_1_rodata_191FC, arg1,
                         lbl_1_rodata_19224);
        } else {
            ((SlotPrim*)(*(char**)prim))[12](prim, arg1);
            void* primItem = prim;
            fn_1_23A1C8(arg0 + 0xF4,
                        *(char**)(arg0 + 0xFC) +
                            (u32)*(s32*)(arg0 + 0xF8) * 4,
                        1, &primItem);
            accum += *(f32*)((char*)((SlotObj*)(*(char**)prim))[14](prim) + 0x134);
        }
        fn_1_2559BC(arg1, arg0 + 0xE0);
    }
    if (fn_1_252604(arg0 + 0xE0, lbl_1_rodata_191C8) != 0) {
        fn_1_2417DC(lbl_1_rodata_19244);
    }
    char* body = *(char**)(arg0 + 0x100);
    *(f32*)(body + 0x1B4) = elasticity;
    *(f32*)(body + 0x1B8) = staticFriction;
    *(f32*)(body + 0x40) = quatBuf[0];
    *(f32*)(body + 0x50) = quatBuf[4];
    *(f32*)(body + 0x54) = quatBuf[5];
    *(f32*)(body + 0x58) = quatBuf[6];
    *(f32*)(body + 0x5C) = quatBuf[7];
    fn_1_2F2114(body + 0xE0, body + 0x40);
    *(f32*)(body + 0x160) = *(f32*)(body + 0x40);
    *(f32*)(body + 0x170) = *(f32*)(body + 0x50);
    *(f32*)(body + 0x174) = *(f32*)(body + 0x54);
    *(f32*)(body + 0x178) = *(f32*)(body + 0x58);
    *(f32*)(body + 0x17C) = *(f32*)(body + 0x5C);
    fn_1_290890(body);
    fn_1_293394(body);
    body = *(char**)(arg0 + 0x100);
    *(f32*)(body + 0x30) = transVec[0];
    *(f32*)(body + 0x34) = transVec[1];
    *(f32*)(body + 0x38) = transVec[2];
    *(f32*)(body + 0x3C) = transVec[3];
    *(f32*)(body + 0x150) = *(f32*)(body + 0x30);
    *(f32*)(body + 0x154) = *(f32*)(body + 0x34);
    *(f32*)(body + 0x158) = *(f32*)(body + 0x38);
    *(f32*)(body + 0x15C) = *(f32*)(body + 0x3C);
    *(f32*)(body + 0x104) = *(f32*)(body + 0x30);
    *(f32*)(body + 0x108) = *(f32*)(body + 0x34);
    *(f32*)(body + 0x10C) = *(f32*)(body + 0x38);
    fn_1_290890(body);
    fn_1_293394(body);
    fn_1_290890(*(void**)(arg0 + 0x100));
    if (accum != lbl_1_rodata_1902C) {
        fn_1_292F50(*(void**)(arg0 + 0x100));
        char* b2 = *(char**)(arg0 + 0x100);
        *(f32*)(b2 + 0x60) = linVel[0];
        *(f32*)(b2 + 0x64) = linVel[1];
        *(f32*)(b2 + 0x68) = linVel[2];
        *(f32*)(b2 + 0x6C) = linVel[3];
        *(f32*)(b2 + 0x70) = angVel[0];
        *(f32*)(b2 + 0x74) = angVel[1];
        *(f32*)(b2 + 0x78) = angVel[2];
        *(f32*)(b2 + 0x7C) = angVel[3];
    }
    s32 i = 0;
    s32 byteOff = 0;
    while (i < *(s32*)(*(char**)(arg0 + 0x100) + 0x28C)) {
        fn_1_28EDA8(*(void**)(*(char**)(*(char**)(arg0 + 0x100) + 0x290) +
                              byteOff));
        fn_1_28EE64(*(void**)(*(char**)(*(char**)(arg0 + 0x100) + 0x290) +
                              byteOff));
        i += 1;
        byteOff += 4;
    }
    if (*(u8*)(arg0 + 0x104) == 0) {
        char** ptr = *(char***)(arg0 + 0xFC);
        while (ptr < (char**)(*(char**)(arg0 + 0xFC) +
                              (u32)*(s32*)(arg0 + 0xF8) * 4)) {
            char* prim = *ptr;
            if (*(u8*)(prim + 0xF0) == 0) {
                void* massObj = ((SlotObj*)(*(char**)prim))[14](prim);
                fn_1_27B1B0(slot70, massObj);
            }
            ptr += 1;
        }
    }
    char* body2 = *(char**)(arg0 + 0x100);
    *(f32*)(body2 + 0x2A0) = dispVec[0];
    *(f32*)(body2 + 0x2A4) = dispVec[1];
    *(f32*)(body2 + 0x2A8) = dispVec[2];
    *(f32*)(body2 + 0x2AC) = dispVec[3];
    s32 flag = 0;
    if (accum != lbl_1_rodata_1902C && active != 0) {
        flag = 1;
    }
    ((SlotFlag*)(*(char**)body2))[7](body2, flag, 0);
}
