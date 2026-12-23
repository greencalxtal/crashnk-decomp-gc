// main_rel unit .text 0x31DA8-0x33038
// fn_1_31DA8 (0x1290): reads one record from a bit stream into a Slot31.
// The retail code inlines a generic "n bits, low bits first" read (the
// copy loop through a byte-swapped stack word); readBits() below is that
// read. Reads past the end of the stream return 0 and do not advance.
// r3 is not read on entry; the stream arrives in r4.
#include "dolphin/types.h"

struct BitIn {
    u8 pad00[4];
    u8* data;    // 0x04
    u8 pad08[4];
    u32 pos;     // 0x0C, bits
    u32 cap;     // 0x10, bits
};

struct Slot31 {
    u8 pad00[4];
    u8* obj;     // 0x04, object with f32 at 0x140, type s32 at 0x3E0
    f32 f08;     // 0x08, from fn_1_94320
    f32 f0c;     // 0x0C, obj->0x140
    u8 f10;
    u8 pad11[3];
    s32 f14;     // 8 bits
    s32 f18;     // 16 bits
    s32 f1c;     // 6 bits
    s32 f20;     // 6 bits
    s32 f24;     // 6 bits (the first 8-bit read here is overwritten)
    u8 f28;
    u8 f29;
    u8 f2a;
    u8 pad2b;
    s32 f2c;     // 8 bits
    s32 f30;     // 8 bits, signed by a sign bit
    s32 f34;     // 8 bits, signed by a sign bit
    u8 f38;      // flag: gates f3c
    u8 pad39[3];
    s32 f3c;     // 8 bits, only when f38
    void* f40;   // passed to fn_1_B5990
};

extern "C" {
extern void* lbl_1_bss_12C5C;   // list handle for fn_1_4EDC8 / fn_1_4EDD8
void* fn_1_4EDC8(void* list, s32 idx);
void* fn_1_4EDD8(void* list, s32 idx);
void fn_1_59FB0(void* obj, s32 value);
void fn_1_59FB8(void* obj, void* src);
void fn_1_960E0(void* self, BitIn* stream);
void fn_1_B5990(void* self, BitIn* stream);
f32 fn_1_94320(void* obj);
}

static u32 readBits(BitIn* s, u32 n) {
    u32 pos = s->pos;
    u32 v = 0;
    if (pos + n > s->cap) {
        return 0;
    }
    for (u32 i = 0; i < n; i++) {
        u32 b = pos + i;
        v |= (u32)((s->data[b >> 3] >> (b & 7)) & 1) << i;
    }
    s->pos = pos + n;
    return v;
}

extern "C" void fn_1_31DA8(void* unused, BitIn* s) {
    s32 idx = readBits(s, 8);
    Slot31* p = (Slot31*)fn_1_4EDD8(lbl_1_bss_12C5C, idx);
    s32 sub = readBits(s, 8);
    void* k = fn_1_4EDC8(lbl_1_bss_12C5C, idx);
    if (k != 0) {
        fn_1_59FB0(k, sub);
    }
    fn_1_960E0(p->obj, s);
    if (k != 0) {
        fn_1_59FB8(k, p->obj + 0x3A0);
    }
    p->f0c = *(f32*)(p->obj + 0x140);
    s32 type = *(s32*)(p->obj + 0x3E0);
    if (type == 6 || type == 5) {
        p->f08 = fn_1_94320(p->obj);
    }
    fn_1_B5990(p->f40, s);

    p->f14 = readBits(s, 8);
    p->f18 = readBits(s, 16);
    p->f24 = readBits(s, 8);

    s32 v = readBits(s, 8);
    p->f30 = readBits(s, 1) ? -v : v;
    v = readBits(s, 8);
    p->f34 = readBits(s, 1) ? -v : v;

    p->f2c = readBits(s, 8);
    p->f10 = (u8)readBits(s, 1);
    p->f1c = readBits(s, 6);
    p->f20 = readBits(s, 6);
    p->f24 = readBits(s, 6);
    p->f28 = (u8)readBits(s, 1);
    p->f29 = (u8)readBits(s, 1);
    p->f2a = (u8)readBits(s, 1);
    p->f38 = (u8)readBits(s, 1);
    if (p->f38 != 0) {
        p->f3c = readBits(s, 8);
    }
}
