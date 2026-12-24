// Mersenne Twister (MT19937) object: seed (old sgenrand), default seed, next value.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

struct Random {
    void* vtable;     // 0x00
    igU32 refCount;   // 0x04
    igS32 mti;        // 0x08
    igU32 mt[624];    // 0x0C
};

extern "C" {
extern const igU32 lbl_801E7F60[2]; // mag01
void fn_80058A54(void* self);
}

extern "C" void fn_8013F2B8(Random* self, igU32 seed) {
    for (igS32 i = 0; i < 624; i++) {
        self->mt[i] = seed & 0xFFFF0000;
        seed = 69069 * seed + 1;
        self->mt[i] |= seed >> 16;
        seed = 69069 * seed + 1;
    }
    self->mti = 624;
}

extern "C" void fn_8013F30C(Random* self) {
    fn_80058A54(self);
    ((void (*)(Random*, igU32))(*(void***)self)[0x50 / 4])(self, 5150);
}

extern "C" igU32 fn_8013F350(Random* self) {
    igU32 y;
    if (self->mti >= 624) {
        igS32 kk;
        for (kk = 0; kk < 624 - 397; kk++) {
            y = (self->mt[kk] & 0x80000000) | (self->mt[kk + 1] & 0x7FFFFFFF);
            self->mt[kk] = self->mt[kk + 397] ^ (y >> 1) ^ lbl_801E7F60[y & 1];
        }
        for (; kk < 623; kk++) {
            y = (self->mt[kk] & 0x80000000) | (self->mt[kk + 1] & 0x7FFFFFFF);
            self->mt[kk] = self->mt[kk + (397 - 624)] ^ (y >> 1) ^ lbl_801E7F60[y & 1];
        }
        y = (self->mt[623] & 0x80000000) | (self->mt[0] & 0x7FFFFFFF);
        self->mt[623] = self->mt[396] ^ (y >> 1) ^ lbl_801E7F60[y & 1];
        self->mti = 0;
    }
    y = self->mt[self->mti++];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    y ^= y >> 18;
    return y;
}
