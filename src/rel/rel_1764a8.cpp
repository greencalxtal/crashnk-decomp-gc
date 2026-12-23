// REL unit .text 0x1764A8..0x176610 (card 758, cold, VV core / RNG).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): an embedded RNG object at
// self+0x1C (vtable, then mt[] words from +0x24 with the index in its first
// word), seeded from fn_1_4C3F8 through __div2i, then a refcounted release
// of the block fn_80070994 returns. Retail's dead stores after its early `b`
// are not reproduced.

typedef unsigned char u8;
typedef unsigned long u32;

#define B(p, off) ((u8*)(p) + (off))
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

extern char lbl_1_data_BB0;
extern char lbl_1_data_BE0;
extern char lbl_1_data_C10;

extern "C" {
void* fn_80070994(void* arg);
void fn_800590E4(void* p);
long long fn_1_4C3F8(void);
long long __div2i(long long a, long long b);
}

extern "C" void* fn_1_1764A8(void* self, void* heap) {
    A<void*>(self, 0x00) = heap;
    A<u32>(self, 0x08) = 0;
    A<u32>(self, 0x0C) = 0;
    A<u32>(self, 0x10) = 0;
    A<u32>(self, 0x14) = 0;
    A<u32>(self, 0x18) = 0;
    // retail stores the C10 and BE0 vtables first; both are overwritten
    A<void*>(self, 0x1C) = &lbl_1_data_C10;
    A<void*>(self, 0x1C) = &lbl_1_data_BE0;
    A<void*>(self, 0x1C) = &lbl_1_data_BB0;
    A<u32>(self, 0x20) = 0x1571;
    A<u32>(self, 0x28) = 0x1571;
    A<u32>(self, 0x24) = 1;

    // mt[i + 1] = i + f(mt[i]), with the index kept in mt[0] (self+0x24)
    for (;;) {
        u32 i = A<u32>(self, 0x24);
        if (i >= 0x270) {
            break;
        }
        u32 v = A<u32>(self, 0x24 + 4 * i);
        A<u32>(self, 0x28 + 4 * i) = i + (v ^ (v >> 30)) * 0x6C078965;
        A<u32>(self, 0x24) = i + 1;
    }

    A<u32>(self, 0x9E8) = 0;
    A<u32>(self, 0x9EC) = 0;

    void* blk = fn_80070994(0);
    __div2i(fn_1_4C3F8(), 1000000);

    // embedded object's vtable slot 0x0C, this = self+0x1C
    void* obj = B(self, 0x1C);
    ((void (*)(void*))A<void*>(*(void**)obj, 0x0C))(obj);

    if (blk != 0) {
        A<u32>(blk, 0x4) -= 1;
        if ((A<u32>(blk, 0x4) & 0x7FFFFF) == 0) {
            fn_800590E4(blk);
        }
    }
    return self;
}
