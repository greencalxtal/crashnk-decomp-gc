// REL unit .text 0x1EEB38-0x1EEBE4: releases every entry of the list at self+0x8
// (entries at list+0x10, count at list+0x8), then zeroes the array and the count.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define FLD(p, off) (*(void**)((u8*)(p) + (off)))
#define FLDU(p, off) (*(u32*)((u8*)(p) + (off)))

extern "C" {
void fn_800590E4(void* p);
}

static void release(void* p) {
    if (p && ((FLDU(p, 4) -= 1) & 0x7FFFFF) == 0) fn_800590E4(p);
}

extern "C" void fn_1_1EEB38(void* self) {
    void* list = FLD(self, 0x8);
    s32 n = (s32)FLDU(list, 0x8);
    for (s32 i = 0; i < n; i++) {
        release(((void**)FLD(list, 0x10))[i]);
    }
    s32 m = (s32)FLDU(list, 0x8);
    for (s32 i = 0; i < m; i++) {
        ((void**)FLD(list, 0x10))[i] = 0;
    }
    FLDU(list, 0x8) = 0;
}
