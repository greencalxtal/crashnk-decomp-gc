// REL unit .text 0xCB200..0xCB56C (weapons: proximity/aim check over the
// lbl_1_bss_967C list, whole auto unit tu_0cb200).
//
// fn_1_CB200: if +0xA8 is set, +0xA9 = (0xAC != 0); return unless +0xA9 or
// +0xAA is set; when +0xA9, walk the lbl_1_bss_967C list (skipping entries with
// +0x140 > 0, flag word +0x38 or the end id) and normalise the distance from
// self+0x10 to the entry object's +0x10, then dot it with the matrix row at
// obj+0x78->0x2C->0; a positive dot clears +0xA9 and breaks. Finally, when
// +0xA9 changed, call fn_1_9EAF4/fn_1_EA80 with +0xA4/+0x9C and store +0xA9 in
// +0xAA.
#include "types.h"

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct EntCB {
    u8 pad0[0x10];
    f32 x, y, z;       // 0x10
    u8 pad1C[0x5C];    // 0x1C
    void* f78;         // 0x78
    u8 pad7C[0xC4];    // 0x7C
    s32 f140;          // 0x140
} EntCB;

typedef struct CMat {
    u8 pad0[0x10];
    f32 x, y, z;  // 0x10
} CMat;

typedef struct BMat {
    CMat* f0;  // 0x00
} BMat;

typedef struct AMat {
    u8 pad0[0x2C];
    BMat* f2C;  // 0x2C
} AMat;

typedef struct Node {
    Node* next;  // 0x00
    u32 pad4;
    void* val;  // 0x08
} Node;

typedef struct Self {
    u8 pad0[0x10];
    f32 x;  // 0x10
    f32 y;
    f32 z;
    u8 pad2C[0x7C];
    u8 bA8;
    u8 bA9;
    u8 bAA;
    u8 padAB;
    u32 fieldAC;
    u32 padB0;
    u32 fA4;
    u8 padA8v[0xA4 - 0xA8 + 0x8]; // unused
} Self;

extern f32 sqrtf(f32);

extern void fn_1_2D79C(void* out, void* src, u32 a, u32 b);
extern void fn_2B4A0(u32 * out, u32 state);

extern void fn_1_2B4A0(u32* out, u32 word);

extern void fn_1_9EA80(u32 a, u32 b);
extern void fn_1_9EAF4(u32 a, u32 b, void* c);

void fn_1_CB200(Self* self) {
    unsigned char it[16];
    unsigned int tmp;
    unsigned int tmp2;
    Node* cur;

    if (self->bA8 == 0) {
        return;
    }
    self->bA9 = (self->fieldAC != 0);
    if (self->bA9 == 0 && self->bAA == 0) {
        return;
    }
    if (self->bA9) {
        fn_1_2D79A:;
        fn_1_2D79C(it, lbl_self_967C, 4, 0xFF);
        cur = *(Node**)&it[4];
        goto check1;
    }
    goto after;

advance:
    cur = cur->next;

check2:
    {
        fn_1_2B4A0(&tmp, cur ? 0 : 0);
    }
}
