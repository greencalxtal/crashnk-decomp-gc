// REL unit .text 0x2153D4..0x215618: fn_1_2153D4 grows the +0x38
// container to the +0x1C count (fn_800282F4 resize, stride 0x17C)
// and forwards element arg1 to fn_1_215E24; fn_1_21545C brings up
// AR/AI/MIX/AX audio and allocates the +0x2C buffer; fn_1_2155B8
// tears it down in reverse.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" {
void fn_800282F4(void* vec, s32 n, s32 elem);
void fn_1_215E24(void* item, s32 a, s32 b);
u8 fn_1_213220();
void fn_1_213380(void* arg0);
void ARInit(void* arena, int mode, void** out);
void ARQInit();
void AIInit(int arg);
void fn_80177E28();
void MIXInit();
void fn_801795E4(void* fn);
void AXSetCompressor(int v);
void AXSetMode(int v);
s32 OSGetSoundMode();
void fn_8016B450(int v);
void* fn_1_215A04(void* buf, int size);
void* memset(void* dst, int v, u32 n);
void fn_1_215A44(void* buf, void* a, void* b, int size);
u8 fn_1_216F14(void* arg0);
u8 fn_1_2156E8(void* arg0);
void fn_1_21584C();
void fn_1_216FA4(void* arg0);
void fn_1_215A34(void* buf, void* a, int size);
void fn_8016B44C();
void fn_80177E64();
void fn_80175B58();
void fn_80177CC0();
void ARReset();
void fn_1_2152B0();
extern void* lbl_1_bss_5D550;
extern char lbl_1_bss_5D570[];
}

extern "C" void fn_1_2153D4(void* arg0, s32 arg1, s32 arg2, s32 arg3) {
    char* p = (char*)arg0;
    char* cont = *(char**)(p + 0x38);
    s32 want = *(s32*)(*(char**)(p + 0x1C) + 8);
    if (want >= 0) {
        if (want <= *(s32*)(cont + 0xC)) {
            *(s32*)(cont + 8) = want;
        } else {
            fn_800282F4(cont, want, 0x17C);
        }
    }
    fn_1_215E24(*(char**)(cont + 0x10) + arg1 * 0x17C, arg2, arg3);
}

extern "C" s32 fn_1_21545C(void* arg0) {
    char* p = (char*)arg0;
    if (fn_1_213220() == 0) {
        return 0;
    }
    u32* flags = (u32*)(p + 8);
    *flags = *flags & ~1u;
    void* holder = lbl_1_bss_5D550;
    ARInit(lbl_1_bss_5D570, 4, &lbl_1_bss_5D550);
    ARQInit();
    AIInit(0);
    fn_80177E28();
    MIXInit();
    fn_801795E4((void*)fn_1_2152B0);
    AXSetCompressor(0);
    AXSetMode(2);
    fn_8016B450(OSGetSoundMode() == 0 ? 3 : 0);
    *(void**)(p + 0x28) = fn_1_215A04(p + 0x2C, 0x100);
    void* slotObj = *(void**)((char*)holder + 0x20);
    void* result = ((void* (**)(void*, int, int))*(void**)slotObj)[0xB8 / 4](slotObj, 0x100, 0x20);
    memset(result, 0, 0x100);
    fn_1_215A44(p + 0x2C, *(void**)(p + 0x28), result, 0x100);
    void* slotObj2 = *(void**)((char*)holder + 0x20);
    ((void (**)(void*, void*))*(void**)slotObj2)[0xE4 / 4](slotObj2, result);
    if (fn_1_216F14(*(void**)(p + 0x10)) == 0) {
        return 0;
    }
    if (fn_1_2156E8(arg0) == 0) {
        return 0;
    }
    *flags = (*flags & ~1u) | 1u;
    return 1;
}

extern "C" void fn_1_2155B8(void* arg0) {
    char* p = (char*)arg0;
    fn_1_21584C();
    fn_1_216FA4(*(void**)(p + 0x10));
    fn_1_215A34(p + 0x2C, *(void**)(p + 0x28), 0x100);
    fn_8016B44C();
    fn_80177E64();
    fn_80175B58();
    fn_80177CC0();
    ARReset();
    fn_1_213380(arg0);
}
