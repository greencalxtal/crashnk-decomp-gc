// REL unit .text 0x2A138C..0x2A15D8 (carved from auto/tu_2a138c):
// fn_1_2A138C registers both +0x18-linked objects of every 0x80
// arg0 entry into the arg1 map (slot +4 stamped -1) and stamps
// sequential indices along its list; fn_1_2A145C builds that map
// under arg0+4 (alloc fn_1_236D64(0x1C,0xD) at +0x14, fn_1_2A85A8
// on success) then inserts both keys (flag-byte swap) via
// fn_1_2A184C/fn_1_2A18FC, finishing with fn_1_2A8954/fn_1_2A1CC8.
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;
#define NULL 0

extern "C" {
void fn_1_2A138C(void *arg0, void *arg1);
void *fn_1_2A145C(void *arg0, void *arg1);
void *fn_1_236D64(u32 arg0, int align);
void fn_1_23A7E4(void **arg0);
void *fn_1_2A184C(void *arg0, u32 *arg1, void *arg2);
s32 fn_1_2A18FC(s32 *arg0, s32 *arg1, s32 arg2, s32 *arg3, s32 arg4);
s32 fn_1_2A1CC8(s32 *arg0, s32 arg1);
void fn_1_2A1D88(void *arg0, void *arg1, void *arg2);
void fn_1_2A85A8(void *arg0);
void fn_1_2A8954(void *arg0, s32 *arg1, s32 arg2);

void fn_1_2A138C(void *arg0, void *arg1) {
    void *walker = *(void **)((char *)arg0 + 8);
    void *end = (void *)((char *)walker + (*(u32 *)((char *)arg0 + 4) << 7));
    void *obj;
    u32 word;
    while (walker != end) {
        obj = *(void **)((char *)walker + 8);
        word = *(u32 *)((char *)obj + 0x18);
        *(u32 *)((char *)fn_1_2A184C(arg1, &word, obj) + 4) = (u32)-1;
        obj = *(void **)((char *)walker + 0xC);
        word = *(u32 *)((char *)obj + 0x18);
        *(u32 *)((char *)fn_1_2A184C(arg1, &word, obj) + 4) = (u32)-1;
        walker = (void *)((char *)walker + 0x80);
    }
    void *cursor = *(void **)((char *)arg1 + 0xC);
    void *listEnd = (void *)((char *)arg1 + 4);
    s32 idx = 0;
    while (cursor != listEnd) {
        *(u32 *)((char *)cursor + 0x10) = (u32)idx;
        fn_1_23A7E4(&cursor);
        idx += 1;
    }
}

void *fn_1_2A145C(void *arg0, void *arg1) {
    s32 sp8;
    s32 spC;
    s32 block[3];
    s32 pair[2];
    void *src;
    void *walker;
    void *end;
    void *objA;
    void *objB;
    u32 wordA;
    u32 wordB;
    u8 flag;
    void *alloc;

    *(void **)((char *)arg0 + 0x0) = arg1;
    fn_1_2A1D88((void *)((char *)arg0 + 4), &sp8, &spC);
    alloc = fn_1_236D64(0x1C, 0xD);
    if (alloc != 0) {
        fn_1_2A85A8(alloc);
    }
    *(void **)((char *)arg0 + 0x14) = alloc;
    fn_1_2A138C(*(void **)((char *)arg0 + 0x0), (void *)((char *)arg0 + 4));
    block[0] = 0;
    block[1] = 0;
    block[2] = 0;
    src = *(void **)((char *)arg0 + 0x0);
    walker = *(void **)((char *)src + 8);
    end = (void *)((char *)walker + (*(u32 *)((char *)src + 4) << 7));
    while (walker != end) {
        objA = *(void **)((char *)(*(void **)((char *)walker + 8)) + 0x18);
        objB = *(void **)((char *)(*(void **)((char *)walker + 0xC)) + 0x18);
        wordA = (u32)objA;
        wordB = (u32)objB;
        flag = *(u8 *)((char *)objA + 0x18);
        if ((((s32)((flag << 0x1A) & 0xC0000000) >> 0x1F) |
             ((s32)((flag << 0x18) & 0xC0000000) >> 0x1F)) != 0) {
            wordA = wordB;
        } else {
            flag = *(u8 *)((char *)objB + 0x18);
            if ((((s32)((flag << 0x1A) & 0xC0000000) >> 0x1F) |
                 ((s32)((flag << 0x18) & 0xC0000000) >> 0x1F)) != 0) {
                wordB = wordA;
            }
        }
        pair[0] = *(s32 *)((char *)fn_1_2A184C((void *)((char *)arg0 + 4), &wordA, objB) + 4);
        pair[1] = *(s32 *)((char *)fn_1_2A184C((void *)((char *)arg0 + 4), &wordB, objB) + 4);
        fn_1_2A18FC(block, (s32 *)((char *)(u32)block[2] + block[1] * 8), 1, pair, pair[1]);
        walker = (void *)((char *)walker + 0x80);
    }
    fn_1_2A8954(*(void **)((char *)arg0 + 0x14), block, *(s32 *)((char *)arg0 + 4));
    fn_1_2A1CC8(block, 0);
    return arg0;
}

}
