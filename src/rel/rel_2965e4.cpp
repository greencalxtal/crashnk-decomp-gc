// REL unit .text 0x2965E4..0x296874 (carved from auto/tu_2965e4):
// fn_1_2965E4 finds/inserts via fn_1_2966E0 and registers through
// fn_1_2969F0; fn_1_296624 walks the fn_1_2968E0 iterator calling
// slot 0x1C on each element and advancing with fn_1_23A7E4;
// fn_1_2966B4 calls the function pointer field at +0x14 with arg1;
// fn_1_2966E0 is the BST find-or-insert over the +4/+0/+0xC node
// links (fn_1_296E94/fn_1_296DF8/fn_1_296B14 on miss, fn_1_296AB4
// cleanups); fn_1_2967FC conditionally cleans +4 and calls
// fn_80006E00.  EQUIVALENT, not matching (docs/EQUIVALENT.md).

#define NULL 0
typedef unsigned int u32;
typedef signed int s32;
typedef short s16;

typedef void (*Slot7Fn)(void *self, void *arg);
typedef void (*FieldFn)(void *arg);

extern "C" {
void fn_1_2965E4(void *arg0, s32 arg1, s32 arg2);
void fn_1_296624(void *arg0, void *arg1);
void fn_1_2966B4(void *arg0, s32 arg1);
void *fn_1_2966E0(void *arg0, s32 *arg1);
void *fn_1_2967FC(void *arg0, s16 arg1);
void fn_1_23A7E4(void *iter);
s32 fn_1_2968E0(void *out, void *a, void *b);
s32 fn_1_2969F0(void *out, void *slot, s32 *arg1copy);
s32 fn_1_296AB4(void *obj, u32 arg);
void *fn_1_296B14(void *arg0, void *slot, s32 flagA, s32 flagB, s32 *key);
void fn_1_296DF8(void *out, void *src);
void fn_1_296E94(void *out1, void *out2, void *out3);
void fn_80006E00(void *p);

void fn_1_2965E4(void *arg0, s32 arg1, s32 arg2) {
    s32 sp10[2];
    s32 spC = arg2;
    s32 sp8 = arg1;
    void *slot = fn_1_2966E0((char *)arg0 + 8, &spC);
    fn_1_2969F0(sp10, (char *)slot + 4, &sp8);
}

void fn_1_296624(void *arg0, void *arg1) {
    void *it[2];
    fn_1_2968E0(it, (char *)arg0 + 8, (char *)arg1 + 8);
    void *begin = it[0];
    if (begin != (char *)arg0 + 0xC) {
        it[1] = *(void **)((char *)begin + 0x18);
        void *sentinel = (char *)begin + 0x14;
        while (it[1] != sentinel) {
            void *obj = *(void **)((char *)it[1] + 0xC);
            ((Slot7Fn *)(*(void **)obj))[7](obj, arg1);
            fn_1_23A7E4(&it[1]);
        }
    }
}

void fn_1_2966B4(void *arg0, s32 arg1) {
    (*(FieldFn *)((char *)arg0 + 0x14))((void *)arg1);
}

void *fn_1_2966E0(void *arg0, s32 *arg1) {
    void *slot = (char *)arg0 + 4;
    void *prev = NULL;
    void *node = *(void **)((char *)arg0 + 4);
    s32 flag29 = 1;
    s32 flag28 = 1;
    while (node != NULL) {
        slot = node;
        if (*arg1 < *(s32 *)((char *)node + 0xC)) {
            node = *(void **)((char *)node + 0x0);
            flag29 = 1;
        } else {
            prev = node;
            node = *(void **)((char *)node + 0x4);
            flag29 = 0;
            flag28 = 0;
        }
    }
    if (prev == NULL || *(s32 *)((char *)prev + 0xC) < *arg1) {
        s32 buf20[4];
        s32 buf8[4];
        s32 bufC[4];
        fn_1_296E94(buf20, buf8, bufC);
        s32 keycopy = *arg1;
        s32 buf14[4];
        fn_1_296DF8(buf14, buf20);
        void *result = (char *)fn_1_296B14(arg0, slot, flag29, flag28, &keycopy) + 0xC;
        if (buf14[1] != 0) {
            fn_1_296AB4(buf14, (u32)buf14[1]);
        }
        if (buf20[1] != 0) {
            fn_1_296AB4(buf20, (u32)buf20[1]);
        }
        return result;
    }
    return (char *)prev + 0xC;
}

void *fn_1_2967FC(void *arg0, s16 arg1) {
    if (arg0 != NULL) {
        if ((char *)arg0 + 4 != NULL) {
            if (*(u32 *)((char *)arg0 + 0x8) != 0) {
                fn_1_296AB4((char *)arg0 + 4, *(u32 *)((char *)arg0 + 0x8));
            }
        }
        if (arg1 > 0) {
            fn_80006E00(arg0);
        }
    }
    return arg0;
}
}
