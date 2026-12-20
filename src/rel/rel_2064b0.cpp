// REL unit .text 0x2064B0..0x206530: emitter flag setters.
// EQUIVALENT (docs/EQUIVALENT.md): names are local placeholders.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct Emitter {
    u8 pad00[0x100];
    u32 flags;  // 0x100
};

extern "C" {
extern f32 lbl_1_data_2DBD8[];

s32 fn_1_2064B0(Emitter* self, u8 on) {
    if (on) {
        self->flags |= 1;
    } else {
        self->flags &= ~1u;
    }
    return 1;
}

s32 fn_1_2064DC(Emitter* self, u8 on) {
    if (on) {
        self->flags &= ~2u;
    } else {
        self->flags |= 2;
    }
    return 1;
}

// Squared hysteresis thresholds read by fn_1_205430.
void fn_1_206508(f32 a, f32 b, f32 c) {
    f32* t = lbl_1_data_2DBD8;
    t[0] = c * c;
    t[1] = b * b;
    t[2] = a * a;
}
}
