// REL unit .text 0x6BCA4..0x6BD00: constructor of the 0x48-byte pool slot
// (passed with fn_1_6BD00 to the array constructor in rel_680cc).
//
// Names are local placeholders: only offsets are verified from retail.

typedef int s32;

struct Slot {
    void* obj;    // 0x00
    void* res;    // 0x04
    s32 time[2];  // 0x08
    s32 pad10[2];
    s32 x18;      // 0x18
    char x1C;     // 0x1C
    signed char x1D, x1E, x1F;
    s32 x20;
    char x24;     // 0x24
    s32 state;    // 0x28
    s32 x2C;
    char x30;     // 0x30
    s32 pad34[3];
    s32 x40;      // 0x40
};

extern "C" Slot* fn_1_6BCA4(Slot* self) {
    self->obj = 0;
    self->res = 0;
    for (s32 i = 0; i < 2; i++) {
        self->time[i] = 0;
    }
    self->x1C = 0;
    self->x1D = -1;
    self->x1E = -1;
    self->x1F = -1;
    self->x18 = 0;
    self->x24 = 1;
    self->state = 0;
    self->x30 = 0;
    self->x40 = 0;
    return self;
}
