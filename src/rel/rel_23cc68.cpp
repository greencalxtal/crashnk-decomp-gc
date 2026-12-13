// REL unit .text 0x23CC68..0x23CE84: fn_1_23CC68 registers the
// IgArenaMemoryPoolExceptionWrapper fields through
// fn_80056B18/fn_800566BC/fn_80056674/fn_80056738 (lazy
// fn_800575B0 id in lbl_802339E0 stamped at +0x38, byte 1 at
// +0x34); fn_1_23CD34 allocates a 0x90 pool object through
// fn_8004E088, initialises it through fn_800525D4, stamps the
// igMallocMemoryPool vtable then the 34550 vtable, releases the
// +0x6C/+0x44/+0xC ref objects and frees through fn_8004E0AC.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern s32 lbl_1_bss_65490;
extern s32 lbl_802334E4;
extern u32 lbl_802339E0;
extern void* lbl_802329D0;
extern char lbl_1_data_342F0[];
extern char lbl_1_data_34550[];
extern char __vt__igMallocMemoryPool[];

struct RefObj {
    void* vt;
    u32 refs;
};

extern "C" {
void fn_1_23CC68();
s32 fn_1_23CD34();
s32 fn_80056B18(s32 obj, void* data);
void fn_800566BC(s32 obj, void* data, int two);
void* fn_80056674(s32 obj, s32 index);
u32 fn_800575B0(s32 value);
void fn_80056738(s32 obj, void* a, void* b, void* c, s32 index);
void* fn_8004E088(int size, int zero, s32 word);
void fn_800525D4(void* obj);
void fn_800590E4(void* p);
void fn_8004E0AC(void* obj);
}

static inline void releaseRef(RefObj* p) {
    if (p != 0) {
        p->refs--;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" void fn_1_23CC68() {
    s32 temp29 = lbl_1_bss_65490;
    char* data = lbl_1_data_342F0;
    s32 temp28 = fn_80056B18(temp29, data);
    fn_800566BC(temp29, data + 0x2C, 2);
    char* temp31 = (char*)fn_80056674(temp29, temp28 + 1);
    if (lbl_802339E0 == 0) {
        lbl_802339E0 = fn_800575B0(*(s32*)((char*)lbl_802329D0 + 0x34));
    }
    *(u32*)(temp31 + 0x38) = lbl_802339E0;
    *(u8*)(temp31 + 0x34) = 1;
    fn_80056738(temp29, data + 0x48, data + 0x50, data + 0x58, temp28);
}

extern "C" s32 fn_1_23CD34() {
    char* obj = (char*)fn_8004E088(0x90, 0, lbl_802334E4);
    if (obj != 0) {
        fn_800525D4(obj);
        *(void**)(obj + 0) = __vt__igMallocMemoryPool;
        *(void**)(obj + 0xC) = 0;
        *(void**)(obj + 0x44) = 0;
        *(void**)(obj + 0) = lbl_1_data_34550;
        *(void**)(obj + 0x6C) = 0;
    }
    s32 result = *(s32*)(obj + *(s32*)((char*)lbl_802329D0 + 0x390));
    if (obj != 0) {
        *(void**)(obj + 0) = lbl_1_data_34550;
        if (obj + 0x6C != 0) {
            releaseRef((RefObj*)*(void**)(obj + 0x6C));
        }
        if (obj != 0) {
            *(void**)(obj + 0) = __vt__igMallocMemoryPool;
            if (obj + 0x44 != 0) {
                releaseRef((RefObj*)*(void**)(obj + 0x44));
            }
            if (obj + 0xC != 0) {
                releaseRef((RefObj*)*(void**)(obj + 0xC));
            }
        }
        fn_8004E0AC(obj);
    }
    return result;
}
