// REL unit .text 0x251D74..0x252354 (from tu_251d74).
//
// fn_1_251D74(arg0, arg1): StiffSpring serialize (pattern as
// rel_2511e4): BEGIN_CONSTRAINT/StiffSpring chained,
// 256DA8(arg1, *(arg0+0x14)); depth++ at arg1+0x78; TWO_BODIED
// 256AE4(chain, hasTwo) with hasTwo = (*(arg0+0xF8)!=0) (neg/or/
// srwi); RIGID_BODY_A 256DA8(chain, *(*(arg0+0xF4)+0x14));
// LOCAL_POINT_A fn_1_256920(chain, *(arg0+0xFC)+0x30) (2-arg);
// if hasTwo: RIGID_BODY_B 256DA8(chain, *(*(arg0+0xF8)+0x14));
// LOCAL_POINT_B 256920(chain, *(arg0+0xFC)+0x40);
// SPRING_LENGTH fn_1_256BC8(chain, *(f32*)(*(arg0+0xFC)+0x2C))
// (r3 is the chain return - m2c passed the struct). Depth--,
// END_CONSTRAINT flag 0.
// fn_1_252018(arg0, arg1): parse. byte flag at sp+0x10 init 1.
// 255FD4/2417E0 prologue. Gate *(arg1+8)>=0x532: TWO_BODIED read
// fn_1_2557A8(arg1,&flag). RIGID_BODY_A: *(arg0+0xF4) =
// fn_1_2531E4(*(*(arg0+0xF0)+0xF0), arg0+0x18) (double deref -
// asm lwz r3,0xF0 twice; differs from 25167C's single deref),
// null -> 2417DC(ro1957C). LOCAL_POINT_A vec fn_1_255C2C(arg1,
// &vec80). If flag: RIGID_BODY_B *(arg0+0xF8) = same 2531E4,
// null -> 2417DC(ro195AC). LOCAL_POINT_B vec70. SPRING_LENGTH
// float fn_1_255EA8(arg1,&sp14). Alloc-first 0x50/0x11:
// if flag: fn_1_2614B4(made, *(*(arg0+0xF4)+0x100),
// *(*(arg0+0xF8)+0x100)) else fn_1_2614B4(made,
// *(*(arg0+0xF4)+0x100), 0) (r3=alloc - m2c dropped it).
// *(arg0+0xFC)=result; *(FC+0x2C)=springLen; vecA -> FC+0x30..3C,
// vecB -> FC+0x40..4C; fn_1_258F78(result); fn_1_23A71C(
// *lbl_1_bss_66474, result). END_CONSTRAINT flag 0 (no 2886FC
// call in this parse - verified in asm).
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
extern char lbl_1_rodata_194F0[];
extern char lbl_1_rodata_194FC[];
extern char lbl_1_rodata_19510[];
extern char lbl_1_rodata_1951C[];
extern char lbl_1_rodata_1952C[];
extern char lbl_1_rodata_1953C[];
extern char lbl_1_rodata_1954C[];
extern char lbl_1_rodata_1955C[];
extern char lbl_1_rodata_1956C[];
extern char lbl_1_rodata_1957C[];
extern char lbl_1_rodata_195AC[];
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
void* fn_1_2531E4(void* a, void* b);
void fn_1_2417DC(char* msg);
void* fn_1_236D64(int size, int align);
void* fn_1_2614B4(void* self, void* a, void* b);
void fn_1_258F78(void* a);
void fn_1_23A71C(void* a, void* b);
}

extern "C" void fn_1_251D74(void* arg0, void* arg1) {
    char sp68[0xC];
    char sp5C[0xC];
    char sp50[0xC];
    char sp44[0xC];
    char sp38[0xC];
    char sp2C[0xC];
    char sp20[0xC];
    char sp14[0xC];
    char sp8[0xC];
    void* p;
    s32 hasTwo = (*(void**)((char*)arg0 + 0xF8) != 0) ? 1 : 0;
    void* fc = *(void**)((char*)arg0 + 0xFC);

    fn_1_252930(sp68, lbl_1_rodata_194FC, 0);
    fn_1_252930(sp5C, lbl_1_rodata_194F0, 0);
    p = fn_1_2561E8(arg1, sp68);
    p = fn_1_2561E8(p, sp5C);
    fn_1_256DA8(p, *(void**)((char*)arg0 + 0x14));
    fn_1_2528AC(sp5C, -1);
    fn_1_2528AC(sp68, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) + 1;
    fn_1_252930(sp50, lbl_1_rodata_19510, 0);
    p = fn_1_2561E8(arg1, sp50);
    fn_1_256AE4(p, hasTwo);
    fn_1_2528AC(sp50, -1);
    fn_1_256A7C(arg1, 0);
    fn_1_252930(sp44, lbl_1_rodata_1951C, 0);
    p = fn_1_2561E8(arg1, sp44);
    fn_1_256DA8(p, *(void**)((char*)*(void**)((char*)arg0 + 0xF4) + 0x14));
    fn_1_2528AC(sp44, -1);
    fn_1_256A7C(arg1, 0);
    fn_1_252930(sp38, lbl_1_rodata_1952C, 0);
    p = fn_1_2561E8(arg1, sp38);
    fn_1_256920(p, (char*)fc + 0x30);
    fn_1_2528AC(sp38, -1);
    fn_1_256A7C(arg1, 0);
    if (hasTwo != 0) {
        fn_1_252930(sp2C, lbl_1_rodata_1953C, 0);
        p = fn_1_2561E8(arg1, sp2C);
        fn_1_256DA8(p, *(void**)((char*)*(void**)((char*)arg0 + 0xF8) + 0x14));
        fn_1_2528AC(sp2C, -1);
        fn_1_256A7C(arg1, 0);
    }
    fn_1_252930(sp20, lbl_1_rodata_1954C, 0);
    p = fn_1_2561E8(arg1, sp20);
    fn_1_256920(p, (char*)fc + 0x40);
    fn_1_2528AC(sp20, -1);
    fn_1_256A7C(arg1, 0);
    fn_1_252930(sp14, lbl_1_rodata_1955C, 0);
    p = fn_1_2561E8(arg1, sp14);
    fn_1_256BC8(p, *(f32*)((char*)fc + 0x2C));
    fn_1_2528AC(sp14, -1);
    fn_1_256A7C(arg1, 0);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    fn_1_252930(sp8, lbl_1_rodata_1956C, 0);
    p = fn_1_2561E8(arg1, sp8);
    fn_1_2528AC(sp8, -1);
    fn_1_256A7C(arg1, 0);
    (void)p;
}

extern "C" void fn_1_252018(void* arg0, void* arg1) {
    u8 flag = 1;
    f32 springLen;
    f32 vecA[4];
    f32 vecB[4];
    char sp60[0xC];
    char sp54[0xC];
    char sp48[0xC];
    char sp3C[0xC];
    char sp30[0xC];
    char sp24[0xC];
    char sp18[0xC];
    void* made;
    void* result;
    void* fc;

    fn_1_255FD4(arg1, (char*)arg0 + 0x18);
    fn_1_2417E0(arg0, (char*)arg0 + 0x18);
    if (*(s32*)((char*)arg1 + 8) >= 0x532) {
        fn_1_252930(sp60, lbl_1_rodata_19510, 0);
        fn_1_25585C(arg1, sp60);
        fn_1_2528AC(sp60, -1);
        fn_1_2557A8(arg1, &flag);
    }
    fn_1_252930(sp54, lbl_1_rodata_1951C, 0);
    fn_1_25585C(arg1, sp54);
    fn_1_2528AC(sp54, -1);
    fn_1_255FD4(arg1, (char*)arg0 + 0x18);
    *(void**)((char*)arg0 + 0xF4) = fn_1_2531E4(
        *(void**)((char*)*(void**)((char*)arg0 + 0xF0) + 0xF0),
        (char*)arg0 + 0x18);
    if (*(void**)((char*)arg0 + 0xF4) == 0) {
        fn_1_2417DC(lbl_1_rodata_1957C);
    }
    fn_1_252930(sp48, lbl_1_rodata_1952C, 0);
    fn_1_25585C(arg1, sp48);
    fn_1_2528AC(sp48, -1);
    fn_1_255C2C(arg1, vecA);
    if (flag != 0) {
        fn_1_252930(sp3C, lbl_1_rodata_1953C, 0);
        fn_1_25585C(arg1, sp3C);
        fn_1_2528AC(sp3C, -1);
        fn_1_255FD4(arg1, (char*)arg0 + 0x18);
        *(void**)((char*)arg0 + 0xF8) = fn_1_2531E4(
            *(void**)((char*)*(void**)((char*)arg0 + 0xF0) + 0xF0),
            (char*)arg0 + 0x18);
        if (*(void**)((char*)arg0 + 0xF8) == 0) {
            fn_1_2417DC(lbl_1_rodata_195AC);
        }
    }
    fn_1_252930(sp30, lbl_1_rodata_1954C, 0);
    fn_1_25585C(arg1, sp30);
    fn_1_2528AC(sp30, -1);
    fn_1_255C2C(arg1, vecB);
    fn_1_252930(sp24, lbl_1_rodata_1955C, 0);
    fn_1_25585C(arg1, sp24);
    fn_1_2528AC(sp24, -1);
    fn_1_255EA8(arg1, &springLen);
    if (flag != 0) {
        made = fn_1_236D64(0x50, 0x11);
        *(s32*)((char*)made + 4) = 0x50;
        result = made;
        if (made != 0) {
            result = fn_1_2614B4(
                made,
                *(void**)((char*)*(void**)((char*)arg0 + 0xF4) + 0x100),
                *(void**)((char*)*(void**)((char*)arg0 + 0xF8) + 0x100));
        }
    } else {
        made = fn_1_236D64(0x50, 0x11);
        *(s32*)((char*)made + 4) = 0x50;
        result = made;
        if (made != 0) {
            result = fn_1_2614B4(
                made,
                *(void**)((char*)*(void**)((char*)arg0 + 0xF4) + 0x100), 0);
        }
    }
    *(void**)((char*)arg0 + 0xFC) = result;
    fc = result;
    *(f32*)((char*)fc + 0x2C) = springLen;
    *(f32*)((char*)fc + 0x30) = vecA[0];
    *(f32*)((char*)fc + 0x34) = vecA[1];
    *(f32*)((char*)fc + 0x38) = vecA[2];
    *(f32*)((char*)fc + 0x3C) = vecA[3];
    *(f32*)((char*)fc + 0x40) = vecB[0];
    *(f32*)((char*)fc + 0x44) = vecB[1];
    *(f32*)((char*)fc + 0x48) = vecB[2];
    *(f32*)((char*)fc + 0x4C) = vecB[3];
    fn_1_258F78(fc);
    fn_1_23A71C(lbl_1_bss_66474, fc);
    fn_1_252930(sp18, lbl_1_rodata_1956C, 0);
    fn_1_25585C(arg1, sp18);
    fn_1_2528AC(sp18, -1);
}
