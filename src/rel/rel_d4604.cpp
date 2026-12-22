// REL unit .text 0xD4604..0xD4C54 (weapons: homing pull and stream state).
//
// fn_1_D4604 runs the base update fn_1_D119C(self, arg) and, when +0x90 is
// set, walks the lbl_1_bss_12C5C list (mask 4, id 0xFF) for the entry whose
// +0x8 object's u16 at +0x8 equals self's +0xB2: it pulls self+0xC..+0x14
// toward the entry's +0x58..+0x60 by (arg / 156C4) * world+0x240 along the
// normalised difference, then stops. fn_1_D48DC copies a peer's +0xD1 byte
// into +0x90 (plus +0xE0 block and +0xF4->+0xA into +0xA0/+0xB2 when set)
// and +0xD0 into +0xB0 after fn_1_D1C78. fn_1_D495C reads two bits (+0xB0,
// +0x90) after fn_1_D1530; when +0x90 is set it reads the +0xA0 block through
// fn_1_28A70, then 16 bits and a sign bit into +0xB2.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d4604.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;
typedef double f64;

struct BitStream {
    u8 pad0[4];
    u8* data;      // 0x04
    u8 pad8[4];
    u32 bit;       // 0x0C
    u32 cap;       // 0x10
};

struct Node {
    Node* next;    // 0x00
    u8 pad4[4];
    void* obj;     // 0x08
    u8 padC[4];
    Node* limit;   // 0x10
};

struct Range {
    Node* head;    // 0x00
    Node* cur;     // 0x04
    u32 mask;      // 0x08
    u8 id;         // 0x0C
    u8 padD[3];
};

struct Entry8 {
    u8 pad0[8];
    u16 u8;        // 0x08
};

struct Entry {
    u8 pad0[8];
    Entry8* f8;    // 0x08
    u8 id;         // 0x0C
    u8 padD[3];
    u32 mask;      // 0x10
    u8 pad14[0x58 - 0x14];
    f32 x58;       // 0x58
    f32 y5C;       // 0x5C
    f32 z60;       // 0x60
};

struct Self46 {
    u8 pad0[0x0C];
    f32 x;         // 0x0C
    f32 y;         // 0x10
    f32 z;         // 0x14
    u8 pad18[0x90 - 0x18];
    u8 b90;        // 0x90
    u8 pad91[0xA0 - 0x91];
    f32 a0;        // 0xA0
    f32 a4;        // 0xA4
    f32 a8;        // 0xA8
    f32 aC;        // 0xAC
    u8 bB0;        // 0xB0
    u8 padB1[1];
    u16 uB2;       // 0xB2
};

struct Peer {
    u8 pad0[0xD0];
    u8 bD0;        // 0xD0
    u8 bD1;        // 0xD1
    u8 padD2[0xE0 - 0xD2];
    f32 e0;        // 0xE0
    f32 e4;        // 0xE4
    f32 e8;        // 0xE8
    f32 eC;        // 0xEC
    u8 padF0[0xF4 - 0xF0];
    struct Peer4* f4; // 0xF4
};

struct Peer4 {
    u8 pad0[0xA];
    u16 uA;        // 0x0A
};

struct World {
    u8 pad0[0x240];
    f32 f240;      // 0x240
};

extern "C" {
extern void* lbl_1_bss_12C5C;
extern World* lbl_1_bss_3ECE4;
extern f32 lbl_1_rodata_156A8;
extern f64 lbl_1_rodata_156B0;
extern f64 lbl_1_rodata_156B8;
extern f32 lbl_1_rodata_156C0;
extern f32 lbl_1_rodata_156C4;
extern f64 lbl_1_rodata_156C8;
extern f32 lbl_1_rodata_156D0;

void fn_1_D119C(void* self, s32 arg);
void fn_1_D1C78(void* self, void* other);
void fn_1_D1530(void* self, void* stream);
void fn_1_4E498(void* range, void* list, s32 mask, u8 id);
void fn_1_1B804(void** out, Node* n);
void fn_1_28A70(void* stream, f32* out, u32 len, f32 a, f32 b);
#include "fake_tgmath.h"

void fn_1_D4604(Self46* self, s32 arg) {
    fn_1_D119C(self, arg);
    if (self->b90 == 0)
        return;
    Range range;
    Node* limit;
    fn_1_4E498(&range, lbl_1_bss_12C5C, 4, 0xFF);
    fn_1_1B804((void**)&limit, range.head);
    while (range.cur != limit) {
        Entry* e = (Entry*)range.cur->obj;
        if (self->uB2 == e->f8->u8) {
            f32 dx = e->x58 - self->x;
            f32 dy = e->y5C - self->y;
            f32 dz = e->z60 - self->z;
            f32 d2 = dx * dx + dy * dy + dz * dz;
            if (d2 > lbl_1_rodata_156A8)
                d2 = sqrtf(d2);
            f32 inv = lbl_1_rodata_156C0 / d2;
            dx *= inv;
            dy *= inv;
            dz *= inv;
            f32 t = (f32)arg / lbl_1_rodata_156C4;
            f32 s = t * lbl_1_bss_3ECE4->f240;
            self->x += dx * s;
            self->y += dy * s;
            self->z += dz * s;
            break;
        }
        range.cur = range.cur->next;
        while (range.cur != limit) {
            Entry* e2 = (Entry*)range.cur->obj;
            if (range.mask == 0xFFFFFFFF)
                break;
            if (range.mask & e2->mask)
                break;
            if ((s32)range.id == (s32)e2->id)
                break;
            range.cur = range.cur->next;
        }
    }
}

void fn_1_D48DC(Self46* self, Peer* other) {
    fn_1_D1C78(self, other);
    self->b90 = other->bD1;
    if (self->b90 != 0) {
        self->a0 = other->e0;
        self->a4 = other->e4;
        self->a8 = other->e8;
        self->aC = other->eC;
        self->uB2 = other->f4->uA;
    }
    self->bB0 = other->bD0;
}

static inline u32 read1(BitStream* s) {
    u32 pos = s->bit;
    if (pos + 1 > s->cap)
        return 0;
    s->bit = pos + 1;
    return (s->data[pos >> 3] >> (pos & 7)) & 1;
}

static inline u32 readBits(BitStream* s, u32 n) {
    if (s->bit + n > s->cap)
        return 0;
    u8 tmp[4];
    tmp[0] = 0;
    tmp[1] = 0;
    tmp[2] = 0;
    tmp[3] = 0;
    u32 dst = 0;
    u32 src = s->bit;
    u32 left = n;
    while (left != 0) {
        u32 db = dst & 7;
        u32 sb = src & 7;
        u32 chunk = 8 - db;
        if (left < chunk)
            chunk = left;
        if (chunk > 8 - sb)
            chunk = 8 - sb;
        u32 bits;
        if (chunk == 8) {
            tmp[dst >> 3] = 0;
            bits = s->data[src >> 3];
        } else {
            tmp[dst >> 3] &= ~(((1u << chunk) - 1) << db);
            bits = (s->data[src >> 3] >> sb) & ((1u << chunk) - 1);
        }
        tmp[dst >> 3] |= bits << db;
        dst += chunk;
        src += chunk;
        left -= chunk;
    }
    s->bit += n;
    return tmp[0] | (tmp[1] << 8) | (tmp[2] << 16) | (tmp[3] << 24);
}

void fn_1_D495C(Self46* self, BitStream* s) {
    fn_1_D1530(self, s);
    self->bB0 = (u8)read1(s);
    self->b90 = (u8)read1(s);
    if (self->b90 != 0) {
        f32 block[4];
        fn_1_28A70(s, block, 0x10, lbl_1_rodata_156C0, lbl_1_rodata_156D0);
        self->a0 = block[0];
        self->a4 = block[1];
        self->a8 = block[2];
        self->aC = lbl_1_rodata_156C0;
        u32 v = readBits(s, 16);
        if (read1(s) != 0)
            v = -v;
        self->uB2 = (u16)v;
    }
}
}
