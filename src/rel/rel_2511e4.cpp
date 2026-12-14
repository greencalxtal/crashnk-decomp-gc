// REL unit .text 0x2511E4..0x251B38: fn_1_2511E4 serializes
// the Spring action (BEGIN_ACTION/Spring pair, COLLECTION,
// BODY_A, POINT_A vec from joint+0x30, HAS_TWO_BODIES when
// version>=0x546, BODY_B, POINT_B vec from joint+0x40,
// RESTITUTION/REST_LENGTH/DAMPING floats at joint
// +0x54/+0x50/+0x58, ON_COMPRESSION/ON_EXTENSION bytes at
// +0x5C/+0x5D, END_ACTION flag 1); fn_1_25167C parses it
// (collection type-checked against "RigidBodyCollection"
// via slot +0x1C, body lookups through fn_1_2531E4, point
// vecs through fn_1_255C2C, ON_* bytes into flag bytes
// +0x11/+0x10 with +0x12 as HAS_TWO_BODIES, then the
// 0x70 joint through fn_1_26076C/fn_1_26061C by flag +0x12,
// fn_1_23A71C on the global list, fn_1_2886FC on
// *(collection+0x104)). Arguments verified against the
// retail registers (chained p returns, ctor made-first).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern char lbl_1_rodata_193F0[];
extern char lbl_1_rodata_193F8[];
extern char lbl_1_rodata_19408[];
extern char lbl_1_rodata_19414[];
extern char lbl_1_rodata_1941C[];
extern char lbl_1_rodata_19424[];
extern char lbl_1_rodata_19434[];
extern char lbl_1_rodata_1943C[];
extern char lbl_1_rodata_19444[];
extern char lbl_1_rodata_19450[];
extern char lbl_1_rodata_1945C[];
extern char lbl_1_rodata_19464[];
extern char lbl_1_rodata_19474[];
extern char lbl_1_rodata_19484[];
extern char lbl_1_rodata_19490[];
extern char lbl_1_rodata_194A4[];
extern char lbl_1_rodata_194D4[];
extern void* lbl_1_bss_66474;

typedef char* (*SlotNameFn)(void* self);

struct Vec4S {
    f32 v[4];
};

extern "C" {
void fn_1_2511E4(void* arg0, void* arg1);
void fn_1_25167C(void* arg0, void* arg1);
void fn_1_252930(void* out, const char* str, int n);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void* fn_1_256920(void* self, void* vec);
void* fn_1_256AE4(void* self, u32 val);
void* fn_1_256BC8(void* self, f32 val);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_25585C(void* a, void* b);
void fn_1_2417DC(const char* msg);
void* fn_1_253268(void* coll, void* nameObj);
void* fn_1_2531E4(void* coll, void* nameObj);
s32 fn_1_239428(void* a, void* b);
void fn_1_255C2C(void* self, void* vec);
void fn_1_2557A8(void* self, u8* out);
void fn_1_255EA8(void* self, f32* out);
void* fn_1_236D64(int size, int align);
void* fn_1_26076C(void* made, void* bodyA100, void* vecA, void* bodyB100,
                  void* vecB, u8 comp, u8 ext, f32 restLength,
                  f32 restitution, f32 damping);
void* fn_1_26061C(void* made, void* vecB, void* bodyA100, void* vecA,
                  u8 comp, u8 ext, f32 restLength, f32 restitution,
                  f32 damping);
void fn_1_23A71C(void* list, void* obj);
void fn_1_2886FC(void* a, void* b, int zero);
}

extern "C" void fn_1_2511E4(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    Vec4S vecA __attribute__((aligned(16)));
    Vec4S vecB __attribute__((aligned(16)));
    vecA.v[0] = *(f32*)(*(char**)(arg0 + 0xF4) + 0x30);
    vecA.v[1] = *(f32*)(*(char**)(arg0 + 0xF4) + 0x34);
    vecA.v[2] = *(f32*)(*(char**)(arg0 + 0xF4) + 0x38);
    vecA.v[3] = *(f32*)(*(char**)(arg0 + 0xF4) + 0x3C);
    vecB.v[0] = *(f32*)(*(char**)(arg0 + 0xF4) + 0x40);
    vecB.v[1] = *(f32*)(*(char**)(arg0 + 0xF4) + 0x44);
    vecB.v[2] = *(f32*)(*(char**)(arg0 + 0xF4) + 0x48);
    vecB.v[3] = *(f32*)(*(char**)(arg0 + 0xF4) + 0x4C);
    u32 hasTwo = *(void**)(arg0 + 0x100) != 0;
    u32 bufB8[3];
    u32 bufAC[3];
    fn_1_252930(bufB8, lbl_1_rodata_193F8, 0);
    fn_1_252930(bufAC, lbl_1_rodata_193F0, 0);
    void* p = fn_1_2561E8(arg1, bufB8);
    p = fn_1_2561E8(p, bufAC);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(bufAC, -1);
    fn_1_2528AC(bufB8, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) + 1;
    u32 bufA0[3];
    fn_1_252930(bufA0, lbl_1_rodata_19408, 0);
    p = fn_1_2561E8(arg1, bufA0);
    fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0xF8) + 0x14));
    fn_1_2528AC(bufA0, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf94[3];
    fn_1_252930(buf94, lbl_1_rodata_19414, 0);
    p = fn_1_2561E8(arg1, buf94);
    fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0xFC) + 0x14));
    fn_1_2528AC(buf94, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf88[3];
    fn_1_252930(buf88, lbl_1_rodata_1941C, 0);
    p = fn_1_2561E8(arg1, buf88);
    fn_1_256920(p, vecA.v);
    fn_1_2528AC(buf88, -1);
    fn_1_256A7C(arg1, 0);
    if (*(s32*)((char*)arg1 + 8) >= 0x546) {
        u32 buf7C[3];
        fn_1_252930(buf7C, lbl_1_rodata_19424, 0);
        p = fn_1_2561E8(arg1, buf7C);
        fn_1_256AE4(p, hasTwo);
        fn_1_2528AC(buf7C, -1);
        fn_1_256A7C(arg1, 0);
        if (hasTwo != 0) {
            u32 buf70[3];
            fn_1_252930(buf70, lbl_1_rodata_19434, 0);
            p = fn_1_2561E8(arg1, buf70);
            fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0x100) + 0x14));
            fn_1_2528AC(buf70, -1);
            fn_1_256A7C(arg1, 0);
        }
    } else {
        u32 buf64[3];
        fn_1_252930(buf64, lbl_1_rodata_19434, 0);
        p = fn_1_2561E8(arg1, buf64);
        fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0x100) + 0x14));
        fn_1_2528AC(buf64, -1);
        fn_1_256A7C(arg1, 0);
    }
    u32 buf58[3];
    fn_1_252930(buf58, lbl_1_rodata_1943C, 0);
    p = fn_1_2561E8(arg1, buf58);
    fn_1_256920(p, vecB.v);
    fn_1_2528AC(buf58, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf4C[3];
    fn_1_252930(buf4C, lbl_1_rodata_19444, 0);
    p = fn_1_2561E8(arg1, buf4C);
    p = fn_1_256BC8(p, *(f32*)(*(char**)(arg0 + 0xF4) + 0x54));
    fn_1_2528AC(buf4C, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf40[3];
    fn_1_252930(buf40, lbl_1_rodata_19450, 0);
    p = fn_1_2561E8(arg1, buf40);
    p = fn_1_256BC8(p, *(f32*)(*(char**)(arg0 + 0xF4) + 0x50));
    fn_1_2528AC(buf40, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf34[3];
    fn_1_252930(buf34, lbl_1_rodata_1945C, 0);
    p = fn_1_2561E8(arg1, buf34);
    p = fn_1_256BC8(p, *(f32*)(*(char**)(arg0 + 0xF4) + 0x58));
    fn_1_2528AC(buf34, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf28[3];
    fn_1_252930(buf28, lbl_1_rodata_19464, 0);
    p = fn_1_2561E8(arg1, buf28);
    fn_1_256AE4(p, *(u8*)(*(char**)(arg0 + 0xF4) + 0x5C));
    fn_1_2528AC(buf28, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf1C[3];
    fn_1_252930(buf1C, lbl_1_rodata_19474, 0);
    p = fn_1_2561E8(arg1, buf1C);
    fn_1_256AE4(p, *(u8*)(*(char**)(arg0 + 0xF4) + 0x5D));
    fn_1_2528AC(buf1C, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 buf10[3];
    fn_1_252930(buf10, lbl_1_rodata_19484, 1);
    p = fn_1_2561E8(arg1, buf10);
    fn_1_2528AC(buf10, -1);
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_25167C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u8 flagExt;
    u8 flagComp;
    u8 flagHasTwo;
    flagHasTwo = 1;
    f32 vecA[4] __attribute__((aligned(16)));
    f32 vecB[4] __attribute__((aligned(16)));
    f32 restitution;
    f32 restLength;
    f32 damping;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    u32 bufA4[3];
    fn_1_252930(bufA4, lbl_1_rodata_19408, 0);
    fn_1_25585C(arg1, bufA4);
    fn_1_2528AC(bufA4, -1);
    fn_1_255FD4(arg1, arg0 + 0x18);
    void* temp = fn_1_253268(*(void**)(arg0 + 0xF0), arg0 + 0x18);
    if (temp != 0 &&
        fn_1_239428(lbl_1_rodata_19490,
                    ((SlotNameFn*)(*(char**)temp))[7](temp)) == 0) {
        *(void**)(arg0 + 0xF8) = temp;
    } else {
        *(void**)(arg0 + 0xF8) = 0;
    }
    if (*(void**)(arg0 + 0xF8) == 0) {
        fn_1_2417DC(lbl_1_rodata_194A4);
    }
    u32 buf98[3];
    fn_1_252930(buf98, lbl_1_rodata_19414, 0);
    fn_1_25585C(arg1, buf98);
    fn_1_2528AC(buf98, -1);
    fn_1_255FD4(arg1, arg0 + 0x18);
    *(void**)(arg0 + 0xFC) = fn_1_2531E4(*(void**)(arg0 + 0xF0), arg0 + 0x18);
    if (*(void**)(arg0 + 0xFC) == 0) {
        fn_1_2417DC(lbl_1_rodata_194D4);
    }
    u32 buf8C[3];
    fn_1_252930(buf8C, lbl_1_rodata_1941C, 0);
    fn_1_25585C(arg1, buf8C);
    fn_1_2528AC(buf8C, -1);
    fn_1_255C2C(arg1, vecA);
    if (*(s32*)((char*)arg1 + 8) >= 0x546) {
        u32 buf80[3];
        fn_1_252930(buf80, lbl_1_rodata_19424, 0);
        fn_1_25585C(arg1, buf80);
        fn_1_2528AC(buf80, -1);
        fn_1_2557A8(arg1, &flagHasTwo);
    }
    if (flagHasTwo != 0) {
        u32 buf74[3];
        fn_1_252930(buf74, lbl_1_rodata_19434, 0);
        fn_1_25585C(arg1, buf74);
        fn_1_2528AC(buf74, -1);
        fn_1_255FD4(arg1, arg0 + 0x18);
        *(void**)(arg0 + 0x100) =
            fn_1_2531E4(*(void**)(arg0 + 0xF0), arg0 + 0x18);
        if (*(void**)(arg0 + 0x100) == 0) {
            fn_1_2417DC(lbl_1_rodata_194D4);
        }
    }
    u32 buf68[3];
    fn_1_252930(buf68, lbl_1_rodata_1943C, 0);
    fn_1_25585C(arg1, buf68);
    fn_1_2528AC(buf68, -1);
    fn_1_255C2C(arg1, vecB);
    u32 buf5C[3];
    fn_1_252930(buf5C, lbl_1_rodata_19444, 0);
    fn_1_25585C(arg1, buf5C);
    fn_1_2528AC(buf5C, -1);
    fn_1_255EA8(arg1, &restitution);
    u32 buf50[3];
    fn_1_252930(buf50, lbl_1_rodata_19450, 0);
    fn_1_25585C(arg1, buf50);
    fn_1_2528AC(buf50, -1);
    fn_1_255EA8(arg1, &restLength);
    u32 buf44[3];
    fn_1_252930(buf44, lbl_1_rodata_1945C, 0);
    fn_1_25585C(arg1, buf44);
    fn_1_2528AC(buf44, -1);
    fn_1_255EA8(arg1, &damping);
    flagComp = 1;
    flagExt = 1;
    if (*(s32*)((char*)arg1 + 8) >= 0x8C) {
        u32 buf38[3];
        fn_1_252930(buf38, lbl_1_rodata_19464, 0);
        fn_1_25585C(arg1, buf38);
        fn_1_2528AC(buf38, -1);
        fn_1_2557A8(arg1, &flagComp);
        u32 buf2C[3];
        fn_1_252930(buf2C, lbl_1_rodata_19474, 0);
        fn_1_25585C(arg1, buf2C);
        fn_1_2528AC(buf2C, -1);
        fn_1_2557A8(arg1, &flagExt);
    }
    if (flagHasTwo != 0) {
        char* made = (char*)fn_1_236D64(0x70, 0x11);
        *(s32*)(made + 4) = 0x70;
        void* var = made;
        if (var != 0) {
            var = fn_1_26076C(var,
                              *(void**)(*(char**)(arg0 + 0xFC) + 0x100),
                              vecA,
                              *(void**)(*(char**)(arg0 + 0x100) + 0x100),
                              vecB, flagComp, flagExt, restLength,
                              restitution, damping);
        }
        *(void**)(arg0 + 0xF4) = var;
    } else {
        char* made = (char*)fn_1_236D64(0x70, 0x11);
        *(s32*)(made + 4) = 0x70;
        void* var = made;
        if (var != 0) {
            var = fn_1_26061C(var, vecB,
                              *(void**)(*(char**)(arg0 + 0xFC) + 0x100),
                              vecA, flagComp, flagExt, restLength,
                              restitution, damping);
        }
        *(void**)(arg0 + 0xF4) = var;
    }
    fn_1_23A71C(lbl_1_bss_66474, *(void**)(arg0 + 0xF4));
    u32 buf20[3];
    fn_1_252930(buf20, lbl_1_rodata_19484, 0);
    fn_1_25585C(arg1, buf20);
    fn_1_2528AC(buf20, -1);
    fn_1_2886FC(*(void**)(*(char**)(arg0 + 0xF8) + 0x104),
                *(void**)(arg0 + 0xF4), 0);
}
