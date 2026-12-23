// REL unit .text 0x23C948..0x23CA98: allocates a 0xB8 pool
// object through fn_8004E088 (third arg the word at
// lbl_802334E4), initialises it through fn_800525D4, stamps
// the igArenaMemoryPool vtable then the 343B8 vtable, reads
// the result word at the lbl_802329D0+0x390 offset, releases
// the +0x94/+0x60/+0x10 ref objects (0x7FFFFF count test),
// restores the pool vtable and frees through fn_8004E0AC.

typedef unsigned int u32;
typedef signed long s32;

extern void* lbl_802329D0;
extern s32 lbl_802334E4;
extern char lbl_1_data_343B8[];
extern char __vt__igArenaMemoryPool[];

struct RefObj {
    void* vt;
    u32 refs;
};

extern "C" {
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

extern "C" s32 fn_1_23C948() {
    char* obj = (char*)fn_8004E088(0xB8, 0, lbl_802334E4);
    if (obj != 0) {
        fn_800525D4(obj);
        *(void**)(obj + 0) = __vt__igArenaMemoryPool;
        *(void**)(obj + 0x10) = 0;
        *(void**)(obj + 0x60) = 0;
        *(void**)(obj + 0) = lbl_1_data_343B8;
        *(void**)(obj + 0x94) = 0;
    }
    s32 result = *(s32*)(obj + *(s32*)((char*)lbl_802329D0 + 0x390));
    if (obj != 0) {
        *(void**)(obj + 0) = lbl_1_data_343B8;
        if (obj + 0x94 != 0) {
            releaseRef((RefObj*)*(void**)(obj + 0x94));
        }
        *(void**)(obj + 0) = __vt__igArenaMemoryPool;
        if (obj + 0x60 != 0) {
            releaseRef((RefObj*)*(void**)(obj + 0x60));
        }
        if (obj + 0x10 != 0) {
            releaseRef((RefObj*)*(void**)(obj + 0x10));
        }
        fn_8004E0AC(obj);
    }
    return result;
}
