// REL unit .text 0x29435C..0x294574 (carved from auto/tu_29435c):
// fn_1_29435C/fn_1_294410 dispatch over the +0x34 array (count at
// +0x30) with the stride returned by slot 0x54: items whose +0x18
// flag bits are clear go to fn_1_291498/fn_1_291764, the others to
// fn_1_2396C0 at the running *arg1 offset (and fn_1_294410 also
// accumulates the stride into *arg2); fn_1_2944D4 runs slot 0x64,
// slot 0x4C with the arg1 word pair, and slot 0x58 with arg3 and a
// zeroed out slot.  EQUIVALENT, not matching (docs/EQUIVALENT.md).

#define NULL 0
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef s32 (*Slot21Fn)(void *self, s32 zero, void *arr);
typedef void (*Slot64Fn)(void *self, s32 arg);
typedef void (*Slot4CFn)(void *self, void *pair, s32 word);
typedef void (*Slot58Fn)(void *self, s32 arg3, void *out);

extern "C" {
void fn_1_29435C(void *arg0, s32 *arg1);
void fn_1_294410(void *arg0, s32 *arg1, s32 *arg2);
void fn_1_2944D4(void *arg0, void *arg1, s32 arg2, s32 arg3);
void fn_1_291498(void *item, s32 out);
void fn_1_291764(void *item, void *out);
s32 fn_1_2396C0(s32 dst, s32 zero, s32 stride4);

void fn_1_29435C(void *arg0, s32 *arg1) {
    char *base = *(char **)((char *)arg0 + 0x34);
    char *end = base + *(u32 *)((char *)arg0 + 0x30) * 4;
    s32 stride = ((Slot21Fn *)(*(void **)arg0))[21](arg0, 0, base);
    s32 stride4 = stride * 4;
    s32 offset = 0;
    for (char *p = base; p != end; p += 4) {
        void *item = *(void **)p;
        u8 flag = *(u8 *)((char *)item + 0x18);
        if ((((s32)((flag << 0x1A) & 0xC0000000) >> 0x1F) | ((s32)((flag << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
            fn_1_291498(item, *arg1 + offset * 4);
        } else {
            fn_1_2396C0(*arg1 + offset * 4, 0, stride4);
        }
        offset += stride;
    }
}

void fn_1_294410(void *arg0, s32 *arg1, s32 *arg2) {
    char *base = *(char **)((char *)arg0 + 0x34);
    char *end = base + *(u32 *)((char *)arg0 + 0x30) * 4;
    s32 stride = ((Slot21Fn *)(*(void **)arg0))[21](arg0, 0, base);
    s32 stride4 = stride * 4;
    s32 offset = 0;
    for (char *p = base; p != end; p += 4) {
        void *item = *(void **)p;
        u8 flag = *(u8 *)((char *)item + 0x18);
        if ((((s32)((flag << 0x1A) & 0xC0000000) >> 0x1F) | ((s32)((flag << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
            fn_1_291764(item, (void *)(*arg1 + offset * 4));
        } else {
            fn_1_2396C0(*arg1 + offset * 4, 0, stride4);
        }
        offset += stride;
        *arg2 += stride;
    }
}

void fn_1_2944D4(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    s32 out8 = 0;
    ((Slot64Fn *)(*(void **)arg0))[25](arg0, arg2);
    s32 pair[2];
    pair[0] = *(s32 *)((char *)arg1 + 0x0);
    pair[1] = *(s32 *)((char *)arg1 + 0x4);
    ((Slot4CFn *)(*(void **)arg0))[19](arg0, pair, pair[0]);
    ((Slot58Fn *)(*(void **)arg0))[22](arg0, arg3, &out8);
}
}
