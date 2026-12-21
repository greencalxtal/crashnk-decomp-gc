// REL unit .text 0x214034..0x214160 (split out of auto/tu_214034):
//   fn_1_214034: virtual slot 22 (+0x58) call on self, clears +0x44 and +0xC,
//     rebuilds the flag bit 0x8 of +0x18 from (flags & 8) && result, and
//     calls fn_1_2149E4(+0x48, self) when the result is 0.
//   fn_1_2140C4: swaps the refcounted handle at +0x14 for arg1 (bumping
//     arg1's count, releasing the old handle through fn_800590E4) and sets
//     bit 0x4 of +0x8. Returns 0 when +0x14 is already set.

extern "C" {
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef u8 (*VFn)(void*);

void fn_1_2149E4(void* a, void* b);
void fn_800590E4(void* p);

u8 fn_1_214034(char* self);
s32 fn_1_2140C4(char* self, char* arg1);

u8 fn_1_214034(char* self) {
    u8 ret = (*(VFn**)self)[22](self);
    *(s32*)(self + 0x44) = 0;
    *(s32*)(self + 0xC) = 0;
    u32 flags = *(u32*)(self + 0x18);
    s32 r5 = 0;
    if (((flags >> 3) & 1) && ret != 0) {
        r5 = 1;
    }
    *(u32*)(self + 0x18) = (flags & 0xFFFFFFF7) | ((r5 * 8) & 0x7F8);
    if (ret == 0) {
        fn_1_2149E4(*(void**)(self + 0x48), self);
    }
    return ret;
}

s32 fn_1_2140C4(char* self, char* arg1) {
    if (*(char**)(self + 0x14) != 0) {
        return 0;
    }
    if (arg1 != 0) {
        *(s32*)(arg1 + 4) = *(s32*)(arg1 + 4) + 1;
    }
    char* old = *(char**)(self + 0x14);
    if (old != 0) {
        volatile s32* cnt = (s32*)(old + 4);
        *cnt = *cnt - 1;
        if ((*cnt & 0x7FFFFF) == 0) {
            fn_800590E4(old);
        }
    }
    *(char**)(self + 0x14) = arg1;
    *(u32*)(self + 0x8) = (*(u32*)(self + 0x8) & 0xFFFFFFFB) | 4;
    return 1;
}
}
