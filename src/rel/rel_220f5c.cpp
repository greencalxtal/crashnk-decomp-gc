// REL unit .text 0x220F5C..0x22110C: resolve the +0x20 list head
// through fn_8005A5AC(var, lbl_1_bss_58950), grow it by arg1*arg2
// entries (rounding the target up by the +0x2C stride via a slot
// +0x58 call and fn_1_1E9238), notify items via slot +0x68, then
// slot +0x90/+0x94 over the new range and advance +0x30 by arg1*arg2.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" {
u8 fn_8005A5AC(void* obj, int tag);
void fn_1_1E9238(void* list, u32 a, u32 b, int zero1, int zero2);
extern s32 lbl_1_bss_58950;
extern s32 lbl_1_bss_58960;
extern char lbl_80239B10[];
}

extern "C" void fn_1_220F5C(void* arg0, s32 arg1, u32 arg2, u32* arg3, s32* arg4) {
    char* p = (char*)arg0;
    void* slotObj = **(void***)(*(char**)(p + 0x20) + 0x10);
    void* var31 = slotObj;
    if (var31 == 0 || fn_8005A5AC(var31, lbl_1_bss_58950) == 0) {
        var31 = 0;
    }
    s32 total = arg1 * (s32)arg2;
    void* entry = *(void**)((char*)var31 + lbl_1_bss_58960 * 4 + 0x34);
    u32 cur = *(u32*)((char*)entry + 0xC);
    if (cur < *(u32*)(p + 0x30) + (u32)total) {
        u32 stride = *(u32*)(p + 0x2C);
        u32 target = cur + stride * ((stride + total - 1) / stride);
        u32 viaSlot = ((u32 (**)(void*, u32))*(void**)entry)[0x58 / 4](entry, stride);
        fn_1_1E9238(var31, viaSlot, target, 0, 0);
        for (u32 i = *(u32*)(p + 0x30); i < target; i++) {
            void* item = *(void**)((char*)var31 + lbl_1_bss_58960 * 4 + 0x34);
            ((void (**)(void*, u32, void*))*(void**)item)[0x68 / 4](item, i, (void*)lbl_80239B10);
        }
    }
    s32 base = *(s32*)((char*)var31 + 0x18);
    ((void (**)(void*, int, s32, int))*(void**)var31)[0x90 / 4](var31, 4, base + (s32)arg2, 0);
    for (u32 i = 0; i < arg2; i++) {
        ((void (**)(void*, s32, s32))*(void**)var31)[0x94 / 4](var31, base + i, arg1);
    }
    *arg3 = *(u32*)(p + 0x30);
    *arg4 = total;
    *(u32*)(p + 0x30) = *(u32*)(p + 0x30) + (u32)total;
}
