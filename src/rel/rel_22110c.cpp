// REL unit .text 0x22110C..0x22111C: fn_1_22110C, stores two words and a float
// into a 16-byte record. Field meanings are not known; the stores are the code.
#include "rel/vv_ref.h"

struct Rec16 {
    u8 pad0[8];
    u32 w8;     // 0x08
    u32 wC;     // 0x0C
    float f10;  // 0x10
};

extern "C" void fn_1_22110C(Rec16* self, u32 a, u32 b, float f) {
    self->w8 = a;
    self->wC = b;
    self->f10 = f;
}
