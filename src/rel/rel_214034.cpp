// REL unit .text 0x214034..0x214160: fn_1_214034 polls vtable slot
// +0x58, clears +0x44/+0xC, rewrites bit 3 of +0x18 from the poll
// result and the old bit, and calls fn_1_2149E4 when the poll fails;
// fn_1_2140C4 installs arg1 at +0x14 when empty (addref, release old,
// set bit 2 of +8) and returns whether it installed.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;

extern "C" void fn_800590E4(void* p);
extern "C" void fn_1_2149E4(void* a, void* b);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

extern "C" u8 fn_1_214034(void* arg0) {
    char* p = (char*)arg0;
    u8 result = ((u8 (**)(void*))*(void**)arg0)[0x58 / 4](arg0);
    *(u32*)(p + 0x44) = 0;
    *(u32*)(p + 0xC) = 0;
    u32 flags = *(u32*)(p + 0x18);
    s32 var = 0;
    if (((flags >> 3) & 1) && result != 0) {
        var = 1;
    }
    *(u32*)(p + 0x18) = (flags & ~8u) | ((var * 8) & 0x7F8);
    if (result == 0) {
        fn_1_2149E4(*(void**)(p + 0x48), arg0);
    }
    return result;
}

extern "C" s32 fn_1_2140C4(void* arg0, void* arg1_) {
    char* p = (char*)arg0;
    RefObj* arg1 = (RefObj*)arg1_;
    if (*(void**)(p + 0x14) != 0) {
        return 0;
    }
    if (arg1 != 0) {
        arg1->refs++;
    }
    RefObj* old = *(RefObj**)(p + 0x14);
    if (old != 0) {
        old->refs--;
        if ((old->refs & 0x7FFFFF) == 0) fn_800590E4(old);
    }
    *(void**)(p + 0x14) = arg1;
    u32* flags = (u32*)(p + 8);
    *flags = (*flags & ~4u) | 4u;
    return 1;
}
