// ig unit .text 0x800CE068-0x800CE580: an object init that sizes and fills a
// 0x7C-byte record buffer through virtuals (CE068), a record copy (CE424), a
// count accessor, a flag clear and two tiny helpers (CE3E0, CE54C, CE574).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VCALL(T, p, off) ((T)FLD(void*, FLD(void*, (p), 0), (off)))
#define ADDREF(p) do { void* _a = (void*)(p); if (_a) FLD(igU32, _a, 4) += 1; } while (0)
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" igU8 lbl_80210410[];
extern "C" igF32 lbl_801E7358;

extern "C" void* fn_8005A8B4(void* self);
extern "C" void* fn_800D48C4(void* pool);
extern "C" void* fn_800DE390(void* pool);
extern "C" void fn_8005A488(void* a, void* b, igS32 c);
extern "C" void* fn_8004B0E8(igU32 size);
extern "C" void fn_800CF2BC(void* self, igU32* arg2);

typedef igS32 (*FnCount)(void* self, igU32 a, igU32 b);
typedef void (*FnVoidP)(void* self, void* p);
typedef igS32 (*FnRecs)(void* self, void* p, igU32* flags, igU32 count, igU32 z);
typedef igS32 (*FnRecs2)(void* self, igU32* flags, igU32 count, igU32 z1, igU32 z2);
typedef void* (*FnMake)(void* self, void* p);

extern "C" igU32 fn_800CE068(void* self, void* a, igU32 count, void* obj, igF32 f1, igF32 f2) {
    igS32 ret = 0;
    FLD(igF32, self, 0x14) = f1;
    FLD(igF32, self, 0x18) = f2;
    FLD(igF32, self, 0x1C) = lbl_801E7358;
    ADDREF(obj);
    RELEASE(FLD(void*, self, 0x2C));
    FLD(void*, self, 0x2C) = obj;
    FLD(igU32, self, 0xC) = count;
    if (FLD(void*, self, 0x8) == 0)
        FLD(void*, self, 0x8) = fn_800D48C4(fn_8005A8B4(self));
    void* sub = FLD(void*, self, 0x8);
    fn_8005A488(sub, a, 1);
    if (FLD(igU32, self, 0x20) == 0)
        FLD(igU32, self, 0x20) = 0x7C;
    if (FLD(void*, self, 0x24) == 0)
        FLD(void*, self, 0x24) = fn_8004B0E8(FLD(igU32, self, 0x20) * count);
    if (FLD(void*, self, 0x24) != 0 && obj != 0) {
        ret = (igS32)(FLD(igU32, self, 0x20) * count);
        void* n = fn_800DE390(fn_8005A8B4(self));
        ADDREF(n);
        RELEASE(FLD(void*, self, 0x28));
        FLD(void*, self, 0x28) = n;
        RELEASE(n);

        igU32 F = 1;
        if (FLD(void*, sub, 0xC) != 0)
            F |= 4;
        if (FLD(void*, sub, 0x18) != 0)
            F = (F & ~0x000F0000u) | 0x00010000u;
        if (FLD(void*, sub, 0x20) != 0) {
            igU32 kind = 0;
            if (FLD(igU32, sub, 0x14) != 0)
                kind = 2;
            else if (FLD(igU32, sub, 0x10) != 0)
                kind = 1;
            F = (F & ~0x00300000u) | ((kind & 0xFF) << 20);

            if (FLD(void*, self, 0x30) == 0) {
                void* o = VCALL(FnMake, FLD(void*, self, 0x2C), 0x5C)(FLD(void*, self, 0x2C), lbl_80210410);
                ADDREF(o);
                RELEASE(FLD(void*, self, 0x30));
                FLD(void*, self, 0x30) = o;
            }
            void* m = FLD(void*, self, 0x30);
            VCALL(FnVoidP, m, 0x7C)(m, FLD(void*, sub, 0x24));
            ret += VCALL(FnRecs, m, 0x80)(m, FLD(void*, self, 0x28), &F, count, 0);
        } else {
            ret += VCALL(FnRecs2, FLD(void*, self, 0x28), 0x54)(FLD(void*, self, 0x28), &F, count, 0, 0);
        }

        if (FLD(void*, self, 0x4C) == 0)
            fn_800CF2BC(self, &F);
    }
    if (ret > 0)
        FLD(igU8, self, 0x49) = 1;
    return (igU32)ret;
}

// The retail code passes r4 through unchanged to the virtual; a is that value.
extern "C" igS32 fn_800CE3E0(void* self, igU32 a) {
    VCALL(FnCount, self, 0x58)(self, a, FLD(igU32, self, 0x10));
    return (igS32)FLD(igU32, self, 0x10) - 1;
}

// Copies one 31-word record into slot idx and grows the slot count to cover it.
extern "C" void fn_800CE424(void* self, igF32* src, igU32 idx) {
    igF32* dst = (igF32*)(FLD(igU8*, self, 0x24) + idx * FLD(igU32, self, 0x20));
    for (igU32 k = 0; k < 31; k++)
        dst[k] = src[k];
    FLD(igU8, self, 0x48) = 0;
    if (FLD(igU32, self, 0x10) <= idx)
        FLD(igU32, self, 0x10) = idx + 1;
}

extern "C" void* fn_800CE54C(void* self, igU32 idx) {
    if (idx < FLD(igU32, self, 0x10))
        return FLD(igU8*, self, 0x24) + idx * FLD(igU32, self, 0x20);
    return 0;
}

extern "C" void fn_800CE574(void* self) {
    FLD(igU8, self, 0x48) = 0;
}
