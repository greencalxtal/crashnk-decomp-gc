// REL unit .text 0x9297C..0x929F4 (kart physics: resets the per-kart state
// fields 0x4C8, 0x4D4, 0x4D8 and 0x4D0, then calls the sub-object's virtual
// slot 0x34 with a zero argument when the sub-object is present).
//
// Float constants: lbl_1_rodata_14AD4 = -1.0f, lbl_1_rodata_14B10 = 2.0f.

#pragma auto_inline off

struct Sub;
struct SubVt {
    char pad[0x34];
    void (*fn)(Sub*, int);  // 0x34
};
struct Sub {
    int pad;
    SubVt* vt;  // 0x04
};

struct Kart {
    char pad0[0x38];
    Sub* sub;            // 0x38
    char pad1[0x274 - 0x3C];
    float f274;          // 0x274
    char pad2[0x4C8 - 0x278];
    float f4C8;          // 0x4C8
    char pad3[0x4D0 - 0x4CC];
    int i4D0;            // 0x4D0
    float f4D4;          // 0x4D4
    unsigned char b4D8;  // 0x4D8
};

extern "C" {
extern float lbl_1_rodata_14AD4;  // -1.0f
extern float lbl_1_rodata_14B10;  // 2.0f
}

extern "C" void fn_1_9297C(Kart* self) {
    self->f4C8 = lbl_1_rodata_14AD4;
    self->f4D4 = lbl_1_rodata_14B10 * self->f274;
    self->b4D8 = 0;
    if (self->sub) {
        self->sub->vt->fn(self->sub, 0);
    }
    self->i4D0 = 0;
}
