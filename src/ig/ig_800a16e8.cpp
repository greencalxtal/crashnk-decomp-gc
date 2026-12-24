// ig unit .text 0x800A16E8-0x800A19B0: transform an axis-aligned box
// (min at +8, max at +0x14) by a 4x4 matrix. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
extern int __float_max[];
void fn_800AD8E4(igF32* out, igF32* a, igF32* m);
}

static inline void addPoint(igF32* box, const igF32* p) {
    if (box[2] > p[0])
        box[2] = p[0];
    if (box[3] > p[1])
        box[3] = p[1];
    if (box[4] > p[2])
        box[4] = p[2];
    if (box[5] < p[0])
        box[5] = p[0];
    if (box[6] < p[1])
        box[6] = p[1];
    if (box[7] < p[2])
        box[7] = p[2];
}

extern "C" void fn_800A16E8(igF32* self, igF32* m) {
    if (self[2] > self[5])
        return;
    igF32 c[8][3];
    igF32 e[3][3];
    for (igS32 a = 0; a < 3; a++) {
        igF32 d = self[5 + a] - self[2 + a];
        e[a][0] = d * m[a * 4 + 0];
        e[a][1] = d * m[a * 4 + 1];
        e[a][2] = d * m[a * 4 + 2];
    }
    c[0][0] = self[2];
    c[0][1] = self[3];
    c[0][2] = self[4];
    fn_800AD8E4(c[0], c[0], m);
    for (igS32 k = 0; k < 3; k++) {
        c[1][k] = c[0][k] + e[2][k];
        c[2][k] = c[0][k] + e[1][k];
        c[3][k] = c[0][k] + e[0][k];
        c[4][k] = c[2][k] + e[2][k];
        c[5][k] = c[3][k] + e[1][k];
        c[6][k] = c[3][k] + e[2][k];
        c[7][k] = c[5][k] + e[2][k];
    }
    self[2] = self[3] = self[4] = *(igF32*)__float_max;
    self[5] = self[6] = self[7] = -*(igF32*)__float_max;
    for (igS32 i = 0; i < 8; i++)
        addPoint(self, c[i]);
}
