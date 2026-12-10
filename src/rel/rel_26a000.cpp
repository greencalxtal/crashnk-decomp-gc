// REL unit .text 0x26A000..0x26A124 (carved from auto/tu_269098).
// Symmetric bit matrix: a 32-word row array at +0x104 is set, cleared or
// tested at (a, b) and (b, a) for 1-based indices a, b in 1..32.
// Reconstructed from build/GCNE7D/main_rel/asm/auto/tu_269098.s; names are
// local placeholders, only the offsets are verified from retail.
typedef unsigned int u32;

struct Matrix {
    char pad0[0x104];
    u32 rows[32];  // 0x104
};

extern "C" {

void fn_1_26A000(Matrix* self, u32 a, u32 b) {
    if (a < 1 || a > 32 || b < 1 || b > 32) {
        return;
    }
    u32 ia = a - 1;
    u32 ib = b - 1;
    self->rows[ia] |= 1u << ib;
    self->rows[ib] |= 1u << ia;
}

void fn_1_26A064(Matrix* self, u32 a, u32 b) {
    if (a < 1 || a > 32) {
        return;
    }
    if (b < 1 || b > 32) {
        return;
    }
    u32 ia = a - 1;
    u32 ib = b - 1;
    self->rows[ia] = self->rows[ia] & ~(1u << ib);
    self->rows[ib] &= ~(1u << ia);
}

int fn_1_26A0CC(Matrix* self, u32 a, u32 b) {
    if (a < 1 || a > 32 || b < 1 || b > 32) {
        return 0;
    }
    u32 ia = a - 1;
    u32 ib = b - 1;
    return (self->rows[ia] & (1u << ib)) != 0;
}

}
