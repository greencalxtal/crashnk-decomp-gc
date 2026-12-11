// REL unit .text 0xCB200..0xCB56C (weapons: proximity/aim check over the
// lbl_1_bss_967C list, whole auto unit tu_0cb200).
//
// fn_1_CB200: if +0xA8 is set, +0xA9 = (0xAC != 0); return unless +0xA9 or
// +0xAA is set; when +0xA9, walk the lbl_1_bss_967C list (skipping entries
// whose id+0x10000 is 0xFFFF, whose +0x38 mask hits the id, or whose +0x8 byte
// equals the iterator byte) and for each entry object with +0x140 <= 0
// normalise the distance from self+0x10 to the object's +0x10, skip it when the
// length exceeds the rodata limit, and dot it with the row at
// obj+0x78->0x2C->0; a positive dot clears +0xA9 and breaks. Finally, when
// +0xA9 changed, call fn_1_9EAF4 or fn_1_9EA80 with +0xA4/+0x9C and copy +0xA9
// into +0xAA.
//
// Names are retail symbols; only offsets and call targets are read from
// build/GCNE7D/main_rel/asm/auto/tu_0cb200.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;

struct EntCB {
    u8 pad0[8];
    u8 b8;          // 0x08
    u8 pad9[0x10 - 9];
    f32 x, y, z;    // 0x10
    u8 pad1C[0x38 - 0x1C];
    u32 f38;        // 0x38
    u8 pad3C[0x78 - 0x3C];
    void* f78;      // 0x78
    u8 pad7C[0x140 - 0x7C];
    s32 f140;       // 0x140
};

struct CMat {
    u8 pad0[0x10];
    f32 x, y, z;  // 0x10
};

struct BMat {
    CMat* f0;  // 0x00
};

struct AMat {
    u8 pad0[0x2C];
    BMat* f2C;  // 0x2C
};

struct NodeCB {
    NodeCB* next;  // 0x00
    u32 pad4;
    void* val;  // 0x08
};

struct ItCB {
    u32 f0;  // 0x00
    u32 f4;  // 0x04
    u32 f8;  // 0x08
    u8 fC;   // 0x0C
    u8 padD[3];
};

struct SelfCB {
    u8 pad0[0x10];
    f32 x, y, z;  // 0x10
    u8 pad1C[0x9C - 0x1C];
    u32 f9C;  // 0x9C
    u8 padA0[4];
    u32 fA4;       // 0xA4
    u8 bA8;        // 0xA8
    u8 bA9;        // 0xA9
    u8 bAA;        // 0xAA
    u8 padAB;
    u32 fAC;  // 0xAC
};

extern "C" {

extern void* lbl_1_bss_967C;

#include "fake_tgmath.h"

void fn_1_2D79C(void* out, void* src, u32 a, u32 b);
void fn_1_2B4A0(u32* out, u32 word);
void fn_1_9EA80(u32 a, u32 b);
void fn_1_9EAF4(u32 a, u32 b, void* c);

void fn_1_CB200(SelfCB* self) {
    ItCB it;
    ItCB it2;
    u32 tmp;
    u32 tmp2;
    NodeCB* cur;
    u32 id;
    u32 idHi;
    u8 byte;

    if (self->bA8 == 0) {
        return;
    }
    self->bA9 = (self->fAC != 0);
    if (self->bA9 == 0 && self->bAA == 0) {
        return;
    }
    if (self->bA9) {
        fn_1_2D79C(&it, lbl_1_bss_967C, 4, 0xFF);
        it2.f0 = it.f0;
        it2.f4 = it.f4;
        it2.f8 = it.f8;
        it2.fC = it.fC;
        cur = (NodeCB*)it.f4;
        id = it.f8;
        idHi = id + 0x10000;
        byte = it.fC;
        for (;;) {
            fn_1_2B4A0(&tmp2, it2.f0);
            if (tmp2 != (u32)cur) {
                break;
            }
            {
                EntCB* o = (EntCB*)cur->val;
                if (o->f140 > 0) {
                    goto advance;
                }
                {
                    f32 dx = o->x - self->x;
                    f32 dy = o->y - self->y;
                    f32 dz = o->z - self->z;
                    f32 len = sqrtf(dx * dx + dy * dy + dz * dz);
                    if (len != 0.0f) {
                        f32 inv = 1.0f / len;
                        dx *= inv;
                        dy *= inv;
                        dz *= inv;
                    }
                    if (len > 15.0f) {
                        goto advance;
                    }
                    {
                        AMat* a = (AMat*)o->f78;
                        BMat* b = a->f2C;
                        CMat* c = b->f0;
                        f32 dot = dx * c->x + dy * c->y + dz * c->z;
                        if (dot > 0.0f) {
                            self->bA9 = 0;
                            break;
                        }
                    }
                }
            }
        advance:
            cur = cur->next;
            for (;;) {
                fn_1_2B4A0(&tmp, it2.f0);
                if (tmp == (u32)cur) {
                    break;
                }
                if (idHi == 0xFFFF) {
                    break;
                }
                {
                    EntCB* o2 = (EntCB*)cur->val;
                    if ((id & o2->f38) != 0) {
                        break;
                    }
                    if (byte == o2->b8) {
                        break;
                    }
                }
                cur = cur->next;
            }
        }
    }
    if (self->bA9 != self->bAA) {
        if (self->bA9 != 0) {
            fn_1_9EAF4(self->fA4, self->f9C, self);
        } else {
            fn_1_9EA80(self->fA4, self->f9C);
        }
        self->bAA = self->bA9;
    }
}

}  // extern "C"
