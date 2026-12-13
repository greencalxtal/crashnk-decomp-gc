// REL unit .text 0x2511E4..0x251B38 (from tu_2511e4).
//
// fn_1_2511E4(arg0, arg1): Spring serialize. Local vecs from
// *(arg0+0xF4): vecE0 = (+0x30..+0x3C), vecD0 = (+0x40..+0x4C);
// hasTwo = (*(arg0+0x100)!=0) (neg/or/srwi). BEGIN_ACTION /
// Spring chained (fn_1_2561E8 returns arg1), fn_1_256DA8(arg1,
// *(arg0+0x14)); depth++ at arg1+0x78; COLLECTION:
// 256DA8(chain, *(*(arg0+0xF8)+0x14)); BODY_A: 256DA8(chain,
// *(*(arg0+0xFC)+0x14)); POINT_A: fn_1_256920(chain, &vecE0)
// (2-arg; m2c dropped the chain self). Gate *(arg1+8)>=0x546:
// HAS_TWO_BODIES fn_1_256AE4(chain, hasTwo) (2-arg), then BODY_B
// only if hasTwo; else BODY_B unconditionally (256DA8 chain,
// *(*(arg0+0x100)+0x14)). POINT_B: 256920(chain,&vecD0).
// RESTITUTION/REST_LENGTH/DAMPING: fn_1_256BC8(chain,
// *(f32*)(*(arg0+0xF4)+0x54/+0x50/+0x58)) (r3 is the chain
// return - m2c passed the struct). ON_COMPRESSION/EXTENSION:
// 256AE4(chain, byte +0x5C/+0x5D). Depth--, END_ACTION flag 1.
// fn_1_25167C(arg0, arg1): parse. fn_1_255FD4(arg1, arg0+0x18);
// fn_1_2417E0(arg0, arg0+0x18). COLLECTION: res =
// fn_1_253268(*(arg0+0xF0), arg0+0x18); *(arg0+0xF8) = (res &&
// fn_1_239428(&ro19490 "RigidBodyCollection", slot1C(res))==0)
// ? res : 0 (slot1C via *res+0x1C; m2c had a 3-arg 239428);
// if null fn_1_2417DC(ro194A4). BODY_A: *(arg0+0xFC) =
// fn_1_2531E4(*(arg0+0xF0), arg0+0x18), null -> 2417DC(ro194D4).
// POINT_A fn_1_255C2C(arg1,&vecC0). Gate >=0x546: HAS_TWO_BODIES
// byte fn_1_2557A8(arg1,&hasTwo) (init 1). If hasTwo: BODY_B
// read, *(arg0+0x100)=2531E4 (null warning). POINT_B vecB0.
// RESTITUTION/REST_LENGTH/DAMPING via fn_1_255EA8 (sp1C/sp18/
// sp14). Bytes onComp(sp+0x11)/onExt(sp+0x10) init 1; gate
// >=0x8C reads both. Alloc-first: if hasTwo byte (sp+0x12):
// made=236D64(0x70,0x11), *(made+4)=0x70; if made: result =
// fn_1_26076C(made, *(*(arg0+0xFC)+0x100), &vecC0,
// *(*(arg0+0x100)+0x100), &vecB0, onComp, onExt, restLen,
// restitution, damping) (r3=alloc - m2c dropped it and used
// one byte twice). Else fn_1_26061C(made, &vecB0,
// *(*(arg0+0xFC)+0x100), &vecC0, onComp, onExt, ...).
// *(arg0+0xF4)=result. fn_1_23A71C(*lbl_1_bss_66474, result)
// (r3 is the loaded global value). END_ACTION flag 0.
// fn_1_2886FC(*(*(arg0+0xF8)+0x104), result, 0).
//
// EQUIVALENT (docs/EQUIVALENT.md): same calls/args/offsets/stores;
// scheduling differs.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

extern "C" {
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

void fn_1_252930(void* out, char* str, s32 n);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, s32 n);
void fn_1_256A7C(void* self, s32 n);
void fn_1_256DA8(void* self, void* val);
void fn_1_256AE4(void* self, s32 val);
void fn_1_256920(void* self, void* vec);
void fn_1_256BC8(void* self, f32 v);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_25585C(void* a, void* b);
void fn_1_2557A8(void* a, u8* out);
void fn_1_255EA8(void* a, f32* out);
void fn_1_255C2C(void* a, void* out);
void* fn_1_253268(void* a, void* b);
void* fn_1_2531E4(void* a, void* b);
s32 fn_1_239428(char* a, char* b);
void fn_1_2417DC(char* msg);
void* fn_1_236D64(int size, int align);
void* fn_1_26076C(void* self, void* a, void* b, void* c, void* d, u8 e,
                  u8 f, f32 g, f32 h, f32 i);
void* fn_1_26061C(void* self, void* a, void* b, void* c, u8 d, u8 e,
                  f32 f, f32 g, f32 h);
void fn_1_23A71C(void* a, void* b);
void fn_1_2886FC(void* a, void* b, s32 c);
}

extern "C" void fn_1_2511E4(void* arg0, void* arg1) {
    char* spB8[0xC];
    char* spAC[0xC];
    char spA0[0xC];
    char sp94[0xC];
    char sp88[0xC];
    char sp7C[0xC];
    char sp70[0xC];
    char sp64[0xC];
    char sp58[0xC];
    char sp4C[0xC];
    char sp40[0xC];
    char sp34[0xC];
    char sp28[0xC];
    char sp1C[0xC];
    char sp10[0xC];
    f32 vecE0[4];
    f32 vecD0[4];
    void* spring = *(void**)((char*)arg0 + 0xF4);
    void* p;
    s32 hasTwo = (*(void**)((char*)arg0 + 0x100) != 0) ? 1 : 0;

    vecE0[0] = *(f32*)((char*)spring + 0x30);
    vecE0[1] = *(f32*)((char*)spring + 0x34);
    vecE0[2] = *(f32*)((char*)spring + 0x38);
    vecE0[3] = *(f32*)((char*)spring + 0x3C);
    vecD0[0] = *(f32*)((char*)spring + 0x40);
    vecD0[1] = *(f32*)((char*)spring + 0x44);
    vecD0[2] = *(f32*)((char*)spring + 0x48);
    vecD0[3] = *(f32*)((char*)spring + 0x4C);
    fn_1_252930(spB8, lbl_1_rodata_193F8, 0);
    fn_1_252930(spAC, lbl_1_rodata_193F0, 0);
    p = fn_1_2561E8(arg1, spB8);
    p = fn_1_2561E8(p, spAC);
    fn_1_256DA8(p, *(void**)((char*)arg0 + 0x14));
    fn_1_2528AC(spAC, -1);
    fn_1_2528AC(spB8, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) + 1;
    fn_1_252930(spA0, lbl_1_rodata_19408, 0);
    p = fn_1_2561E8(arg1, spA0);
    fn_1_256DA8(p, *(void**)((char*)*(void**)((char*)arg0 + 0xF8) + 0x14));
    fn_1_2528AC(spA0, -1);
    fn_1_256A7C(arg1, 0);
    fn_1_252930(sp94, lbl_1_rodata_19414, 0);
    p = fn_1_2561E8(arg1, sp94);
    fn_1_256DA8(p, *(void**)((char*)*(void**)((char*)arg0 + 0xFC) + 0x14));
    fn_1_2528AC(sp94, -1);
    fn_1_256A7C(arg1, 0);
    fn_1_252930(sp88, lbl_1_rodata_1941C, 0);
    p = fn_1_2561E8(arg1, sp88);
    fn_1_256920(p, vecE0);
    fn_1_2528AC(sp88, -1);
    fn_1_256A7C(arg1, 0);
    if (*(s32*)((char*)arg1 + 8) >= 0x546) {
        fn_1_252930(sp7C, lbl_1_rodata_19424, 0);
        p = fn_1_2561E8(arg1, sp7C);
        fn_1_256AE4(p, hasTwo);
        fn_1_2528AC(sp7C, -1);
        fn_1_256A7C(arg1, 0);
        if (hasTwo != 0) {
            fn_1_252930(sp70, lbl_1_rodata_19434, 0);
            p = fn_1_2561E8(arg1, sp70);
            fn_1_256DA8(p, *(void**)((char*)*(void**)((char*)arg0 + 0x100) + 0x14));
            fn_1_2528AC(sp70, -1);
            fn_1_256A7C(arg1, 0);
        }
    } else {
        fn_1_252930(sp64, lbl_1_rodata_19434, 0);
        p = fn_1_2561E8(arg1, sp64);
        fn_1_256DA8(p, *(void**)((char*)*(void**)((char*)arg0 + 0x100) + 0x14));
        fn_1_2528AC(sp64, -1);
        fn_1_256A7C(arg1, 0);
    }
    fn_1_252930(sp58, lbl_1_rodata_1943C, 0);
    p = fn_1_2561E8(arg1, sp58);
    fn_1_256920(p, vecD0);
    fn_1_2528AC(sp58, -1);
    fn_1_256A7C(arg1, 0);
    fn_1_252930(sp4C, lbl_1_rodata_19444, 0);
    p = fn_1_2561E8(arg1, sp4C);
    fn_1_256BC8(p, *(f32*)((char*)spring + 0x54));
    fn_1_2528AC(sp4C, -1);
    fn_1_256A7C(arg1, 0);
    fn_1_252930(sp40, lbl_1_rodata_19450, 0);
    p = fn_1_2561E8(arg1, sp40);
    fn_1_256BC8(p, *(f32*)((char*)spring + 0x50));
    fn_1_2528AC(sp40, -1);
    fn_1_256A7C(arg1, 0);
    fn_1_252930(sp34, lbl_1_rodata_1945C, 0);
    p = fn_1_2561E8(arg1, sp34);
    fn_1_256BC8(p, *(f32*)((char*)spring + 0x58));
    fn_1_2528AC(sp34, -1);
    fn_1_256A7C(arg1, 0);
    fn_1_252930(sp28, lbl_1_rodata_19464, 0);
    p = fn_1_2561E8(arg1, sp28);
    fn_1_256AE4(p, *(u8*)((char*)spring + 0x5C));
    fn_1_2528AC(sp28, -1);
    fn_1_256A7C(arg1, 0);
    fn_1_252930(sp1C, lbl_1_rodata_19474, 0);
    p = fn_1_2561E8(arg1, sp1C);
    fn_1_256AE4(p, *(u8*)((char*)spring + 0x5D));
    fn_1_2528AC(sp1C, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    fn_1_252930(sp10, lbl_1_rodata_19484, 1);
    p = fn_1_2561E8(arg1, sp10);
    fn_1_2528AC(sp10, -1);
    fn_1_256A7C(arg1, 0);
    (void)p;
}

extern "C" void fn_1_25167C(void* arg0, void* arg1) {
    u8 hasTwo = 1;
    u8 onComp = 1;
    u8 onExt = 1;
    f32 restitution;
    f32 restLength;
    f32 damping;
    f32 vecC0[4];
    f32 vecB0[4];
    char spA4[0xC];
    char sp98[0xC];
    char sp8C[0xC];
    char sp80[0xC];
    char sp74[0xC];
    char sp68[0xC];
    char sp5C[0xC];
    char sp50[0xC];
    char sp44[0xC];
    char sp38[0xC];
    char sp2C[0xC];
    char sp20[0xC];
    void* res;
    void* result;
    void* made;

    fn_1_255FD4(arg1, (char*)arg0 + 0x18);
    fn_1_2417E0(arg0, (char*)arg0 + 0x18);
    fn_1_252930(spA4, lbl_1_rodata_19408, 0);
    fn_1_25585C(arg1, spA4);
    fn_1_2528AC(spA4, -1);
    fn_1_255FD4(arg1, (char*)arg0 + 0x18);
    res = fn_1_253268(*(void**)((char*)arg0 + 0xF0), (char*)arg0 + 0x18);
    if (res != 0) {
        void** vt = *(void***)res;
        char* nm = ((char* (*)(void*))vt[0x1C / 4])(res);

        if (fn_1_239428(lbl_1_rodata_19490, nm) == 0) {
            *(void**)((char*)arg0 + 0xF8) = res;
        } else {
            *(void**)((char*)arg0 + 0xF8) = 0;
        }
    } else {
        *(void**)((char*)arg0 + 0xF8) = 0;
    }
    if (*(void**)((char*)arg0 + 0xF8) == 0) {
        fn_1_2417DC(lbl_1_rodata_194A4);
    }
    fn_1_252930(sp98, lbl_1_rodata_19414, 0);
    fn_1_25585C(arg1, sp98);
    fn_1_2528AC(sp98, -1);
    fn_1_255FD4(arg1, (char*)arg0 + 0x18);
    *(void**)((char*)arg0 + 0xFC) =
        fn_1_2531E4(*(void**)((char*)arg0 + 0xF0), (char*)arg0 + 0x18);
    if (*(void**)((char*)arg0 + 0xFC) == 0) {
        fn_1_2417DC(lbl_1_rodata_194D4);
    }
    fn_1_252930(sp8C, lbl_1_rodata_1941C, 0);
    fn_1_25585C(arg1, sp8C);
    fn_1_2528AC(sp8C, -1);
    fn_1_255C2C(arg1, vecC0);
    if (*(s32*)((char*)arg1 + 8) >= 0x546) {
        fn_1_252930(sp80, lbl_1_rodata_19424, 0);
        fn_1_25585C(arg1, sp80);
        fn_1_2528AC(sp80, -1);
        fn_1_2557A8(arg1, &hasTwo);
    }
    if (hasTwo != 0) {
        fn_1_252930(sp74, lbl_1_rodata_19434, 0);
        fn_1_25585C(arg1, sp74);
        fn_1_2528AC(sp74, -1);
        fn_1_255FD4(arg1, (char*)arg0 + 0x18);
        *(void**)((char*)arg0 + 0x100) =
            fn_1_2531E4(*(void**)((char*)arg0 + 0xF0), (char*)arg0 + 0x18);
        if (*(void**)((char*)arg0 + 0x100) == 0) {
            fn_1_2417DC(lbl_1_rodata_194D4);
        }
    }
    fn_1_252930(sp68, lbl_1_rodata_1943C, 0);
    fn_1_25585C(arg1, sp68);
    fn_1_2528AC(sp68, -1);
    fn_1_255C2C(arg1, vecB0);
    fn_1_252930(sp5C, lbl_1_rodata_19444, 0);
    fn_1_25585C(arg1, sp5C);
    fn_1_2528AC(sp5C, -1);
    fn_1_255EA8(arg1, &restitution);
    fn_1_252930(sp50, lbl_1_rodata_19450, 0);
    fn_1_25585C(arg1, sp50);
    fn_1_2528AC(sp50, -1);
    fn_1_255EA8(arg1, &restLength);
    fn_1_252930(sp44, lbl_1_rodata_1945C, 0);
    fn_1_25585C(arg1, sp44);
    fn_1_2528AC(sp44, -1);
    fn_1_255EA8(arg1, &damping);
    if (*(s32*)((char*)arg1 + 8) >= 0x8C) {
        fn_1_252930(sp38, lbl_1_rodata_19464, 0);
        fn_1_25585C(arg1, sp38);
        fn_1_2528AC(sp38, -1);
        fn_1_2557A8(arg1, &onComp);
        fn_1_252930(sp2C, lbl_1_rodata_19474, 0);
        fn_1_25585C(arg1, sp2C);
        fn_1_2528AC(sp2C, -1);
        fn_1_2557A8(arg1, &onExt);
    }
    if (hasTwo != 0) {
        made = fn_1_236D64(0x70, 0x11);
        *(s32*)((char*)made + 4) = 0x70;
        result = made;
        if (made != 0) {
            result = fn_1_26076C(
                made,
                *(void**)((char*)*(void**)((char*)arg0 + 0xFC) + 0x100),
                vecC0,
                *(void**)((char*)*(void**)((char*)arg0 + 0x100) + 0x100),
                vecB0, onComp, onExt, restLength, restitution, damping);
        }
    } else {
        made = fn_1_236D64(0x70, 0x11);
        *(s32*)((char*)made + 4) = 0x70;
        result = made;
        if (made != 0) {
            result = fn_1_26061C(
                made, vecB0,
                *(void**)((char*)*(void**)((char*)arg0 + 0xFC) + 0x100),
                vecC0, onComp, onExt, restLength, restitution, damping);
        }
    }
    *(void**)((char*)arg0 + 0xF4) = result;
    fn_1_23A71C(lbl_1_bss_66474, result);
    fn_1_252930(sp20, lbl_1_rodata_19484, 0);
    fn_1_25585C(arg1, sp20);
    fn_1_2528AC(sp20, -1);
    fn_1_2886FC(*(void**)((char*)*(void**)((char*)arg0 + 0xF8) + 0x104),
                result, 0);
}
