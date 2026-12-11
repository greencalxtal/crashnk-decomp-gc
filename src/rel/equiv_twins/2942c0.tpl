//@ group: fn_1_2942C0
//@ reference: fn_1_2942C0
// 156 B, 2 copies. Element sweep: stride comes from vtable slot +0x54 called
// with 0, the +0x34 array is walked to +0x30 elements, and every element
// whose byte at +0x18 has neither bit 7 nor bit 5 set is handed to the helper
// with the running output slot.
#include "rel/twins.h"

typedef u32 (*Eq2942C0Fn)(void*, u32);

struct Eq2942C0Self {
    Eq2942C0Fn* vt;   // 0x00
    char pad[0x2C];
    u32 f30;          // 0x30
    u32* f34;         // 0x34
};

extern "C" {
extern void ${s1}(void* obj, u32* out);
}

extern "C" void ${name}(Eq2942C0Self* self, u32** out) {
    u32 count = self->f30;
    u32* p = self->f34;
    u32* end = p + count;
    u32 stride = self->vt[21](self, 0);
    u32* dst = *out;
    u32 idx = 0;
    while (p != end) {
        void* o = (void*)*p;
        u8 b = *(u8*)((char*)o + 0x18);
        if ((b & 0x80) == 0 && (b & 0x20) == 0) {
            ${s1}(o, dst + idx);
        }
        idx += stride;
        p++;
    }
}
