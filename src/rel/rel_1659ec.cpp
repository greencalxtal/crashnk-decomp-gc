// REL unit .text 0x1659EC..0x165A84: a 3-word checksum state at +0x20
// (accumulated xor fold, running byte mix, byte count). fn_1_1659EC
// folds the mix into the accumulator when the count is nonzero and
// returns it; fn_1_165A10 zeroes all three words; fn_1_165A24 mixes a
// byte buffer in, folding and clearing the mix every 0x100 bytes.
// Names are placeholders: only offsets and callees are verified from
// the retail code.
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Rel1659ECState {
    u8 pad0[0x20];
    s32 f20;     // 0x20
    u32 f24;     // 0x24
    u32 f28;     // 0x28
};

extern "C" s32 fn_1_1659EC(Rel1659ECState* self) {
    if (self->f28 != 0) {
        self->f20 = self->f20 ^ (s32)self->f24;
    }
    return self->f20;
}

extern "C" void fn_1_165A10(Rel1659ECState* self) {
    self->f20 = 0;
    self->f24 = 0;
    self->f28 = 0;
}

extern "C" void fn_1_165A24(Rel1659ECState* self, u8* data, u32 len) {
    u32 i;
    for (i = 0; i < len; i++) {
        self->f24 = (self->f24 << 3) + (self->f24 >> 28) + *data++;
        self->f28 += 1;
        if (self->f28 >= 0x100) {
            self->f20 = self->f20 ^ (s32)self->f24;
            self->f24 = 0;
        }
    }
}
