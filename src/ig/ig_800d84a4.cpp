// ig unit .text 0x800D84A4..0x800D8D10 (9 functions): zeroing of a 7-word block, the
// refcounted shared-buffer swap used by three of the setup functions, the vertex-array
// registration, the bit-packed flag helpers and the flag-driven upload.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

#define VCALL(T, obj, off) ((T)(*(void**)((char*)*(void**)(obj) + (off))))
#define REF(p, off) (*(igS32*)((char*)(p) + (off)))
#define FIELD(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
extern void* lbl_802329D4;
extern void* lbl_8023AD20;
extern char lbl_802111D0[];  // "VertexArrayData"

void fn_80058A54();
void fn_800590E4(void* p);
void* fn_8005A8B4(void* self);
void* fn_8005A728(void* self, void* old, igU32 bytes);
igU32 fn_8004B34C(void* p);
void fn_8004B2E0(void* p);
void fn_800649C8(void* obj, const char* name, igS32 flags, void* out);
void fn_80053568(void* obj, const char* name, void* out);
void* memset(void*, int, unsigned long);
}

/* Takes a reference on the buffer from fn_8005A8B4 and drops the one held at +0x18. */
static void setSharedRef(void* self) {
    void* obj = fn_8005A8B4(self);
    if (obj != 0) {
        REF(obj, 4) += 1;
    }
    void* old = FIELD(self, 0x18);
    if (old != 0) {
        REF(old, 4) -= 1;
        if (!(REF(old, 4) & 0x7FFFFF)) {
            fn_800590E4(old);
        }
    }
    FIELD(self, 0x18) = obj;
}

extern "C" void fn_800D84A4(void* o) {
    ((igS32*)o)[0] = 0;
    ((igS32*)o)[1] = 0;
    ((igS32*)o)[2] = 0;
    ((igS32*)o)[3] = 0;
    ((igS32*)o)[4] = 0;
    ((igS32*)o)[5] = 0;
    ((igS32*)o)[6] = 0;
}

extern "C" void fn_800D886C(void* self) {
    fn_80058A54();
    setSharedRef(self);
}

extern "C" void fn_800D88E8(void) {
    fn_800649C8(lbl_802329D4, lbl_802111D0, 0, &lbl_802329D4);
    fn_80053568(lbl_8023AD20, lbl_802111D0, &lbl_8023AD20);
}

extern "C" void fn_800D8938(void* self) {
    if (FIELD(self, 8) != 0) {
        igU32 used = fn_8004B34C(FIELD(self, 8));
        igS32 rest = (igS32)(0x4C - used);
        if (rest > 0) {
            FIELD(self, 8) = fn_8005A728(self, FIELD(self, 8), 0x4C);
            memset((char*)FIELD(self, 8) + used, 0, rest);
        }
    }
    if (FIELD(self, 0x18) == 0) {
        setSharedRef(self);
    }
}

extern "C" igS32 fn_800D8A04(igU32 v) {
    igS32 n = 0;
    while (v != 0) {
        if (v & 1) {
            n += 1;
        }
        v >>= 1;
    }
    return n;
}

extern "C" void fn_800D8A2C(igU32* out, igU32 v) {
    igU32 r = (v & 3) ? 1 : 0;
    igU32 r3 = r & ~2u;
    if (v & 0xC) {
        r3 = r | 2;
    }
    igU32 r31 = r3 & ~4u;
    if (v & 0xF0) {
        r31 = r3 | 4;
    }
    r31 = (r31 & 0xFFF0FFFF) | ((fn_800D8A04(v & 0xF0000) << 0x10) & 0xFF0000);
    r31 = (r31 & 0xFFFFFF0F) | ((fn_800D8A04(v & 0xF00) * 0x10) & 0xFF0);
    *out = (r31 & 0xFFFFF0FF) | ((fn_800D8A04(v & 0xF000) << 8) & 0xFF00);
}

extern "C" void fn_800D8AD4(void* self, igU32 flags, igS32 a, igS32 b, igS32 c) {
    igU32 spC;
    fn_800D8A2C(&spC, flags);
    VCALL(void (*)(void*, void*, igS32, igS32, igS32), self, 0x54)(self, &spC, a, b, c);
}


#define VFN(T, obj, off) ((T)(*(void**)((char*)*(void**)(obj) + (off))))
typedef void (*VPtr)(void*, igS32, void*);            // (obj, index, out buffer)
typedef void (*VArg)(void*, igS32);                   // (obj, arg)
typedef void (*VIdx)(void*, igS32, igS32);            // (obj, index, arg)
typedef float (*VIdxF)(void*, igS32, igS32);          // (obj, index, arg) -> float
typedef igU32 (*VArgU)(void*, igS32);                 // (obj, arg) -> word
typedef igU8 (*VIdxU8)(void*, igS32, igS32);          // (obj, index, arg) -> byte
typedef void (*VIdxWord)(void*, igS32, igS32, igU32); // (obj, index, arg, word)
typedef void (*VIdxFl)(void*, igS32, igS32, float);   // (obj, index, arg, float)
typedef void (*VArgWord)(void*, igS32, igU32);        // (obj, arg, word)
typedef void (*VArgPtrFl)(void*, igS32, void*, float);

/* Applies the draw-state flags in *flags: each bit calls one src getter and one dst setter. */
extern "C" void fn_800D84C8(void* dst, igS32 arg1, void* src, igS32 arg3, igU32* flags) {
    igU32 fl = *flags;
    igU32 sp44[3], sp38[3], sp2C[3], sp20[3], sp18[3];
    igF32 sp10[2];
    igF32 sp8[2];

    if (fl & 1) {
        VFN(VPtr, src, 0x6C)(src, arg3, sp44);
        VFN(VPtr, dst, 0x68)(dst, arg1, sp44);
    }
    if (fl & 2) {
        VFN(VPtr, src, 0x78)(src, arg3, sp38);
        VFN(VPtr, dst, 0x74)(dst, arg1, sp38);
    }
    if (fl & 4) {
        igU32 w = VFN(VArgU, src, 0xA0)(src, arg3);
        VFN(VArgWord, dst, 0x98)(dst, arg1, w);
    }
    float acc = 0.0f;
    igS32 count = (igS32)((fl >> 4) & 0xF);
    igS32 i = 0;
    while (i < count - 1) {
        acc += VFN(VIdxF, src, 0xAC)(src, i, arg3);
        VFN(VIdx, dst, 0xA8)(dst, i, arg1);
        i += 1;
    }
    if (count > 0) {
        float rest = 1.0f - acc;
        if (rest < 0.0f) {
            rest = 0.0f;
        }
        VFN(VIdxFl, dst, 0xA8)(dst, count - 1, arg1, rest);
    }
    i = 0;
    count = (igS32)((fl >> 20) & 0xF);
    while (i < count) {
        VFN(VIdxWord, dst, 0xB4)(dst, i, arg1, VFN(VIdxU8, src, 0xB8)(src, i, arg3));
        i += 1;
    }
    i = 0;
    count = (igS32)((fl >> 12) & 0xF);
    while (i < count) {
        VFN(VPtr, src, 0xC0)(src, i, sp18);
        VFN(VPtr, dst, 0xBC)(dst, i, sp18);
        i += 1;
    }
    if (((fl >> 10) & 3) == 1) {
        VFN(VArg, src, 0xCC)(src, arg3);
        VFN(VArg, dst, 0xC8)(dst, arg1);
    }
    if (((fl >> 10) & 3) == 2) {
        VFN(VPtr, src, 0xD4)(src, arg3, sp10);
        sp8[0] = sp10[0];
        sp8[1] = sp10[1];
        VFN(VArgPtrFl, dst, 0xD0)(dst, arg1, sp8, sp10[0]);
    }
    if (fl & 0x400000) {
        VFN(VPtr, src, 0x84)(src, arg3, sp2C);
        VFN(VPtr, dst, 0x80)(dst, arg1, sp2C);
    }
    if (fl & 0x800000) {
        VFN(VPtr, src, 0x90)(src, arg3, sp20);
        VFN(VPtr, dst, 0x8C)(dst, arg1, sp20);
    }
}

typedef void* (*VAlloc)(void*, igU32, igU32);         // (obj, size, align) -> block

/* Copies the packed per-channel words and bytes of a state block into two output arrays. */
extern "C" void fn_800D8B44(void* self) {
    igU32 v;
    fn_800D8A2C(&v, *(igU32*)((char*)self + 0x10));
    *(igU32*)((char*)self + 0x1C) = v;
    *(igU32*)((char*)self + 0x10) = 0;
    if (FIELD(self, 0x18) == 0) {
        setSharedRef(self);
    }
    igU32 stride = *(igU32*)((char*)self + 0xC);
    igU32 n1 = (v >> 4) & 0xF;
    if (n1 != 0) {
        void* obj = FIELD(self, 0x18);
        FIELD(self, 0x20) = VFN(VAlloc, obj, 0xB8)(obj, stride * (n1 * 4), 0x10);
        for (igU32 j = 0; j < n1; j++) {
            void** slot = (void**)((char*)FIELD(self, 8) + (j + 3) * 4);
            igF32* src = (igF32*)*slot;
            igF32* out = (igF32*)FIELD(self, 0x20);
            for (igU32 k = 0; k < stride; k++) {
                out[j + n1 * k] = src[k];
            }
            fn_8004B2E0(src);
            *slot = 0;
        }
    }
    igU32 n2 = (v >> 8) & 0xF;
    if (n2 != 0) {
        void* obj = FIELD(self, 0x18);
        FIELD(self, 0x24) = VFN(VAlloc, obj, 0xB8)(obj, n2 * stride, 0x10);
        for (igU32 j = 0; j < n2; j++) {
            void** slot = (void**)((char*)FIELD(self, 8) + (j + 7) * 4);
            igU8* src = (igU8*)*slot;
            igU8* out = (igU8*)FIELD(self, 0x24);
            for (igU32 k = 0; k < stride; k++) {
                out[j + n2 * k] = src[k];
            }
            fn_8004B2E0(src);
            *slot = 0;
        }
    }
}
