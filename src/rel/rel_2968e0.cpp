// REL unit .text 0x2968E0..0x2969F0 (carved from auto/tu_2968e0):
// fn_1_2968E0 BST predecessor-slot search over the +4/+0/+0xC node
// links; fn_1_296944 recursive BST node free (children at +0/+4,
// fn_1_296AB4 cleanup of the +0x10 sub-object, fn_1_236D24 free);
// fn_1_2969D0 node init (zeroed links, flag byte, +0xC self-slot).
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

#define NULL 0
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
void fn_1_2968E0(void **out, void *root, s32 *key);
void fn_1_296944(s32 owner, void *node);
void fn_1_2969D0(void *node, u8 *flag);
void fn_1_236D24(void *p);
s32 fn_1_296AB4(void *obj, u32 arg);

void fn_1_2968E0(void **out, void *root, s32 *key) {
    void *node = *(void **)((char *)root + 0x4);
    void *slot = (char *)root + 4;
    while (node != NULL) {
        if (*(s32 *)((char *)node + 0xC) >= *key) {
            slot = node;
            node = *(void **)((char *)node + 0x0);
        } else {
            node = *(void **)((char *)node + 0x4);
        }
    }
    if (slot == (char *)root + 4 || *key < *(s32 *)((char *)slot + 0xC)) {
        *out = (char *)root + 4;
        return;
    }
    *out = slot;
}

#pragma auto_inline off
void fn_1_296944(s32 owner, void *node) {
    if (*(void **)((char *)node + 0x0) != NULL) {
        fn_1_296944(owner, *(void **)((char *)node + 0x0));
    }
    if (*(void **)((char *)node + 0x4) != NULL) {
        fn_1_296944(owner, *(void **)((char *)node + 0x4));
    }
    if ((char *)node + 0xC != NULL) {
        void *sub = (char *)node + 0x10;
        if (sub != NULL && *(u32 *)((char *)sub + 0x4) != 0) {
            fn_1_296AB4(sub, *(u32 *)((char *)sub + 0x4));
        }
    }
    fn_1_236D24(node);
}

void fn_1_2969D0(void *node, u8 *flag) {
    *(u32 *)((char *)node + 0x0) = 0;
    *(u32 *)((char *)node + 0x4) = 0;
    *(u8 *)((char *)node + 0x8) = *flag;
    *(void **)((char *)node + 0xC) = (char *)node + 4;
}
}
