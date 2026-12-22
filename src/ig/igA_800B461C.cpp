// Engine unit .text 0x800B461C..0x800B4F88: prepares the GX vertex
// attributes for the current shape (fn_800B461C, 2412 bytes). It picks the
// attribute mode word for the shape's Ref (or the alternate Ref carried in
// the second argument), caches it in an 8-slot round-robin table on `self`,
// enables the matching GX attributes, optionally skins the position/normal
// streams into a scratch buffer, sets the colour and texture-coordinate
// arrays, and stores the attribute mask at self+0x554.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Only r3 (self) and r4 (alt) are read: the extra
// arguments some callers pass in r5/f1 are never used here.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igS32 s32;
typedef igU32 u32;
typedef igU8 u8;

struct RefData {
    void* pos;      // +0
    void* norm;     // +4
    void* col;      // +8
    u8 _0C[0x2C - 0xC];
    void* tex[7];   // +0x2C + i*4, i < 7
};

struct Ref {
    void** vtable;    // +0
    s32 count;        // +4
    RefData* data;    // +8
    u32 vertCount;    // +0xC
    u8 _10[0x20 - 0x10];
    void* weights;    // +0x20
    void* indices;    // +0x24
    u8 _28[0x34 - 0x28];
    u32 flags;        // +0x34: attribute mode word, built lazily from +0x58
};

struct Self {
    void** vtable;    // +0
    u8 _04[0x50 - 4];
    f32* mats;        // +0x50
    u8 _54[0x410 - 0x54];
    s32 f410;         // +0x410
    u8 _414[0x42C - 0x414];
    Ref* ref42C;      // +0x42C
    Ref* ref430;      // +0x430
    Ref* ref434;      // +0x434
    u32 f438;         // +0x438
    u32 colour;       // +0x43C
    s32 f440;         // +0x440
    u32 _444;
    s32 f448;         // +0x448
    u8 _44C;
    u8 f44D;          // +0x44D: force the cached mode slot
    u8 _44E[0x460 - 0x44E];
    s32 f460;         // +0x460: scratch-buffer element capacity
    u32 _464;
    u32 f468;         // +0x468: scratch-buffer byte capacity
    u8 f46C;          // +0x46C
    u8 _46D[3];
    s32* slot470;     // +0x470
    u8 _474[0x4EC - 0x474];
    u8 f4EC;          // +0x4EC
    u8 _4ED[0x4F4 - 0x4ED];
    s32 f4F4;         // +0x4F4: colour setup kind
    u8 _4F8[0x518 - 0x4F8];
    u32 f518;         // +0x518
    u8 _51C[0x528 - 0x51C];
    u32 mode528;      // +0x528: last mode word
    u32 modes[8];     // +0x52C: cached modes per slot
    u32 next54C;      // +0x54C: round-robin slot counter
    s32 slot550;      // +0x550: current slot
    u32 mask554;      // +0x554: result attribute mask
    u8 f558;          // +0x558
    u8 _559[0x6AC - 0x559];
    s32 f6AC;         // +0x6AC
};

// Second argument: when its +0x10 word is zero, the Ref at +0x14 replaces
// self->ref42C and the cached attribute pointers are suppressed.
struct Alt {
    u8 _00[0x10];
    s32 f10;          // +0x10
    Ref* ref14;       // +0x14
};

extern "C" {
extern u8 lbl_8023A29C;
void fn_800B4188(void*, s32, void*, void*, void*, s32, void*);
void fn_800B4284(void*, s32, void*, void*, s32, void*);
void fn_800B4368(void*, s32, void*, void*, void*, s32, void*);
void fn_800B43F4(void*, s32, void*, void*, void*, s32, void*);
void fn_800B44E0(void*, s32, u32);
void fn_800B90B4(Self*, s32, u32, s32);
u32* fn_800B9204(Self*);
void GXSetVtxDesc(s32, s32);
void GXClearVtxDesc();
void GXInvalidateVtxCache();
void GXSetChanAmbColor(s32, void*);
void GXSetChanMatColor(s32, void*);
void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
void GXSetArray(s32, void*, s32);
void DCFlushRange(void*, s32);
}

// Call Ref vtable slot +0x58 and dereference the returned word pointer.
static inline u32 refFlagsWord(Ref* ref) {
    u32* p = ((u32* (*)(Ref*)) ref->vtable[0x58 / 4])(ref);
    return *p;
}

// Attribute pointers from a Ref's data block; a null word reads as null.
// Retail still runs the +0x58 query for the normal pointer when the word is
// present (both outcomes keep the same pointer), so keep the call here.
static inline void* dataWord(Ref* ref, u32 offset, u32* wordOut) {
    void* v = *(void**)((char*)ref->data + offset);
    if (v == 0)
        return 0;
    if (wordOut != 0)
        *wordOut = refFlagsWord(ref);
    return v;
}

extern "C" void fn_800B461C(Self* self, Alt* alt) {
    self->f410 = 0;
    u8 v340 = ((u8 (*)(Self*)) self->vtable[0x340 / 4])(self);

    u8 useAlt = 0;
    if (alt != 0 && alt->f10 == 0)
        useAlt = 1;

    void* posPtr = 0;
    void* normPtr = 0;
    void* colPtr = 0;
    if (!useAlt) {
        Ref* ref42C = self->ref42C;
        u32 ignored;
        posPtr = dataWord(ref42C, 0, 0);
        normPtr = dataWord(ref42C, 4, &ignored);
        colPtr = dataWord(ref42C, 8, 0);
    }

    Ref* ref = useAlt ? alt->ref14 : self->ref42C;

    if (ref->flags == 0) {
        u32 w = refFlagsWord(ref);
        ref->flags = 1;
        if (w & 2) {
            ref->flags |= 2;
            if ((w & 0x400000) && (w & 0x800000))
                ref->flags |= 0x80;
        }
        if (w & 4)
            ref->flags |= 4;
        ref->flags |= (w >> 13) & 0x78;
        if ((w >> 20) & 3)
            ref->flags |= 0x40;
    }

    u32 mode;
    if (self->f558 != 0)
        mode = (ref->flags & ~0x3Au) | 9;
    else
        mode = ref->flags;

    s32 slot;
    if (self->f44D != 0) {
        mode = ref->flags;
        slot = self->slot550;
        if (self->modes[slot] != mode) {
            fn_800B44E0(self, slot, mode);
            slot = self->slot550;
            self->modes[slot] = mode;
        }
    } else if (self->mode528 != mode || lbl_8023A29C != 0) {
        s32 found = 0;
        while (found < 8 && self->modes[found] != mode)
            found++;
        if (found == 8 || lbl_8023A29C != 0) {
            u32 old = self->next54C;
            self->next54C = (old + 1) & 7;
            fn_800B44E0(self, (s32)old, mode);
            slot = (s32)old;
            self->modes[slot] = mode;
        } else {
            slot = found;
        }
    } else {
        slot = self->slot550;
    }
    self->mode528 = mode;
    self->slot550 = slot;

    u8 tight = 0;
    if (self->f448 != -1 && self->f6AC == 0)
        tight = 1;
    s32 callMode;
    if (tight || useAlt)
        callMode = 1;
    else
        callMode = ref->vertCount < 0xFF ? 2 : 3;

    GXClearVtxDesc();

    u32 mask = 0;
    if (self->f558 != 0) {
        GXSetVtxDesc(9, 1);
        mask |= 1;
        if (mode & 0x40) {
            u32 w = refFlagsWord(ref);
            if (((w >> 20) & 3) == 2)
                mask |= 0x40;
            else
                mask |= 0x80;
        }
    } else if (v340 != 0) {
        if (self->ref430 != 0) {
            Ref* ref42C = self->ref42C;
            u32 ignored;
            void* skinPos = dataWord(ref42C, 0, 0);
            void* skinNorm = dataWord(ref42C, 4, &ignored);

            u32 w = refFlagsWord(ref);
            u32 has80 = mode & 0x80;
            s32 nWeights = (s32)((w >> 4) & 0xF);
            s32 stride = 1;
            if (has80 != 0)
                stride = 4;
            else if (mode & 2)
                stride = 2;

            s32 cap = self->f460;
            if (cap < 1 || self->f468 < (u32)(stride * 12 * (s32)ref->vertCount)) {
                s32 newCap = cap < 8 ? 8 : cap;
                fn_800B90B4(self, newCap, ref->vertCount, stride);
            }

            u32* bufWord = fn_800B9204(self);
            void* buf = (void*)*bufWord;
            self->f46C = 1;
            self->slot470 = (s32*)(bufWord + 1);

            if (nWeights != 1)
                fn_800B4188(skinPos, (s32)ref->vertCount, self->mats,
                            ref->weights, ref->indices, nWeights, buf);
            else
                fn_800B4284(skinPos, (s32)ref->vertCount, self->mats,
                            ref->indices, nWeights, buf);

            GXSetVtxDesc(9, callMode);
            GXSetArray(9, buf, 0xC);
            mask |= 1;
            if (skinNorm == 0) {
                GXSetVtxDesc(0xA, 0);
            } else {
                void* buf2 = (char*)buf + ref->vertCount * 0xC;
                if (has80 != 0) {
                    fn_800B43F4(skinNorm, (s32)ref->vertCount, self->mats,
                                ref->weights, ref->indices, nWeights, buf2);
                    GXSetVtxDesc(0x19, callMode);
                    GXSetArray(0xA, buf2, 0x24);
                    mask |= 0x100;
                } else {
                    fn_800B4368(skinNorm, (s32)ref->vertCount, self->mats,
                                ref->weights, ref->indices, nWeights, buf2);
                    GXSetVtxDesc(0xA, callMode);
                    GXSetArray(0xA, buf2, 0xC);
                    mask |= 2;
                }
            }
            DCFlushRange(buf, stride * (s32)ref->vertCount * 0xC);
            GXInvalidateVtxCache();
        } else {
            GXSetVtxDesc(9, 1);
            mask |= 0x10;
            if (normPtr == 0) {
                GXSetVtxDesc(0xA, 0);
            } else if (mode & 0x80) {
                GXSetVtxDesc(0x19, 1);
                mask |= 0x200;
            } else {
                GXSetVtxDesc(0xA, 1);
                mask |= 0x20;
            }
        }
    } else {
        GXSetVtxDesc(9, callMode);
        if (!useAlt)
            GXSetArray(9, posPtr, 0xC);
        mask |= 1;
        if ((ref->flags & 2) == 0) {
            GXSetVtxDesc(0xA, 0);
        } else if (mode & 0x80) {
            GXSetVtxDesc(0x19, callMode);
            if (!useAlt)
                GXSetArray(0xA, normPtr, 0x24);
            mask |= 0x100;
        } else {
            GXSetVtxDesc(0xA, callMode);
            if (!useAlt)
                GXSetArray(0xA, normPtr, 0xC);
            mask |= 2;
        }
    }

    if (ref->flags & 4) {
        GXSetVtxDesc(0xB, callMode);
        if (!useAlt)
            GXSetArray(0xB, colPtr, 4);
        mask |= 4;
    } else {
        GXSetVtxDesc(0xB, 0);
        // Retail stores the colour word's bytes low-first on the stack
        // (B, G, R, A for an ARGB word) and passes that word by pointer.
        u8 colourBytes[4];
        colourBytes[0] = (u8)self->colour;
        colourBytes[1] = (u8)(self->colour >> 8);
        colourBytes[2] = (u8)(self->colour >> 16);
        colourBytes[3] = (u8)(self->colour >> 24);
        if (self->f4EC != 0) {
            if (self->f4F4 == 1 || self->f4F4 == 5) {
                GXSetChanAmbColor(0, colourBytes);
                GXSetChanCtrl(0, 1, 0, 0, self->f440, 2, 1);
                self->f518 |= 0x100;
            } else if (self->f4F4 == 2 || self->f4F4 == 3) {
                GXSetChanMatColor(0, colourBytes);
                GXSetChanCtrl(0, 1, 0, 0, self->f440, 2, 1);
                self->f518 |= 0x100;
            } else if (self->f4F4 == 0 || self->f4F4 == 4) {
                GXSetChanCtrl(0, 1, 0, 0, self->f440, 2, 1);
                self->f518 |= 0x100;
            }
        } else {
            GXSetChanMatColor(4, colourBytes);
            GXSetChanMatColor(5, colourBytes);
            GXSetChanCtrl(4, 0, 1, 0, 0, 0, 2);
            GXSetChanCtrl(5, 0, 1, 0, 0, 0, 2);
            self->f518 |= 0x100;
        }
    }

    if (self->f558 != 0) {
        GXSetVtxDesc(0xD, 1);
    } else {
        u32 nTex = (ref->flags >> 3) & 7;
        if (nTex == 0) {
            GXSetVtxDesc(0xD, 0);
        } else {
            for (u32 i = 0; i < nTex; i++) {
                GXSetVtxDesc((s32)i + 0xD, callMode);
                if (!useAlt)
                    GXSetArray((s32)i + 0xD, self->ref42C->data->tex[i], 8);
            }
            mask |= 8;
            if (nTex != 1)
                mask |= 0x40000000;
        }
    }

    self->mask554 = mask;
}
