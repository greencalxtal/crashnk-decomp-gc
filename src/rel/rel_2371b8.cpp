// REL unit .text 0x2371B8..0x2373A8: fn_1_2371B8 allocates the
// 12-byte registry list head at lbl_1_bss_65380, fn_1_237200
// releases its entries and the head, fn_1_2372CC appends an
// 8-byte entry, fn_1_237358 returns the low word of OSGetTime
// and fn_1_23737C returns a constant.

typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed long s32;

extern void* lbl_1_bss_65380;

extern "C" {
void fn_1_2371B8();
void fn_1_237200();
void fn_1_2372CC(s32 arg0, s32 arg1);
u32 fn_1_237358();
s32 fn_1_23737C();
void* fn_80006E4C(int size);
u64 OSGetTime();
void fn_1_236A84(void* listObj, s32 n, int elem);
void fn_1_236F64(void* p, u32 size, int n);
void fn_80006E00(void* p);
}

extern "C" void fn_1_2371B8() {
    char* obj = (char*)fn_80006E4C(0xC);
    if (obj != 0) {
        *(s32*)(obj + 0) = 0;
        *(s32*)(obj + 4) = 0;
        *(u32*)(obj + 8) = 0x80000000;
    }
    lbl_1_bss_65380 = obj;
}

extern "C" void fn_1_237200() {
    char* head = (char*)lbl_1_bss_65380;
    s32 i = 0;
    s32 off = 0;
    while (i < *(s32*)(head + 4)) {
        char* entry = *(char**)(*(char**)(head + 0) + off);
        if (entry != 0) {
            ((void (**)(void*, int))*(void**)entry)[8 / 4](entry, 1);
        }
        *(s32*)(*(char**)(head + 0) + off + 4) = 0;
        i++;
        off += 8;
    }
    char* head2 = (char*)lbl_1_bss_65380;
    if (head2 != 0) {
        u32 cap = *(u32*)(head2 + 8);
        if ((cap & 0x80000000) == 0) {
            fn_1_236F64(*(void**)(head2 + 0), cap * 8, 4);
        }
        fn_80006E00(head2);
    }
    lbl_1_bss_65380 = 0;
}

extern "C" void fn_1_2372CC(s32 arg0, s32 arg1) {
    char* head = (char*)lbl_1_bss_65380;
    s32 count = *(s32*)(head + 4);
    if (count == (s32)(*(u32*)(head + 8) & 0x7FFFFFFF)) {
        s32 grow = count != 0 ? count * 2 : 1;
        fn_1_236A84(head, grow, 8);
    }
    s32 oldCount = *(s32*)(head + 4);
    *(s32*)(head + 4) = oldCount + 1;
    char* entry = *(char**)(head + 0) + oldCount * 8;
    *(s32*)(entry + 0) = arg0;
    *(s32*)(entry + 4) = arg1;
}

extern "C" u32 fn_1_237358() {
    return (u32)OSGetTime();
}

extern "C" s32 fn_1_23737C() {
    return 0x0269FB20;
}
