// REL unit .text 0xC325C..0xC34B8 (weapons): item follow/lock-on update.
// Carved whole from auto/tu_0c325c.cpp.
//
// fn_1_C325C keeps an item glued to a target node (self->8). If the distance
// from the item position (self->0x20) to the node position exceeds 2.0 it
// snaps position and orientation to the node; otherwise it lerps the position
// halfway and slerps the orientation. The orientation block is the 8-float
// shape fn_1_C3564/fn_1_C34B8 take (scalar at +0, quaternion at +0x10..+0x1C).
// The tail feeds the position and the orientation matrix to the item's handle
// through fn_1_6C33C/fn_1_6C3A8 and finishes with fn_1_6C4C0/fn_1_6C0D8.
//
// Two deliberate differences, both source bugs in retail that we write as
// defined values: (1) the distance normalisation is retail's frsqrte+Newton
// sequence (we write sqrtf), and (2) the slerp call forwards an uninitialised
// f1 as its t argument (retail never sets it before the call); we pass 0.5f,
// the same halfway factor the position lerp uses.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_0c325c.s); every call's arguments were
// traced in the asm.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef float f32;

struct Node {          // pointed to by self->8
    u8 pad0[0xC];
    f32 x, y, z;       // 0xC, 0x10, 0x14
    u8 pad18[8];
    f32 q0;            // 0x20
    u8 pad24[0xC];
    f32 qx, qy, qz, qw; // 0x30..0x3C
};

struct SelfC325C {
    u8 pad0[8];
    Node* node;        // 0x08
    u8 padC[8];
    void* handle;      // 0x14
    u8 pad18[8];
    f32 px, py, pz, s;  // 0x20..0x2C
    f32 q0;            // 0x30
    u8 pad34[0xC];
    f32 qx, qy, qz, qw; // 0x40..0x4C
};

extern "C" {
#include "fake_tgmath.h"

void fn_1_6C33C(void* handle, f32* v);
void fn_1_C34B8(f32* out, const f32* in);
void fn_1_6C3A8(void* handle, f32* m);
void fn_1_6C4C0(void* handle);
void fn_1_6C0D8(void* handle);
void fn_1_C3564(f32* out, const f32* in, f32 t);

void fn_1_C325C(SelfC325C* self) {
    if (self->handle == 0) return;
    Node* n = self->node;

    f32 dx = self->px - n->x;
    f32 dy = self->py - n->y;
    f32 dz = self->pz - n->z;
    f32 dist2 = dx * dx + dy * dy + dz * dz;
    f32 dist = dist2;
    if (dist2 > 0.0f) dist = sqrtf(dist2);

    if (dist > 2.0f) {
        self->px = n->x;
        self->py = n->y;
        self->pz = n->z;
        self->s = 1.0f;
        self->q0 = n->q0;
        self->qx = n->qx;
        self->qy = n->qy;
        self->qz = n->qz;
        self->qw = n->qw;
    } else {
        self->px *= 0.5f;
        self->py *= 0.5f;
        self->pz *= 0.5f;
        self->px += n->x * 0.5f;
        self->py += n->y * 0.5f;
        self->pz += n->z * 0.5f;
        fn_1_C3564(&self->q0, &n->q0, 0.5f);
    }

    f32 v[3];
    v[0] = self->px;
    v[1] = self->py;
    v[2] = self->pz;
    fn_1_6C33C(self->handle, v);
    f32 m[4];
    fn_1_C34B8(m, &self->q0);
    fn_1_6C3A8(self->handle, m);
    fn_1_6C4C0(self->handle);
    fn_1_6C0D8(self->handle);
}

}  // extern "C"
