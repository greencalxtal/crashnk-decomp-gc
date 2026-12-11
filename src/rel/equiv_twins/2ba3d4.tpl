//@ group: fn_1_2BA3D4
//@ reference: fn_1_2BA3D4
// 552 B, 2 copies. Scans self->0x20 items of 6 bytes (three u16 indices each)
// over the array at self->0x18, transforms each through fn_1_2F044C with the
// three 16-byte elements, and tracks the largest value below a global float
// and the smallest above its negation, each extremum remembered with a
// separate fn_1_2BA5FC test. The final selection is a chain of flag tests:
// both ok -> 1, neither -> 0, otherwise the caller's flag byte.
#include "rel/twins.h"

struct Eq2BA3D4Self {
    u8 pad0[0x18];
    u8* arr;        // 0x18
    u8 pad1C[4];
    u32 count;      // 0x20
    u8 pad24[4];
    u8* items;      // 0x24
};

struct Eq2BA3D4Item {
    unsigned short i0;   // 0x0
    unsigned short i1;   // 0x2
    unsigned short i2;   // 0x4
};

extern "C" {
extern float ${s1};
extern u8 ${s2}(float* a, float* b, float* c, void* p4, void* p5,
                void* e0, void* e1, void* e2, int zero);
extern float ${s3};
extern u8 ${s4}(void* item, void* p4, void* arr);
}

extern "C" u32 ${name}(Eq2BA3D4Self* self, void* p4, void* p5, u32 flag) {
    float v0 = ${s1};
    float hi = v0;
    float lo = -v0;
    u8* items = self->items;
    u8* arr = self->arr;
    u32 count = self->count;
    u32 off = 0;
    u32 i = 0;
    u8 anyHi = 0, anyLo = 0, okHi = 0, okLo = 0;
    while (i < count) {
        Eq2BA3D4Item* it = (Eq2BA3D4Item*)(items + off);
        float x, y, z;
        u8 ok = ${s2}(&x, &z, &y, p4, p5,
                      arr + (it->i0 << 4), arr + (it->i1 << 4), arr + (it->i2 << 4), 0);
        if (ok) {
            if (x > ${s3}) {
                if (x < hi) {
                    hi = x;
                    anyHi = 1;
                    okHi = ${s4}(it, p4, self->arr) == 0;
                }
            } else if (x > lo) {
                lo = x;
                anyLo = 1;
                okLo = ${s4}(it, p4, self->arr) == 0;
            }
        }
        off += 6;
        i++;
    }
    if (flag != 0) {
        goto both;
    }
    if (anyHi != 0) {
        if (anyLo != 0) {
            goto both;
        }
        return 0;
    }
    return 0;
both:
    if (anyHi == 0 && anyLo == 0) {
        return 0;
    }
    if (anyHi == 0) {
        return okLo;
    }
    if (anyLo == 0) {
        return okHi;
    }
    if (okHi != 0 && okLo != 0) {
        return 1;
    }
    if (okHi == 0 && okLo == 0) {
        return 0;
    }
    if (okHi != 0 && okLo == 0) {
        return flag;
    }
    if (okHi == 0 && okLo != 0) {
        return flag;
    }
    return 0;
}
