// REL unit .text 0x296B14..0x297018 (carved from auto/tu_296b14):
// BST insert node allocators fn_1_296B14 (0x1C node with value copy
// through fn_1_296DF8, end pointer at +0xC) and fn_1_296CB0 (0x10
// node, word copy, end at +0x8), both throwing the
// "tree::insert length error" length_error through the exception
// buffer at the frame base when the count is full; fn_1_296DF8
// value clone with leftmost/parent links via fn_1_296EB4;
// fn_1_296E94 empty-node init; fn_1_296EB4 recursive node clone.
// EH landing pads are omitted, as in rel_25d990.
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

#define NULL 0
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern char lbl_1_data_35558[];
extern char lbl_1_data_35568[];
extern char lbl_1_data_35578[];
extern char lbl_1_rodata_1B3E0[];
extern char lbl_1_rodata_1B3A8[];

extern "C" {
unsigned int strlen(const char *s);
char *strcpy(char *dst, const char *src);
void *fn_1_296B14(void *arg0, void *arg1, u8 arg2, u8 arg3, s32 *arg4);
void *fn_1_296CB0(void *arg0, void *arg1, u8 arg2, u8 arg3, s32 *arg4);
void *fn_1_296DF8(void *dst, void *src);
void fn_1_296E94(void *dst, u8 *flag);
void *fn_1_296EB4(void *parent, void *src);
void *fn_1_236CD0(s32 size, s32 align);
void fn_1_23B41C(void *node, void *root);
void *fn_1_2588C4(void *arg0);
void fn_1_258AA8(void *slot, s32 size);
s32 fn_80006D70(s32 n);
void fn_800081C4(const char *exc, void *buf, void *fn);

static inline void throwInsertLen(char *base) {
    *(void **)(base + 8) = &lbl_1_data_35578;
    *(void **)(base + 8) = &lbl_1_data_35568;
    fn_1_258AA8(base + 12, fn_80006D70((s32)strlen(lbl_1_rodata_1B3E0) + 1));
    strcpy(*(char **)(base + 12), lbl_1_rodata_1B3E0);
    *(void **)(base + 8) = &lbl_1_data_35558;
    fn_800081C4(lbl_1_rodata_1B3A8, base + 8, (void *)&fn_1_2588C4);
}

void *fn_1_296B14(void *arg0, void *arg1, u8 arg2, u8 arg3, s32 *arg4) {
    char base[0x70];
    if (*(u32 *)arg0 > 0xFFFFFFFEu) {
        throwInsertLen(base);
    }
    void *tmp = fn_1_236CD0(0x1C, 0xE);
    *(void **)(base + 0x40) = base;
    if ((char *)tmp + 0xC != NULL) {
        *(void **)(base + 0x28) = base;
        *(u32 *)((char *)tmp + 0xC) = (u32)*arg4;
        fn_1_296DF8((char *)tmp + 0x10, (char *)arg4 + 4);
    }
    *(u32 *)((char *)tmp + 0x4) = 0;
    *(u32 *)((char *)tmp + 0x0) = 0;
    *(u32 *)((char *)tmp + 0x8) = (u32)arg1 | (*(u32 *)((char *)tmp + 0x8) & 1);
    if (arg2 != 0) {
        *(void **)((char *)arg1 + 0x0) = tmp;
    } else {
        *(void **)((char *)arg1 + 0x4) = tmp;
    }
    *(u32 *)arg0 += 1;
    fn_1_23B41C(tmp, *(void **)((char *)arg0 + 0x4));
    if (arg3 != 0) {
        *(void **)((char *)arg0 + 0xC) = tmp;
    }
    return tmp;
}

void *fn_1_296CB0(void *arg0, void *arg1, u8 arg2, u8 arg3, s32 *arg4) {
    char base[0x70];
    if (*(u32 *)arg0 > 0xFFFFFFFEu) {
        throwInsertLen(base);
    }
    void *tmp = fn_1_236CD0(0x10, 0xE);
    *(void **)(base + 0x40) = base;
    if ((char *)tmp + 0xC != NULL) {
        *(void **)(base + 0x28) = base;
        *(u32 *)((char *)tmp + 0xC) = (u32)*arg4;
    }
    *(u32 *)((char *)tmp + 0x4) = 0;
    *(u32 *)((char *)tmp + 0x0) = 0;
    *(u32 *)((char *)tmp + 0x8) = (u32)arg1 | (*(u32 *)((char *)tmp + 0x8) & 1);
    if (arg2 != 0) {
        *(void **)((char *)arg1 + 0x0) = tmp;
    } else {
        *(void **)((char *)arg1 + 0x4) = tmp;
    }
    *(u32 *)arg0 += 1;
    fn_1_23B41C(tmp, *(void **)((char *)arg0 + 0x4));
    if (arg3 != 0) {
        *(void **)((char *)arg0 + 0x8) = tmp;
    }
    return tmp;
}

void *fn_1_296DF8(void *dst, void *src) {
    void *srcChild = *(void **)((char *)src + 0x4);
    *(u32 *)((char *)dst + 0x0) = *(u32 *)((char *)src + 0x0);
    *(u32 *)((char *)dst + 0x4) = *(u32 *)((char *)src + 0x4);
    *(u32 *)((char *)dst + 0x8) = *(u32 *)((char *)src + 0x8);
    if (srcChild != NULL) {
        void *clone = fn_1_296EB4(dst, srcChild);
        *(void **)((char *)dst + 0x4) = clone;
        *(void **)((char *)clone + 0x8) = (void *)((u32)((char *)dst + 4) | (*(u32 *)((char *)clone + 0x8) & 1));
        void *leftmost = clone;
        while (*(void **)((char *)leftmost + 0x0) != NULL) {
            leftmost = *(void **)((char *)leftmost + 0x0);
        }
        *(void **)((char *)dst + 0x8) = leftmost;
    } else {
        *(void **)((char *)dst + 0x8) = (char *)dst + 4;
    }
    return dst;
}

void fn_1_296E94(void *dst, u8 *flag) {
    *(u32 *)((char *)dst + 0x0) = 0;
    *(u32 *)((char *)dst + 0x4) = 0;
    *(u8 *)((char *)dst + 0x8) = *flag;
    *(void **)((char *)dst + 0x8) = (char *)dst + 4;
}

void *fn_1_296EB4(void *parent, void *src) {
    char base[0x50];
    void *tmp = fn_1_236CD0(0x10, 0xE);
    *(u32 *)((char *)tmp + 0x4) = 0;
    *(u32 *)((char *)tmp + 0x0) = 0;
    *(void **)(base + 0x34) = base;
    if (*(void **)((char *)src + 0x0) != NULL) {
        *(void **)((char *)tmp + 0x0) = fn_1_296EB4(parent, *(void **)((char *)src + 0x0));
        void *child = *(void **)((char *)tmp + 0x0);
        *(void **)((char *)child + 0x8) = (void *)((u32)tmp | (*(u32 *)((char *)child + 0x8) & 1));
    }
    if (*(void **)((char *)src + 0x4) != NULL) {
        *(void **)((char *)tmp + 0x4) = fn_1_296EB4(parent, *(void **)((char *)src + 0x4));
        void *child = *(void **)((char *)tmp + 0x4);
        *(void **)((char *)child + 0x8) = (void *)((u32)tmp | (*(u32 *)((char *)child + 0x8) & 1));
    }
    if ((char *)tmp + 0xC != NULL) {
        *(void **)(base + 0x1C) = base;
        *(u32 *)((char *)tmp + 0xC) = *(u32 *)((char *)src + 0xC);
    }
    if ((*(u32 *)((char *)src + 0x8) & 1) != 0) {
        *(u32 *)((char *)tmp + 0x8) = *(u32 *)((char *)tmp + 0x8) | 1;
    } else {
        *(u32 *)((char *)tmp + 0x8) = *(u32 *)((char *)tmp + 0x8) & 0xFFFFFFFEu;
    }
    return tmp;
}
}
