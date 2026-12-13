// REL unit .text 0x22D0C4..0x22D2FC: fn_1_22D0C4 ensures the global
// at lbl_1_bss_60978 (fn_1_22CC40 when null or bit 2 of +0x24 clear),
// validates arg1 against it, then appends arg1's +0x14/+0x18 list
// items pairwise into arg0's +0x10/+0x14 lists; fn_1_22D1BC releases
// and zeroes both of arg0's lists.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

extern "C" {
void fn_1_22CC40(void* arg);
u8 fn_8005A5AC(void* obj, void* tag);
void fn_8005B9F8(void* list, void* item);
void fn_800590E4(void* p);
extern void* lbl_1_bss_60978;
}

extern "C" s32 fn_1_22D0C4(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    if (lbl_1_bss_60978 == 0 || (*(u32*)((char*)lbl_1_bss_60978 + 0x24) & 4) == 0) {
        fn_1_22CC40(lbl_1_bss_60978);
    }
    if (fn_8005A5AC(arg1_, lbl_1_bss_60978) == 0) {
        return 0;
    }
    void* validated = arg1_;
    if (validated == 0 || fn_8005A5AC(validated, lbl_1_bss_60978) == 0) {
        validated = 0;
    }
    char* srcA = *(char**)((char*)validated + 0x14);
    char* srcB = *(char**)((char*)validated + 0x18);
    s32 count = *(s32*)(srcB + 8);
    for (s32 i = 0; i < count; i++) {
        fn_8005B9F8(*(void**)(arg0 + 0x10), *(void**)(*(char**)(srcA + 0x10) + i * 4));
        fn_8005B9F8(*(void**)(arg0 + 0x14), *(void**)(*(char**)(srcB + 0x10) + i * 4));
    }
    return 1;
}

static inline void clearList(char* list) {
    s32 count = *(s32*)(list + 8);
    void** items = *(void***)(list + 0x10);
    for (s32 i = 0; i < count; i++) {
        RefObj* item = (RefObj*)items[i];
        if (item != 0) {
            item->refs--;
            if ((item->refs & 0x7FFFFF) == 0) fn_800590E4(item);
        }
    }
    s32 n = *(s32*)(list + 8);
    s32 off = 0;
    s32 ctr = n;
    if (n > 0) {
        do {
            items[off / 4] = 0;
            off += 4;
            ctr--;
        } while (ctr != 0);
    }
    *(s32*)(list + 8) = 0;
}

extern "C" void fn_1_22D1BC(void* arg0) {
    clearList(*(char**)((char*)arg0 + 0x10));
    clearList(*(char**)((char*)arg0 + 0x14));
}
