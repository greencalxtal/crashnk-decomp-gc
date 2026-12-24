// main_rel unit .text 0x2829EC..0x283378: fn_1_2829EC. Havok has no public
// source, so the struct name is a placeholder. The function fills the
// .bss block lbl_1_bss_66C20 with the three float limits (epsilon, max, min)
// and seven unit direction rows: (1,0,0) (0,1,0) (0,0,1) (1,1,1) (1,-1,1)
// (1,1,-1) (1,-1,-1), each normalized (the NaN, zero and infinity branches
// of the asm never run for these inputs). The fourth word of each row is a
// stack slot the asm never writes; it is copied as-is (uninitialised, as
// in retail). Equivalent C, not matching: the asm interleaves the rows, and
// mwcc schedules the normalize differently.

#include "fake_tgmath.h"

extern "C" {
extern int __float_epsilon[];
extern int __float_max[];
extern int __float_min[];

struct Dir3Table {
    float epsilon;
    float max;
    float min;
    float pad;
    float rows[7][4];
};

extern Dir3Table lbl_1_bss_66C20;

void *fn_1_2829EC(void);
}

static void normalize_row(float *row, float x, float y, float z) {
    float len = sqrtf(x * x + y * y + z * z);
    if (len != 0.0f) {
        float inv = 1.0f / len;
        x = x * inv;
        y = y * inv;
        z = z * inv;
    }
    row[0] = x;
    row[1] = y;
    row[2] = z;
}

// Returns the rows base: retail leaves r3 = &lbl_1_bss_66C20 + 0x10 at blr.
extern "C" void *fn_1_2829EC(void) {
    float rows[7][4];  // rows[k][3] is never written, as in the asm

    normalize_row(rows[0], 1.0f, 0.0f, 0.0f);
    normalize_row(rows[1], 0.0f, 1.0f, 0.0f);
    normalize_row(rows[2], 0.0f, 0.0f, 1.0f);
    normalize_row(rows[3], 1.0f, 1.0f, 1.0f);
    normalize_row(rows[4], 1.0f, -1.0f, 1.0f);
    normalize_row(rows[5], 1.0f, 1.0f, -1.0f);
    normalize_row(rows[6], 1.0f, -1.0f, -1.0f);

    lbl_1_bss_66C20.epsilon = *(float *)__float_epsilon;
    lbl_1_bss_66C20.max = *(float *)__float_max;
    lbl_1_bss_66C20.min = *(float *)__float_min;
    for (int k = 0; k < 7; k++) {
        for (int j = 0; j < 4; j++) {
            lbl_1_bss_66C20.rows[k][j] = rows[k][j];
        }
    }
    return lbl_1_bss_66C20.rows;
}
