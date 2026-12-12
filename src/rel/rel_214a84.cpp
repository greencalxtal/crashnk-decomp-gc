// REL unit .text 0x214A84..0x214D18.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Recursive scale update of a scene-object tree. For a node it computes
// scale = +0x1C * +0x20, new = parent * scale, sets the +0x0C flag when
// |+0x10 - new| is below 0.0001 and stores new at +0x10. It then descends four
// levels, each level updating the child the same way from the parent's new
// scale: levels 1-2 index the +0x18 vector directly, level 3 gets its child
// from fn_1_E9428, level 4 from fn_1_214D3C(fn_1_214D4C(...)), and the
// children of level 4 are enumerated with fn_1_E9374 and recursed into with
// their updated scale. The |x| is the sign-bit clear mwcc inlines for fabsf
// (level 4 calls the out-of-line fn_1_214D18 instead).
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct Vec {
    u8 pad00[0x8];
    s32 count;  // 0x8
    u8 pad0C[0x4];
    void** items;  // 0x10
};

struct Node {
    u8 pad00[0xC];
    u8 f0C;  // 0xC
    u8 pad0D[0x3];
    f32 f10;  // 0x10
    u8 pad14[0x4];
    Vec* f18;  // 0x18
    f32 f1C;   // 0x1C
    f32 f20;   // 0x20
};

extern "C" {
void fn_1_214A84(Node* self, f32 scale);
void* fn_1_E9428(Vec* v, s32 i);
void* fn_1_214D4C(Vec* v);
void* fn_1_214D3C(void* it, s32 i);
s32 fn_1_E9374(void* it);
f32 fn_1_214D18(f32 f);
extern f32 lbl_1_rodata_17790;

void fn_1_214A84(Node* self, f32 scale) {
    f32 s0 = self->f1C * self->f20;
    f32 v0 = scale * s0;
    self->f0C = fabsf(self->f10 - v0) < lbl_1_rodata_17790;
    self->f10 = v0;
    s32 n0 = self->f18->count;
    for (s32 i = 0; i < n0; i++) {
        Node* a = (Node*)self->f18->items[i];
        f32 s1 = a->f1C * a->f20;
        f32 v1 = v0 * s1;
        a->f0C = fabsf(a->f10 - v1) < lbl_1_rodata_17790;
        a->f10 = v1;
        s32 n1 = a->f18->count;
        for (s32 j = 0; j < n1; j++) {
            Node* b = (Node*)a->f18->items[j];
            f32 s2 = b->f1C * b->f20;
            f32 v2 = v1 * s2;
            b->f0C = fabsf(b->f10 - v2) < lbl_1_rodata_17790;
            b->f10 = v2;
            s32 n2 = b->f18->count;
            for (s32 k = 0; k < n2; k++) {
                Node* c = (Node*)fn_1_E9428(b->f18, k);
                f32 s3 = c->f1C * c->f20;
                f32 v3 = v2 * s3;
                c->f0C = fabsf(c->f10 - v3) < lbl_1_rodata_17790;
                c->f10 = v3;
                s32 n3 = c->f18->count;
                for (s32 l = 0; l < n3; l++) {
                    Node* d = (Node*)fn_1_214D3C(fn_1_214D4C(c->f18), l);
                    f32 s4 = d->f1C * d->f20;
                    f32 v4 = v3 * s4;
                    d->f0C = fn_1_214D18(d->f10 - v4) < lbl_1_rodata_17790;
                    d->f10 = v4;
                    s32 n = fn_1_E9374(fn_1_214D4C(d->f18));
                    for (s32 m = 0; m < n; m++) {
                        Node* e = (Node*)fn_1_214D3C(fn_1_214D4C(d->f18), m);
                        fn_1_214A84(e, d->f10);
                    }
                }
            }
        }
    }
}
}
